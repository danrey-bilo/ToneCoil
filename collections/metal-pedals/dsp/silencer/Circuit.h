#pragma once
#include "noise_gate.h"

struct Circuit {
    reyfx::NoiseGateCore gate;

    void prepare(float rate, std::span<const uint32_t>, std::span<const double> values) {
        gate.initialize();
        gate.prepare(rate);
        gate.set(1, 1.f);   // Attack in ms
        gate.set(2, 100.f); // Hold in ms
        for (unsigned i = 0; i < values.size(); ++i)
            apply(i, static_cast<float>(values[i]));
    }

    void apply(uint32_t index, float value) {
        constexpr unsigned fields[]{3, 0, 4}; // Release, ThresholdDB, Depth
        gate.set(fields[index], value);
    }

    void reset() { gate.initialize(); }
    void process(float* audio, unsigned frames) { gate.process(audio, audio, frames); }
};
