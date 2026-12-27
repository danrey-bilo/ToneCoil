#include "twin57custom_module.h"
using Circuit = reyfx::Twin57customModule;
using Layout = reyfx::Twin57customLayout;
const auto& rateBanks = reyfx::twin57customBanks;
constexpr auto effectId = "4c9e667b-932a-42e3-a5d8-a9d9374c9959";
constexpr uint32_t padIndex = uint32_t(6);
constexpr tonecoil_control_spec_v1 controlSpecs[]{
    {"Input_FenderCustomTwin", "Channel", "", 0, 1, 1, 0},
    {"Presence_FenderCustomTwin", "Presence", "", 1, 12, 0.001, 2},
    {"Bass_FenderCustomTwin", "Bass", "", 1, 12, 0.001, 8},
    {"Treble_FenderCustomTwin", "Treble", "", 1, 12, 0.001, 6.5},
    {"VolBright_FenderCustomTwin", "Bright Volume", "", 1, 12, 0.001, 5},
    {"VolNormal_FenderCustomTwin", "Normal Volume", "", 1, 12, 0.001, 5},
    {"jack", "Input jack", "", 1, 2, 1, 1}};
