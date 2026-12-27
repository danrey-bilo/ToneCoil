#pragma once
#include "host_context.h"
#include "delay_stomp_data.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace reyfx {
class DelayStompCore {
public:
    std::array<uint32_t, 30> w = delayStompConstructor;
    std::vector<float> ring = std::vector<float>(2, 0.f);

    float f(unsigned i) const {
        float v;
        std::memcpy(&v, w.data() + i, 4);
        return v;
    }

    void put(unsigned i, float v) { std::memcpy(w.data() + i, &v, 4); }

#include "delay_stomp_design.h"

    void delay() {
        const float seconds = f(5) * .0010000000474974513f;
        const unsigned n = unsigned(std::clamp(int(seconds * f(1)), 1, int(w[11])));
        w[23] = n;
        w[21] = (w[22] + w[24] - n) % w[24];
    }

    void prepare(float rate, unsigned block = 64) {
        OriginalHostFloatScope fp;
        if (!std::isfinite(rate) || rate < 8000 || rate > 384000 || !block || block > 1048576)
            throw std::invalid_argument("Delay rate/block");
        put(1, rate);
        w[2] = block;
        w[11] = unsigned(int(rate + rate));
        w[24] = w[28] = w[11] + 2;
        ring.assign(w[24], 0.f);
        w[20] = 1;
        w[21] = w[22] = 0;
        delay();
        bqDesign(12, 1000, 1, 0, 1);
    }

    void set(unsigned i, float v) {
        if (i >= 3 || !std::isfinite(v) || v < 0 || v > (i == 0 ? 10000.f : 1.f))
            throw std::invalid_argument("Delay raw control");
        if (i == 0) {
            put(5, v);
            delay();
        } else if (i == 1)
            put(7, v);
        else {
            put(10, v);
            put(9, 1.f - v);
        }
    }

    void reset() {
        w[22] = 0;
        w[21] = (w[24] - w[23]) % w[24];
        std::fill(ring.begin(), ring.end(), 0.f);
    }

    void process(const float* in, float* out, unsigned n) {
        OriginalHostFloatScope fp;
        for (unsigned i = 0; i < n; ++i) {
            const float dry = in[i], sum = dry + f(8), input = sum > -4.f ? std::min(sum, 4.f) : -4.f;
            ring[w[22]] = input;
            const float delayed = ring[w[21]], y = delayed * f(12) + f(17),
                        s1 = (delayed * f(13) - y * f(15)) + f(18), s2 = delayed * f(14) - y * f(16);
            w[22] = (w[22] + 1) % w[24];
            w[21] = (w[21] + 1) % w[24];
            put(17, s1);
            put(18, s2);
            put(8, y * f(7));
            out[i] = y * f(10) + dry * f(9);
        }
    }

    std::vector<uint32_t> snapshot() const {
        std::vector<uint32_t> s(w.begin(), w.end());
        s.resize(30 + ring.size());
        std::memcpy(s.data() + 30, ring.data(), ring.size() * 4);
        return s;
    }

    void restore(const std::vector<uint32_t>& s) {
        if (s.size() < 32 || s.size() > 800000) throw std::invalid_argument("Delay state length");
        DelayStompCore q;
        std::copy_n(s.begin(), 30, q.w.begin());
        auto number = [&](unsigned i) {
            float v;
            std::memcpy(&v, s.data() + i, 4);
            if (!std::isfinite(v)) throw std::invalid_argument("Delay nonfinite state");
            return v;
        };
        const float r = number(1);
        q.prepare(r, s[2]);
        const unsigned count = unsigned(q.ring.size());
        if (s.size() != 30 + count || s[21] >= count || s[22] >= count || s[23] != q.w[23] ||
            s[21] != (s[22] + count - s[23]) % count)
            throw std::invalid_argument("Delay cursor state");
        for (unsigned i : {0u, 3u, 4u, 6u, 11u, 19u, 20u, 24u, 25u, 26u, 27u, 28u, 29u})
            if (s[i] != q.w[i]) throw std::invalid_argument("Delay immutable state");
        for (unsigned i = 12; i < 17; ++i)
            if (s[i] != q.w[i]) throw std::invalid_argument("Delay coefficient state");
        if (number(5) < 0 || number(5) > 10000 || number(7) < 0 || number(7) > 1 || number(10) < 0 ||
            number(10) > 1 ||
            (number(9) != 1.f - number(10) &&
             !(s[9] == delayStompConstructor[9] && s[10] == delayStompConstructor[10])))
            throw std::invalid_argument("Delay parameter state");
        number(8);
        number(17);
        number(18);
        for (unsigned i = 30; i < s.size(); ++i)
            if (std::abs(number(i)) > 4) throw std::invalid_argument("Delay ring state");
        std::copy_n(s.begin(), 30, q.w.begin());
        std::memcpy(q.ring.data(), s.data() + 30, count * 4);
        *this = std::move(q);
    }
};

class DelayStompRaw {
public:
    std::array<DelayStompCore, 2> channels;

    void prepare(float r) {
        for (auto& c : channels) c.prepare(r);
    }

    void rawSet(unsigned c, unsigned i, float v) { channels.at(c).set(i, v); }

    void mono(unsigned c, const float* in, float* out, unsigned n) { channels.at(c).process(in, out, n); }

    void reset() {
        for (auto& c : channels) c.reset();
    }

    void process(float* a, unsigned n) {
        std::array<float, 64> in, out;
        for (unsigned start = 0; start < n; start += 64) {
            unsigned count = std::min(64u, n - start);
            for (unsigned c = 0; c < 2; ++c) {
                for (unsigned i = 0; i < count; ++i) in[i] = a[(start + i) * 2 + c];
                mono(c, in.data(), out.data(), count);
                for (unsigned i = 0; i < count; ++i) a[(start + i) * 2 + c] = out[i];
            }
        }
    }
};
}
