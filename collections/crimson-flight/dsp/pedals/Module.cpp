#include "abi/Slot.h"
#include "audio/Blocks.h"
#include "Engine.h"

namespace {
class Module {
public:
    static const char* id() { return uid; }
    static bool bypassed() { return false; }
    static uint32_t latency() { return 0; }
    static double tail() { return 0; }
    static bool controlVisible(uint32_t) { return true; }
    static std::span<const tonecoil_choice_spec_v1> choices() { return switches; }
    static std::span<const tonecoil_control_spec_v1> controls() { return knobs; }

    void prepare(sunset::Format format, std::span<const uint32_t> selection, std::span<const double> values) {
        stereo = format.channels == 2;
        // Match Aqua's cold start at factory settings, then apply stored fields in
        // physical parameter order. Each engine maintains its own 64-frame clock.
        effect.prepare(static_cast<float>(format.rate));
        effect.raw.shareIdenticalInput();
        for (size_t i = 0; i < values.size(); ++i)
            apply(i, values[i]);
        for (size_t i = 0; i < selection.size(); ++i)
            apply(values.size() + i, selection[i]);
    }

    void apply(uint32_t index, double value) {
        const auto v = static_cast<float>(value);
        if (effect.controls[index] != v) effect.set(index, v);
    }

    void suspend() { effect.reset(); }

    bool process(float* left, float* right, uint32_t frames) {
        return sunset::processBlocks(left, right, frames, stereo, [this](float* io, uint32_t count) {
            effect.process(io, count);
            return true;
        });
    }

private:
    Engine effect;
    bool stereo{};
};
}

#include "abi/Exports.inc"

extern "C" __attribute__((export_name("tc_suspend"))) void tc_suspend() {
    slot().effect.suspend();
}
