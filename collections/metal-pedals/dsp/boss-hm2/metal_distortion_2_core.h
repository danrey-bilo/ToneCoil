#pragma once
#include "metal_distortion_2_data.h"
#include "metal_constants.h"
#include "k_method_2state.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <stdexcept>
namespace reyfx {
class MetalDistortion2Core {
    const MetalDistortion2Bank* bank = nullptr;
    struct Point {
        float x, y;
    };
    struct Segment {
        float a, b, c;
        uint32_t padding;
        double inverseSpacing;
    };
    static_assert(sizeof(Point) == 8 && sizeof(Segment) == 24);
    struct Curve {
        std::array<Point, 201> points;
        std::array<Segment, 200> segments;
        float minimum = 0, maximum = 0, leftY = 0, rightY = 0, leftSlope = 0, rightSlope = 0, base = 0,
              scale = 0;
        float at(float x, unsigned i) const {
            const auto& s = segments[i];
            const double t = double(points[i + 1].x - x) * s.inverseSpacing;
            return float(((double(s.a) * t + double(s.b)) * t + double(s.c)) * t + double(points[i + 1].y));
        }
        float edge(float x) const {
            return x < maximum ? (x - minimum) * leftSlope + leftY : (x - maximum) * rightSlope + rightY;
        }
        float direct(float x) const {
            if (x <= minimum || maximum <= x)
                return edge(x);
            const int i =
                std::clamp(int((double(x) - double(base)) * double(scale)), 0, int(segments.size()) - 1);
            return at(x, unsigned(i));
        }
        float inverse(float x) const {
            if (x <= minimum || maximum <= x)
                return edge(x);
            unsigned lo = 0, hi = unsigned(points.size() - 1);
            while (hi - lo > 1) {
                const unsigned mid = (hi + lo) >> 1;
                if (points[mid].x <= x)
                    lo = mid;
                else
                    hi = mid;
            }
            return at(x, lo);
        }
        float derivative(float x, unsigned i) const {
            const auto& s = segments[i];
            const double t = double(points[i + 1].x - x) * s.inverseSpacing;
            return float((((double(s.a) * 3. * t + double(s.b) + double(s.b)) * t + double(s.c)) *
                          (-s.inverseSpacing)));
        }
        void build() {
            const unsigned n = unsigned(points.size());
            std::array<float, 201> m, u;
            m[0] = u[0] = 0.f;
            for (unsigned i = 1; i < n - 1; ++i) {
                const auto& a = points[i - 1];
                const auto& b = points[i];
                const auto& c = points[i + 1];
                const float sig = (b.x - a.x) / (c.x - a.x), p = sig * m[i - 1] + 2.f;
                m[i] = (sig - 1.f) / p;
                const float diff = (c.y - b.y) / (c.x - b.x) - (b.y - a.y) / (b.x - a.x);
                u[i] = ((diff * 6.f) / (c.x - a.x) - sig * u[i - 1]) / p;
            }
            m[n - 1] = (0.f - u[n - 2] * 0.f) / (m[n - 2] * 0.f + 1.f);
            // The model adds before multiplying in the back substitution.
            for (int i = int(n) - 2; i >= 0; --i)
                m[i] = (u[i] + m[i + 1]) * m[i];

            for (unsigned i = 0; i < n - 1; ++i) {
                const float dx = points[i + 1].x - points[i].x, dx2 = dx * dx;
                const double r = double(dx2) * (1. / 6.);
                segments[i] = {
                    float(double(m[i] - m[i + 1]) * r), float(double(m[i + 1]) * .5 * double(dx2)),
                    float(double(points[i].y - points[i + 1].y) - double((m[i + 1] + m[i + 1]) + m[i]) * r),
                    0, 1. / double(dx)};
            }
            minimum = points.front().x;
            maximum = points.back().x;
            leftY = points.front().y;
            rightY = points.back().y;
            leftSlope = derivative(minimum, 0);
            rightSlope = derivative(maximum, n - 2);
        }
    } inverse, clip;
    kis::CubicInverse biasInverse;
    static float asFloat(uint32_t x) {
        float y;
        std::memcpy(&y, &x, 4);
        return y;
    }
    static double asDouble(const uint32_t* p) {
        double y;
        std::memcpy(&y, p, 8);
        return y;
    }
    double d(unsigned i) const {
        double x;
        std::memcpy(&x, w.data() + i, 8);
        return x;
    }
    void d(unsigned i, double x) { std::memcpy(w.data() + i, &x, 8); }
    void designBQ(unsigned p, float c0, float c1, float c2, float d0, float d1, float d2) {
        const float k = w[0] + w[0], n = k * k * c2, z = k * k * d2, ad1 = k * d1, bc1 = k * c1, den = z + d0,
                    num = n + c0, inv = 1.f / (ad1 + den);
        w[p + 4] = (bc1 + num) * inv;
        w[p + 5] = ((c0 - n) + (c0 - n)) * inv;
        w[p + 6] = (num - bc1) * inv;
        w[p + 7] = ((d0 - z) + (d0 - z)) * inv;
        w[p + 8] = (den - ad1) * inv;
    }
    void low() {
        const float t = w[3], tt = t * t;
        const double x = t, y = tt;
        designBQ(31, 2.5f, float((x * MD_3c96c08 - y * MD_3c96bf0) + MD_3c96b70), asFloat(0x370cb6e1), 2.5f,
                 float((x * MD_3c96be0 - y * MD_3c96bf0) + MD_3c96bc8), asFloat(0x370cb6e1));
    }
    void high() {
        const float t = w[4], tt = t * t;
        const double x = t, y = tt;
        const std::array<float, 5> c{{1.f, float((x * MD_3c96ba0 - y * MD_3c96b90) + MD_3c96b38),
                                      float((x * MD_3c96ad0 - y * MD_3c96ac8) + MD_3c96a98),
                                      float((x * MD_3c96a80 - y * MD_3c96a78) + MD_3c96a50),
                                      asFloat(0x25f4f9bb)}};
        const std::array<float, 5> z{{1.f, float((x * MD_3c96b80 - y * MD_3c96b90) + MD_3c96b60),
                                      float((x * MD_3c96aa0 - y * MD_3c96ac8) + MD_3c96ab0),
                                      float((x * MD_3c96a70 - y * MD_3c96a78) + MD_3c96a60),
                                      asFloat(0x25f4f9bb)}};
        const float fs = w[0], f2 = fs * fs, f4 = f2 * f2, f3 = f2 * fs;
        const float inv =
            1.f / ((((z[3] * 8.f * f3 + z[4] * 16.f * f4) + z[2] * 4.f * f2) + (z[1] + z[1]) * fs) + z[0]);
        const float c3 = c[3] * 16.f * f3, c1 = c[1] * 4.f * fs, z3 = z[3] * 16.f * f3, z1 = z[1] * 4.f * fs;
        w[61] =
            ((((c[3] * 8.f * f3 + c[4] * 16.f * f4) + c[2] * 4.f * f2) + (c[1] + c[1]) * fs) + c[0]) * inv;
        w[62] = (((c[4] * -64.f * f4 - c3) + c1) + c[0] * 4.f) * inv;
        w[63] = ((c[4] * 96.f * f4 - c[2] * 8.f * f2) + c[0] * 6.f) * inv;
        w[64] = (((c3 - c[4] * 64.f * f4) - c1) + c[0] * 4.f) * inv;
        w[65] = ((((f2 * 4.f * c[2] + c[0]) - f3 * 8.f * c[3]) + f4 * 16.f * c[4]) - (fs + fs) * c[1]) * inv;
        w[66] = -((((z[4] * -64.f * f4 - z3) + z1) + z[0] * 4.f) * inv);
        w[67] = -(((z[4] * 96.f * f4 - z[2] * 8.f * f2) + z[0] * 6.f) * inv);
        w[68] = -((((z3 - z[4] * 64.f * f4) - z1) + z[0] * 4.f) * inv);
        w[69] =
            -(((((f2 * 4.f * z[2] + z[0]) - f3 * 8.f * z[3]) + f4 * 16.f * z[4]) - (fs + fs) * z[1]) * inv);
    }
    void preC() {
        const float pi = asFloat(0x40490fdb), fs = w[0], prewarped = (fs / pi) * std::tan((pi * 25.f) / fs),
                    gainDB = float((1. - double(w[1])) * 24.), attenuation = std::pow(10.f, -gainDB / 20.f),
                    omega = ((pi * 2.f) * prewarped) / fs;
        const float a = float((1. - double(std::sin(omega))) / double(std::cos(omega))),
                    g = std::pow(10.f, gainDB / 20.f), ga = g * a;
        w[28] = float(((double(g) + 1.) - double(ga) + double(a)) * .5) * attenuation;
        w[29] = float(((double(g) - 1.) - double(ga) - double(a)) * .5) * attenuation;
        w[30] = (a * -2.f) * .5f;
    }
    static std::array<float, 4> invert(std::array<float, 4> a) {
        std::array<unsigned, 2> ip{}, rows{}, cols{};
        for (unsigned it = 0; it < 2; ++it) {
            float big = 0.f;
            unsigned row = 0, col = 0;
            for (unsigned i = 0; i < 2; ++i)
                if (ip[i] != 1)
                    for (unsigned j = 0; j < 2; ++j)
                        if (ip[j] == 0 && big <= std::abs(a[i * 2 + j])) {
                            big = std::abs(a[i * 2 + j]);
                            row = i;
                            col = j;
                        }
            ++ip[col];
            for (unsigned j = 0; j < 2; ++j)
                std::swap(a[row * 2 + j], a[col * 2 + j]);
            rows[it] = row;
            cols[it] = col;
            const float inv = 1.f / a[col * 2 + col];
            a[col * 2 + col] = 1.f;
            for (unsigned j = 0; j < 2; ++j)
                a[col * 2 + j] *= inv;
            for (unsigned i = 0; i < 2; ++i)
                if (i != col) {
                    const float factor = a[i * 2 + col];
                    a[i * 2 + col] = 0.f;
                    for (unsigned j = 0; j < 2; ++j)
                        a[i * 2 + j] -= factor * a[col * 2 + j];
                }
        }
        for (int it = 1; it >= 0; --it)
            if (rows[it] != cols[it])
                for (unsigned i = 0; i < 2; ++i)
                    std::swap(a[i * 2 + rows[it]], a[i * 2 + cols[it]]);
        return a;
    }
    void designClamp() {
        const float s = std::pow(w[1], asFloat(0x40549a78)), r = (1.f - s) * 250000.f + 47000.f,
                    t = asFloat(0x51736914) - s * asFloat(0x514ce416);
        const std::array<float, 4> a{{-21276596.f / r, 0.f, asFloat(0xda9c51c4) / t,
                                      (297000.f - s * 250000.f) * (asFloat(0xd1ba43b7) / t)}};
        const std::array<float, 2> b{{21276596.f / r, asFloat(0x5a9c51c4) / t}},
            g{{0.f, asFloat(0xd1ba43b7)}};
        const float fs = w[5] ? w[0] * 4.f : w[0], k = fs + fs;
        const auto z = invert({{k - a[0], 0.f - a[1], 0.f - a[2], k - a[3]}});
        for (unsigned i = 0; i < 2; ++i) {
            w[118 + i] = (g[0] * z[i * 2] + 0.f) + z[i * 2 + 1] * g[1];
            w[124 + i] = (z[i * 2] * b[0] + 0.f) + z[i * 2 + 1] * b[1];
            for (unsigned j = 0; j < 2; ++j)
                w[120 + i * 2 + j] = ((k * float(j == 0) + a[j]) * z[i * 2] + 0.f) +
                                     (k * float(j == 1) + a[2 + j]) * z[i * 2 + 1];
        }
        w[126] = 0.f;
        w[127] = 1.f;
        w[128] = 0.f;
        w[129] = ((w[119] * w[127] + w[126] * w[118]) + 0.f) + w[128];
        for (unsigned i = 0; i < 201; ++i) {
            const float x = asFloat(metalFixedDiodeIV[i * 2]), y = asFloat(metalFixedDiodeIV[i * 2 + 1]);
            inverse.points[i] = {x - w[129] * y, y};
        }
        inverse.build();
        for (unsigned i = 114; i < 118; ++i)
            w[i] = 0.f;
    }
    void designBias() {
        const unsigned q = unsigned(w[5]);
        std::memcpy(w.data() + 136, bank->biasCoefficients[q].data(), 48);
        std::memcpy(biasInverse.points.data(), bank->biasPoints[q].data(), 804 * 4);
        std::memcpy(biasInverse.segments.data(), bank->biasSegments[q].data(), 1600 * 4);
        biasInverse.slopeLeft = asDouble(bank->biasMetadata[q].data() + 8);
        biasInverse.slopeRight = asDouble(bank->biasMetadata[q].data() + 10);
        for (unsigned i = 130; i < 136; ++i)
            w[i] = 0.f;
    }
    float bq(unsigned p, float x) {
        const float y = ((w[p + 5] * w[p] + x * w[p + 4]) + w[p + 6] * w[p + 1]) - w[p + 7] * w[p + 2],
                    z = y - w[p + 8] * w[p + 3];
        w[p + 1] = w[p];
        w[p] = x;
        w[p + 3] = w[p + 2];
        w[p + 2] = z;
        return z;
    }
    float first(float x) {
        const float y = (w[29] * w[26] + x * w[28]) - w[30] * w[27];
        w[26] = x;
        w[27] = y;
        return y;
    }
    float fourth(float x) {
        const unsigned phase = unsigned(w[56]), next = unsigned(w[57 + phase]);
        const float y =
            (((((((w[40 + phase] * w[62] + x * w[61]) + w[41 + phase] * w[63]) + w[42 + phase] * w[64]) +
                w[43 + phase] * w[65]) +
               w[48 + phase] * w[66]) +
              w[49 + phase] * w[67]) +
             w[50 + phase] * w[68]) +
            w[51 + phase] * w[69];
        w[56] = float(next);
        w[40 + next] = w[44 + next] = x;
        w[48 + next] = w[52 + next] = y;
        return y;
    }
    float ap(unsigned p, float x) {
        const float y = (x - w[p + 3]) * w[p + 4] + w[p + 1];
        w[p + 1] = w[p];
        w[p] = x;
        w[p + 3] = w[p + 2];
        w[p + 2] = y;
        return y;
    }
    void halfband(unsigned p, const float* in, float* out, unsigned n) {
        float last = w[p + 10];
        for (unsigned i = 0; i < n; ++i) {
            const float a = ap(p, in[i]), b = ap(p + 5, in[i]);
            out[i] = (a + last) * .5f;
            last = b;
        }
        w[p + 10] = last;
    }
    float nonlinear(float x) {
        const float sum = w[116] + x;
        std::array<float, 2> h;
        for (unsigned i = 0; i < 2; ++i)
            h[i] =
                (((sum * w[124 + i] + 0.f) + ((w[121 + i * 2] * w[115]) + (w[114] * w[120 + i * 2] + 0.f))) +
                 (w[118 + i] * w[117] + 0.f));
        const float v = ((w[128] * x + 0.f) + (h[0] * w[126] + 0.f)) + h[1] * w[127],
                    current = inverse.inverse(v);
        for (unsigned i = 0; i < 2; ++i)
            w[114 + i] = (current * w[118 + i] + 0.f) + h[i];
        w[116] = x;
        w[117] = current;
        const float a = (((x * 1.f + 0.f) + (w[114] * 0.f + 0.f)) + w[115] * 1.f) + (current * 0.f + 0.f);
        const double input = a,
                     h2 =
                         (((d(132) + input) * d(136) + 0.) + (d(138) * d(130) + 0.)) + (d(140) * d(134) + 0.),
                     v2 = (d(142) * input + 0.) + h2 * d(144) + 0., current2 = biasInverse.evaluate(v2),
                     state2 = h2 + current2 * d(140) + 0.;
        d(130, state2);
        d(132, input);
        d(134, current2);
        const float output = float(((input * 1. + 0.) + state2 * -1. + 0.) + current2 * 0. + 0.);
        return clip.direct(output);
    }
    void clipBlock(const float* in, float* out, unsigned n) {
        std::array<float, 256> a{}, b{}, c{};
        if (w[5]) {
            for (unsigned i = 0; i < n; ++i) {
                b[i * 2] = in[i] + in[i];
                b[i * 2 + 1] = 0.f;
            }
            halfband(70, b.data(), a.data(), n * 2);
            for (unsigned i = 0; i < n * 2; ++i) {
                b[i * 2] = a[i] + a[i];
                b[i * 2 + 1] = 0.f;
            }
            halfband(81, b.data(), a.data(), n * 4);
            for (unsigned i = 0; i < n * 4; ++i)
                a[i] = nonlinear(a[i]);
            halfband(92, a.data(), b.data(), n * 4);
            for (unsigned i = 0; i < n * 2; ++i)
                c[i] = b[i * 2];
            halfband(103, c.data(), b.data(), n * 2);
            for (unsigned i = 0; i < n; ++i)
                out[i] = b[i * 2];
        } else
            for (unsigned i = 0; i < n; ++i)
                out[i] = nonlinear(in[i]);
    }
    void resetHalfBands() {
        for (unsigned p = 70; p < 114; p += 11)
            for (unsigned i : {0u, 1u, 2u, 3u, 5u, 6u, 7u, 8u, 10u})
                w[p + i] = 0.f;
    }

public:
    std::array<float, 148> w{};
    float f(unsigned i) const { return w[i]; }
    void prepare(float rate, unsigned = 1024) {
        bank = nullptr;
        for (const auto& b : metalDistortion2Banks)
            if (float(b.rate) == rate) {
                bank = &b;
                break;
            }
        if (!bank)
            throw std::invalid_argument("MetalDistortion2 qualified rate");
        std::memcpy(w.data(), bank->initial.data(), 148 * 4);
        for (unsigned i = 56; i <= 60; ++i)
            w[i] = float(bank->initial[i]);
        w[5] = float(bank->initial[5]);
        std::memcpy(clip.points.data(), bank->clipPoints.data(), 402 * 4);
        std::memcpy(clip.segments.data(), bank->clipSegments.data(), 1200 * 4);
        const auto& m = bank->clipMetadata;
        clip.minimum = asFloat(m[0]);
        clip.maximum = asFloat(m[1]);
        clip.leftY = asFloat(m[2]);
        clip.rightY = asFloat(m[3]);
        clip.leftSlope = asFloat(m[4]);
        clip.rightSlope = asFloat(m[5]);
        clip.base = asFloat(m[6]);
        clip.scale = asFloat(m[7]);
        designClamp();
        designBias();
    }
    void set(unsigned i, float v) {
        if (!std::isfinite(v) || i > 6 || (i < 4 && (v < 0 || v > 1)) || (i == 4 && v != 0 && v != 1) ||
            (i > 4 && (v < -100 || v > 100)))
            throw std::invalid_argument("MetalDistortion2 raw control");
        if (i == 4) {
            const bool start = v && !w[5];
            w[5] = v;
            if (start)
                resetHalfBands();
            designClamp();
            designBias();
            return;
        }
        w[i + 1] = v;
        if (i == 0) {
            preC();
            designClamp();
        } else if (i == 2)
            low();
        else if (i == 3)
            high();
    }
    void process(const float* in, float* out, unsigned n) {
        if (!n || n > 64)
            throw std::invalid_argument("MetalDistortion2 packet");
        std::array<float, 64> a{}, b{};
        const float pre = std::pow(10.f, w[6] / 20.f), post = std::pow(10.f, w[7] / 20.f);
        for (unsigned i = 0; i < n; ++i)
            a[i] = first(bq(17, bq(8, in[i] * pre)));
        clipBlock(a.data(), b.data(), n);
        for (unsigned i = 0; i < n; ++i)
            out[i] = (fourth(bq(31, b[i])) * w[2]) * post;
    }
    void reset() {
        resetHalfBands();
        for (unsigned p : {8u, 17u, 31u})
            std::fill_n(w.begin() + p, 4, 0.f);
        w[26] = w[27] = 0.f;
        std::fill_n(w.begin() + 40, 16, 0.f);
        w[56] = float(bank->initial[56]);
        std::fill_n(w.begin() + 114, 4, 0.f);
        std::fill_n(w.begin() + 130, 6, 0.f);
    }
};
} // namespace reyfx
