// Control order follows the original Aqua parameter registry.
#include "satch_dist_module.h"
namespace {
using Engine = reyfx::SatchDistModule;
constexpr const char* uid = "67f25e2b-1c3f-40ff-9ad2-635d782416af";
constexpr std::span<const tonecoil_choice_spec_v1> switches{};
constexpr tonecoil_control_spec_v1 knobs[] = {
    {"Dist", "Dist", "", 0, 10, 0.001, 7},
    {"Level", "Level", "", 0, 10, 0.001, 5},
    {"Tone", "Tone", "", 0, 10, 0.001, 6},
};
}
