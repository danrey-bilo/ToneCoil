#include "abi/Slot.h"
#include "amp/Amplifier.h"
#include "audio/Blocks.h"
#include "cabinet/Cabinet.h"
#include <string_view>

namespace {
class Module {
public:
    static const char* id() { return VELVET_ID; }

    static std::span<const tonecoil_choice_spec_v1> choices() {
        static const auto specs = [] {
            const auto upper = velvet::amp::Effect::choices();
            const auto lower = velvet::cabinet::Effect::choices();
            std::vector<tonecoil_choice_spec_v1> result(upper.begin(), upper.end());
            for (auto& choice : result)
                if (std::string_view(choice.id) == "load.model")
                    choice.default_index = 0;
            result.insert(result.end(), lower.begin(), lower.end());
            return result;
        }();
        return specs;
    }

    static std::span<const tonecoil_control_spec_v1> controls() {
        static const auto specs = [] {
            const auto upper = velvet::amp::Effect::controls();
            const auto lower = velvet::cabinet::Effect::controls();
            std::vector<tonecoil_control_spec_v1> result(upper.begin(), upper.end());
            result.insert(result.end(), lower.begin(), lower.end());
            return result;
        }();
        return specs;
    }

    void prepare(velvet::Format format, std::span<const uint32_t> selection, std::span<const double> values) {
        const auto ampChoices = amp.choices().size();
        const auto ampControls = amp.controls().size();
        stereo = format.channels == 2;
        amp.prepare(format.rate, selection.first(ampChoices), values.first(ampControls));
        cabinet.prepare(format.rate, selection.subspan(ampChoices), values.subspan(ampControls));
    }

    bool controlVisible(uint32_t index) const {
        const auto count = amp.controls().size();
        return index < count ? amp.controlVisible(index) : cabinet.controlVisible(index - count);
    }

    void apply(uint32_t index, double value) {
        const auto count = amp.controls().size();
        if (index < count) amp.apply(index, value);
        else cabinet.apply(index - count, value);
    }

    static uint32_t latency() { return velvet::amp::Effect::latency() + velvet::cabinet::Effect::latency(); }
    bool bypassed() const { return amp.bypassed() && cabinet.bypassed(); }
    double tail() const { return amp.tail() + cabinet.tail(); }

    void suspend() {
        amp.clearHistory();
        cabinet.clearHistory();
    }

    bool process(float* left, float* right, uint32_t frames) {
        return velvet::processBlocks(left, right, frames, stereo, [this](float* signal, uint32_t count) {
            amp.process(signal, count);
            // Preserve the mono boundary between stages.
            if (!stereo) {
                for (uint32_t i = 0; i < count; ++i) {
                    const auto mono = velvet::monoSample(signal[2 * i], signal[2 * i + 1]);
                    signal[2 * i] = mono;
                    signal[2 * i + 1] = mono;
                }
            }
            return cabinet.process(signal, count);
        });
    }

private:
    velvet::amp::Effect amp;
    velvet::cabinet::Effect cabinet;
    bool stereo{};
};
}

#include "abi/Exports.inc"

extern "C" __attribute__((export_name("tc_suspend"))) void tc_suspend() {
    slot().effect.suspend();
}
