#pragma once
#include <string_view>

namespace tonecoil::localAudio
{
inline constexpr char namPrefix[] = "local-nam-";
inline constexpr char irPrefix[] = "local-ir-";

inline bool hasNamPrefix(std::string_view id)
{
    return id.starts_with(namPrefix);
}

inline bool isId(std::string_view id)
{
    constexpr auto encodedHashLength = 64;
    const std::string_view prefix = hasNamPrefix(id) ? namPrefix : irPrefix;
    return id.starts_with(prefix) && id.size() == prefix.size() + encodedHashLength
        && id.find_first_not_of("0123456789abcdef", prefix.size()) == std::string_view::npos;
}
}
