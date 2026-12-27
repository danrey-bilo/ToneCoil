#pragma once
#include "host_context.h"
#include "legacy_chorus_data.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace reyfx {
class LegacyChorusCore {
public:
    struct Lane {
        std::array<uint32_t, 20> w{};
        std::vector<float> ring;

        float f(unsigned i) const {
            float v;
            std::memcpy(&v, w.data() + i, 4);
            return v;
        }

        void put(unsigned i, float v) { std::memcpy(w.data() + i, &v, 4); }
    };

    std::array<uint32_t, 6> w{};
    std::array<Lane, 2> lanes;

    float f(unsigned i) const {
        float v;
        std::memcpy(&v, w.data() + i, 4);
        return v;
    }

    void put(unsigned i, float v) { std::memcpy(w.data() + i, &v, 4); }

    void prepare(float rate) {
        const LegacyChorusBank* b = nullptr;
        for (const auto& q : legacyChorusBanks)
            if (float(q.rate) == rate) b = &q;
        if (!b) throw std::invalid_argument("Legacy Chorus rate");
        std::copy_n(b->words.begin(), 6, w.begin());
        for (unsigned c = 0; c < 2; ++c) {
            std::copy_n(b->words.begin() + 6 + c * 20, 20, lanes[c].w.begin());
            lanes[c].ring.assign(lanes[c].w[17], 0.f);
        }
    }

    void set(unsigned i, float v) {
        OriginalHostFloatScope fp;
        constexpr float lo[]{0, 0, 0, 0}, hi[]{20000, 8, 50, 1};
        if (i >= 4 || !std::isfinite(v) || v < lo[i] || v > hi[i])
            throw std::invalid_argument("Legacy Chorus raw control");
        if (f(i + 1) == v) return;
        put(i + 1, v);
        for (auto& l : lanes) {
            if (i == 0)
                l.put(1, v / f(0));
            else if (i == 1)
                l.put(14, v);
            else if (i == 2)
                l.put(15, v);
            else {
                l.put(18, std::sqrt(v));
                l.put(19, std::sqrt(1.f - v));
            }
        }
    }

    void reset() {
        for (auto& l : lanes) std::fill(l.ring.begin(), l.ring.end(), 0.f);
    }

    void lane(unsigned channel, const float* in, float* out, unsigned n) {
        auto& l = lanes[channel];
        std::array<float, 64> triangle, delays;
        float phase = l.f(0);
        for (unsigned i = 0; i < n; ++i) {
            if (phase > 1.f) phase = phase - 1.f;
            triangle[i] = 1.f - std::abs(phase - .5f) * 4.f;
            phase = phase + l.f(1);
        }
        l.put(0, phase);
        const float meter = (triangle[0] + 1.f) * .5f;
        l.put(2, meter > 0 ? (meter <= 1.f ? meter : 1.f) : 0.f);
        const double t = double(f(0) / float(n));
        for (unsigned p : {4u, 9u}) {
            const float alpha = float(1. - t / (double(l.f(p + 2)) * 3.141592653589793 + t));
            l.put(p + 3, alpha);
            l.put(p + 4, 1.f - (alpha + alpha));
        }
        const float oldScale = l.f(4), oldOffset = l.f(9),
                    nextScale = (l.f(14) + l.f(5)) * l.f(7) + l.f(8) * oldScale,
                    nextOffset = (l.f(15) + l.f(10)) * l.f(12) + oldOffset * l.f(13),
                    scaleStep = (nextScale - oldScale) / float(n),
                    offsetStep = (nextOffset - oldOffset) / float(n);
        for (unsigned i = 0; i < n; ++i) {
            const float k = float(i + 1);
            delays[i] = (k * scaleStep + oldScale) * triangle[i] + (k * offsetStep + oldOffset);
        }
        l.put(4, nextScale);
        l.put(5, l.f(14));
        l.put(9, nextOffset);
        l.put(10, l.f(15));
        const float perMs = f(0) / 1000.f;
        const int64_t size = int64_t(l.ring.size());
        auto wrap = [&](int64_t index) {
            return unsigned(index < 0 ? index + size : index >= size ? index - size : index);
        };
        unsigned pos = l.w[16];
        for (unsigned i = 0; i < n; ++i) {
            l.ring[pos] = in[i];
            const float neg = -(perMs * delays[i]);
            const int64_t whole = int64_t(neg);
            const float part = neg - float(whole);
            const unsigned read = wrap(int64_t(pos) + whole), previous = wrap(int64_t(read) - 1);
            const float wet = (part + 1.f) * l.ring[read] - part * l.ring[previous];
            out[i] = wet * l.f(18) + in[i] * l.f(19);
            if (++pos == l.ring.size()) pos = 0;
        }
        l.w[16] = pos;
    }

    void kernel(float* a, unsigned n) {
        OriginalHostFloatScope fp;
        std::array<float, 64> in, out;
        for (unsigned c = 0; c < 2; ++c) {
            for (unsigned i = 0; i < n; ++i) in[i] = a[i * 2 + c];
            lane(c, in.data(), out.data(), n);
            for (unsigned i = 0; i < n; ++i) a[i * 2 + c] = out[i];
        }
    }

    void process(float* a, unsigned n) {
        for (unsigned j = 0; j < n; j += 64) kernel(a + j * 2, std::min(64u, n - j));
    }

    std::vector<uint32_t> snapshot() const {
        std::vector<uint32_t> a(w.begin(), w.end());
        for (const auto& l : lanes) {
            a.insert(a.end(), l.w.begin(), l.w.end());
            const auto start = a.size();
            a.resize(start + l.ring.size());
            std::memcpy(a.data() + start, l.ring.data(), l.ring.size() * 4);
        }
        return a;
    }

    void restore(const std::vector<uint32_t>& a) {
        OriginalHostFloatScope fp;
        if (a.size() < 46) throw std::invalid_argument("Chorus state length");
        LegacyChorusCore q;
        float rate;
        std::memcpy(&rate, a.data(), 4);
        q.prepare(rate);
        if (a.size() != q.snapshot().size()) throw std::invalid_argument("Chorus ring length");
        for (unsigned j = 1; j < 5; ++j) {
            float v;
            std::memcpy(&v, a.data() + j, 4);
            q.set(j - 1, v);
        }
        if (a[5] != q.w[5]) throw std::invalid_argument("Chorus fixed phase");
        q.w = {a[0], a[1], a[2], a[3], a[4], a[5]};
        unsigned start = 6;
        for (unsigned c = 0; c < 2; ++c) {
            auto& l = q.lanes[c];
            const auto fixed = l.w;
            std::copy_n(a.begin() + start, 20, l.w.begin());
            for (unsigned j = 0; j < 20; ++j)
                if (j != 16 && j != 17 && !std::isfinite(l.f(j)))
                    throw std::invalid_argument("Chorus finite state");
            for (unsigned j : {1u, 3u, 6u, 11u, 14u, 15u, 17u, 18u, 19u})
                if (l.w[j] != fixed[j]) throw std::invalid_argument("Chorus derived state");
            if (l.w[16] >= l.ring.size() || l.f(0) < 0 || l.f(0) > 1.f + l.f(1) || l.f(2) < 0 || l.f(2) > 1 ||
                (!((l.f(7) == 0 && l.f(8) == 0) ||
                   (l.f(7) >= 0 && l.f(7) <= 1 && l.f(8) == 1.f - (l.f(7) + l.f(7))))) ||
                (!((l.f(12) == 0 && l.f(13) == 0) ||
                   (l.f(12) >= 0 && l.f(12) <= 1 && l.f(13) == 1.f - (l.f(12) + l.f(12))))))
                throw std::invalid_argument("Chorus oscillator/smoothing state");
            std::memcpy(l.ring.data(), a.data() + start + 20, l.ring.size() * 4);
            for (float v : l.ring)
                if (!std::isfinite(v)) throw std::invalid_argument("Chorus ring value");
            start += 20 + unsigned(l.ring.size());
        }
        *this = std::move(q);
    }
};

class LegacyChorusRaw {
public:
    LegacyChorusCore core;

    void prepare(float r) { core.prepare(r); }

    void rawSet(unsigned c, unsigned i, float v) {
        if (c) throw std::invalid_argument("Chorus stereo core");
        core.set(i, v);
    }

    void reset() { core.reset(); }

    void process(float* a, unsigned n) { core.process(a, n); }

    auto snapshot() const { return core.snapshot(); }

    unsigned snapshotWords() const { return unsigned(core.snapshot().size()); }
};
}
