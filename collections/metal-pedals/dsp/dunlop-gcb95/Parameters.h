#pragma once

namespace {
constexpr char deviceId[] = "6482748e-9382-4ad6-b284-5c29ee50f2d7";
constexpr uint32_t latencyFrames = 0;
constexpr double tailSeconds = 0;
constexpr const char* modes[]{"On", "Auto"};
constexpr tonecoil_choice_spec_v1 options[]{{"Mode", "Mode", 2, 0, modes}};
constexpr tonecoil_control_spec_v1 knobs[]{
    {"Wah", "Wah", "%", 0, 100, 0.001, 28.125}
};
}
