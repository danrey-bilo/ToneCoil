#pragma once

#include "Specs.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <span>
#include <vector>

namespace tonecoil::dsp {
struct Format {
    double rate;
    uint32_t channels;
};

inline bool supportedRate(double rate) {
    return rate == 44100 || rate == 48000 || rate == 96000;
}

template<class Effect>
struct Slot {
    Effect effect;
    std::vector<uint32_t> selection;
    std::vector<double> values;
    std::vector<float> audio[2];
    Format format{};
    uint32_t frames{};

    Slot() {
        for (const auto& spec : effect.choices()) selection.push_back(spec.default_index);
        for (const auto& spec : effect.controls()) values.push_back(spec.default_value);
    }

    bool prepare(double rate, uint32_t capacity, uint32_t channels) {
        if (frames || !supportedRate(rate) || !capacity || capacity > 65536 || (channels != 1 && channels != 2))
            return false;
        format = {rate, channels};
        for (auto& plane : audio) plane.resize(capacity);
        effect.prepare(format, selection, values);
        frames = capacity;
        return true;
    }
};
}
