#pragma once

#include "abi/Specs.h"
#include <array>
#include <span>
#include <string>
#include <vector>

namespace velvet::cabinet {

using Bytes = std::vector<uint8_t>;

struct Capture {
    uint32_t header, micA, micB, feed, roomLeft, roomRight, warm;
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

    static constexpr bool useSharedCapture = false;
    void readInto(uint32_t index, Bytes& bytes) const;
    Bytes read(uint32_t index) const;
    const std::string& micLabel(size_t, const CaptureChoice& capture) const { return capture.label; }

    std::vector<Profile> profiles;
    std::vector<CaptureChoice> mics, rooms;
    std::array<tonecoil_choice_spec_v1, 5> choices{};

private:
    struct Chunk {
        uint32_t rawSize;
        std::span<const uint8_t> compressed;
    };

    std::vector<Chunk> chunks;
    std::vector<const char*> profileNames, micNames, roomNames;
};

const Bank& bank();

} // namespace velvet::cabinet
