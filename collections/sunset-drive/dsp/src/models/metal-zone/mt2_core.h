#pragma once
#include "audio_scratch.h"
#include "host_context.h"
#include "mt2_data.h"
#include "mt2_kernel.h"
#include <cmath>
namespace reyfx {class alignas(32) MT2Mono:public NumericStorage<MT2Layout>{public:
 float f(unsigned i)const{return mt2_native::hfFloat(w[i]);}void put(unsigned i,float v){w[i]=mt2_native::hfBits(v);}
 void prepare(float rate){allocate();const MT2Bank*b=nullptr;for(const auto&q:mt2Banks)if(float(q.rate)==rate)b=&q;if(!b)throw std::invalid_argument("MT2 rate");loadCanonical(b->words.data());}
 void set(unsigned i,float v){OriginalHostFloatScope fp;relink();const auto p=address();switch(i){case 0:mt2_native::MT2_28133c0(p,v);break;case 1:mt2_native::MT2_28133d0(p,v);break;case 2:mt2_native::MT2_28133e0(p,v);break;case 3:mt2_native::MT2_28133f0(p,v);break;case 4:mt2_native::MT2_2813400(p,v);break;case 5:mt2_native::MT2_2813410(p,v);break;case 6:mt2_native::MT2_2813420(p,uint8_t(v!=0));break;default:throw std::invalid_argument("MT2 control");}}
 void reset(){OriginalHostFloatScope fp;relink();mt2_native::MT2_2812df0(address());}
 void restore(const std::vector<uint32_t>&a){OriginalHostFloatScope fp;if(a.size()!=MT2Layout::stateWords)throw std::invalid_argument("MT2 state length");MT2Mono q;q.prepare(mt2_native::hfFloat(a[1]));if(a[0]!=1||a[2]!=1024||a[3]>1)throw std::invalid_argument("MT2 header");for(auto v:a)if(!std::isfinite(mt2_native::hfFloat(v)))throw std::invalid_argument("MT2 finite state");for(unsigned i=4;i<10;++i)if(mt2_native::hfFloat(a[i])<0||mt2_native::hfFloat(a[i])>1)throw std::invalid_argument("MT2 target");q.set(6,float(a[3]));const auto b=q.snapshot();for(unsigned i=0;i<3003;++i)if(a[262+i]!=b[262+i])throw std::invalid_argument("MT2 immutable curve/profile");q.loadCanonical(a.data());if(q.snapshot()!=a)throw std::invalid_argument("MT2 canonical state");*this=std::move(q);relink();}
 void mono(const float*input,float*output,unsigned n){if(n>1024)throw std::invalid_argument("MT2 span");OriginalHostFloatScope fp;relink();mt2_native::MT2_2812e80(address(),const_cast<float*>(input),output,n);}
};class MT2Raw {public:std::array<MT2Mono,2>channels;void prepare(float r){for(auto&c:channels)c.prepare(r);}void rawSet(unsigned c,unsigned i,float v){channels.at(c).set(i,v);}void mono(unsigned c,const float*in,float*out,unsigned n){channels.at(c).mono(in,out,n);}void reset(){for(auto&c:channels)c.reset();}void process(float*a,unsigned n){for(unsigned start=0;start<n;start+=1024){const unsigned k=std::min(1024u,n-start);for(unsigned c=0;c<2;++c){reyfx_opt::AudioScratch in(k),out(k);for(unsigned i=0;i<k;++i)in[i]=a[(start+i)*2+c];mono(c,in.data(),out.data(),k);for(unsigned i=0;i<k;++i)a[(start+i)*2+c]=out[i];}}}};}
