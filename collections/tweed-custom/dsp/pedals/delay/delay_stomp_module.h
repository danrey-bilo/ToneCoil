#pragma once
#include "delay_stomp_core.h"
#include "delay_stomp_clock.h"

namespace reyfx {
class DelayStompModule {
public:
    inline static constexpr const char* names[]{"Delay",    "Feedback", "Level", "BPMSync",
                                                "BPMMeter", "Bypass",   "BPM",   "UseHostTempo"};
    std::array<float, 8> controls{{500, 40.625f, 1.71875f, 1, 6, 0, 120, 1}};
    DelayStompRaw raw;
    float hostTempo = 120, manualDelay = 516;
    unsigned phase = 0, prepared = 0;

    float effectiveDelay() const {
        if (!controls[3]) return manualDelay;
        constexpr float factors[]{4,    3,    1.3333333730697632f, 2,   1.5f,  .6666666865348816f,
                                  1,    .75f, .3333333432674408f,  .5f, .375f, .1666666716337204f,
                                  .25f, .125f};
        return float(int(std::clamp(
            ((factors[unsigned(controls[4])] * 60.f) / (controls[7] ? hostTempo : controls[6])) * 1000.f, 1.f,
            2000.f)));
    }

    void update() {
        controls[0] = effectiveDelay();
        for (unsigned c = 0; c < 2; ++c) {
            raw.rawSet(c, 0, controls[0]);
            raw.rawSet(c, 1, controls[1] / 100.f);
            raw.rawSet(c, 2, controls[2] / 10.f);
        }
    }

    void set(unsigned i, float v) {
        constexpr float lo[]{1, 0, 0, 0, 0, 0, 20, 0}, hi[]{2000, 100, 10, 1, 13, 1, 400, 1};
        if (i >= 8 || !std::isfinite(v) || v < lo[i] || v > hi[i] ||
            ((i >= 3 && i <= 5 || i == 7) && v != std::floor(v)))
            throw std::invalid_argument("Delay control");
        if (i == 0) {
            v = float(int(v));
            if (!controls[3]) manualDelay = v;
        }
        controls[i] = v;
        if (prepared) update();
    }

    void setHostTempo(float v) {
        if (std::isfinite(v) && v > 0 && v != hostTempo) {
            hostTempo = v;
            if (prepared) update();
        }
    }

    void prepare(float r, unsigned = 256) {
        raw.prepare(r);
        prepared = 1;
        update();
        reset();
    }

    void reset() {
        raw.reset();
        phase = 0;
    }

    void process(float* a, unsigned n) {
        unsigned start = 0, packet = 0;
        while (start < n) {
            const unsigned count = std::min({n - start, 64u - phase, 64u - packet});
            if (!controls[5]) raw.process(a + start * 2, count);
            phase = (phase + count) % 64;
            packet = (packet + count) % 64;
            start += count;
        }
    }

    std::array<float, 2> warm(double s, unsigned b = 256) {
        const float r = raw.channels[0].f(1);
        std::array<float, 2> last{};
        auto n = uint64_t(std::llround(s * r));
        std::vector<float> a(b * 2);
        while (n) {
            unsigned k = unsigned(std::min<uint64_t>(n, b));
            std::fill(a.begin(), a.end(), 0.f);
            process(a.data(), k);
            last = {{a[(k - 1) * 2], a[(k - 1) * 2 + 1]}};
            n -= k;
        }
        return last;
    }

    std::array<float, 2> warmNative(double s, unsigned b = 256, bool parallel = false) {
        const float r = raw.channels[0].f(1);
        const unsigned ix = r == 44100 ? 0u : r == 48000 ? 1u : r == 96000 ? (parallel ? 3u : 2u) : 4u;
        if (ix >= 4) throw std::invalid_argument("Native Delay clock44.1/48/96k");
        auto n = (uint64_t(std::llround(s * r)) + 7u) & ~uint64_t(7u);
        if (n < delayStompSkipped[ix] + delayStompResetAt[ix])
            throw std::invalid_argument("Native Delay warmup too short");
        n -= delayStompSkipped[ix];
        phase = 0;
        std::vector<float> a(b * 2);
        std::array<float, 2> last{};
        uint64_t done = 0;
        while (done < n) {
            unsigned k = unsigned(std::min<uint64_t>(n - done, b));
            if (done < delayStompResetAt[ix]) k = std::min(k, unsigned(delayStompResetAt[ix] - done));
            std::fill(a.begin(), a.end(), 0.f);
            process(a.data(), k);
            last = {{a[(k - 1) * 2], a[(k - 1) * 2 + 1]}};
            done += k;
            if (done == delayStompResetAt[ix]) raw.reset();
        }
        return last;
    }

    std::vector<unsigned char> save() const {
        const unsigned words = unsigned(30 + raw.channels[0].ring.size());
        std::vector<unsigned char> b(56 + words * 8);
        std::memcpy(b.data(), "DSM1", 4);
        std::memcpy(b.data() + 4, controls.data(), 32);
        std::memcpy(b.data() + 36, &hostTempo, 4);
        std::memcpy(b.data() + 40, &manualDelay, 4);
        std::memcpy(b.data() + 44, &phase, 4);
        std::memcpy(b.data() + 48, &prepared, 4);
        std::memcpy(b.data() + 52, &words, 4);
        for (unsigned c = 0; c < 2; ++c) {
            const auto s = raw.channels[c].snapshot();
            std::memcpy(b.data() + 56 + c * words * 4, s.data(), words * 4);
        }
        return b;
    }

    void restore(const unsigned char* b, unsigned n) {
        if (n < 56 || std::memcmp(b, "DSM1", 4)) throw std::invalid_argument("DSM1");
        unsigned words;
        std::memcpy(&words, b + 52, 4);
        if (words < 32 || words > 800000 || n != 56 + words * 8) throw std::invalid_argument("DSM1 length");
        DelayStompModule q;
        std::memcpy(q.controls.data(), b + 4, 32);
        const auto values = q.controls;
        q.set(3, values[3]);
        for (unsigned i = 0; i < 8; ++i) q.set(i, values[i]);
        std::memcpy(&q.hostTempo, b + 36, 4);
        std::memcpy(&q.manualDelay, b + 40, 4);
        std::memcpy(&q.phase, b + 44, 4);
        std::memcpy(&q.prepared, b + 48, 4);
        if (!std::isfinite(q.hostTempo) || q.hostTempo <= 0 || !std::isfinite(q.manualDelay) ||
            q.manualDelay < 1 || q.manualDelay > 2000 || q.manualDelay != std::floor(q.manualDelay) ||
            q.phase >= 64 || q.prepared != 1)
            throw std::invalid_argument("DSM1 clock");
        for (unsigned c = 0; c < 2; ++c) {
            std::vector<uint32_t> s(words);
            std::memcpy(s.data(), b + 56 + c * words * 4, words * 4);
            q.raw.channels[c].restore(s);
        }
        const std::array<std::array<uint32_t, 30>, 2> expected{{q.raw.channels[0].w, q.raw.channels[1].w}};
        q.update();
        for (unsigned c = 0; c < 2; ++c)
            if (q.raw.channels[c].w != expected[c]) throw std::invalid_argument("DSM1 controls");
        if (q.controls != values || q.raw.channels[0].w[1] != q.raw.channels[1].w[1])
            throw std::invalid_argument("DSM1 rate");
        *this = std::move(q);
    }
};
}
