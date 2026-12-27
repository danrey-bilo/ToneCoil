#pragma once

#include "AmplifierLoad.h"
#include "audio/Blocks.h"
#include "audio/ByteReader.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <span>
#include <stdexcept>

extern "C" const uint8_t velvet_load[];
extern "C" const uint32_t velvet_load_size;

namespace velvet {
class SpeakerLoad {
public:
    enum class Mode { matched, manual, off };

    void prepare(Mode selected, double sampleRate, std::span<const double> controls) {
        mode = selected;
        if (mode == Mode::matched) prepareMatched(sampleRate);
        if (mode == Mode::manual) {
            rate = sampleRate;
            std::copy(controls.begin(), controls.end(), values.begin());
            configure();
            gain = targetGain;
            bandGain = targetBandGain;
            smoothing = -std::expm1(-1.0 / (0.005 * rate));
        }
    }

    bool adjustable() const { return mode == Mode::manual; }
    double tail() const { return mode == Mode::matched ? 2.0 : mode == Mode::manual ? 0.2 : 0.0; }

    void set(uint32_t index, double value) {
        if (!adjustable()) return;
        values[index] = value;
        configure();
    }

    void clearHistory() {
        memory1.fill(0.);
        memory2.fill(0.);
        gain = targetGain;
        bandGain = targetBandGain;
        matched.clearHistory(bus);
    }

    void process(float* audio, uint32_t frames) {
        if (mode == Mode::matched) matched.process(bus, audio, frames);
        if (mode != Mode::manual) return;
        for (uint32_t i = 0; i < frames; ++i) {
            bandGain += smoothing * (targetBandGain - bandGain);
            gain += smoothing * (targetGain - gain);
            for (size_t channel = 0; channel < memory1.size(); ++channel) {
                const double x = audio[i * 2 + channel];
                const double band = normalization * (memory1[channel] + g * (x - memory2[channel]));
                const double low = memory2[channel] + g * band;
                memory1[channel] = 2 * band - memory1[channel];
                memory2[channel] = 2 * low - memory2[channel];
                audio[i * 2 + channel] = float(gain * (x + bandGain * band));
            }
        }
    }

private:
    void prepareMatched(double sampleRate) {
        ByteReader data({velvet_load, velvet_load_size});
        const int row = sampleRate == 44100 ? 0 : sampleRate == 48000 ? 1 : 2;
        for (int i = 0; i <= row; ++i) {
            const auto selectedBus = data.read<uint32_t>();
            const auto warm = data.read<uint32_t>();
            const auto response = data.take(data.read<uint32_t>());
            if (selectedBus >= AmplifierLoad::busCount || warm > 1600000)
                throw std::runtime_error("Invalid matched load");
            if (i != row) continue;
            matched.load(response);
            if (!matched.active(selectedBus))
                throw std::runtime_error("Could not prepare matched load");
            bus = selectedBus;
            matched.primeSilence(bus, warm);
        }
    }

    void configure() {
        g = std::tan(std::numbers::pi * values[0] / rate);
        damping = 1.0 / values[2];
        normalization = 1.0 / (1.0 + g * (g + damping));
        targetBandGain = damping * std::expm1(std::log(10.0) * values[1] / 20);
        targetGain = std::pow(10.0, values[3] / 20);
    }

    AmplifierLoad matched;
    Mode mode = Mode::off;
    unsigned bus{};
    std::array<double, 4> values{};
    std::array<double, 2> memory1{}, memory2{};
    double rate{}, g{}, damping{}, normalization{}, smoothing{};
    double gain{}, bandGain{}, targetGain{}, targetBandGain{};
};
}
