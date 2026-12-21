#include "infrastructure/audio/AudioEngine.h"
#include "ProcessingRun.h"
#include <limits>
#include <mutex>

namespace tonecoil {
namespace {
using engineDetail::ModuleInstance;
using engineDetail::ProcessingRun;

struct Chain {
    std::vector<std::unique_ptr<ModuleInstance>> modules;
    std::vector<std::unique_ptr<ProcessingRun>> runs; // destroyed before modules
    tonecoil_audio_config_v1 format{};
    ChainReport report;
    int firstFault = 0;
    int scratchFrames = 0;
    std::vector<float> scratch;
    std::uint64_t retiredAt = 0; // accessed only on control threads
};

static_assert(std::atomic<Chain*>::is_always_lock_free);
static_assert(std::atomic<std::uint64_t>::is_always_lock_free);

} // namespace

struct AudioEngine::Impl {
    std::mutex control;
    std::vector<EffectModule> selection;
    tonecoil_audio_config_v1 format{};
    std::vector<std::unique_ptr<Chain>> owned;
    std::atomic<Chain*> published{nullptr};
    std::atomic<std::uint64_t> audioEpoch{0};

    // Odd epochs mark an active callback. Sequential consistency orders
    // reader entry against publication so retirement can detect that reader.
    void collect() {
        const auto epoch = audioEpoch.load();
        const auto* current = published.load();
        std::erase_if(owned, [current, epoch](const auto& chain) {
            return chain.get() != current && ((epoch & 1u) == 0 || chain->retiredAt != epoch);
        });
    }

    void publish(std::unique_ptr<Chain> replacement) {
        auto* next = replacement.get();
        if (replacement)
            owned.push_back(std::move(replacement));
        if (auto* previous = published.exchange(next))
            previous->retiredAt = audioEpoch.load();
        collect();
    }

    bool build(const std::vector<EffectModule>& modules, std::unique_ptr<Chain>& result,
               std::string& error, bool skipInvalid = false, GraphBudget* graphBudget = nullptr) const {
        if (modules.empty())
            return true;
        auto chain = std::make_unique<Chain>();
        GraphBudget standalone;
        auto& budget = graphBudget ? *graphBudget : standalone;
        const auto initialBytes = budget.estimate();
        chain->format = format;
        chain->modules.reserve(modules.size());
        chain->report.options.reserve(modules.size());
        for (size_t i = 0; i < modules.size(); ++i) {
            const auto& module = modules[i];
            auto instance = std::make_unique<ModuleInstance>();
            std::string issue;
            bool loaded = false;
            try { loaded = instance->load(module, format.channel_count != 0 ? &format : nullptr, issue); }
            catch (...) { issue = "Error during native module setup"; }
            if (!loaded) {
                if (issue.empty()) issue = "Error during native module setup";
                if (!error.empty()) error += "\n";
                error += module.effectId + ": " + issue;
                if (!skipInvalid) return false;
                continue;
            }
            instance->slotNumber = module.slotNumber > 0 ? module.slotNumber : static_cast<int>(i + 1);
            if (format.channel_count != 0) {
                if (!chain->runs.empty() && chain->runs.back()->accepts(*instance)) {
                    chain->runs.back()->append(*instance);
                } else {
                    auto run = std::make_unique<ProcessingRun>(*instance);
                    bool prepared = false;
                    try { prepared = run->prepare(format); } catch (...) {}
                    if (!prepared || run->latency() > std::numeric_limits<int>::max() - chain->report.latencySamples) {
                        if (!error.empty()) error += "\n";
                        error += module.effectId + ": cannot prepare native audio transport";
                        if (!skipInvalid) return false;
                        continue;
                    }
                    chain->report.latencySamples += run->latency();
                    if (chain->report.latencySamples > GraphBudget::maxLatency) throw GraphBudget::Exceeded{};
                    budget.samples(std::uint64_t(format.channel_count) * run->latency());
                    if (instance->domain)
                        budget.samples(std::uint64_t(instance->domain->channels) * instance->domain->frames);
                    chain->runs.push_back(std::move(run));
                }
            }
            chain->report.tailSeconds += instance->tailSeconds;
            budget.charge(sizeof(ModuleInstance));
            budget.charge(instance->estimatedBytes());
            // Record successful preparation even without controls.
            chain->report.options.push_back({instance->slotNumber, module.effectId,
                std::move(instance->options), std::move(instance->controls), instance->bypassed, instance->sourceSampleRate,
                module.assetRevision});
            chain->modules.push_back(std::move(instance));
        }
        if (format.channel_count != 0 && !chain->modules.empty()) {
            std::vector<std::uint64_t> beforeWarmup;
            for (const auto& module : chain->modules) beforeWarmup.push_back(module->estimatedBytes());
            size_t firstMember = 0;
            for (auto run = chain->runs.begin(); run != chain->runs.end();) {
                const auto count = (*run)->size();
                if ((*run)->initialiseMembers()) {
                    for (size_t j = firstMember; j < firstMember + count; ++j) {
                        auto& module = *chain->modules[j];
                        module.finishPreparation();
                        const auto after = module.estimatedBytes();
                        if (after > beforeWarmup[j]) budget.charge(after - beforeWarmup[j]);
                    }
                    firstMember += count;
                    ++run;
                    continue;
                }
                if (!error.empty()) error += "\n";
                error += "Native module group could not initialise at slot " + std::to_string((*run)->firstSlot());
                if (!skipInvalid) return false;
                chain->report.latencySamples -= (*run)->latency();
                chain->report.tailSeconds -= (*run)->tail();
                // Release the bridge while the rejected members' libraries are still loaded.
                run = chain->runs.erase(run);
                const auto removeMembers = [firstMember, count](auto& entries) {
                    const auto begin = entries.begin() + firstMember;
                    entries.erase(begin, begin + count);
                };
                removeMembers(chain->modules);
                removeMembers(chain->report.options);
                removeMembers(beforeWarmup);
            }
            if (chain->modules.empty()) return true;
            // Count each surviving transport once, even if it groups several effects.
            std::vector<std::pair<const void*, int>> branches;
            size_t history = 0, first = 0;
            int offset = 0;
            for (const auto& run : chain->runs) {
                if (!chain->modules[first]->prepareBranch(offset, branches, history)) {
                    error = "Cannot compensate nested signal branches";
                    return false;
                }
                first += run->size();
                offset += run->latency();
            }
            if (!branches.empty()) { error = "Unclosed signal branch"; return false; }
            chain->scratchFrames = static_cast<int>(std::min(format.max_frames, 16384u));
            budget.samples(history + std::uint64_t(format.channel_count) * chain->scratchFrames);
            chain->report.estimatedBytes = budget.estimate() - initialBytes;
            chain->scratch.resize(static_cast<size_t>(format.channel_count) * chain->scratchFrames);
            result = std::move(chain);
        }
        return true;
    }
};

AudioEngine::AudioEngine() : impl(std::make_unique<Impl>()) {}
AudioEngine::~AudioEngine() = default;

bool AudioEngine::setSlotBypassed(int number, bool value) {
    const std::lock_guard lock(impl->control);
    if (auto* chain = impl->published.load())
        for (auto& slot : chain->modules)
            if (slot->slotNumber == number) { slot->setBypassed(value); return true; }
    return false;
}

bool AudioEngine::setLiveControl(int number, const std::string& key, double value) {
    const std::lock_guard lock(impl->control);
    if (const auto* chain = impl->published.load()) {
        for (const auto& slot : chain->modules)
            if (slot->slotNumber == number) return slot->queueControl(key, value);
    }
    return false;
}

bool AudioEngine::prepare(double sampleRate, int maxBlockSize, int channelCount, std::string& error) {
    const std::lock_guard lock(impl->control);
    error.clear();
    if (!std::isfinite(sampleRate) || sampleRate <= 0.0 || maxBlockSize <= 0 ||
        (channelCount != 1 && channelCount != 2)) {
        impl->format = {};
        impl->publish(nullptr);
        error = "Expected a positive sample rate and block size, and one or two channels";
        return false;
    }
    impl->format = {sizeof(tonecoil_audio_config_v1), static_cast<uint32_t>(channelCount),
                    static_cast<uint32_t>(maxBlockSize), sampleRate};
    std::unique_ptr<Chain> chain;
    bool ready = false;
    try { ready = impl->build(impl->selection, chain, error); }
    catch (GraphBudget::Exceeded) { error = "Graph exceeds the processing budget"; }
    impl->publish(std::move(chain));
    return ready;
}

void AudioEngine::release() {
    const std::lock_guard lock(impl->control);
    impl->format = {};
    impl->publish(nullptr);
}

bool AudioEngine::setChain(std::vector<EffectModule> modules, std::string& error) {
    const std::lock_guard lock(impl->control);
    error.clear();
    std::unique_ptr<Chain> chain;
    try {
        if (!impl->build(modules, chain, error)) return false;
    } catch (GraphBudget::Exceeded) { error = "Graph exceeds the processing budget"; return false; }
    impl->publish(std::move(chain));
    impl->selection = std::move(modules);
    return true;
}

ChainReport AudioEngine::loadAvailableSlots(std::vector<EffectModule> modules, std::string& omissions,
                                            GraphBudget* graphBudget, Selection selection) {
    const std::lock_guard lock(impl->control);
    omissions.clear();
    std::unique_ptr<Chain> chain;
    try { impl->build(modules, chain, omissions, true, graphBudget); }
    catch (GraphBudget::Exceeded) {
        if (graphBudget) throw;
        omissions = "Graph exceeds the processing budget";
        return {};
    }
    auto report = chain ? std::move(chain->report) : ChainReport{};
    impl->publish(std::move(chain));
    if (selection == Selection::retain) impl->selection = std::move(modules);
    else impl->selection.clear();
    return report;
}

int AudioEngine::process(float* const* channels, int channelCount, int frameCount, DspProfile* profile) noexcept {
    if (frameCount <= 0 || (channelCount != 1 && channelCount != 2) ||
        channels == nullptr || channels[0] == nullptr || (channelCount == 2 && channels[1] == nullptr))
        return 0;

    impl->audioEpoch.fetch_add(1);
    auto* chain = impl->published.load();
    int fault = 0;
    if (chain != nullptr && chain->format.channel_count == static_cast<uint32_t>(channelCount)) {
        for (int offset = 0; offset < frameCount;) {
            const int count = std::min(frameCount - offset, chain->scratchFrames);
            float* block[2] = {channels[0] + offset, channelCount == 2 ? channels[1] + offset : nullptr};
            for (int c = 0; c < channelCount; ++c)
                for (int i = 0; i < count; ++i)
                    if (!std::isfinite(block[c][i])) block[c][i] = 0.0f;
            for (const auto& run : chain->runs) {
                const int slot = run->process(block, channelCount, count, chain->scratch.data(), profile);
                if (slot && chain->firstFault == 0) chain->firstFault = slot;
            }
            offset += count;
        }
        fault = chain->firstFault;
    }
    impl->audioEpoch.fetch_add(1);
    return fault;
}

} // namespace tonecoil
