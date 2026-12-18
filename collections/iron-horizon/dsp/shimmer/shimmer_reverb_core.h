#pragma once
#include "shimmer_reverb_data.h"
#include "shimmer_kernel.h"
#include <vector>
namespace reyfx {
class alignas(32)ShimmerReverbCore {public:
 std::array<uint32_t,407>w{};uint32_t rng=1;std::array<std::vector<float>,5>rings;
 inline static constexpr unsigned pointers[]{0x148,0x228,0x2c0,0x510,0x5d0},lengths[]{0x150,0x220,0x2b8,0x518,0x5d8};
 float f(unsigned i)const{float x;std::memcpy(&x,w.data()+i,4);return x;}
 void relink(){for(unsigned i=0;i<5;++i){const uint64_t p=reinterpret_cast<uintptr_t>(rings[i].data());std::memcpy(reinterpret_cast<unsigned char*>(w.data())+pointers[i],&p,8);}}
 void prepare(float rate){const ShimmerBank*b=nullptr;for(const auto&q:shimmerBanks)if(float(q.rate)==rate)b=&q;if(!b)throw std::invalid_argument("Shimmer qualified rate");std::copy_n(b->words.begin(),407,w.begin());rng=b->words[407];for(unsigned i=0;i<5;++i){const auto n=w[lengths[i]/4];if(!n||n>1<<24)throw std::logic_error("Shimmer delay size");rings[i].assign(n,0.f);}relink();}
 void set(unsigned i,float v){if(!std::isfinite(v))throw std::invalid_argument("Shimmer finite control");relink();const auto p=reinterpret_cast<int64_t>(w.data());switch(i){case 0:shimmer_native::ShimmerNumeric_284d940(p,v);break;case 1:shimmer_native::ShimmerNumeric_284da70(p,v);break;case 2:shimmer_native::ShimmerNumeric_284db00(p,v);break;case 3:shimmer_native::ShimmerNumeric_284db80(p,v);break;case 4:shimmer_native::ShimmerNumeric_284dc00(p,v);break;case 5:shimmer_native::ShimmerNumeric_284dc90(p,v);break;default:throw std::invalid_argument("Shimmer control");}}
 void reset(){relink();shimmer_native::ShimmerNumeric_2bd24d0(reinterpret_cast<int64_t>(w.data()));}
 void process(float*a,unsigned n){relink();shimmer_native::_DAT_1853f43d0=rng;std::array<float,64> l{},r{},ol{},orr{};for(unsigned i=0;i<n;++i){l[i]=a[i*2];r[i]=a[i*2+1];}int64_t input[]{reinterpret_cast<int64_t>(l.data()),reinterpret_cast<int64_t>(r.data())},output[]{reinterpret_cast<int64_t>(ol.data()),reinterpret_cast<int64_t>(orr.data())};shimmer_native::ShimmerNumeric_2bd27b0(reinterpret_cast<int64_t>(w.data()),input,output,int(n));rng=shimmer_native::_DAT_1853f43d0;for(unsigned i=0;i<n;++i){a[i*2]=ol[i];a[i*2+1]=orr[i];}}
};
}
