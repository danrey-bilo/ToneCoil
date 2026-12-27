#pragma once

#include <algorithm>
#include <array>
#include <cmath>

namespace tonecoil::cabinet {

// The capture stores a pre-pan fader and the final L/R coefficients separately.
// Preserve the exact coefficients until edited. Never cascade a trim with a
// captured mute (some active -200 dB microphones have nonzero coefficients).
class MicrophoneLevel {
public:
    static constexpr double fromProfile = -62.;
    static constexpr double silence = -61.;
    using Pair = std::array<float, 2>;

    void prepare(double rate, double db, bool connected, float fader, Pair mix) noexcept {
        duration = std::max(1u, static_cast<unsigned>(rate * .005 + .5));
        captured = connected ? mix : Pair{};
        // Zero-gain slots in these banks have a centred pan.
        for (unsigned i = 0; i < 2; ++i)
            pan[i] = !connected ? 0.f : fader > 0.f ? mix[i] / fader : 1.f;
        target = coefficients(db);
        settle();
    }

    void set(double db) noexcept {
        const auto next = coefficients(db);
        if (next == target) return;
        target = next;
        start = current;
        remaining = duration;
    }

    void settle() noexcept {
        current = target;
        remaining = 0;
    }

    void process(float* stereo) noexcept {
        if (remaining && --remaining) {
            const float t = float(duration - remaining) / duration;
            for (unsigned i = 0; i < 2; ++i)
                current[i] = start[i] + t * (target[i] - start[i]);
        } else {
            current = target;
        }
        stereo[0] = current[0];
        stereo[1] = current[1];
    }

private:
    Pair coefficients(double db) const noexcept {
        if (db == fromProfile) return captured;
        if (db <= silence) return {};
        const float gain = static_cast<float>(std::pow(10., db / 20.));
        return {gain * pan[0], gain * pan[1]};
    }

    unsigned duration = 1, remaining = 0;
    Pair captured{}, pan{}, current{}, start{}, target{};
};

} // namespace tonecoil::cabinet
