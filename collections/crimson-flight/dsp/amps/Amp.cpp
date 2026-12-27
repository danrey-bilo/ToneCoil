#include "abi/Slot.h"
#include "audio/Blocks.h"
#include "audio_scratch.h"
#include "Circuit.inc"

namespace {
class Module {
public:
    static const char* id() { return effectId; }
    static bool bypassed() { return false; }
    static uint32_t latency() { return 0; }
    static double tail() { return tailTime; }
    static std::span<const tonecoil_choice_spec_v1> choices() { return choiceSpecs; }
    static std::span<const tonecoil_control_spec_v1> controls() { return controlSpecs; }
    static bool controlVisible(uint32_t) { return true; }

    void prepare(sunset::Format format, std::span<const uint32_t> selection, std::span<const double> values) {
        stereo = format.channels == 2;
        for (size_t i = 0; i < choiceMap.size(); ++i)
            circuit.set(choiceMap[i], static_cast<float>(selection[i]));
        for (size_t i = 0; i < controlMap.size(); ++i)
            circuit.set(controlMap[i], static_cast<float>(values[i]));
        circuit.prepare(static_cast<float>(format.rate));
        circuit.raw.shareIdenticalInput();
    }

    void apply(uint32_t index, double value) {
        circuit.set(controlMap[index], static_cast<float>(value));
    }

    void suspend() { circuit.reset(); }

    bool process(float* left, float* right, uint32_t frames) {
        return sunset::processBlocks(left, right, frames, stereo, [this](float* signal, uint32_t count) {
            circuit.process(signal, count);
            return true;
        });
    }

private:
    Circuit circuit;
    bool stereo{};
};
}

#include "abi/Exports.inc"

extern "C" __attribute__((export_name("tc_suspend"))) void tc_suspend() {
    slot().effect.suspend();
}
