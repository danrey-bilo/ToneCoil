#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <stdexcept>
namespace reyfx {
// Independent scalar translation. All settings and histories are explicit.
struct NoiseGateCore {
    std::uint32_t initialized = 0;
    float rate = 0, threshold = 1, attackSeconds = 0, holdSeconds = 0, releaseSeconds = 0, floor = .001f,
          openRatio = 1, closeRatio = 1;
    std::int32_t holdSamples = 0, counter = 0;
    float envelope = 0, gain = 0, detectorDecay = 0, attackIncrement = 1, releaseDecay = 0, closed = 1;
    static float linear(float db) { return std::exp(db * .115129254758358f); }
    static float decay(float samples) { return samples == 0.f ? 0.f : std::pow(10.f, -2.f / samples); }
    void initialize() {
        initialized = 1;
        envelope = gain = 0.f;
        counter = 0;
    }
    void prepare(float r) {
        if (!std::isfinite(r) || r < 32000 || r > 192000)
            throw std::invalid_argument("Sample rate32000..192000 required");
        rate = r;
        detectorDecay = decay(r * .019999999552965164f);
        attackIncrement = 1.f - decay(attackSeconds * r);
        releaseDecay = decay(releaseSeconds * r);
        holdSamples = int(holdSeconds * r);
    }
    void set(unsigned i, float v) {
        if (!std::isfinite(v))
            throw std::invalid_argument("Nonfinite gate control");
        switch (i) {
        case 0:
            threshold = linear(v);
            break;
        case 1:
            attackSeconds = v / 1000.f;
            attackIncrement = 1.f - decay(attackSeconds * rate);
            break;
        case 2:
            holdSeconds = v / 1000.f;
            holdSamples = int(holdSeconds * rate);
            break;
        case 3:
            releaseSeconds = v / 1000.f;
            releaseDecay = decay(releaseSeconds * rate);
            break;
        case 4:
            floor = linear(v);
            break;
        default:
            throw std::out_of_range("Gate control");
        }
    }
    void process(const float* in, float* out, unsigned n) {
        const float opening = threshold * openRatio, closing = threshold * closeRatio;
        for (unsigned i = 0; i < n; ++i) {
            const float x = in[i];
            float detected = std::fabs(x);
            if (detected <= envelope)
                detected = envelope * detectorDecay;
            envelope = detected;
            if (opening < detected)
                counter = 0;
            if (closing >= detected && counter < holdSamples)
                ++counter;
            if (counter < holdSamples)
                gain = gain + (1.f - gain) * attackIncrement;
            else {
                const float attenuated = gain * releaseDecay;
                gain = floor <= attenuated ? attenuated : floor;
            }
            out[i] = x * gain;
        }
        closed = gain < .5f ? 1.f : 0.f;
    }
};
static_assert(sizeof(NoiseGateCore) == 0x44, "Explicit native-equivalent diagnostic field layout");
} // namespace reyfx
