#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <stdexcept>
namespace reyfx {
struct WahBiquad {
    float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
    void design(float a0, float am, float a2in, float d0, float dm, float d2, float rate) {
        const float twice = rate + rate;
        const float ds = (twice * twice) * d2, ns = (twice * twice) * a2in,
                    reciprocal = 1.f / ((twice * dm + d0) + ds);
        b1 = ((a0 - ns) + (a0 - ns)) * reciprocal;
        b0 = ((twice * am + a0) + ns) * reciprocal;
        b2 = ((a0 - twice * am) + ns) * reciprocal;
        a2 = ((d0 - twice * dm) + ds) * reciprocal;
        a1 = ((d0 - ds) + (d0 - ds)) * reciprocal;
    }
    void process(const float* in, float* out, unsigned n) {
        float s1 = z1, s2 = z2;
        for (unsigned i = 0; i < n; ++i) {
            float x = in[i], y = x * b0 + s1;
            out[i] = y;
            s1 = (x * b1 - y * a1) + s2;
            s2 = x * b2 - y * a2;
        }
        z1 = s1;
        z2 = s2;
    }
};
struct WahMono {
    uint32_t initialized = 0;
    float rate = 0, envelope = 0, pedal = 0, mode = 0;
    WahBiquad fixed, variable;
    void coefficients(float v) {
        const float frequency = std::pow(2.f, v * 2.2999999523162841796875f) * 1884.9556884765625f;
        const float reciprocal = 1.f / (v * 2.5f + 4.f);
        variable.design(0.f, ((v * 6.f + 8.5f) * reciprocal) * frequency, 0.f, frequency * frequency,
                        reciprocal * frequency, 1.f, rate);
    }
    void prepare(float r) {
        if (!std::isfinite(r) || r < 8000 || r > 384000)
            throw std::invalid_argument("Wah rate");
        initialized = 1;
        if (rate != r) {
            rate = r;
            fixed.design(0.f, 1.f, 0.f, 3769.911376953125f, 1.f, 0.f, rate);
            coefficients(envelope);
        }
    }
    void reset() { fixed.z1 = fixed.z2 = variable.z1 = variable.z2 = 0.f; }
    void set(unsigned i, float v) {
        if (i > 1 || !std::isfinite(v) || v < 0 || v > 1)
            throw std::invalid_argument("raw Wah control");
        if (i == 0)
            pedal = v;
        else
            mode = v != 0 ? 1.f : 0.f;
    }
    void process(const float* in, float* out, unsigned n) {
        if (!n)
            return;
        float sum = 0;
        for (unsigned i = 0; i < n; ++i)
            sum = std::abs(in[i]) + sum;
        envelope = (sum / float(n)) * 0.02999999932944774627685547f + envelope * 0.9900000095367431640625f;
        const float effective = envelope * mode * 6.f + pedal;
        coefficients(std::min(1.f, effective));
        variable.process(in, out, n);
    }
};
static_assert(sizeof(WahMono) == 76, "19defined native words, boolean padding masked");
} // namespace reyfx
