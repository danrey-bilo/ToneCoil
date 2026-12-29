#pragma once

namespace {
constexpr char deviceId[] = "e2b29e5c-33a0-41f0-9d54-dc749d371fe0";
constexpr uint32_t latencyFrames = 1;
constexpr double tailSeconds = 0.2;
constexpr std::array<tonecoil_choice_spec_v1, 0> options{};
constexpr tonecoil_control_spec_v1 knobs[]{
    {"Coarse", "Coarse", "st", -24, 24, 1, 0},
    {"Fine", "Fine", "ct", -50, 50, 1, 10},
    {"Level", "Level", "", 0, 10, 0.001, 5.15625}
};
}
