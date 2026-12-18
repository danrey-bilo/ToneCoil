#pragma once
#include <array>
#include <cstddef>
#if defined(_M_X64) || defined(_M_IX86) || defined(__x86_64__) || defined(__i386__)
#include <immintrin.h>
#endif
#if defined(_MSC_VER)
#include <intrin.h>
#define EQ7_FP_BARRIER() _ReadWriteBarrier()
#elif defined(__GNUC__) || defined(__clang__)
#define EQ7_FP_BARRIER() __asm__ __volatile__("" ::: "memory")
#else
#define EQ7_FP_BARRIER() ((void)0)
#endif

namespace reyfx {
// The original full VST3 host context enables FTZ/DAZ. The bare model routine
// inherits its caller's MXCSR. Keep those two test scopes explicit.
struct OriginalHostFloatScope {
#if defined(_M_X64) || defined(_M_IX86) || defined(__x86_64__) || defined(__i386__)
    unsigned int saved;
    OriginalHostFloatScope() : saved(_mm_getcsr()) { _mm_setcsr(saved | 0x8040u); EQ7_FP_BARRIER(); }
    ~OriginalHostFloatScope() { EQ7_FP_BARRIER(); _mm_setcsr(saved); EQ7_FP_BARRIER(); }
#else
    OriginalHostFloatScope() = default;
#endif
};

}
