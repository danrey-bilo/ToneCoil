#pragma once
#include "satch_over_core.h"
#include "satch_over_clock.h"
#include "mapped_module.h"
namespace reyfx {struct SatchOverTraits {
 using Raw=SatchOverRaw;inline static constexpr unsigned count=3,bypass=2,rateWord=1;
 inline static constexpr std::array<const char*,3>names{{"Drive","Level","Bypass"}};
 inline static constexpr std::array<float,3>defaults{{7,6,0}},low{{0,0,0}},high{{10,10,1}};
 inline static constexpr std::array<bool,3>discrete{{false,false,true}};inline static constexpr const char*tag="SOV1";
 inline static constexpr auto skipped=satch_overSkipped;inline static constexpr auto resetAt=satch_overResetAt;
 static float rate(const Raw&r){return r.channels[0].f(1);}static float mapped(unsigned i,float v){return i<2?v/10.f:v;}
 static void update(Raw&r,const std::array<float,3>&v){for(unsigned c=0;c<2;++c){auto&q=r.channels[c];if(q.f(5)!=std::clamp(v[0]/10.f,0.f,.9990000128746033f))r.rawSet(c,1,v[0]/10.f);if(q.f(6)!=v[1]/10.f)r.rawSet(c,0,v[1]/10.f);if(q.w[3]!=1)r.rawSet(c,2,1);}}
};using SatchOverModule=MappedModule<SatchOverTraits>;}
