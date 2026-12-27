#include "abi/Slot.h"
#include "audio/Blocks.h"
#include "Pedal.inc"

namespace {
class Module {
public:
    static const char* id() { return effectId; }
    static bool bypassed() { return false; }
    static uint32_t latency() { return 0; }
    static double tail() { return tailTime; }
    static std::span<const tonecoil_choice_spec_v1> choices() { return {}; }
    static std::span<const tonecoil_control_spec_v1> controls() { return controlSpecs; }
    static bool controlVisible(uint32_t) { return true; }

    void prepare(sunset::Format format, std::span<const uint32_t>, std::span<const double> values) {
        stereo = format.channels == 2;
#if defined(EQ)
        for (auto& channel : eq) channel.prepare(float(format.rate), sunset::blockFrames);
#elif !defined(DIGITAL)
        // The host supplies tempo independently of presets and pedal controls.
        circuit.set(hostTempoIndex, 1.f);
        circuit.set(syncIndex, 0.f);
#endif
        for (size_t i = 0; i < values.size(); ++i) apply(i, values[i]);
#if !defined(EQ)
        circuit.prepare(static_cast<float>(format.rate), sunset::blockFrames);
#endif
    }

    void apply(uint32_t index, double value) {
        const auto v = static_cast<float>(controlSpecs[index].step == 1 ? std::round(value) : value);
#if defined(EQ)
        for (auto& channel : eq) {
            if (index < 7) channel.set_band(index, v);
            else if (index == 7) channel.set_level(v);
            else channel.set_high_quality(v >= 0.5f);
        }
#elif defined(DIGITAL)
        switch (index) {
            case 0: circuit.set_mode(static_cast<reyfx::DigitalDelay::Mode>(int(v))); break;
            case 1: circuit.set_time(v); break;
            case 2: circuit.set_feedback(v / 100.f); break;
            case 3: circuit.set_filter(v); break;
            case 4: circuit.set_mix(v / 100.f); break;
            case 5: circuit.set_output_linear(v); break;
            case 6: circuit.set_sync(v >= 0.5f); break;
            case 7: circuit.set_meter(int(v)); break;
        }
#else
        if (index == 0) {
            // Remember a simultaneous manual edit even if the preset currently syncs.
#if defined(DELAY)
            circuit.manualDelay = v;
#else
            circuit.manualRate = v;
#endif
        }
        circuit.set(controlMap[index],v);
#endif
    }

    void setTempo(double bpm) {
#if defined(DIGITAL)
        circuit.set_bpm(static_cast<float>(bpm));
#elif !defined(EQ)
        circuit.setHostTempo(static_cast<float>(bpm));
#endif
    }

    void suspend() {
#if defined(EQ)
        for (auto& channel : eq) channel.reset_to_initial_state();
#elif defined(DIGITAL)
        circuit.clearHistory();
#else
        circuit.reset();
#endif
    }

    bool process(float* left, float* right, uint32_t frames) {
#if defined(EQ) || defined(DIGITAL)
        for (unsigned base = 0; base < frames; base += sunset::blockFrames) {
            auto n = std::min(frames - base, sunset::blockFrames);
#if defined(EQ)
            eq[0].process(left + base, left + base, n);
            if (stereo) eq[1].process(right + base, right + base, n);
#else
            std::array<float, sunset::blockFrames> l, r;
            circuit.process(left + base, right + base, l.data(), r.data(), n);
            for (unsigned i = 0; i < n; ++i) {
                left[base + i] = stereo ? l[i] : sunset::monoSample(l[i],r[i]);
                if (stereo) right[base + i] = r[i];
            }
#endif
        }
        return true;
#else
        return sunset::processBlocks(left, right, frames, stereo, [this](float* signal, uint32_t count) {
            circuit.process(signal, count);
            return true;
        });
#endif
    }
private:
#if defined(EQ)
    std::array<reyfx::GraphicEQ7,2> eq;
#else
    Circuit circuit;
#endif
    bool stereo{};
};
}
#include "abi/Exports.inc"

extern "C" __attribute__((export_name("tc_suspend"))) void tc_suspend() {
    slot().effect.suspend();
}

#if !defined(EQ)
extern "C" __attribute__((export_name("tc_tempo"))) void tc_tempo(double bpm) {
    if (bpm>=20 && bpm<=400) slot().effect.setTempo(bpm);
}
#endif
