#include <tonecoil/dsp/abi/Slot.h>
#include <array>
#include "Parameters.h"
#include "Circuit.h"

namespace {
class Module {
public:
    static const char* id() { return deviceId; }
    static bool bypassed() { return false; }
    static double tail() { return tailSeconds; }
    static uint32_t latency() { return latencyFrames; }
    static bool controlVisible(uint32_t) { return true; }
    static std::span<const tonecoil_choice_spec_v1> choices() { return options; }
    static std::span<const tonecoil_control_spec_v1> controls() { return knobs; }

    void prepare(tonecoil::dsp::Format format, std::span<const uint32_t> selection,
                 std::span<const double> values) {
        channels = format.channels;
        for (uint32_t i = 0; i < channels; ++i)
            circuit[i].prepare(static_cast<float>(format.rate), selection, values);
    }

    void apply(uint32_t index, double value) {
        for (uint32_t i = 0; i < channels; ++i)
            circuit[i].apply(index, static_cast<float>(value));
    }

    void suspend() {
        for (uint32_t i = 0; i < channels; ++i) circuit[i].reset();
    }

    bool process(float* left, float* right, uint32_t frames) {
        circuit[0].process(left, frames);
        if (channels == 2) circuit[1].process(right, frames);
        return true;
    }

private:
    std::array<Circuit, 2> circuit;
    uint32_t channels{};
};
}

#include <tonecoil/dsp/abi/Exports.inc>
extern "C" __attribute__((export_name("tc_suspend"))) void tc_suspend() { slot().effect.suspend(); }
