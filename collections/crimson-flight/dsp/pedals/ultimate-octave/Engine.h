// Control order follows the original Aqua parameter registry.
#include "satch_octave_module.h"
namespace {
using Engine = reyfx::SatchOctaveModule;
constexpr const char* uid = "84de10c4-22cf-4e69-9c2d-b7fbc7a8cea2";
constexpr const char* states[] = {"Off", "On"};
constexpr tonecoil_choice_spec_v1 switches[] = {
    {"Fat", "Fat", 2, 1, states},
    {"OctaveUp", "OctaveUp", 2, 1, states},
};
constexpr tonecoil_control_spec_v1 knobs[] = {
    {"Dist", "Dist", "", 0, 10, 0.001, 7},
    {"Level", "Level", "", 0, 10, 0.001, 2},
    {"Tone", "Tone", "", 0, 10, 0.001, 2.42},
};
}
