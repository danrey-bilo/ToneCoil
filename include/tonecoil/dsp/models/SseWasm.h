#pragma once

#include <bit>
#include <cstdint>
#include <cstring>
#include <limits>

// Preserve SSE lane order in WASM.
using __m128 = float __attribute__((vector_size(16)));
using __m128d = double __attribute__((vector_size(16)));
using __m128i = int32_t __attribute__((vector_size(16)));
using I64x2 = int64_t __attribute__((vector_size(16)));

inline __m128 _mm_castpd_ps(__m128d a) { return std::bit_cast<__m128>(a); }
inline __m128d _mm_castps_pd(__m128 a) { return std::bit_cast<__m128d>(a); }
inline __m128i _mm_castps_si128(__m128 a) { return std::bit_cast<__m128i>(a); }
inline __m128 _mm_castsi128_ps(__m128i a) { return std::bit_cast<__m128>(a); }
inline __m128i _mm_loadu_si128(const __m128i* address) {
    __m128i value;
    std::memcpy(&value, address, sizeof(value));
    return value;
}
inline void _mm_storeu_si128(__m128i* address, __m128i value) { std::memcpy(address, &value, sizeof(value)); }
inline __m128i _mm_cvtsi32_si128(int32_t value) { return {value, 0, 0, 0}; }
inline __m128i _mm_cvtsi64_si128(int64_t value) { return std::bit_cast<__m128i>(I64x2{value, 0}); }
inline int32_t _mm_cvtsi128_si32(__m128i value) { return value[0]; }
inline int64_t _mm_cvtsi128_si64(__m128i value) { return std::bit_cast<I64x2>(value)[0]; }
inline __m128i _mm_set_epi32(int32_t a, int32_t b, int32_t c, int32_t d) { return {d, c, b, a}; }
inline __m128 _mm_set_ss(float value) { return {value, 0, 0, 0}; }
inline __m128d _mm_set_sd(double value) { return {value, 0}; }
inline float _mm_cvtss_f32(__m128 a) { return a[0]; }
inline double _mm_cvtsd_f64(__m128d a) { return a[0]; }
inline __m128 _mm_cvtepi32_ps(__m128i a) { return __builtin_convertvector(a, __m128); }
inline __m128 _mm_cvtpd_ps(__m128d a) { return {float(a[0]), float(a[1]), 0, 0}; }
inline __m128d _mm_cvtps_pd(__m128 a) { return {double(a[0]), double(a[1])}; }
inline __m128d _mm_cvtss_sd(__m128d a, __m128 b) { a[0] = b[0]; return a; }
inline __m128 _mm_cvtsd_ss(__m128 a, __m128d b) { a[0] = float(b[0]); return a; }
inline int32_t _mm_cvttss_si32(__m128 a) {
    return a[0] >= -2147483648.0f && a[0] < 2147483648.0f ? int32_t(a[0]) : std::numeric_limits<int32_t>::min();
}

inline __m128 _mm_add_ps(__m128 a, __m128 b) { return a + b; }
inline __m128 _mm_mul_ps(__m128 a, __m128 b) { return a * b; }
inline __m128d _mm_add_pd(__m128d a, __m128d b) { return a + b; }
inline __m128d _mm_mul_pd(__m128d a, __m128d b) { return a * b; }
inline __m128d _mm_sub_pd(__m128d a, __m128d b) { return a - b; }
inline __m128 _mm_add_ss(__m128 a, __m128 b) { a[0] += b[0]; return a; }
inline __m128 _mm_sub_ss(__m128 a, __m128 b) { a[0] -= b[0]; return a; }
inline __m128 _mm_mul_ss(__m128 a, __m128 b) { a[0] *= b[0]; return a; }
inline __m128 _mm_div_ss(__m128 a, __m128 b) { a[0] /= b[0]; return a; }
inline __m128d _mm_add_sd(__m128d a, __m128d b) { a[0] += b[0]; return a; }
inline __m128d _mm_sub_sd(__m128d a, __m128d b) { a[0] -= b[0]; return a; }
inline __m128d _mm_mul_sd(__m128d a, __m128d b) { a[0] *= b[0]; return a; }
inline __m128d _mm_div_sd(__m128d a, __m128d b) { a[0] /= b[0]; return a; }
inline __m128d _mm_max_sd(__m128d a, __m128d b) { a[0] = a[0] > b[0] ? a[0] : b[0]; return a; }
inline __m128 _mm_move_ss(__m128 a, __m128 b) { a[0] = b[0]; return a; }
inline __m128d _mm_move_sd(__m128d a, __m128d b) { a[0] = b[0]; return a; }
inline __m128 _mm_cmple_ps(__m128 a, __m128 b) { return std::bit_cast<__m128>(a <= b); }
inline __m128 _mm_and_ps(__m128 a, __m128 b) { return _mm_castsi128_ps(_mm_castps_si128(a) & _mm_castps_si128(b)); }
inline __m128 _mm_andnot_ps(__m128 a, __m128 b) { return _mm_castsi128_ps(~_mm_castps_si128(a) & _mm_castps_si128(b)); }
inline __m128 _mm_or_ps(__m128 a, __m128 b) { return _mm_castsi128_ps(_mm_castps_si128(a) | _mm_castps_si128(b)); }
inline __m128 _mm_xor_ps(__m128 a, __m128 b) { return _mm_castsi128_ps(_mm_castps_si128(a) ^ _mm_castps_si128(b)); }
inline __m128 _mm_unpacklo_ps(__m128 a, __m128 b) { return __builtin_shufflevector(a, b, 0, 4, 1, 5); }
inline __m128d _mm_unpacklo_pd(__m128d a, __m128d b) { return __builtin_shufflevector(a, b, 0, 2); }
inline __m128d _mm_unpackhi_pd(__m128d a, __m128d b) { return __builtin_shufflevector(a, b, 1, 3); }

#define _MM_SHUFFLE(a, b, c, d) (((a) << 6) | ((b) << 4) | ((c) << 2) | (d))
#define _mm_shuffle_ps(a, b, mask) __builtin_shufflevector(a, b, \
    (mask) & 3, ((mask) >> 2) & 3, 4 + (((mask) >> 4) & 3), 4 + (((mask) >> 6) & 3))
#define _mm_shuffle_pd(a, b, mask) __builtin_shufflevector(a, b, (mask) & 1, 2 + (((mask) >> 1) & 1))

inline __m128 _mm_min_ss(__m128 a, __m128 b) { a[0] = a[0] < b[0] ? a[0] : b[0]; return a; }
