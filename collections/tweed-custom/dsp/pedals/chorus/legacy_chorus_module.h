#pragma once
#include "legacy_chorus_core.h"
#include "legacy_chorus_clock.h"

namespace reyfx {
class LegacyChorusModule {
public:
    inline static constexpr const char* names[]{"Rate",     "Depth",  "Level", "BPMSync",
                                                "BPMMeter", "Bypass", "BPM",   "UseHostTempo"};
    std::array<float, 8> controls{{2.94438f, 4.84375f, 5.15625f, 0, 3, 0, 120, 1}};
    LegacyChorusRaw raw;
    float hostTempo = 120, manualRate = 2.94438f;
    unsigned phase = 0, prepared = 0;

    static float physicalRate(float v) { return (5.f - .1f) * std::pow(v / 10.f, 1.f / .3f) + .1f; }

    float effectivePhysicalRate() const {
        if (!controls[3]) return manualRate;
        constexpr float factors[]{4,    3,    1.3333333730697632f, 2,   1.5f,  .6666666865348816f,
                                  1,    .75f, .3333333432674408f,  .5f, .375f, .1666666716337204f,
                                  .25f, .125f};
        const float hz = std::clamp(
            1.f / ((factors[unsigned(controls[4])] * 60.f) / (controls[7] ? hostTempo : controls[6])), .1f,
            5.f);
        return std::pow((hz - .1f) / (5.f - .1f), .3f) * 10.f;
    }

    void update() {
        OriginalHostFloatScope fp;
        controls[0] = effectivePhysicalRate();
        raw.core.set(0, physicalRate(controls[0]));
        raw.core.set(1, (4.f * controls[1]) / 10.f);
        raw.core.set(3, controls[2] / 10.f);
    }

    void set(unsigned i, float v) {
        constexpr float lo[]{0, 0, 0, 0, 0, 0, 20, 0}, hi[]{10, 10, 10, 1, 13, 1, 400, 1};
        if (i >= 8 || !std::isfinite(v) || v < lo[i] || v > hi[i] ||
            ((i == 3 || i == 4 || i == 5 || i == 7) && v != std::floor(v)))
            throw std::invalid_argument("Chorus control");
        if (i == 0 && !controls[3]) manualRate = v;
        if (i == 3 && !v && controls[3]) controls[0] = manualRate;
        controls[i] = v;
        if (prepared) update();
    }

    void setHostTempo(float v) {
        if (std::isfinite(v) && v > 0 && hostTempo != v) {
            hostTempo = v;
            if (prepared && controls[7]) update();
        }
    }

    void prepare(float r, unsigned = 64) {
        raw.prepare(r);
        prepared = 1;
        update();
        reset();
    }

    void reset() {
        if (prepared) raw.reset();
        phase = 0;
    }

    void process(float* a, unsigned n) {
        unsigned start = 0, packet = 0;
        while (start < n) {
            const unsigned k = std::min({n - start, 64u - phase, 64u - packet});
            if (!controls[5]) raw.process(a + start * 2, k);
            phase = (phase + k) % 64;
            packet = (packet + k) % 64;
            start += k;
        }
    }

    std::array<float, 2> warm(double s, unsigned b = 256) {
        const float r = raw.core.f(0);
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
        const float r = raw.core.f(0);
        const unsigned ix = r == 44100   ? 0u
                            : r == 48000 ? (parallel ? 4u : 1u)
                            : r == 96000 ? (parallel ? 3u : 2u)
                                         : 5u;
        if (ix >= 5) throw std::invalid_argument("Native Chorus clock44.1/48/96k");
        auto n = (uint64_t(std::llround(s * r)) + 7u) & ~uint64_t(7u);
        if (n < legacyChorusSkipped[ix] + legacyChorusResetAt[ix])
            throw std::invalid_argument("Native Chorus warmup too short");
        n -= legacyChorusSkipped[ix];
        phase = 0;
        std::vector<float> a(b * 2);
        std::array<float, 2> last{};
        uint64_t done = 0;
        while (done < n) {
            unsigned k = unsigned(std::min<uint64_t>(n - done, b));
            if (done < legacyChorusResetAt[ix]) k = std::min(k, unsigned(legacyChorusResetAt[ix] - done));
            std::fill(a.begin(), a.end(), 0.f);
            process(a.data(), k);
            last = {{a[(k - 1) * 2], a[(k - 1) * 2 + 1]}};
            done += k;
            if (done == legacyChorusResetAt[ix]) raw.reset();
        }
        return last;
    }

    std::vector<unsigned char> save() const {
        auto s = raw.snapshot();
        std::vector<unsigned char> b(52 + s.size() * 4);
        std::memcpy(b.data(), "CHL1", 4);
        std::memcpy(b.data() + 4, controls.data(), 32);
        std::memcpy(b.data() + 36, &hostTempo, 4);
        std::memcpy(b.data() + 40, &manualRate, 4);
        std::memcpy(b.data() + 44, &phase, 4);
        std::memcpy(b.data() + 48, &prepared, 4);
        std::memcpy(b.data() + 52, s.data(), s.size() * 4);
        return b;
    }

    void restore(const unsigned char* b, unsigned n) {
        if (n < 236 || (n - 52) % 4 || std::memcmp(b, "CHL1", 4)) throw std::invalid_argument("CHL1");
        LegacyChorusModule q;
        float v[8];
        std::memcpy(v, b + 4, 32);
        q.set(3, v[3]);
        for (unsigned i = 0; i < 8; ++i)
            if (i != 3) q.set(i, v[i]);
        std::memcpy(&q.hostTempo, b + 36, 4);
        std::memcpy(&q.manualRate, b + 40, 4);
        std::memcpy(&q.phase, b + 44, 4);
        std::memcpy(&q.prepared, b + 48, 4);
        if (!std::isfinite(q.hostTempo) || q.hostTempo <= 0 || !std::isfinite(q.manualRate) ||
            q.manualRate < 0 || q.manualRate > 10 || q.phase >= 64 || q.prepared != 1)
            throw std::invalid_argument("CHL1 clock");
        std::vector<uint32_t> s((n - 52) / 4);
        std::memcpy(s.data(), b + 52, n - 52);
        q.raw.core.restore(s);
        const auto before = q.raw.snapshot();
        q.update();
        if (q.controls != std::array<float, 8>{{v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7]}} ||
            before != q.raw.snapshot())
            throw std::invalid_argument("CHL1 control coherence");
        *this = std::move(q);
    }
};
}
