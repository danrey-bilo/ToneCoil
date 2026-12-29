#pragma once
#include "metal_distortion_2_core.h"
#include "../Packet.h"

struct Circuit {
    reyfx::MetalDistortion2Core distortion;
    PacketClock clock;

    void prepare(float rate, std::span<const uint32_t>, std::span<const double> values) {
        distortion.prepare(rate);
        for (auto i : {1u, 0u, 2u, 3u})
            apply(i, static_cast<float>(values[i]));
        // Fixed oversampling, input trim and output trim from the four-knob model.
        distortion.set(4, 1.f);
        distortion.set(5, 11.034479141235352f);
        distortion.set(6, -2.758622169494629f);
    }

    void apply(uint32_t index, float value) {
        constexpr unsigned fields[]{1, 0, 2, 3}; // Level, Dist, ColorL, ColorH
        const auto field = fields[index];
        const float position = value * .1f;
        if (distortion.f(field + 1) != position)
            distortion.set(field, position);
    }

    void reset() {
        distortion.reset();
        clock.phase = 0;
    }

    void process(float* audio, unsigned frames) {
        clock.run(audio, frames, [&](float* p, unsigned n) { distortion.process(p, p, n); });
    }
};
