#pragma once

namespace {
constexpr char deviceId[] = "0455f997-43ca-4c9b-9269-286a19d10d48";
constexpr uint32_t latencyFrames = 0;
constexpr double tailSeconds = 0;
constexpr std::array<tonecoil_choice_spec_v1, 0> options{};
constexpr tonecoil_control_spec_v1 knobs[]{
    {"Release", "Release", "ms", 20, 1500, 0.001, 200},
    {"ThresholdDB", "Threshold", "dB", -100, 0, 0.001, -100},
    {"Depth", "Reduction", "dB", -100, -20, 0.001, -60}
};
}
