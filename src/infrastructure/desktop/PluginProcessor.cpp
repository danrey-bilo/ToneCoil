#include "PluginProcessor.h"
#include <algorithm>

namespace tonecoil
{
PluginProcessor::PluginProcessor()
    : PluginProcessor(PackageLibrary{})
{
}

PluginProcessor::PluginProcessor(PackageLibrary library, InputMode input)
    : AudioProcessor(BusesProperties().withInput("Input", input == InputMode::guitar
                                          ? juce::AudioChannelSet::mono() : juce::AudioChannelSet::stereo(), true)
                                      .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      inputMode(input),
      state{.inputChannels = input == InputMode::guitar ? 1 : 2, .explicitRouting = true},
      packages(std::move(library)),
      localAssets(packages.presetDirectory().getSiblingFile("LocalAudio"))
{
    registerParameters();
    worker = std::thread([this] { runWorker(); });
}

PluginProcessor::~PluginProcessor()
{
    catalogScanner.requestStop();
    {
        std::lock_guard lock(control);
        stopping = true;
        interruptDiscovery.store(true);
        interruptBuild.store(true);
    }
    wake.notify_one();
    graphReady.notify_all();
    worker.join();
}

bool PluginProcessor::isBusesLayoutSupported(const BusesLayout& layout) const
{
    const auto valid = [this](const juce::AudioChannelSet& set) {
        return set == juce::AudioChannelSet::mono() || set == juce::AudioChannelSet::stereo()
            || (wrapperType == wrapperType_Standalone && set.isDisabled());
    };
    if (inputMode == InputMode::guitar && layout.getMainInputChannelSet().size() > 1) return false;
    return valid(layout.getMainInputChannelSet()) && valid(layout.getMainOutputChannelSet())
        && (layout.getMainInputChannelSet().size() + layout.getMainOutputChannelSet().size() > 0);
}

void PluginProcessor::requestGraphLocked(bool refresh)
{
    interruptDiscovery.store(true);
    interruptBuild.store(true);
    prepareAfter = {};
    exportTimedOut = false;
    refreshOnly = refresh && (state.audioGraphReady || refreshOnly);
    needsProcessing.store(!state.chain.empty());
    pendingLive.clear(); // The next snapshot includes the latest values.
    ++graphRequest;
    state.audioGraphReady = false;
    state.completedOfflineInspection = 0;
    ++state.revision;
    needsGraph = true;
    wake.notify_one();
}

void PluginProcessor::reset()
{
    // The old ABI has no reset function. Prepare fresh DSP away from the calling thread.
    resetRequested.fetch_add(1);
    interruptDiscovery.store(true);
    wake.notify_one();
}

void PluginProcessor::retryGraph()
{
    std::lock_guard lock(control);
    ++format.generation;
    requestGraphLocked();
}

bool PluginProcessor::useInstalledVersion(std::uint64_t instance, const juce::String& expectedRevision)
{
    {
        std::lock_guard lock(control);
        const auto slot = std::ranges::find(state.chain, instance, &ChainSlot::instance);
        if (slot == state.chain.end()) return false;
        const auto installed = std::ranges::find(state.library, slot->id, &InstalledEffect::id);
        if (installed == state.library.end() || installed->revision.isEmpty()
            || (expectedRevision.isNotEmpty() && expectedRevision != installed->revision)) return false;
        if (slot->revision == installed->revision && slot->version == installed->version) return true;
        slot->revision = installed->revision;
        slot->version = installed->version;
        state.options.clear();
        ++state.presetEdits;
        ++format.generation;
        requestGraphLocked();
    }
    notifyHostOfStateChange();
    return true;
}

void PluginProcessor::notifyHostOfStateChange()
{
    updateHostDisplay(ChangeDetails{}.withNonParameterStateChanged(true));
}

void PluginProcessor::prepareToPlay(double rate, int block)
{
    std::lock_guard lock(control);
    // A DAW may give a zero or oversized block hint. The callback slices larger buffers.
    block = std::clamp(block, 1, 16384);
    state.inputChannels = getTotalNumInputChannels();
    state.outputChannels = getTotalNumOutputChannels();
    format = { rate, block, std::max(state.inputChannels, state.outputChannels), ++audioEpoch, state.inputChannels };
    finishTransition(nullptr);
    firstBlock = true;
    transitionFrames = juce::jlimit(1, 2048, juce::roundToInt(rate * .005));
    dryScratch.setSize(2, std::clamp(block, 1, 16384));
    transitionScratch.setSize(2, dryScratch.getNumSamples());
    bypassMix.reset(transitionFrames);
    bypassMix.setCurrentAndTargetValue(0.f);
    recallTrims.store(false);
    if (state.inputChannels > state.outputChannels)
        inputScratch.setSize(state.inputChannels, std::max(1, block));
    meterChannels.store(state.inputChannels | (state.outputChannels << 4), std::memory_order_relaxed);
    for (int side = 0; side < 2; ++side) {
        trimRamps[(size_t)side].reset(rate, .012);
        trimRamps[(size_t)side].setCurrentAndTargetValue(juce::Decibels::decibelsToGain(trimDb(side), minTrimDb));
    }
    for (auto& peak : pendingPeaks) peak.store(0.0f, std::memory_order_relaxed);
    tunerMonitorGain.reset(rate, .012);
    tunerMonitorGain.setCurrentAndTargetValue(isTuningSilently() ? 0.f : 1.f);
    resetTunerWindow();
    tunerChannel = 0;
    tunerStride = juce::jmax(1, juce::roundToInt(rate / 8000.0));
    tunerRate = rate / tunerStride;
    // Overlap windows to keep fresh samples ready for the 30 Hz tuner.
    tunerHop = juce::jmax(1, juce::roundToInt(tunerRate * .025));
    requestGraphLocked();
}

void PluginProcessor::releaseResources()
{
    std::lock_guard lock(control);
    format = { 0.0, 0, 0, ++audioEpoch };
    finishTransition(nullptr);
    meterChannels.store(0, std::memory_order_relaxed);
    dspLoadPercent.store(-1.0f, std::memory_order_relaxed);
    requestGraphLocked();
}


bool PluginProcessor::readPanelState(PanelState& previous) const
{
    std::lock_guard lock(control);
    if (previous.revision == state.revision)
        return false;
    previous = state;
    if (exportTimedOut) previous.audioWarnings.push_back({"status.graphTimeout"});
    previous.sampleRate = format.rate;
    previous.presetDirty = presetChangedLocked();
    return true;
}

void PluginProcessor::inspectSlot(std::uint64_t instance)
{
    std::lock_guard lock(control);
    if (inspectedInstance == instance) return;
    inspectedInstance = instance;
    if (format.rate <= 0) requestGraphLocked();
}

void PluginProcessor::importLocalAudio(juce::File file)
{
    importLocalAudio(juce::Array<juce::File>{std::move(file)});
}

void PluginProcessor::importLocalAudio(juce::Array<juce::File> files)
{
    if (files.isEmpty()) return;
    std::lock_guard lock(control);
    state.operationStatus = {{"status.processing"}};
    pendingImports.push_back(std::move(files));
    needsScan = true;
    requestGraphLocked(true);
}

void PluginProcessor::refreshCatalog()
{
    std::lock_guard lock(control);
    discoverCatalog = true;
    wake.notify_one();
}

void PluginProcessor::refreshLibrary()
{
    std::lock_guard lock(control);
    // Refreshing immutable factory devices or content-addressed user audio doesn't change a healthy graph.
    if (state.audioGraphReady && currentGraph && !getFaultedSlot() && state.audioWarnings.empty()) {
        discoverCatalog = true;
        wake.notify_one();
    } else {
        needsScan = true;
        requestGraphLocked(true);
    }
}
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new tonecoil::PluginProcessor();
}
