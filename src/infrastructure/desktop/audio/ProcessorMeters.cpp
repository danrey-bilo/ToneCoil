#include "infrastructure/desktop/PluginProcessor.h"
#include <algorithm>
#include <cmath>

namespace tonecoil
{
void PluginProcessor::setInputMuted(bool value) noexcept
{
    // Invalidate queued tuner frames and restart capture on a fresh window after a pause.
    if (inputMuted.exchange(value, std::memory_order_relaxed) == value) return;
    if (value && needsProcessing.load()) reset();
    if (!value) tunerRequest.fetch_add(2u, std::memory_order_release);
    notifyHostOfStateChange();
}

static void applySmoothedGain(juce::AudioBuffer<float>& buffer, int channels, juce::SmoothedValue<float>& ramp) noexcept
{
    if (!ramp.isSmoothing()) {
        const auto gain = ramp.getCurrentValue();
        if (gain != 1.f) for (int c = 0; c < channels; ++c) buffer.applyGain(c,0,buffer.getNumSamples(),gain);
        return;
    }
    auto audio = buffer.getArrayOfWritePointers();
    for (int i = 0; i < buffer.getNumSamples(); ++i) {
        const auto gain = ramp.getNextValue();
        for (int c = 0; c < channels; ++c) audio[c][i] *= gain;
    }
}

void PluginProcessor::applyTrim(juce::AudioBuffer<float>& buffer, int channels, int side) noexcept
{
    auto& ramp = trimRamps[(size_t)side];
    ramp.setTargetValue(juce::Decibels::decibelsToGain(trimDb(side), minTrimDb));
    applySmoothedGain(buffer, channels, ramp);
}

void PluginProcessor::applyTunerMonitorGain(juce::AudioBuffer<float>& buffer, int channels) noexcept
{
    tunerMonitorGain.setTargetValue(isTuningSilently() ? 0.f : 1.f);
    applySmoothedGain(buffer, channels, tunerMonitorGain);
}

void PluginProcessor::enableMeters(bool enabled) noexcept
{
    if (enabled)
        for (auto& peak : pendingPeaks) peak.exchange(0.0f, std::memory_order_relaxed);
    metersEnabled.store(enabled, std::memory_order_relaxed);
}

PluginProcessor::Peaks PluginProcessor::takePeaks() noexcept
{
    Peaks result;
    const auto layout = meterChannels.load(std::memory_order_relaxed);
    result.inputs = layout & 15;
    result.outputs = layout >> 4;
    result.epoch = audioEpoch.load(std::memory_order_relaxed);
    for (size_t i = 0; i < result.amplitude.size(); ++i)
        result.amplitude[i] = pendingPeaks[i].exchange(0.0f, std::memory_order_relaxed);
    return result;
}

void PluginProcessor::capturePeaks(const juce::AudioBuffer<float>& buffer, int channels, int offset) noexcept
{
    static_assert(std::atomic<float>::is_always_lock_free);
    const int length = buffer.getNumSamples();
    if (length == 0) return;
    for (int channel = 0; channel < channels; ++channel)
    {
        const float amplitude = buffer.getMagnitude(channel, 0, length);
        auto& destination = pendingPeaks[static_cast<size_t>(offset + channel)];
        float previous = destination.load(std::memory_order_relaxed);
        // Hold the highest peak until the UI consumes it.
        while (amplitude > previous && !destination.compare_exchange_strong(
                   previous, amplitude, std::memory_order_relaxed)) {}
    }
}

void PluginProcessor::enableTuner(bool enabled) noexcept
{
    if (!enabled) silentTuning.store(false, std::memory_order_relaxed);
    const unsigned generation = tunerRequest.load(std::memory_order_relaxed);
    if (((generation & 1u) != 0u) != enabled)
        tunerRequest.store(generation + 1u, std::memory_order_release);
}

void PluginProcessor::setSilentTuning(bool enabled) noexcept
{
    silentTuning.store(enabled && (tunerRequest.load(std::memory_order_acquire) & 1u), std::memory_order_relaxed);
}

bool PluginProcessor::takeTunerFrame(TunerFrame& destination) noexcept
{
    if (!tunerReady.load(std::memory_order_acquire)) return false;
    destination = tunerFrame;
    tunerReady.store(false, std::memory_order_release);
    return audioPrepared() && destination.epoch == audioEpoch.load(std::memory_order_relaxed)
           && destination.generation == tunerRequest.load(std::memory_order_relaxed);
}

void PluginProcessor::resetTunerWindow() noexcept
{
    tunerHead = tunerCount = tunerSinceFrame = tunerPhase = tunerQuietSamples = 0;
    tunerAccumulator = 0.0f;
}

void PluginProcessor::captureTuner(const juce::AudioBuffer<float>& buffer, int channels) noexcept
{
    const auto generation = tunerRequest.load(std::memory_order_acquire);
    if ((generation & 1u) == 0u || channels == 0 || buffer.getNumSamples() == 0 || tunerRate <= 0) return;
    if (captureGeneration != generation)
    {
        captureGeneration = generation;
        resetTunerWindow();
        tunerChannel = 0;
    }
    const bool newWindow = tunerCount == 0 && tunerPhase == 0;
    if (channels == 1) {
        tunerChannel = 0;
    } else {
        const int count = buffer.getNumSamples();
        const int other = 1 - tunerChannel;
        const auto peak = buffer.getMagnitude(tunerChannel, 0, count);
        // Keep zero crossings on the same channel. Switch after 10 ms of silence.
        const int hold = std::max(1, juce::roundToInt(.010 * tunerRate * tunerStride));
        tunerQuietSamples = peak < 0.0001f ? tunerQuietSamples + std::min(count, hold - tunerQuietSamples) : 0;
        if ((newWindow || tunerQuietSamples >= hold)
            && buffer.getMagnitude(other, 0, count) > (newWindow ? peak : 0.001f)) {
            tunerChannel = other;
            resetTunerWindow();
        }
    }
    const auto* samples = buffer.getReadPointer(std::min(tunerChannel, channels - 1));
    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        tunerAccumulator += samples[i];
        if (++tunerPhase != tunerStride) continue;
        tunerHistory[static_cast<size_t>(tunerHead)] = tunerAccumulator / static_cast<float>(tunerStride);
        if (++tunerHead == TunerFrame::windowSize) tunerHead = 0;
        tunerPhase = 0;
        tunerAccumulator = 0.0f;

        if (tunerCount < TunerFrame::windowSize) {
            if (++tunerCount < TunerFrame::windowSize) continue;
        } else if (++tunerSinceFrame < tunerHop) continue;
        tunerSinceFrame = 0;

        // Keep recording while the editor reads its snapshot.
        if (tunerReady.load(std::memory_order_acquire)) continue;
        const auto firstPart = std::copy(tunerHistory.begin() + tunerHead, tunerHistory.end(), tunerFrame.samples.begin());
        std::copy_n(tunerHistory.begin(), tunerHead, firstPart);
        tunerFrame.sampleRate = tunerRate;
        tunerFrame.epoch = audioEpoch.load(std::memory_order_relaxed);
        tunerFrame.generation = generation;
        tunerReady.store(true, std::memory_order_release);
    }
}
}
