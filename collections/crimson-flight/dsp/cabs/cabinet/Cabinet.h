#pragma once

#include "abi/Specs.h"
#include "CabinetExact.h"
#include "MicrophonePosition.h"
#include <array>
#include <span>

namespace sunset::cabinet {

class Effect {
public:
    static std::span<const tonecoil_choice_spec_v1> choices();
    static std::span<const tonecoil_control_spec_v1> controls();
    static uint32_t latency() { return 0; }

    bool controlVisible(uint32_t index) const { return activeMics[index / 2]; }
    void apply(uint32_t index, double value) { positions[index / 2].setAxis(index % 2, value); }
    bool bypassed() const { return bypass; }
    double tail() const { return seconds; }

    void prepare(double rate, std::span<const uint32_t> selection, std::span<const double> values);
    bool process(float* interleaved, uint32_t frames);

private:
    reyfx::CabinetExact dsp;
    std::array<MicrophonePosition, 2> positions;
    std::array<bool, 2> activeMics{};
    bool bypass{};
    double seconds{};
};

} // namespace sunset::cabinet
