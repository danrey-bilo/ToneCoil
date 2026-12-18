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

// Read-only native Gate boundary capture proves six input-delay samples,
// then effect processing, then one output-delay sample. The isolated effect
// retains zero latency. The same minimal host routing is used for this EQ;
// see tests/host_context_boundary/Gate/report.json and GateParallel/report.json.
// No level fitting, correlation alignment, or reference audio is used here.
class MinimalMonoContext {
public:
    float process(float left, float right) {
        const float mono = (left + right) * 0.5f;
        const float result = delay_[position_];
        delay_[position_] = mono;
        position_ = (position_ + 1) % delay_.size();
        return result;
    }
private:
    std::array<float, 6> delay_{};
    std::size_t position_ = 0;
};

class MinimalParallelContext {
public:
    std::array<float, 2> process(float left, float right) {
        const auto result = delay_[position_];
        // Original fixed hard-pan gain, also present as 0x3fb504f7 in the
        // verified 5.8.2 image. The supplied native bypass control verifies
        // both channels sample for sample at these declared pan settings.
        delay_[position_] = {left * 1.414214f, right * 1.414214f};
        position_ = (position_ + 1) % delay_.size();
        return result;
    }
private:
    std::array<std::array<float, 2>, 6> delay_{};
    std::size_t position_ = 0;
};
class MinimalOutputContext {
    std::array<float,2> previous_{};
public:
    std::array<float,2> process(float left,float right){const auto result=previous_;previous_={{left,right}};return result;}
};

}

namespace reyfx {class RawHostMonoContext {std::array<float,7> delay{};unsigned position=0;public:float process(float l,float r){float y=delay[position];delay[position]=(l+r)*.5f;position=(position+1)%7;return y;}};}
