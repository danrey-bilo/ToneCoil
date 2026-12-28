#include "triplecrown_module.h"
using Circuit = reyfx::TriplecrownModule;
static constexpr const char* effectId = "2ed4e896-6cf4-40ee-bc12-15f0c4d38b65";
static constexpr double tailTime = 4.0;
static constexpr const char* labels2[] = {"Ch 1", "Ch 2", "Ch 3"};
static constexpr const char* labels3[] = {"Normal", "Tight"};
static constexpr const char* labels11[] = {"3 W", "7 W", "20 W", "50 W", "100 W"};
static constexpr const char* labels12[] = {"Normal", "Tight"};
static constexpr const char* labels20[] = {"3 W", "7 W", "20 W", "50 W", "100 W"};
static constexpr const char* labels21[] = {"Normal", "Drive"};
static constexpr const char* labels29[] = {"3 W", "7 W", "20 W", "50 W", "100 W"};
static constexpr const char* labels30[] = {"Off", "On"};
static constexpr const char* labels31[] = {"Off", "On"};
static constexpr const char* labels32[] = {"EL34", "6L6"};
static constexpr std::array<tonecoil_control_spec_v1, 23> controlSpecs {{
    {"Output_MesaTripleCrown", "Output", "", 0, 10, 0, 7.423749923706055},
    {"Solo_MesaTripleCrown", "Solo", "", 0, 10, 0, 7.737969875335693},
    {"Ch1_Gain_MesaTripleCrown", "HI · Gain", "", 0, 10, 0, 4.956719875335693},
    {"Ch1_Master_MesaTripleCrown", "HI · Master", "", 0, 10, 0, 4.502130031585693},
    {"Ch1_Presence_MesaTripleCrown", "HI · Presence", "", 0, 10, 0, 5.6003098487854},
    {"Ch1_Treble_MesaTripleCrown", "HI · Treble", "", 0, 10, 0, 4.66657018661499},
    {"Ch1_Mid_MesaTripleCrown", "HI · Mid", "", 0, 10, 0, 5.740779876708984},
    {"Ch1_Bass_MesaTripleCrown", "HI · Bass", "", 0, 10, 0, 6.865940093994141},
    {"Ch1_Reverb_MesaTripleCrown", "HI · Reverb", "", 0, 10, 0, 0},
    {"Ch2_Gain_MesaTripleCrown", "LO · Gain", "", 0, 10, 0, 3.1528801918029785},
    {"Ch2_Master_MesaTripleCrown", "LO · Master", "", 0, 10, 0, 4.665929794311523},
    {"Ch2_Presence_MesaTripleCrown", "LO · Presence", "", 0, 10, 0, 6.626090049743652},
    {"Ch2_Treble_MesaTripleCrown", "LO · Treble", "", 0, 10, 0, 5.824689865112305},
    {"Ch2_Mid_MesaTripleCrown", "LO · Mid", "", 0, 10, 0, 5.341869354248047},
    {"Ch2_Bass_MesaTripleCrown", "LO · Bass", "", 0, 10, 0, 5.78125},
    {"Ch2_Reverb_MesaTripleCrown", "LO · Reverb", "", 0, 10, 0, 1.760779857635498},
    {"Ch3_Gain_MesaTripleCrown", "Clean · Gain", "", 0, 10, 0, 7.279210090637207},
    {"Ch3_Master_MesaTripleCrown", "Clean · Master", "", 0, 10, 0, 4.340939998626709},
    {"Ch3_Presence_MesaTripleCrown", "Clean · Presence", "", 0, 10, 0, 6.680930137634277},
    {"Ch3_Treble_MesaTripleCrown", "Clean · Treble", "", 0, 10, 0, 5.941880226135254},
    {"Ch3_Mid_MesaTripleCrown", "Clean · Mid", "", 0, 10, 0, 4.023749828338623},
    {"Ch3_Bass_MesaTripleCrown", "Clean · Bass", "", 0, 10, 0, 5.411250114440918},
    {"Ch3_Reverb_MesaTripleCrown", "Clean · Reverb", "", 0, 10, 0, 4}
}};
static constexpr std::array<tonecoil_choice_spec_v1, 10> choiceSpecs {{
    {"Channel_MesaTripleCrown", "Channel", 3, 2, labels2},
    {"Ch1_NormalTight_MesaTripleCrown", "HI · Normal / Tight", 2, 1, labels3},
    {"Ch1_MultiSoak_MesaTripleCrown", "HI · Multi-Soak", 5, 4, labels11},
    {"Ch2_NormalTight_MesaTripleCrown", "LO · Normal / Tight", 2, 1, labels12},
    {"Ch2_MultiSoak_MesaTripleCrown", "LO · Multi-Soak", 5, 4, labels20},
    {"Ch3_NormalDrive_MesaTripleCrown", "Clean · Normal / Drive", 2, 0, labels21},
    {"Ch3_MultiSoak_MesaTripleCrown", "Clean · Multi-Soak", 5, 4, labels29},
    {"ReverbOn_MesaTripleCrown", "Reverb", 2, 1, labels30},
    {"SoloOn_MesaTripleCrown", "Solo switch", 2, 0, labels31},
    {"EL34_6L6_MesaTripleCrown", "Bias select", 2, 0, labels32}
}};
static constexpr std::array<unsigned, 23> controlMap {{
    0, 1, 4, 5, 6, 7, 8, 9, 10, 13, 14, 15, 16, 17, 18, 19, 22, 23, 24, 25, 26, 27, 28
}};
static constexpr std::array<unsigned, 10> choiceMap {{
    2, 3, 11, 12, 20, 21, 29, 30, 31, 32
}};
