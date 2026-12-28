#include "mark_iic_module.h"
using Circuit = reyfx::MarkIicModule;
static constexpr const char* effectId = "6e5c01fe-e1be-4e91-8657-74718ac8cb6e";
static constexpr double tailTime = 4.0;
static constexpr const char* labels7[] = {"Off", "On"};
static constexpr const char* labels8[] = {"Off", "On"};
static constexpr const char* labels9[] = {"Off", "On"};
static constexpr const char* labels10[] = {"Off", "On"};
static constexpr const char* labels11[] = {"Off", "On"};
static constexpr const char* labels12[] = {"Off", "On"};
static constexpr const char* labels13[] = {"Off", "On"};
static constexpr const char* labels21[] = {"Class A", "Simul-Class"};
static constexpr std::array<tonecoil_control_spec_v1, 14> controlSpecs {{
    {"Volume_MesaMarkIICPlus", "Volume 1", "", 0, 10, 0, 5.099999904632568},
    {"Treble_MesaMarkIICPlus", "Treble", "", 0, 10, 0, 8.09000015258789},
    {"Bass_MesaMarkIICPlus", "Bass", "", 0, 10, 0, 5.130000114440918},
    {"Middle_MesaMarkIICPlus", "Middle", "", 0, 10, 0, 6.659999847412109},
    {"Master_MesaMarkIICPlus", "Master 1", "", 0, 10, 0, 6.859999656677246},
    {"LeadDrive_MesaMarkIICPlus", "Lead Drive", "", 0, 10, 0, 9.350000381469727},
    {"LeadMaster_MesaMarkIICPlus", "Lead Master", "", 0, 10, 0, 10},
    {"Band80Hz_MesaMarkIICPlus", "80 Hz", "", 0, 10, 0, 6.399999618530273},
    {"Band240Hz_MesaMarkIICPlus", "240 Hz", "", 0, 10, 0, 5.099999904632568},
    {"Band750Hz_MesaMarkIICPlus", "750 Hz", "", 0, 10, 0, 3.4000000953674316},
    {"Band2200Hz_MesaMarkIICPlus", "2200 Hz", "", 0, 10, 0, 5.099999904632568},
    {"Band6600Hz_MesaMarkIICPlus", "6600 Hz", "", 0, 10, 0, 6.399999618530273},
    {"Presence_MesaMarkIICPlus", "Presence", "", 0, 10, 0, 7.010000228881836},
    {"Reverb_MesaMarkIICPlus", "Reverb", "", 0, 10, 0, 0}
}};
static constexpr std::array<tonecoil_choice_spec_v1, 8> choiceSpecs {{
    {"Bright1_MesaMarkIICPlus", "Volume 1 · Bright", 2, 0, labels7},
    {"TrebleShift_MesaMarkIICPlus", "Treble · Shift", 2, 1, labels8},
    {"BassShift_MesaMarkIICPlus", "Bass · Shift", 2, 0, labels9},
    {"Deep_MesaMarkIICPlus", "Master 1 · Deep", 2, 1, labels10},
    {"Lead_MesaMarkIICPlus", "Lead", 2, 1, labels11},
    {"Bright2_MesaMarkIICPlus", "Lead Master · Bright", 2, 0, labels12},
    {"Eq_MesaMarkIICPlus", "Graphic EQ", 2, 1, labels13},
    {"Class_MesaMarkIICPlus", "Power stage mode", 2, 0, labels21}
}};
static constexpr std::array<unsigned, 14> controlMap {{
    0, 1, 2, 3, 4, 5, 6, 14, 15, 16, 17, 18, 19, 20
}};
static constexpr std::array<unsigned, 8> choiceMap {{
    7, 8, 9, 10, 11, 12, 13, 21
}};
