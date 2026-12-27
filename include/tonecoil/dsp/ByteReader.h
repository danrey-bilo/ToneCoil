#pragma once

#include <bit>
#include <cstdint>
#include <cstring>
#include <span>
#include <stdexcept>

namespace tonecoil::dsp {

class ByteReader {
public:
    explicit ByteReader(std::span<const uint8_t> bytes) : remaining(bytes) {}

    std::span<const uint8_t> take(size_t count) {
        if (count > remaining.size()) throw std::runtime_error("Truncated coefficient data");
        const auto result = remaining.first(count);
        remaining = remaining.subspan(count);
        return result;
    }

    template<class T>
    T read() {
        static_assert(std::endian::native == std::endian::little);
        T value;
        std::memcpy(&value, take(sizeof(T)).data(), sizeof(T));
        return value;
    }

    bool empty() const { return remaining.empty(); }

private:
    std::span<const uint8_t> remaining;
};

} // namespace tonecoil::dsp
