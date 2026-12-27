#pragma once

#include "abi/Specs.h"
#include <memory>
#include <span>

namespace velvet::amp {

class Effect {
public:
    Effect();
    ~Effect();

    static std::span<const tonecoil_choice_spec_v1> choices();
    static std::span<const tonecoil_control_spec_v1> controls();
    static uint32_t latency() { return 0; }
    bool bypassed() const;
    double tail() const;
    bool controlVisible(uint32_t index) const;

    void prepare(double rate, std::span<const uint32_t> selection, std::span<const double> values);
    void clearHistory();
    void apply(uint32_t index, double value);
    void process(float* interleaved, uint32_t frames);

private:
    struct State;
    std::unique_ptr<State> state;
};

} // namespace velvet::amp
