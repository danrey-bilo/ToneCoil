#include "core/audio/ChannelConverter.h"
#include "core/audio/LocalAudioId.h"
#include "infrastructure/desktop/PluginProcessor.h"
#include "usecases/session/SignalFlow.h"
#include <algorithm>
#include <chrono>
#include <future>
#include <map>
#include <system_error>
#include <utility>

namespace tonecoil
{
namespace
{
PublishedAudio resolveAsset(const ChainSlot& slot, localAudio::Store& local, PackageLibrary& packages,
                            const std::atomic<bool>& stopping)
{
    const auto& id = slot.id;
    if (localAudio::isId(id.toRawUTF8()))
        return {.bytes = local.resolveBytes(id, &stopping), .neural = localAudio::hasNamPrefix(id.toRawUTF8())};

    auto published = packages.resolvePublishedAudio(id, &stopping, slot.revision);
    if (published.revision.isNotEmpty() && slot.version.isNotEmpty() && published.version != slot.version) return {};
    return published;
}

// The graph worker normally resolves in signal order. Overlap one different
// cold processor from the far end of this exact preset. Never create a helper
// for a warm chain or keep a thread when the request has finished.
std::future<void> prepareLastProcessor(const SessionChain& chain, PackageLibrary& packages,
                                      const std::atomic<bool>& cancelled)
{
    static const bool allowOverlap = std::thread::hardware_concurrency() >= 8;
    if (!allowOverlap || chain.size() < 2) return {};
    const ChainSlot* first = nullptr;
    const ChainSlot* last = nullptr;
    for (const auto& slot : chain) {
        if (!packages.needsCompilation(slot.id, slot.revision)) continue;
        if (!first) first = &slot;
        else if (first->id != slot.id) last = &slot;
    }
    if (!last) return {};
    // All instances in a DAW share one extra compilation at most. If busy,
    // preparation continues on the normal worker. The future joins on exit.
    try {
        return std::async(std::launch::async, [last, &packages, &cancelled] {
            static std::mutex gate;
            const std::unique_lock lock(gate, std::try_to_lock);
            if (lock && !cancelled.load()) packages.resolvePublishedAudio(last->id, &cancelled, last->revision);
        });
    } catch (const std::system_error&) {
        return {};
    }
}
}

bool PluginProcessor::RenderGraph::queueControl(int number,const std::string& key,double value)
{
    if (patch) return patchControl(number, key, value);
    if (!engine.setLiveControl(number,key,value)) return false;
    for (auto& module : modules)
        if (module.slotNumber == number) {
            if (value == 0. && (converter::isBuiltIn(module.effectId) || localAudio::isId(module.effectId)))
                module.controls.erase(key);
            else module.controls[key]=value;
            break;
        }
    return true;
}

std::unique_ptr<PluginProcessor::RenderGraph> PluginProcessor::buildGraph(
    GraphBudget& budget, const AudioFormat& spec, const SessionChain& slots, std::vector<i18n::Diagnostic>& warnings, bool& keepCurrent,
    bool explicitRouting, int firstSlotNumber, const std::vector<int>* slotNumbers)
{
    if (spec.rate <= 0.0 || spec.block <= 0 || spec.channels < 1 || slots.empty())
        return {};

    if (!slotNumbers && patch::active(slots)) return buildPatch(budget, spec, slots, explicitRouting, warnings, keepCurrent);

    std::vector<EffectModule> modules;
    PreparedPresentations presentations;
    modules.reserve(slots.size());
    std::map<std::tuple<juce::String, juce::String, juce::String>, PublishedAudio> assets;
    juce::StringArray missing;
    std::vector<std::shared_ptr<std::vector<float>>> branchBuffers;
    bool stereo = spec.inputs == 2;
    const auto placement = [&](const ChainSlot& slot) {
        if (explicitRouting && !stereo) return ChannelProcessing::mono;
        if (slot.channels == SlotChannels::left) return ChannelProcessing::left;
        if (slot.channels == SlotChannels::right) return ChannelProcessing::right;
        return ChannelProcessing::full;
    };
    for (size_t i = 0; i < slots.size(); ++i)
    {
        if (interruptBuild.load(std::memory_order_relaxed)) return {};
        const auto& slot = slots[i];
        const auto& id = slot.id;
        const auto number = slotNumbers ? (*slotNumbers)[i] : firstSlotNumber + static_cast<int>(i);
        const auto effectId = id.toStdString();
        if (converter::isBuiltIn(effectId)) {
            EffectModule conversion{.effectId = effectId, .slotNumber = number, .values = slot.values,
                .controls = slot.controls, .hostBypassed = slot.bypassed};
            if (signal::branchBoundary(slot)) {
                conversion.branchSide=slot.channels==SlotChannels::left ? 0 : 1;
                if (id==converter::splitId) {
                    budget.samples(spec.block);
                    branchBuffers.push_back(std::make_shared<std::vector<float>>(spec.block));
                }
                if (branchBuffers.empty()) return {};
                conversion.branchBuffer=branchBuffers.back();
                if (id==converter::sumId) branchBuffers.pop_back();
                stereo=true;
            } else if (explicitRouting) {
                const bool after = signal::stereoAfter(stereo, slot);
                if (after == stereo) conversion.channelProcessing = ChannelProcessing::direct;
                stereo = after;
            }
            modules.push_back(std::move(conversion));
            continue;
        }
        auto [it, first] = assets.try_emplace(std::make_tuple(id, slot.revision, slot.version));
        if (first) {
            it->second = resolveAsset(slot, localAssets, packages, interruptBuild);
            if (interruptBuild.load(std::memory_order_relaxed)) return {};
        }
        const auto& asset = it->second;
        if (!asset.program && !asset.bytes) {
            missing.addIfNotAlreadyThere(id);
            continue;
        }
        if (asset.presentation) presentations.emplace(number, asset.presentation);
        const auto feed = explicitRouting && slot.feed != ChannelFeed::module ? ChannelFeed::through : slot.feed;
        const auto lane = placement(slot);
        EffectModule effect{.effectId = effectId, .slotNumber = number, .values = slot.values,
            .controls = slot.controls, .hostBypassed = slot.bypassed, .feed = feed,
            .localFactory = localAudio::factory(asset.bytes, asset.neural, lane), .channelProcessing = lane,
            .assetRevision = asset.revision.toStdString(), .program = asset.program, .clock = &tempo};
        modules.push_back(std::move(effect));
    }
    if (!missing.isEmpty())
        warnings.push_back({"status.graphUnavailableModules", {}, {{"modules", missing.joinIntoString(", ")}}});
    if (modules.empty() || interruptBuild.load(std::memory_order_relaxed))
        return {};

    if (!slotNumbers && currentGraph && !currentGraph->patch && !currentGraph->omittedSlots && getFaultedSlot() == 0 && currentGraph->epoch == spec.epoch
        && currentGraph->generation == spec.generation && currentGraph->reset == spec.reset
        && currentGraph->explicitRouting == explicitRouting && missing.isEmpty()
        && std::equal(modules.begin(), modules.end(), currentGraph->modules.begin(), currentGraph->modules.end(),
                      [](const auto& a, const auto& b) { return a.effectId == b.effectId
                                                              && a.assetRevision == b.assetRevision
                                                              && a.slotNumber == b.slotNumber && a.values == b.values && a.controls == b.controls
                                                              && a.hostBypassed == b.hostBypassed && a.feed == b.feed
                                                              && a.branchSide == b.branchSide && a.channelProcessing == b.channelProcessing; }))
    {
        keepCurrent = true;
        return {};
    }

    auto graph = std::make_unique<RenderGraph>();
    graph->epoch = spec.epoch;
    graph->rate = spec.rate;
    graph->explicitRouting = explicitRouting;
    graph->tickScale = 100.0 * spec.rate / static_cast<double>(juce::Time::getHighResolutionTicksPerSecond());
    graph->modules = modules;
    // The comparison above only reads slot metadata.
    for (auto& module : graph->modules) module.localFactory = {};
    graph->presentations = std::move(presentations);
    std::string error;
    graph->stereoOnMono=spec.channels==1 && std::any_of(modules.begin(),modules.end(),[](const auto& m){ return converter::isBuiltIn(m.effectId); });
    if (graph->stereoOnMono) {
        budget.samples(2ull * spec.block);
        graph->stereoScratch.setSize(2,spec.block);
    }
    if (!graph->engine.prepare(spec.rate, spec.block, graph->stereoOnMono ? 2 : spec.channels, error))
    {
        warnings.push_back({"status.graphDisabled", {}, {{"reason", juce::String::fromUTF8(error.c_str())}}});
        return {};
    }
    if (interruptBuild.load(std::memory_order_relaxed)) return {};
    graph->report = graph->engine.loadAvailableSlots(std::move(modules), error, &budget, AudioEngine::Selection::discard);
    if (!error.empty()) {
        graph->omittedSlots = true;
        warnings.push_back({"status.graphIncompatibleSlots", {}, {{"reason", juce::String::fromUTF8(error.c_str())}}});
    }
    return graph;
}

void PluginProcessor::publish(std::unique_ptr<RenderGraph> next)
{
    published.store(next.get());
    if (currentGraph)
        retiredGraphs.push_back(std::move(currentGraph));
    currentGraph = std::move(next);
}

void PluginProcessor::runWorker()
{
    for (;;)
    {
        // Release retired DSP outside the control lock.
        std::erase_if(retiredGraphs, [this](const auto& graph) {
            // Read in handoff order. A fade target can survive several newer publications.
            return graph.get() != inCallback.load() && graph.get() != fadingTo.load() && graph.get() != playing.load();
        });

        auto work = takeGraphWork();
        if (!work) {
            if (stopping) return;
            continue;
        }
        if (work->scanLibrary) {
            scanLibrary(work->imports, !work->prepareAudio);
            panelUpdates.sendChangeMessage();
        }
        if (!work->prepareAudio || stopping || work->request != graphRequest) continue;
        applyPreparedGraph(*work, prepareGraph(*work));
        panelUpdates.sendChangeMessage();
    }
}

std::optional<PluginProcessor::GraphWork> PluginProcessor::takeGraphWork()
{
    std::unique_lock lock(control);
    const auto ready = [this] { return stopping || needsGraph || needsScan || discoverCatalog || resetRequested.load() != format.reset; };
    // A host reset can originate on the audio thread, without acquiring control.
    if (!wake.wait_for(lock, std::chrono::milliseconds(retiredGraphs.empty() ? 100 : 25), ready))
        return {};
    if (stopping) return {};
    if (needsGraph && !needsScan && prepareAfter > std::chrono::steady_clock::now()) {
        const auto due = prepareAfter;
        const auto request = graphRequest.load();
        if (wake.wait_until(lock, due, [this, request] {
                return stopping || needsScan || graphRequest.load() != request || resetRequested.load() != format.reset;
            })) return {};
    }
    const auto reset = resetRequested.load();
    if (reset != format.reset) {
        format.reset = reset;
        requestGraphLocked();
    }
    const bool scan = needsScan || (!needsGraph && discoverCatalog);
    if (scan) discoverCatalog = false;
    if (scan && !needsGraph) interruptDiscovery.store(false);
    if (needsGraph) interruptBuild.store(false);
    GraphWork work{format, state.chain, {}, graphRequest, inspectedInstance, state.explicitRouting, scan,
                   needsGraph, refreshOnly};
    needsScan = false;
    needsGraph = false;
    refreshOnly = false;
    work.imports.swap(pendingImports);
    return work;
}

bool PluginProcessor::canKeepPatch(const GraphWork& work)
{
    if (!work.refresh || !currentGraph || !currentGraph->patch || currentGraph->omittedSlots || getFaultedSlot()
        || currentGraph->epoch != work.target.epoch || currentGraph->reset != work.target.reset
        || currentGraph->generation != work.target.generation) return false;
    const auto& options = currentGraph->report.options;
    for (int i = 0; i < static_cast<int>(work.chain.size()); ++i) {
        const auto& slot = work.chain[i];
        if (patch::internal(slot.id) || converter::isBuiltIn(slot.id.toRawUTF8())) continue;
        const auto found = std::ranges::find(state.library, slot.id, &InstalledEffect::id);
        if (found == state.library.end()) return false;
        if (localAudio::isId(slot.id.toRawUTF8())) continue;
        const auto old = std::ranges::find(options, i+1, &SlotOptions::number);
        if (old == options.end()) return false;
        if (old->assetRevision != found->revision.toStdString()) return false;
    }
    return true;
}

PluginProcessor::PreparedGraph PluginProcessor::prepareGraph(const GraphWork& work)
{
    PreparedGraph prepared;
    try {
        if (work.target.rate > 0) {
            if (canKeepPatch(work)) {
                prepared.keepCurrent = true;
                return prepared;
            }
            if (interruptBuild.load(std::memory_order_relaxed)) return prepared;
            auto preparation = prepareLastProcessor(work.chain, packages, interruptBuild);
            GraphBudget budget;
            prepared.graph = buildGraph(budget, work.target, work.chain, prepared.warnings, prepared.keepCurrent, work.explicitRouting);
            if (auto* graph = prepared.graph.get()) {
                graph->generation = work.target.generation;
                graph->reset = work.target.reset;
                graph->omittedSlots |= !prepared.warnings.empty();
                graph->permitTransition = !work.scanLibrary && !graph->omittedSlots;
                const int latency = graph->report.latencySamples;
                if (latency > GraphBudget::maxLatency) throw GraphBudget::Exceeded{};
                budget.samples(2ull * latency);
                graph->report.estimatedBytes = budget.estimate();
                if (latency) {
                    graph->dryDelay.setSize(2, latency);
                    graph->dryDelay.clear();
                }
            }
        } else if (work.inspection != 0) {
            inspectWithoutAudio(work, prepared);
        }
    } catch (GraphBudget::Exceeded) {
        prepared.graph.reset();
        prepared.keepCurrent = !work.scanLibrary && currentGraph && currentGraph->epoch == work.target.epoch
            && currentGraph->reset == work.target.reset;
        prepared.warnings = {{"status.graphBudget"}};
    } catch (const std::exception& error) {
        prepared.graph.reset();
        prepared.keepCurrent = currentGraph && !work.scanLibrary && currentGraph->epoch == work.target.epoch
            && currentGraph->reset == work.target.reset;
        prepared.warnings = {{"status.graphPreparationFailed", {}, {{"reason", juce::String::fromUTF8(error.what())}}}};
    }
    return prepared;
}

void PluginProcessor::updateRevisionIssues(const SessionChain& slots, const PreparedPresentations& presentations)
{
    state.revisionIssues.clear();
    bool missing = false;
    for (int i = 0; i < static_cast<int>(slots.size()); ++i) {
        const auto& slot = slots[i];
        if (converter::isBuiltIn(slot.id.toRawUTF8()) || patch::internal(slot.id)
            || localAudio::isId(slot.id.toRawUTF8())) continue;
        const bool legacy = slot.revision.isEmpty();
        const auto found = std::ranges::find(state.library, slot.id, &InstalledEffect::id);
        const bool installed = found != state.library.end();
        const auto options = std::ranges::find(state.options, i+1, &SlotOptions::number);
        const bool available = options != state.options.end();
        const bool same = installed && found->revision == slot.revision && found->version == slot.version;
        if (!legacy && same && (available || !state.audioGraphReady)) continue;

        // A DAW can restore and render a session before the editor requests its library.
        const auto entry = presentations.find(i + 1);
        const bool retained = !legacy && available && entry != presentations.end()
            && entry->second->id == slot.id && entry->second->version == slot.version
            && entry->second->revision == slot.revision && options->effectId == slot.id.toStdString()
            && options->assetRevision == slot.revision.toStdString();
        if (retained && !state.libraryReady) continue;
        state.revisionIssues.push_back({slot.instance, slot.version, installed ? found->version : juce::String{},
            slot.revision, installed ? found->revision : juce::String{}, legacy, retained,
            retained ? entry->second : nullptr});
        missing |= !legacy && !retained;
    }
    if (missing) state.audioWarnings.push_back({"status.releaseMissing"});
}

void PluginProcessor::inspectWithoutAudio(const GraphWork& work, PreparedGraph& prepared)
{
    const auto slot = std::ranges::find(work.chain, work.inspection, &ChainSlot::instance);
    if (slot == work.chain.end()) return;

    const auto number = static_cast<int>(slot - work.chain.begin()) + 1;
    if (slot->id == patch::mixId) {
        prepared.offlineOptions.push_back(patch::mixerOptions(*slot, number));
    } else if (!patch::internal(slot->id)) {
        // Some defaults are available only after preparing an instance.
        bool keepCurrent = false;
        GraphBudget budget;
        auto preview = buildGraph(budget, {48000.0, 256, 2, work.target.epoch}, {*slot}, prepared.warnings, keepCurrent, false, number);
        if (preview) {
            prepared.offlineOptions = std::move(preview->report.options);
            prepared.offlinePresentations = std::move(preview->presentations);
        }
    }
}

void PluginProcessor::updateActiveEffects()
{
    state.playingInstances.clear();
    if (currentGraph && !currentGraph->omittedSlots) {
        for (const auto& option : state.options) {
            if (option.bypassed || !currentGraph->reachesOutput(option.number)
                || !juce::isPositiveAndBelow(option.number-1, static_cast<int>(state.chain.size()))) continue;
            const auto& slot = state.chain[option.number-1];
            if (!slot.bypassed && slot.feed == ChannelFeed::module && !patch::internal(slot.id)
                && !converter::isBuiltIn(slot.id.toRawUTF8()) && !localAudio::isId(slot.id.toRawUTF8()))
                state.playingInstances.push_back(slot.instance);
        }
    }
}

void PluginProcessor::applyPreparedGraph(const GraphWork& work, PreparedGraph prepared)
{
    int latency = 0;
    {
        std::lock_guard lock(control);
        if (work.request != graphRequest || work.target.reset != resetRequested.load() || stopping) return;
        const bool failed = std::ranges::any_of(prepared.warnings, [](const auto& issue) {
            return issue.message == "status.graphBudget" || issue.message == "status.graphPreparationFailed"
                || issue.message == "status.graphDisabled";
        });
        auto* destination = failed ? nullptr : prepared.keepCurrent ? currentGraph.get() : prepared.graph.get();
        bool replayed = true;
        for (size_t i = 0; destination && i < work.chain.size(); ++i) {
            if (const auto it = pendingLive.find(work.chain[i].instance); it != pendingLive.end())
                for (const auto& [key, value] : it->second)
                    if (!destination->queueControl(static_cast<int>(i) + 1, key, value)) replayed = false;
        }
        pendingLive.clear();
        if (!replayed) {
            requestGraphLocked();
            return;
        }

        if (!prepared.keepCurrent) publish(std::move(prepared.graph));
        publishedRequest = failed ? 0 : work.request;
        state.audioGraphReady = work.target.rate > 0;
        state.completedOfflineInspection = state.audioGraphReady ? 0 : work.inspection;
        state.options = !failed && currentGraph ? currentGraph->report.options : std::move(prepared.offlineOptions);
        latency = currentGraph ? currentGraph->report.latencySamples : 0;
        tailSeconds.store(currentGraph ? currentGraph->report.tailSeconds : 0.0);
        state.audioWarnings = std::move(prepared.warnings);
        state.latencySamples = latency;
        state.graphBytes = currentGraph ? currentGraph->report.estimatedBytes : 0;
        if (!failed || !currentGraph) state.playingPreset = currentGraph ? state.presetName : juce::String{};
        if (!failed) updateRevisionIssues(work.chain, currentGraph ? currentGraph->presentations : prepared.offlinePresentations);
        else state.revisionIssues.clear();
        updateActiveEffects();
        // A newly opened project must never substitute another version or silently export DI.
        const bool blocked = state.audioGraphReady && std::ranges::any_of(state.revisionIssues, [&](const auto& issue) {
            if (issue.legacy || issue.retained) return false;
            const auto slot = std::ranges::find(work.chain, issue.instance, &ChainSlot::instance);
            return slot != work.chain.end() && !slot->bypassed;
        });
        if (blocked) {
            state.playingPreset.clear();
            state.audioWarnings.insert(state.audioWarnings.begin(), {"status.graphRenderBlocked"});
        }
        blockedPlayback.store(blocked || (failed && !currentGraph));
        silentExport.store(failed || blocked || exportTimedOut);
        ++state.revision;
    }
    setLatencySamples(latency);
    {
        std::lock_guard lock(control);
        appliedRequest.store(work.request);
        resetApplied.store(work.target.reset);
    }
    graphReady.notify_all();
}
}
