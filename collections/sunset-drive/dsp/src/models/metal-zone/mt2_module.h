#pragma once
#include "mt2_core.h"
#include "mt2_clock.h"
#include "mapped_module.h"
namespace reyfx {struct MT2Traits {
 using Raw=MT2Raw;inline static constexpr unsigned count=7,bypass=6,rateWord=1;
 inline static constexpr std::array<const char*,7>names{{"Gain","Bass","Frequency","Mid","Treble","Volume","Bypass"}};
 inline static constexpr std::array<float,7>defaults{{8.35938f,3.75f,0,-2.34375f,0,5.9375f,0}},low{{0,-15,0,-15,-15,0,0}},high{{10,15,10,15,15,10,1}};
 inline static constexpr std::array<bool,7>discrete{{false,false,false,false,false,false,true}};inline static constexpr const char*tag="MT21";
 inline static constexpr auto skipped=mt2Skipped;inline static constexpr auto resetAt=mt2ResetAt;
 static float rate(const Raw&r){return r.channels[0].f(1);}static float mapped(unsigned i,float v){return i==0||i==2||i==5?v/10.f:i<6?(v+15.f)/30.f:v;}
 static void update(Raw&r,const std::array<float,7>&v){constexpr unsigned rawIndex[]{0,1,3,2,4,5};for(unsigned c=0;c<2;++c){auto&q=r.channels[c];if(q.w[3]!=1)r.rawSet(c,6,1);for(unsigned i=0;i<6;++i){const float value=mapped(i,v[i]);if(q.f(4+rawIndex[i])!=value)r.rawSet(c,rawIndex[i],value);}}}
};using MT2Module=MappedModule<MT2Traits>;}
