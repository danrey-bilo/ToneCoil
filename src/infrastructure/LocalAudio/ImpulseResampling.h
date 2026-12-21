#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace tonecoil::localAudio
{
// A tap represents gain at a particular time. Distribute that gain around
// the same instant at the new rate, with the filter centre at zero delay.
// The table is shared by all lanes and exists only during graph preparation.
inline juce::AudioBuffer<float> resampleImpulse(const juce::AudioBuffer<float>& input,
                                              double sourceRate, double hostRate, int frames)
{
    const int channels = input.getNumChannels();
    juce::AudioBuffer<float> result(channels, frames);
    result.clear();
    if (input.getNumSamples() == 1) {
        for (int c = 0; c < channels; ++c) result.setSample(c, 0, input.getSample(c, 0));
        return result;
    }

    // A Blackman-windowed sinc at the lower Nyquist frequency. Bound table
    // size even for 8 kHz to 384 kHz and interpolate between adjacent phases.
    const double stretch = std::max(1., hostRate / sourceRate);
    const int radius = static_cast<int>(std::ceil(32 * stretch));
    const int width = 2 * radius;
    const int phases = static_cast<int>(std::ceil(512 / stretch));
    std::vector<float> table((phases + 1) * width);
    for (int p = 0; p <= phases; ++p) {
        auto* weights = table.data() + p * width;
        for (int i = 0; i < width; ++i) {
            const double x = i + 1 - radius - double(p) / phases;
            const double angle = juce::MathConstants<double>::pi * x;
            const double window = .42 + .5 * std::cos(angle / radius) + .08 * std::cos(2 * angle / radius);
            weights[i] = static_cast<float>(x == 0. ? 1. : window * std::sin(angle / stretch) / (angle / stretch));
        }
        const auto sum = std::accumulate(weights, weights + width, 0.);
        juce::FloatVectorOperations::multiply(weights, static_cast<float>(1. / sum), width);
    }

    for (int i = 0; i < input.getNumSamples(); ++i) {
        const auto position = std::min(i * hostRate / sourceRate, double(frames - 1));
        const int centre = static_cast<int>(position);
        const double phase = (position - centre) * phases;
        const int row = static_cast<int>(phase);
        const double blend = phase - row;
        const int begin = centre + 1 - radius;
        const int first = std::max(0, begin);
        const int count = std::min(frames, begin + width) - first;
        const auto* kernel = table.data() + row * width + (first - begin);
        const auto add = [&](const float* weights, double amount) {
            // Renormalise truncated lobes at both file edges. This preserves
            // DC per tap, even for short, delayed or zero-sum responses.
            if (count < width) amount /= std::accumulate(weights, weights + count, 0.);
            for (int c = 0; c < channels; ++c) {
                const auto tap = input.getSample(c, i);
                if (tap != 0.f)
                    juce::FloatVectorOperations::addWithMultiply(result.getWritePointer(c, first),
                        weights, static_cast<float>(amount * tap), count);
            }
        };
        add(kernel, 1. - blend);
        if (blend != 0.) add(kernel + width, blend);
    }
    for (int c = 0; c < channels; ++c) {
        const auto* samples = result.getReadPointer(c);
        if (!std::all_of(samples, samples + frames, [](float x) { return std::isfinite(x); }))
            throw std::runtime_error("Impulse exceeds the supported level after sample rate conversion");
    }
    return result;
}
}
