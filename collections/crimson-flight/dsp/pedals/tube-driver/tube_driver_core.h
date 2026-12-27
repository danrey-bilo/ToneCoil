#pragma once
#include <tonecoil/dsp/StereoCircuit.h>
#include "audio_scratch.h"
#include "host_context.h"
#include "tube_driver_data.h"
#include "tube_driver_kernel.h"
#include <cmath>
namespace reyfx {class alignas(32) TubeDriverMono:public NumericStorage<TubeDriverLayout>{public:
 float f(unsigned i)const{return tube_driver_native::hfFloat(w[i]);}void put(unsigned i,float v){w[i]=tube_driver_native::hfBits(v);}
 void prepare(float rate){allocate();const TubeDriverBank*b=nullptr;for(const auto&q:tube_driverBanks)if(float(q.rate)==rate)b=&q;if(!b)throw std::invalid_argument("TubeDriver rate");loadCanonical(b->words.data());}
 void set(unsigned i,float v){OriginalHostFloatScope fp;relink();const auto p=address();if(i==3)tube_driver_native::TubeDriver_27e5250(p,v);else if(i<3){const float value=tube_driver_native::reyfx_powf(std::clamp(v,i==0?.0010000000474974513f:.009999999776482582f,.9990000128746033f),i==0?3.200000047683716f:1.988800048828125f);put(i==0?7:i==1?6:4,value);tube_driver_native::TubeDriver_27e5590(p);}else throw std::invalid_argument("Tube Driver control");}
 void reset(){OriginalHostFloatScope fp;relink();tube_driver_native::TubeDriver_27e2130(address());}
 void restore(const std::vector<uint32_t>&a){OriginalHostFloatScope fp;if(a.size()!=TubeDriverLayout::stateWords)throw std::invalid_argument("Tube Driver state length");TubeDriverMono q;q.prepare(tube_driver_native::hfFloat(a[1]));if(a[0]!=0||a[2]!=1024||a[3]!=1||a[34]!=4096)throw std::invalid_argument("Tube Driver header");for(unsigned i=0;i<166;++i)if(!std::isfinite(tube_driver_native::hfFloat(a[i])))throw std::invalid_argument("Tube Driver root finite");for(unsigned i:{4u,5u,6u,7u}){const float v=tube_driver_native::hfFloat(a[i]);if(v<0||v>1)throw std::invalid_argument("Tube Driver targets");}unsigned pos=166;for(unsigned r=1;r<TubeDriverLayout::regionCount;++r){if(TubeDriverLayout::scratch[r])continue;const unsigned n=TubeDriverLayout::sizes[r];if(r==23||r==24||r==25){for(unsigned j=0;j<n;++j)if(a[pos+j]!=tube_driverBanks[0].words[pos+j])throw std::invalid_argument("Tube Driver immutable curve");}else{for(unsigned j=0;j<n;j+=2){double v;std::memcpy(&v,a.data()+pos+j,8);if(!std::isfinite(v))throw std::invalid_argument("Tube Driver matrix finite");}}pos+=n;}q.loadCanonical(a.data());if(q.snapshot()!=a)throw std::invalid_argument("Tube Driver canonical state");*this=std::move(q);relink();}
 void mono(const float*input,float*output,unsigned n){if(n>1024)throw std::invalid_argument("TubeDriver span");OriginalHostFloatScope fp;relink();tube_driver_native::TubeDriver_27e22c0(address(),const_cast<float*>(input),output,n);}
};
using TubeDriverRaw = tonecoil::dsp::StereoCircuit<TubeDriverMono>;
}
