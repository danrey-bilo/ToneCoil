#pragma once

namespace {
constexpr char deviceId[] = "babadeaf-9c28-4641-8fa9-d7366a3238a2";
constexpr uint32_t latencyFrames = 0;
constexpr double tailSeconds = 0;
constexpr std::array<tonecoil_choice_spec_v1, 0> options{};
constexpr tonecoil_control_spec_v1 knobs[]{
    {"Level", "Volume", "dB", -15, 15, 0.001, 0},
    {"Band31", "31.25 Hz", "dB", -15, 15, 0.001, 0},
    {"Band62", "62.5 Hz", "dB", -15, 15, 0.001, 0},
    {"Band125", "125 Hz", "dB", -15, 15, 0.001, 0},
    {"Band250", "250 Hz", "dB", -15, 15, 0.001, 0},
    {"Band500", "500 Hz", "dB", -15, 15, 0.001, 0},
    {"Band1000", "1 kHz", "dB", -15, 15, 0.001, 0},
    {"Band2000", "2 kHz", "dB", -15, 15, 0.001, 0},
    {"Band4000", "4 kHz", "dB", -15, 15, 0.001, 0},
    {"Band8000", "8 kHz", "dB", -15, 15, 0.001, 0},
    {"Band16000", "16 kHz", "dB", -15, 15, 0.001, 0}
};
}
