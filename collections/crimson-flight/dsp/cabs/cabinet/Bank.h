#pragma once

#include "abi/Specs.h"
#include <array>
#include <span>
#include <string>
#include <vector>

namespace sunset::cabinet {

using Bytes = std::vector<uint8_t>;
inline constexpr size_t roomGainOffset = 60;

struct Capture {
    uint32_t bus, auxiliary, header, micA, micB, feed, roomLeft, roomRight, warm;
};

struct Profile {
    std::string label;
    std::array<Capture, 3> rates;
};

struct CaptureChoice {
    std::string label;
    uint32_t row, slot;
};

class Bank {
public:
    explicit Bank(std::span<const uint8_t> bytes);
    Bank(const Bank&) = delete;
    Bank& operator=(const Bank&) = delete;

    static constexpr bool useSharedCapture = true;
    void readInto(uint32_t index, Bytes& bytes) const;
    Bytes read(uint32_t index) const;
    const char* micLabel(size_t slot, const CaptureChoice& capture) const {
        return micNames[slot][2 + (&capture - mics.data())];
    }

    std::vector<Profile> profiles;
    std::vector<CaptureChoice> mics, rooms;
    std::vector<tonecoil_choice_spec_v1> choices;

private:
    struct Chunk {
        uint32_t rawSize;
        std::span<const uint8_t> compressed;
    };

    std::vector<Chunk> chunks;
    std::vector<const char*> profileNames, roomNames;
    // Keep the 1.0.0 WASM bank layout byte-stable for previously signed packages.
    std::vector<const char*> reservedNames;
    std::array<std::vector<std::string>, 2> micLabels;
    std::array<std::vector<const char*>, 2> micNames;
};

const Bank& bank();

} // namespace sunset::cabinet
