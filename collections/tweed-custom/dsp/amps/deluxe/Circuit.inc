#include "deluxe57custom_module.h"
using Circuit = reyfx::Deluxe57customModule;
using Layout = reyfx::Deluxe57customLayout;
const auto& rateBanks = reyfx::deluxe57customBanks;
constexpr auto effectId = "bf860ad9-cd8a-425b-8049-29211fce237a";
constexpr uint32_t padIndex = uint32_t(5);
constexpr tonecoil_control_spec_v1 controlSpecs[]{
    {"Input_Fender57CustomDeluxe", "Channel", "", 0, 1, 1, 0},
    {"Bridge_Fender57CustomDeluxe", "Bridge", "", 0, 1, 1, 0},
    {"Tone_Fender57CustomDeluxe", "Tone", "", 1, 12, 0.001, 10.899999618530273},
    {"InstVol_Fender57CustomDeluxe", "Instrument Volume", "", 1, 12, 0.001, 2},
    {"MicVol_Fender57CustomDeluxe", "Mic Volume", "", 1, 12, 0.001, 2},
    {"jack", "Input jack", "", 1, 2, 1, 1}};
