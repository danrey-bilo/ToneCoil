#include "abi/Slot.h"
#include "audio/Blocks.h"
#include "Combo.h"

namespace {
class Module {
public:
    static const char* id() { return SUNSET_BANK_ID; }
    static auto choices() { return sunset::cabinet::Effect::choices(); }
    static auto controls() { return sunset::cabinet::Effect::controls(); }
    static uint32_t latency() { return sunset::cabinet::Effect::latency(); }
    bool controlVisible(uint32_t index) const { return combo.speaker.controlVisible(index); }
    void apply(uint32_t index, double value) { combo.speaker.apply(index, value); }
    bool bypassed() const { return !combo.loadActive() && combo.speaker.bypassed(); }
    double tail() const { return combo.speaker.tail() + (combo.loadActive() ? 2.0 : 0.0); }

    void prepare(sunset::Format format, std::span<const uint32_t> selection, std::span<const double> values) {
        stereo = format.channels == 2;
        combo.prepare(format.rate, selection, values);
    }

    void suspend() { combo.clearHistory(); }

    bool process(float* left, float* right, uint32_t frames) {
        return sunset::processBlocks(left, right, frames, stereo, [this](float* signal, uint32_t count) {
            combo.processLoad(signal, count);
            if (!stereo && combo.loadActive()) {
                for (uint32_t i = 0; i < count; ++i)
                    signal[2 * i] = signal[2 * i + 1] = sunset::monoSample(signal[2 * i], signal[2 * i + 1]);
            }
            if (!combo.speaker.process(signal, count)) return false;
            return true;
        });
    }

private:
    sunset::Combo combo;
    bool stereo{};
};
}

#include "abi/Exports.inc"

extern "C" __attribute__((export_name("tc_suspend"))) void tc_suspend() {
    slot().effect.suspend();
}
