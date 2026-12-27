#include "Bank.h"
#include "MicrophonePosition.h"
#include "audio/ByteReader.h"
extern "C" {
#include "zlib.h"
}
#include <cstring>
#include <cstdio>
#include <utility>

extern "C" const uint8_t sunset_asset[];
extern "C" const uint32_t sunset_asset_size;

namespace sunset::cabinet {
namespace {

// Aqua measures each capsule on its own cone. The panel places the two
// capsules in a common area, so map every measurement to its playback cone.
std::string onCone(std::string label, unsigned slot) {
    if (label.starts_with("1425abc1-2525-4d85-bfbf-f40009c2f19c"))
        label.replace(0, 36, "Studio Mic 1");
    if (label.starts_with("d78598e7-3fa4-46da-aadc-5a7733b7f896"))
        label.replace(0, 36, "Studio Mic 2");
    const auto xy = label.find(" · X ");
    const auto distance = label.find(" D ", xy);
    if (xy == std::string::npos || distance == std::string::npos)
        throw std::runtime_error("Missing microphone coordinates");
    const auto position = measuredPosition(label, {.5, .5});
    const auto& rect = cabinetSpeakerCircles[slot];
    char mapped[64];
    std::snprintf(mapped, sizeof(mapped), " · X %.8g Y %.8g",
        (rect[0] + position.x * rect[2]) / 500.0 - 1.0,
        1.0 - (rect[1] + position.y * rect[3]) / 500.0);
    label.replace(xy, distance - xy, mapped);
    return label;
}

std::string readText(ByteReader& data) {
    const auto count = data.read<uint32_t>();
    if (count > 10000) throw std::runtime_error("Invalid capture label");
    const auto label = data.take(count);
    return {reinterpret_cast<const char*>(label.data()), label.size()};
}

void readChoices(ByteReader& data, std::vector<CaptureChoice>& choices, uint32_t count, size_t profiles) {
    choices.reserve(count);
    for (uint32_t index = 0; index < count; ++index) {
        auto label = readText(data);
        const auto row = data.read<uint32_t>();
        const auto slot = data.read<uint32_t>();
        if (row >= profiles || slot > 1) throw std::runtime_error("Invalid capture choice");
        choices.push_back({std::move(label), row, slot});
    }
}

}

Bank::Bank(std::span<const uint8_t> bytes) {
    ByteReader data(bytes);
    if (std::memcmp(data.take(8).data(), "TCREYC01", 8) != 0 || data.read<uint32_t>() != 0)
        throw std::runtime_error("Invalid cabinet bank format");
    const auto profileCount = data.read<uint32_t>();
    const auto micCount = data.read<uint32_t>();
    const auto roomCount = data.read<uint32_t>();
    const auto chunkCount = data.read<uint32_t>();
    const auto defaultProfile = data.read<uint32_t>();
    if (!profileCount || profileCount > 8192 || micCount > 8190 || roomCount > 8190
        || chunkCount > 100000 || defaultProfile >= profileCount
        || SUNSET_PROFILE >= profileCount || readText(data) != SUNSET_BANK_ID)
        throw std::runtime_error("Unexpected cabinet bank");

    profiles.resize(profileCount);
    for (auto& profile : profiles) {
        profile.label = readText(data);
        for (auto& capture : profile.rates) {
            const auto bus = data.read<uint32_t>();
            const auto side = data.read<uint32_t>();
            if (bus > 2 || side) throw std::runtime_error("Unexpected cabinet routing");
            capture.header = data.read<uint32_t>();
            capture.micA = data.read<uint32_t>();
            capture.micB = data.read<uint32_t>();
            capture.feed = data.read<uint32_t>();
            capture.roomLeft = data.read<uint32_t>();
            capture.roomRight = data.read<uint32_t>();
            data.take(sizeof(uint32_t)); // Reserved capture field.
            capture.warm = data.read<uint32_t>();
        }
    }

    readChoices(data, mics, micCount, profileCount);
    readChoices(data, rooms, roomCount, profileCount);
    chunks.reserve(chunkCount);
    for (uint32_t index = 0; index < chunkCount; ++index) {
        const auto rawSize = data.read<uint32_t>();
        chunks.push_back({rawSize, data.take(data.read<uint32_t>())});
    }
    if (!data.empty()) throw std::runtime_error("Trailing cabinet data");

    // Keep silent room sends in the original profiles, but do not offer a
    // silent donor as a second "Off" option in the independent room chooser.
    std::erase_if(rooms, [this](const CaptureChoice& room) {
        const auto header = read(profiles[room.row].rates[1].header);
        ByteReader reader(header);
        reader.take(roomGainOffset);
        return reader.read<float>() == 0.f;
    });

    for (const auto& profile : profiles) profileNames.push_back(profile.label.c_str());
    for (unsigned slot = 0; slot < 2; ++slot) {
        micNames[slot] = {"From profile", "Off"};
        for (const auto& pick : mics) micLabels[slot].push_back(onCone(pick.label, slot));
        for (const auto& label : micLabels[slot]) micNames[slot].push_back(label.c_str());
    }
    roomNames = {"From profile", "Off"};
    for (const auto& pick : rooms) roomNames.push_back(pick.label.c_str());

    static const char* startup[]{"Captured startup", "After original silent warm-up"};
    const auto micItems = static_cast<uint32_t>(micNames[0].size());
    choices = {{
        {"cab.profile", "Microphone setup", profileCount, SUNSET_PROFILE, profileNames.data()},
        {"mic.a", "Microphone A", micItems, 0, micNames[0].data()},
        {"mic.b", "Microphone B", micItems, 0, micNames[1].data()},
        {"room.capture", "Room and room microphones", static_cast<uint32_t>(roomNames.size()), 0, roomNames.data()},
        {"capture.start", "Initial DSP state", 2, 1, startup},
    }};
}

Bytes Bank::read(uint32_t index) const {
    Bytes bytes;
    readInto(index, bytes);
    return bytes;
}

void Bank::readInto(uint32_t index, Bytes& bytes) const {
    const auto& chunk = chunks.at(index);
    bytes.resize(chunk.rawSize);
    if (chunk.rawSize == 0) return;
    uLongf length = chunk.rawSize;
    if (uncompress(bytes.data(), &length, chunk.compressed.data(), static_cast<uLong>(chunk.compressed.size())) != Z_OK
        || length != chunk.rawSize)
        throw std::runtime_error("Cannot expand cabinet response");
}

const Bank& bank() {
    static const Bank responses({sunset_asset, sunset_asset_size});
    return responses;
}

} // namespace sunset::cabinet
