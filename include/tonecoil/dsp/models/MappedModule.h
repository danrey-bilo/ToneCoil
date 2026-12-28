#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>
#include <type_traits>
namespace reyfx {
template <class T, class = void> struct ReplayMappedPreparation : std::false_type {};
template <class T>
struct ReplayMappedPreparation<T, std::void_t<decltype(T::replayPreparation)>>
    : std::integral_constant<bool, T::replayPreparation> {};
template <class T, class = void> struct InitializeMappedFactory : std::false_type {};
template <class T>
struct InitializeMappedFactory<T, std::void_t<decltype(T::factoryInitialization)>>
    : std::integral_constant<bool, T::factoryInitialization> {};
template <class T, class = void> struct ChecksummedMappedState : std::false_type {};
template <class T>
struct ChecksummedMappedState<T, std::void_t<decltype(T::checksummedState)>>
    : std::integral_constant<bool, T::checksummedState> {};
inline uint64_t mappedStateChecksum(const unsigned char* p, unsigned n) {
    uint64_t h = 14695981039346656037ull;
    for (unsigned i = 0; i < n; ++i)
        h = (h ^ p[i]) * 1099511628211ull;
    return h;
}
// Shared physical controls over the processor's declared state objects.
template <class T> class MappedModule {
  public:
    inline static constexpr auto names = T::names;
    std::array<float, T::count> controls = T::defaults;
    typename T::Raw raw;
    unsigned phase = 0, prepared = 0;
    static constexpr unsigned stateChannels = std::tuple_size<decltype(raw.channels)>::value;
    static float mapped(unsigned i, float v) { return T::mapped(i, v); }
    void update() {
        OriginalHostFloatScope fp;
        T::update(raw, controls);
    }
    void set(unsigned i, float v) {
        if (i >= T::count || !std::isfinite(v) || v < T::low[i] || v > T::high[i] ||
            (T::discrete[i] && v != std::floor(v)))
            throw std::invalid_argument("Module control");
        controls[i] = v;
        if (prepared)
            update();
    }
    void prepare(float r, unsigned = 64) {
        raw.prepare(r);
        if constexpr (InitializeMappedFactory<T>::value)
            T::initializeFactory(raw);
        prepared = 1;
        if constexpr (ReplayMappedPreparation<T>::value) {
            const auto requested = controls;
            controls = T::defaults;
            update();
            reset();
            for (unsigned i = 0; i < T::count; ++i)
                set(i, requested[i]);
        } else if constexpr (requires { T::initializeControls(raw, controls); }) {
            // Some circuits calibrate coupled controls in an explicit order on startup.
            T::initializeControls(raw, controls);
        } else
            update();
        reset();
    }
    void reset() {
        if (prepared)
            raw.reset();
        phase = 0;
    }
    void process(float* a, unsigned n) {
        OriginalHostFloatScope fp;
        unsigned start = 0, packet = 0;
        while (start < n) {
            const unsigned k = std::min({n - start, 64u - phase, 64u - packet});
            if (!controls[T::bypass])
                raw.process(a + start * 2, k);
            phase = (phase + k) % 64;
            packet = (packet + k) % 64;
            start += k;
        }
    }
    std::array<float, 2> warm(double s, unsigned b = 256) {
        auto n = uint64_t(std::llround(s * T::rate(raw)));
        std::array<float, 2> last{};
        std::vector<float> a(b * 2);
        while (n) {
            const unsigned k = unsigned(std::min<uint64_t>(n, b));
            std::fill(a.begin(), a.end(), 0.f);
            process(a.data(), k);
            last = {a[(k - 1) * 2], a[(k - 1) * 2 + 1]};
            n -= k;
        }
        return last;
    }
    std::array<float, 2> warmNative(double s, unsigned b = 256, bool parallel = false) {
        const float r = T::rate(raw);
        const unsigned ix = r == 44100   ? 0u
                            : r == 48000 ? (parallel ? 4u : 1u)
                            : r == 96000 ? (parallel ? 3u : 2u)
                                         : 5u;
        if (ix >= 5)
            throw std::invalid_argument("Native clock44.1/48/96k");
        auto n = (uint64_t(std::llround(s * r)) + 7u) & ~uint64_t(7u);
        if (n < T::skipped[ix] + T::resetAt[ix])
            throw std::invalid_argument("Native warmup too short");
        n -= T::skipped[ix];
        phase = 0;
        std::vector<float> a(b * 2);
        std::array<float, 2> last{};
        uint64_t done = 0;
        while (done < n) {
            unsigned k = unsigned(std::min<uint64_t>(n - done, b));
            if (done < T::resetAt[ix])
                k = std::min(k, unsigned(T::resetAt[ix] - done));
            std::fill(a.begin(), a.end(), 0.f);
            process(a.data(), k);
            last = {a[(k - 1) * 2], a[(k - 1) * 2 + 1]};
            done += k;
            if (done == T::resetAt[ix])
                raw.reset();
        }
        return last;
    }
    std::vector<unsigned char> save() const {
        constexpr unsigned h = 12 + T::count * 4;
        const unsigned words = unsigned(raw.channels[0].snapshot().size());
        std::vector<unsigned char> b(h + words * 4 * stateChannels);
        std::memcpy(b.data(), T::tag, 4);
        std::memcpy(b.data() + 4, controls.data(), T::count * 4);
        std::memcpy(b.data() + h - 8, &phase, 4);
        std::memcpy(b.data() + h - 4, &prepared, 4);
        for (unsigned c = 0; c < stateChannels; ++c) {
            const auto& channel = [&]() -> const auto& {
                if constexpr (requires { raw.stateChannel(c); })
                    return raw.stateChannel(c);
                else
                    return raw.channels[c];
            }();
            const auto s = channel.snapshot();
            if (s.size() != words)
                throw std::runtime_error("Processor state sizes");
            std::memcpy(b.data() + h + c * words * 4, s.data(), words * 4);
        }
        if constexpr (ChecksummedMappedState<T>::value) {
            const unsigned n = unsigned(b.size());
            const auto checksum = mappedStateChecksum(b.data(), n);
            b.resize(n + 8);
            std::memcpy(b.data() + n, &checksum, 8);
        }
        return b;
    }
    void restore(const unsigned char* b, unsigned n) {
        if constexpr (ChecksummedMappedState<T>::value) {
            if (n < 8)
                throw std::invalid_argument("Truncated state checksum");
            uint64_t expected;
            std::memcpy(&expected, b + n - 8, 8);
            n -= 8;
            if (mappedStateChecksum(b, n) != expected)
                throw std::invalid_argument("State checksum");
        }
        constexpr unsigned h = 12 + T::count * 4, bytes = 4 * stateChannels;
        if (n < h + bytes || (n - h) % bytes || std::memcmp(b, T::tag, 4))
            throw std::invalid_argument("Module state header");
        MappedModule q;
        std::array<float, T::count> v;
        std::memcpy(v.data(), b + 4, T::count * 4);
        for (unsigned i = 0; i < T::count; ++i)
            q.set(i, v[i]);
        std::memcpy(&q.phase, b + h - 8, 4);
        std::memcpy(&q.prepared, b + h - 4, 4);
        if (q.phase >= 64 || q.prepared != 1)
            throw std::invalid_argument("Module state clock");
        const unsigned words = (n - h) / bytes;
        std::array<std::vector<uint32_t>, stateChannels> before;
        for (unsigned c = 0; c < stateChannels; ++c) {
            std::vector<uint32_t> s(words);
            std::memcpy(s.data(), b + h + c * words * 4, words * 4);
            q.raw.channels[c].restore(s);
            if (q.raw.channels[0].w[T::rateWord] != q.raw.channels[c].w[T::rateWord])
                throw std::invalid_argument("Module stereo rate");
            before[c] = q.raw.channels[c].snapshot();
        }
        q.update();
        for (unsigned c = 0; c < stateChannels; ++c)
            if (q.raw.channels[c].snapshot() != before[c])
                throw std::invalid_argument("Module state targets");
        *this = std::move(q);
    }
};
} // namespace reyfx
