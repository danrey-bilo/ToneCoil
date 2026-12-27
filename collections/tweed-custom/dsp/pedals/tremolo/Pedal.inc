#include "tremolo_module.h"
#define TREMOLO 1
using Circuit = reyfx::TremoloModule;
constexpr auto effectId = "50378f09-a919-4dee-9bbe-c242403a52a2";
constexpr double tailTime = 0;
constexpr unsigned hostTempoIndex = 6;
constexpr unsigned syncIndex = 2;
constexpr unsigned controlMap[]{0, 1, 2, 3};
constexpr tonecoil_control_spec_v1 controlSpecs[]{{"Rate", "Rate", "", 0, 10, 0.001, 5.747913360595703},
                                                  {"Depth", "Depth", "", 0, 10, 0.001, 7.890625},
                                                  {"BPMSync", "BPM Sync", "", 0, 1, 1, 1},
                                                  {"BPMMeter", "Division", "", 0, 13, 1, 6}};
