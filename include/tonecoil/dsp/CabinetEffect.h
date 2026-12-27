#pragma once

#include "abi/Specs.h"
#include "CabinetExact.h"
#include "MicrophonePosition.h"
#include <tonecoil/MicrophoneLevel.h>
#include <array>
#include <span>

namespace tonecoil::cabinet {

// Each collection supplies its own immutable bank and physical cone geometry.
template <auto GetBank, class PositionFilter>
class Effect {
public:
    static std::span<const tonecoil_choice_spec_v1> choices();
    static std::span<const tonecoil_control_spec_v1> controls();
    static uint32_t latency() { return 0; }

    // The four position fields keep their ABI indices. Keep both levels
    // available while a microphone is disabled or its model is changed.
    static constexpr uint32_t firstLevel = 4;
    bool controlVisible(uint32_t index) const {
        return index < firstLevel ? activeMics[index / 2] : index - firstLevel < levels.size();
    }
    void apply(uint32_t index, double value) {
        if (index < firstLevel) positions[index / 2].setAxis(index % 2, value);
        else if (index - firstLevel < levels.size()) levels[index - firstLevel].set(value);
    }
    void clearHistory() {
        dsp.clearHistory();
        for (auto& position : positions) position.clearHistory();
        for (auto& level : levels) level.settle();
    }
    bool bypassed() const { return bypass; }
    double tail() const { return seconds; }

    void prepare(double rate, std::span<const uint32_t> selection, std::span<const double> values);
    bool process(float* interleaved, uint32_t frames);

private:
    reyfx::CabinetExact dsp;
    std::array<PositionFilter, 2> positions;
    std::array<MicrophoneLevel, 2> levels;
    std::array<bool, 2> activeMics{};
    bool bypass{};
    double seconds{};
};

} // namespace tonecoil::cabinet
