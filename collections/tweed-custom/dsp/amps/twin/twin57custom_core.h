#pragma once
#include "audio_scratch.h"
#include "host_context.h"
#include "twin57custom_data.h"
#include "twin57custom_kernel.h"
#include <cmath>

namespace reyfx {
class alignas(32) Twin57customMono : public NumericStorage<Twin57customLayout> {
public:
    float f(unsigned i) const { return twin57custom_native::hfFloat(w[i]); }

    void put(unsigned i, float v) { w[i] = twin57custom_native::hfBits(v); }

    void prepare(float rate) {
        const Twin57customBank* b = nullptr;
        for (const auto& q : twin57customBanks)
            if (float(q.rate) == rate) b = &q;
        if (!b) throw std::invalid_argument("Twin57custom rate");
        allocate();
        loadCanonical(b->words.data());
    }

    void set(unsigned i, float v) {
        OriginalHostFloatScope fp;
        relink();
        const auto p = address();
        switch (i) {
            case 0:
                twin57custom_native::Twin57custom_2a1e380(p + 0, v);
                break;
            case 1:
                twin57custom_native::Twin57custom_2a1e3b0(p + 0, v);
                break;
            case 2:
                twin57custom_native::Twin57custom_2a1e3e0(p + 0, uint8_t(v != 0));
                break;
            case 3:
                twin57custom_native::Twin57custom_2a1e440(p + 0, uint8_t(v != 0));
                break;
            case 4:
                twin57custom_native::Twin57custom_2b19ca0(p + 32, unsigned(v));
                break;
            case 5:
                twin57custom_native::Twin57custom_2b19d10(p + 32, v);
                break;
            case 6:
                twin57custom_native::Twin57custom_2b19d40(p + 32, v);
                break;
            case 7:
                twin57custom_native::Twin57custom_2b19db0(p + 32, v);
                break;
            case 8:
                twin57custom_native::Twin57custom_2b19d80(p + 32, v);
                break;
            case 9:
                twin57custom_native::Twin57custom_2b1d840(p + 728, v);
                break;
            default:
                throw std::invalid_argument("Twin57custom control");
        }
    }

    void reset() {
        OriginalHostFloatScope fp;
        relink();
        twin57custom_native::Twin57custom_2a1e040(address());
    }

    void restore(const std::vector<uint32_t>& a) {
        OriginalHostFloatScope fp;
        if (a.size() != Twin57customLayout::stateWords) throw std::invalid_argument("State length");
        Twin57customMono q;
        q.prepare(twin57custom_native::hfFloat(a[1]));
        const auto b = q.snapshot();
        if (a[0] != 1 || a[2] != 1024 || (a[3] & ~3u) || ((a[94] >> 0) & 4294967295u) > 2u ||
            !std::isfinite(twin57custom_native::hfFloat(a[188])) ||
            twin57custom_native::hfFloat(a[188]) < 0.0f || twin57custom_native::hfFloat(a[188]) > 1.0f ||
            !std::isfinite(twin57custom_native::hfFloat(a[97])) ||
            twin57custom_native::hfFloat(a[97]) < 0.0f || twin57custom_native::hfFloat(a[97]) > 1.0f ||
            !std::isfinite(twin57custom_native::hfFloat(a[98])) ||
            twin57custom_native::hfFloat(a[98]) < 0.0f || twin57custom_native::hfFloat(a[98]) > 1.0f ||
            !std::isfinite(twin57custom_native::hfFloat(a[96])) ||
            twin57custom_native::hfFloat(a[96]) < 1.0000000116860974e-07f ||
            twin57custom_native::hfFloat(a[96]) > 1.0f ||
            !std::isfinite(twin57custom_native::hfFloat(a[95])) ||
            twin57custom_native::hfFloat(a[95]) < 0.0f || twin57custom_native::hfFloat(a[95]) > 1.0f)
            throw std::invalid_argument("State header");
        for (unsigned i = 0; i < Twin57customLayout::rootWords; ++i) {
            if (i >= 238 && i < 248) {
                if ((i - 238) % 2 == 0) {
                    double value;
                    std::memcpy(&value, a.data() + i, 8);
                    if (!std::isfinite(value)) throw std::invalid_argument("Nonfinite root double");
                }
                continue;
            }
            if (i >= 250 && i < 256) {
                if ((i - 250) % 2 == 0) {
                    double value;
                    std::memcpy(&value, a.data() + i, 8);
                    if (!std::isfinite(value)) throw std::invalid_argument("Nonfinite root double");
                }
                continue;
            }
            if (!std::isfinite(twin57custom_native::hfFloat(a[i])))
                throw std::invalid_argument("Nonfinite root");
        }
        unsigned pos = Twin57customLayout::rootWords;
        for (unsigned r = 1; r < Twin57customLayout::regionCount; ++r) {
            if (Twin57customLayout::scratch[r]) continue;
            const unsigned n = Twin57customLayout::sizes[r];
            if (r == 4 || r == 5 || r == 35 || r == 60 || r == 61 || r == 62) {
                for (unsigned j = 0; j < n; ++j)
                    if (a[pos + j] != b[pos + j]) throw std::invalid_argument("Immutable curve");
            } else if (r == 6 || r == 7 || r == 8 || r == 9 || r == 10 || r == 11 || r == 12 || r == 13 ||
                       r == 14 || r == 15 || r == 16 || r == 17 || r == 18 || r == 19 || r == 20 || r == 21 ||
                       r == 22 || r == 23 || r == 24 || r == 25 || r == 26 || r == 27 || r == 28 || r == 29 ||
                       r == 30 || r == 31 || r == 32 || r == 33 || r == 34 || r == 36 || r == 37 || r == 38 ||
                       r == 39 || r == 40 || r == 41 || r == 42 || r == 43 || r == 44 || r == 45 || r == 46 ||
                       r == 47 || r == 48 || r == 49 || r == 50 || r == 51 || r == 52 || r == 53 || r == 54 ||
                       r == 55 || r == 56 || r == 57 || r == 58 || r == 59) {
                for (unsigned j = 0; j < n; j += 2) {
                    double v;
                    std::memcpy(&v, a.data() + pos + j, 8);
                    if (!std::isfinite(v)) throw std::invalid_argument("Nonfinite double network");
                }
            } else {
                for (unsigned j = 0; j < n; ++j)
                    if (!std::isfinite(twin57custom_native::hfFloat(a[pos + j])))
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
        if (n > 1024) throw std::invalid_argument("Twin57custom span");
        OriginalHostFloatScope fp;
        relink();
        twin57custom_native::Twin57custom_2a1e070(address(), const_cast<float*>(input), output, n);
        twin57custom_native::Twin57custom_2a1e1b0(address(), output, output, n);
    }
};

class Twin57customRaw {
public:
    std::array<Twin57customMono, 2> channels;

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
