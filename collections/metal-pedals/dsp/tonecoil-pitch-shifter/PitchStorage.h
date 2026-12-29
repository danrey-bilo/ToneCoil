#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace reyfx {
extern "C" const uint32_t pitchDesigns[30031];

// The immutable analysis windows are rate-specific. The scratch regions are
// zero-initialized once and kept at stable addresses for the life of the slot.
class PitchStorage {
    struct Design {
        unsigned rate, start;
        std::array<unsigned, 19> sizes;
    };
    static constexpr Design designs[]{
        {44100,
         0,
         {137, 4, 1103, 1103, 2050, 4, 1103, 1378, 2050, 32, 32, 64, 64, 64, 1025, 1025, 2050, 257, 2048}},
        {48000,
         7267,
         {137, 4, 1200, 1200, 2050, 4, 1200, 1500, 2050, 32, 32, 64, 64, 64, 1025, 1025, 2050, 257, 2048}},
        {96000,
         14947,
         {137, 4, 2400, 2400, 4098, 4, 2400, 3000, 4098, 32, 32, 64, 64, 64, 2049, 2049, 4098, 513, 4096}}};
    static constexpr unsigned scratch[]{0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1};
    struct Link {
        unsigned byteOffset, target;
    };
    static constexpr Link links[]{{32, 1},   {40, 0},   {64, 2},   {80, 3},   {88, 4},   {104, 5},  {128, 6},
                                  {152, 7},  {160, 8},  {264, 9},  {280, 10}, {296, 11}, {368, 12}, {440, 13},
                                  {504, 14}, {512, 15}, {520, 16}, {528, 17}, {536, 18}};
    std::array<std::vector<uint32_t>, 19> regions;

protected:
    void initialize(float rate) {
        const auto* design = std::find_if(std::begin(designs), std::end(designs),
                                          [rate](const Design& d) { return d.rate == rate; });
        if (design == std::end(designs))
            throw std::invalid_argument("Pitch rate");

        const uint32_t* source = pitchDesigns + design->start;
        for (unsigned i = 0; i < regions.size(); ++i) {
            const auto count = design->sizes[i];
            if (scratch[i])
                regions[i].resize(count);
            else {
                regions[i].assign(source, source + count);
                source += count;
            }
        }

        // All links in the model occupy eight bytes, including in wasm32.
        for (const auto& link : links) {
            const uint64_t pointer = reinterpret_cast<uintptr_t>(regions[link.target].data());
            std::memcpy(regions[0].data() + link.byteOffset / 4, &pointer, sizeof(pointer));
        }
    }

    int64_t address() { return reinterpret_cast<uintptr_t>(regions[0].data()); }
    unsigned transformSize() const {
        if (regions[1][2] != regions[5][2])
            throw std::logic_error("Pitch FFT sizes");
        return regions[1][2];
    }
};
} // namespace reyfx
