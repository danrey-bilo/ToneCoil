#pragma once
#include <cmath>
#include <string_view>

namespace tonecoil::localAudio
{
struct LocalLevels {
    double fullDb = 0.;
    double liteDb = 0.;
    bool dual = false;
};

inline constexpr char matchKey[] = "match_db";
inline constexpr char liteMatchKey[] = "lite_match_db";
inline constexpr double minMatchDb = -90., maxMatchDb = 36.;

inline bool validMatch(std::string_view key, double value)
{
    return (key == matchKey || key == liteMatchKey)
        && std::isfinite(value) && value >= minMatchDb && value <= maxMatchDb;
}
}
