// Control order follows the original Aqua parameter registry.
#include "satch_over_module.h"
namespace {
using Engine = reyfx::SatchOverModule;
constexpr const char* uid = "fc48618d-3dc3-4d3a-9183-fa3362bd277d";
constexpr std::span<const tonecoil_choice_spec_v1> switches{};
constexpr tonecoil_control_spec_v1 knobs[] = {
    {"Drive", "Drive", "", 0, 10, 0.001, 7},
    {"Level", "Level", "", 0, 10, 0.001, 6},
};
}
