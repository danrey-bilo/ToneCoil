#pragma once
#include "audio_scratch.h"
#include "host_context.h"
#include "deluxe57custom_data.h"
#include "deluxe57custom_kernel.h"
#include <cmath>

namespace reyfx {
class alignas(32) Deluxe57customMono : public NumericStorage<Deluxe57customLayout> {
public:
    float f(unsigned i) const { return deluxe57custom_native::hfFloat(w[i]); }

    void put(unsigned i, float v) { w[i] = deluxe57custom_native::hfBits(v); }

    void prepare(float rate) {
        const Deluxe57customBank* b = nullptr;
        for (const auto& q : deluxe57customBanks)
            if (float(q.rate) == rate) b = &q;
        if (!b) throw std::invalid_argument("Deluxe57custom rate");
        allocate();
        loadCanonical(b->words.data());
    }

    void set(unsigned i, float v) {
        OriginalHostFloatScope fp;
        relink();
        const auto p = address();
        switch (i) {
            case 0:
                deluxe57custom_native::Deluxe57custom_2a2eff0(p + 0, v);
                break;
            case 1:
                deluxe57custom_native::Deluxe57custom_2a2f020(p + 0, v);
                break;
            case 2:
                deluxe57custom_native::Deluxe57custom_2a2f050(p + 0, uint8_t(v != 0));
                break;
            case 3:
                deluxe57custom_native::Deluxe57custom_2a2f0b0(p + 0, uint8_t(v != 0));
                break;
            case 4:
                deluxe57custom_native::Deluxe57custom_2b30540(p + 32, unsigned(v));
                break;
            case 5:
                deluxe57custom_native::Deluxe57custom_2b30570(p + 32, v);
                break;
            case 6:
                deluxe57custom_native::Deluxe57custom_2b30550(p + 32, v);
                break;
            case 7:
                deluxe57custom_native::Deluxe57custom_2b30560(p + 32, v);
                break;
            default:
                throw std::invalid_argument("Deluxe57custom control");
        }
    }

    void reset() {
        OriginalHostFloatScope fp;
        relink();
        deluxe57custom_native::Deluxe57custom_2a2ecb0(address());
    }

    void restore(const std::vector<uint32_t>& a) {
        OriginalHostFloatScope fp;
        if (a.size() != Deluxe57customLayout::stateWords) throw std::invalid_argument("State length");
        Deluxe57customMono q;
        q.prepare(deluxe57custom_native::hfFloat(a[1]));
        const auto b = q.snapshot();
        if (a[0] != 1 || a[2] != 1024 || (a[3] & ~3u) ||
            !std::isfinite(deluxe57custom_native::hfFloat(a[13])) ||
            deluxe57custom_native::hfFloat(a[13]) < 0.0f || deluxe57custom_native::hfFloat(a[13]) > 1.0f ||
            !std::isfinite(deluxe57custom_native::hfFloat(a[14])) ||
            deluxe57custom_native::hfFloat(a[14]) < 0.0f || deluxe57custom_native::hfFloat(a[14]) > 1.0f ||
            !std::isfinite(deluxe57custom_native::hfFloat(a[15])) ||
            deluxe57custom_native::hfFloat(a[15]) < 0.0f || deluxe57custom_native::hfFloat(a[15]) > 1.0f)
            throw std::invalid_argument("State header");
        for (unsigned i = 0; i < Deluxe57customLayout::rootWords; ++i) {
            if (i >= 152 && i < 162) {
                if ((i - 152) % 2 == 0) {
                    double value;
                    std::memcpy(&value, a.data() + i, 8);
                    if (!std::isfinite(value)) throw std::invalid_argument("Nonfinite root double");
                }
                continue;
            }
            if (i >= 164 && i < 170) {
                if ((i - 164) % 2 == 0) {
                    double value;
                    std::memcpy(&value, a.data() + i, 8);
                    if (!std::isfinite(value)) throw std::invalid_argument("Nonfinite root double");
                }
                continue;
            }
            if (!std::isfinite(deluxe57custom_native::hfFloat(a[i])))
                throw std::invalid_argument("Nonfinite root");
        }
        unsigned pos = Deluxe57customLayout::rootWords;
        for (unsigned r = 1; r < Deluxe57customLayout::regionCount; ++r) {
            if (Deluxe57customLayout::scratch[r]) continue;
            const unsigned n = Deluxe57customLayout::sizes[r];
            if (r == 1 || r == 2 || r == 15 || r == 36 || r == 37 || r == 38) {
                for (unsigned j = 0; j < n; ++j)
                    if (a[pos + j] != b[pos + j]) throw std::invalid_argument("Immutable curve");
            } else if (r == 3 || r == 4 || r == 5 || r == 6 || r == 7 || r == 8 || r == 9 || r == 10 ||
                       r == 11 || r == 12 || r == 13 || r == 15 || r == 16 || r == 17 || r == 18 || r == 19 ||
                       r == 20 || r == 21 || r == 22 || r == 23 || r == 24 || r == 25 || r == 26 || r == 27 ||
                       r == 28 || r == 29 || r == 30 || r == 31 || r == 32 || r == 33 || r == 34 || r == 35) {
                for (unsigned j = 0; j < n; j += 2) {
                    double v;
                    std::memcpy(&v, a.data() + pos + j, 8);
                    if (!std::isfinite(v)) throw std::invalid_argument("Nonfinite double network");
                }
            } else {
                for (unsigned j = 0; j < n; ++j)
                    if (!std::isfinite(deluxe57custom_native::hfFloat(a[pos + j])))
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
        if (n > 1024) throw std::invalid_argument("Deluxe57custom span");
        OriginalHostFloatScope fp;
        relink();
        deluxe57custom_native::Deluxe57custom_2a2ece0(address(), const_cast<float*>(input), output, n);
        deluxe57custom_native::Deluxe57custom_2a2ee20(address(), output, output, n);
    }
};

class Deluxe57customRaw {
public:
    std::array<Deluxe57customMono, 2> channels;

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
