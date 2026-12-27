#include "champ57custom_module.h"
using Circuit = reyfx::Champ57customModule;
using Layout = reyfx::Champ57customLayout;
const auto& rateBanks = reyfx::champ57customBanks;
constexpr auto effectId = "a0fa7c56-0772-4ddd-9320-c2ee254a3c4a";
constexpr uint32_t padIndex = uint32_t(-1);
constexpr tonecoil_control_spec_v1 controlSpecs[]{
    {"Volume_Fender57CustomChamp", "Volume", "", 1, 12, 0.001, 5},
    {"Input_Fender57CustomChamp", "Input", "", 0, 1, 1, 0}};
