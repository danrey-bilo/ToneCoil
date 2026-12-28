#include "california_tweed_module.h"
using Circuit = reyfx::CaliforniaTweedModule;
static constexpr const char* effectId = "d9aa41f9-4e51-4719-929c-251d07f2f276";
static constexpr double tailTime = 4.0;
static constexpr const char* labels6[] = {"2 W", "10 W", "20 W", "30 W", "40 W"};
static constexpr std::array<tonecoil_control_spec_v1, 7> controlSpecs {{
    {"Gain_CaliforniaTweed", "Gain", "", 0, 10, 0, 5.260000228881836},
    {"Treble_CaliforniaTweed", "Treble", "", 0, 10, 0, 6.159999847412109},
    {"Mid_CaliforniaTweed", "Mid", "", 0, 10, 0, 6.300000190734863},
    {"Bass_CaliforniaTweed", "Bass", "", 0, 10, 0, 2.3499999046325684},
    {"Presence_CaliforniaTweed", "Presence", "", 0, 10, 0, 6.670000076293945},
    {"Reverb_CaliforniaTweed", "Reverb", "", 0, 10, 0, 1.840000033378601},
    {"Master_CaliforniaTweed", "Master", "", 0, 10, 0, 8.949999809265137}
}};
static constexpr std::array<tonecoil_choice_spec_v1, 1> choiceSpecs {{
    {"MultiWatt", "Multi-Watt", 5, 4, labels6}
}};
static constexpr std::array<unsigned, 7> controlMap {{
    0, 1, 2, 3, 4, 5, 7
}};
static constexpr std::array<unsigned, 1> choiceMap {{
    6
}};
