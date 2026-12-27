#pragma once
#include "host_context.h"
#include "tremolo_data.h"
#include <array>
#include <vector>
#include <cmath>
#include <cstring>
#include <algorithm>
#include <stdexcept>

namespace reyfx {
class TremoloCore {
public:
    unsigned kind = 0;
    std::array<uint32_t, 22> words{};

    float f(unsigned i) const {
        float v;
        std::memcpy(&v, &words[i], 4);
        return v;
    }

    void put(unsigned i, float v) { std::memcpy(&words[i], &v, 4); }

    TremoloCore(unsigned k = 0) : kind(k) {
        if (k > 1) throw std::invalid_argument("Tremolo kind");
        std::copy(tremoloInitial[k], tremoloInitial[k] + 22, words.begin());
    }

    float rate() const { return f(1); }

    void frequency() {
        if (kind == 0) {
            float hz = f(5);
            if (words[2]) hz = 1.f / ((tremoloNoteFactors[words[4]] * 60.f) / f(3));
            words[8] = uint32_t(int((hz * 1073741824.f) / rate()));
        } else
            put(11, f(6) / f(5));
    }

    void prepare(float r, unsigned block = 256) {
        if (!std::isfinite(r) || r < 8000 || r > 384000 || !block || block > 1048576)
            throw std::invalid_argument("Tremolo rate/block");
        put(1, r);
        if (kind == 1) {
            put(5, r);
            words[2] = block;
        }
        frequency();
    }

    void set(unsigned i, float v) {
        if (!std::isfinite(v)) throw std::invalid_argument("Tremolo finite");
        if (kind == 0) {
            if (i > 4 || v < 0 || i == 0 && (v < .5f || v > 10) || i == 1 && v > 1 ||
                i == 2 && (v != 0 && v != 1) || i == 3 && (v <= 0 || v > 1000) ||
                i == 4 && (v > 17 || v != std::floor(v)))
                throw std::invalid_argument("Tremolo control");
            if (i == 0)
                put(5, v);
            else if (i == 1) {
                put(6, v);
                return;
            } else if (i == 2)
                words[2] = unsigned(v);
            else if (i == 3)
                put(3, v);
            else
                words[4] = unsigned(v);
            frequency();
        } else {
            if (i > 1 || i == 0 && (v < .1f || v > 12) || i == 1 && (v < 0 || v > 1))
                throw std::invalid_argument("Opto control");
            if (i == 0) {
                const float normalized = (v - .1f) / 11.8999996185302734375f;
                put(6, (f(8) - f(7)) * normalized + f(7));
                frequency();
            } else {
                put(9, v);
                if (v == 0) words[10] = 0;
            }
        }
    }

    void reset() { words[kind == 0 ? 7 : 10] = 0; }

    float lookup(float x) const {
        unsigned offset = kind == 0 ? 10 : 12;
        const float* table = kind == 0 ? tremoloWave : optoWave;
        const float d = x - f(offset + 4), position = d * f(offset + 3);
        if (position < 0) return d * f(offset + 6) + table[0];
        const int last = int(words[offset + 2]), i = int(position);
        if (i < last) return (table[i + 1] - table[i]) * (position - float(i)) + table[i];
        return (x - f(offset + 5)) * f(offset + 7) + table[last];
    }

    void process(float* a, unsigned n) {
        OriginalHostFloatScope fp;
        if (kind == 0) {
            const float depth = f(6);
            for (unsigned i = 0; i < n; ++i) {
                words[7] = (words[7] + words[8]) & 0x3fffffffu;
                const float x = float(words[7]) * 0.000000000931322574615478515625f, wave = lookup(x);
                put(20, wave);
                const float input = a[i];
                a[i] = (depth * wave) * input + (1.f - depth) * input;
            }
        } else {
            const float depth = f(9);
            if (depth <= 0) return;
            for (unsigned i = 0; i < n; ++i) {
                const float phase = float(int32_t(words[10])) * f(11), fraction = phase >= 1.f ? 0.f : phase;
                words[10] = phase < 1.f ? words[10] + 1u : 0u;
                const float wave = lookup((fraction + fraction) - 1.f), input = a[i];
                a[i] = (input * wave) * depth + (1.f - depth) * input;
            }
        }
    }

    std::vector<unsigned char> save() const {
        std::vector<unsigned char> b(96);
        std::memcpy(b.data(), "TRS1", 4);
        std::memcpy(b.data() + 4, &kind, 4);
        std::memcpy(b.data() + 8, words.data(), 88);
        return b;
    }

    void restore(const unsigned char* b, unsigned n) {
        if (n != 96 || std::memcmp(b, "TRS1", 4)) throw std::invalid_argument("TRS1");
        unsigned k;
        std::memcpy(&k, b + 4, 4);
        TremoloCore q(k);
        std::array<uint32_t, 22> w;
        std::memcpy(w.data(), b + 8, 88);
        float r;
        std::memcpy(&r, w.data() + 1, 4);
        q.prepare(r, k == 0 ? 256 : w[2]);
        const auto fixed = q.words;
        q.words = w;
        std::vector<unsigned> mutableWords = k == 0 ? std::vector<unsigned>{1, 2, 3, 4, 5, 6, 7, 8, 20}
                                                    : std::vector<unsigned>{1, 2, 5, 6, 9, 10, 11};
        for (unsigned i = 0; i < 22; ++i)
            if (std::find(mutableWords.begin(), mutableWords.end(), i) == mutableWords.end() &&
                w[i] != fixed[i])
                throw std::invalid_argument("Tremolo immutable state");
        if (k == 0) {
            if (w[2] > 1 || w[4] > 17 || w[7] >= 0x40000000u || !std::isfinite(q.f(20)))
                throw std::invalid_argument("Tremolo phase");
            q.set(0, q.f(5));
            q.set(1, q.f(6));
            q.set(2, float(w[2]));
            q.set(3, q.f(3));
            q.set(4, float(w[4]));
            if (q.words[8] != w[8]) throw std::invalid_argument("Tremolo step");
        } else {
            if (!std::isfinite(q.f(6)) || q.f(6) < .1f || q.f(6) > 12 || q.f(5) != r ||
                !std::isfinite(q.f(9)) || q.f(9) < 0 || q.f(9) > 1 || int32_t(w[10]) < 0 ||
                float(w[10]) > std::ceil(r / .1f) + 1)
                throw std::invalid_argument("Opto state");
            q.frequency();
            if (q.words[11] != w[11]) throw std::invalid_argument("Opto step");
        }
        q.words = w;
        *this = q;
    }
};
}
