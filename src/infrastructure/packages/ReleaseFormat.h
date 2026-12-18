#pragma once
#include <juce_core/juce_core.h>
#include <array>
#include <optional>
#include <string_view>

namespace tonecoil::releaseFormat
{
inline constexpr auto hexDigits = "0123456789abcdef";

inline bool isUuid(std::string_view value)
{
    if (value.size() != 36 || value == "00000000-0000-0000-0000-000000000000") return false;
    for (size_t i = 0; i < value.size(); ++i) {
        const bool separator = i == 8 || i == 13 || i == 18 || i == 23;
        if (separator ? value[i] != '-' : std::string_view(hexDigits).find(value[i]) == value.npos)
            return false;
    }
    return true;
}

inline bool isDigest(const juce::String& value)
{
    return value.length() == 64 && value.containsOnly(hexDigits);
}

inline std::optional<std::array<int,3>> parseVersion(const juce::String& text)
{
    const auto parts = juce::StringArray::fromTokens(text, ".", "");
    if (parts.size() != 3 || parts.joinIntoString(".") != text) return {};
    std::array<int,3> version{};
    for (int i = 0; i < parts.size(); ++i) {
        const auto& part = parts[i];
        if (part.isEmpty() || part.length() > 9 || !part.containsOnly("0123456789")
            || (part.length() > 1 && part.startsWithChar('0'))) return {};
        version[static_cast<size_t>(i)] = part.getIntValue();
    }
    return version;
}

inline bool parseVersion(const juce::String& text, std::array<int,3>& result)
{
    const auto parsed = parseVersion(text);
    if (!parsed) return false;
    result = *parsed;
    return true;
}
}
