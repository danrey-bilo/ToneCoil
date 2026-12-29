#pragma once
#include "wah.h"
#include "../Packet.h"

struct Circuit {
    reyfx::WahMono wah;
    PacketClock clock{8};

    void prepare(float rate, std::span<const uint32_t> selection, std::span<const double> values) {
        wah.prepare(rate);
        wah.set(1, static_cast<float>(selection[0]));
        for (unsigned i = 0; i < values.size(); ++i)
            apply(i, static_cast<float>(values[i]));
    }

    void apply(uint32_t, float percent) { wah.set(0, percent / 100.f); }

    void reset() {
        wah.reset();
        wah.envelope = 0;
        clock.phase = 8;
    }

    // The envelope follower updates both at the pedal clock and at block boundaries.
    void process(float* audio, unsigned frames) {
        clock.run(audio, frames, [&](float* p, unsigned n) { wah.process(p, p, n); });
    }
};
