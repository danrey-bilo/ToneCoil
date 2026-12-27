#pragma once
#include <tonecoil/dsp/StereoCircuit.h>
#include "audio_scratch.h"
#include "host_context.h"
#include "satch_over_data.h"
#include "satch_over_kernel.h"
#include <cmath>
namespace reyfx {class alignas(32) SatchOverMono:public NumericStorage<SatchOverLayout>{public:
 float f(unsigned i)const{return satch_over_native::hfFloat(w[i]);}void put(unsigned i,float v){w[i]=satch_over_native::hfBits(v);}
 void prepare(float rate){allocate();const SatchOverBank*b=nullptr;for(const auto&q:satch_overBanks)if(float(q.rate)==rate)b=&q;if(!b)throw std::invalid_argument("SatchOver rate");loadCanonical(b->words.data());}
 void set(unsigned i,float v){OriginalHostFloatScope fp;relink();const auto p=address();if(i==0)put(6,v);else if(i==1)put(5,std::clamp(v,0.f,.9990000128746033f));else if(i==2)w[3]=v!=0;else throw std::invalid_argument("Satch Overdrive control");satch_over_native::SatchOver_27e06b0(p);}
 void reset(){OriginalHostFloatScope fp;relink();satch_over_native::SatchOver_27dff20(address());}
 void restore(const std::vector<uint32_t>&a){OriginalHostFloatScope fp;if(a.size()!=SatchOverLayout::stateWords)throw std::invalid_argument("Satch Overdrive state length");SatchOverMono q;q.prepare(satch_over_native::hfFloat(a[1]));if(a[0]!=0||a[2]!=1024||a[3]>1||a[26]!=4096)throw std::invalid_argument("Satch Overdrive header");for(unsigned i=0;i<84;++i)if(!std::isfinite(satch_over_native::hfFloat(a[i])))throw std::invalid_argument("Satch Overdrive root finite");for(unsigned i:{4u,5u,6u}){const float v=satch_over_native::hfFloat(a[i]);if(v<0||v>1)throw std::invalid_argument("Satch Overdrive targets");}unsigned pos=84;for(unsigned r=1;r<SatchOverLayout::regionCount;++r){if(SatchOverLayout::scratch[r])continue;const unsigned n=SatchOverLayout::sizes[r];if(r==23){for(unsigned j=0;j<n;++j){if(!std::isfinite(satch_over_native::hfFloat(a[pos+j])))throw std::invalid_argument("Satch Overdrive curve finite");if(j%3&&a[pos+j]!=satch_overBanks[0].words[pos+j])throw std::invalid_argument("Satch Overdrive immutable curve");}}else{for(unsigned j=0;j<n;j+=2){double v;std::memcpy(&v,a.data()+pos+j,8);if(!std::isfinite(v))throw std::invalid_argument("Satch Overdrive matrix finite");}}pos+=n;}q.loadCanonical(a.data());if(q.snapshot()!=a)throw std::invalid_argument("Satch Overdrive canonical state");*this=std::move(q);relink();}
 void mono(const float*input,float*output,unsigned n){if(n>1024)throw std::invalid_argument("SatchOver span");OriginalHostFloatScope fp;relink();satch_over_native::SatchOver_27dffe0(address(),const_cast<float*>(input),output,n);}
};
using SatchOverRaw = tonecoil::dsp::StereoCircuit<SatchOverMono>;
}
