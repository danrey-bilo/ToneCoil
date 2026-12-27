#include "Bank.h"
#include "audio/ByteReader.h"
extern "C" {
#include "zlib.h"
}
#include <cstring>
#include <utility>

extern "C" const uint8_t sunset_asset[];
extern "C" const uint32_t sunset_asset_size;

namespace sunset::cabinet {
namespace {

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

    for (const auto& profile : profiles) profileNames.push_back(profile.label.c_str());
    micNames = {"From profile", "Off"};
    for (const auto& pick : mics) micNames.push_back(pick.label.c_str());
    roomNames = {"From profile", "Off"};
    for (const auto& pick : rooms) roomNames.push_back(pick.label.c_str());

    static const char* startup[]{"Captured startup", "After original silent warm-up"};
    const auto micItems = static_cast<uint32_t>(micNames.size());
    choices = {{
        {"cab.profile", "Microphone setup", profileCount, SUNSET_PROFILE, profileNames.data()},
        {"mic.a", "Microphone A", micItems, 0, micNames.data()},
        {"mic.b", "Microphone B", micItems, 0, micNames.data()},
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
