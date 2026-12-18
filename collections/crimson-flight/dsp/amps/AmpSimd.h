#pragma once
#include "amp/SseWasm.h"

inline __m128d _mm_min_sd(__m128d a, __m128d b) { a[0] = a[0] < b[0] ? a[0] : b[0]; return a; }
inline __m128 _mm_sub_ps(__m128 a, __m128 b) { return a - b; }
inline __m128 _mm_sqrt_ss(__m128 a) { a[0] = __builtin_sqrtf(a[0]); return a; }
inline __m128 _mm_max_ss(__m128 a, __m128 b) { a[0] = a[0] > b[0] ? a[0] : b[0]; return a; }
