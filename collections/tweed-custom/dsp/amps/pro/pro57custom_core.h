#pragma once
#include "audio_scratch.h"
#include "host_context.h"
#include "pro57custom_data.h"
#include "pro57custom_kernel.h"
#include <cmath>

namespace reyfx {
class alignas(32) Pro57customMono : public NumericStorage<Pro57customLayout> {
public:
    float f(unsigned i) const { return pro57custom_native::hfFloat(w[i]); }

    void put(unsigned i, float v) { w[i] = pro57custom_native::hfBits(v); }

    void prepare(float rate) {
        const Pro57customBank* b = nullptr;
        for (const auto& q : pro57customBanks)
            if (float(q.rate) == rate) b = &q;
        if (!b) throw std::invalid_argument("Pro57custom rate");
        allocate();
        loadCanonical(b->words.data());
    }

    void set(unsigned i, float v) {
        OriginalHostFloatScope fp;
        relink();
        const auto p = address();
        switch (i) {
            case 0:
                pro57custom_native::Pro57custom_2a2ac40(p + 0, v);
                break;
            case 1:
                pro57custom_native::Pro57custom_2a2ac70(p + 0, v);
                break;
            case 2:
                pro57custom_native::Pro57custom_2a2aca0(p + 0, uint8_t(v != 0));
                break;
            case 3:
                pro57custom_native::Pro57custom_2a2ad00(p + 0, uint8_t(v != 0));
                break;
            case 4:
                pro57custom_native::Pro57custom_2b2b840(p + 32, unsigned(v));
                break;
            case 5:
                pro57custom_native::Pro57custom_2b2dd00(p + 880, v);
                break;
            case 6:
                pro57custom_native::Pro57custom_2b2b760(p + 32, v);
                break;
            case 7:
                pro57custom_native::Pro57custom_2b2b780(p + 32, v);
                break;
            case 8:
                pro57custom_native::Pro57custom_2b2b7c0(p + 32, v);
                break;
            case 9:
                pro57custom_native::Pro57custom_2b2b7a0(p + 32, v);
                break;
            default:
                throw std::invalid_argument("Pro57custom control");
        }
    }

    void reset() {
        OriginalHostFloatScope fp;
        relink();
        pro57custom_native::Pro57custom_2a2a900(address());
    }

    void restore(const std::vector<uint32_t>& a) {
        OriginalHostFloatScope fp;
        if (a.size() != Pro57customLayout::stateWords) throw std::invalid_argument("State length");
        Pro57customMono q;
        q.prepare(pro57custom_native::hfFloat(a[1]));
        const auto b = q.snapshot();
        if (a[0] != 1 || a[2] != 1024 || (a[3] & ~3u) ||
            !std::isfinite(pro57custom_native::hfFloat(a[226])) ||
            pro57custom_native::hfFloat(a[226]) < 0.0f || pro57custom_native::hfFloat(a[226]) > 1.0f ||
            !std::isfinite(pro57custom_native::hfFloat(a[11])) || pro57custom_native::hfFloat(a[11]) < 0.0f ||
            pro57custom_native::hfFloat(a[11]) > 1.0f || !std::isfinite(pro57custom_native::hfFloat(a[12])) ||
            pro57custom_native::hfFloat(a[12]) < 0.0f || pro57custom_native::hfFloat(a[12]) > 1.0f ||
            !std::isfinite(pro57custom_native::hfFloat(a[14])) || pro57custom_native::hfFloat(a[14]) < 0.0f ||
            pro57custom_native::hfFloat(a[14]) > 1.0f || !std::isfinite(pro57custom_native::hfFloat(a[13])) ||
            pro57custom_native::hfFloat(a[13]) < 0.0f || pro57custom_native::hfFloat(a[13]) > 1.0f)
            throw std::invalid_argument("State header");
        for (unsigned i = 0; i < Pro57customLayout::rootWords; ++i) {
            if (i >= 276 && i < 286) {
                if ((i - 276) % 2 == 0) {
                    double value;
                    std::memcpy(&value, a.data() + i, 8);
                    if (!std::isfinite(value)) throw std::invalid_argument("Nonfinite root double");
                }
                continue;
            }
            if (i >= 288 && i < 294) {
                if ((i - 288) % 2 == 0) {
                    double value;
                    std::memcpy(&value, a.data() + i, 8);
                    if (!std::isfinite(value)) throw std::invalid_argument("Nonfinite root double");
                }
                continue;
            }
            if (!std::isfinite(pro57custom_native::hfFloat(a[i])))
                throw std::invalid_argument("Nonfinite root");
        }
        unsigned pos = Pro57customLayout::rootWords;
        for (unsigned r = 1; r < Pro57customLayout::regionCount; ++r) {
            if (Pro57customLayout::scratch[r]) continue;
            const unsigned n = Pro57customLayout::sizes[r];
            if (r == 1 || r == 2 || r == 21 || r == 61 || r == 62 || r == 63) {
                for (unsigned j = 0; j < n; ++j)
                    if (a[pos + j] != b[pos + j]) throw std::invalid_argument("Immutable curve");
            } else if (r == 3 || r == 4 || r == 5 || r == 6 || r == 7 || r == 8 || r == 9 || r == 10 ||
                       r == 11 || r == 12 || r == 13 || r == 14 || r == 15 || r == 16 || r == 17 || r == 18 ||
                       r == 19 || r == 20 || r == 22 || r == 23 || r == 24 || r == 25 || r == 26 || r == 27 ||
                       r == 28 || r == 29 || r == 30 || r == 31 || r == 32 || r == 38 || r == 39 || r == 40 ||
                       r == 41 || r == 42 || r == 43 || r == 44 || r == 45 || r == 46 || r == 47 || r == 48 ||
                       r == 49 || r == 50 || r == 51 || r == 52 || r == 53 || r == 54 || r == 55 || r == 56 ||
                       r == 57 || r == 58 || r == 59 || r == 60) {
                for (unsigned j = 0; j < n; j += 2) {
                    double v;
                    std::memcpy(&v, a.data() + pos + j, 8);
                    if (!std::isfinite(v)) throw std::invalid_argument("Nonfinite double network");
                }
            } else {
                for (unsigned j = 0; j < n; ++j)
                    if (!std::isfinite(pro57custom_native::hfFloat(a[pos + j])))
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
        if (n > 1024) throw std::invalid_argument("Pro57custom span");
        OriginalHostFloatScope fp;
        relink();
        pro57custom_native::Pro57custom_2a2a930(address(), const_cast<float*>(input), output, n);
        pro57custom_native::Pro57custom_2a2aa70(address(), output, output, n);
    }
};

class Pro57customRaw {
public:
    std::array<Pro57customMono, 2> channels;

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
