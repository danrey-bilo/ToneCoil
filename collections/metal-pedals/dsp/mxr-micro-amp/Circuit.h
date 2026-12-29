#pragma once

struct Circuit {
    float coefficient{}, history{}, target{};

    void prepare(float rate, std::span<const uint32_t>, std::span<const double> values) {
        coefficient = std::pow(.1f, 1.f / (.01f * rate));
        history = 0;
        for (unsigned i = 0; i < values.size(); ++i)
            apply(i, static_cast<float>(values[i]));
    }

    void apply(uint32_t, float db) {
        const float mapped = (db * 20.f) / 20.f;
        target = std::exp(mapped * .115129254758358f);
    }

    void reset() { history = target; }

    void process(float* audio, unsigned frames) {
        for (unsigned i = 0; i < frames; ++i) {
            history = (history - target) * coefficient + target;
            audio[i] *= history;
        }
    }
};
