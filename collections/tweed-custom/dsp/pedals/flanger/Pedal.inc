#include "legacy_flanger_module.h"
#define FLANGER 1
using Circuit = reyfx::LegacyFlangerModule;
constexpr auto effectId = "7ccf016f-e540-4e46-a124-8f19ce5ab2b1";
constexpr double tailTime = 1;
constexpr unsigned hostTempoIndex = 8;
constexpr unsigned syncIndex = 4;
constexpr unsigned controlMap[]{0, 1, 2, 3, 4, 5};
constexpr tonecoil_control_spec_v1 controlSpecs[]{{"Rate", "Rate", "", 0, 10, 0.001, 1.71875},
                                                  {"Depth", "Depth", "", 0, 10, 0.001, 4.875},
                                                  {"Feedback", "Feedback", "", 0, 10, 0.001, 6.5625},
                                                  {"Level", "Level", "", 0, 10, 0.001, 5.15625},
                                                  {"BPMSync", "BPM Sync", "", 0, 1, 1, 0},
                                                  {"BPMMeter", "Division", "", 0, 13, 1, 3}};
