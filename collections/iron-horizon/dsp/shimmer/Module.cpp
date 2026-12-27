#include "abi/Slot.h"
#include "audio/Blocks.h"
#include "shimmer_reverb_core.h"
#include "shimmer_reverb_full.h"

namespace {
constexpr const char* modes[] = {"Mod1", "Mod2"};
constexpr tonecoil_choice_spec_v1 mode[] = {{"Mode", "Mode", 2, 1, modes}};
constexpr tonecoil_control_spec_v1 knobs[] = {
    {"Mix", "Mix", "%", 0, 100, 0.1, 34},
    {"Decay", "Decay", "%", 10, 100, 0.1, 40},
    {"Size", "Size", "%", 0, 100, 0.1, 40},
    {"Shift", "Shift", "st", -12, 12, 1, 0},
    {"Modulation", "Modulation", "%", 0, 100, 0.1, 15},
    {"ModRate", "Mod Rate", "%", 0, 100, 0.1, 15},
};

class Module {
public:
    static const char* id() { return "1520c0ae-a27f-4b36-a73f-942f9cd3e262"; }
    static bool bypassed() { return false; }
    static uint32_t latency() { return 0; }
    static double tail() { return 18.0; }
    static bool controlVisible(uint32_t) { return true; }
    static std::span<const tonecoil_choice_spec_v1> choices() { return mode; }
    static std::span<const tonecoil_control_spec_v1> controls() { return knobs; }

    void prepare(sunset::Format format, std::span<const uint32_t> selection, std::span<const double> values) {
        stereo = format.channels == 2;
        effect.prepare(static_cast<float>(format.rate));
        // Aqua resets at the factory position, then ramps to the stored preset.
        // Resetting at the final position changes the attack and the feedback tail.
        for (size_t i = 0; i < current.size(); ++i)
            current[i] = static_cast<float>(knobs[i].default_value);
        update();
        effect.reset();
        if (selection[0] != modeIndex) {
            modeIndex = selection[0];
            update();
        }
        for (size_t i = 0; i < current.size(); ++i)
            apply(i, values[i]);
    }

    void apply(uint32_t index, double value) {
        auto raw = static_cast<float>(value);
        if (index == 3) raw = std::round(raw);
        if (raw == current[index]) return;
        current[index] = raw;
        update();
    }

    void suspend() {
        effect.reset();
        phase = 0;
    }

    bool process(float* left, float* right, uint32_t frames) {
        return sunset::processBlocks(left, right, frames, stereo, [this](float* signal, uint32_t count) {
            // Preserve Aqua's 64-sample control clock across variable host blocks.
            const auto first = std::min(count, sunset::blockFrames - phase);
            effect.process(signal, first);
            if (first < count) effect.process(signal + first * 2, count - first);
            phase = (phase + count) % sunset::blockFrames;
            return true;
        });
    }

private:
    void update() {
        effect.rawSet(0, 0, current[1]);
        effect.rawSet(0, 1, static_cast<float>(modeIndex + 1));
        effect.rawSet(0, 2, current[4]);
        effect.rawSet(0, 3, current[3]);
        effect.rawSet(0, 4, current[2]);
        effect.rawSet(0, 5, current[5]);
        const float mix = current[0] / 100.f;
        const float angle = (mix * 3.1415927410125732f) * .5f;
        if (effect.gains[0].f(5) != std::cos(angle) || effect.gains[1].f(5) != std::sin(angle))
            effect.rawSet(0, 6, mix);
    }

    std::array<float, std::size(knobs)> current{};
    uint32_t modeIndex = mode[0].default_index;
    reyfx::ShimmerReverbFullRaw effect;
    bool stereo{};
    uint32_t phase{};
};
}

#include "abi/Exports.inc"

extern "C" __attribute__((export_name("tc_suspend"))) void tc_suspend() {
    slot().effect.suspend();
}
