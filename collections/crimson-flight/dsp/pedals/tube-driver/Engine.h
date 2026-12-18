// Control order follows the original Aqua parameter registry.
#include "tube_driver_module.h"
namespace {
using Engine = reyfx::TubeDriverModule;
constexpr const char* uid = "be3bb897-6e7d-4d9a-ba58-8a034919dc3b";
constexpr std::span<const tonecoil_choice_spec_v1> switches{};
constexpr tonecoil_control_spec_v1 knobs[] = {
    {"Drive", "Drive", "", 0, 10, 0.001, 6},
    {"Level", "Level", "", 0, 10, 0.001, 7},
    {"EqLo", "EqLo", "", 0, 10, 0.001, 5},
    {"EqHi", "EqHi", "", 0, 10, 0.001, 4.5},
};
}
