#include "pro57custom_module.h"
using Circuit = reyfx::Pro57customModule;
using Layout = reyfx::Pro57customLayout;
const auto& rateBanks = reyfx::pro57customBanks;
constexpr auto effectId = "6c421302-9602-4ee8-b94a-672aa24cdde4";
constexpr uint32_t padIndex = uint32_t(7);
constexpr tonecoil_control_spec_v1 controlSpecs[]{
    {"Input_FenderCustomPro", "Channel", "", 0, 1, 1, 1},
    {"Bridge_FenderCustomPro", "Bridge", "", 0, 1, 1, 0},
    {"Presence_FenderCustomPro", "Presence", "", 1, 12, 0.001, 11},
    {"Bass_FenderCustomPro", "Bass", "", 1, 12, 0.001, 7.499999523162842},
    {"Treble_FenderCustomPro", "Treble", "", 1, 12, 0.001, 10.5},
    {"VolInst_FenderCustomPro", "Instrument Volume", "", 1, 12, 0.001, 2.4600000381469727},
    {"VolMic_FenderCustomPro", "Mic Volume", "", 1, 12, 0.001, 4.5},
    {"jack", "Input jack", "", 1, 2, 1, 1}};
