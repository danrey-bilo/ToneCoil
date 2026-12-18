#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <stdexcept>
#if defined(_MSC_VER)
#include <intrin.h>
#endif
#include "SseWasm.h"
inline __m128 _mm_max_ss(__m128 a, __m128 b) { a[0] = a[0] > b[0] ? a[0] : b[0]; return a; }
inline __m128 _mm_sqrt_ss(__m128 a) { a[0] = std::sqrt(a[0]); return a; }
inline __m128 _mm_sub_ps(__m128 a, __m128 b) { return a - b; }
inline __m128 _mm_unpackhi_ps(__m128 a, __m128 b) { return __builtin_shufflevector(a, b, 2, 6, 3, 7); }
namespace reyfx::numeric_lift {
inline uint32_t atomicExchange32(uint64_t address,uint32_t value){
#if defined(_MSC_VER)
 return uint32_t(_InterlockedExchange(reinterpret_cast<volatile long*>(address),long(value)));
#else
 return __atomic_exchange_n(reinterpret_cast<uint32_t*>(address),value,__ATOMIC_SEQ_CST);
#endif
}
inline uint32_t atomicCompareExchange32(uint64_t address,uint32_t value,uint32_t expected){
#if defined(_MSC_VER)
 return uint32_t(_InterlockedCompareExchange(reinterpret_cast<volatile long*>(address),long(value),long(expected)));
#else
 __atomic_compare_exchange_n(reinterpret_cast<uint32_t*>(address),&expected,value,false,__ATOMIC_SEQ_CST,__ATOMIC_SEQ_CST);return expected;
#endif
}
inline void signedDivide64(std::array<uint64_t,16>&g,uint64_t divisor){
 const auto denominator=int64_t(divisor);if(!denominator)throw std::runtime_error("Numeric division by zero");
#if defined(_MSC_VER)
 int64_t remainder;const auto quotient=_div128(int64_t(g[2]),g[0],denominator,&remainder);
#else
 const __int128 numerator=__int128(int64_t(g[2]))*(__int128(1)<<64)+g[0];
 const __int128 wide=numerator/denominator;if(wide<INT64_MIN||wide>INT64_MAX)throw std::runtime_error("Numeric division overflow");
 const auto quotient=int64_t(wide),remainder=int64_t(numerator%denominator);
#endif
 g[0]=uint64_t(quotient);g[2]=uint64_t(remainder);
}
inline thread_local volatile uint32_t diagnosticRva=0;
inline thread_local volatile uint64_t diagnosticRegisters[16]{};
[[gnu::noinline]] inline void recordDiagnostic(uint32_t rva,const uint64_t*registers){diagnosticRva=rva;for(unsigned i=0;i<16;++i)diagnosticRegisters[i]=registers[i];}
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
 void arithmetic(uint64_t a,uint64_t b,unsigned width,bool subtract){const uint64_t mask=width==64?~uint64_t(0):(uint64_t(1)<<width)-1,sign=uint64_t(1)<<(width-1);a&=mask;b&=mask;const uint64_t r=(subtract?a-b:a+b)&mask;c=subtract?a<b:r<a;z=r==0;s=(r&sign)!=0;o=((subtract?(a^b):~(a^b))&(a^r)&sign)!=0;unsigned bits=unsigned(r)&255;bits^=bits>>4;bits^=bits>>2;bits^=bits>>1;p=(bits&1)==0;}
 void logical(uint64_t r,unsigned width){arithmetic(r,0,width,true);c=o=false;}
 void shift(uint64_t a,unsigned count,unsigned width,unsigned kind){const uint64_t mask=width==64?~uint64_t(0):(uint64_t(1)<<width)-1,sign=uint64_t(1)<<(width-1);a&=mask;if(!count)return;uint64_t r=kind==2?(a<<count)&mask:kind==1?uint64_t(int64_t(a<<(64-width))>>(64-width+count))&mask:a>>count;logical(r,width);c=kind==2?(count<=width&&((a>>(width-count))&1)):(count<=width&&((a>>(count-1))&1));if(count==1)o=kind==2?(((r&sign)!=0)^c):kind==0?(a&sign)!=0:false;}
 void integer(uint64_t a,uint64_t b,unsigned width){const uint64_t mask=width==64?~uint64_t(0):(uint64_t(1)<<width)-1,sign=uint64_t(1)<<(width-1);a&=mask;b&=mask;const uint64_t r=(a-b)&mask;c=a<b;z=r==0;s=(r&sign)!=0;o=((a^b)&(a^r)&sign)!=0;}
 template<class T>void floating(T a,T b){p=std::isnan(a)||std::isnan(b);c=p||a<b;z=p||a==b;s=o=false;}
};
}
