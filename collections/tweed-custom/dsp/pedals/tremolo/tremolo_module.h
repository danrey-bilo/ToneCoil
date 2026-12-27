#pragma once
#include "tremolo_core.h"

namespace reyfx {
class TremoloModule {
public:
    inline static constexpr unsigned kind = 0;
    inline static constexpr const char* names[]{"Rate",   "Depth", "BPMSync",     "BPMMeter",
                                                "Bypass", "BPM",   "UseHostTempo"};
    std::array<float, 7> controls{{0x1.6fddd00000000p+2f, 0x1.f900000000000p+2f, 0x1.0000000000000p+0f,
                                   0x1.8000000000000p+2f, 0x0.0p+0f, 0x1.e000000000000p+6f,
                                   0x1.0000000000000p+0f}};
    std::array<TremoloCore, 2> cores{{TremoloCore(kind), TremoloCore(kind)}};
    float rate = 48000, hostTempo = 120, manualRate = kind == 0 ? 7.609375f : 5.5f;
    unsigned phase = 0, prepared = 0;

    float effectiveTempo() const { return controls[6] != 0 ? hostTempo : controls[5]; }

    float normalFrequency() const {
        if (controls[2] == 0) return kind == 0 ? controls[0] / 10.f : (controls[0] - 1.f) / 9.f;
        constexpr unsigned notes[]{15, 13, 14, 12, 10, 11, 9, 7, 8, 6, 4, 5, 3, 0};
        const float hz = 1.f / ((tremoloNoteFactors[notes[unsigned(controls[3])]] * 60.f) / effectiveTempo());
        if (kind == 0) {
            const float clipped = std::clamp(hz, .5f, 10.f);
            return std::pow((clipped - .5f) / 9.5f, .30000001192092896f);
        }
        return (std::clamp(hz, .1f, 12.f) - .1f) / 11.8999996185302734375f;
    }

    void update() {
        const float desired = normalFrequency();
        if (controls[2] != 0) controls[0] = kind == 0 ? desired * 10.f : desired * 9.f + 1.f;
        const float n = kind == 0 ? controls[0] / 10.f : (controls[0] - 1.f) / 9.f,
                    hz = kind == 0 ? std::pow(n, 3.3333332538604736f) * 9.5f + .5f
                                   : ((controls[0] - 1.f) * 11.8999996185302734375f) / 9.f + .1f,
                    depth = kind == 0 ? controls[1] / 10.f : (controls[1] - 1.f) / 9.f;
        for (auto& c : cores) {
            c.set(0, hz);
            c.set(1, depth);
        }
    }

    void set(unsigned i, float v) {
        constexpr float lo[]{0, 0, 0, 0, 0, 20, 0}, hi[]{10, 10, 1, 13, 1, 400, 1};
        if (i >= 7 || !std::isfinite(v) || v < lo[i] || v > hi[i] ||
            ((i >= 2 && i <= 4 || i == 6) && v != std::floor(v)))
            throw std::invalid_argument("Tremolo public control");
        if (i == 0 && controls[2] == 0) manualRate = v;
        if (i == 2 && v == 0 && controls[2] != 0) controls[0] = manualRate;
        controls[i] = v;
        if (prepared) update();
    }

    void setHostTempo(float v) {
        if (std::isfinite(v) && v > 0 && v != hostTempo) {
            hostTempo = v;
            if (prepared && controls[6] != 0) update();
        }
    }

    void prepare(float r, unsigned block = 256) {
        rate = r;
        for (auto& c : cores) c.prepare(r, 64);
        prepared = 1;
        update();
    }

    void reset() {
        for (auto& c : cores) c.reset();
        phase = 0;
    }

    void process(float* a, unsigned n) {
        std::array<float, 64> temp;
        unsigned start = 0, packet = 0;
        while (start < n) {
            unsigned count = std::min({n - start, 64u - phase, 64u - packet});
            if (controls[4] == 0)
                for (unsigned ch = 0; ch < 2; ++ch) {
                    for (unsigned k = 0; k < count; ++k) temp[k] = a[(start + k) * 2 + ch];
                    cores[ch].process(temp.data(), count);
                    for (unsigned k = 0; k < count; ++k) a[(start + k) * 2 + ch] = temp[k];
                }
            phase = (phase + count) % 64;
            packet = (packet + count) % 64;
            start += count;
        }
    }

    void warm(double s, unsigned block = 256) {
        auto n = std::uint64_t(std::llround(s * rate));
        std::vector<float> a(block * 2);
        while (n) {
            unsigned count = unsigned(std::min<std::uint64_t>(n, block));
            std::fill(a.begin(), a.end(), 0.f);
            process(a.data(), count);
            n -= count;
        }
    }

    std::array<float, 2> warmNative(double s, unsigned block = 256, bool parallel = false) {
        const unsigned skip = rate == 44100   ? 1528u
                              : rate == 48000 ? 1720u
                              : rate == 96000 ? (parallel ? 3128u : 3064u)
                                              : 0u,
                       resetAt = rate == 44100   ? 2176u
                                 : rate == 48000 ? 2432u
                                 : parallel      ? 4864u
                                                 : 4928u;
        auto n = (std::uint64_t(std::llround(s * rate)) + 7u) & ~std::uint64_t(7u);
        if (!skip || n < skip + resetAt) throw std::invalid_argument("Tremolo native clock");
        n -= skip;
        phase = 0;
        std::uint64_t done = 0;
        std::vector<float> a(block * 2);
        std::array<float, 2> last{};
        while (done < n) {
            unsigned count = unsigned(std::min<std::uint64_t>(n - done, block));
            if (done < resetAt) count = std::min(count, unsigned(resetAt - done));
            std::fill(a.begin(), a.end(), 0.f);
            process(a.data(), count);
            last = {a[(count - 1) * 2], a[(count - 1) * 2 + 1]};
            done += count;
            if (done == resetAt)
                for (auto& c : cores) c.reset();
        }
        return last;
    }

    std::vector<unsigned char> save() const {
        std::vector<unsigned char> b(244);
        std::memcpy(b.data(), "TMS1", 4);
        const unsigned k = kind;
        std::memcpy(b.data() + 4, &k, 4);
        std::memcpy(b.data() + 8, controls.data(), 28);
        std::memcpy(b.data() + 36, &hostTempo, 4);
        std::memcpy(b.data() + 40, &phase, 4);
        std::memcpy(b.data() + 44, &prepared, 4);
        std::memcpy(b.data() + 48, &manualRate, 4);
        for (unsigned i = 0; i < 2; ++i) {
            auto a = cores[i].save();
            std::memcpy(b.data() + 52 + i * 96, a.data(), 96);
        }
        return b;
    }

    void restore(const unsigned char* b, unsigned n) {
        if (n != 244 || std::memcmp(b, "TMS1", 4)) throw std::invalid_argument("TMS1");
        unsigned k;
        std::memcpy(&k, b + 4, 4);
        if (k != kind) throw std::invalid_argument("Tremolo variant");
        TremoloModule q;
        float c[7];
        std::memcpy(c, b + 8, 28);
        q.set(2, c[2]);
        for (unsigned i = 0; i < 7; ++i)
            if (i != 2) q.set(i, c[i]);
        std::memcpy(&q.manualRate, b + 48, 4);
        std::memcpy(&q.hostTempo, b + 36, 4);
        std::memcpy(&q.phase, b + 40, 4);
        std::memcpy(&q.prepared, b + 44, 4);
        for (unsigned i = 0; i < 2; ++i) {
            q.cores[i].restore(b + 52 + i * 96, 96);
            if (q.cores[i].kind != kind) throw std::invalid_argument("Tremolo core variant");
        }
        q.rate = q.cores[0].rate();
        if (q.rate != q.cores[1].rate() || !std::isfinite(q.hostTempo) || q.hostTempo <= 0 || q.phase >= 64 ||
            q.prepared != 1 || !std::isfinite(q.manualRate) || q.manualRate < (kind == 0 ? 0 : 1) ||
            q.manualRate > 10 || (q.controls[2] == 0 && q.manualRate != q.controls[0]))
            throw std::invalid_argument("Tremolo complete state");
        const auto saved = q.cores;
        const auto before = q.controls;
        q.update();
        for (unsigned i = 0; i < 2; ++i)
            if (q.cores[i].words != saved[i].words)
                throw std::invalid_argument("Tremolo parameter coherence");
        q.cores = saved;
        *this = std::move(q);
    }
};
}
