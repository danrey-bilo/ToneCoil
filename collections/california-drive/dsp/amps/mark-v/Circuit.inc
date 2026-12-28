#include "mark_v_module.h"
using Circuit = reyfx::MarkVModule;
static constexpr const char* effectId = "d31154a9-8b5f-4abf-b079-d2e728d2c564";
static constexpr double tailTime = 4.0;
static constexpr const char* labels2[] = {"Off", "On"};
static constexpr const char* labels3[] = {"Ch 1", "Ch 2", "Ch 3"};
static constexpr const char* labels4[] = {"Full", "Tweed"};
static constexpr const char* labels5[] = {"Clean", "Fat", "Tweed"};
static constexpr const char* labels6[] = {"Off", "On"};
static constexpr const char* labels7[] = {"90 W", "45 W", "10 W"};
static constexpr const char* labels8[] = {"Normal", "Bold"};
static constexpr const char* labels16[] = {"Diode", "Tube"};
static constexpr const char* labels17[] = {"Edge", "Crunch", "Mark 1"};
static constexpr const char* labels18[] = {"Off", "On"};
static constexpr const char* labels19[] = {"90 W", "45 W", "10 W"};
static constexpr const char* labels20[] = {"Normal", "Thick"};
static constexpr const char* labels28[] = {"Diode", "Tube"};
static constexpr const char* labels29[] = {"MK 2", "MK 4", "Extreme"};
static constexpr const char* labels30[] = {"Off", "On"};
static constexpr const char* labels31[] = {"90 W", "45 W", "10 W"};
static constexpr const char* labels32[] = {"Normal", "Bright"};
static constexpr const char* labels40[] = {"Pentode", "Triode"};
static constexpr const char* labels41[] = {"Sliders", "Preset"};
static constexpr const char* labels42[] = {"Sliders", "Preset"};
static constexpr const char* labels43[] = {"Sliders", "Preset"};
static constexpr const char* labels53[] = {"EL34", "6L6"};
static constexpr std::array<tonecoil_control_spec_v1, 32> controlSpecs {{
    {"Output_MesaMarkV", "Output", "", 0, 10, 0, 4.318270206451416},
    {"Solo_MesaMarkV", "Solo", "", 0, 10, 0, 6.975940704345703},
    {"Ch1_Gain_MesaMarkV", "CH 1 · Gain", "", 0, 10, 0, 7.5},
    {"Ch1_Master_MesaMarkV", "CH 1 · Master", "", 0, 10, 0, 2.849839925765991},
    {"Ch1_Presence_MesaMarkV", "CH 1 · Presence", "", 0, 10, 0, 5},
    {"Ch1_Treble_MesaMarkV", "CH 1 · Treble", "", 0, 10, 0, 6.639999866485596},
    {"Ch1_Mid_MesaMarkV", "CH 1 · Mid", "", 0, 10, 0, 5},
    {"Ch1_Bass_MesaMarkV", "CH 1 · Bass", "", 0, 10, 0, 6.940000057220459},
    {"Ch1_Reverb_MesaMarkV", "CH 1 · Reverb", "", 0, 10, 0, 5},
    {"Ch2_Gain_MesaMarkV", "CH 2 · Gain", "", 0, 10, 0, 6.989999771118164},
    {"Ch2_Master_MesaMarkV", "CH 2 · Master", "", 0, 10, 0, 6.059999942779541},
    {"Ch2_Presence_MesaMarkV", "CH 2 · Presence", "", 0, 10, 0, 4.590000152587891},
    {"Ch2_Treble_MesaMarkV", "CH 2 · Treble", "", 0, 10, 0, 4.480000019073486},
    {"Ch2_Mid_MesaMarkV", "CH 2 · Mid", "", 0, 10, 0, 5.539999961853027},
    {"Ch2_Bass_MesaMarkV", "CH 2 · Bass", "", 0, 10, 0, 4.679999828338623},
    {"Ch2_Reverb_MesaMarkV", "CH 2 · Reverb", "", 0, 10, 0, 2.9203100204467773},
    {"Ch3_Gain_MesaMarkV", "CH 3 · Gain", "", 0, 10, 0, 8.640000343322754},
    {"Ch3_Master_MesaMarkV", "CH 3 · Master", "", 0, 10, 0, 7.639999866485596},
    {"Ch3_Presence_MesaMarkV", "CH 3 · Presence", "", 0, 10, 0, 6.902660369873047},
    {"Ch3_Treble_MesaMarkV", "CH 3 · Treble", "", 0, 10, 0, 6.597499847412109},
    {"Ch3_Mid_MesaMarkV", "CH 3 · Mid", "", 0, 10, 0, 3.3399999141693115},
    {"Ch3_Bass_MesaMarkV", "CH 3 · Bass", "", 0, 10, 0, 4.059999942779541},
    {"Ch3_Reverb_MesaMarkV", "CH 3 · Reverb", "", 0, 10, 0, 1.309999942779541},
    {"Eq80Hz_MesaMarkV", "EQ · 80 Hz", "", -10, 10, 0, 1.123329997062683},
    {"Eq240Hz_MesaMarkV", "EQ · 240 Hz", "", -10, 10, 0, 0},
    {"Eq750Hz_MesaMarkV", "EQ · 750 Hz", "", -10, 10, 0, -1.4570300579071045},
    {"Eq2200Hz_MesaMarkV", "EQ · 2200 Hz", "", -10, 10, 0, -0.10000000149011612},
    {"Eq6600Hz_MesaMarkV", "EQ · 6600 Hz", "", -10, 10, 0, 0.8024600148200989},
    {"PresetDepth1_MesaMarkV", "CH 1 · Preset depth", "", 0, 10, 0, 5},
    {"PresetDepth2_MesaMarkV", "CH 2 · Preset depth", "", 0, 10, 0, 5},
    {"PresetDepth3_MesaMarkV", "CH 3 · Preset depth", "", 0, 10, 0, 5},
    {"SendKnob_MesaMarkV", "Send level", "", 0, 10, 0, 5}
}};
static constexpr std::array<tonecoil_choice_spec_v1, 22> choiceSpecs {{
    {"SoloOn_MesaMarkV", "Solo", 2, 0, labels2},
    {"Channel_MesaMarkV", "Channel select", 3, 2, labels3},
    {"FullTweed_MesaMarkV", "Full / Variac", 2, 0, labels4},
    {"Ch1_CleanFatTweed_MesaMarkV", "CH 1 · Mode", 3, 0, labels5},
    {"Ch1_EqOnOff_MesaMarkV", "CH 1 · EQ", 2, 0, labels6},
    {"Ch1_Watt_MesaMarkV", "CH 1 · Power", 3, 0, labels7},
    {"Ch1_NormalBold_MesaMarkV", "CH 1 · Normal / Bold", 2, 0, labels8},
    {"Ch1_DiodeTube_MesaMarkV", "CH 1 · Rectifier", 2, 0, labels16},
    {"Ch2_EdgeCrunchMark1_MesaMarkV", "CH 2 · Mode", 3, 0, labels17},
    {"Ch2_EqOnOff_MesaMarkV", "CH 2 · EQ", 2, 0, labels18},
    {"Ch2_Watt_MesaMarkV", "CH 2 · Power", 3, 0, labels19},
    {"Ch2_NormalThick_MesaMarkV", "CH 2 · Normal / Thick", 2, 0, labels20},
    {"Ch2_DiodeTube_MesaMarkV", "CH 2 · Rectifier", 2, 0, labels28},
    {"Ch3_MK2MK4Extreme_MesaMarkV", "CH 3 · Mode", 3, 0, labels29},
    {"Ch3_EqOnOff_MesaMarkV", "CH 3 · EQ", 2, 1, labels30},
    {"Ch3_Watt_MesaMarkV", "CH 3 · Power", 3, 0, labels31},
    {"Ch3_NormalBright_MesaMarkV", "CH 3 · Normal / Bright", 2, 0, labels32},
    {"Ch3_PentodeTriode_MesaMarkV", "CH 3 · Pentode / Triode", 2, 1, labels40},
    {"SlidersPreset1_MesaMarkV", "CH 1 · EQ source", 2, 0, labels41},
    {"SlidersPreset2_MesaMarkV", "CH 2 · EQ source", 2, 0, labels42},
    {"SlidersPreset3_MesaMarkV", "CH 3 · EQ source", 2, 0, labels43},
    {"EL34_6L6_MesaMarkV", "Bias · EL34 / 6L6", 2, 1, labels53}
}};
static constexpr std::array<unsigned, 32> controlMap {{
    0, 1, 9, 10, 11, 12, 13, 14, 15, 21, 22, 23, 24, 25, 26, 27, 33, 34, 35, 36, 37, 38, 39, 44, 45, 46, 47, 48, 49, 50, 51, 52
}};
static constexpr std::array<unsigned, 22> choiceMap {{
    2, 3, 4, 5, 6, 7, 8, 16, 17, 18, 19, 20, 28, 29, 30, 31, 32, 40, 41, 42, 43, 53
}};
