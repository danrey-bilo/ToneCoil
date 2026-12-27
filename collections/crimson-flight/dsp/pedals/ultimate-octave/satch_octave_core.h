#pragma once
#include <tonecoil/dsp/StereoCircuit.h>
#include "audio_scratch.h"
#include "host_context.h"
#include "satch_octave_data.h"
#include "satch_octave_kernel.h"
#include <cmath>
namespace reyfx {class alignas(32) SatchOctaveMono:public NumericStorage<SatchOctaveLayout>{public:
 float f(unsigned i)const{return satch_octave_native::hfFloat(w[i]);}void put(unsigned i,float v){w[i]=satch_octave_native::hfBits(v);}
 void prepare(float rate){allocate();const SatchOctaveBank*b=nullptr;for(const auto&q:satch_octaveBanks)if(float(q.rate)==rate)b=&q;if(!b)throw std::invalid_argument("SatchOctave rate");loadCanonical(b->words.data());}
 void set(unsigned i,float v){OriginalHostFloatScope fp;relink();const auto p=address();switch(i){case 0:satch_octave_native::SatchOctave_27ec620(p,v);break;case 1:satch_octave_native::SatchOctave_27ec630(p,v);break;case 2:satch_octave_native::SatchOctave_27ec640(p,v);break;case 3:satch_octave_native::SatchOctave_27ec670(p,uint8_t(v!=0));break;case 4:satch_octave_native::SatchOctave_27ec610(p,uint8_t(v!=0));break;case 5:satch_octave_native::SatchOctave_27ec680(p,uint8_t(v!=0));break;default:throw std::invalid_argument("Satch Octave control");}}
 void reset(){OriginalHostFloatScope fp;relink();satch_octave_native::SatchOctave_27eb510(address());}
 void restore(const std::vector<uint32_t>&a){OriginalHostFloatScope fp;if(a.size()!=SatchOctaveLayout::stateWords)throw std::invalid_argument("Satch Octave state length");SatchOctaveMono q;q.prepare(satch_octave_native::hfFloat(a[1]));if(a[0]!=0||a[2]!=1024||a[3]>1||a[7]>1||a[140]>1)throw std::invalid_argument("Satch Octave header");for(unsigned i:{4u,5u,6u})if(!std::isfinite(satch_octave_native::hfFloat(a[i]))||satch_octave_native::hfFloat(a[i])<0||satch_octave_native::hfFloat(a[i])>1)throw std::invalid_argument("Satch Octave target");const auto b=q.snapshot();for(unsigned i=0;i<2001;++i)if(a[8366+i]!=b[8366+i])throw std::invalid_argument("Satch Octave immutable curve");for(unsigned i=0;i<1001;++i)if(a[10435+i]!=b[10435+i])throw std::invalid_argument("Satch Octave immutable curve");q.loadCanonical(a.data());if(q.snapshot()!=a)throw std::invalid_argument("Satch Octave canonical state");*this=std::move(q);relink();}
 void mono(const float*input,float*output,unsigned n){if(n>1024)throw std::invalid_argument("SatchOctave span");OriginalHostFloatScope fp;relink();satch_octave_native::SatchOctave_27eb550(address(),const_cast<float*>(input),output,n);}
};
using SatchOctaveRaw = tonecoil::dsp::StereoCircuit<SatchOctaveMono>;
}
