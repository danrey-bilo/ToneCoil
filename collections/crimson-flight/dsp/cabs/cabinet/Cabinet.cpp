#include "Cabinet.h"
#include "Bank.h"
#include "audio/Blocks.h"
#include <cstring>
#include <stdexcept>

namespace sunset::cabinet {
namespace {

constexpr tonecoil_control_spec_v1 positionControls[]{
    {"mic.a.x", "Microphone A X", "", sunset::useCapture, 1.0, 0, sunset::useCapture},
    {"mic.a.y", "Microphone A Y", "", sunset::useCapture, 1.0, 0, sunset::useCapture},
    {"mic.b.x", "Microphone B X", "", sunset::useCapture, 1.0, 0, sunset::useCapture},
    {"mic.b.y", "Microphone B Y", "", sunset::useCapture, 1.0, 0, sunset::useCapture},
};

uint32_t word(const Bytes& data, size_t offset) {
    if (offset > data.size() || data.size() - offset < 4)
        throw std::runtime_error("Truncated cabinet configuration");
    uint32_t value;
    std::memcpy(&value, data.data() + offset, 4);
    return value;
}

void setWord(Bytes& data, size_t offset, uint32_t value) {
    if (offset > data.size() || data.size() - offset < 4)
        throw std::runtime_error("Truncated cabinet configuration");
    std::memcpy(data.data() + offset, &value, 4);
}

uint64_t roomTail(const Bytes& data) {
    if (!word(data, 0)) return 0;
    uint64_t frames = word(data, 4);
    size_t pos = 16 + size_t(word(data, 12)) * 4;
    const auto levels = word(data, pos);
    pos += 4;
    for (uint32_t i = 0; i < levels; ++i) {
        const auto headerWords = word(data, pos + 4);
        const auto transform = word(data, pos + 20);
        pos += 8 + size_t(headerWords) * 4;
        const auto count = word(data, pos);
        frames += uint64_t(transform) * (count + 1);
        pos += 4;
        for (uint32_t j = 0; j < count; ++j) pos += 4 + size_t(word(data, pos)) * 4;
    }
    return frames;
}

// Stereo gains in the capture header.
constexpr std::array roomOffsets{16u, 60u, 64u, 68u, 72u, 76u, 80u, 84u, 96u, 100u, 104u, 116u};

constexpr size_t mixOffset(size_t mic) { return 40 + 8 * mic; }

bool hasMicGain(const Bytes& header, size_t offset) {
    return ((word(header, offset) | word(header, offset + 4)) & 0x7fffffff) != 0;
}

}

std::span<const tonecoil_choice_spec_v1> Effect::choices() { return bank().choices; }
std::span<const tonecoil_control_spec_v1> Effect::controls() {
    return positionControls;
}

void Effect::prepare(double rate, std::span<const uint32_t> selection, std::span<const double> values) {
    const size_t rateIndex = rate == 44100 ? 0 : rate == 48000 ? 1 : 2;
    const auto& bank = cabinet::bank();
    const auto& capture = bank.profiles.at(selection.front()).rates[rateIndex];
    auto header = bank.read(capture.header);
    const auto factoryHeader = header;
    std::array<uint32_t, 5> chunks{capture.micA, capture.micB, capture.feed, capture.roomLeft, capture.roomRight};
    for (size_t mic = 0; mic < 2; ++mic) {
        const auto selected = selection[mic + 1];
        const auto mix = mixOffset(mic);
        const auto original = std::ranges::find_if(bank.mics, [&](const auto& pick) {
            return pick.row == selection.front() && pick.slot == mic;
        });
        const auto* capturePoint = original != bank.mics.end() ? &*original : nullptr;
        if (!capturePoint && hasMicGain(header, mix)) {
            // Some profiles share a response and omit the duplicate mic label.
            const auto shared = std::ranges::find_if(bank.mics, [&](const auto& pick) {
                const auto& donor = bank.profiles[pick.row].rates[rateIndex];
                return (pick.slot ? donor.micB : donor.micA) == chunks[mic];
            });
            if (shared != bank.mics.end()) capturePoint = &*shared;
        }
        if (selected == 1) {
            setWord(header, mix, 0);
            setWord(header, mix + 4, 0);
        } else if (selected > 1) {
            const auto& position = bank.mics.at(selected - 2);
            capturePoint = &position;
            const auto& donor = bank.profiles.at(position.row).rates[rateIndex];
            const auto donorHeader = bank.read(donor.header);
            chunks[mic] = position.slot ? donor.micB : donor.micA;
            setWord(header, 88 + 4 * mic, word(donorHeader, 88 + 4 * position.slot));
            setWord(header, 108 + 4 * mic, word(donorHeader, 108 + 4 * position.slot));
            if (!hasMicGain(header, mix)) {
                const auto donorMix = mixOffset(position.slot);
                const bool donorHasGain = hasMicGain(donorHeader, donorMix);
                const auto& gains = donorHasGain ? donorHeader : factoryHeader;
                const auto from = donorHasGain ? donorMix : mixOffset(1 - mic);
                setWord(header, mix, word(gains, from));
                setWord(header, mix + 4, word(gains, from + 4));
            }
        }
        const auto center = sunset::MicrophonePosition::center(static_cast<unsigned>(mic));
        const auto anchor = capturePoint ? sunset::measuredPosition(bank.micLabel(mic, *capturePoint), center) : center;
        activeMics[mic] = hasMicGain(header, mix);
        positions[mic].prepare(rate, static_cast<unsigned>(mic), anchor, {values[2 * mic], values[2 * mic + 1]});
    }
    const auto room = selection[selection.size() - 2];
    if (room == 1) setWord(header, roomGainOffset, 0);
    if (room > 1) {
        const auto& donor = bank.profiles.at(bank.rooms.at(room - 2).row).rates[rateIndex];
        const auto donorHeader = bank.read(donor.header);
        chunks[2] = donor.feed;
        chunks[3] = donor.roomLeft;
        chunks[4] = donor.roomRight;
        for (size_t offset : roomOffsets)
            setWord(header, offset, word(donorHeader, offset));
    }
    Bytes profile(20);
    setWord(profile, 0, 0x31424346);
    setWord(profile, 4, 4);
    setWord(profile, 8, uint32_t(rate));
    setWord(profile, 12, 1);
    setWord(profile, 16, capture.warm);
    profile.insert(profile.end(), header.begin(), header.end());
    uint64_t micFrames = 0;
    uint64_t roomFrames = 0;
    for (size_t index = 0; index < chunks.size(); ++index) {
        const auto bytes = bank.read(chunks[index]);
        if (index < 3) {
            const auto spectrum = word(bytes, 4 + size_t(word(bytes, 0)) * 4);
            micFrames = std::max(micFrames, uint64_t(1 + spectrum / 258) * 128);
        } else if (word(header, roomGainOffset)) roomFrames = std::max(roomFrames, roomTail(bytes));
        profile.insert(profile.end(), bytes.begin(), bytes.end());
    }
    bypass = word(header, 0) != 0 && word(header, 4) == 0;
    seconds = bypass || word(header, 4) ? 0.0 : double(micFrames + roomFrames) / rate;
    dsp.setMicrophoneTransform(this, [](void* context, float& a, float& b) {
        auto& position = static_cast<Effect*>(context)->positions;
        a = position[0].process(a);
        b = position[1].process(b);
    });
    if (!dsp.loadBytes(std::move(profile))) throw std::runtime_error(dsp.error());
    if (selection.back() == 1 && !bypass) {
        if (capture.warm > 1600000) throw std::runtime_error("Capture warm-up exceeds limit");
        for (uint32_t offset = 0; offset < capture.warm; offset += blockFrames) {
            StereoBlock silent{};
            if (!process(silent.data(), std::min(blockFrames, capture.warm - offset)))
                throw std::runtime_error("Capture warm-up failed");
        }
    }
}

bool Effect::process(float* interleaved, uint32_t frames) {
    return dsp.process(0, interleaved, frames) == 0;
}

} // namespace sunset::cabinet
