#include "legacy_chorus_module.h"
#define CHORUS 1
using Circuit = reyfx::LegacyChorusModule;
constexpr auto effectId = "bc6a9f33-ac11-41f8-973d-0327d4f3e018";
constexpr double tailTime = 0.1;
constexpr unsigned hostTempoIndex = 7;
constexpr unsigned syncIndex = 3;
constexpr unsigned controlMap[]{0, 1, 2, 3, 4};
constexpr tonecoil_control_spec_v1 controlSpecs[]{{"Rate", "Rate", "", 0, 10, 0.001, 2.94438},
                                                  {"Depth", "Depth", "", 0, 10, 0.001, 4.84375},
                                                  {"Level", "Level", "", 0, 10, 0.001, 5.15625},
                                                  {"BPMSync", "BPM Sync", "", 0, 1, 1, 0},
                                                  {"BPMMeter", "Division", "", 0, 13, 1, 3}};
