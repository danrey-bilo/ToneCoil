#pragma once

#include "core/audio/LocalLevels.h"
#include "infrastructure/audio/AudioEngine.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <random>
#include <stdexcept>

namespace tonecoil::localAudio::probe
{
constexpr int rate = 48000, block = 512;
constexpr int pulse = rate / 5, length = 8 * pulse;

// Short picked bursts cover low strings, notes up the neck and their harmonics.
// Use a fixed sequence so the reference never depends on the selected audio device.
inline const auto& reference()
{
    static const auto samples = [] {
        std::vector<float> signal(length);
        std::minstd_rand random(4597);
        double bass = 0., low = 0., mid = 0., energy = 0.;
        for (int i = 0; i < length; ++i) {
            const double noise = 2. * random() / random.max() - 1.;
            // Roll off below 80 Hz and above 750 Hz. Keep some pick attack.
            bass += .0104 * (noise - bass);
            low += .0935 * (noise - bass - low);
            mid += .0935 * (low - mid);
            const double t = (i % pulse) / static_cast<double>(pulse);
            const double envelope = std::min({1., t * 80., (1. - t) * 20.}) * std::exp(-1.6 * t);
            signal[i] = static_cast<float>(mid * envelope);
            energy += static_cast<double>(signal[i]) * signal[i];
        }
        const double scale = std::pow(10., -24. / 20.) * std::sqrt(length / energy);
        for (auto& sample : signal) sample = static_cast<float>(sample * scale);
        return signal;
    }();
    return samples;
}

// Run a disposable renderer on the library worker. Compare total energy over
// the same time span, including the decay of a reverb and any resampler delay.
inline double measure(LocalRender& renderer, bool neural, const std::atomic<bool>* cancelled)
{
    const int channels = neural ? 1 : 2;
    renderer.finishPreparation();
    const auto& dry = reference();
    const int delay = renderer.latency();
    const int end = length + delay + static_cast<int>(std::ceil(renderer.tail() * rate));
    const int start = neural ? -16 * block : 0;
    std::array<float, block> left{}, right{};
    float* audio[]{left.data(), right.data()};
    double input = 0., output = 0., peak = 0.;
    for (int offset = start; offset < end; offset += block) {
        if (cancelled && cancelled->load(std::memory_order_relaxed)) return 0.;
        const int frames = std::min(block, end - offset);
        for (int i = 0; i < frames; ++i) {
            const int pos = offset + i;
            const float sample = pos >= 0 && pos < length ? dry[pos] : 0.f;
            input += static_cast<double>(sample) * sample * channels;
            left[i] = right[i] = sample;
        }
        renderer.process(audio, channels, frames);
        if (!renderer.healthy()) throw std::runtime_error("Audio processing failed during level matching");
        for (int c = 0; c < channels; ++c) {
            for (int i = std::max(0, delay - offset); i < frames; ++i) {
                const double wet = audio[c][i];
                output += wet * wet;
                peak = std::max(peak, std::abs(wet));
            }
        }
    }
    if (!std::isfinite(output) || output <= input * 1.e-10)
        throw std::runtime_error("Cannot match a silent or invalid output");

    // Leave headroom for sharp transients and never amplify an almost silent file without limit.
    const double correction = std::min(10. * std::log10(input / output), -1. - 20. * std::log10(peak));
    if (correction < minMatchDb) throw std::runtime_error("Audio output exceeds the supported level");
    return std::min(correction, maxMatchDb);
}

}
