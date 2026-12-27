#include "digital_delay.h"
#define DIGITAL 1
using Circuit = reyfx::DigitalDelay;
constexpr auto effectId = "1189979a-db5d-4dc1-9228-7bd974d8a8c5";
constexpr double tailTime = 12;
constexpr tonecoil_control_spec_v1 controlSpecs[]{
    {"Mode", "Mode", "", 0, 4, 1, 4},
    {"DelayTime", "Delay", "ms", 1, 2000, 1, 500},
    {"Feedback", "Feedback", "%", 0, 100, 0.001, 46.875},
    {"Filter", "Filter", "Hz", 20, 20000, 0.001, 1830.0584716796875},
    {"Mix", "Mix", "%", 0, 100, 0.001, 20.625},
    {"OutLevel", "Output", "", 0, 10, 0.001, 1},
    {"BPMSync", "BPM Sync", "", 0, 1, 1, 1},
    {"BPMMeter", "Division", "", 0, 17, 1, 9}};
