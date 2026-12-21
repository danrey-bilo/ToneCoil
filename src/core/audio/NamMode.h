#pragma once
#include <cstdint>
#include <string_view>

namespace tonecoil::localAudio
{
inline constexpr char modeKey[] = "nam_mode";
inline constexpr char a2Label[] = "A2";
inline constexpr char a2LiteLabel[] = "A2 Lite";
inline constexpr std::uint32_t fullMode = 0, liteMode = 1;

inline bool validMode(std::string_view key, std::uint32_t index)
{
    return key == modeKey && (index == fullMode || index == liteMode);
}
}
