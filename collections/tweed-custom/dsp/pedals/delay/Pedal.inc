#include "delay_stomp_module.h"
#define DELAY 1
using Circuit = reyfx::DelayStompModule;
constexpr auto effectId = "e11b1dc5-1f7d-42ad-af30-0539b3646b3c";
constexpr double tailTime = 12;
constexpr unsigned hostTempoIndex = 7;
constexpr unsigned syncIndex = 3;
constexpr unsigned controlMap[]{0, 1, 2, 3, 4};
constexpr tonecoil_control_spec_v1 controlSpecs[]{{"Delay", "Delay", "ms", 1, 2000, 1, 500},
                                                  {"Feedback", "Feedback", "%", 0, 100, 0.001, 40.625},
                                                  {"Level", "Level", "", 0, 10, 0.001, 1.71875},
                                                  {"BPMSync", "BPM Sync", "", 0, 1, 1, 1},
                                                  {"BPMMeter", "Division", "", 0, 13, 1, 6}};
