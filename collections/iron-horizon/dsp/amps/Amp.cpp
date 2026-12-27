#include "abi/Slot.h"
#include "audio/Blocks.h"
#include "audio_scratch.h"
#include "Circuit.inc"

namespace {
class Module {
public:
    static const char* id() { return effectId; }
    static bool bypassed() { return false; }
    static uint32_t latency() { return pairedAt96k ? delay : 0; }
    static double tail() { return 0; }
    static std::span<const tonecoil_choice_spec_v1> choices() { return choiceSpecs; }
    static std::span<const tonecoil_control_spec_v1> controls() { return controlSpecs; }
    static bool controlVisible(uint32_t) { return true; }

    void prepare(sunset::Format format, std::span<const uint32_t> selection, std::span<const double> values) {
        stereo = format.channels == 2;
        if constexpr (pairedAt96k) delay = format.rate == 96000 ? 1 : 0;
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

    void suspend() {
        circuit.reset();
        carry = {};
        hasInput = false;
    }

    bool process(float* left, float* right, uint32_t frames) {
        return sunset::processBlocks(left, right, frames, stereo, [this](float* signal, uint32_t count) {
            if (latency()) processPairs(signal, count);
            else circuit.process(signal, count);
            return true;
        });
    }

private:
    // At 96 kHz the VH4 preamp internally downsamples by two. Keep host boundaries
    // out of that decimator and report a fixed one-frame delay to the host.
    void processPairs(float* signal, uint32_t count) {
        std::array<float, 2 * (sunset::blockFrames + 1)> batch;
        const unsigned prefix = hasInput ? 1 : 0;
        const unsigned frames = (count + prefix) & ~1u;
        if (hasInput) std::copy_n(carry.data(), 2, batch.data());
        std::copy_n(signal, 2 * count, batch.data() + 2 * prefix);
        if (frames) circuit.process(batch.data(), frames);

        const unsigned offset = 1 - prefix;
        if (offset) std::copy_n(carry.data(), 2, signal);
        std::copy_n(batch.data(), 2 * (count - offset), signal + 2 * offset);
        hasInput = frames < count + prefix;
        // Exactly one frame remains. It is either unprocessed input or processed output.
        std::copy_n(batch.data() + 2 * (count - offset), 2, carry.data());
    }

    inline static uint32_t delay{};
    Circuit circuit;
    std::array<float, 2> carry{};
    bool hasInput{};
    bool stereo{};
};
}

#include "abi/Exports.inc"

extern "C" __attribute__((export_name("tc_suspend"))) void tc_suspend() {
    slot().effect.suspend();
}
