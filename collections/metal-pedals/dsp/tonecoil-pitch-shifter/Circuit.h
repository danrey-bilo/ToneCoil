#pragma once
#include "PitchStorage.h"
#include "PitchKernel.h"

struct Circuit : private reyfx::PitchStorage {
    float pending{};
    bool needsPartner{};
    std::unique_ptr<reyfx::pitch_shifter_stomp_native::PitchFFT> fft;

    void prepare(float rate, std::span<const uint32_t>, std::span<const double> values) {
        initialize(rate);
        fft = std::make_unique<reyfx::pitch_shifter_stomp_native::PitchFFT>(transformSize());
        for (unsigned i = 0; i < values.size(); ++i)
            apply(i, static_cast<float>(values[i]));
        reset();
    }

    void apply(uint32_t index, float value) {
        using namespace reyfx::pitch_shifter_stomp_native;
        switch (index) {
        case 0:
            PitchShifterStomp_27c1f40(address(), std::round(value));
            break;
        case 1:
            PitchShifterStomp_27c1f90(address(), (std::round(value) + 50.f) / 100.f - .5f);
            break;
        case 2:
            PitchShifterStomp_27c1fe0(address(), std::clamp(value / 10.f, 0.f, 1.f));
            break;
        }
    }

    void reset() {
        reyfx::pitch_shifter_stomp_native::PitchShifterStomp_27c19b0(address());
        pending = 0;
        needsPartner = false;
    }

    void process(float* audio, unsigned frames) {
        using namespace reyfx::pitch_shifter_stomp_native;
        ToneCoilPitchPlanScope bind(fft.get());
        alignas(64) std::array<float, 64> output;

        // The two-phase filter consumes pairs. Carry one sample across blocks so
        // even one-frame calls have the same sound and the same reported latency.
        if (needsPartner && frames) {
            float pair[]{pending, *audio};
            PitchShifterStomp_27c1d60(address(), pair, output.data(), 2);
            *audio++ = output[0];
            pending = output[1];
            needsPartner = false;
            --frames;
        }
        while (frames >= 2) {
            const unsigned n = std::min(frames & ~1u, 64u);
            PitchShifterStomp_27c1d60(address(), audio, output.data(), n);
            audio[0] = pending;
            std::copy_n(output.data(), n - 1, audio + 1);
            pending = output[n - 1];
            audio += n;
            frames -= n;
        }
        if (frames) {
            std::swap(*audio, pending);
            needsPartner = true;
        }
    }
};
