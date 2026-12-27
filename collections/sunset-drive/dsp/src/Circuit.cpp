#include "abi/Slot.h"
#include "audio/Blocks.h"
#include "Circuit.inc"
#ifdef SUNSET_COMBO
#include "Combo.h"
#endif

namespace {
template<class Spec, size_t N>
std::vector<Spec> combined(const std::array<Spec, N>& front, std::span<const Spec> rear) {
    std::vector<Spec> descriptors(front.begin(), front.end());
    descriptors.insert(descriptors.end(), rear.begin(), rear.end());
    return descriptors;
}

class Module {
public:
    static const char* id() { return SUNSET_ID; }
    static bool bypassed() { return false; }
    static uint32_t latency() { return 0; }

#ifdef SUNSET_COMBO
    static std::span<const tonecoil_choice_spec_v1> choices() {
        static const auto specs = combined(choiceSpecs, sunset::cabinet::Effect::choices());
        return specs;
    }

    static std::span<const tonecoil_control_spec_v1> controls() {
        static const auto specs = combined(controlSpecs, sunset::cabinet::Effect::controls());
        return specs;
    }

    bool controlVisible(uint32_t index) const {
        return index < controlMap.size() || combo.speaker.controlVisible(index - controlMap.size());
    }

    double tail() const { return tailTime + combo.speaker.tail(); }
#else
    static std::span<const tonecoil_choice_spec_v1> choices() { return choiceSpecs; }
    static std::span<const tonecoil_control_spec_v1> controls() { return controlSpecs; }
    static bool controlVisible(uint32_t) { return true; }
    static double tail() { return tailTime; }
#endif

    void prepare(sunset::Format format, std::span<const uint32_t> selection, std::span<const double> values) {
        stereo = format.channels == 2;
        for (size_t i = 0; i < choiceMap.size(); ++i)
            circuit.set(choiceMap[i], static_cast<float>(selection[i]));
        for (size_t i = 0; i < controlMap.size(); ++i)
            circuit.set(controlMap[i], static_cast<float>(values[i]));
        circuit.prepare(static_cast<float>(format.rate));
        circuit.raw.shareIdenticalInput();
#ifdef SUNSET_COMBO
        combo.prepare(format.rate, selection.subspan(choiceMap.size()), values.subspan(controlMap.size()));
#endif
    }

    void apply(uint32_t index, double value) {
        if (index < controlMap.size())
            circuit.set(controlMap[index], static_cast<float>(value));
#ifdef SUNSET_COMBO
        else
            combo.speaker.apply(index - controlMap.size(), value);
#endif
    }

    void suspend() {
        circuit.reset();
#ifdef SUNSET_COMBO
        combo.clearHistory();
#endif
    }

    bool process(float* left, float* right, uint32_t frames) {
        return sunset::processBlocks(left, right, frames, stereo, [this](float* signal, uint32_t count) {
            circuit.process(signal, count);
#ifdef SUNSET_COMBO
            if (!stereo) {
                for (uint32_t i = 0; i < count; ++i) {
                    const auto mono = sunset::monoSample(signal[2*i], signal[2*i+1]);
                    signal[2*i] = signal[2*i+1] = mono;
                }
            }
            combo.processLoad(signal, count);
            return combo.speaker.process(signal, count);
#else
            return true;
#endif
        });
    }

private:
    Circuit circuit;
#ifdef SUNSET_COMBO
    sunset::Combo combo;
#endif
    bool stereo{};
};
}

#include "abi/Exports.inc"

extern "C" __attribute__((export_name("tc_suspend"))) void tc_suspend() {
    slot().effect.suspend();
}
