#pragma once
#include "graphic_band.h"

struct Circuit {
    std::array<reyfx::EQ7Band, 10> bands{};
    std::array<float, 4> up{}, down{};
    float gain = 1.f;

    void prepare(float rate, std::span<const uint32_t>, std::span<const double> values) {
        constexpr float hz[]{31, 62, 125, 250, 500, 1000, 2000, 4000, 8000, 16000};
        for (unsigned i = 0; i < bands.size(); ++i) {
            bands[i].frequency = hz[i];
            bands[i].width = 1.f;
            bands[i].sample_rate = i == bands.size() - 1 ? rate * 2 : rate;
            bands[i].design();
        }
        for (unsigned i = 0; i < values.size(); ++i)
            apply(i, static_cast<float>(values[i]));
    }

    void reset() {
        up = down = {};
        for (auto& b : bands)
            b.z1 = b.z2 = 0;
    }

    void apply(uint32_t index, float db) {
        if (index == 0) {
            gain = std::pow(10.f, db / 20.f);
        } else {
            auto& band = bands[index - 1];
            if (band.gain_db != db) {
                band.gain_db = db;
                band.design();
            }
        }
    }

    // Keep the 16 kHz band in the original high-quality (2x) path at every rate.
    void treble(float* audio, unsigned n) {
        std::array<float, 128> buffer;
        for (unsigned i = 0; i < n; ++i) {
            const float x = audio[i], a = (x - up[2]) * .19284254312515258789f + up[0],
                        b = (x - up[3]) * .67263507843017578125f + up[1];
            up[0] = x;
            up[1] = x;
            up[2] = a;
            up[3] = b;
            buffer[i * 2] = a;
            buffer[i * 2 + 1] = b;
        }
        bands[bands.size() - 1].process(buffer.data(), buffer.data(), n * 2);
        for (unsigned i = 0; i < n; ++i) {
            const float x = buffer[i * 2], y = buffer[i * 2 + 1],
                        a = (x - down[2]) * .19284254312515258789f + down[0];
            audio[i] = (a + down[3]) * .5f;
            const float b = (y - down[3]) * .67263507843017578125f + down[1];
            down[0] = x;
            down[1] = y;
            down[2] = a;
            down[3] = b;
        }
    }

    void process(float* audio, unsigned frames) {
        for (unsigned i = 0; i + 1 < bands.size(); ++i)
            bands[i].process(audio, audio, frames);
        for (unsigned off = 0; off < frames; off += 64)
            treble(audio + off, std::min(64u, frames - off));
        for (unsigned i = 0; i < frames; ++i)
            audio[i] *= gain;
    }
};
