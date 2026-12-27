#pragma once

#include "amp/AmplifierLoad.h"
#include "cabinet/Cabinet.h"

namespace sunset {
class Combo {
public:
    void prepare(double rate, std::span<const uint32_t> selection, std::span<const double> values);
    void processLoad(float* signal, uint32_t count) {
        if (matched) load.process(bus, signal, count);
    }
    void clearHistory() {
        if (matched) load.clearHistory(bus);
        speaker.clearHistory();
    }
    bool loadActive() const { return matched; }
    cabinet::Effect speaker;

private:
    AmplifierLoad load;
    unsigned bus{};
    bool matched{};
};
}
