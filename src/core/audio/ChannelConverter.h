#pragma once
#include <string_view>

namespace tonecoil::converter {
inline constexpr char splitId[] = "463dfedd-67b3-5854-84ad-841d671ab9ae";
inline constexpr char sumId[] = "106c5187-3728-58eb-ba94-d5942024bee0";
inline constexpr char leftGain[] = "leftGainDb", rightGain[] = "rightGainDb";
inline constexpr char warmup[] = "routing.warmup";
inline constexpr double minDb = -60., maxDb = 12.;
inline bool isBuiltIn(std::string_view id) { return id == splitId || id == sumId; }
inline bool validGain(std::string_view key, double value) {
    return (key == leftGain || key == rightGain) && value >= minDb && value <= maxDb;
}
}
