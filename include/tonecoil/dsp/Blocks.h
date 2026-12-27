#pragma once

#include <algorithm>
#include <array>
#include <cstdint>

namespace tonecoil::dsp {

inline constexpr uint32_t blockFrames = 64;
using StereoBlock = std::array<float, blockFrames * 2>;

inline float monoSample(float left, float right) {
    return left == right ? left : 0.5f * left + 0.5f * right;
}

template<class Render>
bool processBlocks(float* left, float* right, uint32_t frames, bool stereo, Render render) {
    for (uint32_t base = 0; base < frames; base += blockFrames) {
        const auto count = std::min(blockFrames, frames - base);
        StereoBlock signal;
        for (uint32_t i = 0; i < count; ++i) {
            signal[2 * i] = left[base + i];
            signal[2 * i + 1] = right[base + i];
        }

        if (!render(signal.data(), count)) return false;
        if (stereo) {
            for (uint32_t i = 0; i < count; ++i) {
                left[base + i] = signal[2 * i];
                right[base + i] = signal[2 * i + 1];
            }
        } else {
            for (uint32_t i = 0; i < count; ++i)
                left[base + i] = monoSample(signal[2 * i], signal[2 * i + 1]);
        }
    }
    return true;
}

} // namespace tonecoil::dsp
