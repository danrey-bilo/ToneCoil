#pragma once
#include "tube_driver_core.h"
#include "tube_driver_clock.h"
#include "mapped_module.h"
namespace reyfx {struct TubeDriverTraits {
 using Raw=TubeDriverRaw;inline static constexpr unsigned count=5,bypass=4,rateWord=1;
 inline static constexpr std::array<const char*,5>names{{"Drive","Level","EqLo","EqHi","Bypass"}};
 inline static constexpr std::array<float,5>defaults{{6,7,5,4.5f,0}},low{{0,0,0,0,0}},high{{10,10,10,10,1}};
 inline static constexpr std::array<bool,5>discrete{{false,false,false,false,true}};inline static constexpr const char*tag="TDR1";
 inline static constexpr auto skipped=tube_driverSkipped;inline static constexpr auto resetAt=tube_driverResetAt;
 static float rate(const Raw&r){return r.channels[0].f(1);}static float mapped(unsigned i,float v){return i<4?v/10.f:v;}
 static void update(Raw&r,const std::array<float,5>&v){const unsigned ids[]{3,0,1,2},words[]{5,7,6,4};for(unsigned c=0;c<2;++c)for(unsigned i=0;i<4;++i){const float n=v[i]/10.f,target=tube_driver_native::reyfx_powf(std::clamp(n,i<2?.0010000000474974513f:.009999999776482582f,.9990000128746033f),i<2?3.200000047683716f:1.988800048828125f);if(r.channels[c].f(words[i])!=target)r.rawSet(c,ids[i],n);}}
};using TubeDriverModule=MappedModule<TubeDriverTraits>;}
