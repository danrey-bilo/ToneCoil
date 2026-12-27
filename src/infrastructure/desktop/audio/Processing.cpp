#include "infrastructure/desktop/PluginProcessor.h"
#include <algorithm>
#include <chrono>
#include <cmath>

namespace tonecoil
{
void PluginProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    processAudio(buffer, nullptr);
}

void PluginProcessor::processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    processAudio(buffer, nullptr, true);
}

void PluginProcessor::processProfiledBlock(juce::AudioBuffer<float>& buffer, DspProfile& profile)
{
    processAudio(buffer, &profile);
}

bool PluginProcessor::waitForGraph()
{
    const auto ready = [this] {
        return appliedRequest.load() == graphRequest.load() && resetApplied.load() == resetRequested.load();
    };
    if (ready()) return !silentExport.load();
    std::unique_lock lock(control);
    if (exportTimedOut) return false;
    if (!graphReady.wait_for(lock, std::chrono::seconds(30), [&] { return stopping || ready(); })) {
        exportTimedOut = true;
        silentExport.store(true);
        ++state.revision;
        return false;
    }
    return !stopping && !silentExport.load();
}

void PluginProcessor::processAudio(juce::AudioBuffer<float>& buffer, DspProfile* profile, bool bypassed)
{
    juce::ScopedNoDenormals noDenormals;
    tempo.beginBlock();
    const int inputs = std::min(buffer.getNumChannels(), getTotalNumInputChannels());
    const int outputs = std::min(buffer.getNumChannels(), getTotalNumOutputChannels());
    const bool live = !isNonRealtime();
    if (isInputMuted() || (!live && !waitForGraph()) || blockedPlayback.load()
        || dryScratch.getNumSamples() == 0) {
        for (int c = 0; c < outputs; ++c) buffer.clear(c, 0, buffer.getNumSamples());
        if (live) trimRamps[1].setCurrentAndTargetValue(0.f);
        finishTransition(nullptr);
        dspLoadPercent.store(live ? 0.f : -1.f, std::memory_order_relaxed);
        return;
    }
    if (recallTrims.exchange(false) && (!live || firstBlock))
        for (int side = 0; side < 2; ++side)
            trimRamps[side].setCurrentAndTargetValue(juce::Decibels::decibelsToGain(trimDb(side), minTrimDb));
    if (firstBlock || !live) bypassMix.setCurrentAndTargetValue(bypassed ? 1.f : 0.f);
    else bypassMix.setTargetValue(bypassed ? 1.f : 0.f);
    // Keep host input-only channels read-only and use fixed scratch even for oversized host blocks.
    const int capacity = dryScratch.getNumSamples();
    for (int start = 0; start < buffer.getNumSamples();) {
        int n = std::min(capacity, buffer.getNumSamples() - start);
        if (transitionLeft > 0) n = std::min(n, transitionLeft);
        if (inputs > outputs) {
            for (int c = 0; c < inputs; ++c) inputScratch.copyFrom(c, 0, buffer, c, start, n);
            juce::AudioBuffer<float> chunk(inputScratch.getArrayOfWritePointers(), inputs, n);
            processChannels(chunk, inputs, outputs, profile, bypassed);
            for (int c = 0; c < outputs; ++c) buffer.copyFrom(c, start, chunk, c, 0, n);
        } else {
            juce::AudioBuffer<float> chunk(buffer.getArrayOfWritePointers(), outputs, start, n);
            processChannels(chunk, inputs, outputs, profile, bypassed);
        }
        start += n;
        firstBlock = false;
    }
}

int PluginProcessor::RenderGraph::render(juce::AudioBuffer<float>& buffer,int channels,DspProfile* profile) noexcept
{
    if (patch) return renderPatch(buffer, channels, profile);
    if (!stereoOnMono || channels!=1)
        return engine.process(buffer.getArrayOfWritePointers(),channels,buffer.getNumSamples(),profile);
    int firstFault=0;
    for (int start=0; start<buffer.getNumSamples(); start+=stereoScratch.getNumSamples()) {
        const int n=std::min(stereoScratch.getNumSamples(),buffer.getNumSamples()-start);
        for (int c=0;c<2;++c) stereoScratch.copyFrom(c,0,buffer,0,start,n);
        const int fault=engine.process(stereoScratch.getArrayOfWritePointers(),2,n,profile);
        if (!firstFault) firstFault=fault;
        buffer.copyFrom(0,start,stereoScratch.getReadPointer(0),n,.5f);
        buffer.addFrom(0,start,stereoScratch.getReadPointer(1),n,.5f);
    }
    return firstFault;
}

void PluginProcessor::RenderGraph::captureDry(const juce::AudioBuffer<float>& input,
                                              juce::AudioBuffer<float>& dry, int inputs, int outputs) noexcept
{
    const int delay = dryDelay.getNumSamples();
    const auto destination = dry.getArrayOfWritePointers();
    const auto* const* source = input.getArrayOfReadPointers();
    const auto history = dryDelay.getArrayOfWritePointers();
    for (int i = 0; i < input.getNumSamples(); ++i) {
        for (int c = 0; c < outputs; ++c) {
            float value = inputs == 0 ? 0.f : source[std::min(c, inputs-1)][i];
            if (inputs == 2 && outputs == 1) value = .5f * (source[0][i] + source[1][i]);
            if (!std::isfinite(value)) value = 0.f;
            destination[c][i] = delay ? std::exchange(history[c][dryHead], value) : value;
        }
        if (delay && ++dryHead == delay) dryHead = 0;
    }
}

void PluginProcessor::finishTransition(RenderGraph* graph) noexcept
{
    playing.store(graph);
    fadingTo.store(nullptr);
    transitionLeft = 0;
}

int PluginProcessor::renderLive(RenderGraph& graph, juce::AudioBuffer<float>& buffer, int channels, DspProfile* profile)
{
    auto* previous = playing.load();
    if (previous == nullptr || previous == &graph || !graph.permitTransition
        || previous->epoch != graph.epoch || previous->reset != graph.reset) {
        finishTransition(&graph);
        return graph.render(buffer, channels, profile);
    }

    if (!transitionLeft) {
        fadingTo.store(&graph);
        transitionLeft = transitionFrames;
    }
    const int count = std::min(transitionLeft, buffer.getNumSamples());
    juce::AudioBuffer<float> old(transitionScratch.getArrayOfWritePointers(), channels, count);
    for (int c = 0; c < channels; ++c) old.copyFrom(c, 0, buffer, c, 0, count);
    previous->render(old, channels, nullptr);
    const auto fault = graph.render(buffer, channels, profile);
    const bool aligned = previous->report.latencySamples == graph.report.latencySamples;
    for (int i = 0; i < count; ++i) {
        const auto position = 1.f - float(--transitionLeft) / float(transitionFrames);
        // Never mix two out-of-phase paths when the host compensation changes.
        const float mixNew = aligned ? position : std::max(0.f, 2.f * position - 1.f);
        const float mixOld = aligned ? 1.f - position : std::max(0.f, 1.f - 2.f * position);
        for (int c = 0; c < channels; ++c)
            buffer.setSample(c, i, old.getSample(c, i) * mixOld + buffer.getSample(c, i) * mixNew);
    }
    if (!transitionLeft) finishTransition(&graph);
    return fault;
}

void PluginProcessor::processChannels(juce::AudioBuffer<float>& buffer, int inputs, int outputs,
                                      DspProfile* profile, bool bypassed)
{
    const bool live = !isNonRealtime();
    const int channels = std::max(inputs, outputs);
    const int frames = buffer.getNumSamples();
    const bool meterThisBlock = live && metersEnabled.load(std::memory_order_relaxed);
    const bool mixDry = bypassed || bypassMix.isSmoothing();

    RenderGraph* graph = nullptr;
    for (int attempt = 0; attempt < 3; ++attempt) {
        auto* candidate = published.load();
        inCallback.store(candidate);
        if (candidate == published.load()) {
            graph = candidate;
            break;
        }
    }
    if ((graph && (graph->epoch != audioEpoch.load() || graph->reset != resetRequested.load()))
        || (!graph && needsProcessing.load() && (appliedRequest.load() != graphRequest.load() || published.load()))) {
        buffer.clear();
        finishTransition(nullptr);
        inCallback.store(nullptr);
        if (live) trimRamps[1].setCurrentAndTargetValue(0.f);
        return;
    }

    // A rapid preset sequence must not replace the target halfway through a fade.
    // Finish this pair first, then pick the newest publication without queuing intermediate graphs.
    if (live && graph && graph->permitTransition && transitionLeft > 0) {
        auto* target = fadingTo.load();
        if (target && target->epoch == graph->epoch && target->reset == graph->reset) graph = target;
    }
    const auto start = live ? juce::Time::getHighResolutionTicks() : 0;
    if (graph && (mixDry || graph->dryDelay.getNumSamples()))
        graph->captureDry(buffer, dryScratch, inputs, outputs);
    else if (!graph && mixDry) {
        for (int c = 0; c < outputs; ++c) {
            if (inputs == 0) dryScratch.clear(c, 0, frames);
            else dryScratch.copyFrom(c, 0, buffer, std::min(c, inputs-1), 0, frames);
        }
        if (inputs == 2 && outputs == 1) {
            dryScratch.applyGain(0, 0, frames, .5f);
            dryScratch.addFrom(0, 0, buffer, 1, 0, frames, .5f);
        }
    }

    applyTrim(buffer, inputs, 0);
    if (meterThisBlock) capturePeaks(buffer, inputs, 0);
    if (live) captureTuner(buffer, inputs);
    if (inputs == 0) buffer.clear();
    else if (inputs == 1 && outputs == 2) buffer.copyFrom(1, 0, buffer, 0, 0, frames);
    const bool averageToMono = graph ? graph->patch || !graph->explicitRouting : !explicitDeviceRouting.load();
    if (!live || !graph) finishTransition(nullptr);
    const int fault = !graph ? 0 : live ? renderLive(*graph, buffer, channels, profile)
                                       : graph->render(buffer, channels, profile);
    faultedSlot.store(fault, std::memory_order_relaxed);
    if (inputs == 2 && outputs == 1 && averageToMono) {
        auto* l = buffer.getWritePointer(0);
        const auto* r = buffer.getReadPointer(1);
        for (int i = 0; i < frames; ++i) l[i] = .5f * l[i] + .5f * r[i];
    }
    applyTrim(buffer, outputs, 1);
    if (mixDry) {
        for (int i = 0; i < frames; ++i) {
            const float mix = bypassMix.getNextValue();
            for (int c = 0; c < outputs; ++c)
                buffer.setSample(c, i, std::lerp(buffer.getSample(c, i), dryScratch.getSample(c, i), mix));
        }
    }
    if (live) applyTunerMonitorGain(buffer, outputs);
    if (meterThisBlock) capturePeaks(buffer, outputs, 2);
    if (live && graph) {
        const auto elapsed = juce::Time::getHighResolutionTicks() - start;
        const auto load = static_cast<float>(static_cast<double>(elapsed) * graph->tickScale / frames);
        const auto blend = static_cast<float>(std::min(1.0, 4.0 * frames / graph->rate));
        const auto last = dspLoadPercent.load(std::memory_order_relaxed);
        dspLoadPercent.store(last < 0.f ? load : last + blend * (load - last), std::memory_order_relaxed);
    } else dspLoadPercent.store(live ? 0.f : -1.f, std::memory_order_relaxed);
    inCallback.store(nullptr);
}
}
