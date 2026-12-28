#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <stdexcept>
#include "CaliforniaSimd.h"
namespace reyfx::numeric_lift {

template<class T> inline T frameLoad(const unsigned char* p)
{
    T value;
    std::memcpy(&value, p, sizeof(value));
    return value;
}
template<class T> inline void frameStore(unsigned char* p, T value)
{
    std::memcpy(p, &value, sizeof(value));
}
inline __m128 frameLoad128(const unsigned char* p)
{
    return _mm_castsi128_ps(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p)));
}
inline void frameStore128(unsigned char* p, __m128 value)
{
    _mm_storeu_si128(reinterpret_cast<__m128i*>(p), _mm_castps_si128(value));
}

inline uint8_t atomicExchange8(uint64_t address,uint8_t value){
 return __atomic_exchange_n(reinterpret_cast<uint8_t*>(address),value,__ATOMIC_SEQ_CST);
}
inline uint32_t atomicExchange32(uint64_t address,uint32_t value){
 return __atomic_exchange_n(reinterpret_cast<uint32_t*>(address),value,__ATOMIC_SEQ_CST);
}
inline uint32_t atomicCompareExchange32(uint64_t address,uint32_t value,uint32_t expected){
 __atomic_compare_exchange_n(reinterpret_cast<uint32_t*>(address),&expected,value,false,__ATOMIC_SEQ_CST,__ATOMIC_SEQ_CST);return expected;
}
inline void signedDivide64(std::array<uint64_t,16>&g,uint64_t divisor){
 const auto denominator=int64_t(divisor);if(!denominator)throw std::runtime_error("Numeric division by zero");
 const __int128 numerator=__int128(int64_t(g[2]))*(__int128(1)<<64)+g[0];
 const __int128 wide=numerator/denominator;if(wide<INT64_MIN||wide>INT64_MAX)throw std::runtime_error("Numeric division overflow");
 const auto quotient=int64_t(wide),remainder=int64_t(numerator%denominator);
 g[0]=uint64_t(quotient);g[2]=uint64_t(remainder);
}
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
