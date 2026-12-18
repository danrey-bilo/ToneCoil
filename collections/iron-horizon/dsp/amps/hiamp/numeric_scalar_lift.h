#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <cmath>
#include "SseWasm.h"
namespace reyfx::numeric_lift {
template<class T>inline T load(uint64_t p){T v;std::memcpy(&v,reinterpret_cast<const void*>(p),sizeof(v));return v;}
template<class T>inline void store(uint64_t p,T v){std::memcpy(reinterpret_cast<void*>(p),&v,sizeof(v));}
inline __m128 load128(uint64_t p){return _mm_castsi128_ps(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p)));}
inline void store128(uint64_t p,__m128 v){_mm_storeu_si128(reinterpret_cast<__m128i*>(p),_mm_castps_si128(v));}
inline __m128 low32(uint32_t v){return _mm_castsi128_ps(_mm_cvtsi32_si128(int32_t(v)));}
inline __m128 low64(uint64_t v){return _mm_castsi128_ps(_mm_cvtsi64_si128(int64_t(v)));}
inline uint32_t bits32(__m128 v){return uint32_t(_mm_cvtsi128_si32(_mm_castps_si128(v)));}
inline uint64_t bits64(__m128 v){return uint64_t(_mm_cvtsi128_si64(_mm_castps_si128(v)));}
inline double scalar64(__m128 v){return _mm_cvtsd_f64(_mm_castps_pd(v));}
struct Flags{bool c=false,z=false,p=false,s=false,o=false;
 void integer(uint64_t a,uint64_t b,unsigned width){const uint64_t mask=width==64?~uint64_t(0):(uint64_t(1)<<width)-1,sign=uint64_t(1)<<(width-1);a&=mask;b&=mask;const uint64_t r=(a-b)&mask;c=a<b;z=r==0;s=(r&sign)!=0;o=((a^b)&(a^r)&sign)!=0;}
 void floating(float a,float b){p=std::isnan(a)||std::isnan(b);c=p||a<b;z=p||a==b;s=o=false;}
};
}
