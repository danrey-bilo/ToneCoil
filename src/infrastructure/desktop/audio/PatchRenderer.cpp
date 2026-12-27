#include "infrastructure/desktop/PluginProcessor.h"
#include "usecases/session/SignalFlow.h"
#include <algorithm>
#include <utility>

namespace tonecoil
{
struct PluginProcessor::PatchRenderer
{
    struct Cable {
        int source = -1, delay = 0, cursor = 0;
        juce::AudioBuffer<float> history;
        std::atomic<float> level{1.f};
        juce::SmoothedValue<float> gain{1.f};

        void prepare(double rate, int compensation, float initial) {
            delay = compensation;
            if (delay) { history.setSize(2, delay); history.clear(); }
            level.store(initial);
            gain.reset(rate, .012);
            gain.setCurrentAndTargetValue(initial);
        }

        void sum(const juce::AudioBuffer<float>& input, juce::AudioBuffer<float>& output, int frames) noexcept {
            gain.setTargetValue(level.load(std::memory_order_relaxed));
            if (delay == 0 && !gain.isSmoothing()) {
                for (int c = 0; c < 2; ++c) output.addFrom(c, 0, input, c, 0, frames, gain.getCurrentValue());
                return;
            }
            const auto src = input.getArrayOfReadPointers();
            const auto dst = output.getArrayOfWritePointers();
            if (delay == 0) {
                for (int i = 0; i < frames; ++i) {
                    const float weight = gain.getNextValue();
                    for (int c = 0; c < 2; ++c) dst[c][i] += weight * src[c][i];
                }
                return;
            }

            const auto ring = history.getArrayOfWritePointers();
            for (int i = 0; i < frames; ++i) {
                const float weight = gain.getNextValue();
                for (int c = 0; c < 2; ++c) {
                    dst[c][i] += weight * ring[c][cursor];
                    ring[c][cursor] = src[c][i];
                }
                if (++cursor == delay) cursor = 0;
            }
        }
    };
    struct Stage {
        std::vector<int> rows;
        std::unique_ptr<RenderGraph> chain;
        std::array<Cable, patch::maxPorts> inputs;
        int count = 0, latency = 0;
        double tail = 0.;
        bool stereo = false, audible = false, connected = false;
        juce::AudioBuffer<float> audio;
    };
    std::vector<std::unique_ptr<Stage>> stages;
    std::vector<int> slotStage;
    int block = 0, output = 0;
};

std::unique_ptr<PluginProcessor::RenderGraph> PluginProcessor::buildPatch(
    GraphBudget& budget, const AudioFormat& spec, const SessionChain& slots, bool explicitRouting,
    std::vector<i18n::Diagnostic>& warnings, bool& keepCurrent)
{
    const auto invalid = [&](juce::String detailId) -> std::unique_ptr<RenderGraph> {
        keepCurrent = currentGraph && currentGraph->epoch == spec.epoch;
        warnings = {{"status.graphPreparationFailed", {}, {}, std::move(detailId)}};
        return {};
    };
    std::vector<int> sorted;
    if (auto error = patch::validate(slots, &sorted); error.isNotEmpty()) return invalid(std::move(error));
    auto graph = std::make_unique<RenderGraph>();
    graph->epoch = spec.epoch;
    graph->rate = spec.rate;
    graph->tickScale = 100. * spec.rate / static_cast<double>(juce::Time::getHighResolutionTicksPerSecond());
    graph->patch = std::make_shared<PatchRenderer>();
    auto& plan = *graph->patch;
    plan.block = spec.block;
    plan.stages.push_back(std::make_unique<PatchRenderer::Stage>());
    plan.stages[0]->stereo = spec.inputs == 2;
    plan.stages[0]->connected = true;
    budget.samples(2ull * spec.block);
    plan.stages[0]->audio.setSize(2, spec.block);
    plan.slotStage.resize(slots.size());
    std::map<int,int> stageForKey{{0, 0}};
    std::map<int,int> uses;
    for (const auto& slot : slots)
        for (auto src : slot.wiring.inputs) ++uses[src.node];

    // Keep unbranched runs in one serial engine.
    for (int row : sorted) {
        const auto& slot = slots[row];
        const auto src = slot.wiring.inputs.front();
        int stageIndex = 0;
        if (!patch::internal(slot.id) && src.node > 0 && uses[src.node] == 1) {
            const int parent = stageForKey.at(src.node);
            const auto& upstream = slots[plan.stages[parent]->rows.back()];
            if (!patch::internal(upstream.id)) stageIndex = parent;
        }
        if (!stageIndex) {
            stageIndex = static_cast<int>(plan.stages.size());
            auto stage = std::make_unique<PatchRenderer::Stage>();
            stage->count = static_cast<int>(slot.wiring.inputs.size());
            for (int p = 0; p < stage->count; ++p) {
                const int key = slot.wiring.inputs[p].node;
                stage->inputs[p].source = key < 0 ? -1 : stageForKey.at(key);
            }
            plan.stages.push_back(std::move(stage));
        }
        plan.stages[stageIndex]->rows.push_back(row);
        plan.slotStage[row] = stageIndex;
        stageForKey[slot.wiring.key] = stageIndex;
    }
    plan.output = plan.slotStage.back();
    plan.stages[plan.output]->audible = true;
    for (int i = static_cast<int>(plan.stages.size()) - 1; i > 0; --i) {
        const auto& stage = *plan.stages[i];
        if (stage.audible)
            for (int p = 0; p < stage.count; ++p)
                if (stage.inputs[p].source >= 0) plan.stages[stage.inputs[p].source]->audible = true;
    }
    std::int64_t delaySamples = 0;
    for (size_t i = 1; i < plan.stages.size(); ++i) {
        if (interruptBuild.load(std::memory_order_relaxed)) return {};
        auto& stage = *plan.stages[i];
        const auto& first = slots[stage.rows.front()];
        budget.samples(2ull * spec.block);
        stage.audio.setSize(2, spec.block);
        for (int p = 0; p < stage.count; ++p) {
            if (stage.inputs[p].source < 0) continue;
            const auto& upstream = *plan.stages[stage.inputs[p].source];
            stage.connected |= upstream.connected;
            stage.latency = std::max(stage.latency, upstream.latency);
            stage.tail = std::max(stage.tail, upstream.tail);
            stage.stereo |= upstream.stereo;
        }
        for (int p = 0; p < stage.count; ++p) {
            auto& cable = stage.inputs[p];
            if (cable.source < 0) continue;
            const int diff = stage.latency - plan.stages[cable.source]->latency;
            delaySamples += 2LL * diff;
            if (delaySamples > 32LL * 1024 * 1024) return invalid("status.graphDelayLimit");
            budget.samples(2ull * diff);
            const auto level = first.controls.find(patch::gainKeys[p]);
            const float gain = first.id != patch::mixId ? 1.f : level != first.controls.end()
                ? static_cast<float>(level->second) : 1.f / stage.count;
            cable.prepare(spec.rate, diff, gain);
        }
        if (first.id == patch::mixId) {
            graph->report.options.push_back(patch::mixerOptions(first, stage.rows.front() + 1));
        } else if (!patch::internal(first.id)) {
            AudioFormat target = spec;
            target.inputs = stage.stereo ? 2 : 1;
            target.channels = 2;
            SessionChain segment;
            std::vector<int> numbers;
            segment.reserve(stage.rows.size());
            numbers.reserve(stage.rows.size());
            for (int row : stage.rows) {
                const auto& slot = slots[row];
                segment.push_back(slot);
                numbers.push_back(row + 1);
                if (explicitRouting) stage.stereo = signal::stereoAfter(stage.stereo, slot);
                else if (signal::branchBoundary(slot)) stage.stereo = true;
            }
            bool reuse = false;
            stage.chain = buildGraph(budget, target, segment, warnings, reuse, explicitRouting, 1, &numbers);
            if (stage.chain) {
                const auto& report = stage.chain->report;
                if (report.latencySamples < 0 || stage.latency > std::numeric_limits<int>::max() - report.latencySamples)
                    return invalid("status.graphInvalidLatency");
                stage.latency += report.latencySamples;
                stage.tail += report.tailSeconds;
                graph->report.options.insert(graph->report.options.end(), report.options.begin(), report.options.end());
                graph->presentations.merge(stage.chain->presentations);
            }
        }
    }
    std::ranges::sort(graph->report.options, {}, &SlotOptions::number);
    graph->report.latencySamples = plan.stages[plan.output]->latency;
    graph->report.tailSeconds = plan.stages[plan.output]->tail;
    return graph;
}

int PluginProcessor::RenderGraph::renderPatch(juce::AudioBuffer<float>& buffer, int channels, DspProfile* profile) noexcept
{
    auto& plan = *patch;
    int firstFault = 0;
    for (int start = 0; start < buffer.getNumSamples(); start += plan.block) {
        const int frames = std::min(plan.block, buffer.getNumSamples() - start);
        auto& input = plan.stages[0]->audio;
        for (int c = 0; c < 2; ++c) input.copyFrom(c, 0, buffer, std::min(c, channels - 1), start, frames);
        for (size_t i = 1; i < plan.stages.size(); ++i) {
            auto& stage = *plan.stages[i];
            if (!stage.audible) continue;
            stage.audio.clear(0, frames);
            for (int p = 0; p < stage.count; ++p) {
                auto& cable = stage.inputs[p];
                if (cable.source >= 0) cable.sum(plan.stages[cable.source]->audio, stage.audio, frames);
            }
            if (stage.chain) {
                const int fault = stage.chain->engine.process(stage.audio.getArrayOfWritePointers(), 2, frames, profile);
                if (!firstFault) firstFault = fault;
            }
        }
        const auto& output = plan.stages[plan.output]->audio;
        for (int c = 0; c < channels; ++c) buffer.copyFrom(c, start, output, c, 0, frames);
        if (channels == 1) {
            buffer.applyGain(0, start, frames, .5f);
            buffer.addFrom(0, start, output, 1, 0, frames, .5f);
        }
    }
    return firstFault;
}

bool PluginProcessor::RenderGraph::patchControl(int number, const std::string& key, double value)
{
    if (number < 1 || number > static_cast<int>(patch->slotStage.size())) return false;
    auto& stage = *patch->stages[patch->slotStage[number-1]];
    if (stage.chain) return stage.chain->queueControl(number, key, value);
    for (int p = 0; p < stage.count; ++p) if (key == tonecoil::patch::gainKeys[p]) {
        stage.inputs[p].level.store(static_cast<float>(value), std::memory_order_relaxed);
        return true;
    }
    return false;
}
bool PluginProcessor::RenderGraph::reachesOutput(int number) const
{
    if (!patch) return true;
    if (number < 1 || number > static_cast<int>(patch->slotStage.size())) return false;
    const auto& stage = *patch->stages[patch->slotStage[number-1]];
    return stage.connected && stage.audible;
}

bool PluginProcessor::RenderGraph::bypass(int number, bool bypassed)
{
    if (!patch) return engine.setSlotBypassed(number, bypassed);
    if (number < 1 || number > static_cast<int>(patch->slotStage.size())) return false;
    auto& stage = *patch->stages[patch->slotStage[number-1]];
    return stage.chain && stage.chain->bypass(number, bypassed);
}
}
