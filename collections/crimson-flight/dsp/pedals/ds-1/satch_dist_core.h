#pragma once
#include <tonecoil/dsp/StereoCircuit.h>
#include "audio_scratch.h"
#include "host_context.h"
#include "satch_dist_data.h"
#include "satch_dist_kernel.h"
#include <cmath>
namespace reyfx {class alignas(32) SatchDistMono:public NumericStorage<SatchDistLayout>{public:
 float f(unsigned i)const{return satch_dist_native::hfFloat(w[i]);}void put(unsigned i,float v){w[i]=satch_dist_native::hfBits(v);}
 void prepare(float rate){allocate();const SatchDistBank*b=nullptr;for(const auto&q:satchDistBanks)if(float(q.rate)==rate)b=&q;if(!b)throw std::invalid_argument("Satch Dist rate");loadCanonical(b->words.data());}
 void set(unsigned i,float v){OriginalHostFloatScope fp;relink();if(i<3){put(i==0?4:i==1?6:5,v);satch_dist_native::SatchDist_27dd7c0(address());}else if(i==3){w[3]=v!=0;satch_dist_native::SatchDist_27dd7c0(address());satch_dist_native::SatchDist_27de1e0(address());const SatchDistDiscrete*b=nullptr;for(const auto&q:satchDistDiscrete)if(float(q.rate)==f(1)&&q.os==w[3])b=&q;if(!b)throw std::invalid_argument("Satch Dist OS design");std::copy_n(b->coeff.begin(),5,w.begin()+132);std::copy_n(b->coeff.begin()+5,5,w.begin()+139);}else throw std::invalid_argument("Satch Dist control");}
 void reset(){OriginalHostFloatScope fp;relink();satch_dist_native::SatchDist_27dc900(address());}
 void restore(const std::vector<uint32_t>&a){OriginalHostFloatScope fp;if(a.size()!=SatchDistLayout::stateWords)throw std::invalid_argument("Satch Dist state length");SatchDistMono q;q.prepare(satch_dist_native::hfFloat(a[1]));if(a[2]!=1024||a[3]>1||a[26]!=4096)throw std::invalid_argument("Satch Dist header");for(unsigned i=0;i<146;++i)if(!std::isfinite(satch_dist_native::hfFloat(a[i])))throw std::invalid_argument("Satch Dist root finite");for(unsigned i:{4u,5u,6u}){const float v=satch_dist_native::hfFloat(a[i]);if(v<0||v>1)throw std::invalid_argument("Satch Dist targets");}unsigned pos=146;for(unsigned r=1;r<SatchDistLayout::regionCount;++r){if(SatchDistLayout::scratch[r])continue;const unsigned n=SatchDistLayout::sizes[r];if(r==45){for(unsigned j=0;j<n;++j){if(!std::isfinite(satch_dist_native::hfFloat(a[pos+j])))throw std::invalid_argument("Satch Dist curve finite");if(j%3&&a[pos+j]!=satchDistBanks[0].words[pos+j])throw std::invalid_argument("Satch Dist immutable curve");}}else{for(unsigned j=0;j<n;j+=2){double v;std::memcpy(&v,a.data()+pos+j,8);if(!std::isfinite(v))throw std::invalid_argument("Satch Dist matrix finite");}}pos+=n;}q.loadCanonical(a.data());if(q.snapshot()!=a)throw std::invalid_argument("Satch Dist canonical state");*this=std::move(q);relink();}
 void mono(const float*input,float*output,unsigned n){if(n>1024)throw std::invalid_argument("Satch Dist span");OriginalHostFloatScope fp;relink();satch_dist_native::SatchDist_27dca50(address(),const_cast<float*>(input),output,n);}
};
using SatchDistRaw = tonecoil::dsp::StereoCircuit<SatchDistMono>;
}
