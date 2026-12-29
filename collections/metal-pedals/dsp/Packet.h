#pragma once
#include <algorithm>

// Match the 64-frame clock across uneven host blocks. The time-dependent models
// also update at each packet boundary within a block.
struct PacketClock {
    unsigned phase{};

    template <class Process> void run(float* audio, unsigned frames, Process process) {
        for (unsigned offset = 0; offset < frames;) {
            const unsigned count = std::min({frames - offset, 64 - phase, 64 - offset % 64});
            process(audio + offset, count);
            phase = (phase + count) % 64;
            offset += count;
        }
    }
};
