#pragma once
#include <tonecoil/dsp/fft/MklFftExact.h>
#include <algorithm>
#include <array>
#include <stdexcept>

namespace reyfx::pitch_shifter_stomp_native {
class PitchFFT {
    MklFftExact transform;
    alignas(64) std::array<float, 4098> scratch{};

public:
    const unsigned size;
    explicit PitchFFT(unsigned n) : size(n) {
        if (n + 2 > scratch.size() || !transform.init(n))
            throw std::invalid_argument("Unsupported pitch FFT");
    }

    // Pack the real Nyquist bin next to DC, as expected by the phase tracker.
    void forward(float* audio) {
        std::copy_n(audio, size, scratch.data());
        transform.forward(scratch.data());
        scratch[1] = scratch[size];
        if (scratch[size / 2 + 1] == 0.f)
            scratch[size / 2 + 1] = -0.f;
        std::copy_n(scratch.data(), size + 2, audio);
    }

    void inverse(float* audio) {
        std::copy_n(audio, size, scratch.data());
        scratch[size] = audio[1];
        scratch[1] = scratch[size + 1] = 0;
        transform.inverse(scratch.data());
        std::copy_n(scratch.data(), size, audio);
    }
};

// One single-threaded audio instance per WASM store.
inline PitchFFT* toneCoilActivePlan = nullptr;
class ToneCoilPitchPlanScope {
    PitchFFT* previous;

public:
    explicit ToneCoilPitchPlanScope(PitchFFT* plan) noexcept : previous(toneCoilActivePlan) {
        toneCoilActivePlan = plan;
    }
    ~ToneCoilPitchPlanScope() { toneCoilActivePlan = previous; }
};
inline PitchFFT& blackFFT(int64_t context) {
    if (!toneCoilActivePlan || toneCoilActivePlan->size != *reinterpret_cast<const unsigned*>(context + 8))
        throw std::logic_error("Unexpected prepared pitch FFT size");
    return *toneCoilActivePlan;
}
} // namespace reyfx::pitch_shifter_stomp_native
