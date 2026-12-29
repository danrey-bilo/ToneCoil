#pragma once

namespace {
constexpr char deviceId[] = "e5c8acd3-3771-4df9-8d2e-ee33c8dd3d21";
constexpr uint32_t latencyFrames = 0;
constexpr double tailSeconds = 0;
constexpr std::array<tonecoil_choice_spec_v1, 0> options{};
constexpr tonecoil_control_spec_v1 knobs[]{
    {"Level", "Level", "", 0, 10, 0.001, 7.734375},
    {"Dist", "Dist", "", 0, 10, 0.001, 8.203125},
    {"ColorL", "Color Mix L", "", 0, 10, 0.001, 5.078125},
    {"ColorH", "Color Mix H", "", 0, 10, 0.001, 2.8125}
};
}
