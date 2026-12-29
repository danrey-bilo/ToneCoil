#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
#include <stdexcept>
namespace reyfx {
struct EQ7Band {
    float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
    float z1 = 0, z2 = 0, gain_db = 0, frequency = 100;
    float q = 4, width = 1, sample_rate = 0;

    void design() {
        if (sample_rate == 0)
            return;
        const float omega = (frequency * 6.283185482025146484375f) / sample_rate;
        // Original width-to-Q path uses CRT sinf, asinhf and sinhf.
        const float width_term = std::asinh(1.0f / (width + width));
        const float scaled = (width_term * omega) / std::sin(omega);
        const float sh = std::sinh(scaled);
        q = 1.0f / (sh + sh);
        const float amplitude = std::exp((gain_db * 0.5f) * 0.1151292547583580017f);

        // The original coefficient designer uses float polynomials rather than
        // CRT sin/cos. Order and every float rounding are intentional.
        float angle = omega;
        bool cosine_positive = true, sine_positive = true;
        if (omega > 1.5707963705062866211f) {
            if (omega <= 3.1415927410125732422f) {
                angle = 3.1415927410125732422f - omega;
                cosine_positive = false;
            } else if (omega <= 4.7123889923095703125f) {
                angle = omega - 3.1415927410125732422f;
                cosine_positive = false;
                sine_positive = false;
            } else {
                angle = 6.2831854820251464844f - omega;
                sine_positive = false;
            }
        }
        const float t = angle * angle;
        float cosine = 2.4801587642286904156e-5f - t * 2.7557319981497130357e-7f;
        cosine = cosine * t;
        cosine = cosine - 0.0013888889225199818611f;
        cosine = cosine * t;
        cosine = cosine + 0.041666667908430099487f;
        cosine = cosine * t;
        cosine = cosine - 0.5f;
        cosine = cosine * t;
        cosine = cosine + 1.0f;
        if (!cosine_positive)
            cosine = -cosine;
        float sine = 2.7557318844628753131e-6f - t * 2.5052107943679402533e-8f;
        sine = sine * t;
        sine = sine - 0.00019841270113829523325f;
        sine = sine * t;
        sine = sine + 0.0083333337679505348206f;
        sine = sine * t;
        sine = sine - 0.16666667163372039795f;
        sine = sine * t;
        sine = sine + 1.0f;
        sine = sine * angle;
        if (!sine_positive)
            sine = -sine;

        const float alpha = sine / (q + q);
        const float num = alpha * amplitude;
        const float den = alpha / amplitude;
        const float inverse = 1.0f / (den + 1.0f);
        const float middle = cosine * -2.0f;
        b0 = (num + 1.0f) * inverse;
        b1 = middle * inverse;
        b2 = (1.0f - num) * inverse;
        a1 = middle * inverse;
        a2 = (1.0f - den) * inverse;
    }

    void process(const float* input, float* output, std::size_t frames) {
        // Transposed DF-II, matching separate SSE mul/add/sub operations.
        for (std::size_t i = 0; i < frames; ++i) {
            const float x = input[i];
            const float y = x * b0 + z1;
            const float next1 = (x * b1 - y * a1) + z2;
            const float next2 = x * b2 - y * a2;
            output[i] = y;
            z1 = next1;
            z2 = next2;
        }
    }
};
static_assert(sizeof(EQ7Band) == 12 * sizeof(float), "Coefficient diagnostic layout");

} // namespace reyfx
