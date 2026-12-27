#pragma once

#include <algorithm>
#include <array>
#include <cmath>

namespace velvet {
class Modulation {
public:
    enum class Mode { chorus, off, vibrato };

    void prepare(Mode selected, double sampleRate, double speed, double depth) {
        mode = selected;
        rate = sampleRate;
        smoothing = 1.0 - std::exp(-1.0 / (0.025 * rate));
        setSpeed(speed);
        setDepth(depth);
        hz = targetHz;
        amount = targetAmount;
    }

    void setSpeed(double value) {
        const double x = value * 0.1;
        targetHz = mode == Mode::chorus ? 0.2 + 3.2 * x * x : 0.8 + 8.4 * x;
    }
    void setDepth(double value) { targetAmount = value * 0.1; }
    double tail() const { return mode == Mode::off ? 0.0 : 0.020; }

    void clearHistory() {
        for (auto& line : history) line.fill(0.f);
        write = 0;
        hz = targetHz;
        amount = targetAmount;
    }

    void process(float* stereo, unsigned frames) {
        if (mode == Mode::off) return;
        const bool chorus = mode == Mode::chorus;
        const double sweepScale = chorus ? 0.004 : 0.003;
        const double centre = chorus ? 0.012 : 0.003;
        const double mixScale = chorus ? 0.45 : 1.0;
        constexpr double tau = 6.283185307179586;
        for (unsigned i = 0; i < frames; ++i) {
            hz += smoothing * (targetHz - hz);
            amount += smoothing * (targetAmount - amount);
            const double sweep = amount * sweepScale / (1.0 + 0.35 * hz);
            const float mix = float(std::min(1.0, amount * 10.0) * mixScale);
            const double wave = std::sin(phase);
            for (unsigned ch = 0; ch < 2; ++ch) {
                auto& sample = stereo[2 * i + ch];
                auto& line = history[ch];
                line[write] = sample;
                // Offset the chorus voices by a quarter cycle.
                const double lfo = chorus && ch == 1 ? std::cos(phase) : wave;
                const double delay = (centre + sweep * lfo) * rate;
                const unsigned offset = unsigned(delay);
                const float t = float(delay - offset);
                const unsigned p = write - offset;
                const float a = line[(p + 1) & mask], b = line[p & mask];
                const float c = line[(p - 1) & mask], d = line[(p - 2) & mask];
                const float wet = b + 0.5f * t * (c - a + t * (2*a - 5*b + 4*c - d
                                + t * (3*(b - c) + d - a)));
                sample += mix * (wet - sample);
            }
            write = (write + 1) & mask;
            phase += tau * hz / rate;
            if (phase >= tau) phase -= tau;
        }
    }

private:
    // Includes interpolation taps at 96 kHz.
    static constexpr unsigned mask = 2047;
    std::array<float, mask + 1> history[2]{};
    unsigned write{};
    Mode mode{Mode::off};
    double phase{}, rate{}, smoothing{}, hz{}, targetHz{}, amount{}, targetAmount{};
};
}
