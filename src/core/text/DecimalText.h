#pragma once
#include <charconv>
#include <cmath>
#include <string>
#include <string_view>
#ifdef __APPLE__
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#endif

namespace tonecoil::decimal
{
template <typename Number>
bool read(std::string_view text, Number& value)
{
    if (text.empty() || text.front() == '+') return false;
#ifdef __APPLE__
    // Apple libc++ does not implement floating-point from_chars on the target SDK.
    std::istringstream input{std::string(text)};
    input.imbue(std::locale::classic());
    input >> std::noskipws >> value;
    return !input.fail() && input.eof() && std::isfinite(value);
#else
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, value);
    return result.ec == std::errc{} && result.ptr == end && std::isfinite(value);
#endif
}

inline std::string write(double value)
{
#ifdef __APPLE__
    std::ostringstream output;
    output.imbue(std::locale::classic());
    output << std::setprecision(std::numeric_limits<double>::max_digits10) << value;
    return output.str();
#else
    char text[64];
    const auto result = std::to_chars(text, text + sizeof(text), value);
    return std::string(text, result.ptr);
#endif
}
}
