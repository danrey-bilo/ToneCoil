#pragma once

#include <array>
#include <cstdint>

namespace tonecoil
{
struct TunerFrame {
    static constexpr int windowSize = 1536;
    std::array<float, windowSize> samples{};
    double sampleRate = 0;
    std::uint64_t epoch = 0;
    unsigned generation = 0;
};

double detectTunerPitch(const TunerFrame&);
}
