#pragma once
#include "MklFftExact.h"
#include "MklFft128.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>

namespace reyfx::vhandcraft4_native {

void NewYorkB750_1a78e8(int64_t input, float* output, int64_t descriptor);
void NewYorkB750_1a9320(int64_t input, float* output, int64_t descriptor);

// The original 64-point kernels only inspect packing, placement, scales and transform count.
inline constexpr auto genericFFT64Descriptor = [] {
    std::array<uint32_t, 169> a{};
    a[25] = 43;
    a[26] = 54;
    a[54] = 1065353216u;
    a[58] = 1015021568u;
    return a;
}();

// One instance per WASM reactor. Channel transforms are synchronous and can share scratch.
struct Plans {
    MklFftExact medium, large;
    alignas(64) std::array<float, 2050> scratch{};

    Plans() {
        if (!medium.init(512) || !large.init(2048)) throw std::runtime_error("VH4 FFT setup");
    }

    MklFftExact& get(uint32_t n) {
        if (n == 512) return medium;
        if (n == 2048) return large;
        throw std::invalid_argument("VH4 FFT size");
    }
};

inline Plans& fftPlans() {
    static Plans plans;
    return plans;
}

inline void Black76_200bbd0(int64_t context, float* audio) {
    const auto n = *reinterpret_cast<const uint32_t*>(context + 8);
    if (n == 64) {
        NewYorkB750_1a78e8(reinterpret_cast<int64_t>(audio), audio,
                           reinterpret_cast<int64_t>(genericFFT64Descriptor.data()));
    } else {
        auto& plans = fftPlans();
        if (n == 128) {
            mklfft::mkl_fwd128(audio, plans.scratch.data());
        } else {
            auto& transform = plans.get(n);
            std::copy_n(audio, n, plans.scratch.data());
            transform.forward(plans.scratch.data());
        }
        std::copy_n(plans.scratch.data(), n + 2, audio);
        if (audio[n / 2 + 1] == 0.f) audio[n / 2 + 1] = -0.f;
    }
    audio[1] = audio[n];
}

inline void Black76_200bc10(int64_t context, float* audio) {
    const auto n = *reinterpret_cast<const uint32_t*>(context + 8);
    if (n == 64) {
        audio[n] = audio[1];
        NewYorkB750_1a9320(reinterpret_cast<int64_t>(audio), audio,
                           reinterpret_cast<int64_t>(genericFFT64Descriptor.data()));
        return;
    }
    auto& plans = fftPlans();
    audio[n] = audio[1];
    if (n == 128) {
        mklfft::mkl_inv128(audio, plans.scratch.data());
    } else {
        auto& transform = plans.get(n);
        std::copy_n(audio, n + 2, plans.scratch.data());
        transform.inverse(plans.scratch.data());
    }
    std::copy_n(plans.scratch.data(), n, audio);
    audio[n] = audio[n + 1] = 0.f;
}

}
