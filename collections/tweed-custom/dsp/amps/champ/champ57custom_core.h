#pragma once
#include "audio_scratch.h"
#include "host_context.h"
#include "champ57custom_data.h"
#include "champ57custom_kernel.h"
#include <cmath>

namespace reyfx {
class alignas(32) Champ57customMono : public NumericStorage<Champ57customLayout> {
public:
    float f(unsigned i) const { return champ57custom_native::hfFloat(w[i]); }

    void put(unsigned i, float v) { w[i] = champ57custom_native::hfBits(v); }

    void prepare(float rate) {
        const Champ57customBank* b = nullptr;
        for (const auto& q : champ57customBanks)
            if (float(q.rate) == rate) b = &q;
        if (!b) throw std::invalid_argument("Champ57custom rate");
        allocate();
        loadCanonical(b->words.data());
    }

    void set(unsigned i, float v) {
        OriginalHostFloatScope fp;
        relink();
        const auto p = address();
        switch (i) {
            case 0:
                champ57custom_native::Champ57custom_2a22730(p + 0, v);
                break;
            case 1:
                champ57custom_native::Champ57custom_2a22760(p + 0, v);
                break;
            case 2:
                champ57custom_native::Champ57custom_2a22790(p + 0, uint8_t(v != 0));
                break;
            case 3:
                champ57custom_native::Champ57custom_2a227f0(p + 0, uint8_t(v != 0));
                break;
            case 4:
                champ57custom_native::Champ57custom_2b1f970(p + 32, unsigned(v));
                break;
            case 5:
                champ57custom_native::Champ57custom_2b1fe90(p + 248, v);
                break;
            default:
                throw std::invalid_argument("Champ57custom control");
        }
    }

    void reset() {
        OriginalHostFloatScope fp;
        relink();
        champ57custom_native::Champ57custom_2a223f0(address());
    }

    void restore(const std::vector<uint32_t>& a) {
        OriginalHostFloatScope fp;
        if (a.size() != Champ57customLayout::stateWords) throw std::invalid_argument("State length");
        Champ57customMono q;
        q.prepare(champ57custom_native::hfFloat(a[1]));
        const auto b = q.snapshot();
        if (a[0] != 1 || a[2] != 1024 || (a[3] & ~3u) ||
            !std::isfinite(champ57custom_native::hfFloat(a[68])) ||
            champ57custom_native::hfFloat(a[68]) < 0.0f || champ57custom_native::hfFloat(a[68]) > 1.0f ||
            ((a[11] >> 0) & 4294967295u) > 1u)
            throw std::invalid_argument("State header");
        for (unsigned i = 0; i < Champ57customLayout::rootWords; ++i) {
            if (i >= 118 && i < 128) {
                if ((i - 118) % 2 == 0) {
                    double value;
                    std::memcpy(&value, a.data() + i, 8);
                    if (!std::isfinite(value)) throw std::invalid_argument("Nonfinite root double");
                }
                continue;
            }
            if (i >= 130 && i < 136) {
                if ((i - 130) % 2 == 0) {
                    double value;
                    std::memcpy(&value, a.data() + i, 8);
                    if (!std::isfinite(value)) throw std::invalid_argument("Nonfinite root double");
                }
                continue;
            }
            if (!std::isfinite(champ57custom_native::hfFloat(a[i])))
                throw std::invalid_argument("Nonfinite root");
        }
        unsigned pos = Champ57customLayout::rootWords;
        for (unsigned r = 1; r < Champ57customLayout::regionCount; ++r) {
            if (Champ57customLayout::scratch[r]) continue;
            const unsigned n = Champ57customLayout::sizes[r];
            if (r == 1 || r == 24 || r == 25 || r == 26 || r == 27 || r == 28) {
                for (unsigned j = 0; j < n; ++j)
                    if (a[pos + j] != b[pos + j]) throw std::invalid_argument("Immutable curve");
            } else if (r == 3 || r == 4 || r == 5 || r == 6 || r == 7 || r == 8 || r == 9 || r == 10 ||
                       r == 11 || r == 12 || r == 13 || r == 14 || r == 15 || r == 16 || r == 17 || r == 18 ||
                       r == 19 || r == 20 || r == 21 || r == 22 || r == 23) {
                for (unsigned j = 0; j < n; j += 2) {
                    double v;
                    std::memcpy(&v, a.data() + pos + j, 8);
                    if (!std::isfinite(v)) throw std::invalid_argument("Nonfinite double network");
                }
            } else {
                for (unsigned j = 0; j < n; ++j)
                    if (!std::isfinite(champ57custom_native::hfFloat(a[pos + j])))
                        throw std::invalid_argument("Nonfinite state");
            }
            if (r == -1)
                for (unsigned j = 1; j < n; j += 3)
                    if (a[pos + j] != b[pos + j]) throw std::invalid_argument("Immutable diode ordinate");
            pos += n;
        }
        q.loadCanonical(a.data());
        if (q.snapshot() != a) throw std::invalid_argument("Canonical state");
        *this = std::move(q);
        relink();
    }

    void mono(const float* input, float* output, unsigned n) {
        if (n > 1024) throw std::invalid_argument("Champ57custom span");
        OriginalHostFloatScope fp;
        relink();
        champ57custom_native::Champ57custom_2a22420(address(), const_cast<float*>(input), output, n);
        champ57custom_native::Champ57custom_2a22560(address(), output, output, n);
    }
};

class Champ57customRaw {
public:
    std::array<Champ57customMono, 2> channels;

    void prepare(float r) {
        for (auto& c : channels) c.prepare(r);
    }

    void rawSet(unsigned c, unsigned i, float v) { channels.at(c).set(i, v); }

    void mono(unsigned c, const float* in, float* out, unsigned n) { channels.at(c).mono(in, out, n); }

    void reset() {
        for (auto& c : channels) c.reset();
    }

    void process(float* a, unsigned n) {
        for (unsigned start = 0; start < n; start += 1024) {
            const unsigned k = std::min(1024u, n - start);
            for (unsigned c = 0; c < 2; ++c) {
                reyfx_opt::AudioScratch in(k), out(k);
                for (unsigned i = 0; i < k; ++i) in[i] = a[(start + i) * 2 + c];
                mono(c, in.data(), out.data(), k);
                for (unsigned i = 0; i < k; ++i) a[(start + i) * 2 + c] = out[i];
            }
        }
    }
};
}
