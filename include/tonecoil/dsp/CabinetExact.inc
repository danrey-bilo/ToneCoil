// Portable convolution for embedded cabinet profiles.
#include "CabinetExact.h"
#include "MklFftExact.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>
#if defined(__wasm_simd128__)
 #include <wasm_simd128.h>
#elif !defined(__wasm__)
 #include <filesystem>
 #include <fstream>
#endif

#if defined(_M_X64) || defined(__x86_64__) || defined(_M_IX86) || defined(__i386__)
 #include <emmintrin.h>
 #define RFX_CAB_X86 1
#endif
#if defined(__clang__)
 #pragma clang fp contract(off)
#endif

namespace reyfx
{

namespace
{
struct FtzScope
{
#if RFX_CAB_X86
    unsigned saved;
    FtzScope() : saved (_mm_getcsr()) { _mm_setcsr (saved | 0x8040u); }
    ~FtzScope() { _mm_setcsr (saved); }
#endif
};

// 64-byte aligned float storage (the translated FFT kernels were captured on aligned buffers)
struct AFloats
{
    float* p = nullptr; size_t n = 0; void* raw = nullptr;
    AFloats() = default;
    explicit AFloats (size_t count) { resize (count); }
    AFloats (const AFloats&) = delete;
    AFloats& operator= (const AFloats&) = delete;
    AFloats (AFloats&& o) noexcept : p (o.p), n (o.n), raw (o.raw) { o.p = nullptr; o.raw = nullptr; o.n = 0; }
    AFloats& operator= (AFloats&& o) noexcept { std::swap (p, o.p); std::swap (n, o.n); std::swap (raw, o.raw); return *this; }
    ~AFloats() { std::free (raw); }
    void resize (size_t count)
    {
        if (count > (SIZE_MAX - 128) / sizeof(float)) throw std::bad_alloc();
        auto* storage = std::malloc(count * sizeof(float) + 128);
        if (!storage) throw std::bad_alloc();
        std::free(raw);
        n = count;
        raw = storage;
        p = (float*) (((uintptr_t) raw + 63) & ~(uintptr_t) 63);
        std::memset (p, 0, count * sizeof (float) + 64);
    }
    float& operator[] (size_t i) { return p[i]; }
    void clear() { if (n) std::memset (p, 0, n * sizeof (float)); }
};

struct Reader
{
    const uint8_t* d; size_t n, o = 0; bool ok = true;
    uint32_t u32() { if (o + 4 > n) { ok = false; return 0; } uint32_t v; std::memcpy (&v, d + o, 4); o += 4; return v; }
    float f32() { uint32_t v = u32(); float f; std::memcpy (&f, &v, 4); return f; }
    std::vector<float> vec()
    {
        const uint32_t c = u32();
        if (c > 0x1000000u || o + (size_t) c * 4 > n) { ok = false; return {}; }
        std::vector<float> v (c); std::memcpy (v.data(), d + o, (size_t) c * 4); o += (size_t) c * 4; return v;
    }
    void copyFloats(float* dest, size_t capacity)
    {
        const auto count = u32();
        if (count > 0x1000000u || count > (n - o) / sizeof(float)) { ok = false; return; }
        std::memcpy(dest, d + o, std::min<size_t>(count, capacity) * sizeof(float));
        o += count * sizeof(float);
    }
    std::vector<uint32_t> uvec()
    {
        const uint32_t c = u32();
        if (c > 0x1000000u || o + (size_t) c * 4 > n) { ok = false; return {}; }
        std::vector<uint32_t> v (c); std::memcpy (v.data(), d + o, (size_t) c * 4); o += (size_t) c * 4; return v;
    }
};

constexpr unsigned kSpec = 258;   // 256-point CCS spectrum
constexpr unsigned kSpecStride = 272;   // native stride 0x440 bytes

// complex multiply-accumulate, native FUN_180db3f30 (count floats, pairs):
//   A[k] = (S[k]*X[k] - S[k+1]*X[k+1]) + A[k];  A[k+1] = (S[k]*X[k+1] + S[k+1]*X[k]) + A[k+1]
// The SSE path performs exactly these IEEE operations per element (a - b == a + (-b)).
inline void cmac (float* A, const float* S, const float* X, unsigned count)
{
    unsigned k = 0;
#if defined(__wasm_simd128__)
    const v128_t signs=wasm_i32x4_make(INT32_MIN,0,INT32_MIN,0);
    for (; k+4<=count;k+=4) {
        const auto src=wasm_v128_load(S+k), x=wasm_v128_load(X+k);
        const auto r=wasm_i32x4_shuffle(src,src,0,0,2,2);
        const auto i=wasm_i32x4_shuffle(src,src,1,1,3,3);
        const auto y=wasm_i32x4_shuffle(x,x,1,0,3,2);
        const auto product=wasm_f32x4_add(wasm_f32x4_mul(r,x),
            wasm_v128_xor(wasm_f32x4_mul(i,y),signs));
        wasm_v128_store(A+k,wasm_f32x4_add(product,wasm_v128_load(A+k)));
    }
#elif RFX_CAB_X86
    const __m128 neg = _mm_castsi128_ps (_mm_set_epi32 (0, (int) 0x80000000, 0, (int) 0x80000000));
    for (; k + 4 <= count; k += 4)
    {
        const __m128 s = _mm_loadu_ps (S + k), x = _mm_loadu_ps (X + k);
        const __m128 s0 = _mm_shuffle_ps (s, s, _MM_SHUFFLE (2, 2, 0, 0));
        const __m128 s1 = _mm_shuffle_ps (s, s, _MM_SHUFFLE (3, 3, 1, 1));
        const __m128 xs = _mm_shuffle_ps (x, x, _MM_SHUFFLE (2, 3, 0, 1));
        const __m128 t1 = _mm_mul_ps (s0, x);                          // s0*x0, s0*x1
        const __m128 t2 = _mm_xor_ps (_mm_mul_ps (s1, xs), neg);       // -(s1*x1), s1*x0
        _mm_storeu_ps (A + k, _mm_add_ps (_mm_add_ps (t1, t2), _mm_loadu_ps (A + k)));
    }
#endif
    for (; k < count; k += 2)
    {
        const float s0 = S[k], x0 = X[k], s1 = S[k + 1], x1 = X[k + 1], a1 = A[k + 1];
        A[k] = (s0 * x0 - s1 * x1) + A[k];
        A[k + 1] = s0 * x1 + s1 * x0 + a1;
    }
}

// forward FFT + the DLL's CCS fix-ups (FUN_180db3d20)
inline void forwardPacked (MklFftExact& f, float* x)
{
    const int n = f.size();
    f.forward (x);
    x[1] = x[n];
    if (x[n / 2 + 1] == 0.0f) x[n / 2 + 1] = -0.0f;
}
} // namespace

//==============================================================================
// Mic / room-feed convolver (native slot 0x1a70 bytes): 128-tap direct head in scatter form plus a
// uniformly partitioned 128-sample-block tail with 256-point MKL FFTs.
struct Fir
{
    struct Config { uint32_t frame; std::vector<float> head, spec; };
    MklFftExact* fft = nullptr;
    alignas (16) float head[128] {}, acc[256] {}, xin[128] {}, tail0[128] {}, tail1[128] {};   // acc: linearised ring, read at widx
    std::vector<float> spec;   // parts * kSpec
    AFloats facc;              // parts * kSpecStride
    AFloats X;
    uint32_t parts = 0, widx = 0, bidx = 0, cur = 0;
    std::vector<Config> timeline;
    uint32_t tidx = 0, counter = 0;

    bool setIr (const std::vector<float>& h, const std::vector<float>& s)
    {
        if (h.size() != 128 || s.empty() || s.size() % kSpec) return false;
        std::memcpy (head, h.data(), sizeof (head));
        spec = s;
        return true;
    }
    void clear()
    {
        std::memset (acc, 0, sizeof (acc)); std::memset (xin, 0, sizeof (xin));
        std::memset (tail0, 0, sizeof (tail0)); std::memset (tail1, 0, sizeof (tail1));
        facc.clear();
        widx = bidx = cur = 0;
    }

    // native FUN_180db3fc0
    void block()
    {
        float* x = X.p;
        std::memset (x, 0, 258 * sizeof (float));
        std::memcpy (x, xin, sizeof (xin));
        forwardPacked (*fft, x);
        for (uint32_t j = 0; j < parts; ++j)
        {
            float* A = facc.p + (size_t) ((cur + j) % parts) * kSpecStride;
            const float* P = spec.data() + (size_t) j * kSpec;
            A[0] = x[0] * P[0] + A[0];
            A[1] = P[1] * x[256] + A[1];
            cmac (A + 2, P + 2, x + 2, 256);
        }
        float* D = facc.p + (size_t) cur * kSpecStride;
        D[256] = D[1];
        fft->inverse (D);
        for (unsigned i = 0; i < 128; ++i)
        {
            tail0[i] = tail1[i] + D[i];
            tail1[i] = D[i + 128] + 0.0f;
        }
        std::memset (D, 0, 258 * sizeof (float));
        cur = (cur + 1) % parts;
    }

    // native FUN_180db8920 + FUN_180db8ad0
    float process (float x)
    {
        while (tidx < timeline.size() && timeline[tidx].frame <= counter)
        {
            std::memcpy (head, timeline[tidx].head.data(), sizeof (head));
            std::memcpy(spec.data(), timeline[tidx].spec.data(), spec.size() * sizeof(float));
            ++tidx;
        }
        ++counter;
        float* a = acc + widx;
        unsigned k = 0;
#if defined(__wasm_simd128__)
        const auto v=wasm_f32x4_splat(x);
        for (; k<128; k+=4) {
            const auto p=wasm_f32x4_mul(wasm_v128_load(head+k),v);
            wasm_v128_store(a+k,wasm_f32x4_add(p,wasm_v128_load(a+k)));
        }
#elif RFX_CAB_X86
        const __m128 xv = _mm_set1_ps (x);
        for (; k < 128; k += 4) _mm_storeu_ps (a + k, _mm_add_ps (_mm_mul_ps (_mm_load_ps (head + k), xv), _mm_loadu_ps (a + k)));
#endif
        for (; k < 128; ++k) a[k] = head[k] * x + a[k];
        const float y1 = a[0];
        const float y2 = tail0[bidx];
        a[0] = 0.0f;
        if (++widx == 128u)
        {
            std::memcpy (acc, acc + 128, 128 * sizeof (float));
            std::memset (acc + 128, 0, 128 * sizeof (float));
            widx = 0;
        }
        xin[bidx] = x;
        if (bidx++ == 127u) { block(); bidx = 0; }
        return y2 + y1;
    }
};

//==============================================================================
// Room: non-uniformly partitioned convolution driven in 64-sample frames (native FUN_180db69c0,
// FUN_180db31c0, FUN_180db90b0 ...). Every level keeps the native mutable header words.
struct Level
{
    uint32_t type = 0, N = 0;
    std::vector<uint32_t> hdr;
    std::vector<uint32_t> idx;
    std::vector<AFloats> spec, acc;
    AFloats in, X;
    MklFftExact* fft = nullptr;
};

struct Room
{
    bool built = false;
    uint32_t w[44] {};           // native room words 0..0xb0 (ring position 28, frame 30, fill 40, available 41)
    std::vector<float> ring;
    std::vector<float> inbuf, outbuf;
    std::vector<Level> levels;

    void ringAdd (uint32_t pos, const float* y, uint32_t count)   // FUN_180db2df0
    {
        const size_t len = ring.size();
        size_t p = pos % len;
        for (uint32_t i = 0; i < count; ++i) { ring[p] = ring[p] + y[i]; if (++p == len) p = 0; }
    }
    void ringRead (float* out, uint32_t count)                     // FUN_180db6bb0
    {
        const size_t len = ring.size();
        size_t p = w[28] % len;
        for (uint32_t i = 0; i < count; ++i) { out[i] = ring[p]; ring[p] = 0.0f; if (++p == len) p = 0; }
        w[28] = (uint32_t) ((w[28] + (uint64_t) count) % len);
    }

    template<bool Prime = false>
    void uniform (Level& L, const float* in)                       // FUN_180db90b0
    {
        uint32_t* h = L.hdr.data();
        const uint32_t B = h[2], P = h[19], N = L.N;
        if (!Prime && B) std::memcpy (L.in.p + (size_t) B * h[42], in, (size_t) B * 4);
        const size_t len = ring.size();
        switch (h[44])
        {
            case 0:
            {
                for (uint32_t u = 0; u < P; ++u)
                {
                    L.idx[u] = (h[36] + u) % P;
                    float* A = L.acc[L.idx[u]].p;
                    const float* S = L.spec[u].p;
                    A[0] = L.X[0] * S[0] + A[0];
                    A[1] = L.X[1] * S[1] + A[1];
                }
                if (!Prime) cmac (L.acc[L.idx[0]].p + 2, L.spec[0].p + 2, L.X.p + 2, N - 2);
                h[30] = 2; h[29] = 1;
                if (!Prime && h[20] == 1 && P > 1)
                    for (uint32_t u = 1; u < P; ++u) cmac (L.acc[L.idx[u]].p + 2, L.spec[u].p + 2, L.X.p + 2, N - 2);
                h[42] += 1; h[44] = 1;
                break;
            }
            case 1:
            {
                float* A = L.acc[h[36]].p;
                A[N] = A[1];
                if (!Prime) L.fft->inverse (A);
                if (!Prime) ringAdd (h[43], A, N);
                std::memset (A, 0, (size_t) N * 4);
                h[42] += 1; h[44] = 4;
                break;
            }
            case 3:
            {
                std::memcpy (L.X.p, L.in.p, L.in.n * 4);
                std::memset (L.X.p + h[18], 0, (size_t) (N - h[18]) * 4);
                if (!Prime) forwardPacked (*L.fft, L.X.p);
                h[42] = 0;
                h[36] = (h[36] + 1) % P;
                h[43] = (uint32_t) ((h[43] + (uint64_t) h[18]) % len);
                h[44] = 0;
                break;
            }
            case 4:
            {
                if (h[28] != 0)
                {
                    uint32_t done = 0;
                    do
                    {
                        const uint32_t off = h[30];
                        const uint32_t cnt = std::min (h[28] - done, N - off);
                        if (!Prime) cmac (L.acc[L.idx[h[29]]].p + off, L.spec[h[29]].p + off, L.X.p + off, cnt);
                        h[30] += cnt;
                        if (h[30] == N)
                        {
                            h[29] += 1;
                            if (h[29] == P) { h[29] = 1; break; }
                            h[30] = 2;
                        }
                        done += cnt;
                    } while (done < h[28]);
                }
                h[42] += 1;
                if (h[42] == h[37]) h[44] = 3;
                break;
            }
            default: break;
        }
    }

    void direct (Level& L, const float* in)                        // head level of FUN_180db31c0
    {
        uint32_t* h = L.hdr.data();
        const uint32_t B = h[2], N = L.N;
        float* x = L.in.p;
        if (B) std::memcpy (x, in, (size_t) B * 4);
        std::memset (x + B, 0, (size_t) (N - B) * 4);
        forwardPacked (*L.fft, x);
        float* y = L.X.p;
        const float* s = L.spec[0].p;
        y[0] = x[0] * s[0];
        y[1] = x[1] * s[1];
        for (uint32_t k = 2; k < N; k += 2)
        {
            const float s1 = s[k + 1], x1 = x[k + 1], s0 = s[k], x0 = x[k];
            y[k] = s0 * x0 - s1 * x1;
            y[k + 1] = s0 * x1 + s1 * x0;
        }
        y[N] = y[1];
        L.fft->inverse (y);
        ringAdd (h[25], y, N);
        h[25] = (uint32_t) ((h[25] + (uint64_t) B) % ring.size());
    }

    // The zero path must use the live partition clock, including partial frames.
    bool priming = false;
    void advanceFrame()
    {
        for (Level& L : levels) {
            if (L.type == 0) uniform<true>(L, inbuf.data());
            else {
                auto* h = L.hdr.data();
                h[25] = static_cast<uint32_t>((h[25] + uint64_t(h[2])) % ring.size());
            }
        }
        w[28] = static_cast<uint32_t>((w[28] + uint64_t(w[30])) % ring.size());
    }

    void frame()                                                    // FUN_180db31c0
    {
        for (Level& L : levels) { if (L.type == 0) uniform (L, inbuf.data()); else direct (L, inbuf.data()); }
        ringRead (outbuf.data(), w[30]);
    }

    void process (const float* in, float* out, uint32_t n)          // FUN_180db69c0
    {
        const uint32_t F = w[30];
        uint32_t consumed = 0, produced = 0;
        if (n == 0) return;
        do
        {
            uint32_t c = std::min (n - consumed, F - w[40]);
            if (c) std::memcpy (inbuf.data() + w[40], in + consumed, (size_t) c * 4);
            w[40] += c; consumed += c;
            c = std::min (n - produced, w[41]);
            if (c) { std::memcpy (out + produced, outbuf.data() + F - w[41], (size_t) c * 4); w[41] -= c; produced += c; }
            if (w[40] == F)
            {
                if (priming) advanceFrame(); else frame();
                w[41] = F; w[40] = 0;
                c = std::min (n - produced, F);
                if (c) { std::memcpy (out + produced, outbuf.data(), (size_t) c * 4); w[41] -= c; produced += c; }
            }
        } while (consumed < n);
    }
};

//==============================================================================
struct CabinetExact::Cab
{
    uint32_t bypass = 0, mute = 0, kind = 0, flag12 = 0;
    float mix[18] {};
    uint32_t skip[5] {};
    uint64_t counter = 0;
    Fir fir[3];
    Room room[2];
    alignas (16) float c5[64], c6[64], c4[64], c2[64], r0[64], r1[64];

    float m (int off) const { return mix[(off - 0x70) / 4]; }
};

CabinetExact::CabinetExact() = default;
CabinetExact::~CabinetExact() = default;

unsigned CabinetExact::kind (unsigned bus) const { return bus < cabs.size() ? cabs[bus]->kind : 0; }

#if !defined(__wasm__)
bool CabinetExact::load (const std::string& path)
{
    err.clear();
    std::ifstream in (std::filesystem::u8path (path), std::ios::binary);
    if (! in) { err = "Cabinet export file"; return false; }
    asset.assign (std::istreambuf_iterator<char> (in), std::istreambuf_iterator<char>());
    reset();
    return err.empty();
}

void CabinetExact::reset()
{
    parse(asset);
}
#endif

bool CabinetExact::loadBytes (std::vector<uint8_t> profile)
{
    err.clear();
#if defined(__wasm__)
    // All runtime data is owned by the parsed lanes. Keep no second copy in WASM.
    parse(profile);
#else
    asset = std::move(profile);
    reset();
#endif
    return err.empty();
}

bool CabinetExact::loadParts(const std::vector<uint8_t>& header, const Expand& expand)
{
    err.clear();
    if (!expand) { err = "No cabinet response source"; return false; }
    parse(header, &expand);
    return err.empty();
}

void CabinetExact::parse(const std::vector<uint8_t>& bytes, const Expand* expand)
{
    cabs.clear();
    Reader r { bytes.data(), bytes.size() };
    if (r.u32() != 0x31424346u) { err = "Unsupported FCB1 format"; return; }
    const uint32_t version = r.u32();
    if (version - 1u > 3u) { err = "Cabinet export version"; return; }
    rate = r.u32();
    const auto buses = r.u32();
    if (rate - 44100u >= 0xcabdu || (buses != 1 && buses != kBuses)) { err = "Cabinet rate/count"; return; }
    if (version > 1) r.u32();   // total warm-up frames (informative)
    if (expand && (version != 4 || buses != 1)) { err = "Cabinet response format"; return; }
    std::vector<uint8_t> scratch;
    const auto next = [&](unsigned index) {
        if (!expand) return true;
        if (!r.ok || r.o != r.n) { err = "Invalid cabinet block size"; return false; }
        (*expand)(index, scratch);
        r = Reader{scratch.data(), scratch.size()};
        return true;
    };
    auto fftFor = [&] (int n) -> MklFftExact*
    {
        auto it = ffts.find (n);
        if (it != ffts.end()) return it->second.get();
        auto f = std::make_unique<MklFftExact>();
        if (! f->init (n)) return nullptr;
        return (ffts[n] = std::move (f)).get();
    };
    for (unsigned b = 0; b < buses; ++b)
    {
        auto c = std::make_unique<Cab>();
        c->bypass = r.u32(); c->mute = r.u32(); c->kind = r.u32(); c->flag12 = r.u32();
        for (auto& v : c->mix) v = r.f32();
        if (version > 1) for (auto& s : c->skip) s = r.u32();
        uint32_t phase[3] {};
        if (version > 2) for (auto& p : phase) p = r.u32();
        for (unsigned k = 0; k < 3; ++k)
        {
            if (!next(k)) return;
            Fir& f = c->fir[k];
            f.fft = fftFor (256);
            const std::vector<float> h0 = r.vec();
            const std::vector<float> s0 = r.vec();
            if (! f.setIr (h0, s0)) { err = "Cabinet FIR format"; return; }
            f.parts = (uint32_t) (f.spec.size() / kSpec);
            f.facc.resize ((size_t) f.parts * kSpecStride);
            f.X.resize (272);
            f.clear();
            if (version > 3)
            {
                const uint32_t nt = r.u32();
                if (nt > 10000) { err = "FIR configuration timeline length"; return; }
                for (uint32_t t = 0; t < nt; ++t)
                {
                    Fir::Config cfg;
                    cfg.frame = r.u32(); cfg.head = r.vec(); cfg.spec = r.vec();
                    if (cfg.head.size() != 128 || cfg.spec.empty() || cfg.spec.size() % kSpec) { err = "FIR timeline format"; return; }
                    // No vector growth when the audio callback switches IRs.
                    if (cfg.spec.size() != f.spec.size()) { err = "Dynamic FIR shape change"; return; }
                    f.timeline.push_back (std::move (cfg));
                }
                if (! f.timeline.empty())
                {
                    f.setIr (f.timeline[0].head, f.timeline[0].spec);
                    f.clear();
                }
            }
            if (phase[k] > 127) { err = "Convolution phase"; return; }
            f.bidx = phase[k];
            if (! f.fft) { err = "FFT 256"; return; }
        }
        // Room selection is part of the prepared profile. A new selection
        // rebuilds the graph, so zero room gain needs no hidden room history.
        for (unsigned side = 0; side < 2; ++side)
        {
            if (expand && c->m(0x9c) <= 0.0f) break;
            if (!next(3 + side)) return;
            auto& rm = c->room[side];
            const uint32_t rrate = r.u32(), agg = r.u32(); r.u32();   // tag
            const std::vector<uint32_t> algo = r.uvec();
            if (algo.size() != 44) { err = "Room format"; return; }
            const uint32_t nl = r.u32();
            if (nl > 10) { err = "Room levels"; return; }
            std::vector<Level> levels (nl);
            for (auto& L : levels)
            {
                L.type = r.u32();
                L.hdr = r.uvec();
                const uint32_t parts = r.u32();
                if (L.hdr.size() != (L.type ? 28u : 46u) || parts > 0x800) { err = "Room level format"; return; }
                L.N = L.hdr[3];
                if (!L.N || L.N > 0x1000000u) { err = "Room transform size"; return; }
                L.spec.reserve(parts);
                for (uint32_t j = 0; j < parts; ++j)
                {
                    auto& spectrum = L.spec.emplace_back(L.N + 2 + 14);
                    r.copyFloats(spectrum.p, L.N + 2);
                    if (!r.ok) { err = "Truncated room spectrum"; return; }
                }
            }
            if (! r.ok) { err = "Truncated cabinet export"; return; }
            if (rrate == 0) continue;   // no room processor (never called by the DLL)
            rm.built = true;
            std::memcpy (rm.w, algo.data(), sizeof (rm.w));
            rm.ring.assign (agg, 0.0f);
            rm.inbuf.assign (rm.w[30], 0.0f);
            rm.outbuf.assign (rm.w[30], 0.0f);
            for (auto& L : levels)
            {
                L.fft = fftFor ((int) L.N);
                if (! L.fft) { err = "Room FFT size"; return; }
                if (L.type == 0)
                {
                    const uint32_t P = L.hdr[19];
                    if (L.spec.size() < P) { err = "Room level parts"; return; }
                    L.idx.assign (P, 0);
                    L.acc.reserve(P);
                    for (uint32_t j = 0; j < P; ++j) L.acc.emplace_back (L.N + 2 + 14);
                    L.in.resize (L.hdr[18]);
                }
                else L.in.resize (L.N + 2 + 14);
                L.X.resize (L.N + 2 + 14);
            }
            rm.levels = std::move (levels);
        }
        if (!r.ok || (expand && r.o != r.n)) { err = "Invalid cabinet export size"; return; }
        cabs.push_back (std::move (c));
    }
}

void CabinetExact::primeSilence(uint32_t samples)
{
    auto& c = *cabs.at(0);
    if (!samples || c.mute || c.bypass || c.counter) return;
    const auto count = [&](unsigned i) { return samples > c.skip[i] ? samples - c.skip[i] : 0u; };
    const bool room = c.m(0x9c) > 0.0f;
    for (unsigned index = 0; index < (room ? 3u : 2u); ++index) {
        auto& f = c.fir[index];
        const auto n = count(index);
        while (f.tidx < f.timeline.size() && f.timeline[f.tidx].frame < n) {
            const auto& ir = f.timeline[f.tidx++];
            f.setIr(ir.head, ir.spec);
        }
        f.counter = n;
        f.widx = n % 128;
        f.cur = ((f.bidx + n) / 128) % f.parts;
        f.bidx = (f.bidx + n) % 128;
    }
    if (room) {
        float zero[kMaxBlock]{}, output[kMaxBlock]{};
        for (unsigned i=0; i<2; ++i) {
            auto& lane = c.room[i];
            if (!lane.built) continue;
            lane.priming = true;
            const auto len = count(i+3);
            for (unsigned j=0; j<len; j+=kMaxBlock)
                lane.process(zero, output, std::min(kMaxBlock,len-j));
            lane.priming = false;
        }
    }
    c.counter = samples;
}

void CabinetExact::clearHistory()
{
    for (auto& state : cabs) {
        for (auto& fir : state->fir) {
            const auto wi=fir.widx,bi=fir.bidx,ci=fir.cur;
            fir.clear();
            fir.widx=wi; fir.bidx=bi; fir.cur=ci;
        }
        for (auto& room:state->room) {
            std::fill(room.ring.begin(),room.ring.end(),0.f);
            std::fill(room.inbuf.begin(),room.inbuf.end(),0.f);
            std::fill(room.outbuf.begin(),room.outbuf.end(),0.f);
            for (auto& level:room.levels) {
                level.in.clear();
                level.X.clear();
                for (auto& bus:level.acc) bus.clear();
            }
        }
    }
}

int CabinetExact::run (unsigned bus, float* io, unsigned n, bool rotary, const float* wet)
{
    if (n > kMaxBlock || bus >= cabs.size()) return -1;
    Cab& c = *cabs[bus];
    if (c.mute) { std::memset (io, 0, (size_t) n * 2 * sizeof (float)); return 0; }
    if (c.bypass) return 0;
    if (c.kind != 0 && ! rotary) return -1;   // native throws "Rotary cabinet DSP adapter is pending"
    FtzScope ftz;
    // Both output lanes and the live room feed are written for every sample.
    // The unused room taps are observable only in the native diagnostic API.
   #if !defined(__wasm__)
    std::memset (c.c4, 0, sizeof (c.c4)); std::memset (c.c2, 0, sizeof (c.c2));
    std::memset (c.r0, 0, sizeof (c.r0)); std::memset (c.r1, 0, sizeof (c.r1));
   #endif
    const uint64_t cnt = c.counter;
    const float roomLevel = c.m (0x9c);
    if (! rotary)
    {
        // A connected mic can start at zero and be raised later without a graph rebuild.
        const bool activeA = connected[0];
        const bool activeB = connected[1];
        const float k0 = 0.0706000030040741f, k1 = 0.1412000060081482f;
        for (unsigned i = 0; i < n; ++i)
        {
            const float L = io[i * 2], R = io[i * 2 + 1];
            float m0 = (!activeA || i + cnt < c.skip[0]) ? 0.0f : c.fir[0].process (L);
            float m1 = (!activeB || i + cnt < c.skip[1]) ? 0.0f : c.fir[1].process (R);
            float gains[4] { c.m (0x88), c.m (0x8c), c.m (0x90), c.m (0x94) };
            if (microphoneTransform) microphoneTransform (microphoneContext, m0, m1, gains);
            const float a = m0 * k0, b = m1 * k0;
            c.c5[i] = gains[2] * b + gains[0] * a;
            c.c6[i] = gains[3] * b + gains[1] * a;
            if (0.0f < roomLevel)
            {
                const float f = (i + cnt < c.skip[2]) ? 0.0f : c.fir[2].process (R + L);
                c.c4[i] = f * k1;
            }
        }
    }
    else
        for (unsigned i = 0; i < n; ++i) { c.c4[i] = c.c5[i] = io[i * 2]; c.c2[i] = c.c6[i] = io[i * 2 + 1]; }
    if (wet)
        for (unsigned i = 0; i < n; ++i)
        {
            const float l = wet[i * 2] + c.c5[i], r = wet[i * 2 + 1] + c.c6[i];
            c.c5[i] = l; c.c6[i] = r; c.c4[i] = l; c.c2[i] = r;
        }
    if (roomLevel <= 0.0f)
    {
        if (c.flag12 != 0) { std::memset (c.c5, 0, sizeof (c.c5)); std::memset (c.c6, 0, sizeof (c.c6)); }
    }
    else
    {
        auto start = [&] (uint32_t skip) -> unsigned { return cnt < skip ? (unsigned) std::min<uint64_t> (skip - cnt, n) : 0u; };
        unsigned s0 = start (c.skip[3]);
        std::fill_n(c.r0, c.room[0].built ? s0 : n, 0.f);
        if (s0 < n && c.room[0].built) c.room[0].process (c.c4 + s0, c.r0 + s0, n - s0);
        unsigned s1 = start (c.skip[4]);
        const float* in1 = (rotary || wet) ? c.c2 : c.c4;
        std::fill_n(c.r1, c.room[1].built ? s1 : n, 0.f);
        if (s1 < n && c.room[1].built) c.room[1].process (in1 + s1, c.r1 + s1, n - s1);
        const float width = c.m (0x70), b0 = c.m (0xb0), a8 = c.m (0xa8), b4 = c.m (0xb4), ac = c.m (0xac);
        const float k = 0.10000000149011612f;
        const bool replace = c.flag12 != 0;
        if (width == 0.5f)
            for (unsigned i = 0; i < n; ++i)
            {
                const float r1k = c.r1[i] * k, r0k = c.r0[i] * k;   // operation order from the disassembly
                const float l = b0 * r1k + a8 * r0k;
                const float r = b4 * r1k + ac * r0k;
                if (! replace) { c.c5[i] = c.c5[i] + l; c.c6[i] = c.c6[i] + r; } else { c.c5[i] = l; c.c6[i] = r; }
            }
        else
            for (unsigned i = 0; i < n; ++i)
            {
                const float w = width <= 0.5f ? 1.0f - (width + width) : (0.5f - width) * 1.5f;
                const float r0k = c.r0[i] * k, r1k = c.r1[i] * k;
                const float f18 = r0k + w * r1k;
                const float f21 = r1k + r0k * w;
                const float l = b0 * f21 + a8 * f18;
                const float r = b4 * f21 + ac * f18;
                if (! replace) { c.c5[i] = c.c5[i] + l; c.c6[i] = c.c6[i] + r; } else { c.c5[i] = l; c.c6[i] = r; }
            }
    }
    for (unsigned i = 0; i < n; ++i) { io[i * 2] = c.c5[i]; io[i * 2 + 1] = c.c6[i]; }
    c.counter += n;
    return 0;
}

const float* CabinetExact::debugBuffer (unsigned bus, int which) const
{
    if (bus >= cabs.size()) return nullptr;
    const Cab& c = *cabs[bus];
    switch (which) { case 0: return c.r0; case 1: return c.r1; case 2: return c.c4; case 3: return c.c2; default: return nullptr; }
}

int CabinetExact::process (unsigned bus, float* io, unsigned n) { return run (bus, io, n, false, nullptr); }
int CabinetExact::processRotary (unsigned bus, float* io, unsigned n) { return run (bus, io, n, true, nullptr); }
int CabinetExact::processVibratone (unsigned bus, float* low, const float* wet, unsigned n) { return run (bus, low, n, false, wet); }

} // namespace reyfx
