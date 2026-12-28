#pragma once

#include "AmpSimd.h"

inline __m128 _mm_cvtsi32_ss(__m128 a, int32_t n) { a[0] = static_cast<float>(n); return a; }
inline __m128d _mm_cvtepi32_pd(__m128i a) { return {double(a[0]), double(a[1])}; }
inline __m128 _mm_movelh_ps(__m128 a, __m128 b) { return {a[0], a[1], b[0], b[1]}; }
inline __m128 _mm_unpackhi_ps(__m128 a, __m128 b) { return {a[2], b[2], a[3], b[3]}; }
inline int32_t _mm_cvttsd_si32(__m128d a) {
    return a[0] > -2147483649.0 && a[0] < 2147483648.0 ? static_cast<int32_t>(a[0]) : INT32_MIN;
}
