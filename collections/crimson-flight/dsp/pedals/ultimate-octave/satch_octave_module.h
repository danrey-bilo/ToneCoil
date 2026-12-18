#pragma once
#include "satch_octave_core.h"
#include "satch_octave_clock.h"
#include "../../shared/mapped_module.h"
namespace reyfx {struct SatchOctaveTraits {
 using Raw=SatchOctaveRaw;inline static constexpr unsigned count=6,bypass=5,rateWord=1;
 inline static constexpr std::array<const char*,6>names{{"Dist","Level","Tone","Fat","OctaveUp","Bypass"}};
 inline static constexpr std::array<float,6>defaults{{7,2,2.42f,1,1,0}},low{{0,0,0,0,0,0}},high{{10,10,10,1,1,1}};
 inline static constexpr std::array<bool,6>discrete{{false,false,false,true,true,true}};inline static constexpr const char*tag="SOc1";
 inline static constexpr auto skipped=satch_octaveSkipped;inline static constexpr auto resetAt=satch_octaveResetAt;
 static float rate(const Raw&r){return r.channels[0].f(1);}static float mapped(unsigned i,float v){return i<3?v/10.f:v;}
 static void update(Raw&r,const std::array<float,6>&v){constexpr unsigned rawIndex[]{2,0,1,3,4},words[]{6,4,5,7,140};for(unsigned c=0;c<2;++c){auto&q=r.channels[c];if(q.w[3]!=1)r.rawSet(c,5,1);for(unsigned i=0;i<5;++i){const float value=mapped(i,v[i]);if((i<3?q.f(words[i]):float(q.w[words[i]]&255))!=value)r.rawSet(c,rawIndex[i],value);}}}
};using SatchOctaveModule=MappedModule<SatchOctaveTraits>;}
