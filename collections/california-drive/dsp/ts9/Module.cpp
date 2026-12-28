#include <tonecoil/dsp/abi/Slot.h>
#include "overscream.h"

namespace {
constexpr const char* quality[]{"Off", "On"};
constexpr tonecoil_choice_spec_v1 options[]{{"Oversample", "Oversample", 2, 1, quality}};
constexpr tonecoil_control_spec_v1 knobs[]{
    {"Drive", "Drive", "", 0, 10, 0.001, 9.375},
    {"Tone", "Tone", "", 0, 10, 0.001, 10},
    {"Level", "Level", "", 0, 10, 0.001, 6.328125}
};

class Module {
public:
    static const char* id() { return "fa1de2e2-102b-4edf-b3b5-23ceaeddedf0"; }
    static bool bypassed() { return false; }
    static double tail() { return 0; }
    static uint32_t latency() { return 0; }
    static bool controlVisible(uint32_t) { return true; }
    static std::span<const tonecoil_choice_spec_v1> choices() { return options; }
    static std::span<const tonecoil_control_spec_v1> controls() { return knobs; }

    void prepare(tonecoil::dsp::Format format, std::span<const uint32_t> selection,
                 std::span<const double> values) {
        channels = format.channels;
        for (auto& lane : circuit) {
            lane.set_oversample(selection[0] != 0);
            lane.prepare(static_cast<float>(format.rate), 65536);
        }
        for (uint32_t i = 0; i < values.size(); ++i) apply(i, values[i]);
    }

    void apply(uint32_t index, double value) {
        const float position = static_cast<float>(value) * 0.1f;
        for (auto& lane : circuit) {
            switch (index) {
                case 0: lane.set_drive(position); break;
                case 1: lane.set_tone(position); break;
                case 2: lane.set_volume(position); break;
            }
        }
    }

    void suspend() {
        for (auto& lane : circuit) lane.reset();
    }

    bool process(float* left, float* right, uint32_t frames) {
        circuit[0].process(left, left, frames);
        if (channels == 2) circuit[1].process(right, right, frames);
        return true;
    }

private:
    std::array<reyfx::OverScream, 2> circuit;
    uint32_t channels{};
};
}

#include <tonecoil/dsp/abi/Exports.inc>
extern "C" __attribute__((export_name("tc_suspend"))) void tc_suspend() { slot().effect.suspend(); }
