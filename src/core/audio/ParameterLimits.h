#pragma once

#include <cstddef>
#include <string_view>

namespace tonecoil::limits {
inline constexpr unsigned choices = 128;
inline constexpr unsigned controls = 256;
inline constexpr unsigned choiceItems = 8192;
inline constexpr unsigned keyBytes = 64;
inline constexpr unsigned labelBytes = 512;
inline constexpr std::size_t catalogBytes = 64u * 1024u * 1024u;

inline constexpr bool validKey(std::string_view key) {
    return !key.empty() && key.size() <= keyBytes
        && key.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-") == key.npos;
}
}
