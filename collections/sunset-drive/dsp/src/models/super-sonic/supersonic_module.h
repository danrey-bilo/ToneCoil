#pragma once
#include "supersonic_core.h"
#include "supersonic_clock.h"
#include "mapped_module.h"
namespace reyfx {struct SupersonicTraits {
 using Raw=SupersonicRaw;inline static constexpr unsigned count=8,bypass=7,rateWord=1;
 inline static constexpr std::array<const char*,8>names{{"Gain1_Supersonic","Gain2_Supersonic","Treble_Supersonic","Bass_Supersonic","Middle_Supersonic","Volume_Supersonic","Reverb_Supersonic","Bypass"}};
 inline static constexpr std::array<float,8>defaults{{6.328125f,5.546875f,4.3125f,5.21875f,4.59375f,2.421875f,0.20000000298023224f,0.0f}},low{{0,0,0,0,0,0,0,0}},high{{10,10,10,10,10,10,10,1}};
 inline static constexpr std::array<bool,8>discrete{{false,false,false,false,false,false,false,true}};inline static constexpr const char*tag="SS60";
 inline static constexpr auto skipped=supersonicSkipped;inline static constexpr auto resetAt=supersonicResetAt;
 static float rate(const Raw&r){return r.channels[0].f(1);}static float mapped(unsigned i,float v){switch(i){case 0:return std::max(0.01f,std::min(1.0f,0.01f+((v-(0.0f))*0.99f)/10.0f));case 1:return std::max(0.01f,std::min(1.0f,0.01f+((v-(0.0f))*0.99f)/10.0f));case 2:return std::max(0.0f,std::min(1.0f,((v-(0.0f))*1.0f)/10.0f));case 3:return std::max(0.01f,std::min(1.0f,0.01f+((v-(0.0f))*0.99f)/10.0f));case 4:return std::max(0.01f,std::min(1.0f,0.01f+((v-(0.0f))*0.99f)/10.0f));case 5:return std::max(0.0f,std::min(1.0f,((v-(0.0f))*1.0f)/10.0f));case 6:return std::max(0.0f,std::min(0.316f,((v-(0.0f))*0.316f)/10.0f));default:return v;}}
 static void update(Raw&r,const std::array<float,8>&v){constexpr unsigned indices[]{0,4,346,347,348,357,358,359,472,474},fixed[]{1u,1062278151u,1141646536u,3225371566u,3225612616u,1065353216u,1065610137u,1006140633u,999956259u,0u};for(unsigned c=0;c<2;++c){auto&q=r.channels[c];for(unsigned i=0;i<10;++i)q.w[indices[i]]=fixed[i];q.w[0]=(q.w[0]&~255u)|1u;if((q.w[159]&255u)!=0u)r.rawSet(c,15,0.f);if(((q.w[3]>>0)&255)!=1)r.rawSet(c,8,1);if(((q.w[3]>>8)&255)!=1)r.rawSet(c,9,1);{const float value=mapped(0,v[0]);if(q.f(467)!=value)r.rawSet(c,2,value);}{const float value=mapped(1,v[1]);if(q.f(468)!=value)r.rawSet(c,3,value);}{const float value=mapped(2,v[2]);if(q.f(471)!=value)r.rawSet(c,6,value);}{const float value=mapped(3,v[3]);if(q.f(469)!=value)r.rawSet(c,4,value);}{const float value=mapped(4,v[4]);if(q.f(470)!=value)r.rawSet(c,5,value);}{const float value=mapped(5,v[5]);if(q.f(466)!=value)r.rawSet(c,1,value);}{const float value=mapped(6,v[6]);if(q.f(473)!=value)r.rawSet(c,16,value);}}}
};using SupersonicModule=MappedModule<SupersonicTraits>;}
