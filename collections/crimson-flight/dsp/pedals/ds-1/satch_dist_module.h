#pragma once
#include "satch_dist_core.h"
#include "satch_dist_clock.h"
#include "mapped_module.h"
namespace reyfx {struct SatchDistTraits {
 using Raw=SatchDistRaw;inline static constexpr unsigned count=4,bypass=3,rateWord=1;
 inline static constexpr std::array<const char*,4>names{{"Dist","Level","Tone","Bypass"}};
 inline static constexpr std::array<float,4>defaults{{7,5,6,0}},low{{0,0,0,0}},high{{10,10,10,1}};
 inline static constexpr std::array<bool,4>discrete{{false,false,false,true}};inline static constexpr const char*tag="SDT1";
 inline static constexpr auto skipped=satchDistSkipped;inline static constexpr auto resetAt=satchDistResetAt;
 static float rate(const Raw&r){return r.channels[0].f(1);}static float mapped(unsigned i,float v){return i==0?(v*.99000000953674316f)/10.f+.009999999776482582f:i<3?v/10.f:v;}
 static void update(Raw&r,const std::array<float,4>&v){for(unsigned c=0;c<2;++c){const unsigned ids[]{2,1,0},words[]{5,6,4};for(unsigned i=0;i<3;++i)if(r.channels[c].f(words[i])!=mapped(i,v[i]))r.rawSet(c,ids[i],mapped(i,v[i]));if(r.channels[c].w[3]!=1)r.rawSet(c,3,1);}}
};using SatchDistModule=MappedModule<SatchDistTraits>;}
