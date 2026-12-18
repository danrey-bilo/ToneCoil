#include "brit_dsp_calculations.h"
#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#include <stdexcept>
#include <type_traits>
namespace reyfx::jca100_native {inline uint32_t hfBits(float x){uint32_t w;std::memcpy(&w,&x,4);return w;}inline float hfFloat(uint32_t w){float x;std::memcpy(&x,&w,4);return x;}inline int32_t& hi(float*p,unsigned i){return reinterpret_cast<int32_t*>(p)[i];}
using longlong=int64_t;using ulonglong=uint64_t;using uint=uint32_t;using undefined4=uint32_t;
inline const float _DAT_183650ce8=[](){const uint32_t w=1065353216u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_18365dae4=[](){const uint32_t w=981668463u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_18365db04=[](){const uint32_t w=1042983595u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_18365db34=[](){const uint32_t w=1056964608u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_18365db98=[](){const uint32_t w=1070141403u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_18365dc08=[](){const uint32_t w=1078530011u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_18365dc2c=[](){const uint32_t w=1083624420u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_18365dc4c=[](){const uint32_t w=1086918619u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_18365dd00=[](){const uint32_t w=3212836864u;float v;std::memcpy(&v,&w,4);return v;}();
inline const uint32_t _DAT_18365de00=2147483648u;
inline const float _DAT_183c0e35c=[](){const uint32_t w=822083584u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_183d7b234=[](){const uint32_t w=852963883u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_183d7b23c=[](){const uint32_t w=909700893u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_183d7b244=[](){const uint32_t w=961547521u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_183d7b24c=[](){const uint32_t w=1007192201u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_183dfe028=[](){const uint32_t w=3226013659u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_183e05ae4=[](){const uint32_t w=1040187392u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184039ab0=[](){const uint32_t w=1055924421u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d58=[](){const uint32_t w=938856940u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d5c=[](){const uint32_t w=947245548u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d60=[](){const uint32_t w=964022764u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d64=[](){const uint32_t w=972411372u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d68=[](){const uint32_t w=976772465u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d6c=[](){const uint32_t w=982140437u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d70=[](){const uint32_t w=983147316u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d74=[](){const uint32_t w=1001938289u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d78=[](){const uint32_t w=1002756378u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d7c=[](){const uint32_t w=1004895996u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d80=[](){const uint32_t w=1006928681u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d84=[](){const uint32_t w=1008061420u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d88=[](){const uint32_t w=1008596324u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d8c=[](){const uint32_t w=1009068299u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d90=[](){const uint32_t w=1009823458u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d94=[](){const uint32_t w=1010578617u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d98=[](){const uint32_t w=1012969954u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42d9c=[](){const uint32_t w=1013976833u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42da0=[](){const uint32_t w=1016261238u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42da4=[](){const uint32_t w=1016465761u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42da8=[](){const uint32_t w=1017456907u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42dac=[](){const uint32_t w=1019470664u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42db0=[](){const uint32_t w=1023230727u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42db4=[](){const uint32_t w=1024964496u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42db8=[](){const uint32_t w=1025513410u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42dbc=[](){const uint32_t w=1025562330u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42dc0=[](){const uint32_t w=1026484159u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42dc4=[](){const uint32_t w=1026506279u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42dc8=[](){const uint32_t w=1027387298u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42dcc=[](){const uint32_t w=1030313539u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42dd0=[](){const uint32_t w=1031005769u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42dd4=[](){const uint32_t w=1049022148u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42dd8=[](){const uint32_t w=1054884233u;float v;std::memcpy(&v,&w,4);return v;}();
inline const float _DAT_184d42ddc=[](){const uint32_t w=1064313029u;float v;std::memcpy(&v,&w,4);return v;}();
inline thread_local uint32_t _DAT_1853f43d0=1u;
inline float reyfx_powf(float a,float b){return std::pow(a,b);}
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */


inline const double _DAT_183650d00=[](){const uint64_t w=4607182418800017408ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const uint32_t _DAT_183650d40=2147483647u;
inline const float _DAT_18365dafc=hfFloat(1036831949u);
inline const float _DAT_18365dbe0=hfFloat(1073741824u);
inline const float _DAT_18365dc30=hfFloat(1084227584u);
inline const float _DAT_18365dc90=hfFloat(1120403456u);
inline const float _DAT_18365dcfc=hfFloat(3204448256u);
inline const float _DAT_183672aac=hfFloat(1045220557u);
inline const float _DAT_183672ab8=hfFloat(1048576000u);
inline const float _DAT_183672abc=hfFloat(1051931443u);
inline const float _DAT_183672bfc=hfFloat(1101004800u);
inline const float _DAT_183672c04=hfFloat(1102053376u);
inline const float _DAT_183672c14=hfFloat(1106247680u);
inline const float _DAT_183672c5c=hfFloat(1148846080u);
inline const float _DAT_183672c74=hfFloat(3221225472u);
inline const float _DAT_183b4f174=hfFloat(1170495868u);
inline const float _DAT_183b4f198=hfFloat(3248488448u);
inline const float _DAT_183b4f19c=hfFloat(3267887104u);
inline const float _DAT_183d7b22c=hfFloat(2143289344u);
inline const float _DAT_183d7b238=hfFloat(882111102u);
inline const float _DAT_183d7b240=hfFloat(936381697u);
inline const float _DAT_183d7b248=hfFloat(985008993u);
inline const float _DAT_183d7b250=hfFloat(1026206379u);
inline const float _DAT_183dd5568=hfFloat(1153138688u);
inline const float _DAT_183dd65a4=hfFloat(1174720512u);
inline const float _DAT_183dd65a8=hfFloat(1184542720u);
inline const float _DAT_18403986c=hfFloat(1023968522u);
inline const float _DAT_184039870=hfFloat(1023973890u);
inline const float _DAT_184039874=hfFloat(1032355788u);
inline const float _DAT_184039878=hfFloat(1032357130u);
inline const float _DAT_18403987c=hfFloat(1036830607u);
inline const float _DAT_184039888=hfFloat(1040745738u);
inline const float _DAT_18403988c=hfFloat(1042985832u);
inline const float _DAT_184039890=hfFloat(1046338591u);
inline const float _DAT_18403989c=hfFloat(1080636657u);
#define func_0x000181ce12ae ::exp
#define func_0x000181ce12c0 ::log
inline float nativeDecibels(float v){return std::exp(v*.115129254758358f);}inline float reyfx_sinf(float x){return std::sin(x);}inline float reyfx_cosf(float x){return std::cos(x);}inline float reyfx_sqrtf(float x){return std::sqrt(x);}inline float ABS(float x){return std::abs(x);}inline uint64_t CONCAT44(float hi,float lo){return (uint64_t(hfBits(hi))<<32)|hfBits(lo); }
using undefined1=uint8_t;using undefined8=uint64_t;inline float SQRT(float x){return std::sqrt(x);}inline double SQRT(double x){return std::sqrt(x);}
template<class T>inline int64_t ha(T v){if constexpr(std::is_pointer_v<T>)return reinterpret_cast<int64_t>(v);else return static_cast<int64_t>(v);}
void FUN_18284b370(longlong p,float v);
void FUN_18284b3c0(longlong p,float v);
void FUN_18284b440(longlong p,float v);
void FUN_18284b4d0(longlong p,float v);
void FUN_18284b630(longlong p,float v);
void FUN_18284b6b0(longlong p,float v);
void FUN_18284b810(longlong param_1);
void FUN_18284b8a0(longlong param_1);
void FUN_18284b930(longlong param_1);
void HallHelper_2bce2a0(longlong p,int i,float v);
void HallHelper_2bce2b0(longlong p,int i,float v);
void FUN_182f3cb50(longlong p,float a,float b,float c);
void FUN_182f3c5e0(longlong p,longlong q);
void HallHelper_2bb7310(longlong p,float v);
void HallHelper_2bb72d0(longlong p,float v);
void FUN_182bb6ec0(longlong p,longlong q);
float HallHelper_234a560(float param_1,float param_2,float param_3);
float HallHelper_234a580(float param_1,float param_2,float param_3);
float FUN_18234a5b0(float param_1,float param_2,float param_3);
float FUN_18234a630(float param_1,float param_2,float param_3);
void FUN_182f3c630(longlong p,float a,float b,float c,float d,float e,float f);
void FUN_181ff2d20(longlong p,longlong q,longlong r);
void FUN_181ff3340(longlong p,double v);
void HallCtl_1ff5190(longlong p,float a,float b,float c);
void FUN_181ff51b0(longlong p,longlong q,longlong r);
void FUN_181ff5e40(longlong p,longlong q,float a,float b,float c,float d);
void FUN_182f3c2b0(longlong param_1);
void FUN_181ff53b0(longlong p,float v,longlong out);
void FUN_181ff5140(longlong p);
void Satch_BQ_set(longlong p,float b0,float b1,float b2,float a1,float a2);
void Phase90FirstDesign(float *b,float *a,float c0,float c1,float d0,float d1,float rate);

inline void FUN_182bb6e10(int64_t p){for(unsigned o:{0u,0x1cu,0x48u})std::memset(reinterpret_cast<void*>(p+o+0x14),0,8);std::memset(reinterpret_cast<void*>(p+0x44),0,4);}
inline void FUN_182ea2d00(int64_t p){std::memcpy(reinterpret_cast<void*>(p+8),reinterpret_cast<void*>(p+0x68),4);std::memset(reinterpret_cast<void*>(p+0x40),0,16);std::memset(reinterpret_cast<void*>(p+0x64),0,4);}
inline void plateMemset(uint64_t p,int c,uint64_t n){std::memset(reinterpret_cast<void*>(p),c,size_t(n));}
inline const float _DAT_18365db1c=hfFloat(1050253722u);
inline const float _DAT_18365db54=hfFloat(1058642330u);
inline const float _DAT_183672a8c=hfFloat(1025758986u);
inline const float _DAT_18390dda4=hfFloat(1145569280u);
inline const float _DAT_183dd6f18=hfFloat(1177280512u);
inline const float _DAT_183faffe4=hfFloat(1051595899u);
inline const float _DAT_184039cd4=hfFloat(1027906470u);
inline const float _DAT_184039cd8=hfFloat(1032402764u);
inline const float _DAT_184039ce0=hfFloat(1055018451u);
inline const float _DAT_184d44014=hfFloat(996908872u);
inline const float _DAT_184d44018=hfFloat(998586819u);
inline const float _DAT_184d4401c=hfFloat(1000102129u);
inline const float _DAT_184d44020=hfFloat(1003349223u);
inline const float _DAT_184d44024=hfFloat(1007841319u);
inline const float _DAT_184d44028=hfFloat(1008238186u);
inline const float _DAT_184d4402c=hfFloat(1010330757u);
inline const float _DAT_184d44030=hfFloat(1010980176u);
inline const float _DAT_184d44034=hfFloat(1011918226u);
inline const float _DAT_184d44038=hfFloat(1018755444u);
inline const float _DAT_184d4403c=hfFloat(1023012745u);
inline const float _DAT_184d44040=hfFloat(1024636574u);
inline const float _DAT_184d44044=hfFloat(1026097766u);
inline const float _DAT_184d44048=hfFloat(1031257038u);
inline const float _DAT_184d4404c=hfFloat(1032037524u);
inline const float _DAT_184d44050=hfFloat(1032384783u);
inline const float _DAT_184d44054=hfFloat(1032411842u);
inline const float _DAT_184d44058=hfFloat(1032930475u);
inline const float _DAT_184d4405c=hfFloat(1035388345u);
inline const float _DAT_184d44060=hfFloat(1035465012u);
inline const float _DAT_184d44064=hfFloat(1036822478u);
inline const float _DAT_184d44068=hfFloat(1037674840u);
inline const float _DAT_184d4406c=hfFloat(1039767412u);
inline const float _DAT_184d44070=hfFloat(1040186828u);
inline const float _DAT_184d44074=hfFloat(1041307809u);
inline const float _DAT_184d44078=hfFloat(1041839971u);
inline const float _DAT_184d4407c=hfFloat(1052357794u);
void Plate_284c530(float *param_1);
void Plate_284c550(longlong p,float v);
void Plate_284c690(longlong p,float v);
void Plate_284c710(longlong p,float v);
void Plate_284c810(longlong p,float v);
void Plate_284c890(longlong p,float v);
void Plate_284c910(longlong p,float v);
void Plate_2bd1690(longlong p,float v);
void Plate_2bd16a0(longlong p,float v);
void Plate_2bd17a0(longlong p,float v);
void Plate_2bd1da0(float *param_1);
void Plate_2bd2150(longlong param_1);
void Plate_2bd0800(float *param_1,longlong *param_2,longlong *param_3,int param_4);
inline const float _DAT_18365dc04=hfFloat(1077936128u);
inline const float _DAT_18365dc28=hfFloat(1082130432u);
inline const float _DAT_183b90958=hfFloat(3225419776u);
inline const float _DAT_183c0e6e0=hfFloat(1044740228u);
inline const float _DAT_183c0e740=hfFloat(1059860944u);
inline const float _DAT_183c96e1c=hfFloat(1191241728u);
inline const float _DAT_183c96e30=hfFloat(1232348160u);
inline const float _DAT_183faf17c=hfFloat(1167253504u);
inline const float _DAT_184025df8=hfFloat(713070281u);
inline const float _DAT_184025dfc=hfFloat(758913148u);
inline const float _DAT_184025e00=hfFloat(816736505u);
inline const float _DAT_184025e04=hfFloat(854060450u);
inline const float _DAT_184025e08=hfFloat(860915920u);
inline const float _DAT_184025e0c=hfFloat(863969022u);
inline const float _DAT_184025e10=hfFloat(870685667u);
inline const float _DAT_184025e14=hfFloat(955012091u);
inline const float _DAT_184025e18=hfFloat(965578442u);
inline const float _DAT_184025e1c=hfFloat(974356861u);
inline const float _DAT_184025e20=hfFloat(974894762u);
inline const float _DAT_184025e2c=hfFloat(1192444928u);

template<class T,class V>inline T*hp(V v){if constexpr(std::is_pointer_v<V>)return reinterpret_cast<T*>(v);else return reinterpret_cast<T*>(uintptr_t(v));}
inline void FUN_181ff5540(longlong p,longlong input,longlong output,uint n){auto*c=hp<float>(p);auto*a=hp<float>(input);auto*b=hp<float>(output);for(unsigned i=0;i<n;++i){const float x=a[i],y=x*c[0]+c[3];c[3]=x*c[1]-y*c[2];b[i]=y;}}
inline void SD1Inverse(longlong p){auto*q=*hp<float*>(p);q[0]=(1.f/q[0])*1.f;}
inline void SD1Sync(longlong p){if(*hp<uint8_t>(p+0xc)){if(*hp<uint8_t>(p+0x14)){const auto a=*hp<longlong>(p+0x288),b=*hp<longlong>(p+0x290);for(unsigned offset:{0x58u,0x60u,0x68u,0x70u})std::memcpy(*hp<void*>(b+offset),*hp<void*>(a+offset),16);std::swap(*hp<longlong>(p+0x288),*hp<longlong>(p+0x290));if(*hp<uint8_t>(b+0xd4))std::fill_n(hp<uint32_t>(p+0x84),16,0);*hp<uint8_t>(p+0x14)=0;}*hp<uint32_t>(p+0x10)=0;*hp<uint8_t>(p+0xc)=0;}}
void SD1_2811770(longlong p,float *input,float *output,uint n);
void SD1_2811be0(longlong p,float v);
void SD1_2811bf0(longlong p,float v);
void SD1_2811d50(longlong p);
void SD1_2811f70(longlong p,float drive,bool oversample,float rate,longlong owner,uint flag);
void SD1_2b8b270(longlong p,float *input,float *output,uint n);
void SD1_2b8add0(longlong p,float *b,float *a);
void SD1_1ff89a0(float *b,float *a,float n0,float n1,float n2,float n3,float d0,float d1,
                       float d2,float d3,float rate);
void SD1_2863dc0(longlong p,float v);
void SD1_28bca70(longlong p,float *input,float *output,uint *n);
void SD1_28bcc00(longlong p,float *input,float *output,uint *n);
void thunk_FUN_182bccc80(float *param_1,longlong *param_2,longlong *param_3,int param_4);
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_182bcea50(float *param_1);
/* WARNING: Possible PIC construction at 0x000182f3c608: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x000182f3c60d) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_182bceef0(longlong param_1);
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void thunk_FUN_182bccc80(float *param_1,longlong *param_2,longlong *param_3,int param_4)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  longlong lVar14;
  bool bVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  uint uVar21;
  float fVar22;
  bool bVar23;
  uint uVar24;
  int iVar25;
  uint uVar26;
  uint uVar27;
  longlong lVar28;
  float fVar29;
  float fVar30;
  float fVar31;
  float fVar32;
  double dVar33;
  float fVar34;
  float fVar35;
  float fVar36;
  double dVar37;
  float fVar38;
  float fVar39;
  float fVar40;
  float fVar41;
  float fVar42;
  fVar22 = _DAT_183dfe028;
  uVar21 = _DAT_18365de00;
  fVar20 = _DAT_18365dd00;
  fVar19 = _DAT_18365dc4c;
  fVar18 = _DAT_18365dc2c;
  fVar17 = _DAT_18365dc08;
  fVar16 = _DAT_183650ce8;
  fVar1 = param_1[8];
  fVar2 = param_1[9];
  uVar27 = (int)hi(param_1,0xcc) - 1;
  lVar14 = *(longlong *)(param_1 + 0xca);
  fVar3 = param_1[10];
  fVar4 = param_1[0xb];
  fVar5 = param_1[0xc];
  fVar6 = param_1[0xd];
  fVar7 = param_1[0xe];
  fVar8 = param_1[0xf];
  fVar9 = param_1[0x10];
  fVar10 = param_1[0x11];
  fVar11 = param_1[6];
  fVar12 = param_1[7];
  fVar13 = param_1[0x12];
  if (0 < param_4) {
    fVar29 = hi(param_1,0xcd);
    lVar28 = 0;
    do {
      if (param_1[0x13] != param_1[0x14]) {
        dVar37 = (double)param_1[0x14];
        dVar33 = dVar37 * *(double *)(param_1 + 0x16) + *(double *)(param_1 + 0x20);
        *(double *)(param_1 + 0x20) =
             (dVar37 * *(double *)(param_1 + 0x18) - dVar33 * *(double *)(param_1 + 0x1c)) +
             *(double *)(param_1 + 0x22);
        *(double *)(param_1 + 0x22) =
             dVar37 * *(double *)(param_1 + 0x1a) - dVar33 * *(double *)(param_1 + 0x1e);
        param_1[0x13] = (float)dVar33;
        fVar29 = hi(param_1,0xcd);
        iVar25 = (int)((float)dVar33 * *param_1 + _DAT_18365db34);
        hi(param_1,0xce) = (float)((int)fVar29 - iVar25 & (int)hi(param_1,0xcc) - 1U);
        hi(param_1,0xd0) = (float)((int)hi(param_1,0xcf) - iVar25 & (int)hi(param_1,0xcc) - 1U);
      }
      if (param_1[0x24] != param_1[0x25]) {
        dVar37 = (double)param_1[0x25];
        dVar33 = dVar37 * *(double *)(param_1 + 0x26) + *(double *)(param_1 + 0x30);
        *(double *)(param_1 + 0x30) =
             (dVar37 * *(double *)(param_1 + 0x28) - dVar33 * *(double *)(param_1 + 0x2c)) +
             *(double *)(param_1 + 0x32);
        param_1[0x24] = (float)dVar33;
        *(double *)(param_1 + 0x32) =
             dVar37 * *(double *)(param_1 + 0x2a) - dVar33 * *(double *)(param_1 + 0x2e);
        FUN_182bcea50(param_1);
        FUN_182bceef0(reinterpret_cast<int64_t>(param_1));
        fVar29 = hi(param_1,0xcd);
      }
      *(undefined4 *)(lVar14 + (longlong)(int)fVar29 * 4) = *(undefined4 *)(*param_2 + lVar28 * 4);
      *(undefined4 *)(lVar14 + (longlong)(int)hi(param_1,0xcf) * 4) =
           *(undefined4 *)(param_2[1] + lVar28 * 4);
      fVar29 = *(float *)(lVar14 + (longlong)(int)hi(param_1,0xce) * 4);
      fVar38 = fVar29 * param_1[0x54] + param_1[0x59];
      fVar34 = fVar38 * param_1[0x5b] + param_1[0x60];
      param_1[0x59] = (fVar29 * param_1[0x55] - fVar38 * param_1[0x57]) + param_1[0x5a];
      param_1[0x5a] = fVar29 * param_1[0x56] - fVar38 * param_1[0x58];
      fVar29 = fVar34 * param_1[0x62] + param_1[0x65];
      param_1[0x60] = (fVar38 * param_1[0x5c] - fVar34 * param_1[0x5e]) + param_1[0x61];
      param_1[0x61] = fVar38 * param_1[0x5d] - fVar34 * param_1[0x5f];
      param_1[0x65] = fVar34 * param_1[99] - fVar29 * param_1[100];
      fVar39 = fVar29 * param_1[0x66] + param_1[0x6b];
      param_1[0x6b] = (fVar29 * param_1[0x67] - fVar39 * param_1[0x69]) + param_1[0x6c];
      param_1[0x6c] = fVar29 * param_1[0x68] - fVar39 * param_1[0x6a];
      fVar29 = *(float *)(*(longlong *)(param_1 + 0xca) + (longlong)(int)hi(param_1,0xfc) * 4);
      fVar35 = fVar29 * param_1[0x9a] + param_1[0x9d];
      fVar30 = fVar29 * param_1[0x9e] + param_1[0xa1];
      param_1[0x9d] = fVar29 * param_1[0x9b] - fVar35 * param_1[0x9c];
      param_1[0xa1] = fVar29 * param_1[0x9f] - fVar30 * param_1[0xa0];
      fVar34 = *(float *)(lVar14 + (longlong)(int)hi(param_1,0xd0) * 4);
      fVar40 = fVar34 * param_1[0x6d] + param_1[0x72];
      fVar38 = fVar40 * param_1[0x74] + param_1[0x79];
      param_1[0x72] = (fVar34 * param_1[0x6e] - fVar40 * param_1[0x70]) + param_1[0x73];
      param_1[0x73] = fVar34 * param_1[0x6f] - fVar40 * param_1[0x71];
      fVar34 = fVar38 * param_1[0x7b] + param_1[0x7e];
      param_1[0x79] = (fVar40 * param_1[0x75] - fVar38 * param_1[0x77]) + param_1[0x7a];
      param_1[0x7a] = fVar40 * param_1[0x76] - fVar38 * param_1[0x78];
      fVar41 = fVar34 * param_1[0x7f] + param_1[0x84];
      param_1[0x7e] = fVar38 * param_1[0x7c] - fVar34 * param_1[0x7d];
      param_1[0x84] = (fVar34 * param_1[0x80] - fVar41 * param_1[0x82]) + param_1[0x85];
      param_1[0x85] = fVar34 * param_1[0x81] - fVar41 * param_1[0x83];
      fVar34 = *(float *)(*(longlong *)(param_1 + 0xca) + (longlong)(int)hi(param_1,0xfa) * 4);
      fVar36 = fVar34 * param_1[0xa5] + param_1[0xa8];
      fVar31 = fVar34 * param_1[0xa9] + param_1[0xac];
      param_1[0xa8] = fVar34 * param_1[0xa6] - fVar36 * param_1[0xa7];
      fVar42 = hi(param_1,0xd2);
      param_1[0xac] = fVar34 * param_1[0xaa] - fVar31 * param_1[0xab];
      fVar38 = param_1[0xa4];
      fVar40 = param_1[0xa2];
      fVar32 = param_1[0xa3];
      fVar29 = fVar2 * *(float *)(lVar14 + (longlong)(int)fVar42 * 4) +
               ((((fVar29 - (fVar30 + fVar35)) * param_1[0x98] + fVar35 * param_1[0x97]) + fVar30 * param_1[0x99]) + fVar39);
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xd1) * 4) = fVar29;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xd5) * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar42 * 4) - fVar29 * fVar2;
      fVar29 = hi(param_1,0xd4);
      fVar34 = fVar2 * *(float *)(lVar14 + (longlong)(int)fVar29 * 4) +
               (fVar41 - ((fVar34 - (fVar31 + fVar36)) * fVar32 + fVar36 * fVar40 + fVar31 * fVar38)
               );
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xd3) * 4) = fVar34;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xd7) * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar29 * 4) - fVar34 * fVar2;
      fVar29 = hi(param_1,0xda);
      fVar34 = fVar1 * *(float *)(lVar14 + (longlong)(int)fVar29 * 4) +
               *(float *)(lVar14 + (longlong)(int)hi(param_1,0xd6) * 4);
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xd9) * 4) = fVar34;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xdd) * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar29 * 4) - fVar34 * fVar1;
      fVar29 = hi(param_1,0xdc);
      fVar34 = fVar1 * *(float *)(lVar14 + (longlong)(int)fVar29 * 4) +
               *(float *)(lVar14 + (longlong)(int)hi(param_1,0xd8) * 4);
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xdb) * 4) = fVar34;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xdf) * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar29 * 4) - fVar34 * fVar1;
      fVar29 = hi(param_1,0xe4);
      fVar34 = hi(param_1,0xe2);
      fVar38 = hi(param_1,0xe3);
      fVar32 = fVar12 * *(float *)(lVar14 + (longlong)(int)fVar29 * 4) +
               *(float *)(lVar14 + (longlong)(int)hi(param_1,0xde) * 4);
      fVar40 = fVar11 * *(float *)(lVar14 + (longlong)(int)fVar34 * 4) + fVar32;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xe1) * 4) = fVar40;
      *(float *)(lVar14 + (longlong)(int)fVar38 * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar34 * 4) - fVar40 * fVar11;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xe9) * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar29 * 4) - fVar32 * fVar12;
      fVar29 = hi(param_1,0xe8);
      fVar34 = hi(param_1,0xe6);
      fVar38 = hi(param_1,0xe7);
      fVar32 = fVar12 * *(float *)(lVar14 + (longlong)(int)fVar29 * 4) +
               *(float *)(lVar14 + (longlong)(int)hi(param_1,0xe0) * 4);
      fVar40 = fVar11 * *(float *)(lVar14 + (longlong)(int)fVar34 * 4) + fVar32;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xe5) * 4) = fVar40;
      *(float *)(lVar14 + (longlong)(int)fVar38 * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar34 * 4) - fVar40 * fVar11;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xeb) * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar29 * 4) - fVar32 * fVar12;
      fVar29 = param_1[0xb0] * fVar19;
      if (_DAT_18365db98 < fVar29) {
        if (fVar17 < fVar29) {
          bVar15 = false;
          fVar34 = fVar19;
          bVar23 = false;
          if (fVar29 <= fVar18) {
            fVar29 = fVar29 + fVar22;
            goto LAB_182bcd559;
          }
        }
        else {
          fVar34 = fVar17;
          bVar23 = true;
        }
        bVar15 = bVar23;
        fVar29 = fVar34 - fVar29;
      }
      else {
        bVar15 = true;
      }
LAB_182bcd559:
      fVar34 = fVar29 * fVar29;
      fVar29 = (((((_DAT_183d7b23c - fVar34 * _DAT_183d7b234) * fVar34 - _DAT_183d7b244) * fVar34 +
                 _DAT_183d7b24c) * fVar34 - _DAT_18365db04) * fVar34 + fVar16) * fVar29;
      if (!bVar15) {
        fVar29 = hfFloat(hfBits(fVar29)^uVar21);
      }
      fVar34 = param_1[0xb0] + param_1[0xb2];
      param_1[0xb0] = fVar34;
      if (fVar16 < fVar34) {
        param_1[0xb0] = fVar34 - fVar16;
      }
      _DAT_1853f43d0 = _DAT_1853f43d0 * 0x41c64e6d + 0x3039;
      dVar33 = (double)((float)(_DAT_1853f43d0 & 0x3fffffff) * _DAT_183c0e35c - fVar16);
      dVar37 = dVar33 * *(double *)(param_1 + 0xb4) + *(double *)(param_1 + 0xbe);
      *(double *)(param_1 + 0xbe) =
           (dVar33 * *(double *)(param_1 + 0xb6) - dVar37 * *(double *)(param_1 + 0xba)) +
           *(double *)(param_1 + 0xc0);
      *(double *)(param_1 + 0xc0) =
           dVar33 * *(double *)(param_1 + 0xb8) - dVar37 * *(double *)(param_1 + 0xbc);
      fVar34 = (float)dVar37;
      if (fVar16 <= (float)dVar37) {
        fVar34 = fVar16;
      }
      if (fVar34 <= fVar20) {
        fVar34 = fVar20;
      }
      fVar29 = fVar34 * param_1[0xc2] + fVar29 * param_1[0xaf];
      fVar34 = fVar29 * param_1[0xc4] + param_1[199];
      param_1[199] = fVar29 * param_1[0xc5] - fVar34 * param_1[0xc6];
      fVar29 = param_1[0xc9];
      fVar34 = fVar29 * fVar34;
      if (fVar29 <= fVar34) {
        fVar34 = fVar29;
      }
      fVar29 = hfFloat(hfBits(fVar29)^uVar21);
      fVar38 = hi(param_1,0xf2);
      if (fVar34 <= fVar29) {
        fVar34 = fVar29;
      }
      fVar29 = hi(param_1,0xf0);
      fVar40 = hi(param_1,0xf1);
      fVar32 = hi(param_1,0xef);
      fVar31 = fVar12 * *(float *)(lVar14 + (longlong)(int)fVar38 * 4) +
               *(float *)(lVar14 + (longlong)(int)hi(param_1,0xea) * 4);
      fVar35 = fVar11 * *(float *)(lVar14 + (longlong)(int)fVar29 * 4) + fVar31;
      fVar30 = (float)(int)hi(param_1,0xee) + fVar34;
      uVar26 = (uint)fVar30;
      fVar36 = (float)(int)uVar26;
      fVar42 = fVar36;
      if (fVar30 < fVar36) {
        fVar42 = fVar36 + fVar20;
      }
      uVar24 = uVar26 - 1;
      if (fVar36 <= fVar30) {
        uVar24 = uVar26;
      }
      fVar36 = *(float *)(lVar14 + (longlong)(int)(uVar24 & uVar27) * 4);
      fVar36 = (*(float *)(lVar14 + ((longlong)(int)uVar24 + 1U & (longlong)(int)uVar27) * 4) -
               fVar36) * (fVar30 - fVar42) + fVar36;
      fVar42 = fVar36 * fVar11 + fVar35;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xed) * 4) = fVar42;
      *(float *)(lVar14 + (longlong)(int)fVar32 * 4) = fVar36 - fVar42 * fVar11;
      *(float *)(lVar14 + (longlong)(int)fVar40 * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar29 * 4) - fVar35 * fVar11;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xf9) * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar38 * 4) - fVar31 * fVar12;
      fVar29 = hi(param_1,0xf8);
      fVar38 = hi(param_1,0xf6);
      fVar40 = hi(param_1,0xf7);
      fVar32 = hi(param_1,0xf5);
      fVar34 = (float)(int)hi(param_1,0xf4) - fVar34;
      fVar31 = fVar12 * *(float *)(lVar14 + (longlong)(int)fVar29 * 4) +
               *(float *)(lVar14 + (longlong)(int)hi(param_1,0xec) * 4);
      uVar26 = (uint)fVar34;
      fVar35 = fVar11 * *(float *)(lVar14 + (longlong)(int)fVar38 * 4) + fVar31;
      fVar30 = (float)(int)uVar26;
      fVar42 = fVar30;
      if (fVar34 < fVar30) {
        fVar42 = fVar30 + fVar20;
      }
      uVar24 = uVar26 - 1;
      if (fVar30 <= fVar34) {
        uVar24 = uVar26;
      }
      fVar30 = *(float *)(lVar14 + (longlong)(int)(uVar24 & uVar27) * 4);
      fVar30 = (*(float *)(lVar14 + ((longlong)(int)uVar24 + 1U & (longlong)(int)uVar27) * 4) -
               fVar30) * (fVar34 - fVar42) + fVar30;
      fVar34 = fVar30 * fVar11 + fVar35;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xf3) * 4) = fVar34;
      *(float *)(lVar14 + (longlong)(int)fVar32 * 4) = fVar30 - fVar34 * fVar11;
      fVar34 = _DAT_184d42ddc;
      *(float *)(lVar14 + (longlong)(int)fVar40 * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar38 * 4) - fVar35 * fVar11;
      *(float *)(lVar14 + (longlong)(int)hi(param_1,0xfb) * 4) =
           *(float *)(lVar14 + (longlong)(int)fVar29 * 4) - fVar31 * fVar12;
      fVar40 = *(float *)(lVar14 + (longlong)(int)hi(param_1,0xfd) * 4) * fVar34;
      fVar32 = ((*(float *)(lVar14 + (longlong)(int)hi(param_1,0xfe) * 4) * _DAT_184d42dd8 +
                *(float *)(lVar14 + (longlong)(int)hi(param_1,0xff) * 4) * fVar34) -
               *(float *)(lVar14 + (longlong)(int)hi(param_1,0x100) * 4) * _DAT_184d42dd8) +
               *(float *)(lVar14 + (longlong)(int)hi(param_1,0x101) * 4) * _DAT_183e05ae4;
      fVar38 = *(float *)(lVar14 + (longlong)(int)hi(param_1,0x102) * 4) * fVar34 +
               *(float *)(lVar14 + (longlong)(int)hi(param_1,0x103) * 4) * _DAT_184039ab0;
      fVar29 = ((*(float *)(lVar14 + (longlong)(int)hi(param_1,0x105) * 4) * fVar34 +
                *(float *)(lVar14 + (longlong)(int)hi(param_1,0x104) * 4) * _DAT_184d42dd8) -
               *(float *)(lVar14 + (longlong)(int)hi(param_1,0x106) * 4) * _DAT_184d42dd8) +
               *(float *)(lVar14 + (longlong)(int)hi(param_1,0x107) * 4) * _DAT_183e05ae4;
      *(float *)(*param_3 + lVar28 * 4) =
           (fVar32 * fVar4 + fVar40 * fVar3 + fVar38 * fVar5 + fVar29 * fVar6) * fVar13;
      *(float *)(param_3[1] + lVar28 * 4) =
           (fVar32 * fVar8 + fVar40 * fVar7 + fVar38 * fVar9 + fVar29 * fVar10) * fVar13;
      fVar29 = (float)((int)hi(param_1,0xcd) + 1U & uVar27);
      hi(param_1,0xcd) = fVar29;
      hi(param_1,0xce) = (float)((int)hi(param_1,0xce) + 1U & uVar27);
      hi(param_1,0xcf) = (float)((int)hi(param_1,0xcf) + 1U & uVar27);
      hi(param_1,0xd0) = (float)((int)hi(param_1,0xd0) + 1U & uVar27);
      hi(param_1,0xd1) = (float)((int)hi(param_1,0xd1) + 1U & uVar27);
      hi(param_1,0xd2) = (float)((int)hi(param_1,0xd2) + 1U & uVar27);
      hi(param_1,0xd3) = (float)((int)hi(param_1,0xd3) + 1U & uVar27);
      hi(param_1,0xd4) = (float)((int)hi(param_1,0xd4) + 1U & uVar27);
      hi(param_1,0xd5) = (float)((int)hi(param_1,0xd5) + 1U & uVar27);
      hi(param_1,0xd6) = (float)((int)hi(param_1,0xd6) + 1U & uVar27);
      hi(param_1,0xd7) = (float)((int)hi(param_1,0xd7) + 1U & uVar27);
      hi(param_1,0xd8) = (float)((int)hi(param_1,0xd8) + 1U & uVar27);
      hi(param_1,0xd9) = (float)((int)hi(param_1,0xd9) + 1U & uVar27);
      hi(param_1,0xda) = (float)((int)hi(param_1,0xda) + 1U & uVar27);
      hi(param_1,0xdb) = (float)((int)hi(param_1,0xdb) + 1U & uVar27);
      hi(param_1,0xdc) = (float)((int)hi(param_1,0xdc) + 1U & uVar27);
      hi(param_1,0xdd) = (float)((int)hi(param_1,0xdd) + 1U & uVar27);
      hi(param_1,0xde) = (float)((int)hi(param_1,0xde) + 1U & uVar27);
      hi(param_1,0xdf) = (float)((int)hi(param_1,0xdf) + 1U & uVar27);
      hi(param_1,0xe0) = (float)((int)hi(param_1,0xe0) + 1U & uVar27);
      hi(param_1,0xe1) = (float)((int)hi(param_1,0xe1) + 1U & uVar27);
      hi(param_1,0xe2) = (float)((int)hi(param_1,0xe2) + 1U & uVar27);
      hi(param_1,0xe3) = (float)((int)hi(param_1,0xe3) + 1U & uVar27);
      hi(param_1,0xe4) = (float)((int)hi(param_1,0xe4) + 1U & uVar27);
      hi(param_1,0xe5) = (float)((int)hi(param_1,0xe5) + 1U & uVar27);
      hi(param_1,0xe6) = (float)((int)hi(param_1,0xe6) + 1U & uVar27);
      hi(param_1,0xe7) = (float)((int)hi(param_1,0xe7) + 1U & uVar27);
      hi(param_1,0xe8) = (float)((int)hi(param_1,0xe8) + 1U & uVar27);
      hi(param_1,0xe9) = (float)((int)hi(param_1,0xe9) + 1U & uVar27);
      hi(param_1,0xea) = (float)((int)hi(param_1,0xea) + 1U & uVar27);
      hi(param_1,0xeb) = (float)((int)hi(param_1,0xeb) + 1U & uVar27);
      hi(param_1,0xec) = (float)((int)hi(param_1,0xec) + 1U & uVar27);
      hi(param_1,0xed) = (float)((int)hi(param_1,0xed) + 1U & uVar27);
      hi(param_1,0xee) = (float)((int)hi(param_1,0xee) + 1U & uVar27);
      hi(param_1,0xef) = (float)((int)hi(param_1,0xef) + 1U & uVar27);
      hi(param_1,0xf0) = (float)((int)hi(param_1,0xf0) + 1U & uVar27);
      hi(param_1,0xf1) = (float)((int)hi(param_1,0xf1) + 1U & uVar27);
      hi(param_1,0xf2) = (float)((int)hi(param_1,0xf2) + 1U & uVar27);
      hi(param_1,0xf3) = (float)((int)hi(param_1,0xf3) + 1U & uVar27);
      hi(param_1,0xf4) = (float)((int)hi(param_1,0xf4) + 1U & uVar27);
      hi(param_1,0xf5) = (float)((int)hi(param_1,0xf5) + 1U & uVar27);
      hi(param_1,0xf6) = (float)((int)hi(param_1,0xf6) + 1U & uVar27);
      hi(param_1,0xf7) = (float)((int)hi(param_1,0xf7) + 1U & uVar27);
      hi(param_1,0xf8) = (float)((int)hi(param_1,0xf8) + 1U & uVar27);
      hi(param_1,0xf9) = (float)((int)hi(param_1,0xf9) + 1U & uVar27);
      hi(param_1,0xfa) = (float)((int)hi(param_1,0xfa) + 1U & uVar27);
      hi(param_1,0xfb) = (float)((int)hi(param_1,0xfb) + 1U & uVar27);
      hi(param_1,0xfc) = (float)((int)hi(param_1,0xfc) + 1U & uVar27);
      hi(param_1,0xfd) = (float)((int)hi(param_1,0xfd) + 1U & uVar27);
      hi(param_1,0xfe) = (float)((int)hi(param_1,0xfe) + 1U & uVar27);
      hi(param_1,0xff) = (float)((int)hi(param_1,0xff) + 1U & uVar27);
      hi(param_1,0x100) = (float)((int)hi(param_1,0x100) + 1U & uVar27);
      hi(param_1,0x101) = (float)((int)hi(param_1,0x101) + 1U & uVar27);
      hi(param_1,0x102) = (float)((int)hi(param_1,0x102) + 1U & uVar27);
      hi(param_1,0x103) = (float)((int)hi(param_1,0x103) + 1U & uVar27);
      hi(param_1,0x104) = (float)((int)hi(param_1,0x104) + 1U & uVar27);
      hi(param_1,0x105) = (float)((int)hi(param_1,0x105) + 1U & uVar27);
      lVar28 = lVar28 + 1;
      hi(param_1,0x106) = (float)((int)hi(param_1,0x106) + 1U & uVar27);
      hi(param_1,0x107) = (float)((int)hi(param_1,0x107) + 1U & uVar27);
    } while (lVar28 < param_4);
  }
  return;
}
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void FUN_182bcea50(float *param_1)
{
  float fVar1;
  uint uVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  fVar1 = _DAT_18365db34;
  fVar8 = param_1[0x24] * *param_1;
  uVar2 = (int)hi(param_1,0xcc) - 1;
  fVar3 = fVar8 * _DAT_184d42d78;
  hi(param_1,0xd2) =
       (float)((int)hi(param_1,0xd1) - (int)(fVar8 * _DAT_184d42d7c + _DAT_18365db34) & uVar2);
  fVar4 = fVar8 * _DAT_184d42d5c;
  hi(param_1,0xd4) = (float)((int)hi(param_1,0xd3) - (int)(fVar3 + fVar1) & uVar2);
  fVar3 = fVar8 * _DAT_184d42d58;
  hi(param_1,0xd6) = (float)((int)hi(param_1,0xd5) - (int)(fVar4 + fVar1) & uVar2);
  fVar4 = fVar8 * _DAT_184d42d94;
  hi(param_1,0xd8) = (float)((int)hi(param_1,0xd7) - (int)(fVar3 + fVar1) & uVar2);
  fVar3 = fVar8 * _DAT_184d42d88;
  hi(param_1,0xda) = (float)((int)hi(param_1,0xd9) - (int)(fVar4 + fVar1) & uVar2);
  fVar4 = fVar8 * _DAT_184d42db0;
  hi(param_1,0xdc) = (float)((int)hi(param_1,0xdb) - (int)(fVar3 + fVar1) & uVar2);
  fVar3 = fVar8 * _DAT_184d42dc4;
  hi(param_1,0xde) = (float)((int)hi(param_1,0xdd) - (int)(fVar4 + fVar1) & uVar2);
  fVar4 = fVar8 * _DAT_184d42dcc;
  hi(param_1,0xe0) = (float)((int)hi(param_1,0xdf) - (int)(fVar3 + fVar1) & uVar2);
  hi(param_1,0xe2) = (float)((int)hi(param_1,0xe1) - (int)(fVar4 + fVar1) & uVar2);
  fVar3 = hi(param_1,0xe9);
  fVar4 = hi(param_1,0xeb);
  fVar5 = fVar8 * _DAT_184d42dd0;
  hi(param_1,0xe4) = (float)((int)hi(param_1,0xe3) - (int)(fVar8 * _DAT_184d42da0 + fVar1) & uVar2);
  fVar6 = fVar8 * _DAT_184d42d90;
  hi(param_1,0xe6) = (float)((int)hi(param_1,0xe5) - (int)(fVar5 + fVar1) & uVar2);
  fVar5 = fVar8 * _DAT_184d42d8c;
  hi(param_1,0xe8) = (float)((int)hi(param_1,0xe7) - (int)(fVar6 + fVar1) & uVar2);
  fVar6 = fVar8 * _DAT_184d42d9c;
  hi(param_1,0xea) = (float)((int)fVar3 - (int)(fVar5 + fVar1) & uVar2);
  fVar5 = fVar8 * _DAT_184d42db8;
  hi(param_1,0xec) = (float)((int)fVar4 - (int)(fVar6 + fVar1) & uVar2);
  fVar6 = fVar8 * _DAT_184d42dac;
  hi(param_1,0xee) = (float)((int)hi(param_1,0xed) - (int)(fVar5 + fVar1) & uVar2);
  fVar5 = fVar8 * _DAT_184d42db4;
  hi(param_1,0xf0) = (float)((int)hi(param_1,0xef) - (int)(fVar6 + fVar1) & uVar2);
  fVar6 = fVar8 * _DAT_184d42dc0;
  hi(param_1,0xf2) = (float)((int)hi(param_1,0xf1) - (int)(fVar5 + fVar1) & uVar2);
  fVar5 = fVar8 * _DAT_184d42da8;
  hi(param_1,0xf4) = (float)((int)hi(param_1,0xf3) - (int)(fVar6 + fVar1) & uVar2);
  hi(param_1,0xf6) = (float)((int)hi(param_1,0xf5) - (int)(fVar5 + fVar1) & uVar2);
  fVar5 = fVar8 * _DAT_184d42dc8;
  hi(param_1,0xf8) = (float)((int)hi(param_1,0xf7) - (int)(fVar8 * _DAT_184d42dbc + fVar1) & uVar2);
  fVar6 = fVar8 * _DAT_184d42d64;
  fVar5 = (float)((int)hi(param_1,0xf9) - (int)(fVar5 + fVar1) & uVar2);
  hi(param_1,0xfa) = fVar5;
  fVar7 = fVar8 * _DAT_184d42d80;
  hi(param_1,0xfc) = (float)((int)hi(param_1,0xfb) - (int)(fVar6 + fVar1) & uVar2);
  fVar6 = fVar8 * _DAT_184d42d98;
  hi(param_1,0xfd) = (float)((int)fVar3 - (int)(fVar7 + fVar1) & uVar2);
  fVar7 = fVar8 * _DAT_184d42da4;
  hi(param_1,0xfe) = (float)((int)fVar4 - (int)(fVar6 + fVar1) & uVar2);
  fVar6 = fVar8 * _DAT_184d42d84;
  hi(param_1,0xff) = (float)((int)hi(param_1,0xdf) - (int)(fVar7 + fVar1) & uVar2);
  fVar7 = fVar8 * _DAT_184d42d60;
  hi(param_1,0x100) = (float)((int)fVar3 - (int)(fVar6 + fVar1) & uVar2);
  fVar6 = fVar8 * _DAT_184d42d68;
  hi(param_1,0x101) = (float)((int)hi(param_1,0xfb) - (int)(fVar7 + fVar1) & uVar2);
  fVar7 = fVar8 * _DAT_184d42d6c;
  hi(param_1,0x102) = (float)((int)fVar4 - (int)(fVar6 + fVar1) & uVar2);
  fVar6 = fVar8 * _DAT_184d42d70;
  hi(param_1,0x103) = (float)((int)hi(param_1,0xf9) - (int)(fVar7 + fVar1) & uVar2);
  hi(param_1,0x107) = fVar5;
  fVar5 = fVar8 * _DAT_184d42d74;
  hi(param_1,0x104) = (float)((int)fVar3 - (int)(fVar6 + fVar1) & uVar2);
  hi(param_1,0x105) = (float)((int)hi(param_1,0xdd) - (int)(fVar8 * 0.0 + fVar1) & uVar2);
  hi(param_1,0x106) = (float)((int)fVar4 - (int)(fVar5 + fVar1) & uVar2);
  return;
}
/* WARNING: Possible PIC construction at 0x000182f3c608: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x000182f3c60d) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void FUN_182bceef0(longlong param_1)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  fVar1 = 0.0;
  fVar2 = *(float *)(param_1 + 0x90) * _DAT_184d42dd4;
  fVar3 = 0.0;
  fVar4 = 0.0;
  if (0.0 < *(float *)(param_1 + 0xc)) {
    fVar3 = reyfx_powf(_DAT_18365dae4,fVar2 / *(float *)(param_1 + 0xc));
  }
  if (0.0 < *(float *)(param_1 + 0x10)) {
    fVar4 = reyfx_powf(_DAT_18365dae4,fVar2 / *(float *)(param_1 + 0x10));
  }
  if (0.0 < *(float *)(param_1 + 0x14)) {
    fVar1 = reyfx_powf(_DAT_18365dae4,fVar2 / *(float *)(param_1 + 0x14));
  }
  FUN_182f3cb50(param_1 + 0x218,fVar3,fVar4,fVar1);
  FUN_182f3c5e0(param_1 + 0x25c,param_1 + 0x218);
  *(undefined4 *)(param_1 + 0x288) = *(undefined4 *)(param_1 + 0x218);
  *(undefined4 *)(param_1 + 0x28c) = *(undefined4 *)(param_1 + 0x21c);
  *(undefined4 *)(param_1 + 0x290) = *(undefined4 *)(param_1 + 0x220);
  *(undefined4 *)(param_1 + 0x294) = *(undefined4 *)(param_1 + 0x224);
  *(undefined4 *)(param_1 + 0x298) = *(undefined4 *)(param_1 + 0x228);
  *(undefined4 *)(param_1 + 0x29c) = *(undefined4 *)(param_1 + 0x22c);
  return;
}
void FUN_18284b370(longlong p,float v)
{
  float uVar1;
  float fVar2;
  float c;
  float fVar3;
  float b;
  uVar1 = HallHelper_234a560(_DAT_183dd5568,_DAT_183dd65a4,v);
  *(float *)(p + 0x48c) = uVar1;
  FUN_18284b810(ha(p));
  FUN_18284b8a0(ha(p));
  fVar2 = ((*(float *)(p + 0x48c) * _DAT_184039890 + _DAT_184039870) - _DAT_184039878) +
          *(float *)(p + 0x498) * _DAT_18403986c + 0.0;
  if (0.0 < fVar2) {
    if (_DAT_183650ce8 <= fVar2) {
      fVar2 = _DAT_183650ce8;
    }
  }
  else {
    fVar2 = 0.0;
  }
  uVar1 = HallHelper_234a580(0.f,_DAT_183672c14,fVar2);
  *(float *)(p + 0x14) = uVar1;
  c = 0.0;
  fVar3 = *(float *)(p + 0x90) * _DAT_184d42dd4;
  fVar2 = 0.0;
  b = 0.0;
  if (0.0 < *(float *)(p + 0xc)) {
    fVar2 = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(p + 0xc));
  }
  if (0.0 < *(float *)(p + 0x10)) {
    b = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(p + 0x10));
  }
  if (0.0 < *(float *)(p + 0x14)) {
    c = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(p + 0x14));
  }
  FUN_182f3cb50(ha(p + 0x218),fVar2,b,c);
  FUN_182f3c5e0(ha(p + 0x25c),ha(p + 0x218));
  *(float *)(p + 0x288) = *(float *)(p + 0x218);
  *(float *)(p + 0x28c) = *(float *)(p + 0x21c);
  *(float *)(p + 0x290) = *(float *)(p + 0x220);
  *(float *)(p + 0x294) = *(float *)(p + 0x224);
  *(float *)(p + 0x298) = *(float *)(p + 0x228);
  *(float *)(p + 0x29c) = *(float *)(p + 0x22c);
  return;
}
void FUN_18284b3c0(longlong p,float v)
{
  int iVar1;
  uint uVar2;
  float fVar3;
  float fVar4;
  fVar3 = (float)HallHelper_234a560(0,_DAT_183672c5c,v);
  fVar4 = _DAT_183650ce8;
  *(float *)(p + 0x490) = fVar3;
  fVar3 = fVar3 + 0.0 + 0.0;
  if (0.0 < fVar3) {
    if (fVar4 <= fVar3) {
      fVar3 = fVar4;
    }
  }
  else {
    fVar3 = 0.0;
  }
  fVar4 = (float)HallHelper_234a580(0,fVar4,fVar3);
  *(float *)(p + 0x50) = fVar4;
  *(float *)(p + 0x4c) = fVar4;
  FUN_181ff3340(ha(p + 0x58),(double)fVar4);
  uVar2 = *(int *)(p + 0x330) - 1;
  iVar1 = (int)(*(float *)(p + 0x4c) * *(float *)p + _DAT_18365db34);
  *(uint *)(p + 0x338) = *(int *)(p + 0x334) - iVar1 & uVar2;
  *(uint *)(p + 0x340) = *(int *)(p + 0x33c) - iVar1 & uVar2;
  return;
}
void FUN_18284b440(longlong p,float v)
{
  float fVar1;
  fVar1 = (float)HallHelper_234a560(_DAT_183b4f19c,_DAT_18365dc90,v);
  *(float *)(p + 0x494) = fVar1;
  fVar1 = (fVar1 * _DAT_18365db34 + _DAT_18365db34) - _DAT_183672ab8;
  if (0.0 < fVar1) {
    if (_DAT_183650ce8 <= fVar1) {
      fVar1 = _DAT_183650ce8;
    }
  }
  else {
    fVar1 = 0.0;
  }
  fVar1 = (float)HallHelper_234a580(_DAT_183b4f198,_DAT_183672bfc,fVar1);
  HallHelper_2bb7310(ha(p + 0xd0),fVar1);
  FUN_182bb6ec0(ha(p + 0x150),ha(p + 0xd0));
  FUN_182bb6ec0(ha(p+0x1b4),ha(p+0xd0));
  return;
}
void FUN_18284b4d0(longlong p,float v)
{
  float uVar1;
  float fVar2;
  float fVar3;
  uVar1 = HallHelper_234a560(0,_DAT_18365dbe0,v);
  *(float *)(p + 0x498) = uVar1;
  FUN_18284b810(ha(p));
  FUN_18284b8a0(ha(p));
  FUN_18284b930(ha(p));
  fVar2 = _DAT_183650ce8;
  fVar3 = *(float *)(p + 0x498) * _DAT_18365db34 + 0.0 + 0.0;
  if (0.0 < fVar3) {
    if (_DAT_183650ce8 <= fVar3) {
      fVar3 = _DAT_183650ce8;
    }
  }
  else {
    fVar3 = 0.0;
  }
  fVar3 = (float)HallHelper_234a580(0,_DAT_18365dbe0,fVar3);
  HallHelper_2bce2a0(ha(p),2,fVar3);
  fVar3 = *(float *)(p + 0x498) * _DAT_18365db34 + 0.0 + 0.0;
  if (0.0 < fVar3) {
    if (fVar2 <= fVar3) {
      fVar3 = fVar2;
    }
  }
  else {
    fVar3 = 0.0;
  }
  fVar3 = (float)HallHelper_234a580(0,_DAT_18365dbe0,fVar3);
  HallHelper_2bce2b0(ha(p),0,fVar3);
  fVar3 = reyfx_powf(*(float *)(p + 0x498),_DAT_18403989c);
  fVar3 = (_DAT_183672abc - fVar3 * _DAT_18365dafc) + 0.0;
  if (0.0 < fVar3) {
    if (fVar2 <= fVar3) {
      fVar3 = fVar2;
    }
  }
  else {
    fVar3 = 0.0;
  }
  fVar2 = (float)HallHelper_234a580(_DAT_183b4f198,_DAT_183672bfc,fVar3);
  fVar2 = nativeDecibels(fVar2);
  *(float *)(p + 0x48) = fVar2;
  return;
}
void FUN_18284b630(longlong p,float v)
{
  float fVar1;
  float v_00;
  fVar1 = (float)FUN_18234a5b0(_DAT_183672c04,_DAT_183dd65a8,v);
  v_00 = 0.0;
  *(float *)(p + 0x49c) = fVar1;
  fVar1 = fVar1 + 0.0 + 0.0;
  if (0.0 < fVar1) {
    if (_DAT_183650ce8 <= fVar1) {
      fVar1 = _DAT_183650ce8;
    }
    v_00 = (float)FUN_18234a630(_DAT_183672c04,_DAT_183dd65a8,fVar1);
  }
  HallHelper_2bb72d0(ha(p + 0xd0),v_00);
  FUN_182bb6ec0(ha(p + 0x150),ha(p + 0xd0));
  FUN_182bb6ec0(ha(p+0x1b4),ha(p+0xd0));
  return;
}
void FUN_18284b6b0(longlong p,float v)
{
  float fVar1;
  float fVar2;
  float uVar3;
  fVar2 = (float)HallHelper_234a560(0,_DAT_18365dc90,v);
  fVar1 = _DAT_183672aac;
  *(float *)(p + 0x4a0) = fVar2;
  fVar2 = (fVar2 * fVar1 + _DAT_18403988c) - _DAT_18365dafc;
  if (0.0 < fVar2) {
    if (_DAT_183650ce8 <= fVar2) {
      fVar2 = _DAT_183650ce8;
    }
  }
  else {
    fVar2 = 0.0;
  }
  uVar3 = HallHelper_234a580(fVar1,_DAT_18365dc30,fVar2);
  *(float *)(p + 0x94) = uVar3;
  return;
}
void FUN_18284b810(longlong param_1)
{
  float uVar1;
  float fVar2;
  float c;
  float fVar3;
  float b;
  fVar2 = (((*(float *)(param_1 + 0x48c) * _DAT_184039890 + _DAT_184039888) - _DAT_184039878) -
          *(float *)(param_1 + 0x498) * _DAT_184039878) + 0.0;
  if (0.0 < fVar2) {
    if (_DAT_183650ce8 <= fVar2) {
      fVar2 = _DAT_183650ce8;
    }
  }
  else {
    fVar2 = 0.0;
  }
  uVar1 = HallHelper_234a580(0,_DAT_183672c14,fVar2);
  *(float *)(param_1 + 0xc) = uVar1;
  c = 0.0;
  fVar3 = *(float *)(param_1 + 0x90) * _DAT_184d42dd4;
  fVar2 = 0.0;
  b = 0.0;
  if (0.0 < *(float *)(param_1 + 0xc)) {
    fVar2 = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(param_1 + 0xc));
  }
  if (0.0 < *(float *)(param_1 + 0x10)) {
    b = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(param_1 + 0x10));
  }
  if (0.0 < *(float *)(param_1 + 0x14)) {
    c = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(param_1 + 0x14));
  }
  FUN_182f3cb50(ha(param_1 + 0x218),fVar2,b,c);
  FUN_182f3c5e0(ha(param_1 + 0x25c),ha(param_1 + 0x218));
  *(float *)(param_1 + 0x288) = *(float *)(param_1 + 0x218);
  *(float *)(param_1 + 0x28c) = *(float *)(param_1 + 0x21c);
  *(float *)(param_1 + 0x290) = *(float *)(param_1 + 0x220);
  *(float *)(param_1 + 0x294) = *(float *)(param_1 + 0x224);
  *(float *)(param_1 + 0x298) = *(float *)(param_1 + 0x228);
  *(float *)(param_1 + 0x29c) = *(float *)(param_1 + 0x22c);
  return;
}
void FUN_18284b8a0(longlong param_1)
{
  float uVar1;
  float fVar2;
  float c;
  float fVar3;
  float b;
  fVar2 = ((*(float *)(param_1 + 0x48c) * _DAT_184039890 + _DAT_184039874) - _DAT_184039878) +
          *(float *)(param_1 + 0x498) * _DAT_18403987c + 0.0;
  if (0.0 < fVar2) {
    if (_DAT_183650ce8 <= fVar2) {
      fVar2 = _DAT_183650ce8;
    }
  }
  else {
    fVar2 = 0.0;
  }
  uVar1 = HallHelper_234a580(0,_DAT_183672c14,fVar2);
  *(float *)(param_1 + 0x10) = uVar1;
  c = 0.0;
  fVar3 = *(float *)(param_1 + 0x90) * _DAT_184d42dd4;
  fVar2 = 0.0;
  b = 0.0;
  if (0.0 < *(float *)(param_1 + 0xc)) {
    fVar2 = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(param_1 + 0xc));
  }
  if (0.0 < *(float *)(param_1 + 0x10)) {
    b = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(param_1 + 0x10));
  }
  if (0.0 < *(float *)(param_1 + 0x14)) {
    c = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(param_1 + 0x14));
  }
  FUN_182f3cb50(ha(param_1 + 0x218),fVar2,b,c);
  FUN_182f3c5e0(ha(param_1 + 0x25c),ha(param_1 + 0x218));
  *(float *)(param_1 + 0x288) = *(float *)(param_1 + 0x218);
  *(float *)(param_1 + 0x28c) = *(float *)(param_1 + 0x21c);
  *(float *)(param_1 + 0x290) = *(float *)(param_1 + 0x220);
  *(float *)(param_1 + 0x294) = *(float *)(param_1 + 0x224);
  *(float *)(param_1 + 0x298) = *(float *)(param_1 + 0x228);
  *(float *)(param_1 + 0x29c) = *(float *)(param_1 + 0x22c);
  return;
}
void FUN_18284b930(longlong param_1)
{
  float uVar1;
  float fVar2;
  float c;
  float fVar3;
  float b;
  fVar2 = ((*(float *)(param_1 + 0x48c) * _DAT_184039890 + _DAT_184039870) - _DAT_184039878) +
          *(float *)(param_1 + 0x498) * _DAT_18403986c + 0.0;
  if (0.0 < fVar2) {
    if (_DAT_183650ce8 <= fVar2) {
      fVar2 = _DAT_183650ce8;
    }
  }
  else {
    fVar2 = 0.0;
  }
  uVar1 = HallHelper_234a580(0,_DAT_183672c14,fVar2);
  *(float *)(param_1 + 0x14) = uVar1;
  c = 0.0;
  fVar3 = *(float *)(param_1 + 0x90) * _DAT_184d42dd4;
  fVar2 = 0.0;
  b = 0.0;
  if (0.0 < *(float *)(param_1 + 0xc)) {
    fVar2 = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(param_1 + 0xc));
  }
  if (0.0 < *(float *)(param_1 + 0x10)) {
    b = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(param_1 + 0x10));
  }
  if (0.0 < *(float *)(param_1 + 0x14)) {
    c = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(param_1 + 0x14));
  }
  FUN_182f3cb50(ha(param_1 + 0x218),fVar2,b,c);
  FUN_182f3c5e0(ha(param_1 + 0x25c),ha(param_1 + 0x218));
  *(float *)(param_1 + 0x288) = *(float *)(param_1 + 0x218);
  *(float *)(param_1 + 0x28c) = *(float *)(param_1 + 0x21c);
  *(float *)(param_1 + 0x290) = *(float *)(param_1 + 0x220);
  *(float *)(param_1 + 0x294) = *(float *)(param_1 + 0x224);
  *(float *)(param_1 + 0x298) = *(float *)(param_1 + 0x228);
  *(float *)(param_1 + 0x29c) = *(float *)(param_1 + 0x22c);
  return;
}
void HallHelper_2bce2a0(longlong p,int i,float v)
{
  *(float *)(p + 0x28 + (longlong)i * 4) = v;
  return;
}
void HallHelper_2bce2b0(longlong p,int i,float v)
{
  *(float *)(p + 0x38 + (longlong)i * 4) = v;
  return;
}
void FUN_182f3cb50(longlong p,float a,float b,float c)
{
  *(float *)(p + 0x38) = a;
  *(float *)(p + 0x3c) = b;
  *(float *)(p + 0x40) = c;
  FUN_182f3c630(ha(p),*(float *)(p + 0x2c),*(float *)(p + 0x30),*(float *)(p + 0x34),a,b,c);
  return;
}
void FUN_182f3c5e0(longlong p,longlong q)
{
  *(float *)p = *(float *)q;
  *(float *)(p + 4) = *(float *)(q + 4);
  *(float *)(p + 8) = *(float *)(q + 8);
  *(float *)(p + 0xc) = *(float *)(q + 0xc);
  *(float *)(p + 0x10) = *(float *)(q + 0x10);
  *(float *)(p + 0x14) = *(float *)(q + 0x14);
  return;
}
void HallHelper_2bb7310(longlong p,float v)
{
  float rate;
  float v_00;
  float fVar1;
  float fVar2;
  float afStackX_18 [2];
  float afStackX_20 [2];
  *(float *)(p + 0x70) = v;
  rate = *(float *)(p + 100);
  if (v == 0.0) {
    HallCtl_1ff5190(ha(p + 0x38),_DAT_183650ce8,0.0,0.0);
  }
  else {
    v_00 = nativeDecibels(v);
    if (v_00 < 0.0) {
      fVar2 = reyfx_sqrtf(v_00);
    }
    else {
      fVar2 = SQRT(v_00);
    }
    fVar1 = nativeDecibels(v * _DAT_18365dcfc);
    Phase90FirstDesign(afStackX_20,afStackX_18,(_DAT_183b4f174 / fVar2) * (fVar1 * v_00),fVar1 * v_00,
                       fVar2 * _DAT_183b4f174,_DAT_183650ce8,rate);
    FUN_181ff51b0(ha(p + 0x38),ha((longlong)afStackX_20),ha((longlong)afStackX_18));
  }
  return;
}
void HallHelper_2bb72d0(longlong p,float v)
{
  undefined1 auStackY_58 [32];
  undefined1 auStack_28 [8];
  undefined1 auStack_20 [16];
  ulonglong uStack_10;
  *(float *)(p + 0x68) = v;

  if (v == 0.0) {
    Satch_BQ_set(ha(p),_DAT_183650ce8,0.0,0.0,0.0,0.0);

    return;
  }
  FUN_181ff5e40(ha((longlong)auStack_20),ha((longlong)auStack_28),_DAT_183650ce8,v,_DAT_18365db34,
                *(float *)(p + 100));
  FUN_181ff2d20(ha(p),ha((longlong)auStack_20),ha((longlong)auStack_28));

  return;
}
void FUN_182bb6ec0(longlong p,longlong q){for(unsigned o:{0x1cu,0u,0x38u,0x48u})std::memcpy(reinterpret_cast<void*>(p+o),reinterpret_cast<const void*>(q+o),(o==0x38?3:5)*4);}
float HallHelper_234a560(float param_1,float param_2,float param_3)
{
  return (param_3 - param_1) / (param_2 - param_1);
}
float HallHelper_234a580(float param_1,float param_2,float param_3)
{
  return (_DAT_183650ce8 - param_3) * param_1 + param_2 * param_3;
}
float FUN_18234a5b0(float param_1,float param_2,float param_3)
{
  double dVar1;
  double dVar2;
  double dVar3;
  dVar1 = (double)func_0x000181ce12c0((double)param_1);
  dVar2 = (double)func_0x000181ce12c0((double)param_3);
  dVar3 = (double)func_0x000181ce12c0((double)param_2);
  return (float)((dVar2 - dVar1) / (dVar3 - dVar1));
}
float FUN_18234a630(float param_1,float param_2,float param_3)
{
  double dVar1;
  double dVar2;
  dVar1 = (double)func_0x000181ce12c0((double)param_1);
  dVar2 = (double)func_0x000181ce12c0((double)param_2);
  dVar1 = (double)func_0x000181ce12ae((dVar2 - dVar1) * (double)param_3 + dVar1);
  return (float)dVar1;
}
void FUN_182f3c630(longlong p,float a,float b,float c,float d,float e,float f)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  undefined1 auStackY_108 [32];
  float afStack_c8 [2];
  float uStack_c0[2]{};
  ulonglong uStack_b8;
  fVar2 = _DAT_18365dc4c;
  fVar1 = _DAT_183650ce8;

  fVar3 = b * _DAT_18365dc4c;
  if (b == 0.0) {
    HallCtl_1ff5190(ha(p + 0xc),_DAT_183650ce8,0.0,0.0);
  }
  else {
    Phase90FirstDesign((float *)uStack_c0,afStack_c8,fVar3,0.0,fVar3,_DAT_183650ce8,a);
    FUN_181ff51b0(ha(p + 0xc),ha((longlong)uStack_c0),ha((longlong)afStack_c8));
  }
  if (c == 0.0) {
    HallCtl_1ff5190(ha(p + 0x1c),fVar1,0.0,0.0);
  }
  else {
    Phase90FirstDesign((float *)uStack_c0,afStack_c8,0.0,fVar1,c * fVar2,fVar1,a);
    FUN_181ff51b0(ha(p + 0x1c),ha((longlong)uStack_c0),ha((longlong)afStack_c8));
  }
  fVar3 = c * fVar2 * fVar3;
  afStack_c8[0] = 0.0;
  afStack_c8[1] = 0.0;
  uStack_c0[0]=uStack_c0[1]=0;
  if (fVar3 < 0.0) {
    fVar3 = reyfx_sqrtf(fVar3);
  }
  else {
    fVar3 = SQRT(fVar3);
  }
  FUN_181ff53b0(ha(p + 0xc),fVar3 / a,ha((longlong)afStack_c8));
  FUN_181ff53b0(ha(p + 0x1c),fVar3 / a,ha((longlong)uStack_c0));
  fVar7 = (0.0 - afStack_c8[1]) - uStack_c0[1];
  fVar6 = (fVar1 - afStack_c8[0]) - uStack_c0[0];
  fVar4 = (uStack_c0[0] * f - uStack_c0[1] * 0.0) + (afStack_c8[0] * d - afStack_c8[1] * 0.0)
  ;
  fVar3 = uStack_c0[1] * f + uStack_c0[0] * 0.0 + afStack_c8[1] * d + afStack_c8[0] * 0.0;
  fVar5 = fVar7 * fVar7 + fVar6 * fVar6;
  fVar2 = (e * e - fVar3 * fVar3) * (fVar6 * fVar6) + (fVar6 + fVar6) * fVar7 * fVar4 * fVar3 +
          (e * e - fVar4 * fVar4) * (fVar7 * fVar7);
  if ((fVar2 < 0.0) || (fVar5 == 0.0)) {
    fVar1 = 0.0;
  }
  else {
    if (fVar2 < 0.0) {
      fVar2 = reyfx_sqrtf(fVar2);
    }
    else {
      fVar2 = SQRT(fVar2);
    }
    fVar1 = ((fVar2 - fVar4 * fVar6) - fVar3 * fVar7) * (fVar1 / fVar5);
    if (fVar1 <= 0.0) {
      fVar1 = 0.0;
    }
  }
  *(float *)p = d;
  *(float *)(p + 8) = f;
  *(float *)(p + 4) = fVar1;

  return;
}
void FUN_181ff2d20(longlong p,longlong q,longlong r)
{
  *(float *)p = *(float *)q;
  *(float *)(p + 4) = *(float *)(q + 4);
  *(float *)(p + 8) = *(float *)(q + 8);
  *(float *)(p + 0xc) = *(float *)r;
  *(float *)(p + 0x10) = *(float *)(r + 4);
  return;
}
void FUN_181ff3340(longlong p,double v)
{
  double dVar1;
  double dVar2;
  dVar1 = ((*(double *)(p + 8) + *(double *)p + *(double *)(p + 0x10)) * v) /
          (*(double *)(p + 0x18) + _DAT_183650d00 + *(double *)(p + 0x20));
  dVar2 = *(double *)(p + 0x10) * v - *(double *)(p + 0x20) * dVar1;
  *(double *)(p + 0x30) = dVar2;
  *(double *)(p + 0x28) = (*(double *)(p + 8) * v - *(double *)(p + 0x18) * dVar1) + dVar2;
  return;
}
void HallCtl_1ff5190(longlong p,float a,float b,float c)
{
  *(float *)p = a;
  *(float *)(p + 4) = b;
  *(float *)(p + 8) = c;
  return;
}
void FUN_181ff51b0(longlong p,longlong q,longlong r)
{
  *(float *)p = *(float *)q;
  *(float *)(p + 4) = *(float *)(q + 4);
  *(float *)(p + 8) = *(float *)r;
  return;
}
void FUN_181ff5e40(longlong p,longlong q,float a,float b,float c,float d)
{
  bool bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  fVar4 = (b * _DAT_18365dc4c) / d;
  fVar2 = fVar4;
  if (_DAT_18365db98 < fVar4) {
    if (fVar4 <= _DAT_18365dc08) {
      bVar1 = false;
      fVar2 = _DAT_18365dc08 - fVar4;
      goto LAB_181ff5eb8;
    }
    if (fVar4 <= _DAT_18365dc2c) {
      bVar1 = false;
      fVar2 = fVar4 - _DAT_18365dc08;
      goto LAB_181ff5eb8;
    }
    fVar2 = _DAT_18365dc4c - fVar4;
  }
  bVar1 = true;
LAB_181ff5eb8:
  fVar2 = fVar2 * fVar2;
  fVar2 = ((((_DAT_183d7b240 - fVar2 * _DAT_183d7b238) * fVar2 - _DAT_183d7b248) * fVar2 +
           _DAT_183d7b250) * fVar2 - _DAT_18365db34) * fVar2 + _DAT_183650ce8;
  if (!bVar1) {
    fVar2 = hfFloat(hfBits(fVar2)^_DAT_18365de00);
  }
  if (_DAT_18365db98 < fVar4) {
    if (_DAT_18365dc08 < fVar4) {
      bVar1 = false;
      if (_DAT_18365dc2c < fVar4) {
        fVar4 = _DAT_18365dc4c - fVar4;
      }
      else {
        fVar4 = fVar4 - _DAT_18365dc08;
      }
    }
    else {
      fVar4 = _DAT_18365dc08 - fVar4;
      bVar1 = true;
    }
  }
  else {
    bVar1 = true;
  }
  fVar3 = fVar4 * fVar4;
  fVar4 = (((((_DAT_183d7b23c - fVar3 * _DAT_183d7b234) * fVar3 - _DAT_183d7b244) * fVar3 +
            _DAT_183d7b24c) * fVar3 - _DAT_18365db04) * fVar3 + _DAT_183650ce8) * fVar4;
  if (!bVar1) {
    fVar4 = hfFloat(hfBits(fVar4)^_DAT_18365de00);
  }
  fVar5 = fVar2 * _DAT_183672c74;
  fVar4 = fVar4 / (c + c);
  fVar3 = hfFloat(hfBits((fVar2 + _DAT_183650ce8))^_DAT_18365de00) * a;
  fVar6 = _DAT_183650ce8 - fVar4;
  fVar4 = _DAT_183650ce8 / (fVar4 + _DAT_183650ce8);
  fVar2 = hfFloat(hfBits(fVar3)^_DAT_18365de00) * _DAT_18365db34 * fVar4;
  *(float *)p = fVar2;
  *(float *)(p + 8) = fVar2;
  *(float *)(p + 4) = fVar4 * fVar3;
  *(float *)(q + 4) = fVar6 * fVar4;
  *(float *)q = fVar5 * fVar4;
  return;
}
void FUN_182f3c2b0(longlong param_1)
{
  FUN_181ff5140(ha(param_1 + 0xc));
  *(float *)(param_1 + 0x28) = 0;
  return;
}
void FUN_181ff53b0(longlong p,float v,longlong out)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  fVar1 = reyfx_cosf(v);
  fVar2 = reyfx_sinf(v);
  fVar6 = fVar1 + *(float *)(p + 8);
  fVar4 = fVar2 + 0.0;
  fVar5 = (*(float *)p * fVar1 - fVar2 * 0.0) + *(float *)(p + 4);
  fVar1 = *(float *)p * fVar2 + fVar1 * 0.0 + 0.0;
  if ((hfBits(ABS(fVar6)) < 0x7f800001) && (hfBits(ABS(fVar4)) < 0x7f800001)) {
    if (hfFloat(hfBits(fVar6)&_DAT_183650d40) <= hfFloat(hfBits(fVar4)&_DAT_183650d40)) {
      if (fVar4 != 0.0) {
        fVar2 = fVar6 / fVar4;
        fVar4 = fVar2 * fVar6 + fVar4;
        if ((hfBits(ABS(fVar4)) < 0x7f800001) && (fVar4 != 0.0)) {
          fVar3 = (fVar5 * fVar2 + fVar1) / fVar4;
          fVar4 = (fVar1 * fVar2 - fVar5) / fVar4;
          goto LAB_181ff5516;
        }
      }
    }
    else {
      fVar2 = fVar4 / fVar6;
      fVar6 = fVar4 * fVar2 + fVar6;
      if ((hfBits(ABS(fVar6)) < 0x7f800001) && (fVar6 != 0.0)) {
        fVar3 = (fVar1 * fVar2 + fVar5) / fVar6;
        fVar4 = (fVar1 - fVar5 * fVar2) / fVar6;
        goto LAB_181ff5516;
      }
    }
  }
  fVar3 = _DAT_183d7b22c;
  fVar4 = _DAT_183d7b22c;
LAB_181ff5516:
  *(ulonglong *)out = CONCAT44(fVar4,fVar3);
  return;
}
void FUN_181ff5140(longlong p)
{
  *(float *)(p + 0xc) = 0;
  return;
}
void Satch_BQ_set(longlong p,float b0,float b1,float b2,float a1,float a2)
{
  *(float *)p = b0;
  *(float *)(p + 0x10) = a2;
  *(float *)(p + 4) = b1;
  *(float *)(p + 8) = b2;
  *(float *)(p + 0xc) = a1;
  return;
}
void Phase90FirstDesign(float *b,float *a,float c0,float c1,float d0,float d1,float rate)
{
  float fVar1;
  float fVar2;
  float fVar3;
  fVar2 = (rate + rate) * c1;
  fVar3 = (rate + rate) * d1;
  fVar1 = _DAT_183650ce8 / (fVar3 + d0);
  *b = (fVar2 + c0) * fVar1;
  b[1] = (c0 - fVar2) * fVar1;
  *a = (d0 - fVar3) * fVar1;
  return;
}
void Plate_284c530(float *param_1)
{
  float c;
  float fVar1;
  float a;
  float b;
  plateMemset(ha(*(undefined8 *)(param_1 + 0xa8)),0,ha((longlong)(int)hi(param_1,0xaa) << 2));
  FUN_182ea2d00(ha(param_1 + 100));
  FUN_182bb6e10(ha(param_1 + 0x4a));
  FUN_182f3c2b0(ha(param_1 + 0x91));
  FUN_182f3c2b0(ha(param_1 + 0x9c));
  param_1[10] = param_1[0xb];
  FUN_181ff3340(ha((longlong)(param_1 + 0xc)),(double)param_1[0xb]);
  param_1[0x1a] = param_1[0x1b];
  FUN_181ff3340(ha((longlong)(param_1 + 0x1c)),(double)param_1[0x1b]);
  hi(param_1,0xac) =
       (float)((int)hi(param_1,0xab) - (int)(param_1[10] * *param_1 + _DAT_18365db34) &
              (int)hi(param_1,0xaa) - 1U);
  Plate_2bd1da0(param_1);
  c = 0.0;
  fVar1 = param_1[0x1a] * _DAT_184d4407c;
  a = 0.0;
  b = 0.0;
  if (0.0 < param_1[3]) {
    a = reyfx_powf(_DAT_18365dae4,fVar1 / param_1[3]);
  }
  if (0.0 < param_1[4]) {
    b = reyfx_powf(_DAT_18365dae4,fVar1 / param_1[4]);
  }
  if (0.0 < param_1[5]) {
    c = reyfx_powf(_DAT_18365dae4,fVar1 / param_1[5]);
  }
  FUN_182f3cb50(ha((longlong)(param_1 + 0x80)),a,b,c);
  FUN_182f3c5e0(ha((longlong)(param_1 + 0x91)),ha((longlong)(param_1 + 0x80)));
  param_1[0x9c] = param_1[0x80];
  param_1[0x9d] = param_1[0x81];
  param_1[0x9e] = param_1[0x82];
  param_1[0x9f] = param_1[0x83];
  param_1[0xa0] = param_1[0x84];
  param_1[0xa1] = param_1[0x85];
  return;
}
void Plate_284c550(longlong p,float v)
{
  float fVar1;
  float uVar2;
  float in_XMM3_Da;
  float unaff_XMM6_Da;
  float c;
  float unaff_XMM6_Db;
  float unaff_XMM6_Dc;
  float unaff_XMM6_Dd;
  float unaff_XMM7_Da;
  float fVar3;
  float unaff_XMM7_Db;
  float unaff_XMM7_Dc;
  float unaff_XMM7_Dd;
  float fVar4;
  fVar1 = (float)HallHelper_234a560(_DAT_18390dda4,_DAT_183dd6f18,v);
  fVar4 = _DAT_183650ce8;
  *(float *)(p + 0x38c) = fVar1;
  fVar1 = (fVar1 * _DAT_183faffe4 + 0.0) - _DAT_183672a8c;
  if (0.0 < fVar1) {
    if (fVar4 <= fVar1) {
      fVar1 = fVar4;
    }
  }
  else {
    fVar1 = 0.0;
  }
  fVar1 = (float)HallHelper_234a580(0,_DAT_183672c14,fVar1);
  Plate_2bd1690(ha(p),fVar1);
  fVar1 = (*(float *)(p + 0x38c) * _DAT_183faffe4 + _DAT_184039cd8) - _DAT_183672a8c;
  if (0.0 < fVar1) {
    if (fVar4 <= fVar1) {
      fVar1 = fVar4;
    }
  }
  else {
    fVar1 = 0.0;
  }
  fVar1 = (float)HallHelper_234a580(0,_DAT_183672c14,fVar1);
  Plate_2bd16a0(ha(p),fVar1);
  fVar1 = (*(float *)(p + 0x38c) * _DAT_183faffe4 + _DAT_184039cd4) - _DAT_183672a8c;
  if (0.0 < fVar1) {
    if (fVar4 <= fVar1) {
      fVar1 = fVar4;
    }
  }
  else {
    fVar1 = 0.0;
  }
  uVar2 = HallHelper_234a580(0,_DAT_183672c14,fVar1);
  *(float *)(p + 0x14) = uVar2;
  c = 0.0;
  fVar3 = *(float *)(p + 0x68) * _DAT_184d4407c;
  fVar4 = 0.0;
  fVar1 = 0.0;
  if (0.0 < *(float *)(p + 0xc)) {
    fVar4 = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(p + 0xc));
  }
  if (0.0 < *(float *)(p + 0x10)) {
    fVar1 = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(p + 0x10));
  }
  if (0.0 < *(float *)(p + 0x14)) {
    c = reyfx_powf(_DAT_18365dae4,fVar3 / *(float *)(p + 0x14));
  }
  FUN_182f3cb50(ha(p + 0x200),fVar4,fVar1,c);
  FUN_182f3c5e0(ha(p + 0x244),ha(p + 0x200));
  *(float *)(p + 0x270) = *(float *)(p + 0x200);
  *(float *)(p + 0x274) = *(float *)(p + 0x204);
  *(float *)(p + 0x278) = *(float *)(p + 0x208);
  *(float *)(p + 0x27c) = *(float *)(p + 0x20c);
  *(float *)(p + 0x280) = *(float *)(p + 0x210);
  *(float *)(p + 0x284) = *(float *)(p + 0x214);
  return;
}
void Plate_284c690(longlong p,float v)
{
  float fVar1;
  float fVar2;
  fVar1 = (float)HallHelper_234a560(0,_DAT_183672c5c,v);
  fVar2 = _DAT_183650ce8;
  *(float *)(p + 0x390) = fVar1;
  fVar1 = fVar1 + 0.0 + 0.0;
  if (0.0 < fVar1) {
    if (fVar2 <= fVar1) {
      fVar1 = fVar2;
    }
  }
  else {
    fVar1 = 0.0;
  }
  fVar2 = (float)HallHelper_234a580(0,fVar2,fVar1);
  *(float *)(p + 0x2c) = fVar2;
  *(float *)(p + 0x28) = fVar2;
  FUN_181ff3340(ha(p + 0x30),(double)fVar2);
  *(uint *)(p + 0x2b0) =
       *(int *)(p + 0x2ac) - (int)(*(float *)(p + 0x28) * *(float *)p + _DAT_18365db34) &
       *(int *)(p + 0x2a8) - 1U;
  return;
}
void Plate_284c710(longlong p,float v)
{
  float fVar1;
  float fVar2;
  fVar1 = (float)HallHelper_234a560(_DAT_183b4f19c,_DAT_18365dc90,v);
  fVar2 = _DAT_183650ce8;
  *(float *)(p + 0x394) = fVar1;
  fVar1 = (fVar1 * _DAT_18365db54 + _DAT_18365db34) - _DAT_18365db1c;
  if (0.0 < fVar1) {
    if (fVar2 <= fVar1) {
      fVar1 = fVar2;
    }
  }
  else {
    fVar1 = 0.0;
  }
  fVar1 = (float)HallHelper_234a580(_DAT_183b4f198,_DAT_183672bfc,fVar1);
  Plate_2bd17a0(ha(p),fVar1);
  fVar1 = (*(float *)(p + 0x394) * _DAT_18365dafc + _DAT_184039ce0) - _DAT_18365dafc;
  if (0.0 < fVar1) {
    if (fVar2 <= fVar1) {
      fVar1 = fVar2;
    }
  }
  else {
    fVar1 = 0.0;
  }
  fVar2 = (float)HallHelper_234a580(_DAT_183b4f198,_DAT_183672bfc,fVar1);
  fVar2 = nativeDecibels(fVar2);
  *(float *)(p + 0x29c) = fVar2;
  return;
}
void Plate_284c810(longlong p,float v)
{
  float fVar1;
  float fVar2;
  float uVar3;
  fVar2 = (float)HallHelper_234a560(0,_DAT_18365dc90,v);
  fVar1 = _DAT_183650ce8;
  *(float *)(p + 0x398) = fVar2;
  fVar2 = fVar2 * _DAT_18365db34 + 0.0 + 0.0;
  if (0.0 < fVar2) {
    if (fVar1 <= fVar2) {
      fVar2 = fVar1;
    }
  }
  else {
    fVar2 = 0.0;
  }
  uVar3 = HallHelper_234a580(0,fVar1,fVar2);
  *(float *)(p + 0x194) = uVar3;
  return;
}
void Plate_284c890(longlong p,float v)
{
  float fVar1;
  float v_00;
  fVar1 = (float)FUN_18234a5b0(_DAT_183672c04,_DAT_183dd65a8,v);
  v_00 = 0.0;
  *(float *)(p + 0x39c) = fVar1;
  fVar1 = fVar1 + 0.0 + 0.0;
  if (0.0 < fVar1) {
    if (_DAT_183650ce8 <= fVar1) {
      fVar1 = _DAT_183650ce8;
    }
    v_00 = (float)FUN_18234a630(_DAT_183672c04,_DAT_183dd65a8,fVar1);
  }
  HallHelper_2bb72d0(ha(p + 0xa8),v_00);
  FUN_182bb6ec0(ha(p+0x128),ha(p+0xa8));return;}
void Plate_284c910(longlong p,float v)
{
  float fVar1;
  float uVar2;
  fVar1 = (float)HallHelper_234a560(0,_DAT_18365dc90,v);
  *(float *)(p + 0x3a0) = fVar1;
  fVar1 = fVar1 * _DAT_183e05ae4 + _DAT_18365dafc + 0.0;
  if (0.0 < fVar1) {
    if (_DAT_183650ce8 <= fVar1) {
      fVar1 = _DAT_183650ce8;
    }
  }
  else {
    fVar1 = 0.0;
  }
  uVar2 = HallHelper_234a580(_DAT_183672aac,_DAT_18365dc30,fVar1);
  *(float *)(p + 0x6c) = uVar2;
  return;
}
void Plate_2bd1690(longlong p,float v)
{
  float c;
  float fVar1;
  float a;
  float b;
  *(float *)(p + 0xc) = v;
  c = 0.0;
  fVar1 = *(float *)(p + 0x68) * _DAT_184d4407c;
  a = 0.0;
  b = 0.0;
  if (0.0 < *(float *)(p + 0xc)) {
    a = reyfx_powf(_DAT_18365dae4,fVar1 / *(float *)(p + 0xc));
  }
  if (0.0 < *(float *)(p + 0x10)) {
    b = reyfx_powf(_DAT_18365dae4,fVar1 / *(float *)(p + 0x10));
  }
  if (0.0 < *(float *)(p + 0x14)) {
    c = reyfx_powf(_DAT_18365dae4,fVar1 / *(float *)(p + 0x14));
  }
  FUN_182f3cb50(ha(p + 0x200),a,b,c);
  FUN_182f3c5e0(ha(p + 0x244),ha(p + 0x200));
  *(float *)(p + 0x270) = *(float *)(p + 0x200);
  *(float *)(p + 0x274) = *(float *)(p + 0x204);
  *(float *)(p + 0x278) = *(float *)(p + 0x208);
  *(float *)(p + 0x27c) = *(float *)(p + 0x20c);
  *(float *)(p + 0x280) = *(float *)(p + 0x210);
  *(float *)(p + 0x284) = *(float *)(p + 0x214);
  return;
}
void Plate_2bd16a0(longlong p,float v)
{
  float c;
  float fVar1;
  float a;
  float b;
  *(float *)(p + 0x10) = v;
  c = 0.0;
  fVar1 = *(float *)(p + 0x68) * _DAT_184d4407c;
  a = 0.0;
  b = 0.0;
  if (0.0 < *(float *)(p + 0xc)) {
    a = reyfx_powf(_DAT_18365dae4,fVar1 / *(float *)(p + 0xc));
  }
  if (0.0 < *(float *)(p + 0x10)) {
    b = reyfx_powf(_DAT_18365dae4,fVar1 / *(float *)(p + 0x10));
  }
  if (0.0 < *(float *)(p + 0x14)) {
    c = reyfx_powf(_DAT_18365dae4,fVar1 / *(float *)(p + 0x14));
  }
  FUN_182f3cb50(ha(p + 0x200),a,b,c);
  FUN_182f3c5e0(ha(p + 0x244),ha(p + 0x200));
  *(float *)(p + 0x270) = *(float *)(p + 0x200);
  *(float *)(p + 0x274) = *(float *)(p + 0x204);
  *(float *)(p + 0x278) = *(float *)(p + 0x208);
  *(float *)(p + 0x27c) = *(float *)(p + 0x20c);
  *(float *)(p + 0x280) = *(float *)(p + 0x210);
  *(float *)(p + 0x284) = *(float *)(p + 0x214);
  return;
}
void Plate_2bd17a0(longlong p,float v)
{
  HallHelper_2bb7310(ha(p + 0xa8),v);
  FUN_182bb6ec0(ha(p+0x128),ha(p+0xa8));return;}
void Plate_2bd1da0(float *param_1)
{
  float fVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  fVar3 = _DAT_18365db34;
  fVar11 = param_1[0x1a] * *param_1;
  uVar4 = (int)hi(param_1,0xaa) - 1;
  fVar9 = hi(param_1,0xb9);
  fVar1 = hi(param_1,0xbb);
  fVar10 = hi(param_1,0xbd);
  fVar5 = fVar11 * _DAT_184d44014;
  hi(param_1,0xae) =
       (float)((int)hi(param_1,0xad) - (int)(fVar11 * _DAT_184d4401c + _DAT_18365db34) & uVar4);
  fVar6 = fVar11 * _DAT_184d44034;
  hi(param_1,0xb0) = (float)((int)hi(param_1,0xaf) - (int)(fVar5 + fVar3) & uVar4);
  fVar5 = fVar11 * _DAT_184d44028;
  hi(param_1,0xb2) = (float)((int)hi(param_1,0xb1) - (int)(fVar6 + fVar3) & uVar4);
  fVar6 = fVar11 * _DAT_184d44038;
  hi(param_1,0xb4) = (float)((int)hi(param_1,0xb3) - (int)(fVar5 + fVar3) & uVar4);
  fVar5 = fVar11 * _DAT_184d4403c;
  hi(param_1,0xb6) = (float)((int)hi(param_1,0xb5) - (int)(fVar6 + fVar3) & uVar4);
  fVar6 = fVar11 * _DAT_184d44078;
  hi(param_1,0xb8) = (float)((int)hi(param_1,0xb7) - (int)(fVar5 + fVar3) & uVar4);
  fVar5 = fVar11 * _DAT_184d44074;
  hi(param_1,0xba) = (float)((int)fVar9 - (int)(fVar6 + fVar3) & uVar4);
  fVar6 = fVar11 * _DAT_184d44048;
  hi(param_1,0xbc) = (float)((int)fVar1 - (int)(fVar5 + fVar3) & uVar4);
  hi(param_1,0xbe) = (float)((int)fVar10 - (int)(fVar6 + fVar3) & uVar4);
  fVar5 = hi(param_1,0xbf);
  fVar6 = hi(param_1,0xc1);
  fVar2 = hi(param_1,0xc3);
  fVar7 = fVar11 * _DAT_184d44070;
  hi(param_1,0xc0) = (float)((int)fVar5 - (int)(fVar11 * _DAT_184d4405c + fVar3) & uVar4);
  fVar8 = fVar11 * _DAT_184d44068;
  hi(param_1,0xc2) = (float)((int)fVar6 - (int)(fVar7 + fVar3) & uVar4);
  fVar7 = fVar11 * _DAT_184d44024;
  hi(param_1,0xc4) = (float)((int)fVar2 - (int)(fVar8 + fVar3) & uVar4);
  fVar8 = fVar11 * _DAT_184d44064;
  hi(param_1,0xc5) = (float)((int)fVar1 - (int)(fVar7 + fVar3) & uVar4);
  fVar7 = fVar11 * _DAT_184d4404c;
  hi(param_1,0xc6) = (float)((int)fVar1 - (int)(fVar8 + fVar3) & uVar4);
  fVar8 = fVar11 * _DAT_184d44054;
  hi(param_1,199) = (float)((int)fVar5 - (int)(fVar7 + fVar3) & uVar4);
  fVar7 = fVar11 * _DAT_184d44050;
  hi(param_1,200) = (float)((int)fVar2 - (int)(fVar8 + fVar3) & uVar4);
  fVar8 = fVar11 * _DAT_184d44020;
  hi(param_1,0xc9) = (float)((int)fVar9 - (int)(fVar7 + fVar3) & uVar4);
  fVar7 = fVar11 * _DAT_184d44040;
  hi(param_1,0xca) = (float)((int)fVar10 - (int)(fVar8 + fVar3) & uVar4);
  fVar8 = fVar11 * _DAT_184d44030;
  hi(param_1,0xcb) = (float)((int)fVar6 - (int)(fVar7 + fVar3) & uVar4);
  fVar7 = fVar11 * _DAT_184d4406c;
  hi(param_1,0xcc) = (float)((int)fVar9 - (int)(fVar8 + fVar3) & uVar4);
  fVar8 = fVar11 * _DAT_184d44044;
  hi(param_1,0xcd) = (float)((int)fVar9 - (int)(fVar7 + fVar3) & uVar4);
  fVar9 = fVar11 * _DAT_184d44060;
  hi(param_1,0xce) = (float)((int)fVar10 - (int)(fVar8 + fVar3) & uVar4);
  fVar10 = fVar11 * _DAT_184d44058;
  hi(param_1,0xcf) = (float)((int)fVar6 - (int)(fVar9 + fVar3) & uVar4);
  fVar9 = fVar11 * _DAT_184d44018;
  fVar11 = fVar11 * _DAT_184d4402c;
  hi(param_1,0xd0) = (float)((int)fVar1 - (int)(fVar10 + fVar3) & uVar4);
  hi(param_1,0xd1) = (float)((int)fVar5 - (int)(fVar11 + fVar3) & uVar4);
  hi(param_1,0xd2) = (float)((int)fVar2 - (int)(fVar9 + fVar3) & uVar4);
  return;
}
void Plate_2bd2150(longlong param_1)
{
  float c;
  float fVar1;
  float a;
  float b;
  c = 0.0;
  fVar1 = *(float *)(param_1 + 0x68) * _DAT_184d4407c;
  a = 0.0;
  b = 0.0;
  if (0.0 < *(float *)(param_1 + 0xc)) {
    a = reyfx_powf(_DAT_18365dae4,fVar1 / *(float *)(param_1 + 0xc));
  }
  if (0.0 < *(float *)(param_1 + 0x10)) {
    b = reyfx_powf(_DAT_18365dae4,fVar1 / *(float *)(param_1 + 0x10));
  }
  if (0.0 < *(float *)(param_1 + 0x14)) {
    c = reyfx_powf(_DAT_18365dae4,fVar1 / *(float *)(param_1 + 0x14));
  }
  FUN_182f3cb50(ha(param_1 + 0x200),a,b,c);
  FUN_182f3c5e0(ha(param_1 + 0x244),ha(param_1 + 0x200));
  *(float *)(param_1 + 0x270) = *(float *)(param_1 + 0x200);
  *(float *)(param_1 + 0x274) = *(float *)(param_1 + 0x204);
  *(float *)(param_1 + 0x278) = *(float *)(param_1 + 0x208);
  *(float *)(param_1 + 0x27c) = *(float *)(param_1 + 0x20c);
  *(float *)(param_1 + 0x280) = *(float *)(param_1 + 0x210);
  *(float *)(param_1 + 0x284) = *(float *)(param_1 + 0x214);
  return;
}
void Plate_2bd0800(float *param_1,longlong *param_2,longlong *param_3,int param_4)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  longlong lVar6;
  bool bVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  uint uVar13;
  bool bVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  longlong lVar18;
  float fVar19;
  float fVar20;
  double dVar21;
  float fVar22;
  double dVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  uVar13 = _DAT_18365de00;
  fVar12 = _DAT_18365dd00;
  fVar11 = _DAT_18365dc4c;
  fVar10 = _DAT_18365dc08;
  fVar9 = _DAT_18365db34;
  fVar8 = _DAT_183650ce8;
  fVar1 = param_1[9];
  uVar17 = (int)hi(param_1,0xaa) - 1;
  fVar2 = param_1[0xa7];
  lVar6 = *(longlong *)(param_1 + 0xa8);
  fVar3 = param_1[6];
  fVar4 = param_1[7];
  fVar5 = param_1[8];
  if (0 < param_4) {
    fVar20 = hi(param_1,0xab);
    lVar18 = 0;
    do {
      if (param_1[10] != param_1[0xb]) {
        dVar23 = (double)param_1[0xb];
        dVar21 = dVar23 * *(double *)(param_1 + 0xc) + *(double *)(param_1 + 0x16);
        *(double *)(param_1 + 0x16) =
             (dVar23 * *(double *)(param_1 + 0xe) - dVar21 * *(double *)(param_1 + 0x12)) +
             *(double *)(param_1 + 0x18);
        *(double *)(param_1 + 0x18) =
             dVar23 * *(double *)(param_1 + 0x10) - dVar21 * *(double *)(param_1 + 0x14);
        param_1[10] = (float)dVar21;
        fVar20 = hi(param_1,0xab);
        hi(param_1,0xac) =
             (float)((int)fVar20 - (int)((float)dVar21 * *param_1 + fVar9) & (int)hi(param_1,0xaa) - 1U
                    );
      }
      if (param_1[0x1a] != param_1[0x1b]) {
        dVar23 = (double)param_1[0x1b];
        dVar21 = dVar23 * *(double *)(param_1 + 0x1c) + *(double *)(param_1 + 0x26);
        *(double *)(param_1 + 0x26) =
             (dVar23 * *(double *)(param_1 + 0x1e) - dVar21 * *(double *)(param_1 + 0x22)) +
             *(double *)(param_1 + 0x28);
        param_1[0x1a] = (float)dVar21;
        *(double *)(param_1 + 0x28) =
             dVar23 * *(double *)(param_1 + 0x20) - dVar21 * *(double *)(param_1 + 0x24);
        Plate_2bd1da0(param_1);
        Plate_2bd2150(ha(param_1));
        fVar20 = hi(param_1,0xab);
      }
      fVar19 = (*(float *)(param_2[1] + lVar18 * 4) + *(float *)(*param_2 + lVar18 * 4)) * fVar9;
      fVar24 = fVar19 * param_1[0x4a] + param_1[0x4f];
      fVar22 = fVar24 * param_1[0x51] + param_1[0x56];
      param_1[0x4f] = (fVar19 * param_1[0x4b] - fVar24 * param_1[0x4d]) + param_1[0x50];
      param_1[0x50] = fVar19 * param_1[0x4c] - fVar24 * param_1[0x4e];
      param_1[0x56] = (fVar24 * param_1[0x52] - fVar22 * param_1[0x54]) + param_1[0x57];
      param_1[0x57] = fVar24 * param_1[0x53] - fVar22 * param_1[0x55];
      fVar24 = fVar22 * param_1[0x58] + param_1[0x5b];
      fVar19 = fVar24 * param_1[0x5c] + param_1[0x61];
      param_1[0x5b] = fVar22 * param_1[0x59] - fVar24 * param_1[0x5a];
      param_1[0x61] = (fVar24 * param_1[0x5d] - fVar19 * param_1[0x5f]) + param_1[0x62];
      param_1[0x62] = fVar24 * param_1[0x5e] - fVar19 * param_1[0x60];
      *(float *)(lVar6 + (longlong)(int)fVar20 * 4) = fVar19;
      fVar20 = hi(param_1,0xae);
      fVar22 = *(float *)(lVar6 + (longlong)(int)hi(param_1,0xac) * 4) -
               fVar3 * *(float *)(lVar6 + (longlong)(int)fVar20 * 4);
      *(float *)(lVar6 + (longlong)(int)hi(param_1,0xad) * 4) = fVar22;
      fVar19 = hi(param_1,0xb0);
      fVar22 = (fVar22 * fVar3 + *(float *)(lVar6 + (longlong)(int)fVar20 * 4)) -
               fVar3 * *(float *)(lVar6 + (longlong)(int)fVar19 * 4);
      *(float *)(lVar6 + (longlong)(int)hi(param_1,0xaf) * 4) = fVar22;
      fVar20 = hi(param_1,0xb2);
      fVar22 = (fVar22 * fVar3 + *(float *)(lVar6 + (longlong)(int)fVar19 * 4)) -
               fVar4 * *(float *)(lVar6 + (longlong)(int)fVar20 * 4);
      *(float *)(lVar6 + (longlong)(int)hi(param_1,0xb1) * 4) = fVar22;
      fVar19 = hi(param_1,0xb4);
      fVar22 = (fVar22 * fVar4 + *(float *)(lVar6 + (longlong)(int)fVar20 * 4)) -
               fVar4 * *(float *)(lVar6 + (longlong)(int)fVar19 * 4);
      *(float *)(lVar6 + (longlong)(int)hi(param_1,0xb3) * 4) = fVar22;
      fVar20 = param_1[0x66] * fVar11;
      fVar19 = fVar22 * fVar4 + *(float *)(lVar6 + (longlong)(int)fVar19 * 4);
      if (_DAT_18365db98 < fVar20) {
        if (fVar10 < fVar20) {
          bVar7 = false;
          fVar22 = fVar11;
          bVar14 = false;
          if (fVar20 <= _DAT_18365dc2c) {
            fVar20 = fVar20 + _DAT_183dfe028;
            goto LAB_182bd0c65;
          }
        }
        else {
          fVar22 = fVar10;
          bVar14 = true;
        }
        bVar7 = bVar14;
        fVar20 = fVar22 - fVar20;
      }
      else {
        bVar7 = true;
      }
LAB_182bd0c65:
      fVar22 = fVar20 * fVar20;
      fVar20 = (((((_DAT_183d7b23c - fVar22 * _DAT_183d7b234) * fVar22 - _DAT_183d7b244) * fVar22 +
                 _DAT_183d7b24c) * fVar22 - _DAT_18365db04) * fVar22 + fVar8) * fVar20;
      if (!bVar7) {
        fVar20 = hfFloat(hfBits(fVar20)^uVar13);
      }
      fVar22 = param_1[0x66] + param_1[0x68];
      param_1[0x66] = fVar22;
      if (fVar8 < fVar22) {
        param_1[0x66] = fVar22 - fVar8;
      }
      _DAT_1853f43d0 = _DAT_1853f43d0 * 0x41c64e6d + 0x3039;
      dVar21 = (double)((float)(_DAT_1853f43d0 & 0x3fffffff) * _DAT_183c0e35c - fVar8);
      dVar23 = dVar21 * *(double *)(param_1 + 0x6a) + *(double *)(param_1 + 0x74);
      *(double *)(param_1 + 0x74) =
           (dVar21 * *(double *)(param_1 + 0x6c) - dVar23 * *(double *)(param_1 + 0x70)) +
           *(double *)(param_1 + 0x76);
      fVar22 = (float)dVar23;
      *(double *)(param_1 + 0x76) =
           dVar21 * *(double *)(param_1 + 0x6e) - dVar23 * *(double *)(param_1 + 0x72);
      if (fVar22 < fVar8) {
        if (fVar22 <= fVar12) {
          fVar22 = fVar12;
        }
      }
      else {
        fVar22 = fVar8;
      }
      fVar20 = fVar22 * param_1[0x78] + fVar20 * param_1[0x65];
      fVar22 = fVar20 * param_1[0x7a] + param_1[0x7d];
      param_1[0x7d] = fVar20 * param_1[0x7b] - fVar22 * param_1[0x7c];
      fVar20 = param_1[0x7f];
      fVar22 = fVar22 * fVar20;
      if (fVar20 <= fVar22) {
        fVar22 = fVar20;
      }
      fVar20 = hfFloat(hfBits(fVar20)^uVar13);
      if (fVar22 <= fVar20) {
        fVar22 = fVar20;
      }
      fVar25 = fVar19 + *(float *)(*(longlong *)(param_1 + 0xa8) + (longlong)(int)hi(param_1,0xc4) * 4)
      ;
      fVar24 = (float)(int)hi(param_1,0xb6) + fVar22;
      fVar19 = fVar19 + *(float *)(*(longlong *)(param_1 + 0xa8) + (longlong)(int)hi(param_1,0xc2) * 4)
      ;
      uVar16 = (uint)fVar24;
      fVar26 = (float)(int)uVar16;
      fVar20 = fVar26;
      if (fVar24 < fVar26) {
        fVar20 = fVar26 + fVar12;
      }
      uVar15 = uVar16 - 1;
      if (fVar26 <= fVar24) {
        uVar15 = uVar16;
      }
      fVar26 = *(float *)(lVar6 + (longlong)(int)(uVar17 & uVar15) * 4);
      fVar26 = (*(float *)(lVar6 + ((longlong)(int)uVar15 + 1U & (longlong)(int)uVar17) * 4) -
               fVar26) * (fVar24 - fVar20) + fVar26 + fVar25 * fVar5;
      *(float *)(lVar6 + (longlong)(int)hi(param_1,0xb5) * 4) = fVar25 - fVar26 * fVar5;
      fVar22 = (float)(int)hi(param_1,0xb8) - fVar22;
      uVar16 = (uint)fVar22;
      fVar24 = (float)(int)uVar16;
      fVar20 = fVar24;
      if (fVar22 < fVar24) {
        fVar20 = fVar24 + fVar12;
      }
      uVar15 = uVar16 - 1;
      if (fVar24 <= fVar22) {
        uVar15 = uVar16;
      }
      fVar24 = *(float *)(lVar6 + (longlong)(int)(uVar17 & uVar15) * 4);
      fVar22 = (*(float *)(lVar6 + ((longlong)(int)uVar15 + 1U & (longlong)(int)uVar17) * 4) -
               fVar24) * (fVar22 - fVar20) + fVar24 + fVar19 * fVar5;
      *(float *)(lVar6 + (longlong)(int)hi(param_1,0xb7) * 4) = fVar19 - fVar22 * fVar5;
      *(float *)(*(longlong *)(param_1 + 0xa8) + (longlong)(int)hi(param_1,0xb9) * 4) = fVar26;
      fVar20 = *(float *)(*(longlong *)(param_1 + 0xa8) + (longlong)(int)hi(param_1,0xba) * 4);
      *(float *)(*(longlong *)(param_1 + 0xa8) + (longlong)(int)hi(param_1,0xbb) * 4) = fVar22;
      fVar22 = fVar20 * param_1[0x98] + param_1[0x9b];
      fVar19 = *(float *)(*(longlong *)(param_1 + 0xa8) + (longlong)(int)hi(param_1,0xbc) * 4);
      fVar24 = fVar20 * param_1[0x94] + param_1[0x97];
      param_1[0x97] = fVar20 * param_1[0x95] - fVar24 * param_1[0x96];
      param_1[0x9b] = fVar20 * param_1[0x99] - fVar22 * param_1[0x9a];
      fVar25 = fVar19 * param_1[0x9f] + param_1[0xa2];
      fVar22 = (fVar20 - (fVar22 + fVar24)) * param_1[0x92] + fVar24 * param_1[0x91] +
               fVar22 * param_1[0x93];
      fVar20 = fVar19 * param_1[0xa3] + param_1[0xa6];
      param_1[0xa2] = fVar19 * param_1[0xa0] - fVar25 * param_1[0xa1];
      param_1[0xa6] = fVar19 * param_1[0xa4] - fVar20 * param_1[0xa5];
      fVar24 = (fVar19 - (fVar20 + fVar25)) * param_1[0x9d] + fVar25 * param_1[0x9c] +
               fVar20 * param_1[0x9e];
      fVar19 = fVar22 * fVar1 + *(float *)(lVar6 + (longlong)(int)hi(param_1,0xbe) * 4);
      *(float *)(lVar6 + (longlong)(int)hi(param_1,0xbd) * 4) = fVar22 - fVar19 * fVar1;
      fVar20 = fVar24 * fVar1 + *(float *)(lVar6 + (longlong)(int)hi(param_1,0xc0) * 4);
      *(float *)(lVar6 + (longlong)(int)hi(param_1,0xbf) * 4) = fVar24 - fVar20 * fVar1;
      *(float *)(*(longlong *)(param_1 + 0xa8) + (longlong)(int)hi(param_1,0xc1) * 4) = fVar19;
      *(float *)(*(longlong *)(param_1 + 0xa8) + (longlong)(int)hi(param_1,0xc3) * 4) = fVar20;
      *(float *)(*param_3 + lVar18 * 4) =
           ((((((*(float *)(lVar6 + (longlong)(int)hi(param_1,0xc6) * 4) +
                *(float *)(lVar6 + (longlong)(int)hi(param_1,0xc5) * 4)) -
               *(float *)(lVar6 + (longlong)(int)hi(param_1,199) * 4)) +
              *(float *)(lVar6 + (longlong)(int)hi(param_1,200) * 4)) -
             *(float *)(lVar6 + (longlong)(int)hi(param_1,0xc9) * 4)) -
            *(float *)(lVar6 + (longlong)(int)hi(param_1,0xca) * 4)) -
           *(float *)(lVar6 + (longlong)(int)hi(param_1,0xcb) * 4)) * _DAT_18365db54 * fVar2;
      *(float *)(param_3[1] + lVar18 * 4) =
           ((((((*(float *)(lVar6 + (longlong)(int)hi(param_1,0xcd) * 4) +
                *(float *)(lVar6 + (longlong)(int)hi(param_1,0xcc) * 4)) -
               *(float *)(lVar6 + (longlong)(int)hi(param_1,0xce) * 4)) +
              *(float *)(lVar6 + (longlong)(int)hi(param_1,0xcf) * 4)) -
             *(float *)(lVar6 + (longlong)(int)hi(param_1,0xd0) * 4)) -
            *(float *)(lVar6 + (longlong)(int)hi(param_1,0xd1) * 4)) -
           *(float *)(lVar6 + (longlong)(int)hi(param_1,0xd2) * 4)) * _DAT_18365db54 * fVar2;
      fVar20 = (float)((int)hi(param_1,0xab) + 1U & uVar17);
      hi(param_1,0xab) = fVar20;
      hi(param_1,0xac) = (float)((int)hi(param_1,0xac) + 1U & uVar17);
      hi(param_1,0xad) = (float)((int)hi(param_1,0xad) + 1U & uVar17);
      hi(param_1,0xae) = (float)((int)hi(param_1,0xae) + 1U & uVar17);
      hi(param_1,0xaf) = (float)((int)hi(param_1,0xaf) + 1U & uVar17);
      hi(param_1,0xb0) = (float)((int)hi(param_1,0xb0) + 1U & uVar17);
      hi(param_1,0xb1) = (float)((int)hi(param_1,0xb1) + 1U & uVar17);
      hi(param_1,0xb2) = (float)((int)hi(param_1,0xb2) + 1U & uVar17);
      hi(param_1,0xb3) = (float)((int)hi(param_1,0xb3) + 1U & uVar17);
      hi(param_1,0xb4) = (float)((int)hi(param_1,0xb4) + 1U & uVar17);
      hi(param_1,0xb5) = (float)((int)hi(param_1,0xb5) + 1U & uVar17);
      hi(param_1,0xb6) = (float)((int)hi(param_1,0xb6) + 1U & uVar17);
      hi(param_1,0xb7) = (float)((int)hi(param_1,0xb7) + 1U & uVar17);
      hi(param_1,0xb8) = (float)((int)hi(param_1,0xb8) + 1U & uVar17);
      hi(param_1,0xb9) = (float)((int)hi(param_1,0xb9) + 1U & uVar17);
      hi(param_1,0xba) = (float)((int)hi(param_1,0xba) + 1U & uVar17);
      hi(param_1,0xbb) = (float)((int)hi(param_1,0xbb) + 1U & uVar17);
      hi(param_1,0xbc) = (float)((int)hi(param_1,0xbc) + 1U & uVar17);
      hi(param_1,0xbd) = (float)((int)hi(param_1,0xbd) + 1U & uVar17);
      hi(param_1,0xbe) = (float)((int)hi(param_1,0xbe) + 1U & uVar17);
      hi(param_1,0xbf) = (float)((int)hi(param_1,0xbf) + 1U & uVar17);
      hi(param_1,0xc0) = (float)((int)hi(param_1,0xc0) + 1U & uVar17);
      hi(param_1,0xc1) = (float)((int)hi(param_1,0xc1) + 1U & uVar17);
      hi(param_1,0xc2) = (float)((int)hi(param_1,0xc2) + 1U & uVar17);
      lVar18 = lVar18 + 1;
      hi(param_1,0xc3) = (float)((int)hi(param_1,0xc3) + 1U & uVar17);
      hi(param_1,0xc4) = (float)((int)hi(param_1,0xc4) + 1U & uVar17);
      hi(param_1,0xc5) = (float)((int)hi(param_1,0xc5) + 1U & uVar17);
      hi(param_1,0xc6) = (float)((int)hi(param_1,0xc6) + 1U & uVar17);
      hi(param_1,199) = (float)((int)hi(param_1,199) + 1U & uVar17);
      hi(param_1,200) = (float)((int)hi(param_1,200) + 1U & uVar17);
      hi(param_1,0xc9) = (float)((int)hi(param_1,0xc9) + 1U & uVar17);
      hi(param_1,0xca) = (float)((int)hi(param_1,0xca) + 1U & uVar17);
      hi(param_1,0xcb) = (float)((int)hi(param_1,0xcb) + 1U & uVar17);
      hi(param_1,0xcc) = (float)((int)hi(param_1,0xcc) + 1U & uVar17);
      hi(param_1,0xcd) = (float)((int)hi(param_1,0xcd) + 1U & uVar17);
      hi(param_1,0xce) = (float)((int)hi(param_1,0xce) + 1U & uVar17);
      hi(param_1,0xcf) = (float)((int)hi(param_1,0xcf) + 1U & uVar17);
      hi(param_1,0xd0) = (float)((int)hi(param_1,0xd0) + 1U & uVar17);
      hi(param_1,0xd1) = (float)((int)hi(param_1,0xd1) + 1U & uVar17);
      hi(param_1,0xd2) = (float)((int)hi(param_1,0xd2) + 1U & uVar17);
    } while (lVar18 < param_4);
  }
  return;
}
void SD1_2811770(longlong p,float *input,float *output,uint n)
{
  float fVar1;
  longlong lVar2;
  float *pfVar3;
  uint uVar4;
  int iVar5;
  longlong lVar6;
  float *pfVar7;
  ulonglong uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  uint auStackX_20 [2];
  SD1Sync(ha(p));
  lVar2 = *(longlong *)(p + 0x288);
  FUN_181ff5540(ha(p + 0x3c),ha(input),ha(output),n);
  fVar15 = *(float *)(p + 0x34);
  uVar13 = (int)n >> 2;
  if (0 < (int)uVar13) {
    uVar8 = (ulonglong)uVar13;
    pfVar7 = output;
    do {
      *pfVar7 = fVar15 * *pfVar7;
      pfVar7[1] = fVar15 * pfVar7[1];
      pfVar7[2] = fVar15 * pfVar7[2];
      pfVar7[3] = fVar15 * pfVar7[3];
      uVar8 = uVar8 - 1;
      pfVar7 = pfVar7 + 4;
    } while (uVar8 != 0);
  }
  uVar10 = n & 3;
  if (uVar10 != 1) {
    if (uVar10 != 2) {
      if (uVar10 != 3) goto LAB_18281185d;
      output[(longlong)(int)n + -3] = fVar15 * output[(longlong)(int)n + -3];
    }
    output[(longlong)(int)n + -2] = fVar15 * output[(longlong)(int)n + -2];
  }
  output[(longlong)(int)n + -1] = fVar15 * output[(longlong)(int)n + -1];
LAB_18281185d:
  pfVar7 = output;
  auStackX_20[0] = n;
  if (*(char *)(lVar2 + 0xd4) == '\x01') {
    SD1_28bca70(ha(p + 0x84),hp<float>(output),hp<float>(*(uint64_t *)(p + 200)),hp<uint>(auStackX_20));
    pfVar7 = *(float **)(p + 200);
  }
  fVar15 = _DAT_183650ce8;
  iVar12 = 0;
  if (0 < (int)auStackX_20[0]) {
    do {
      fVar1 = *pfVar7;
      pfVar3 = *(float **)(lVar2 + 0xc0);
      fVar17 = (fVar1 + **(float **)(lVar2 + 0x60)) * **(float **)(lVar2 + 0x48) +
               **(float **)(lVar2 + 0x40) * **(float **)(lVar2 + 0x58) +
               **(float **)(lVar2 + 0x30) * **(float **)(lVar2 + 0x70);
      fVar16 = fVar1 * **(float **)(lVar2 + 0x20) + fVar17 * **(float **)(lVar2 + 0x18);
      if (*pfVar3 < fVar16) {
        iVar5 = *(int *)(lVar2 + 0xa0);
        uVar8 = (ulonglong)iVar5;
        if (fVar16 < pfVar3[uVar8 * 3]) {
          uVar11 = 0;
          while (1 < iVar5) {
            uVar9 = (int)((uint)uVar8 + uVar11) >> 1;
            uVar4 = uVar9;
            if (pfVar3[(longlong)(int)uVar9 * 3] <= fVar16) {
              uVar4 = (uint)uVar8;
              uVar11 = uVar9;
            }
            uVar8 = (ulonglong)uVar4;
            iVar5 = uVar4 - uVar11;
          }
          lVar6 = (longlong)(int)uVar11;
          fVar14 = (fVar16 - pfVar3[lVar6 * 3]) / (pfVar3[lVar6 * 3 + 3] - pfVar3[lVar6 * 3]);
          fVar14 = (fVar15 - fVar14) * pfVar3[lVar6 * 3 + 1] + fVar14 * pfVar3[lVar6 * 3 + 4];
        }
        else {
          fVar14 = (fVar16 - pfVar3[uVar8 * 3]) * *(float *)(lVar2 + 0xb0) + pfVar3[uVar8 * 3 + 1];
        }
      }
      else {
        fVar14 = (fVar16 - *pfVar3) * *(float *)(lVar2 + 0xac) + pfVar3[1];
      }
      **(float **)(lVar2 + 0x70) = fVar14;
      iVar12 = iVar12 + 1;
      **(float **)(lVar2 + 0x58) = **(float **)(lVar2 + 0x70) * **(float **)(lVar2 + 0x30) + fVar17;
      **(float **)(lVar2 + 0x68) = **(float **)(lVar2 + 0x70) * **(float **)(lVar2 + 0x50) + fVar16;
      **(float **)(lVar2 + 0x60) = fVar1;
      *pfVar7 = **(float **)(lVar2 + 0x60) * *(float *)(lVar2 + 0xcc) +
                **(float **)(lVar2 + 0x58) * *(float *)(lVar2 + 200) +
                **(float **)(lVar2 + 0x70) * *(float *)(lVar2 + 0xd0);
      pfVar7 = pfVar7 + 1;
    } while (iVar12 < (int)auStackX_20[0]);
  }
  if (*(char *)(lVar2 + 0xd4) == '\x01') {
    SD1_28bcc00(ha(p + 0xa4),hp<float>(*(uint64_t *)(p + 200)),hp<float>(output),hp<uint>(auStackX_20));
  }
  SD1_2b8b270(ha(p + 0x4c),hp<float>(output),hp<float>(output),n);
  FUN_181ff5540(ha(p + 0x74),ha(output),ha(output),n);
  fVar15 = *(float *)(p + 0x38) * *(float *)(p + 0x30);
  if (0 < (int)uVar13) {
    uVar8 = (ulonglong)uVar13;
    pfVar7 = output;
    do {
      *pfVar7 = fVar15 * *pfVar7;
      pfVar7[1] = fVar15 * pfVar7[1];
      pfVar7[2] = fVar15 * pfVar7[2];
      pfVar7[3] = fVar15 * pfVar7[3];
      uVar8 = uVar8 - 1;
      pfVar7 = pfVar7 + 4;
    } while (uVar8 != 0);
  }
  if (uVar10 != 1) {
    if (uVar10 != 2) {
      if (uVar10 != 3) {
        return;
      }
      output[(longlong)(int)n + -3] = fVar15 * output[(longlong)(int)n + -3];
    }
    output[(longlong)(int)n + -2] = fVar15 * output[(longlong)(int)n + -2];
  }
  output[(longlong)(int)n + -1] = fVar15 * output[(longlong)(int)n + -1];
  return;
}
void SD1_2811be0(longlong p,float v)
{
  float fVar1;
  float fVar2;
  float afStack_88 [4];
  float afStack_78 [4];

  *(float *)(p + 0x2c) = v;
  fVar1 = *(float *)(p + 0x2c);
  fVar2 = fVar1 * fVar1;
  SD1_1ff89a0(hp<float>(afStack_78),hp<float>(afStack_88),_DAT_183650ce8,
                     (_DAT_184025e14 - fVar2 * _DAT_184025e20) + fVar1 * _DAT_184025e20 +
                     fVar1 * _DAT_184025e18,
                     (fVar1 * _DAT_184025e0c - fVar2 * _DAT_184025e0c) + _DAT_184025e00,0.0,
                     _DAT_183650ce8,
                     ((_DAT_184025e1c - fVar2 * _DAT_184025e20) + fVar1 * _DAT_184025e20) -
                     fVar1 * _DAT_184025e18,
                     (((_DAT_184025e08 - fVar2 * _DAT_184025e10) - fVar2 * _DAT_184025e0c) +
                      fVar1 * _DAT_184025e10 + fVar1 * _DAT_184025e0c) - fVar1 * _DAT_184025e04,
                     (fVar1 * _DAT_184025dfc - fVar2 * _DAT_184025dfc) + _DAT_184025df8,
                     *(float *)(p + 0x1c));
  SD1_2b8add0(ha(p + 0x4c),hp<float>(afStack_78),hp<float>(afStack_88));
  return;
}
void SD1_2811bf0(longlong p,float v)
{
  *(float *)(p + 0x30) = v;
  return;
}
void SD1_2811d50(longlong p)
{
  float fVar1;
  float fVar2;
  float afStack_88 [4];
  float afStack_78 [4];

  fVar1 = *(float *)(p + 0x2c);
  fVar2 = fVar1 * fVar1;
  SD1_1ff89a0(hp<float>(afStack_78),hp<float>(afStack_88),_DAT_183650ce8,
                     (_DAT_184025e14 - fVar2 * _DAT_184025e20) + fVar1 * _DAT_184025e20 +
                     fVar1 * _DAT_184025e18,
                     (fVar1 * _DAT_184025e0c - fVar2 * _DAT_184025e0c) + _DAT_184025e00,0.0,
                     _DAT_183650ce8,
                     ((_DAT_184025e1c - fVar2 * _DAT_184025e20) + fVar1 * _DAT_184025e20) -
                     fVar1 * _DAT_184025e18,
                     (((_DAT_184025e08 - fVar2 * _DAT_184025e10) - fVar2 * _DAT_184025e0c) +
                      fVar1 * _DAT_184025e10 + fVar1 * _DAT_184025e0c) - fVar1 * _DAT_184025e04,
                     (fVar1 * _DAT_184025dfc - fVar2 * _DAT_184025dfc) + _DAT_184025df8,
                     *(float *)(p + 0x1c));
  SD1_2b8add0(ha(p + 0x4c),hp<float>(afStack_78),hp<float>(afStack_88));
  return;
}
void SD1_2811f70(longlong p,float drive,bool oversample,float rate,longlong owner,uint flag)
{
  uint64_t *puVar1;
  float *pfVar2;
  float *pfVar3;
  float *pfVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  fVar7 = drive * _DAT_183c96e30;
  **(float **)p = hfFloat(0xc58d777cu);
  fVar6 = fVar7 + _DAT_183c96e1c;
  **(float **)(p + 8) = hfFloat(0x458d777cu);
  fVar5 = hfFloat(hfBits(fVar6) ^ _DAT_18365de00);
  **(float **)(p + 0x10) = 0;
  fVar8 = fVar5 / _DAT_183faf17c;
  **(float **)(p + 0x18) = fVar6 / _DAT_183faf17c;
  **(float **)(p + 0x20) = fVar8;
  **(float **)(p + 0x28) = fVar5;
  if (oversample) {
    rate = rate * _DAT_18365dc28;
  }
  puVar1 = *(uint64_t **)(p + 0x80);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0x80) = rate + rate;
  pfVar2 = *(float **)(p + 0x80);
  pfVar3 = *(float **)p;
  pfVar4 = *(float **)(p + 0x88);
  *pfVar4 = *pfVar2 - *pfVar3;
  pfVar4[1] = pfVar2[1] - pfVar3[1];
  pfVar4[2] = pfVar2[2] - pfVar3[2];
  pfVar4[3] = pfVar2[3] - pfVar3[3];
  SD1Inverse(ha(p + 0x88));
  pfVar2 = *(float **)(p + 0x30);
  fVar5 = **(float **)(p + 0x10);
  pfVar3 = *(float **)(p + 0x88);
  *pfVar2 = fVar5 * *pfVar3;
  pfVar2[1] = fVar5 * pfVar3[1];
  pfVar2[2] = fVar5 * pfVar3[2];
  pfVar2[3] = fVar5 * pfVar3[3];
  **(float **)(p + 0x38) = **(float **)(p + 0x30);
  pfVar2 = *(float **)(p + 0x80);
  pfVar3 = *(float **)p;
  pfVar4 = *(float **)(p + 0x90);
  *pfVar4 = *pfVar2 + *pfVar3;
  pfVar4[1] = pfVar3[1] + pfVar2[1];
  pfVar4[2] = pfVar3[2] + pfVar2[2];
  pfVar4[3] = pfVar3[3] + pfVar2[3];
  pfVar2 = *(float **)(p + 0x40);
  fVar5 = **(float **)(p + 0x90);
  pfVar3 = *(float **)(p + 0x88);
  *pfVar2 = fVar5 * *pfVar3;
  pfVar2[1] = fVar5 * pfVar3[1];
  pfVar2[2] = fVar5 * pfVar3[2];
  pfVar2[3] = fVar5 * pfVar3[3];
  pfVar2 = *(float **)(p + 0x88);
  fVar5 = **(float **)(p + 8);
  pfVar3 = *(float **)(p + 0x48);
  *pfVar3 = fVar5 * *pfVar2;
  pfVar3[1] = fVar5 * pfVar2[1];
  pfVar3[2] = fVar5 * pfVar2[2];
  pfVar3[3] = fVar5 * pfVar2[3];
  pfVar2 = *(float **)(p + 0x50);
  fVar5 = **(float **)(p + 0x30);
  pfVar3 = *(float **)(p + 0x18);
  *pfVar2 = fVar5 * *pfVar3;
  pfVar2[1] = fVar5 * pfVar3[1];
  pfVar2[2] = fVar5 * pfVar3[2];
  pfVar2[3] = fVar5 * pfVar3[3];
  pfVar2 = *(float **)(p + 0x28);
  pfVar3 = *(float **)(p + 0x50);
  *pfVar3 = *pfVar2 + *pfVar3;
  pfVar3[1] = pfVar2[1] + pfVar3[1];
  pfVar3[2] = pfVar2[2] + pfVar3[2];
  pfVar3[3] = pfVar2[3] + pfVar3[3];
  SD1_2863dc0(ha((void *)(p + 0x98)),**(float **)(p + 0x50));
  fVar7 = fVar7 + _DAT_184025e2c;
  *(float *)(p + 200) = fVar8;
  *(float *)(p + 0xd0) = fVar6;
  fVar7 = fVar7 / _DAT_183faf17c;
  *(bool *)(p + 0xd4) = oversample;
  *(float *)(p + 0xcc) = fVar7;
  return;
}
void SD1_2b8b270(longlong p,float *input,float *output,uint n){auto*c=reinterpret_cast<float*>(p);float s1=c[7],s2=c[8],s3=c[9];for(unsigned i=0;i<n;++i){const float x=input[i],y=x*c[0]+s1;s1=(x*c[1]-y*c[4])+s2;s2=(x*c[2]-y*c[5])+s3;s3=x*c[3]-y*c[6];output[i]=y;}c[7]=s1;c[8]=s2;c[9]=s3;}
void SD1_2b8add0(longlong p,float *b,float *a)
{
  *(float *)p = *b;
  *(float *)(p + 4) = b[1];
  *(float *)(p + 8) = b[2];
  *(float *)(p + 0xc) = b[3];
  *(float *)(p + 0x10) = *a;
  *(float *)(p + 0x14) = a[1];
  *(float *)(p + 0x18) = a[2];
  return;
}
void SD1_1ff89a0(float *b,float *a,float n0,float n1,float n2,float n3,float d0,float d1,
                       float d2,float d3,float rate)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  fVar1 = _DAT_18365dc04;
  fVar6 = rate + rate;
  fVar4 = fVar6 * fVar6;
  fVar5 = fVar4 * fVar6;
  fVar10 = fVar6 * d1;
  fVar9 = fVar4 * d2;
  fVar4 = fVar4 * n2;
  fVar6 = fVar6 * n1;
  fVar3 = n3 * _DAT_18365dc04 * fVar5;
  fVar8 = d3 * _DAT_18365dc04 * fVar5;
  fVar7 = _DAT_183650ce8 / hfFloat(hfBits((fVar10 + d0 + fVar9 + fVar5 * d3)) ^ _DAT_18365de00);
  *b = hfFloat(hfBits((fVar6 + n0 + fVar4 + fVar5 * n3)) ^ _DAT_18365de00) * fVar7;
  b[1] = ((n0 * _DAT_183b90958 - fVar6) + fVar4 + fVar3) * fVar7;
  b[3] = (((fVar6 - n0) - fVar4) + fVar5 * n3) * fVar7;
  fVar2 = d0 * _DAT_183b90958;
  b[2] = (((fVar6 - n0 * fVar1) + fVar4) - fVar3) * fVar7;
  *a = ((fVar2 - fVar10) + fVar9 + fVar8) * fVar7;
  a[1] = (((fVar10 - d0 * fVar1) + fVar9) - fVar8) * fVar7;
  a[2] = (((fVar10 - d0) - fVar9) + fVar5 * d3) * fVar7;
  return;
}
void SD1_2863dc0(longlong p,float v)
{
  longlong lVar1;
  float fVar2;
  longlong lVar3;
  int iVar4;
  iVar4 = 0;
  if (0 < *(int *)(p + 4)) {
    lVar3 = 0;
    do {
      lVar1 = *(longlong *)(p + 0x28);
      iVar4 = iVar4 + 1;
      *(float *)(lVar3 + lVar1) = *(float *)(lVar3 + 8 + lVar1) - v * *(float *)(lVar3 + 4 + lVar1);
      lVar3 = lVar3 + 0xc;
    } while (iVar4 < *(int *)(p + 4));
  }
  fVar2 = _DAT_183650ce8;
  *(float *)(p + 0x14) = *(float *)(p + 0x1c) / (_DAT_183650ce8 - *(float *)(p + 0x1c) * v);
  *(float *)(p + 0x18) = *(float *)(p + 0x20) / (fVar2 - *(float *)(p + 0x20) * v);
  return;
}
void SD1_28bca70(longlong p,float *input,float *output,uint *n)
{
  float fVar1;
  float fVar2;
  int iVar3;
  float *pfVar4;
  int iVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  fVar2 = _DAT_183c0e740;
  fVar1 = _DAT_183c0e6e0;
  fVar9 = *(float *)(p + 0x10);
  fVar8 = *(float *)(p + 0x14);
  iVar5 = 0;
  fVar10 = *(float *)(p + 0x18);
  fVar11 = *(float *)(p + 0x1c);
  fVar13 = *(float *)p;
  fVar6 = *(float *)(p + 8);
  fVar7 = *(float *)(p + 0xc);
  fVar12 = *(float *)(p + 4);
  if (0 < (int)*n) {
    pfVar4 = output + 2;
    fVar12 = fVar13;
    fVar14 = *(float *)(p + 4);
    do {
      fVar13 = *input;
      iVar3 = iVar5 * 4;
      iVar5 = iVar5 + 1;
      input = input + 1;
      fVar9 = (fVar13 - fVar9) * fVar1 + fVar12;
      fVar8 = (fVar13 - fVar8) * fVar2 + fVar14;
      fVar6 = (fVar9 - fVar10) * fVar1 + fVar6;
      fVar7 = (fVar9 - fVar11) * fVar2 + fVar7;
      output[iVar3] = fVar6;
      pfVar4[-1] = fVar7;
      fVar10 = (fVar8 - fVar6) * fVar1 + fVar9;
      fVar11 = (fVar8 - fVar7) * fVar2 + fVar9;
      *pfVar4 = fVar10;
      pfVar4[1] = fVar11;
      pfVar4 = pfVar4 + 4;
      fVar6 = fVar8;
      fVar7 = fVar8;
      fVar12 = fVar13;
      fVar14 = fVar13;
    } while (iVar5 < (int)*n);
  }
  *(float *)p = fVar13;
  *(float *)(p + 4) = fVar12;
  *(float *)(p + 8) = fVar6;
  *(float *)(p + 0xc) = fVar7;
  *(float *)(p + 0x10) = fVar9;
  *(float *)(p + 0x14) = fVar8;
  *(float *)(p + 0x18) = fVar10;
  *(float *)(p + 0x1c) = fVar11;
  *n = *n << 2;
  return;
}
void SD1_28bcc00(longlong p,float *input,float *output,uint *n)
{
  float *pfVar1;
  float *pfVar2;
  float fVar3;
  float fVar4;
  longlong lVar5;
  float *pfVar6;
  int iVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  fVar4 = _DAT_183c0e6e0;
  fVar3 = _DAT_18365db34;
  fVar10 = *(float *)(p + 0xc);
  iVar7 = 0;
  fVar11 = *(float *)(p + 0x18);
  fVar12 = *(float *)(p + 0x1c);
  fVar13 = *(float *)(p + 8);
  fVar14 = *(float *)(p + 0x10);
  fVar15 = *(float *)(p + 0x14);
  fVar16 = *(float *)p;
  fVar9 = *(float *)(p + 4);
  if (0 < (int)*n) {
    pfVar6 = input + 2;
    fVar8 = fVar13;
    fVar17 = fVar16;
    fVar18 = fVar9;
    do {
      pfVar1 = pfVar6 + -2;
      fVar13 = *pfVar6;
      pfVar2 = pfVar6 + -1;
      lVar5 = (longlong)iVar7;
      iVar7 = iVar7 + 4;
      fVar8 = (*pfVar1 - fVar11) * fVar4 + fVar8;
      fVar9 = (*pfVar2 - fVar12) * _DAT_183c0e740 + fVar10;
      fVar10 = pfVar6[1];
      pfVar6 = pfVar6 + 4;
      fVar11 = (fVar13 - fVar8) * fVar4 + *pfVar1;
      fVar16 = (fVar8 + fVar12) * fVar3;
      fVar12 = (fVar10 - fVar9) * _DAT_183c0e740 + *pfVar2;
      fVar9 = (fVar11 + fVar9) * fVar3;
      fVar14 = (fVar16 - fVar14) * fVar4 + fVar17;
      output[lVar5 >> 2] = (fVar14 + fVar15) * fVar3;
      fVar15 = (fVar9 - fVar15) * _DAT_183c0e740 + fVar18;
      fVar8 = fVar13;
      fVar17 = fVar16;
      fVar18 = fVar9;
    } while (iVar7 < (int)*n);
  }
  *(float *)p = fVar16;
  *(float *)(p + 4) = fVar9;
  *(float *)(p + 8) = fVar13;
  *(float *)(p + 0x10) = fVar14;
  *(float *)(p + 0x14) = fVar15;
  *(float *)(p + 0x18) = fVar11;
  *(float *)(p + 0x1c) = fVar12;
  *(float *)(p + 0xc) = fVar10;
  *n = (int)*n >> 2;
  return;
}
inline const float _DAT_18365db30=hfFloat(1055286886u);
inline const float _DAT_183672a88=hfFloat(1022739087u);
inline const float _DAT_183672ad0=hfFloat(1060320051u);
inline const float _DAT_183672b00=hfFloat(1067030938u);
inline const float _DAT_183c96d10=hfFloat(1079286392u);
inline const float _DAT_183c96d9c=hfFloat(1089302692u);
inline const float _DAT_183dc6b54=hfFloat(814313567u);
inline const float _DAT_1840021dc=hfFloat(1069128090u);
inline const float _DAT_1840021f0=hfFloat(1091672474u);
inline const float _DAT_184029380=hfFloat(1068876432u);
inline const float _DAT_18402938c=hfFloat(3163443022u);
inline const std::array<float,14>echoDurationFactors{{hfFloat(1040187392u),hfFloat(1044381696u),hfFloat(1034594987u),hfFloat(1048576000u),hfFloat(1052770304u),hfFloat(1042983595u),hfFloat(1056964608u),hfFloat(1061158912u),hfFloat(1051372203u),hfFloat(1065353216u),hfFloat(1069547520u),hfFloat(1059760811u),hfFloat(1073741824u),hfFloat(1077936128u)}};
inline float Swell_raw_sync_duration(float bpm,int meter){return (echoDurationFactors.at(meter)*hfFloat(1114636288u))/bpm;}
inline float FenderFmod(float value,float divisor){return std::fmod(value,divisor);}
inline float echo_tanf(float value){return std::tan(value);}
inline void CE1_delay_set(longlong p,float value){*reinterpret_cast<float*>(p+8)=value;}
void Echo_216b8e0(longlong p,float *input,float *output,uint n);
void Echo_2818f10(longlong p,float value);
void Echo_2818fb0(longlong p,float value);
void Echo_2818ff0(longlong p,float value);
void Echo_2819010(longlong p,float value);
void Echo_2819020(longlong p,float value);
void Echo_2819030(longlong p,float value);
void Echo_2819040(longlong p,bool value);
float Echo_1ff29c0(float value,float rate);
void Echo_1ff87a0(float *b,float *a,float n0,float n1,float n2,float d0,float d1,float d2,float r);
void Echo_216b8e0(longlong p,float *input,float *output,uint n)
{
  float fVar1;
  longlong lVar2;
  float *pfVar3;
  float divisor;
  uint uVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  int iVar8;
  longlong *plVar9;
  float *pfVar10;
  longlong lVar11;
  longlong lVar12;
  longlong lVar13;
  int iVar14;
  uint uVar15;
  longlong lVar16;
  uint uVar17;
  ulonglong uVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  double dVar22;
  float fVar23;
  double dVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  iVar8 = int(n);pfVar10=output;lVar11=reinterpret_cast<longlong>(input);lVar2=p;
  fVar27 = *(float *)(lVar2 + 0x20) * _DAT_183672b00;
  lVar16 = (longlong)iVar8;
  fVar19 = nativeDecibels(*(float *)(lVar2 + 0x24));
  fVar28 = *(float *)(lVar2 + 0x2c);
  if ((fVar28 != 0.0) && (*(float *)(lVar2 + 0x14) != *(float *)(lVar2 + 0x48))) {
    *(float *)(lVar2 + 0x4c) = 0;
    *(uint8_t *)(lVar2 + 0x44) = 1;
  }
  if (*(char *)(lVar2 + 0x44) == '\x01') {
    if (((float)*(int *)(lVar2 + 0x4c) <=
         (*(float *)(lVar2 + 0x34) * *(float *)(lVar2 + 4)) / _DAT_183672c5c) ||
       (*(float *)(lVar2 + 0x14) != *(float *)(lVar2 + 0x48))) {
      fVar28 = 0.0;
    }
    else {
      *(uint8_t *)(lVar2 + 0x44) = 0;
    }
    *(int *)(lVar2 + 0x4c) = *(int *)(lVar2 + 0x4c) + iVar8;
  }
  *(float *)(lVar2 + 0x48) = *(float *)(lVar2 + 0x14);
  fVar7 = _DAT_1840021f0;
  fVar6 = _DAT_183672c74;
  fVar5 = _DAT_18365dbe0;
  uVar4 = _DAT_183650d40;
  divisor = _DAT_183650ce8;
  if (0 < lVar16) {
    lVar11 = lVar11 - (longlong)pfVar10;
    do {
      fVar20 = *(float *)(lVar2 + 0x50);
      if (divisor < fVar20) {
        *(float *)(lVar2 + 0x50) = 0;
        fVar20 = 0.0;
      }
      fVar26 = fVar20 - *(float *)(lVar2 + 0x90);
      fVar23 = fVar26 * *(float *)(lVar2 + 0x8c);
      if (0.0 <= fVar23) {
        lVar13 = (longlong)*(int *)(lVar2 + 0x88);
        iVar8 = (int)fVar23;
        if (iVar8 < *(int *)(lVar2 + 0x88)) {
          lVar12 = *(longlong *)(lVar2 + 0xa0);
          lVar13 = (longlong)iVar8;
          fVar23 = (*(float *)(lVar12 + 4 + lVar13 * 4) - *(float *)(lVar12 + lVar13 * 4)) *
                   (fVar23 - (float)iVar8);
        }
        else {
          lVar12 = *(longlong *)(lVar2 + 0xa0);
          fVar23 = (fVar20 - *(float *)(lVar2 + 0x94)) * *(float *)(lVar2 + 0x9c);
        }
        fVar23 = fVar23 + *(float *)(lVar12 + lVar13 * 4);
      }
      else {
        fVar23 = fVar26 * *(float *)(lVar2 + 0x98) + **(float **)(lVar2 + 0xa0);
      }
      fVar26 = *(float *)(lVar2 + 0x58);
      *(float *)(lVar2 + 0x50) = fVar20 + *(float *)(lVar2 + 0x54);
      if (divisor < fVar26) {
        *(float *)(lVar2 + 0x58) = 0;
        fVar26 = 0.0;
      }
      fVar20 = FenderFmod(fVar26,divisor);
      if (_DAT_183dc6b54 < hfFloat(hfBits(fVar20) & uVar4)) {
        fVar20 = *(float *)(lVar2 + 0x60);
      }
      else {
        _DAT_1853f43d0 = _DAT_1853f43d0 * 0x41c64e6d + 0x3039;
        fVar26 = *(float *)(lVar2 + 0x58);
        fVar20 = (float)(_DAT_1853f43d0 & 0x3fffffff) * _DAT_183c0e35c - divisor;
        *(float *)(lVar2 + 0x60) = fVar20;
      }
      dVar22 = (double)(fVar20 * *(float *)(lVar2 + 0x30));
      fVar25 = fVar28 * *(float *)(lVar2 + 0xe0) + *(float *)(lVar2 + 0xec);
      *(float *)(lVar2 + 0x58) = fVar26 + *(float *)(lVar2 + 0x5c);
      dVar24 = dVar22 * *(double *)(lVar2 + 0xa8) + *(double *)(lVar2 + 0xd0);
      *(double *)(lVar2 + 0xd0) =
           (dVar22 * *(double *)(lVar2 + 0xb0) - dVar24 * *(double *)(lVar2 + 0xc0)) +
           *(double *)(lVar2 + 0xd8);
      *(double *)(lVar2 + 0xd8) =
           dVar22 * *(double *)(lVar2 + 0xb8) - dVar24 * *(double *)(lVar2 + 200);
      fVar20 = *(float *)(lVar2 + 0x14);
      *(float *)(lVar2 + 0xec) =
           fVar28 * *(float *)(lVar2 + 0xe4) - fVar25 * *(float *)(lVar2 + 0xe8);
      pfVar3 = *(float **)(lVar2 + 0x118);
      if (*pfVar3 < fVar20) {
        iVar8 = *(int *)(lVar2 + 0xf8);
        uVar18 = (ulonglong)iVar8;
        if (fVar20 < pfVar3[uVar18 * 3]) {
          uVar17 = 0;
          while (1 < iVar8) {
            uVar15 = (int)((uint)uVar18 + uVar17) >> 1;
            if (pfVar3[(longlong)(int)uVar15 * 3] <= fVar20) {
              uVar17 = uVar15;
              uVar15 = (uint)uVar18;
            }
            uVar18 = (ulonglong)uVar15;
            iVar8 = uVar15 - uVar17;
          }
          lVar13 = (longlong)(int)uVar17;
          fVar20 = (fVar20 - pfVar3[lVar13 * 3]) / (pfVar3[lVar13 * 3 + 3] - pfVar3[lVar13 * 3]);
          fVar20 = (divisor - fVar20) * pfVar3[lVar13 * 3 + 1] + fVar20 * pfVar3[lVar13 * 3 + 4];
        }
        else {
          fVar20 = (fVar20 - pfVar3[uVar18 * 3]) * *(float *)(lVar2 + 0x108) +
                   pfVar3[uVar18 * 3 + 1];
        }
      }
      else {
        fVar20 = (fVar20 - *pfVar3) * *(float *)(lVar2 + 0x104) + pfVar3[1];
      }
      fVar20 = fVar25 * _DAT_18402938c * fVar20 * _DAT_183672ad0;
      fVar20 = fVar20 * fVar7 + divisor +
               fVar20 * ((((divisor - *(float *)(lVar2 + 0x30)) * fVar23 + (float)dVar24) -
                         _DAT_183c96d9c) * fVar25 - (divisor - fVar25) * fVar7);
      if (0.0 < fVar20) {
        fVar23 = divisor;
        if (fVar20 <= divisor) {
          fVar23 = fVar20;
        }
      }
      else {
        fVar23 = 0.0;
      }
      fVar20 = *(float *)(lVar2 + 100);
      fVar26 = fVar20 * *(float *)(lVar2 + 0x120) + *(float *)(lVar2 + 0x134);
      *(float *)(lVar2 + 0x134) =
           (fVar20 * *(float *)(lVar2 + 0x124) - fVar26 * *(float *)(lVar2 + 300)) +
           *(float *)(lVar2 + 0x138);
      *(float *)(lVar2 + 0x138) =
           fVar20 * *(float *)(lVar2 + 0x128) - fVar26 * *(float *)(lVar2 + 0x130);
      fVar25 = fVar19 * *(float *)((longlong)pfVar10 + lVar11);
      fVar20 = fVar26 * fVar27 + fVar25;
      fVar26 = fVar20 * *(float *)(lVar2 + 0x13c) + *(float *)(lVar2 + 0x150);
      *(float *)(lVar2 + 0x150) =
           (fVar20 * *(float *)(lVar2 + 0x140) - fVar26 * *(float *)(lVar2 + 0x148)) +
           *(float *)(lVar2 + 0x154);
      *(float *)(lVar2 + 0x154) =
           fVar20 * *(float *)(lVar2 + 0x144) - fVar26 * *(float *)(lVar2 + 0x14c);
      fVar20 = *(float *)(lVar2 + 0x6c);
      if (*(float *)(lVar2 + 0x68) != fVar20) {
        fVar1 = *(float *)(lVar2 + 0x74);
        fVar21 = fVar1 + *(float *)(lVar2 + 0x70);
        *(float *)(lVar2 + 0x70) = fVar21;
        if (((fVar1 < 0.0) && (fVar21 <= fVar20)) || ((0.0 < fVar1 && (fVar20 <= fVar21)))) {
          *(float *)(lVar2 + 0x70) = fVar20;
          *(float *)(lVar2 + 0x68) = fVar20;
        }
      }
      CE1_delay_set(lVar2 + 0x158,fVar23 * *(float *)(lVar2 + 0x70));
      fVar20 = *(float *)(lVar2 + 0x160);
      lVar13 = *(longlong *)(lVar2 + 0x168);
      *(float *)(lVar13 + (longlong)*(int *)(lVar2 + 0x15c) * 4) = fVar26;
      iVar8 = *(int *)(lVar2 + 0x164);
      fVar20 = (float)*(int *)(lVar2 + 0x15c) - fVar20;
      fVar23 = (float)iVar8;
      if (fVar20 < 0.0) {
        fVar20 = fVar20 + fVar23;
      }
      if (fVar23 <= fVar20) {
        fVar20 = fVar20 - fVar23;
      }
      iVar14 = (int)fVar20;
      *(int *)(lVar2 + 0x15c) = (*(int *)(lVar2 + 0x15c) + 1) % iVar8;
      fVar20 = (divisor - (fVar20 - (float)iVar14)) * *(float *)(lVar13 + (longlong)iVar14 * 4) +
               (fVar20 - (float)iVar14) * *(float *)(lVar13 + (longlong)((iVar14 + 1) % iVar8) * 4);
      *pfVar10 = fVar20 * *(float *)(lVar2 + 0x3c) + fVar25 * *(float *)(lVar2 + 0x38);
      if (fVar6 < fVar20) {
        fVar23 = fVar5;
        if (fVar20 <= fVar5) {
          fVar23 = fVar20;
        }
      }
      else {
        fVar23 = fVar6;
      }
      pfVar10 = pfVar10 + 1;
      *(float *)(lVar2 + 100) = fVar23;
      lVar16 = lVar16 + -1;
    } while (lVar16 != 0);
  }
  return;
}
void Echo_2818f10(longlong p,float value)
{
  float fVar1;
  float v;
  fVar1 = reyfx_cosf(value * _DAT_18365dc08);
  v = (_DAT_183650ce8 - fVar1) * _DAT_18365db34;
  fVar1 = _DAT_183650ce8 - v;
  if (fVar1 < 0.0) {
    fVar1 = reyfx_sqrtf(fVar1);
  }
  else {
    fVar1 = SQRT(fVar1);
  }
  *(float *)(p + 0x38) = fVar1;
  if (0.0 <= v) {
    *(float *)(p + 0x3c) = SQRT(v);
    return;
  }
  fVar1 = reyfx_sqrtf(v);
  *(float *)(p + 0x3c) = fVar1;
  return;
}
void Echo_2818fb0(longlong p,float value)
{
  float fVar1;
  float fVar2;
  float n1;
  float afStack_48 [2];
  float afStack_40 [4];

  if (*(float *)(p + 0x40) == value) {
    return;
  }
  *(float *)(p + 0x40) = value;
  fVar2 = *(float *)(p + 0x40);
  fVar1 = Echo_1ff29c0(_DAT_18365dc90,*(float *)(p + 4));
  fVar1 = fVar1 * _DAT_18365dc4c;
  fVar2 = reyfx_powf(fVar2,_DAT_183c96d10);
  fVar2 = Echo_1ff29c0(fVar2 * _DAT_183dd6f18 + _DAT_183672c5c,*(float *)(p + 4));
  n1 = fVar2 * _DAT_18365dc4c + fVar1;
  Echo_1ff87a0(hp<float>(afStack_40),hp<float>(afStack_48),0.0,n1,0.0,fVar2 * _DAT_18365dc4c * fVar1,n1,_DAT_183650ce8,
                *(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0x13c),ha((longlong)afStack_40),ha((longlong)afStack_48));
  return;
}
void Echo_2818ff0(longlong p,float value)
{
  float fVar1;
  float fVar2;
  *(float *)(p + 0x18) = value;
  if (*(char *)(p + 0xc) == '\0') {
    fVar1 = *(float *)(p + 0x18) / _DAT_183672c5c;
  }
  else {
    fVar1 = (float)Swell_raw_sync_duration(*(float *)(p + 0x10),*(float *)(p + 0x1c));
  }
  fVar2 = _DAT_183672a88;
  if (_DAT_183672a88 <= fVar1) {
    fVar2 = fVar1;
  }
  fVar1 = _DAT_1840021dc;
  if (fVar2 <= _DAT_1840021dc) {
    fVar1 = fVar2;
  }
  fVar2 = fVar1 * *(float *)(p + 4);
  fVar1 = fVar1 - _DAT_183672a88;
  *(float *)(p + 0x6c) = fVar2;
  *(float *)(p + 0x14) = fVar1 / _DAT_184029380;
  if (*(char *)(p + 0x78) == '\0') {
    *(float *)(p + 0x70) = fVar2;
    *(float *)(p + 0x68) = fVar2;
    return;
  }
  *(float *)(p + 0x74) = _DAT_183650ce8 - *(float *)(p + 0x70) / fVar2;
  *(float *)(p + 0x68) = *(float *)(p + 0x70);
  return;
}
void Echo_2819010(longlong p,float value)
{
  *(float *)(p + 0x20) = value;
  return;
}
void Echo_2819020(longlong p,float value)
{
  *(float *)(p + 0x24) = value;
  return;
}
void Echo_2819030(longlong p,float value)
{
  *(float *)(p + 0x2c) = value;
  return;
}
void Echo_2819040(longlong p,bool value)
{
  float fVar1;
  float fVar2;
  *(bool *)(p + 0x78) = value;
  if (*(char *)(p + 0xc) == '\0') {
    fVar1 = *(float *)(p + 0x18) / _DAT_183672c5c;
  }
  else {
    fVar1 = (float)Swell_raw_sync_duration(*(float *)(p + 0x10),*(float *)(p + 0x1c));
  }
  fVar2 = _DAT_183672a88;
  if (_DAT_183672a88 <= fVar1) {
    fVar2 = fVar1;
  }
  fVar1 = _DAT_1840021dc;
  if (fVar2 <= _DAT_1840021dc) {
    fVar1 = fVar2;
  }
  fVar2 = fVar1 * *(float *)(p + 4);
  fVar1 = fVar1 - _DAT_183672a88;
  *(float *)(p + 0x6c) = fVar2;
  *(float *)(p + 0x14) = fVar1 / _DAT_184029380;
  if (*(char *)(p + 0x78) == '\0') {
    *(float *)(p + 0x70) = fVar2;
    *(float *)(p + 0x68) = fVar2;
    return;
  }
  *(float *)(p + 0x74) = _DAT_183650ce8 - *(float *)(p + 0x70) / fVar2;
  *(float *)(p + 0x68) = *(float *)(p + 0x70);
  return;
}
float Echo_1ff29c0(float value,float rate)
{
  float fVar1;
  fVar1 = 0.0;
  if ((0.0 < value) && (fVar1 = rate * _DAT_18365db30, value <= rate * _DAT_18365db30)) {
    fVar1 = value;
  }
  fVar1 = (float)echo_tanf((fVar1 * _DAT_18365dc08) / rate);
  return fVar1 * (rate / _DAT_18365dc08);
}
void Echo_1ff87a0(float *b,float *a,float n0,float n1,float n2,float d0,float d1,float d2,float r)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  fVar3 = r + r;
  fVar4 = fVar3 * fVar3 * d2;
  fVar2 = fVar3 * fVar3 * n2;
  fVar1 = _DAT_183650ce8 / (fVar3 * d1 + d0 + fVar4);
  b[1] = ((n0 - fVar2) + (n0 - fVar2)) * fVar1;
  *b = (fVar3 * n1 + n0 + fVar2) * fVar1;
  b[2] = ((n0 - fVar3 * n1) + fVar2) * fVar1;
  a[1] = ((d0 - fVar3 * d1) + fVar4) * fVar1;
  *a = ((d0 - fVar4) + (d0 - fVar4)) * fVar1;
  return;
}
inline const float _DAT_18365dcd4=hfFloat(1259902592u);
inline const float _DAT_18390dd74=hfFloat(1108344832u);
inline const float _DAT_183c96e38=hfFloat(1278043444u);
inline const float _DAT_183c96e3c=hfFloat(1287568416u);
inline const float _DAT_183c96e40=hfFloat(1291957024u);
inline const float _DAT_183c96e44=hfFloat(1304345632u);
inline const float _DAT_183c96e48=hfFloat(1310859240u);
inline const float _DAT_183c96e4c=hfFloat(1324247848u);
inline const float _DAT_183c96e58=hfFloat(1371372465u);
inline const float _DAT_183c96e5c=hfFloat(1384862571u);
inline const float _DAT_183c96e60=hfFloat(1397548054u);
inline const float _DAT_183c96e64=hfFloat(1398231648u);
inline const float _DAT_183c96e68=hfFloat(1403922502u);
inline const float _DAT_183c96e6c=hfFloat(1411273513u);
inline const float _DAT_183c96e70=hfFloat(1417678478u);
inline const float _DAT_183c96e74=hfFloat(1418105724u);
inline const float _DAT_183c96e78=hfFloat(1430644723u);
inline const float _DAT_183c96e7c=hfFloat(1477814940u);
inline const float _DAT_183c96e80=hfFloat(1490819332u);
inline const float _DAT_183c96e84=hfFloat(1491553661u);
inline const float _DAT_183c96e88=hfFloat(1497044291u);
inline const float _DAT_183c96e8c=hfFloat(1504318292u);
inline const float _DAT_183c96e90=hfFloat(1504318293u);
inline const float _DAT_183c96e94=hfFloat(1510576034u);
inline const float _DAT_183c96e98=hfFloat(1511034990u);
inline const float _DAT_183c96e9c=hfFloat(1518562312u);
inline const float _DAT_183c96ea4=hfFloat(1523882025u);
inline const float _DAT_183c96ea8=hfFloat(1537492745u);
inline const float _DAT_183c96eac=hfFloat(1584953405u);
inline const float _DAT_183c96eb0=hfFloat(1597420227u);
inline const float _DAT_183c96eb4=hfFloat(1604012838u);
inline const float _DAT_183c96eb8=hfFloat(1611476235u);
inline const float _DAT_183c96ebc=hfFloat(1617190772u);
inline const float _DAT_183c96ec0=hfFloat(1630566478u);
inline const float _DAT_183c96f78=hfFloat(3407386240u);
inline const float _DAT_183c96f80=hfFloat(3425527092u);
inline const float _DAT_183c96f84=hfFloat(3435052064u);
inline const float _DAT_183c96f90=hfFloat(3671826255u);
inline const float _DAT_183c96f94=hfFloat(3760221534u);
inline const float _DAT_184008298=hfFloat(872174671u);
inline const float _DAT_18400829c=hfFloat(908576172u);
inline const float _DAT_1840082a4=hfFloat(936490775u);
inline const float _DAT_1840082b4=hfFloat(1037462772u);
inline const double _DAT_1840082c0=[](){const uint64_t w=4586934235180302336ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840082c8=[](){const uint64_t w=4636332514846179328ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const uint64_t _DAT_1853e7ff8=47936899621426ull;
void DS1_279c1c0(longlong p,float *input,float *output,uint n);
void DS1_279ca10(longlong p,float value);
void DS1_279cb50(longlong p,float value);
void DS1_279cb80(longlong p,float value);
void DS1_279cbb0(longlong p,float value);
void DS1_279cbc0(longlong p,float value);
void DS1_279cbe0(longlong p,float tone,bool os,float rate);
void DS1_279d1d0(longlong p);
void DS1_279d310(longlong p);
void DS1_279d520(longlong p);
void DS1_279d810(longlong p,uint flag);
void DS1_1ff5cd0(longlong p,float *input,float *output,uint n);
void DS1_21c1010(longlong p,float *input,float *output,uint n);
void DS1_2767bd0(longlong p,float rate);
void DS1_2767830(longlong p);
void DS1_1ff8720
               (double *b,double *a,double c0,double c1,double d0,double d1,float rate);
void DS1_1ff5930(longlong p,double *a,double *b);
void DS1_1ff3100(longlong p,float *input,float *output,uint n);
void DS1_279c1c0(longlong p,float *input,float *output,uint n)
{
  float fVar1;
  float fVar2;
  float fVar3;
  longlong lVar4;
  float *pfVar5;
  float *pfVar6;
  float *pfVar7;
  uint uVar8;
  int iVar9;
  longlong lVar10;
  float *pfVar11;
  float *pfVar12;
  uint uVar13;
  ulonglong uVar14;
  uint uVar15;
  uint uVar16;
  int iVar17;
  uint uVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  uint auStackX_20 [2];
  fVar20 = *(float *)(p + 0x3c);
  lVar4 = *(longlong *)(p + 0x370);
  uVar16 = (int)n >> 2;
  if (0 < (int)uVar16) {
    uVar14 = (ulonglong)uVar16;
    pfVar11 = input;
    pfVar12 = output;
    do {
      fVar1 = *pfVar11;
      fVar21 = pfVar11[1];
      fVar22 = pfVar11[2];
      fVar19 = pfVar11[3];
      pfVar11 = pfVar11 + 4;
      *pfVar12 = fVar1 * fVar20;
      pfVar12[1] = fVar21 * fVar20;
      pfVar12[2] = fVar22 * fVar20;
      pfVar12[3] = fVar19 * fVar20;
      uVar14 = uVar14 - 1;
      pfVar12 = pfVar12 + 4;
    } while (uVar14 != 0);
  }
  uVar18 = n & 3;
  if (uVar18 != 1) {
    if (uVar18 != 2) {
      if (uVar18 != 3) goto LAB_18279c282;
      output[(longlong)(int)n + -3] = fVar20 * input[(longlong)(int)n + -3];
    }
    output[(longlong)(int)n + -2] = fVar20 * input[(longlong)(int)n + -2];
  }
  output[(longlong)(int)n + -1] = fVar20 * input[(longlong)(int)n + -1];
LAB_18279c282:
  pfVar11 = output;
  auStackX_20[0] = n;
  if (*(char *)(p + 0x38) == '\x01') {
    SD1_28bca70(ha(p + 0x380),hp<float>(output),hp<float>(*(float **)(p + 0x3c0)),hp<uint>(auStackX_20));
    pfVar11 = *(float **)(p + 0x3c0);
  }
  fVar20 = _DAT_183650ce8;
  if (*(char *)(p + 0x4c) == '\0') {
    FUN_181ff5540(ha(p + 0x50),ha(pfVar11),ha(pfVar11),auStackX_20[0]);
    FUN_181ff5540(ha(p + 0x18c),ha(pfVar11),ha(pfVar11),auStackX_20[0]);
  }
  else {
    iVar17 = 0;
    if (0 < (int)auStackX_20[0]) {
      pfVar12 = pfVar11;
      do {
        fVar1 = *pfVar12;
        pfVar5 = *(float **)(p + 0x120);
        fVar22 = (fVar1 + **(float **)(p + 0xc0)) * **(float **)(p + 0xa8) +
                 **(float **)(p + 0xa0) * **(float **)(p + 0xb8) +
                 **(float **)(p + 0x90) * **(float **)(p + 0xd0);
        fVar21 = fVar1 * **(float **)(p + 0x80) + fVar22 * **(float **)(p + 0x78);
        if (*pfVar5 < fVar21) {
          iVar9 = *(int *)(p + 0x100);
          uVar14 = (ulonglong)iVar9;
          if (fVar21 < pfVar5[uVar14 * 3]) {
            uVar15 = 0;
            while (1 < iVar9) {
              uVar13 = (int)((uint)uVar14 + uVar15) >> 1;
              uVar8 = uVar13;
              if (pfVar5[(longlong)(int)uVar13 * 3] <= fVar21) {
                uVar8 = (uint)uVar14;
                uVar15 = uVar13;
              }
              uVar14 = (ulonglong)uVar8;
              iVar9 = uVar8 - uVar15;
            }
            lVar10 = (longlong)(int)uVar15;
            fVar19 = (fVar21 - pfVar5[lVar10 * 3]) / (pfVar5[lVar10 * 3 + 3] - pfVar5[lVar10 * 3]);
            fVar19 = (fVar20 - fVar19) * pfVar5[lVar10 * 3 + 1] + fVar19 * pfVar5[lVar10 * 3 + 4];
          }
          else {
            fVar19 = (fVar21 - pfVar5[uVar14 * 3]) * *(float *)(p + 0x110) + pfVar5[uVar14 * 3 + 1];
          }
        }
        else {
          fVar19 = (fVar21 - *pfVar5) * *(float *)(p + 0x10c) + pfVar5[1];
        }
        **(float **)(p + 0xd0) = fVar19;
        iVar17 = iVar17 + 1;
        **(float **)(p + 0xb8) = **(float **)(p + 0x90) * **(float **)(p + 0xd0) + fVar22;
        **(float **)(p + 200) = **(float **)(p + 0xb0) * **(float **)(p + 0xd0) + fVar21;
        **(float **)(p + 0xc0) = fVar1;
        *pfVar12 = **(float **)(p + 0xc0) - **(float **)(p + 0xb8);
        pfVar12 = pfVar12 + 1;
      } while (iVar17 < (int)auStackX_20[0]);
    }
    DS1_21c1010(ha(p + 0x128),hp<float>(pfVar11),hp<float>(pfVar11),auStackX_20[0]);
  }
  DS1_1ff5cd0(ha(p + 0x150),hp<float>(pfVar11),hp<float>(pfVar11),auStackX_20[0]);
  DS1_1ff3100(ha(p + 0x170),hp<float>(pfVar11),hp<float>(pfVar11),auStackX_20[0]);
  iVar17 = 0;
  if (0 < (int)auStackX_20[0]) {
    do {
      pfVar12 = *(float **)(lVar4 + 0x40);
      pfVar5 = *(float **)(lVar4 + 0x58);
      pfVar6 = *(float **)(lVar4 + 0x30);
      fVar1 = *pfVar11;
      fVar21 = pfVar5[2];
      fVar22 = pfVar5[1];
      fVar19 = *pfVar5;
      fVar2 = pfVar5[3];
      fVar23 = fVar1 + **(float **)(lVar4 + 0x60);
      pfVar5 = *(float **)(lVar4 + 0x48);
      fVar3 = **(float **)(lVar4 + 0x70);
      fVar24 = fVar22 * pfVar12[1] + fVar19 * *pfVar12 + fVar21 * pfVar12[2] + fVar2 * pfVar12[3] +
               fVar23 * *pfVar5 + fVar3 * *pfVar6;
      fVar25 = fVar19 * pfVar12[4] + fVar22 * pfVar12[5] + fVar21 * pfVar12[6] + fVar2 * pfVar12[7]
               + fVar23 * pfVar5[1] + fVar3 * pfVar6[1];
      pfVar7 = *(float **)(lVar4 + 0x18);
      fVar26 = fVar19 * pfVar12[8] + fVar22 * pfVar12[9] + fVar21 * pfVar12[10] +
               fVar2 * pfVar12[0xb] + fVar23 * pfVar5[2] + fVar3 * pfVar6[2];
      fVar22 = fVar19 * pfVar12[0xc] + fVar22 * pfVar12[0xd] + fVar21 * pfVar12[0xe] +
               fVar2 * pfVar12[0xf] + fVar23 * pfVar5[3] + fVar3 * pfVar6[3];
      pfVar12 = *(float **)(lVar4 + 0xc0);
      fVar21 = fVar25 * pfVar7[1] + fVar24 * *pfVar7 + fVar26 * pfVar7[2] + fVar22 * pfVar7[3] +
               fVar1 * **(float **)(lVar4 + 0x20);
      if (*pfVar12 < fVar21) {
        iVar9 = *(int *)(lVar4 + 0xa0);
        uVar14 = (ulonglong)iVar9;
        if (fVar21 < pfVar12[uVar14 * 3]) {
          uVar15 = 0;
          while (1 < iVar9) {
            uVar13 = (int)((uint)uVar14 + uVar15) >> 1;
            uVar8 = uVar13;
            if (pfVar12[(longlong)(int)uVar13 * 3] <= fVar21) {
              uVar8 = (uint)uVar14;
              uVar15 = uVar13;
            }
            uVar14 = (ulonglong)uVar8;
            iVar9 = uVar8 - uVar15;
          }
          lVar10 = (longlong)(int)uVar15;
          fVar19 = (fVar21 - pfVar12[lVar10 * 3]) / (pfVar12[lVar10 * 3 + 3] - pfVar12[lVar10 * 3]);
          fVar19 = (fVar20 - fVar19) * pfVar12[lVar10 * 3 + 1] + fVar19 * pfVar12[lVar10 * 3 + 4];
        }
        else {
          fVar19 = (fVar21 - pfVar12[uVar14 * 3]) * *(float *)(lVar4 + 0xb0) +
                   pfVar12[uVar14 * 3 + 1];
        }
      }
      else {
        fVar19 = (fVar21 - *pfVar12) * *(float *)(lVar4 + 0xac) + pfVar12[1];
      }
      **(float **)(lVar4 + 0x70) = fVar19;
      iVar17 = iVar17 + 1;
      **(float **)(lVar4 + 0x58) = **(float **)(lVar4 + 0x70) * **(float **)(lVar4 + 0x30) + fVar24;
      *(float *)(*(longlong *)(lVar4 + 0x58) + 4) =
           *(float *)(*(longlong *)(lVar4 + 0x30) + 4) * **(float **)(lVar4 + 0x70) + fVar25;
      *(float *)(*(longlong *)(lVar4 + 0x58) + 8) =
           *(float *)(*(longlong *)(lVar4 + 0x30) + 8) * **(float **)(lVar4 + 0x70) + fVar26;
      *(float *)(*(longlong *)(lVar4 + 0x58) + 0xc) =
           *(float *)(*(longlong *)(lVar4 + 0x30) + 0xc) * **(float **)(lVar4 + 0x70) + fVar22;
      **(float **)(lVar4 + 0x68) = **(float **)(lVar4 + 0x70) * **(float **)(lVar4 + 0x50) + fVar21;
      **(float **)(lVar4 + 0x60) = fVar1;
      pfVar12 = *(float **)(lVar4 + 0x58);
      *pfVar11 = pfVar12[1] * *(float *)(lVar4 + 0xcc) + *pfVar12 * *(float *)(lVar4 + 200) +
                 pfVar12[2] * *(float *)(lVar4 + 0xd0) + pfVar12[3] * *(float *)(lVar4 + 0xd4);
      pfVar11 = pfVar11 + 1;
    } while (iVar17 < (int)auStackX_20[0]);
  }
  if (*(char *)(p + 0x38) == '\x01') {
    SD1_28bcc00(ha(p + 0x3a0),hp<float>(*(float **)(p + 0x3c0)),hp<float>(output),hp<uint>(auStackX_20));
  }
  DS1_1ff5cd0(ha(p + 0x1a0),hp<float>(output),hp<float>(output),n);
  fVar20 = *(float *)(p + 0x40) * *(float *)(p + 0x30);
  if (0 < (int)uVar16) {
    uVar14 = (ulonglong)uVar16;
    pfVar11 = output;
    do {
      *pfVar11 = fVar20 * *pfVar11;
      pfVar11[1] = fVar20 * pfVar11[1];
      pfVar11[2] = fVar20 * pfVar11[2];
      pfVar11[3] = fVar20 * pfVar11[3];
      uVar14 = uVar14 - 1;
      pfVar11 = pfVar11 + 4;
    } while (uVar14 != 0);
  }
  if (uVar18 != 1) {
    if (uVar18 != 2) {
      if (uVar18 != 3) {
        return;
      }
      output[(longlong)(int)n + -3] = fVar20 * output[(longlong)(int)n + -3];
    }
    output[(longlong)(int)n + -2] = fVar20 * output[(longlong)(int)n + -2];
  }
  output[(longlong)(int)n + -1] = fVar20 * output[(longlong)(int)n + -1];
  return;
}
void DS1_279ca10(longlong p,float value)
{
  float fVar1;
  float r;
  float n2;
  float afStack_28 [2];
  float afStack_20 [4];
  *(float *)(p + 0x2c) = value;
  fVar1 = *(float *)(p + 0x2c);
  r = *(float *)(p + 0x24);
  if (*(char *)(p + 0x38) != '\0') {
    r = r * _DAT_18365dc28;
  }
  n2 = (fVar1 * _DAT_18400829c - fVar1 * fVar1 * _DAT_18400829c) + fVar1 * _DAT_184008298;
  Echo_1ff87a0(hp<float>(afStack_20),hp<float>(afStack_28),_DAT_183650ce8,fVar1 * _DAT_1840082a4 + _DAT_1840082b4,n2,
                _DAT_183650ce8,(_DAT_1840082b4 - fVar1 * _DAT_18365dafc) + fVar1 * _DAT_1840082a4,n2
                ,r);
  FUN_181ff2d20(ha(p + 0x170),ha((longlong)afStack_20),ha((longlong)afStack_28));
  return;
}
void DS1_279cb50(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x3c) = fVar1;
  return;
}
void DS1_279cb80(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x40) = fVar1;
  return;
}
void DS1_279cbb0(longlong p,float value)
{
  float fVar1;
  float c1;
  float fVar2;
  float afStackX_8 [2];
  float afStackX_10 [6];
  *(float *)(p + 0x44) = value;
  fVar2 = *(float *)(p + 0x24);
  if (*(char *)(p + 0x38) != '\0') {
    fVar2 = fVar2 * _DAT_18365dc28;
  }
  fVar1 = Echo_1ff29c0(*(float *)(p + 0x44),fVar2);
  fVar2 = *(float *)(p + 0x24);
  if (*(char *)(p + 0x38) != '\0') {
    fVar2 = fVar2 * _DAT_18365dc28;
  }
  fVar1 = fVar1 * _DAT_18365dc4c;
  c1 = nativeDecibels(_DAT_18390dd74);
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),0.0,c1,fVar1,_DAT_183650ce8,fVar2);
  FUN_181ff51b0(ha(p + 0x50),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void DS1_279cbc0(longlong p,float value)
{
  float fVar1;
  float fVar2;
  float afStackX_8 [2];
  float afStackX_10 [6];
  *(float *)(p + 0x48) = value;
  fVar2 = *(float *)(p + 0x24);
  if (*(char *)(p + 0x38) != '\0') {
    fVar2 = fVar2 * _DAT_18365dc28;
  }
  fVar1 = Echo_1ff29c0(*(float *)(p + 0x48),fVar2);
  fVar2 = *(float *)(p + 0x24);
  if (*(char *)(p + 0x38) != '\0') {
    fVar2 = fVar2 * _DAT_18365dc28;
  }
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),fVar1 * _DAT_18365dc4c,0.0,fVar1 * _DAT_18365dc4c,
                     _DAT_183650ce8,fVar2);
  FUN_181ff51b0(ha(p + 0x18c),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void DS1_279cbe0(longlong p,float tone,bool os,float rate)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  fVar14 = _DAT_183650ce8 - tone;
  fVar7 = fVar14 * fVar14;
  fVar18 = fVar14 * _DAT_183c96e9c;
  **(float **)p = hfFloat(0xc471c78du);
  fVar19 = fVar14 * _DAT_183c96e90;
  fVar20 = fVar7 * _DAT_183c96e9c;
  *(float *)(*(longlong *)p + 4) = hfFloat(0xc471c78du);
  fVar5 = _DAT_183c96e84;
  fVar21 = fVar7 * _DAT_183c96e90;
  fVar4 = fVar7 * _DAT_183c96eb8;
  fVar10 = fVar14 * _DAT_183c96eb0;
  *(float *)(*(longlong *)p + 8) = 0;
  fVar2 = fVar14 * fVar5;
  fVar13 = fVar7 * _DAT_183c96e8c;
  fVar16 = fVar14 * _DAT_183c96e8c;
  *(float *)(*(longlong *)p + 0xc) = 0;
  fVar1 = _DAT_183c96f84;
  fVar22 = fVar14 * _DAT_183c96e80 + fVar16;
  fVar6 = ((((fVar18 + fVar19) - fVar21) - fVar20) + fVar5 + _DAT_183c96ea4 + _DAT_183c96ea8 +
          _DAT_183c96e98) - fVar2;
  fVar8 = fVar7 * _DAT_183c96e80;
  fVar11 = ((((fVar10 + fVar14 * _DAT_183c96eb8) - fVar7 * _DAT_183c96eb0) - fVar4) + _DAT_183c96eac
            + _DAT_183c96ebc + _DAT_183c96ec0 + _DAT_183c96eb4) - fVar14 * _DAT_183c96eac;
  *(float *)(*(longlong *)p + 0x10) = (fVar6 * _DAT_183c96f84) / fVar11;
  fVar4 = _DAT_183c96e3c;
  fVar15 = fVar14 * _DAT_183c96e7c;
  fVar9 = fVar14 * _DAT_183c96e44;
  fVar23 = ((fVar22 - fVar8) - fVar13) + _DAT_183c96e7c + _DAT_183c96e94 + _DAT_183c96ea4 +
           _DAT_183c96e98 + _DAT_183c96e88;
  fVar12 = fVar14 * _DAT_183c96e60;
  fVar17 = (((fVar16 - fVar13) + fVar5 + _DAT_183c96ea4 + _DAT_183c96e98) - fVar2) * _DAT_183c96e3c;
  fVar10 = _DAT_183c96e3c / fVar11;
  fVar3 = fVar14 * _DAT_183c96e40;
  *(float *)(*(longlong *)p + 0x14) =
       ((((((((((fVar22 + fVar16 + fVar19 + fVar18) - fVar13) - fVar8) - fVar13) - fVar21) - fVar20)
           + fVar5 + _DAT_183c96ea4 + _DAT_183c96e7c + _DAT_183c96e94 + fVar5 + _DAT_183c96ea4 +
           _DAT_183c96ea4 + _DAT_183c96ea8 + _DAT_183c96e98 + _DAT_183c96e88 + _DAT_183c96e98) -
         fVar2) - fVar15) - fVar2) * (fVar1 / fVar11);
  fVar5 = fVar7 * _DAT_183c96e44;
  *(float *)(*(longlong *)p + 0x18) = fVar17 / fVar11;
  fVar8 = (fVar9 - fVar5) + _DAT_183c96e40;
  *(float *)(*(longlong *)p + 0x1c) = (fVar23 - fVar15) * fVar10;
  fVar8 = fVar8 + _DAT_183c96e4c;
  *(float *)(*(longlong *)p + 0x20) = 0;
  fVar2 = _DAT_183c96e78;
  fVar1 = _DAT_183c96e70;
  fVar5 = _DAT_183c96e68;
  fVar3 = (fVar8 + _DAT_183c96e48) - fVar3;
  fVar8 = fVar14 * _DAT_183c96e5c;
  fVar9 = fVar3 * _DAT_183c96f80;
  fVar10 = (((fVar12 + fVar14 * _DAT_183c96e6c) - fVar7 * _DAT_183c96e60) - fVar7 * _DAT_183c96e6c)
           + _DAT_183c96e5c + _DAT_183c96e70 + _DAT_183c96e78;
  fVar7 = fVar10 + _DAT_183c96e74 + _DAT_183c96e68;
  fVar13 = (fVar10 + _DAT_183c96e68) - fVar8;
  fVar12 = fVar10 + _DAT_183c96e58 + _DAT_183c96e68 + _DAT_183c96e74;
  *(float *)(*(longlong *)p + 0x24) = (fVar3 * _DAT_183c96e38) / fVar13;
  fVar10 = _DAT_183c96f90 / fVar13;
  *(float *)(*(longlong *)p + 0x28) = fVar9 / fVar13;
  *(float *)(*(longlong *)p + 0x2c) = fVar10;
  fVar10 = _DAT_18365dcd4 / fVar6;
  *(float *)(*(longlong *)p + 0x30) = 0;
  fVar3 = _DAT_183c96f94 / fVar6;
  *(float *)(*(longlong *)p + 0x34) = (fVar7 - fVar8) * fVar10;
  *(float *)(*(longlong *)p + 0x38) = fVar3;
  *(float *)(*(longlong *)p + 0x3c) =
       ((fVar12 + fVar5 + fVar8 + fVar14 * _DAT_183c96e64) - fVar8) * (_DAT_183c96f78 / fVar6);
  **(float **)(p + 8) = hfFloat(0x4471c78du);
  *(float *)(*(longlong *)(p + 8) + 4) = (fVar6 * fVar4) / fVar11;
  *(float *)(*(longlong *)(p + 8) + 8) = 0;
  *(float *)(*(longlong *)(p + 8) + 0xc) = 0;
  **(float **)(p + 0x10) = 0;
  *(float *)(*(longlong *)(p + 0x10) + 4) = hfFloat(0xccbebc20u);
  *(float *)(*(longlong *)(p + 0x10) + 8) = 0;
  *(float *)(*(longlong *)(p + 0x10) + 0xc) = 0;
  **(float **)(p + 0x18) = 0;
  *(float *)(*(longlong *)(p + 0x18) + 4) = hfFloat(0x3f800000u);
  *(float *)(*(longlong *)(p + 0x18) + 8) = 0;
  *(float *)(*(longlong *)(p + 0x18) + 0xc) = 0;
  **(float **)(p + 0x20) = 0;
  **(float **)(p + 0x28) = 0;
  if (os) {
    rate = rate * _DAT_18365dc28;
  }
  DS1_2767bd0(ha(p),rate);
  SD1_2863dc0(ha(p + 0x98),**(float **)(p + 0x50));
  *(float *)(p + 200) = 0;
  fVar4 = fVar14 * fVar2;
  fVar2 = fVar2 - fVar4;
  fVar10 = hfFloat(hfBits(fVar2) ^ _DAT_18365de00);
  *(float *)(p + 0xd4) = (fVar14 * fVar1 + fVar5 + fVar4) / fVar13;
  *(float *)(p + 0xd0) = fVar10 / fVar13;
  *(float *)(p + 0xcc) = fVar2 / fVar13;
  return;
}
void DS1_279d1d0(longlong p)
{
  float fVar1;
  float c1;
  float fVar2;
  float afStackX_8 [2];
  float afStackX_10 [6];
  fVar2 = *(float *)(p + 0x24);
  if (*(char *)(p + 0x38) != '\0') {
    fVar2 = fVar2 * _DAT_18365dc28;
  }
  fVar1 = Echo_1ff29c0(*(float *)(p + 0x44),fVar2);
  fVar2 = *(float *)(p + 0x24);
  if (*(char *)(p + 0x38) != '\0') {
    fVar2 = fVar2 * _DAT_18365dc28;
  }
  fVar1 = fVar1 * _DAT_18365dc4c;
  c1 = nativeDecibels(_DAT_18390dd74);
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),0.0,c1,fVar1,_DAT_183650ce8,fVar2);
  FUN_181ff51b0(ha(p + 0x50),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void DS1_279d310(longlong p)
{
  float fVar1;
  float r;
  float n2;
  float afStack_28 [2];
  float afStack_20 [4];
  fVar1 = *(float *)(p + 0x2c);
  r = *(float *)(p + 0x24);
  if (*(char *)(p + 0x38) != '\0') {
    r = r * _DAT_18365dc28;
  }
  n2 = (fVar1 * _DAT_18400829c - fVar1 * fVar1 * _DAT_18400829c) + fVar1 * _DAT_184008298;
  Echo_1ff87a0(hp<float>(afStack_20),hp<float>(afStack_28),_DAT_183650ce8,fVar1 * _DAT_1840082a4 + _DAT_1840082b4,n2,
                _DAT_183650ce8,(_DAT_1840082b4 - fVar1 * _DAT_18365dafc) + fVar1 * _DAT_1840082a4,n2
                ,r);
  FUN_181ff2d20(ha(p + 0x170),ha((longlong)afStack_20),ha((longlong)afStack_28));
  return;
}
void DS1_279d520(longlong p)
{
  uint64_t *puVar1;
  float *pfVar2;
  float *pfVar3;
  float *pfVar4;
  longlong lVar5;
  float fVar6;
  longlong lVar7;
  int iVar8;
  float fVar9;
  **(float **)(p + 0x60) = 0;
  **(float **)(p + 0x68) = 0;
  **(float **)(p + 0x70) = hfFloat(0x4ba253dau);
  **(float **)(p + 0x78) = hfFloat(0xbf800000u);
  **(float **)(p + 0x80) = hfFloat(0x3f800000u);
  **(float **)(p + 0x88) = 0;
  fVar9 = *(float *)(p + 0x24);
  if (*(char *)(p + 0x38) != '\0') {
    fVar9 = fVar9 * _DAT_18365dc28;
  }
  puVar1 = *(uint64_t **)(p + 0xe0);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0xe0) = fVar9 + fVar9;
  pfVar2 = *(float **)(p + 0xe0);
  pfVar3 = *(float **)(p + 0x60);
  pfVar4 = *(float **)(p + 0xe8);
  *pfVar4 = *pfVar2 - *pfVar3;
  pfVar4[1] = pfVar2[1] - pfVar3[1];
  pfVar4[2] = pfVar2[2] - pfVar3[2];
  pfVar4[3] = pfVar2[3] - pfVar3[3];
  SD1Inverse(p + 0xe8);
  pfVar2 = *(float **)(p + 0x90);
  fVar9 = **(float **)(p + 0x70);
  pfVar3 = *(float **)(p + 0xe8);
  *pfVar2 = fVar9 * *pfVar3;
  pfVar2[1] = fVar9 * pfVar3[1];
  pfVar2[2] = fVar9 * pfVar3[2];
  pfVar2[3] = fVar9 * pfVar3[3];
  **(float **)(p + 0x98) = **(float **)(p + 0x90);
  pfVar2 = *(float **)(p + 0x60);
  pfVar3 = *(float **)(p + 0xe0);
  pfVar4 = *(float **)(p + 0xf0);
  *pfVar4 = *pfVar2 + *pfVar3;
  pfVar4[1] = pfVar2[1] + pfVar3[1];
  pfVar4[2] = pfVar2[2] + pfVar3[2];
  pfVar4[3] = pfVar2[3] + pfVar3[3];
  pfVar2 = *(float **)(p + 0xa0);
  fVar9 = **(float **)(p + 0xf0);
  pfVar3 = *(float **)(p + 0xe8);
  *pfVar2 = fVar9 * *pfVar3;
  pfVar2[1] = fVar9 * pfVar3[1];
  pfVar2[2] = fVar9 * pfVar3[2];
  pfVar2[3] = fVar9 * pfVar3[3];
  pfVar2 = *(float **)(p + 0xe8);
  fVar9 = **(float **)(p + 0x68);
  pfVar3 = *(float **)(p + 0xa8);
  *pfVar3 = fVar9 * *pfVar2;
  pfVar3[1] = fVar9 * pfVar2[1];
  pfVar3[2] = fVar9 * pfVar2[2];
  pfVar3[3] = fVar9 * pfVar2[3];
  pfVar2 = *(float **)(p + 0xb0);
  fVar9 = **(float **)(p + 0x90);
  pfVar3 = *(float **)(p + 0x78);
  *pfVar2 = fVar9 * *pfVar3;
  pfVar2[1] = fVar9 * pfVar3[1];
  pfVar2[2] = fVar9 * pfVar3[2];
  pfVar2[3] = fVar9 * pfVar3[3];
  pfVar2 = *(float **)(p + 0x88);
  pfVar3 = *(float **)(p + 0xb0);
  *pfVar3 = *pfVar2 + *pfVar3;
  pfVar3[1] = pfVar2[1] + pfVar3[1];
  pfVar3[2] = pfVar2[2] + pfVar3[2];
  pfVar3[3] = pfVar2[3] + pfVar3[3];
  fVar9 = **(float **)(p + 0xb0);
  iVar8 = 0;
  if (0 < *(int *)(p + 0xfc)) {
    lVar7 = 0;
    do {
      lVar5 = *(longlong *)(p + 0x120);
      iVar8 = iVar8 + 1;
      *(float *)(lVar7 + lVar5) =
           *(float *)(lVar7 + 8 + lVar5) - fVar9 * *(float *)(lVar7 + 4 + lVar5);
      lVar7 = lVar7 + 0xc;
    } while (iVar8 < *(int *)(p + 0xfc));
  }
  fVar6 = _DAT_183650ce8;
  *(float *)(p + 0x10c) = *(float *)(p + 0x114) / (_DAT_183650ce8 - *(float *)(p + 0x114) * fVar9);
  *(float *)(p + 0x110) = *(float *)(p + 0x118) / (fVar6 - *(float *)(p + 0x118) * fVar9);
  return;
}
void DS1_279d810(longlong p,uint flag)
{
  longlong lVar1;
  longlong lVar2;
  uint64_t *puVar3;
  uint64_t uVar4;
  double d1;
  float fVar5;
  float fVar6;
  float fVar7;
  float afStackX_10 [2];
  double adStackX_18 [2];
  double adStack_48 [8];
  if (flag == 0) {
    lVar1 = *(longlong *)(p + 0x370);
    lVar2 = *(longlong *)(p + 0x378);
    puVar3 = *(uint64_t **)(lVar2 + 0x58);
    uVar4 = (*(uint64_t **)(lVar1 + 0x58))[1];
    *puVar3 = **(uint64_t **)(lVar1 + 0x58);
    puVar3[1] = uVar4;
    puVar3 = *(uint64_t **)(lVar2 + 0x60);
    uVar4 = (*(uint64_t **)(lVar1 + 0x60))[1];
    *puVar3 = **(uint64_t **)(lVar1 + 0x60);
    puVar3[1] = uVar4;
    puVar3 = *(uint64_t **)(lVar2 + 0x68);
    uVar4 = (*(uint64_t **)(lVar1 + 0x68))[1];
    *puVar3 = **(uint64_t **)(lVar1 + 0x68);
    puVar3[1] = uVar4;
    puVar3 = *(uint64_t **)(lVar2 + 0x70);
    uVar4 = (*(uint64_t **)(lVar1 + 0x70))[1];
    *puVar3 = **(uint64_t **)(lVar1 + 0x70);
    puVar3[1] = uVar4;
    uVar4 = *(uint64_t *)(p + 0x370);
    *(uint64_t *)(p + 0x370) = *(uint64_t *)(p + 0x378);
    *(uint64_t *)(p + 0x378) = uVar4;
  }
  else if (flag == 1) {
    *(uint8_t *)(p + 0x38) = *(uint8_t *)(p + 0x39);
    DS1_279d520(ha(p));
    DS1_279d1d0(ha(p));
    fVar7 = _DAT_18365dc28;
    d1 = _DAT_183650d00;
    fVar5 = *(float *)(p + 0x24);
    if (*(char *)(p + 0x38) != '\0') {
      fVar5 = fVar5 * _DAT_18365dc28;
    }
    DS1_1ff8720(hp<double>(adStack_48),hp<double>(adStackX_18),0.0,_DAT_1840082c0,_DAT_183650d00,_DAT_1840082c0,fVar5);
    DS1_1ff5930(ha(p + 0x150),hp<double>(adStack_48),hp<double>(adStackX_18));
    DS1_279d310(ha(p));
    fVar5 = *(float *)(p + 0x24);
    if (*(char *)(p + 0x38) != '\0') {
      fVar5 = fVar5 * fVar7;
    }
    fVar6 = Echo_1ff29c0(*(float *)(p + 0x48),fVar5);
    fVar5 = *(float *)(p + 0x24);
    if (*(char *)(p + 0x38) != '\0') {
      fVar5 = fVar5 * fVar7;
    }
    Phase90FirstDesign(hp<float>((float *)adStackX_18),hp<float>(afStackX_10),fVar6 * _DAT_18365dc4c,0.0,
                       fVar6 * _DAT_18365dc4c,_DAT_183650ce8,fVar5);
    FUN_181ff51b0(ha(p + 0x18c),ha((longlong)adStackX_18),ha((longlong)afStackX_10));
    fVar5 = *(float *)(p + 0x24);
    if (*(char *)(p + 0x38) != '\0') {
      fVar5 = fVar5 * fVar7;
    }
    fVar7 = nativeDecibels(0.0);
    DS1_1ff8720(hp<double>(adStack_48),hp<double>(adStackX_18),0.0,(double)fVar7,_DAT_1840082c8,d1,fVar5);
    DS1_1ff5930(ha(p + 0x1a0),hp<double>(adStack_48),hp<double>(adStackX_18));
    return;
  }
  return;
}
void DS1_1ff5cd0(longlong p,float *input,float *output,uint n)
{
  float fVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  longlong lVar5;
  float *pfVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  dVar2 = *(double *)p;
  dVar3 = *(double *)(p + 8);
  dVar10 = *(double *)(p + 0x18);
  lVar8 = (longlong)(int)n;
  lVar7 = 0;
  dVar4 = *(double *)(p + 0x10);
  if (3 < lVar8) {
    lVar9 = (longlong)input - (longlong)output;
    pfVar6 = output + 1;
    lVar5 = (lVar8 - 4U >> 2) + 1;
    lVar7 = lVar5 * 4;
    do {
      dVar11 = (double)*(float *)(lVar9 + -4 + (longlong)pfVar6);
      dVar10 = dVar11 * dVar2 + dVar10;
      pfVar6[-1] = (float)dVar10;
      fVar1 = *(float *)(lVar9 + (longlong)pfVar6);
      dVar10 = (double)fVar1 * dVar2 + (dVar11 * dVar3 - dVar10 * dVar4);
      *pfVar6 = (float)dVar10;
      dVar11 = (double)*(float *)(lVar9 + 4 + (longlong)pfVar6);
      dVar10 = dVar11 * dVar2 + ((double)fVar1 * dVar3 - dVar10 * dVar4);
      pfVar6[1] = (float)dVar10;
      dVar12 = (double)*(float *)(lVar9 + 8 + (longlong)pfVar6);
      dVar11 = dVar12 * dVar2 + (dVar11 * dVar3 - dVar10 * dVar4);
      dVar10 = dVar12 * dVar3 - dVar11 * dVar4;
      pfVar6[2] = (float)dVar11;
      pfVar6 = pfVar6 + 4;
      lVar5 = lVar5 + -1;
    } while (lVar5 != 0);
  }
  if (lVar7 < lVar8) {
    pfVar6 = output + lVar7;
    lVar8 = lVar8 - lVar7;
    do {
      dVar11 = (double)*(float *)((longlong)pfVar6 + ((longlong)input - (longlong)output));
      dVar12 = dVar11 * dVar2 + dVar10;
      dVar10 = dVar11 * dVar3 - dVar12 * dVar4;
      *pfVar6 = (float)dVar12;
      pfVar6 = pfVar6 + 1;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
  }
  *(double *)(p + 0x18) = dVar10;
  return;
}
void DS1_21c1010(longlong p,float *input,float *output,uint n)
{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  longlong lVar5;
  longlong lVar6;
  float *pfVar7;
  longlong lVar8;
  longlong lVar9;
  longlong lVar10;
  int iVar11;
  longlong lVar12;
  longlong lVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  fVar1 = *(float *)(p + 0xc);
  lVar8 = 0;
  fVar2 = *(float *)(p + 0x14);
  iVar4 = *(int *)(p + 8);
  lVar12 = (longlong)iVar4;
  fVar3 = *(float *)(p + 0x10);
  lVar13 = (longlong)(int)n;
  if (lVar13 < 4) {
    if ((int)n < 1) {
      return;
    }
  }
  else {
    pfVar7 = output + 1;
    lVar10 = (longlong)input - (longlong)output;
    lVar9 = (lVar13 - 4U >> 2) + 1;
    lVar8 = lVar9 * 4;
    do {
      fVar15 = *(float *)(lVar10 + -4 + (longlong)pfVar7);
      fVar14 = fVar15 - fVar3;
      fVar16 = fVar14 * fVar1;
      if (0.0 <= fVar16) {
        lVar5 = *(longlong *)(p + 0x20);
        iVar11 = (int)fVar16;
        if (iVar11 < iVar4) {
          lVar6 = (longlong)iVar11;
          fVar15 = (*(float *)(lVar5 + 4 + lVar6 * 4) - *(float *)(lVar5 + lVar6 * 4)) *
                   (fVar16 - (float)iVar11) + *(float *)(lVar5 + lVar6 * 4);
        }
        else {
          fVar15 = (fVar15 - fVar2) * *(float *)(p + 0x1c) + *(float *)(lVar5 + lVar12 * 4);
        }
      }
      else {
        fVar15 = fVar14 * *(float *)(p + 0x18) + **(float **)(p + 0x20);
      }
      pfVar7[-1] = fVar15;
      fVar14 = *(float *)(lVar10 + (longlong)pfVar7) - fVar3;
      fVar15 = fVar14 * fVar1;
      if (0.0 <= fVar15) {
        lVar5 = *(longlong *)(p + 0x20);
        iVar11 = (int)fVar15;
        if (iVar11 < iVar4) {
          lVar6 = (longlong)iVar11;
          fVar15 = (*(float *)(lVar5 + 4 + lVar6 * 4) - *(float *)(lVar5 + lVar6 * 4)) *
                   (fVar15 - (float)iVar11) + *(float *)(lVar5 + lVar6 * 4);
        }
        else {
          fVar15 = (*(float *)(lVar10 + (longlong)pfVar7) - fVar2) * *(float *)(p + 0x1c) +
                   *(float *)(lVar5 + lVar12 * 4);
        }
      }
      else {
        fVar15 = fVar14 * *(float *)(p + 0x18) + **(float **)(p + 0x20);
      }
      *pfVar7 = fVar15;
      fVar15 = *(float *)(lVar10 + 4 + (longlong)pfVar7);
      fVar14 = fVar15 - fVar3;
      fVar16 = fVar14 * fVar1;
      if (0.0 <= fVar16) {
        lVar5 = *(longlong *)(p + 0x20);
        iVar11 = (int)fVar16;
        if (iVar11 < iVar4) {
          lVar6 = (longlong)iVar11;
          fVar15 = (*(float *)(lVar5 + 4 + lVar6 * 4) - *(float *)(lVar5 + lVar6 * 4)) *
                   (fVar16 - (float)iVar11) + *(float *)(lVar5 + lVar6 * 4);
        }
        else {
          fVar15 = (fVar15 - fVar2) * *(float *)(p + 0x1c) + *(float *)(lVar5 + lVar12 * 4);
        }
      }
      else {
        fVar15 = fVar14 * *(float *)(p + 0x18) + **(float **)(p + 0x20);
      }
      pfVar7[1] = fVar15;
      fVar15 = *(float *)(lVar10 + 8 + (longlong)pfVar7);
      fVar14 = fVar15 - fVar3;
      fVar16 = fVar14 * fVar1;
      if (0.0 <= fVar16) {
        lVar5 = *(longlong *)(p + 0x20);
        iVar11 = (int)fVar16;
        if (iVar11 < iVar4) {
          lVar6 = (longlong)iVar11;
          fVar15 = (*(float *)(lVar5 + 4 + lVar6 * 4) - *(float *)(lVar5 + lVar6 * 4)) *
                   (fVar16 - (float)iVar11) + *(float *)(lVar5 + lVar6 * 4);
        }
        else {
          fVar15 = (fVar15 - fVar2) * *(float *)(p + 0x1c) + *(float *)(lVar5 + lVar12 * 4);
        }
      }
      else {
        fVar15 = fVar14 * *(float *)(p + 0x18) + **(float **)(p + 0x20);
      }
      pfVar7[2] = fVar15;
      pfVar7 = pfVar7 + 4;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
    if (lVar13 <= lVar8) {
      return;
    }
  }
  pfVar7 = output + lVar8;
  lVar13 = lVar13 - lVar8;
  do {
    fVar15 = *(float *)((longlong)pfVar7 + ((longlong)input - (longlong)output));
    fVar14 = fVar15 - fVar3;
    fVar16 = fVar14 * fVar1;
    if (0.0 <= fVar16) {
      lVar8 = *(longlong *)(p + 0x20);
      iVar11 = (int)fVar16;
      if (iVar11 < iVar4) {
        lVar9 = (longlong)iVar11;
        fVar15 = (*(float *)(lVar8 + 4 + lVar9 * 4) - *(float *)(lVar8 + lVar9 * 4)) *
                 (fVar16 - (float)iVar11) + *(float *)(lVar8 + lVar9 * 4);
      }
      else {
        fVar15 = (fVar15 - fVar2) * *(float *)(p + 0x1c) + *(float *)(lVar8 + lVar12 * 4);
      }
    }
    else {
      fVar15 = fVar14 * *(float *)(p + 0x18) + **(float **)(p + 0x20);
    }
    *pfVar7 = fVar15;
    pfVar7 = pfVar7 + 1;
    lVar13 = lVar13 + -1;
  } while (lVar13 != 0);
  return;
}
void DS1_2767bd0(longlong p,float rate)
{
  float fVar1;
  uint64_t *puVar2;
  float *pfVar3;
  float *pfVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float *pfVar18;
  float *pfVar19;
  longlong lVar20;
  longlong lVar21;
  longlong lVar22;
  longlong lVar23;
  float *pfVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  puVar2 = *(uint64_t **)(p + 0x80);
  fVar25 = rate + rate;
  lVar22 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  **(float **)(p + 0x80) = fVar25;
  *(float *)(*(longlong *)(p + 0x80) + 0x14) = fVar25;
  *(float *)(*(longlong *)(p + 0x80) + 0x28) = fVar25;
  *(float *)(*(longlong *)(p + 0x80) + 0x3c) = fVar25;
  pfVar24 = *(float **)p;
  pfVar3 = *(float **)(p + 0x88);
  pfVar4 = *(float **)(p + 0x80);
  if (((pfVar24 + 0xf < pfVar3) || (pfVar3 + 0xf < pfVar24)) &&
     ((pfVar4 + 0xf < pfVar3 || (pfVar3 + 0xf < pfVar4)))) {
    fVar25 = pfVar24[1];
    fVar26 = pfVar24[2];
    fVar27 = pfVar24[3];
    fVar28 = pfVar4[1];
    fVar1 = pfVar4[2];
    fVar5 = pfVar4[3];
    fVar6 = pfVar4[4];
    fVar7 = pfVar4[5];
    fVar8 = pfVar4[6];
    fVar9 = pfVar4[7];
    fVar10 = pfVar24[4];
    fVar11 = pfVar24[5];
    fVar12 = pfVar24[6];
    fVar13 = pfVar24[7];
    fVar14 = pfVar24[8];
    fVar15 = pfVar24[9];
    fVar16 = pfVar24[10];
    fVar17 = pfVar24[0xb];
    *pfVar3 = *pfVar4 - *pfVar24;
    pfVar3[1] = fVar28 - fVar25;
    pfVar3[2] = fVar1 - fVar26;
    pfVar3[3] = fVar5 - fVar27;
    fVar25 = pfVar4[8];
    fVar26 = pfVar4[9];
    fVar27 = pfVar4[10];
    fVar28 = pfVar4[0xb];
    pfVar3[4] = fVar6 - fVar10;
    pfVar3[5] = fVar7 - fVar11;
    pfVar3[6] = fVar8 - fVar12;
    pfVar3[7] = fVar9 - fVar13;
    fVar1 = pfVar4[0xc];
    fVar5 = pfVar4[0xd];
    fVar6 = pfVar4[0xe];
    fVar7 = pfVar4[0xf];
    fVar8 = pfVar24[0xc];
    fVar9 = pfVar24[0xd];
    fVar10 = pfVar24[0xe];
    fVar11 = pfVar24[0xf];
    pfVar3[8] = fVar25 - fVar14;
    pfVar3[9] = fVar26 - fVar15;
    pfVar3[10] = fVar27 - fVar16;
    pfVar3[0xb] = fVar28 - fVar17;
    pfVar3[0xc] = fVar1 - fVar8;
    pfVar3[0xd] = fVar5 - fVar9;
    pfVar3[0xe] = fVar6 - fVar10;
    pfVar3[0xf] = fVar7 - fVar11;
  }
  else {
    pfVar19 = pfVar24 + 1;
    lVar20 = (longlong)pfVar4 - (longlong)pfVar24;
    lVar21 = (longlong)pfVar3 - (longlong)pfVar24;
    lVar23 = 4;
    do {
      *(float *)(lVar21 + -4 + (longlong)pfVar19) =
           *(float *)(lVar20 + -4 + (longlong)pfVar19) - pfVar19[-1];
      *(float *)(lVar21 + (longlong)pfVar19) = *(float *)(lVar20 + (longlong)pfVar19) - *pfVar19;
      *(float *)(lVar21 + 4 + (longlong)pfVar19) =
           *(float *)(lVar20 + 4 + (longlong)pfVar19) - pfVar19[1];
      *(float *)(lVar21 + 8 + (longlong)pfVar19) =
           *(float *)(lVar20 + 8 + (longlong)pfVar19) - pfVar19[2];
      pfVar19 = pfVar19 + 4;
      lVar23 = lVar23 + -1;
    } while (lVar23 != 0);
  }
  DS1_2767830(ha(p + 0x88));
  pfVar24 = *(float **)(p + 0x88);
  lVar20 = 0;
  do {
    pfVar3 = *(float **)(p + 0x10);
    fVar25 = *pfVar24;
    pfVar4 = pfVar24 + 1;
    pfVar19 = pfVar24 + 2;
    pfVar18 = pfVar24 + 3;
    pfVar24 = pfVar24 + 4;
    *(float *)(lVar20 + *(longlong *)(p + 0x30)) =
         fVar25 * *pfVar3 + *pfVar19 * pfVar3[2] + *pfVar4 * pfVar3[1] + *pfVar18 * pfVar3[3];
    lVar20 = lVar20 + 4;
  } while (lVar20 < 0x10);
  **(float **)(p + 0x38) = **(float **)(p + 0x30);
  *(float *)(*(longlong *)(p + 0x38) + 4) = *(float *)(*(longlong *)(p + 0x30) + 4);
  *(float *)(*(longlong *)(p + 0x38) + 8) = *(float *)(*(longlong *)(p + 0x30) + 8);
  *(float *)(*(longlong *)(p + 0x38) + 0xc) = *(float *)(*(longlong *)(p + 0x30) + 0xc);
  pfVar24 = *(float **)(p + 0x90);
  pfVar3 = *(float **)(p + 0x80);
  pfVar4 = *(float **)p;
  if (((pfVar3 + 0xf < pfVar24) || (pfVar24 + 0xf < pfVar3)) &&
     ((pfVar4 + 0xf < pfVar24 || (pfVar24 + 0xf < pfVar4)))) {
    fVar25 = pfVar4[1];
    fVar26 = pfVar4[2];
    fVar27 = pfVar4[3];
    fVar28 = pfVar3[1];
    fVar1 = pfVar3[2];
    fVar5 = pfVar3[3];
    fVar6 = pfVar4[4];
    fVar7 = pfVar4[5];
    fVar8 = pfVar4[6];
    fVar9 = pfVar4[7];
    fVar10 = pfVar3[4];
    fVar11 = pfVar3[5];
    fVar12 = pfVar3[6];
    fVar13 = pfVar3[7];
    fVar14 = pfVar3[8];
    fVar15 = pfVar3[9];
    fVar16 = pfVar3[10];
    fVar17 = pfVar3[0xb];
    *pfVar24 = *pfVar3 + *pfVar4;
    pfVar24[1] = fVar28 + fVar25;
    pfVar24[2] = fVar1 + fVar26;
    pfVar24[3] = fVar5 + fVar27;
    fVar25 = pfVar4[8];
    fVar26 = pfVar4[9];
    fVar27 = pfVar4[10];
    fVar28 = pfVar4[0xb];
    pfVar24[4] = fVar6 + fVar10;
    pfVar24[5] = fVar7 + fVar11;
    pfVar24[6] = fVar8 + fVar12;
    pfVar24[7] = fVar9 + fVar13;
    fVar1 = pfVar4[0xc];
    fVar5 = pfVar4[0xd];
    fVar6 = pfVar4[0xe];
    fVar7 = pfVar4[0xf];
    fVar8 = pfVar3[0xc];
    fVar9 = pfVar3[0xd];
    fVar10 = pfVar3[0xe];
    fVar11 = pfVar3[0xf];
    pfVar24[8] = fVar25 + fVar14;
    pfVar24[9] = fVar26 + fVar15;
    pfVar24[10] = fVar27 + fVar16;
    pfVar24[0xb] = fVar28 + fVar17;
    pfVar24[0xc] = fVar1 + fVar8;
    pfVar24[0xd] = fVar5 + fVar9;
    pfVar24[0xe] = fVar6 + fVar10;
    pfVar24[0xf] = fVar7 + fVar11;
  }
  else {
    pfVar19 = pfVar3 + 1;
    lVar20 = (longlong)pfVar4 - (longlong)pfVar3;
    lVar21 = (longlong)pfVar24 - (longlong)pfVar3;
    lVar23 = 4;
    do {
      *(float *)(lVar21 + -4 + (longlong)pfVar19) =
           *(float *)(lVar20 + -4 + (longlong)pfVar19) + pfVar19[-1];
      *(float *)(lVar21 + (longlong)pfVar19) = *(float *)(lVar20 + (longlong)pfVar19) + *pfVar19;
      *(float *)(lVar21 + 4 + (longlong)pfVar19) =
           *(float *)(lVar20 + 4 + (longlong)pfVar19) + pfVar19[1];
      *(float *)(lVar21 + 8 + (longlong)pfVar19) =
           *(float *)(lVar20 + 8 + (longlong)pfVar19) + pfVar19[2];
      pfVar19 = pfVar19 + 4;
      lVar23 = lVar23 + -1;
    } while (lVar23 != 0);
  }
  puVar2 = *(uint64_t **)(p + 0x40);
  lVar20 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  do {
    lVar21 = 0;
    pfVar24 = (float *)(*(longlong *)(p + 0x40) + lVar20);
    lVar23 = 4;
    fVar25 = *pfVar24;
    fVar26 = pfVar24[1];
    fVar27 = pfVar24[2];
    fVar28 = pfVar24[3];
    do {
      pfVar3 = (float *)(lVar21 + *(longlong *)(p + 0x90));
      lVar21 = lVar21 + 0x10;
      fVar1 = *(float *)(*(longlong *)(p + 0x88) + lVar20);
      lVar20 = lVar20 + 4;
      fVar25 = fVar25 + *pfVar3 * fVar1;
      fVar26 = fVar26 + pfVar3[1] * fVar1;
      fVar27 = fVar27 + pfVar3[2] * fVar1;
      fVar28 = fVar28 + pfVar3[3] * fVar1;
      *pfVar24 = fVar25;
      pfVar24[1] = fVar26;
      pfVar24[2] = fVar27;
      pfVar24[3] = fVar28;
      lVar23 = lVar23 + -1;
    } while (lVar23 != 0);
  } while (lVar20 < 0x40);
  pfVar24 = *(float **)(p + 0x88);
  do {
    pfVar3 = *(float **)(p + 8);
    fVar25 = *pfVar24;
    pfVar4 = pfVar24 + 1;
    pfVar19 = pfVar24 + 2;
    pfVar18 = pfVar24 + 3;
    pfVar24 = pfVar24 + 4;
    *(float *)(lVar22 + *(longlong *)(p + 0x48)) =
         fVar25 * *pfVar3 + *pfVar19 * pfVar3[2] + *pfVar4 * pfVar3[1] + *pfVar18 * pfVar3[3];
    lVar22 = lVar22 + 4;
  } while (lVar22 < 0x10);
  pfVar24 = *(float **)(p + 0x18);
  pfVar3 = *(float **)(p + 0x30);
  **(float **)(p + 0x50) =
       *pfVar24 * *pfVar3 + pfVar24[2] * pfVar3[2] + pfVar24[1] * pfVar3[1] + pfVar24[3] * pfVar3[3]
  ;
  pfVar24 = *(float **)(p + 0x28);
  pfVar3 = *(float **)(p + 0x50);
  *pfVar3 = *pfVar24 + *pfVar3;
  pfVar3[1] = pfVar24[1] + pfVar3[1];
  pfVar3[2] = pfVar24[2] + pfVar3[2];
  pfVar3[3] = pfVar24[3] + pfVar3[3];
  return;
}
void DS1_2767830(longlong p)
{
  longlong lVar1;
  longlong lVar2;
  float uVar3;
  longlong lVar4;
  float fVar5;
  uint uVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  longlong lVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  longlong lVar14;
  longlong lVar15;
  int iVar16;
  float fVar17;
  float fVar18;
  longlong lStack_88;
  int aiStack_80 [12];
  ulonglong uStack_50;
  uVar6 = _DAT_183650d40;
  fVar5 = _DAT_183650ce8;
  uStack_50 = _DAT_1853e7ff8 ^ (ulonglong)&lStack_88;
  iVar12 = -1;
  lVar10 = 0;
  lStack_88 = 0;
  aiStack_80[0] = 0;
  aiStack_80[1] = 0;
  aiStack_80[2] = 0;
  aiStack_80[3] = 0;
  iVar11 = -1;
  lVar15 = -1;
  do {
    fVar18 = 0.0;
    iVar16 = 0;
    lVar14 = 0;
    do {
      if (*(int *)((longlong)aiStack_80 + lVar14) != 1) {
        iVar13 = 0;
        lVar8 = 0;
        do {
          if (aiStack_80[lVar8] == 0) {
            fVar17 = hfFloat(*(uint *)(*(longlong *)p + (lVar14 + lVar8) * 4) & uVar6);
            if (fVar18 <= fVar17) {
              lVar15 = lVar8;
              iVar11 = iVar16;
              iVar12 = iVar13;
              fVar18 = fVar17;
            }
          }
          else if (1 < aiStack_80[lVar8]) goto LAB_182767b8f;
          iVar13 = iVar13 + 1;
          lVar8 = lVar8 + 1;
        } while (iVar13 < 4);
      }
      iVar16 = iVar16 + 1;
      lVar14 = lVar14 + 4;
    } while (iVar16 < 4);
    lVar14 = lVar15 * 4;
    aiStack_80[lVar15] = aiStack_80[lVar15] + 1;
    if (iVar11 != iVar12) {
      lVar8 = *(longlong *)p;
      lVar7 = (longlong)iVar11;
      uVar3 = *(float *)(lVar8 + lVar7 * 0x10);
      *(float *)(lVar8 + lVar7 * 0x10) = *(float *)(lVar8 + lVar15 * 0x10);
      *(float *)(lVar8 + lVar15 * 0x10) = uVar3;
      lVar8 = *(longlong *)p;
      uVar3 = *(float *)(lVar8 + 4 + lVar7 * 0x10);
      *(float *)(lVar8 + 4 + lVar7 * 0x10) = *(float *)(lVar8 + 4 + lVar15 * 0x10);
      *(float *)(lVar8 + 4 + lVar15 * 0x10) = uVar3;
      lVar8 = *(longlong *)p;
      uVar3 = *(float *)(lVar8 + 8 + lVar7 * 0x10);
      *(float *)(lVar8 + 8 + lVar7 * 0x10) = *(float *)(lVar8 + 8 + lVar15 * 0x10);
      *(float *)(lVar8 + 8 + lVar15 * 0x10) = uVar3;
      lVar8 = *(longlong *)p;
      uVar3 = *(float *)(lVar8 + 0xc + lVar7 * 0x10);
      *(float *)(lVar8 + 0xc + lVar7 * 0x10) = *(float *)(lVar8 + 0xc + lVar15 * 0x10);
      *(float *)(lVar8 + 0xc + lVar15 * 0x10) = uVar3;
    }
    lVar8 = *(longlong *)p;
    *(int *)((longlong)aiStack_80 + lStack_88 + 0x20) = iVar11;
    *(int *)((longlong)aiStack_80 + lStack_88 + 0x10) = iVar12;
    fVar18 = *(float *)(lVar8 + lVar15 * 0x14);
    if (fVar18 == 0.0) goto LAB_182767b8f;
    *(float *)(lVar8 + lVar15 * 0x14) = hfFloat(0x3f800000u);
    lVar2 = lVar15 * 0x10;
    lVar8 = lVar15 * 0x10 + 8;
    lVar7 = lVar15 * 0x10 + 0xc;
    fVar18 = fVar5 / fVar18;
    lVar9 = 0;
    *(float *)(*(longlong *)p + lVar2) = fVar18 * *(float *)(*(longlong *)p + lVar2);
    *(float *)(*(longlong *)p + 4 + lVar2) = fVar18 * *(float *)(*(longlong *)p + 4 + lVar2);
    *(float *)(*(longlong *)p + lVar8) = fVar18 * *(float *)(*(longlong *)p + lVar8);
    *(float *)(*(longlong *)p + lVar7) = fVar18 * *(float *)(*(longlong *)p + lVar7);
    do {
      if (lVar9 != lVar15) {
        lVar1 = lVar14 + lVar15 * -4;
        fVar18 = *(float *)(*(longlong *)p + lVar14);
        *(float *)(*(longlong *)p + lVar14) = 0;
        lVar4 = *(longlong *)p;
        *(float *)(lVar4 + lVar1) = *(float *)(lVar4 + lVar1) - fVar18 * *(float *)(lVar4 + lVar2);
        lVar4 = *(longlong *)p;
        *(float *)(lVar4 + 4 + lVar1) =
             *(float *)(lVar4 + 4 + lVar1) - fVar18 * *(float *)(lVar4 + 4 + lVar2);
        lVar1 = *(longlong *)p + (2 - lVar15) * 4;
        *(float *)(lVar1 + lVar14) =
             *(float *)(lVar1 + lVar14) - fVar18 * *(float *)(*(longlong *)p + lVar8);
        lVar1 = *(longlong *)p + (3 - lVar15) * 4;
        *(float *)(lVar1 + lVar14) =
             *(float *)(lVar1 + lVar14) - fVar18 * *(float *)(*(longlong *)p + lVar7);
      }
      lVar9 = lVar9 + 1;
      lVar14 = lVar14 + 0x10;
    } while (lVar9 < 4);
    lStack_88 = lStack_88 + 4;
  } while (lStack_88 < 0x10);
  do {
    iVar11 = *(int *)((longlong)aiStack_80 + lVar10 + 0x1c);
    lVar15 = (longlong)iVar11;
    iVar12 = *(int *)((longlong)aiStack_80 + lVar10 + 0x2c);
    lVar14 = (longlong)iVar12;
    if (iVar12 != iVar11) {
      lVar8 = *(longlong *)p;
      uVar3 = *(float *)(lVar8 + lVar14 * 4);
      *(float *)(lVar8 + lVar14 * 4) = *(float *)(lVar8 + lVar15 * 4);
      *(float *)(lVar8 + lVar15 * 4) = uVar3;
      lVar8 = *(longlong *)p;
      uVar3 = *(float *)(lVar8 + 0x10 + lVar14 * 4);
      *(float *)(lVar8 + 0x10 + lVar14 * 4) = *(float *)(lVar8 + 0x10 + lVar15 * 4);
      *(float *)(lVar8 + 0x10 + lVar15 * 4) = uVar3;
      lVar8 = *(longlong *)p;
      uVar3 = *(float *)(lVar8 + 0x20 + lVar14 * 4);
      *(float *)(lVar8 + 0x20 + lVar14 * 4) = *(float *)(lVar8 + 0x20 + lVar15 * 4);
      *(float *)(lVar8 + 0x20 + lVar15 * 4) = uVar3;
      lVar8 = *(longlong *)p;
      uVar3 = *(float *)(lVar8 + 0x30 + lVar14 * 4);
      *(float *)(lVar8 + 0x30 + lVar14 * 4) = *(float *)(lVar8 + 0x30 + lVar15 * 4);
      *(float *)(lVar8 + 0x30 + lVar15 * 4) = uVar3;
    }
    lVar10 = lVar10 + -4;
  } while (-0xd < lVar10);
LAB_182767b8f:
  return;
}
void DS1_1ff8720
               (double *b,double *a,double c0,double c1,double d0,double d1,float rate)
{
  double dVar1;
  double dVar2;
  double dVar3;
  dVar2 = (double)rate + (double)rate;
  dVar3 = dVar2 * c1;
  dVar2 = dVar2 * d1;
  dVar1 = _DAT_183650d00 / (dVar2 + d0);
  *b = (dVar3 + c0) * dVar1;
  b[1] = (c0 - dVar3) * dVar1;
  *a = (d0 - dVar2) * dVar1;
  return;
}
void DS1_1ff5930(longlong p,double *a,double *b)
{
  *(double *)p = *a;
  *(double *)(p + 8) = a[1];
  *(double *)(p + 0x10) = *b;
  return;
}
void DS1_1ff3100(longlong p,float *input,float *output,uint n){auto*c=reinterpret_cast<float*>(p);float s1=c[5],s2=c[6];for(unsigned i=0;i<n;++i){const float x=input[i],y=x*c[0]+s1;s1=(x*c[1]-y*c[3])+s2;s2=x*c[2]-y*c[4];output[i]=y;}c[5]=s1;c[6]=s2;}
inline const uint64_t _DAT_183650d50=9223372036854775807ull;
inline const double _DAT_183658c50=[](){const uint64_t w=4611686018427387904ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const uint64_t _DAT_183658d40=9223372036854775808ull;
inline const double _DAT_18365dbf8=[](){const uint64_t w=4621256167635550208ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_18365dc64=hfFloat(1091567616u);
inline const double _DAT_183672b28=[](){const uint64_t w=4596373779694328218ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_183c96cb8=[](){const uint64_t w=4616752568008179712ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_183fc4ad0=[](){const uint64_t w=4611686018427387904ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184009128=[](){const uint64_t w=4607182328728925580ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013090=[](){const uint64_t w=4546675820609651616ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013098=[](){const uint64_t w=4576820960618480420ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130a0=[](){const uint64_t w=4578780124403189029ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130a8=[](){const uint64_t w=4579672326558701194ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130b0=[](){const uint64_t w=4580270573306896731ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130b8=[](){const uint64_t w=4580738896308127982ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130c0=[](){const uint64_t w=4580926793608794879ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130c8=[](){const uint64_t w=4581364753609447931ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130d0=[](){const uint64_t w=4591447771050964416ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130d8=[](){const uint64_t w=4591798835914444922ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130e0=[](){const uint64_t w=4591819435945416490ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130e8=[](){const uint64_t w=4593982250070758515ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130f0=[](){const uint64_t w=4594545452681425568ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840130f8=[](){const uint64_t w=4594992377062357327ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013100=[](){const uint64_t w=4595820855193503740ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013108=[](){const uint64_t w=4603547920999568760ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013110=[](){const uint64_t w=4605877145100635500ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013118=[](){const uint64_t w=4606491263173986811ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013120=[](){const uint64_t w=4606777998134377549ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013128=[](){const uint64_t w=4606778084162163432ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013130=[](){const uint64_t w=4606778084162163440ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013138=[](){const uint64_t w=4606778084162985100ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013140=[](){const uint64_t w=4607182328728065302ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013148=[](){const uint64_t w=4618401895245253334ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013150=[](){const uint64_t w=4621003321526857828ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013158=[](){const uint64_t w=4621566408440312790ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013160=[](){const uint64_t w=4621763379969820895ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013168=[](){const uint64_t w=4624462254672509770ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013170=[](){const uint64_t w=4626622751634323040ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013178=[](){const uint64_t w=4629529897705636041ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013180=[](){const uint64_t w=4634560590949798818ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013188=[](){const uint64_t w=4644843585882933654ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013190=[](){const uint64_t w=4654687508277400479ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013198=[](){const uint64_t w=4655716523326688448ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840131a0=[](){const uint64_t w=4656652619644008778ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840131a8=[](){const uint64_t w=4663592167931684874ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840131b0=[](){const uint64_t w=4668782782882114571ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840131b8=[](){const uint64_t w=4670730281381044216ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840131c0=[](){const uint64_t w=4675483585444097311ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840131c8=[](){const uint64_t w=4675730371722084352ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840131d0=[](){const uint64_t w=4679815252398925634ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840131d8=[](){const uint64_t w=13680318199235809534ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840131e0=[](){const uint64_t w=13818955671706187590ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840131e8=[](){const uint64_t w=13844938391527722416ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840131f0=[](){const uint64_t w=13898855569791679582ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _UNK_183fc4ad8=[](){const uint64_t w=4611686018427387904ull;double v;std::memcpy(&v,&w,8);return v;}();
inline double reyfx_pow(double a,double b){return std::pow(a,b);}
inline uint64_t hfBits64(double v){uint64_t b;std::memcpy(&b,&v,8);return b;}
inline uint32_t SUB84(double v,int n){return uint32_t(hfBits64(v)>>(n*8));}
inline uint64_t CONCAT44(uint32_t hi,uint32_t lo){return (uint64_t(hi)<<32)|lo;}
inline double hfDouble(uint64_t b){double v;std::memcpy(&v,&b,8);return v;}
inline void SatchOSReset(longlong p){std::memset(hp<void>(p),0,32);}
inline void SatchBQReset(longlong p){std::memset(hp<void>(p+20),0,8);}
void SatchDist_27dca50(longlong p,float *input,float *output,uint n);
void SatchDist_27dc900(longlong p);
void SatchDist_27dd7c0(longlong p);
void SatchDist_27de1e0(longlong p);
void SatchDist_27de550(longlong p,float rate);
void SatchDist_27debd0(longlong p,double rate);
void SatchDist_27944f0(longlong p);
void SatchDist_2797350(longlong p);
void SatchDist_27dca50(longlong p,float *input,float *output,uint n)
{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double *pdVar7;
  double *pdVar8;
  double *pdVar9;
  double *pdVar10;
  longlong lVar11;
  double *pdVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  uint uVar26;
  double dVar27;
  double dVar28;
  int iVar29;
  longlong lVar30;
  float *pfVar31;
  float *pfVar32;
  uint uVar33;
  ulonglong uVar34;
  uint uVar35;
  uint uVar36;
  int iVar37;
  uint uVar38;
  float fVar39;
  float fVar40;
  double dVar41;
  double dVar42;
  uint auStackX_20 [2];
  auStackX_20[0] = n;
  fVar39 = nativeDecibels(_DAT_183b90958);
  uVar38 = (int)n >> 2;
  if (0 < (int)uVar38) {
    uVar34 = (ulonglong)uVar38;
    pfVar31 = input;
    pfVar32 = output;
    do {
      fVar40 = *pfVar31;
      fVar23 = pfVar31[1];
      fVar24 = pfVar31[2];
      fVar25 = pfVar31[3];
      pfVar31 = pfVar31 + 4;
      *pfVar32 = fVar40 * fVar39;
      pfVar32[1] = fVar23 * fVar39;
      pfVar32[2] = fVar24 * fVar39;
      pfVar32[3] = fVar25 * fVar39;
      uVar34 = uVar34 - 1;
      pfVar32 = pfVar32 + 4;
    } while (uVar34 != 0);
  }
  uVar35 = n & 3;
  if (uVar35 != 1) {
    if (uVar35 != 2) {
      if (uVar35 != 3) goto LAB_1827dcb1b;
      output[(longlong)(int)n + -3] = fVar39 * input[(longlong)(int)n + -3];
    }
    output[(longlong)(int)n + -2] = fVar39 * input[(longlong)(int)n + -2];
  }
  output[(longlong)(int)n + -1] = fVar39 * input[(longlong)(int)n + -1];
LAB_1827dcb1b:
  pfVar31 = output;
  if (*(char *)(p + 0xc) != '\0') {
    SD1_28bca70(ha(p + 0x1c),hp<float>(output),hp<float>(*(float **)(p + 0x60)),hp<uint>(auStackX_20));
    pfVar31 = *(float **)(p + 0x60);
  }
  dVar28 = _DAT_183c96cb8;
  fVar39 = _DAT_18365dc64;
  dVar27 = _DAT_18365dbf8;
  iVar37 = 0;
  if (0 < (int)auStackX_20[0]) {
    do {
      pdVar7 = *(double **)(p + 0xf0);
      pdVar8 = *(double **)(p + 0xd0);
      dVar19 = (double)*pfVar31;
      dVar42 = pdVar7[1];
      dVar41 = *pdVar7;
      dVar1 = pdVar7[2];
      *pdVar7 = dVar42 * pdVar8[1] + dVar41 * *pdVar8 + dVar1 * pdVar8[2] +
                dVar19 * **(double **)(p + 0xd8);
      lVar30 = *(longlong *)(p + 0xd0);
      *(double *)(*(longlong *)(p + 0xf0) + 8) =
           dVar41 * *(double *)(lVar30 + 0x20) + dVar42 * *(double *)(lVar30 + 0x28) +
           dVar1 * *(double *)(lVar30 + 0x30) + dVar19 * *(double *)(*(longlong *)(p + 0xd8) + 8);
      lVar30 = *(longlong *)(p + 0xd0);
      *(double *)(*(longlong *)(p + 0xf0) + 0x10) =
           dVar41 * *(double *)(lVar30 + 0x40) + dVar42 * *(double *)(lVar30 + 0x48) +
           dVar1 * *(double *)(lVar30 + 0x50) + dVar19 * *(double *)(*(longlong *)(p + 0xd8) + 0x10)
      ;
      pdVar7 = *(double **)(p + 0xe0);
      pdVar8 = *(double **)(p + 0x90);
      pdVar9 = *(double **)(p + 0x78);
      dVar2 = *pdVar8;
      dVar3 = pdVar8[2];
      pdVar10 = *(double **)(p + 0x70);
      dVar4 = pdVar8[1];
      dVar42 = (double)(float)(dVar42 * pdVar7[1] + dVar41 * *pdVar7 + dVar1 * pdVar7[2] +
                              dVar19 * **(double **)(p + 0xe8));
      *pdVar8 = dVar4 * pdVar10[1] + dVar2 * *pdVar10 + dVar3 * pdVar10[2] + dVar42 * *pdVar9 +
                pdVar9[1] * dVar28 + pdVar9[2] * dVar27;
      lVar30 = *(longlong *)(p + 0x70);
      lVar11 = *(longlong *)(p + 0x78);
      *(double *)(*(longlong *)(p + 0x90) + 8) =
           dVar2 * *(double *)(lVar30 + 0x20) + dVar4 * *(double *)(lVar30 + 0x28) +
           dVar3 * *(double *)(lVar30 + 0x30) + dVar42 * *(double *)(lVar11 + 0x20) +
           *(double *)(lVar11 + 0x28) * dVar28 + *(double *)(lVar11 + 0x30) * dVar27;
      lVar30 = *(longlong *)(p + 0x70);
      lVar11 = *(longlong *)(p + 0x78);
      *(double *)(*(longlong *)(p + 0x90) + 0x10) =
           dVar2 * *(double *)(lVar30 + 0x40) + dVar4 * *(double *)(lVar30 + 0x48) +
           dVar3 * *(double *)(lVar30 + 0x50) + dVar42 * *(double *)(lVar11 + 0x40) +
           *(double *)(lVar11 + 0x48) * dVar28 + *(double *)(lVar11 + 0x50) * dVar27;
      pdVar7 = *(double **)(p + 0x80);
      pdVar8 = *(double **)(p + 0x88);
      fVar40 = (float)(dVar4 * pdVar7[1] + dVar2 * *pdVar7 + dVar3 * pdVar7[2] + dVar42 * *pdVar8 +
                       pdVar8[1] * dVar28 + pdVar8[2] * dVar27);
      if (0.0 < fVar40) {
        if (fVar39 <= fVar40) {
          fVar40 = fVar39;
        }
      }
      else {
        fVar40 = 0.0;
      }
      pdVar7 = *(double **)(p + 0x170);
      pdVar8 = *(double **)(p + 0x188);
      pdVar9 = *(double **)(p + 0x178);
      dVar13 = (double)fVar40;
      dVar42 = *pdVar8;
      dVar41 = pdVar8[1];
      dVar1 = pdVar8[2];
      dVar2 = pdVar8[3];
      dVar3 = pdVar8[4];
      dVar4 = pdVar8[5];
      pdVar8 = *(double **)(p + 400);
      dVar19 = **(double **)(p + 0x1a0);
      dVar22 = pdVar8[1] + dVar28;
      dVar20 = dVar13 + *pdVar8;
      pdVar10 = *(double **)(p + 0x160);
      dVar21 = pdVar8[2] + dVar27;
      dVar14 = (dVar41 * pdVar7[1] + dVar42 * *pdVar7 + dVar1 * pdVar7[2] + dVar2 * pdVar7[3] +
               dVar3 * pdVar7[4] + dVar4 * pdVar7[5])+(dVar22 * pdVar9[1] + dVar20 * *pdVar9 + dVar21 * pdVar9[2])+dVar19 * *pdVar10;
      dVar15 = (dVar42 * pdVar7[6] + dVar41 * pdVar7[7] + dVar1 * pdVar7[8] + dVar2 * pdVar7[9] +
               dVar3 * pdVar7[10] + dVar4 * pdVar7[0xb])+(dVar22 * pdVar9[5] + dVar20 * pdVar9[4] + dVar21 * pdVar9[6])+dVar19 * pdVar10[1];
      dVar16 = (dVar42 * pdVar7[0xc] + dVar41 * pdVar7[0xd] + dVar1 * pdVar7[0xe] +
               dVar2 * pdVar7[0xf] + dVar3 * pdVar7[0x10] + dVar4 * pdVar7[0x11])+(dVar22 * pdVar9[9] + dVar20 * pdVar9[8] + dVar21 * pdVar9[10])+dVar19 * pdVar10[2];
      dVar17 = (dVar42 * pdVar7[0x12] + dVar41 * pdVar7[0x13] + dVar1 * pdVar7[0x14] +
               dVar2 * pdVar7[0x15] + dVar3 * pdVar7[0x16] + dVar4 * pdVar7[0x17])+(dVar22 * pdVar9[0xd] + dVar20 * pdVar9[0xc] + dVar21 * pdVar9[0xe])+dVar19 * pdVar10[3];
      pfVar32 = *(float **)(p + 0x208);
      pdVar8 = *(double **)(p + 0x150);
      pdVar12 = *(double **)(p + 0x148);
      dVar18 = (dVar42 * pdVar7[0x18] + dVar41 * pdVar7[0x19] + dVar1 * pdVar7[0x1a] +
               dVar2 * pdVar7[0x1b] + dVar3 * pdVar7[0x1c] + dVar4 * pdVar7[0x1d])+(dVar22 * pdVar9[0x11] + dVar20 * pdVar9[0x10] + dVar21 * pdVar9[0x12])+dVar19 * pdVar10[4];
      dVar41 = (dVar42 * pdVar7[0x1e] + dVar41 * pdVar7[0x1f] + dVar1 * pdVar7[0x20] +
               dVar2 * pdVar7[0x21] + dVar3 * pdVar7[0x22] + dVar4 * pdVar7[0x23])+(dVar22 * pdVar9[0x15] + dVar20 * pdVar9[0x14] + dVar21 * pdVar9[0x16])+dVar19 * pdVar10[5];
      dVar42 = dVar15 * pdVar12[1] + dVar14 * *pdVar12 + dVar16 * pdVar12[2] + dVar17 * pdVar12[3] +
               dVar18 * pdVar12[4] + dVar41 * pdVar12[5] +
               dVar13 * *pdVar8 + pdVar8[1] * dVar28 + pdVar8[2] * dVar27;
      fVar40 = (float)dVar42;
      if (*pfVar32 < fVar40) {
        iVar29 = *(int *)(p + 0x1e8);
        uVar34 = (ulonglong)iVar29;
        if (fVar40 < pfVar32[uVar34 * 3]) {
          uVar36 = 0;
          while (1 < iVar29) {
            uVar33 = (int)((uint)uVar34 + uVar36) >> 1;
            uVar26 = uVar33;
            if (pfVar32[(longlong)(int)uVar33 * 3] <= fVar40) {
              uVar26 = (uint)uVar34;
              uVar36 = uVar33;
            }
            uVar34 = (ulonglong)uVar26;
            iVar29 = uVar26 - uVar36;
          }
          lVar30 = (longlong)(int)uVar36;
          fVar40 = (fVar40 - pfVar32[lVar30 * 3]) / (pfVar32[lVar30 * 3 + 3] - pfVar32[lVar30 * 3]);
          fVar40 = (_DAT_183650ce8 - fVar40) * pfVar32[lVar30 * 3 + 1] +
                   fVar40 * pfVar32[lVar30 * 3 + 4];
        }
        else {
          fVar40 = (fVar40 - pfVar32[uVar34 * 3]) * *(float *)(p + 0x1f8) + pfVar32[uVar34 * 3 + 1];
        }
      }
      else {
        fVar40 = (fVar40 - *pfVar32) * *(float *)(p + 500) + pfVar32[1];
      }
      **(double **)(p + 0x1a0) = (double)fVar40;
      **(double **)(p + 0x188) = **(double **)(p + 0x160) * **(double **)(p + 0x1a0) + dVar14;
      *(double *)(*(longlong *)(p + 0x188) + 8) =
           *(double *)(*(longlong *)(p + 0x160) + 8) * **(double **)(p + 0x1a0) + dVar15;
      *(double *)(*(longlong *)(p + 0x188) + 0x10) =
           *(double *)(*(longlong *)(p + 0x160) + 0x10) * **(double **)(p + 0x1a0) + dVar16;
      *(double *)(*(longlong *)(p + 0x188) + 0x18) =
           *(double *)(*(longlong *)(p + 0x160) + 0x18) * **(double **)(p + 0x1a0) + dVar17;
      *(double *)(*(longlong *)(p + 0x188) + 0x20) =
           *(double *)(*(longlong *)(p + 0x160) + 0x20) * **(double **)(p + 0x1a0) + dVar18;
      *(double *)(*(longlong *)(p + 0x188) + 0x28) =
           *(double *)(*(longlong *)(p + 0x160) + 0x28) * **(double **)(p + 0x1a0) + dVar41;
      **(double **)(p + 0x198) = **(double **)(p + 0x180) * **(double **)(p + 0x1a0) + dVar42;
      pdVar7 = *(double **)(p + 0x188);
      pdVar8 = *(double **)(p + 0x1a8);
      pdVar9 = *(double **)(p + 0x1b0);
      dVar42 = pdVar7[2];
      dVar41 = pdVar8[2];
      dVar1 = pdVar7[1];
      dVar2 = pdVar8[1];
      dVar3 = *pdVar8;
      dVar4 = *pdVar7;
      dVar19 = pdVar7[3];
      dVar14 = pdVar8[3];
      dVar15 = pdVar7[4];
      dVar16 = pdVar8[4];
      dVar17 = pdVar7[5];
      dVar18 = pdVar8[5];
      dVar20 = *pdVar9;
      dVar21 = pdVar9[1];
      dVar22 = pdVar9[2];
      dVar5 = **(double **)(p + 0x1b8);
      iVar37 = iVar37 + 1;
      dVar6 = **(double **)(p + 0x1a0);
      **(double **)(p + 400) = dVar13;
      *(uint64_t *)(*(longlong *)(p + 400) + 8) = 0x4012000000000000;
      *(uint64_t *)(*(longlong *)(p + 400) + 0x10) = 0x4022000000000000;
      *pfVar31 = (float)(dVar1 * dVar2 + dVar3 * dVar4 + dVar42 * dVar41 + dVar19 * dVar14 +
                         dVar15 * dVar16 + dVar17 * dVar18 + dVar13 * dVar20 + dVar21 * dVar28 +
                         dVar22 * dVar27 + dVar5 * dVar6);
      pfVar31 = pfVar31 + 1;
    } while (iVar37 < (int)auStackX_20[0]);
  }
  if (*(char *)(p + 0xc) != '\0') {
    SD1_28bcc00(ha(p + 0x3c),hp<float>(*(float **)(p + 0x60)),hp<float>(output),hp<uint>(auStackX_20));
  }
  DS1_1ff3100(ha(p + 0x22c),hp<float>(output),hp<float>(output),auStackX_20[0]);
  DS1_1ff3100(ha(p + 0x210),hp<float>(output),hp<float>(output),auStackX_20[0]);
  fVar39 = nativeDecibels(_DAT_18365dc30);
  if (0 < (int)uVar38) {
    uVar34 = (ulonglong)uVar38;
    pfVar31 = output;
    do {
      *pfVar31 = fVar39 * *pfVar31;
      pfVar31[1] = fVar39 * pfVar31[1];
      pfVar31[2] = fVar39 * pfVar31[2];
      pfVar31[3] = fVar39 * pfVar31[3];
      uVar34 = uVar34 - 1;
      pfVar31 = pfVar31 + 4;
    } while (uVar34 != 0);
  }
  if (uVar35 != 1) {
    if (uVar35 != 2) {
      if (uVar35 != 3) {
        return;
      }
      output[(longlong)(int)n + -3] = fVar39 * output[(longlong)(int)n + -3];
    }
    output[(longlong)(int)n + -2] = fVar39 * output[(longlong)(int)n + -2];
  }
  output[(longlong)(int)n + -1] = fVar39 * output[(longlong)(int)n + -1];
  return;
}
void SatchDist_27dc900(longlong p)
{
  SatchOSReset(ha(p + 0x1c));
  SatchOSReset(ha(p + 0x3c));
  SatchBQReset(ha(p + 0x210));
  SatchBQReset(ha(p + 0x22c));
  **(uint64_t **)(p + 400) = 0x4011fff440000000;
  *(uint64_t *)(*(longlong *)(p + 400) + 8) = 0x4012000000000000;
  *(uint64_t *)(*(longlong *)(p + 400) + 0x10) = 0x4022000000000000;
  **(uint64_t **)(p + 0x1a0) = 0;
  **(uint64_t **)(p + 0x188) = 0x3f07800000069b97;
  *(uint64_t *)(*(longlong *)(p + 0x188) + 8) = 0xbce9d41100000000;
  *(uint64_t *)(*(longlong *)(p + 0x188) + 0x10) = 0xbce5767878000000;
  *(uint64_t *)(*(longlong *)(p + 0x188) + 0x18) = 0xbce391cc7c000000;
  *(uint64_t *)(*(longlong *)(p + 0x188) + 0x20) = 0xbcc727e518240000;
  *(uint64_t *)(*(longlong *)(p + 0x188) + 0x28) = 0xc01119999999d2ed;
  **(uint64_t **)(p + 0x90) = 0x4011fffffffff3db;
  *(uint64_t *)(*(longlong *)(p + 0x90) + 8) = 0x4011fff434219f6d;
  *(uint64_t *)(*(longlong *)(p + 0x90) + 0x10) = 0xbd9b85f632000000;
  return;
}
void SatchDist_27dd7c0(longlong p)
{
  longlong lVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  float fVar6;
  longlong *plVar7;
  longlong lVar8;
  int iVar9;
  float fVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  uint uVar22;
  uint uVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  uint uVar30;
  uint uVar31;
  dVar2 = _DAT_1840131f0;
  dVar25 = _DAT_1840131e8;
  dVar11 = _DAT_184013158;
  dVar14 = _DAT_184013090;
  dVar21 = _DAT_183650d00;
  fVar10 = *(float *)(p + 0x14);
  plVar7 = (longlong *)(p + 0x70);
  *(uint64_t *)*plVar7 = 0xc03546cefa8d9df5;
  dVar28 = (double)fVar10 * _DAT_184013130;
  *(uint64_t *)(*plVar7 + 8) = 0;
  dVar20 = (double)fVar10 * _DAT_184013138;
  dVar28 = dVar28 - dVar21;
  *(uint64_t *)(*plVar7 + 0x10) = 0;
  dVar20 = (dVar20 - dVar21) * _DAT_184013140;
  *(double *)(*plVar7 + 0x20) = dVar25 / dVar28;
  *(double *)(*plVar7 + 0x28) = dVar11 / dVar28;
  dVar11 = _DAT_1840131c0 / dVar28;
  *(double *)(*plVar7 + 0x30) = dVar14 / dVar28;
  dVar20 = dVar20 / dVar28;
  *(double *)(*plVar7 + 0x40) = dVar2 / dVar28;
  *(double *)(*plVar7 + 0x48) = dVar11;
  *(double *)(*plVar7 + 0x50) =
       ((dVar21 - (double)*(float *)(p + 0x14) * _DAT_184013120) * _DAT_1840131c8) /
       ((double)*(float *)(p + 0x14) * dVar28);
  **(uint64_t **)(p + 0x78) = 0xc03546cefa8d9df5;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 8) = 0x403546cefa8d9df5;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x10) = 0;
  *(double *)(*(longlong *)(p + 0x78) + 0x20) = dVar25 / dVar28;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x28) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x30) = 0;
  *(double *)(*(longlong *)(p + 0x78) + 0x40) = dVar2 / dVar28;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x48) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x50) = 0;
  dVar14 = _DAT_1840131d8;
  **(double **)(p + 0x80) = dVar20;
  *(double *)(*(longlong *)(p + 0x80) + 8) = dVar14 / dVar28;
  *(double *)(*(longlong *)(p + 0x80) + 0x10) =
       (((double)*(float *)(p + 0x14) * _DAT_184013128 - dVar21) * _DAT_184009128) / dVar28;
  **(double **)(p + 0x88) = dVar20;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x10) = 0;
  fVar10 = *(float *)(p + 4);
  if (*(char *)(p + 0xc) != '\0') {
    fVar10 = fVar10 * _DAT_18365dc28;
  }
  SatchDist_27debd0(ha(plVar7),(double)fVar10);
  fVar10 = *(float *)(p + 0x10);
  dVar2 = (double)fVar10;
  dVar12 = reyfx_pow(dVar2,_DAT_183658c50);
  dVar28 = dVar2 * _DAT_183672b28;
  dVar25 = (double)*(float *)(p + 0x18);
  dVar13 = dVar25 * dVar12;
  dVar14 = (double)(*(float *)(p + 0x18) * fVar10);
  dVar20 = dVar14 * _DAT_1840130c8;
  dVar15 = reyfx_pow(dVar25,_DAT_183658c50);
  dVar24 = dVar15 * _DAT_1840130d8;
  dVar5 = dVar25 * _DAT_1840130d8;
  uVar22 = (uint)_DAT_183658d40;
  uVar23 = (uint)((ulonglong)_DAT_183658d40 >> 0x20);
  dVar29 = hfDouble(CONCAT44((uint)(hfBits64(dVar28) >> 0x20) ^ uVar23,SUB84(dVar28,0) ^ uVar22)) -
           _DAT_183650d00;
  dVar11 = dVar13 * _DAT_1840130a8;
  uVar30 = SUB84(dVar5,0) ^ uVar22;
  uVar31 = (uint)(hfBits64(dVar5) >> 0x20) ^ uVar23;
  dVar19 = dVar12 * _DAT_1840130f0;
  dVar4 = (dVar5 + dVar21) - dVar24;
  dVar26 = (hfDouble(CONCAT44(uVar31,uVar30)) - dVar20) + dVar24;
  dVar17 = dVar11 + dVar19;
  dVar3 = dVar20 + dVar28 + dVar4;
  dVar20 = dVar26 + dVar29 + dVar17;
  dVar27 = hfDouble(CONCAT44((uint)(hfBits64(dVar14) >> 0x20) ^ uVar23,SUB84(dVar14,0) ^ uVar22));
  dVar16 = dVar2 * _DAT_184013118;
  dVar17 = ((((hfDouble(CONCAT44(uVar31,uVar30)) - dVar2 * _DAT_1840130f8) + dVar17) -
            dVar14 * _DAT_1840130b0) + dVar24) - _DAT_183650d00;
  dVar25 = (dVar16 - _DAT_183650d00) * dVar25;
  dVar29 = dVar12 * _DAT_184013100 + dVar29;
  dVar24 = dVar13 * _DAT_1840130c0;
  dVar2 = (dVar28 - dVar12 * _DAT_184013100) + _DAT_183650d00;
  plVar7 = (longlong *)(p + 0x130);
  dVar18 = dVar12 * _DAT_1840131e0;
  *(uint64_t *)*plVar7 = 0xc08e38f1a3e6405f;
  dVar26 = dVar24 + dVar26 + dVar29;
  dVar28 = dVar13 * _DAT_1840130b8;
  *(uint64_t *)(*plVar7 + 8) = 0xc08e38f1a3e6405f;
  dVar24 = dVar20 * _DAT_1840131b0;
  *(uint64_t *)(*plVar7 + 0x10) = 0;
  dVar20 = dVar20 * _DAT_1840131a8;
  *(uint64_t *)(*plVar7 + 0x18) = 0;
  *(uint64_t *)(*plVar7 + 0x20) = 0;
  *(uint64_t *)(*plVar7 + 0x28) = 0;
  *(uint64_t *)(*plVar7 + 0x30) = 0xc0e631d1745d1746;
  dVar11 = ((dVar3 - dVar19) - dVar11) * _DAT_1840131a8;
  *(double *)(*plVar7 + 0x38) = (((dVar18 - dVar28) + dVar3) * _DAT_1840131d0) / dVar26;
  dVar19 = dVar17 * _DAT_1840131b8;
  dVar17 = dVar17 * _DAT_184013198;
  *(double *)(*plVar7 + 0x40) = dVar24 / dVar26;
  dVar28 = dVar27 * _DAT_184013180;
  *(double *)(*plVar7 + 0x48) = dVar19 / dVar26;
  *(double *)(*plVar7 + 0x50) = dVar28 / dVar26;
  dVar28 = dVar4 * _DAT_184013190;
  dVar4 = dVar4 * _DAT_184013188;
  *(uint64_t *)(*plVar7 + 0x58) = 0;
  *(uint64_t *)(*plVar7 + 0x60) = 0;
  *(double *)(*plVar7 + 0x68) = dVar20 / dVar26;
  dVar20 = dVar14 * _DAT_184013178;
  *(double *)(*plVar7 + 0x70) = dVar11 / dVar26;
  *(double *)(*plVar7 + 0x78) = dVar28 / dVar26;
  *(double *)(*plVar7 + 0x80) = dVar20 / dVar26;
  *(uint64_t *)(*plVar7 + 0x88) = 0;
  *(uint64_t *)(*plVar7 + 0x90) = 0;
  *(double *)(*plVar7 + 0x98) = dVar17 / dVar26;
  *(double *)(*plVar7 + 0xa0) = dVar4 / dVar26;
  dVar20 = dVar25 * _DAT_184013160;
  *(double *)(*plVar7 + 0xa8) =
       (((((((double)*(float *)(p + 0x10) * _DAT_1840130e0 - dVar12 * _DAT_1840130e8) -
           dVar13 * _DAT_1840130a0) + dVar14 * _DAT_184013098) - dVar15 * _DAT_1840130d0) + (dVar5 + dVar21)) * _DAT_1840131a0) / dVar26;
  dVar21 = dVar25 * _DAT_184013170;
  dVar25 = dVar25 * _DAT_184013150;
  *(double *)(*plVar7 + 0xb0) = dVar20 / dVar26;
  dVar20 = dVar27 * _DAT_184013168;
  *(uint64_t *)(*plVar7 + 0xb8) = 0;
  *(uint64_t *)(*plVar7 + 0xc0) = 0;
  *(double *)(*plVar7 + 200) = dVar20 / dVar26;
  *(double *)(*plVar7 + 0xd0) = (dVar14 * _DAT_184013168) / dVar26;
  dVar20 = dVar2 * _DAT_184013170;
  dVar2 = dVar2 * _DAT_184013150;
  *(double *)(*plVar7 + 0xd8) = dVar21 / dVar26;
  *(double *)(*plVar7 + 0xe0) = dVar20 / dVar26;
  dVar20 = dVar27 * _DAT_184013148;
  *(uint64_t *)(*plVar7 + 0xe8) = 0;
  *(uint64_t *)(*plVar7 + 0xf0) = 0;
  *(double *)(*plVar7 + 0xf8) = dVar20 / dVar26;
  *(double *)(*plVar7 + 0x100) = (dVar14 * _DAT_184013148) / dVar26;
  *(double *)(*plVar7 + 0x108) = dVar25 / dVar26;
  *(double *)(*plVar7 + 0x110) = dVar2 / dVar26;
  *(uint64_t *)(*plVar7 + 0x118) = 0xc0222e8ba2e8ba2f;
  **(uint64_t **)(p + 0x138) = 0xc08e38f1a3e6405f;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 8) = 0x408e38f1a3e6405f;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x20) = 0xc0e631d1745d1746;
  dVar14 = dVar14 * _DAT_184013108;
  dVar27 = dVar27 * _DAT_184013108;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x28) = 0x40e631d1745d1746;
  dVar16 = _DAT_183650d00 - dVar16;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x30) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x40) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x48) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x50) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x60) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x68) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x70) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x80) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x88) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0x90) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0xa0) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0xa8) = 0xc02145d1745d1746;
  *(uint64_t *)(*(longlong *)(p + 0x138) + 0xb0) = 0;
  **(uint64_t **)(p + 0x140) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x140) + 8) = 0xc197d78400000000;
  *(uint64_t *)(*(longlong *)(p + 0x140) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x140) + 0x18) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x140) + 0x20) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x140) + 0x28) = 0;
  **(uint64_t **)(p + 0x1a8) = 0;
  *(double *)(*(longlong *)(p + 0x1a8) + 8) = dVar14 / dVar26;
  *(double *)(*(longlong *)(p + 0x1a8) + 0x10) = dVar27 / dVar26;
  dVar29 = dVar29 * _DAT_184013110;
  *(double *)(*(longlong *)(p + 0x1a8) + 0x18) =
       (dVar16 * (double)*(float *)(p + 0x18) * _DAT_184013110) / dVar26;
  *(double *)(*(longlong *)(p + 0x1a8) + 0x20) = dVar29 / dVar26;
  *(uint64_t *)(*(longlong *)(p + 0x1a8) + 0x28) = 0x3fed1745d1745d17;
  **(uint64_t **)(p + 0x1b0) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x1b0) + 8) = 0x3feba2e8ba2e8ba3;
  *(uint64_t *)(*(longlong *)(p + 0x1b0) + 0x10) = 0;
  **(uint64_t **)(p + 0x1b8) = 0;
  **(uint64_t **)(p + 0x148) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x148) + 8) = 0x3ff0000000000000;
  *(uint64_t *)(*(longlong *)(p + 0x148) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x148) + 0x18) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x148) + 0x20) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x148) + 0x28) = 0;
  **(uint64_t **)(p + 0x150) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x150) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x150) + 0x10) = 0;
  **(uint64_t **)(p + 0x158) = 0;
  fVar10 = *(float *)(p + 4);
  if (*(char *)(p + 0xc) != '\0') {
    fVar10 = fVar10 * _DAT_18365dc28;
  }
  SatchDist_27de550(ha((longlong)plVar7),fVar10);
  fVar10 = (float)**(double **)(p + 0x180);
  iVar9 = 0;
  if (0 < *(int *)(p + 0x1e4)) {
    lVar8 = 0;
    do {
      lVar1 = *(longlong *)(p + 0x208);
      iVar9 = iVar9 + 1;
      *(float *)(lVar8 + lVar1) =
           *(float *)(lVar8 + 8 + lVar1) - fVar10 * *(float *)(lVar8 + 4 + lVar1);
      lVar8 = lVar8 + 0xc;
    } while (iVar9 < *(int *)(p + 0x1e4));
  }
  fVar6 = _DAT_183650ce8;
  *(float *)(p + 500) = *(float *)(p + 0x1fc) / (_DAT_183650ce8 - *(float *)(p + 0x1fc) * fVar10);
  *(float *)(p + 0x1f8) = *(float *)(p + 0x200) / (fVar6 - *(float *)(p + 0x200) * fVar10);
  return;
}
void SatchDist_27de1e0(longlong p)
{
  ulonglong *puVar1;
  uint8_t (*pauVar2) [16];
  uint64_t *puVar3;
  ulonglong uVar4;
  uint64_t *puVar5;
  double dVar14;
  double dVar15;
  double dVar28;
  double dVar29;
  double dVar30;
  double dVar31;
  double dVar32;
  double dVar33;
  double *pdVar34;
  double *pdVar35;
  uint64_t uVar36;
  double *pdVar37;
  double *pdVar38;
  longlong lVar39;
  longlong lVar40;
  double *pdVar41;
  longlong lVar42;
  longlong lVar43;
  longlong lVar44;
  longlong lVar45;
  longlong lVar46;
  float fVar47;
  puVar1 = (ulonglong *)(p + 0xd0);
  *(uint64_t *)*puVar1 = 0xc1e45d2653584e7a;
  *(uint64_t *)(*puVar1 + 8) = 0xc1e45d2650af749b;
  *(uint64_t *)(*puVar1 + 0x10) = 0xc1744a88882b9310;
  *(uint64_t *)(*puVar1 + 0x20) = 0xc219746fe4db51c2;
  *(uint64_t *)(*puVar1 + 0x28) = 0xc219746fe4db51c2;
  *(uint64_t *)(*puVar1 + 0x30) = 0xc1a95d2aaa3677d4;
  *(uint64_t *)(*puVar1 + 0x40) = 0xc28f27d8ded0aaab;
  *(uint64_t *)(*puVar1 + 0x48) = 0xc28f27d8ded0aaab;
  *(uint64_t *)(*puVar1 + 0x50) = 0xc21f0b5dfc7b7604;
  **(uint64_t **)(p + 0xd8) = 0xc1e45d2653584e7a;
  *(uint64_t *)(*(longlong *)(p + 0xd8) + 8) = 0xc219746fe4db51c2;
  *(uint64_t *)(*(longlong *)(p + 0xd8) + 0x10) = 0xc28f27d8ded0aaab;
  **(uint64_t **)(p + 0xe0) = 0x3ff0000000000000;
  *(uint64_t *)(*(longlong *)(p + 0xe0) + 8) = 0x3ff0000000000000;
  *(uint64_t *)(*(longlong *)(p + 0xe0) + 0x10) = 0x3ff0000000000000;
  **(uint64_t **)(p + 0xe8) = 0x3ff0000000000000;
  fVar47 = *(float *)(p + 4);
  if (*(char *)(p + 0xc) != '\0') {
    fVar47 = fVar47 * _DAT_18365dc28;
  }
  pdVar41 = (double *)*puVar1;
  lVar45 = 0;
  pauVar2 = *(uint8_t (**) [16])(p + 0x110);
  dVar28 = _DAT_183650d00 / ((double)fVar47 + (double)fVar47);
    lVar46 = 0;
  lVar42 = (8U - lVar46 >> 2) + 1;
  lVar39 = lVar46 + lVar42 * 4;
  pdVar38 = (double *)(*pauVar2 + lVar46 * 8 + 8);
  lVar43 = lVar42;
  do {
    pdVar37 = pdVar38 + 4;
    pdVar38[-1] = dVar28 * *(double *)
                            ((uint8_t *)((longlong)pdVar41 + (-0x28 - (longlong)pauVar2)) +
                            (longlong)pdVar37);
    *pdVar38 = dVar28 * *(double *)
                         ((uint8_t *)((longlong)pdVar41 + (-0x20 - (longlong)pauVar2)) +
                         (longlong)pdVar37);
    pdVar38[1] = dVar28 * *(double *)
                           ((uint8_t *)((longlong)pdVar41 + (-0x18 - (longlong)pauVar2)) +
                           (longlong)pdVar37);
    pdVar38[2] = dVar28 * *(double *)
                           ((uint8_t *)((longlong)pdVar41 + (-0x10 - (longlong)pauVar2)) +
                           (longlong)pdVar37);
    lVar43 = lVar43 + -1;
    pdVar38 = pdVar37;
  } while (lVar43 != 0);
  if (lVar39 < 0xc) {
    lVar39 = 0xc - lVar39;
    pdVar38 = (double *)(pauVar2[lVar42 * 2] + lVar46 * 8);
    do {
      *pdVar38 = dVar28 * *(double *)
                           ((uint8_t *)((longlong)pdVar41 + (-8 - (longlong)pauVar2)) +
                           (longlong)(pdVar38 + 1));
      lVar39 = lVar39 + -1;
      pdVar38 = pdVar38 + 1;
    } while (lVar39 != 0);
  }
  pdVar41 = *(double **)(p + 0xd8);
  pdVar38 = *(double **)(p + 0x118);
  *pdVar38 = dVar28 * *pdVar41;
  pdVar38[1] = dVar28 * pdVar41[1];
  pdVar38[2] = dVar28 * pdVar41[2];
  pdVar38[3] = dVar28 * pdVar41[3];
  pauVar2 = *(uint8_t (**) [16])(p + 0x108);
  pdVar41 = *(double **)(p + 0x110);
  pdVar38 = *(double **)(p + 0x100);
  lVar46=0;lVar46=0;
  pdVar37 = pdVar41 + lVar46 + 1;
  lVar39 = (longlong)pdVar38 - (longlong)pdVar41;
  lVar43 = (longlong)pauVar2 - (longlong)pdVar41;
  lVar42 = (8U - lVar46 >> 2) + 1;
  lVar46 = lVar46 + lVar42 * 4;
  do {
    *(double *)(lVar43 + -8 + (longlong)pdVar37) =
         *(double *)(lVar39 + -8 + (longlong)pdVar37) - pdVar37[-1];
    *(double *)(lVar43 + (longlong)pdVar37) = *(double *)(lVar39 + (longlong)pdVar37) - *pdVar37;
    *(double *)(lVar43 + 8 + (longlong)pdVar37) =
         *(double *)(lVar39 + 8 + (longlong)pdVar37) - pdVar37[1];
    *(double *)(lVar43 + 0x10 + (longlong)pdVar37) =
         *(double *)(lVar39 + 0x10 + (longlong)pdVar37) - pdVar37[2];
    pdVar37 = pdVar37 + 4;
    lVar42 = lVar42 + -1;
  } while (lVar42 != 0);
  if (lVar46 < 0xc) {
    pdVar37 = pdVar41 + lVar46;
    lVar46 = 0xc - lVar46;
    do {
      *(double *)((longlong)pdVar37 + ((longlong)pauVar2 - (longlong)pdVar41)) =
           *(double *)((longlong)pdVar37 + ((longlong)pdVar38 - (longlong)pdVar41)) - *pdVar37;
      pdVar37 = pdVar37 + 1;
      lVar46 = lVar46 + -1;
    } while (lVar46 != 0);
  }
  SatchDist_27944f0(ha(p + 0x108));
  puVar3 = *(uint64_t **)(p + 0x120);
  lVar42 = 3;
  lVar39 = 0;
  lVar46 = 0;
  lVar43 = 3;
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  pauVar2 = *(uint8_t (**) [16])(p + 0x120);
  do {
    lVar40 = *(longlong *)(p + 0x108);
    dVar28 = *(double *)(*(longlong *)(p + 0xe0) + lVar39);
    lVar39 = lVar39 + 8;
    pdVar41 = (double *)(lVar46 + lVar40);
    dVar14 = dVar28 * pdVar41[1] + *(double *)(*pauVar2 + 8);
    {const double packHi=dVar14,packLo=dVar28 * *pdVar41 + *(double *)*pauVar2;auto*packDst=reinterpret_cast<double*>(&(*pauVar2));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar41 = (double *)(lVar46 + 0x10 + lVar40);
    lVar46 = lVar46 + 0x20;
    dVar14 = pdVar41[1] * dVar28 + *(double *)(pauVar2[1] + 8);
    {const double packHi=dVar14,packLo=*pdVar41 * dVar28 + *(double *)pauVar2[1];auto*packDst=reinterpret_cast<double*>(&(pauVar2[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar43 = lVar43 + -1;
  } while (lVar43 != 0);
  pauVar2 = *(uint8_t (**) [16])(p + 0x110);
  pdVar41 = *(double **)(p + 0x100);
    lVar46 = 0;
  lVar40 = (longlong)pdVar41 - (longlong)pauVar2;
  pdVar38 = (double *)(*pauVar2 + lVar46 * 8 + 8);
  lVar44 = (8U - lVar46 >> 2) + 1;
  lVar39 = lVar46 + lVar44 * 4;
  lVar43 = lVar44;
  do {
    pdVar38[-1] = *(double *)(lVar40 + -8 + (longlong)pdVar38) + pdVar38[-1];
    *pdVar38 = *(double *)(lVar40 + (longlong)pdVar38) + *pdVar38;
    pdVar38[1] = *(double *)(lVar40 + 8 + (longlong)pdVar38) + pdVar38[1];
    pdVar38[2] = *(double *)(lVar40 + 0x10 + (longlong)pdVar38) + pdVar38[2];
    pdVar38 = pdVar38 + 4;
    lVar43 = lVar43 + -1;
  } while (lVar43 != 0);
  if (lVar39 < 0xc) {
    pdVar38 = (double *)(pauVar2[lVar44 * 2] + lVar46 * 8);
    lVar39 = 0xc - lVar39;
    do {
      *pdVar38 = *(double *)((longlong)pdVar38 + ((longlong)pdVar41 - (longlong)pauVar2)) + *pdVar38
      ;
      pdVar38 = pdVar38 + 1;
      lVar39 = lVar39 + -1;
    } while (lVar39 != 0);
  }
  puVar3 = (uint64_t *)*puVar1;
  lVar46 = 0;
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  puVar3[4] = 0;
  puVar3[5] = 0;
  puVar3[6] = 0;
  puVar3[7] = 0;
  puVar3[8] = 0;
  puVar3[9] = 0;
  puVar3[10] = 0;
  puVar3[0xb] = 0;
  do {
    uVar4 = *puVar1;
    lVar43 = 0;
    lVar40 = 3;
    lVar39 = lVar46;
    do {
      lVar44 = *(longlong *)(p + 0x108);
      dVar28 = *(double *)(lVar39 + *(longlong *)(p + 0x110));
      lVar39 = lVar39 + 8;
      pdVar41 = (double *)(lVar43 + lVar44);
      dVar14 = dVar28 * pdVar41[1] + ((double *)(lVar46 + uVar4))[1];
      {const double packHi=dVar14,packLo=dVar28 * *pdVar41 + *(double *)(lVar46 + uVar4);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar46 + uVar4)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar41 = (double *)(lVar43 + 0x10 + lVar44);
      lVar43 = lVar43 + 0x20;
      pdVar38 = (double *)(lVar46 + 0x10 + uVar4);
      dVar14 = dVar28 * pdVar41[1] + pdVar38[1];
      {const double packHi=dVar14,packLo=dVar28 * *pdVar41 + *pdVar38;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar46 + 0x10 + uVar4)));packDst[0]=packLo;packDst[1]=packHi;}
      dVar28 = _UNK_183fc4ad8;
      dVar14 = _DAT_183fc4ad0;
      lVar40 = lVar40 + -1;
    } while (lVar40 != 0);
    lVar46 = lVar46 + 0x20;
  } while (lVar46 < 0x60);
  pauVar2 = *(uint8_t (**) [16])(p + 0x108);
  dVar15 = *(double *)(*pauVar2 + 8) * _UNK_183fc4ad8;
  {const double packHi=dVar15,packLo=*(double *)*pauVar2 * _DAT_183fc4ad0;auto*packDst=reinterpret_cast<double*>(&(*pauVar2));packDst[0]=packLo;packDst[1]=packHi;}
  dVar15 = *(double *)(pauVar2[1] + 8) * dVar28;
  {const double packHi=dVar15,packLo=*(double *)pauVar2[1] * dVar14;auto*packDst=reinterpret_cast<double*>(&(pauVar2[1]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar15 = *(double *)(pauVar2[2] + 8) * dVar28;
  {const double packHi=dVar15,packLo=*(double *)pauVar2[2] * dVar14;auto*packDst=reinterpret_cast<double*>(&(pauVar2[2]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar28 = *(double *)(pauVar2[3] + 8) * dVar28;
  {const double packHi=dVar28,packLo=*(double *)pauVar2[3] * dVar14;auto*packDst=reinterpret_cast<double*>(&(pauVar2[3]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar28 = *(double *)(pauVar2[4] + 8);
  *(double *)pauVar2[4] = *(double *)pauVar2[4] + *(double *)pauVar2[4];
  dVar14 = *(double *)pauVar2[5];
  *(double *)(pauVar2[4] + 8) = dVar28 + dVar28;
  dVar28 = *(double *)(pauVar2[5] + 8);
  *(double *)pauVar2[5] = dVar14 + dVar14;
  *(double *)(pauVar2[5] + 8) = dVar28 + dVar28;
  pdVar41 = *(double **)(p + 0x108);
  do {
    pdVar37 = *(double **)(p + 0x118);
    dVar28 = *pdVar41;
    pdVar34 = pdVar41 + 1;
    pdVar38 = pdVar41 + 2;
    pdVar35 = pdVar41 + 3;
    pdVar41 = pdVar41 + 4;
    *(double *)(lVar45 + *(longlong *)(p + 0xd8)) =
         *pdVar34 * pdVar37[1] + *pdVar35 * pdVar37[3] + dVar28 * *pdVar37 + *pdVar38 * pdVar37[2];
    lVar45 = lVar45 + 8;
    lVar42 = lVar42 + -1;
  } while (lVar42 != 0);
  puVar3 = *(uint64_t **)(p + 0x120);
  puVar5 = *(uint64_t **)(p + 0xe0);
  uVar36 = puVar3[1];
  *puVar5 = *puVar3;
  puVar5[1] = uVar36;
  uVar36 = puVar3[3];
  puVar5[2] = puVar3[2];
  puVar5[3] = uVar36;
  pdVar41 = *(double **)(p + 0x120);
  pdVar38 = *(double **)(p + 0x118);
  **(double **)(p + 0x128) =
       pdVar41[1] * pdVar38[1] + pdVar41[3] * pdVar38[3] +
       *pdVar41 * *pdVar38 + pdVar41[2] * pdVar38[2];
  pdVar41 = *(double **)(p + 0xe8);
  pdVar38 = *(double **)(p + 0x128);
  *pdVar41 = *pdVar41 + *pdVar38;
  pdVar41[1] = pdVar38[1] + pdVar41[1];
  return;
}
void SatchDist_27de550(longlong p,float rate)
{
  double *pdVar1;
  double *pdVar2;
  uint64_t *puVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  double *pdVar7;
  longlong lVar8;
  double dVar11;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double *pdVar29;
  double *pdVar30;
  double *pdVar31;
  double *pdVar32;
  longlong lVar33;
  longlong lVar34;
  uint8_t (*pauVar35) [16];
  longlong lVar36;
  longlong lVar37;
  longlong lVar38;
  puVar3 = *(uint64_t **)(p + 0x98);
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  puVar3[4] = 0;
  puVar3[5] = 0;
  lVar38 = 4;
  puVar3[6] = 0;
  puVar3[7] = 0;
  puVar3[8] = 0;
  puVar3[9] = 0;
  puVar3[10] = 0;
  puVar3[0xb] = 0;
  puVar3[0xc] = 0;
  puVar3[0xd] = 0;
  puVar3[0xe] = 0;
  puVar3[0xf] = 0;
  puVar3[0x10] = 0;
  puVar3[0x11] = 0;
  puVar3[0x12] = 0;
  puVar3[0x13] = 0;
  puVar3[0x14] = 0;
  puVar3[0x15] = 0;
  puVar3[0x16] = 0;
  puVar3[0x17] = 0;
  puVar3[0x18] = 0;
  puVar3[0x19] = 0;
  puVar3[0x1a] = 0;
  puVar3[0x1b] = 0;
  puVar3[0x1c] = 0;
  puVar3[0x1d] = 0;
  puVar3[0x1e] = 0;
  puVar3[0x1f] = 0;
  puVar3[0x20] = 0;
  puVar3[0x21] = 0;
  puVar3[0x22] = 0;
  puVar3[0x23] = 0;
  dVar11 = (double)(rate + rate);
  **(double **)(p + 0x98) = dVar11;
  *(double *)(*(longlong *)(p + 0x98) + 0x38) = dVar11;
  *(double *)(*(longlong *)(p + 0x98) + 0x70) = dVar11;
  *(double *)(*(longlong *)(p + 0x98) + 0xa8) = dVar11;
  *(double *)(*(longlong *)(p + 0x98) + 0xe0) = dVar11;
  *(double *)(*(longlong *)(p + 0x98) + 0x118) = dVar11;
  uVar4 = *(ulonglong *)p;
  uVar5 = *(ulonglong *)(p + 0xa0);
  uVar6 = *(ulonglong *)(p + 0x98);
  lVar33=0;lVar33=0;
  pdVar32 = (double *)(uVar4 + 8 + lVar33 * 8);
  lVar34 = uVar6 - uVar4;
  lVar36 = uVar5 - uVar4;
  lVar37 = (0x20U - lVar33 >> 2) + 1;
  lVar33 = lVar33 + lVar37 * 4;
  do {
    *(double *)(lVar36 + -8 + (longlong)pdVar32) =
         *(double *)(lVar34 + -8 + (longlong)pdVar32) - pdVar32[-1];
    *(double *)(lVar36 + (longlong)pdVar32) = *(double *)(lVar34 + (longlong)pdVar32) - *pdVar32;
    *(double *)(lVar36 + 8 + (longlong)pdVar32) =
         *(double *)(lVar34 + 8 + (longlong)pdVar32) - pdVar32[1];
    *(double *)(lVar36 + 0x10 + (longlong)pdVar32) =
         *(double *)(lVar34 + 0x10 + (longlong)pdVar32) - pdVar32[2];
    pdVar32 = pdVar32 + 4;
    lVar37 = lVar37 + -1;
  } while (lVar37 != 0);
  if (lVar33 < 0x24) {
    pdVar32 = (double *)(uVar4 + lVar33 * 8);
    lVar33 = 0x24 - lVar33;
    do {
      *(double *)((uVar5 - uVar4) + (longlong)pdVar32) =
           *(double *)((uVar6 - uVar4) + (longlong)pdVar32) - *pdVar32;
      pdVar32 = pdVar32 + 1;
      lVar33 = lVar33 + -1;
    } while (lVar33 != 0);
  }
  SatchDist_2797350(ha(p + 0xa0));
  pdVar32 = *(double **)(p + 0xa0);
  lVar33 = 0;
  lVar34 = 6;
  do {
    pdVar7 = *(double **)(p + 0x10);
    dVar11 = *pdVar32;
    pdVar29 = pdVar32 + 1;
    pdVar2 = pdVar32 + 2;
    pdVar30 = pdVar32 + 3;
    pdVar1 = pdVar32 + 4;
    pdVar31 = pdVar32 + 5;
    pdVar32 = pdVar32 + 6;
    *(double *)(lVar33 + *(longlong *)(p + 0x30)) =
         *pdVar29 * pdVar7[1] + pdVar7[3] * *pdVar30 + *pdVar31 * pdVar7[5] +
         dVar11 * *pdVar7 + pdVar7[2] * *pdVar2 + *pdVar1 * pdVar7[4];
    lVar33 = lVar33 + 8;
    lVar34 = lVar34 + -1;
  } while (lVar34 != 0);
  **(uint64_t **)(p + 0x38) = **(uint64_t **)(p + 0x30);
  *(uint64_t *)(*(longlong *)(p + 0x38) + 8) = *(uint64_t *)(*(longlong *)(p + 0x30) + 8);
  *(uint64_t *)(*(longlong *)(p + 0x38) + 0x10) = *(uint64_t *)(*(longlong *)(p + 0x30) + 0x10);
  *(uint64_t *)(*(longlong *)(p + 0x38) + 0x18) = *(uint64_t *)(*(longlong *)(p + 0x30) + 0x18);
  *(uint64_t *)(*(longlong *)(p + 0x38) + 0x20) = *(uint64_t *)(*(longlong *)(p + 0x30) + 0x20);
  *(uint64_t *)(*(longlong *)(p + 0x38) + 0x28) = *(uint64_t *)(*(longlong *)(p + 0x30) + 0x28);
  uVar4 = *(ulonglong *)(p + 0xa8);
  uVar5 = *(ulonglong *)(p + 0x98);
  uVar6 = *(ulonglong *)p;
  lVar33=0;lVar33=0;
  pdVar32 = (double *)(uVar5 + 8 + lVar33 * 8);
  lVar38 = uVar6 - uVar5;
  lVar34 = uVar4 - uVar5;
  lVar36 = (0x20U - lVar33 >> 2) + 1;
  lVar33 = lVar33 + lVar36 * 4;
  do {
    *(double *)(lVar34 + -8 + (longlong)pdVar32) =
         *(double *)(lVar38 + -8 + (longlong)pdVar32) + pdVar32[-1];
    *(double *)(lVar34 + (longlong)pdVar32) = *(double *)(lVar38 + (longlong)pdVar32) + *pdVar32;
    *(double *)(lVar34 + 8 + (longlong)pdVar32) =
         *(double *)(lVar38 + 8 + (longlong)pdVar32) + pdVar32[1];
    *(double *)(lVar34 + 0x10 + (longlong)pdVar32) =
         *(double *)(lVar38 + 0x10 + (longlong)pdVar32) + pdVar32[2];
    pdVar32 = pdVar32 + 4;
    lVar36 = lVar36 + -1;
  } while (lVar36 != 0);
  if (lVar33 < 0x24) {
    pdVar32 = (double *)(uVar5 + lVar33 * 8);
    lVar33 = 0x24 - lVar33;
    do {
      *(double *)((uVar4 - uVar5) + (longlong)pdVar32) =
           *(double *)((uVar6 - uVar5) + (longlong)pdVar32) + *pdVar32;
      pdVar32 = pdVar32 + 1;
      lVar33 = lVar33 + -1;
    } while (lVar33 != 0);
  }
  puVar3 = *(uint64_t **)(p + 0x40);
  lVar38 = 0;
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  puVar3[4] = 0;
  puVar3[5] = 0;
  puVar3[6] = 0;
  puVar3[7] = 0;
  puVar3[8] = 0;
  puVar3[9] = 0;
  puVar3[10] = 0;
  puVar3[0xb] = 0;
  puVar3[0xc] = 0;
  puVar3[0xd] = 0;
  puVar3[0xe] = 0;
  puVar3[0xf] = 0;
  puVar3[0x10] = 0;
  puVar3[0x11] = 0;
  puVar3[0x12] = 0;
  puVar3[0x13] = 0;
  puVar3[0x14] = 0;
  puVar3[0x15] = 0;
  puVar3[0x16] = 0;
  puVar3[0x17] = 0;
  puVar3[0x18] = 0;
  puVar3[0x19] = 0;
  puVar3[0x1a] = 0;
  puVar3[0x1b] = 0;
  puVar3[0x1c] = 0;
  puVar3[0x1d] = 0;
  puVar3[0x1e] = 0;
  puVar3[0x1f] = 0;
  puVar3[0x20] = 0;
  puVar3[0x21] = 0;
  puVar3[0x22] = 0;
  puVar3[0x23] = 0;
  do {
    pauVar35 = (uint8_t (*) [16])(*(longlong *)(p + 0x40) + lVar38);
    lVar33 = 0;
    lVar34 = 6;
    do {
      lVar36 = *(longlong *)(p + 0xa8);
      dVar11 = *(double *)(lVar38 + *(longlong *)(p + 0xa0));
      lVar38 = lVar38 + 8;
      dVar23 = dVar11 * ((double *)(lVar33 + lVar36))[1] + *(double *)(*pauVar35 + 8);
      {const double packHi=dVar23,packLo=dVar11 * *(double *)(lVar33 + lVar36) + *(double *)*pauVar35;auto*packDst=reinterpret_cast<double*>(&(*pauVar35));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar32 = (double *)(lVar33 + 0x10 + lVar36);
      dVar23 = dVar11 * pdVar32[1] + *(double *)(pauVar35[1] + 8);
      {const double packHi=dVar23,packLo=dVar11 * *pdVar32 + *(double *)pauVar35[1];auto*packDst=reinterpret_cast<double*>(&(pauVar35[1]));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar32 = (double *)(lVar33 + 0x20 + lVar36);
      lVar33 = lVar33 + 0x30;
      dVar23 = dVar11 * pdVar32[1] + *(double *)(pauVar35[2] + 8);
      {const double packHi=dVar23,packLo=dVar11 * *pdVar32 + *(double *)pauVar35[2];auto*packDst=reinterpret_cast<double*>(&(pauVar35[2]));packDst[0]=packLo;packDst[1]=packHi;}
      lVar34 = lVar34 + -1;
    } while (lVar34 != 0);
  } while (lVar38 < 0x120);
  puVar3 = *(uint64_t **)(p + 0x48);
  lVar33 = 0;
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  puVar3[4] = 0;
  puVar3[5] = 0;
  puVar3[6] = 0;
  puVar3[7] = 0;
  puVar3[8] = 0;
  puVar3[9] = 0;
  puVar3[10] = 0;
  puVar3[0xb] = 0;
  puVar3[0xc] = 0;
  puVar3[0xd] = 0;
  puVar3[0xe] = 0;
  puVar3[0xf] = 0;
  puVar3[0x10] = 0;
  puVar3[0x11] = 0;
  puVar3[0x12] = 0;
  puVar3[0x13] = 0;
  puVar3[0x14] = 0;
  puVar3[0x15] = 0;
  puVar3[0x16] = 0;
  puVar3[0x17] = 0;
  lVar38 = 0;
  do {
    lVar34 = *(longlong *)(p + 0x48);
    lVar36 = 0;
    lVar37 = 6;
    do {
      lVar8 = *(longlong *)(p + 8);
      dVar11 = *(double *)(*(longlong *)(p + 0xa0) + lVar38);
      lVar38 = lVar38 + 8;
      pdVar32 = (double *)(lVar36 + lVar8);
      dVar23 = dVar11 * pdVar32[1] + ((double *)(lVar33 + lVar34))[1];
      {const double packHi=dVar23,packLo=dVar11 * *pdVar32 + *(double *)(lVar33 + lVar34);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar33 + lVar34)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar32 = (double *)(lVar36 + 0x10 + lVar8);
      lVar36 = lVar36 + 0x20;
      pdVar2 = (double *)(lVar33 + 0x10 + lVar34);
      dVar23 = dVar11 * pdVar32[1] + pdVar2[1];
      {const double packHi=dVar23,packLo=dVar11 * *pdVar32 + *pdVar2;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar33 + 0x10 + lVar34)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar37 = lVar37 + -1;
    } while (lVar37 != 0);
    lVar33 = lVar33 + 0x20;
  } while (lVar33 < 0xc0);
  pdVar32 = *(double **)(p + 0x18);
  pdVar2 = *(double **)(p + 0x30);
  **(double **)(p + 0x50) =
       pdVar32[1] * pdVar2[1] + pdVar2[3] * pdVar32[3] + pdVar2[5] * pdVar32[5] +
       *pdVar32 * *pdVar2 + pdVar2[2] * pdVar32[2] + pdVar2[4] * pdVar32[4];
  pdVar32 = *(double **)(p + 0x50);
  pdVar2 = *(double **)(p + 0x28);
  *pdVar32 = *pdVar32 + *pdVar2;
  pdVar32[1] = pdVar2[1] + pdVar32[1];
  return;
}
void SatchDist_27debd0(longlong p,double rate)
{
  double *pdVar1;
  uint8_t (*pauVar2) [16];
  uint64_t *puVar3;
  longlong lVar4;
  uint64_t *puVar5;
  double dVar14;
  double dVar32;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double dVar40;
  double dVar41;
  uint64_t uVar42;
  double *pdVar43;
  double *pdVar44;
  longlong lVar45;
  longlong lVar46;
  longlong lVar47;
  longlong lVar48;
  longlong lVar49;
  longlong lVar50;
  longlong lVar51;
  pdVar1 = *(double **)p;
  lVar50 = 0;
  pauVar2 = *(uint8_t (**) [16])(p + 0x40);
  dVar36 = _DAT_183650d00 / (rate + rate);
    lVar51 = 0;
  lVar47 = (8U - lVar51 >> 2) + 1;
  lVar45 = lVar51 + lVar47 * 4;
  pdVar44 = (double *)(*pauVar2 + lVar51 * 8 + 8);
  lVar48 = lVar47;
  do {
    pdVar43 = pdVar44 + 4;
    pdVar44[-1] = dVar36 * *(double *)
                            ((uint8_t *)((longlong)pdVar1 + (-0x28 - (longlong)pauVar2)) +
                            (longlong)pdVar43);
    *pdVar44 = dVar36 * *(double *)
                         ((uint8_t *)((longlong)pdVar1 + (-0x20 - (longlong)pauVar2)) +
                         (longlong)pdVar43);
    pdVar44[1] = dVar36 * *(double *)
                           ((uint8_t *)((longlong)pdVar1 + (-0x18 - (longlong)pauVar2)) +
                           (longlong)pdVar43);
    pdVar44[2] = dVar36 * *(double *)
                           ((uint8_t *)((longlong)pdVar1 + (-0x10 - (longlong)pauVar2)) +
                           (longlong)pdVar43);
    lVar48 = lVar48 + -1;
    pdVar44 = pdVar43;
  } while (lVar48 != 0);
  if (lVar45 < 0xc) {
    lVar45 = 0xc - lVar45;
    pdVar44 = (double *)(pauVar2[lVar47 * 2] + lVar51 * 8);
    do {
      *pdVar44 = dVar36 * *(double *)((longlong)pdVar44 + ((longlong)pdVar1 - (longlong)pauVar2));
      lVar45 = lVar45 + -1;
      pdVar44 = pdVar44 + 1;
    } while (lVar45 != 0);
  }
  pauVar2 = *(uint8_t (**) [16])(p + 0x48);
  pdVar1 = *(double **)(p + 8);
    lVar51 = 0;
  lVar47 = (8U - lVar51 >> 2) + 1;
  lVar45 = lVar51 + lVar47 * 4;
  pdVar44 = (double *)(*pauVar2 + lVar51 * 8 + 8);
  lVar48 = lVar47;
  do {
    pdVar43 = pdVar44 + 4;
    pdVar44[-1] = dVar36 * *(double *)
                            ((uint8_t *)((longlong)pdVar1 + (-0x28 - (longlong)pauVar2)) +
                            (longlong)pdVar43);
    *pdVar44 = dVar36 * *(double *)
                         ((uint8_t *)((longlong)pdVar1 + (-0x20 - (longlong)pauVar2)) +
                         (longlong)pdVar43);
    pdVar44[1] = dVar36 * *(double *)
                           ((uint8_t *)((longlong)pdVar1 + (-0x18 - (longlong)pauVar2)) +
                           (longlong)pdVar43);
    pdVar44[2] = dVar36 * *(double *)
                           ((uint8_t *)((longlong)pdVar1 + (-0x10 - (longlong)pauVar2)) +
                           (longlong)pdVar43);
    lVar48 = lVar48 + -1;
    pdVar44 = pdVar43;
  } while (lVar48 != 0);
  if (lVar45 < 0xc) {
    lVar45 = 0xc - lVar45;
    pdVar44 = (double *)(pauVar2[lVar47 * 2] + lVar51 * 8);
    do {
      *pdVar44 = dVar36 * *(double *)((longlong)pdVar44 + ((longlong)pdVar1 - (longlong)pauVar2));
      lVar45 = lVar45 + -1;
      pdVar44 = pdVar44 + 1;
    } while (lVar45 != 0);
  }
  pauVar2 = *(uint8_t (**) [16])(p + 0x38);
  pdVar1 = *(double **)(p + 0x40);
  pdVar44 = *(double **)(p + 0x30);
  lVar51=0;lVar51=0;
  pdVar43 = pdVar1 + lVar51 + 1;
  lVar45 = (longlong)pdVar44 - (longlong)pdVar1;
  lVar48 = (longlong)pauVar2 - (longlong)pdVar1;
  lVar47 = (8U - lVar51 >> 2) + 1;
  lVar51 = lVar51 + lVar47 * 4;
  do {
    *(double *)(lVar48 + -8 + (longlong)pdVar43) =
         *(double *)(lVar45 + -8 + (longlong)pdVar43) - pdVar43[-1];
    *(double *)(lVar48 + (longlong)pdVar43) = *(double *)(lVar45 + (longlong)pdVar43) - *pdVar43;
    *(double *)(lVar48 + 8 + (longlong)pdVar43) =
         *(double *)(lVar45 + 8 + (longlong)pdVar43) - pdVar43[1];
    *(double *)(lVar48 + 0x10 + (longlong)pdVar43) =
         *(double *)(lVar45 + 0x10 + (longlong)pdVar43) - pdVar43[2];
    pdVar43 = pdVar43 + 4;
    lVar47 = lVar47 + -1;
  } while (lVar47 != 0);
  if (lVar51 < 0xc) {
    pdVar43 = pdVar1 + lVar51;
    lVar51 = 0xc - lVar51;
    do {
      *(double *)((longlong)pdVar43 + ((longlong)pauVar2 - (longlong)pdVar1)) =
           *(double *)((longlong)pdVar43 + ((longlong)pdVar44 - (longlong)pdVar1)) - *pdVar43;
      pdVar43 = pdVar43 + 1;
      lVar51 = lVar51 + -1;
    } while (lVar51 != 0);
  }
  SatchDist_27944f0(ha(p + 0x38));
  puVar3 = *(uint64_t **)(p + 0x50);
  lVar47 = 3;
  lVar45 = 0;
  lVar51 = 0;
  lVar48 = 3;
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  pauVar2 = *(uint8_t (**) [16])(p + 0x50);
  do {
    lVar46 = *(longlong *)(p + 0x38);
    dVar36 = *(double *)(lVar45 + *(longlong *)(p + 0x10));
    lVar45 = lVar45 + 8;
    pdVar1 = (double *)(lVar51 + lVar46);
    dVar14 = dVar36 * pdVar1[1] + *(double *)(*pauVar2 + 8);
    {const double packHi=dVar14,packLo=dVar36 * *pdVar1 + *(double *)*pauVar2;auto*packDst=reinterpret_cast<double*>(&(*pauVar2));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar1 = (double *)(lVar51 + 0x10 + lVar46);
    lVar51 = lVar51 + 0x20;
    dVar14 = pdVar1[1] * dVar36 + *(double *)(pauVar2[1] + 8);
    {const double packHi=dVar14,packLo=*pdVar1 * dVar36 + *(double *)pauVar2[1];auto*packDst=reinterpret_cast<double*>(&(pauVar2[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar48 = lVar48 + -1;
  } while (lVar48 != 0);
  pauVar2 = *(uint8_t (**) [16])(p + 0x40);
  pdVar1 = *(double **)(p + 0x30);
    lVar51 = 0;
  lVar46 = (longlong)pdVar1 - (longlong)pauVar2;
  pdVar44 = (double *)(*pauVar2 + lVar51 * 8 + 8);
  lVar49 = (8U - lVar51 >> 2) + 1;
  lVar45 = lVar51 + lVar49 * 4;
  lVar48 = lVar49;
  do {
    pdVar44[-1] = *(double *)(lVar46 + -8 + (longlong)pdVar44) + pdVar44[-1];
    *pdVar44 = *(double *)(lVar46 + (longlong)pdVar44) + *pdVar44;
    pdVar44[1] = *(double *)(lVar46 + 8 + (longlong)pdVar44) + pdVar44[1];
    pdVar44[2] = *(double *)(lVar46 + 0x10 + (longlong)pdVar44) + pdVar44[2];
    pdVar44 = pdVar44 + 4;
    lVar48 = lVar48 + -1;
  } while (lVar48 != 0);
  if (lVar45 < 0xc) {
    pdVar44 = (double *)(pauVar2[lVar49 * 2] + lVar51 * 8);
    lVar45 = 0xc - lVar45;
    do {
      *pdVar44 = *(double *)((longlong)pdVar44 + ((longlong)pdVar1 - (longlong)pauVar2)) + *pdVar44;
      pdVar44 = pdVar44 + 1;
      lVar45 = lVar45 + -1;
    } while (lVar45 != 0);
  }
  puVar3 = *(uint64_t **)p;
  lVar51 = 0;
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  puVar3[4] = 0;
  puVar3[5] = 0;
  puVar3[6] = 0;
  puVar3[7] = 0;
  puVar3[8] = 0;
  puVar3[9] = 0;
  puVar3[10] = 0;
  puVar3[0xb] = 0;
  do {
    lVar45 = *(longlong *)p;
    lVar46 = 0;
    lVar49 = 3;
    lVar48 = lVar51;
    do {
      lVar4 = *(longlong *)(p + 0x38);
      dVar36 = *(double *)(lVar48 + *(longlong *)(p + 0x40));
      lVar48 = lVar48 + 8;
      pdVar1 = (double *)(lVar46 + lVar4);
      dVar14 = dVar36 * pdVar1[1] + ((double *)(lVar51 + lVar45))[1];
      {const double packHi=dVar14,packLo=dVar36 * *pdVar1 + *(double *)(lVar51 + lVar45);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar51 + lVar45)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar1 = (double *)(lVar46 + 0x10 + lVar4);
      lVar46 = lVar46 + 0x20;
      pdVar44 = (double *)(lVar51 + 0x10 + lVar45);
      dVar14 = dVar36 * pdVar1[1] + pdVar44[1];
      {const double packHi=dVar14,packLo=dVar36 * *pdVar1 + *pdVar44;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar51 + 0x10 + lVar45)));packDst[0]=packLo;packDst[1]=packHi;}
      dVar36 = _UNK_183fc4ad8;
      dVar14 = _DAT_183fc4ad0;
      lVar49 = lVar49 + -1;
    } while (lVar49 != 0);
    lVar51 = lVar51 + 0x20;
  } while (lVar51 < 0x60);
  pauVar2 = *(uint8_t (**) [16])(p + 0x38);
  lVar51 = 0;
  dVar32 = _UNK_183fc4ad8 * *(double *)(*pauVar2 + 8);
  {const double packHi=dVar32,packLo=_DAT_183fc4ad0 * *(double *)*pauVar2;auto*packDst=reinterpret_cast<double*>(&(*pauVar2));packDst[0]=packLo;packDst[1]=packHi;}
  dVar32 = dVar36 * *(double *)(pauVar2[1] + 8);
  {const double packHi=dVar32,packLo=dVar14 * *(double *)pauVar2[1];auto*packDst=reinterpret_cast<double*>(&(pauVar2[1]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar32 = dVar36 * *(double *)(pauVar2[2] + 8);
  {const double packHi=dVar32,packLo=dVar14 * *(double *)pauVar2[2];auto*packDst=reinterpret_cast<double*>(&(pauVar2[2]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar36 = dVar36 * *(double *)(pauVar2[3] + 8);
  {const double packHi=dVar36,packLo=dVar14 * *(double *)pauVar2[3];auto*packDst=reinterpret_cast<double*>(&(pauVar2[3]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar36 = *(double *)(pauVar2[4] + 8);
  *(double *)pauVar2[4] = *(double *)pauVar2[4] + *(double *)pauVar2[4];
  dVar14 = *(double *)pauVar2[5];
  *(double *)(pauVar2[4] + 8) = dVar36 + dVar36;
  dVar36 = *(double *)(pauVar2[5] + 8);
  *(double *)pauVar2[5] = dVar14 + dVar14;
  *(double *)(pauVar2[5] + 8) = dVar36 + dVar36;
  puVar3 = *(uint64_t **)(p + 8);
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  puVar3[4] = 0;
  puVar3[5] = 0;
  puVar3[6] = 0;
  puVar3[7] = 0;
  puVar3[8] = 0;
  puVar3[9] = 0;
  puVar3[10] = 0;
  puVar3[0xb] = 0;
  do {
    lVar45 = *(longlong *)(p + 8);
    lVar46 = 0;
    lVar49 = 3;
    lVar48 = lVar51;
    do {
      lVar4 = *(longlong *)(p + 0x48);
      dVar36 = *(double *)(lVar48 + *(longlong *)(p + 0x38));
      lVar48 = lVar48 + 8;
      pdVar1 = (double *)(lVar46 + lVar4);
      dVar14 = dVar36 * pdVar1[1] + ((double *)(lVar51 + lVar45))[1];
      {const double packHi=dVar14,packLo=dVar36 * *pdVar1 + *(double *)(lVar51 + lVar45);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar51 + lVar45)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar1 = (double *)(lVar46 + 0x10 + lVar4);
      lVar46 = lVar46 + 0x20;
      pdVar44 = (double *)(lVar51 + 0x10 + lVar45);
      dVar14 = dVar36 * pdVar1[1] + pdVar44[1];
      {const double packHi=dVar14,packLo=dVar36 * *pdVar1 + *pdVar44;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar51 + 0x10 + lVar45)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar49 = lVar49 + -1;
    } while (lVar49 != 0);
    lVar51 = lVar51 + 0x20;
  } while (lVar51 < 0x60);
  puVar3 = *(uint64_t **)(p + 0x50);
  lVar51 = 0;
  puVar5 = *(uint64_t **)(p + 0x10);
  uVar42 = puVar3[1];
  *puVar5 = *puVar3;
  puVar5[1] = uVar42;
  uVar42 = puVar3[3];
  puVar5[2] = puVar3[2];
  puVar5[3] = uVar42;
  puVar3 = *(uint64_t **)(p + 0x58);
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  pauVar2 = *(uint8_t (**) [16])(p + 0x58);
  do {
    lVar45 = *(longlong *)(p + 0x48);
    dVar36 = *(double *)(lVar50 + *(longlong *)(p + 0x50));
    lVar50 = lVar50 + 8;
    pdVar1 = (double *)(lVar51 + lVar45);
    dVar14 = dVar36 * pdVar1[1] + *(double *)(*pauVar2 + 8);
    {const double packHi=dVar14,packLo=dVar36 * *pdVar1 + *(double *)*pauVar2;auto*packDst=reinterpret_cast<double*>(&(*pauVar2));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar1 = (double *)(lVar51 + 0x10 + lVar45);
    lVar51 = lVar51 + 0x20;
    dVar14 = dVar36 * pdVar1[1] + *(double *)(pauVar2[1] + 8);
    {const double packHi=dVar14,packLo=dVar36 * *pdVar1 + *(double *)pauVar2[1];auto*packDst=reinterpret_cast<double*>(&(pauVar2[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar47 = lVar47 + -1;
  } while (lVar47 != 0);
  pdVar1 = *(double **)(p + 0x18);
  pdVar44 = *(double **)(p + 0x58);
  *pdVar1 = *pdVar1 + *pdVar44;
  pdVar1[1] = pdVar44[1] + pdVar1[1];
  pdVar1[2] = pdVar44[2] + pdVar1[2];
  pdVar1[3] = pdVar44[3] + pdVar1[3];
  return;
}
void SatchDist_27944f0(longlong p)
{
  longlong lVar1;
  uint64_t uVar2;
  uint64_t uVar3;
  longlong lVar4;
  double dVar5;
  longlong lVar6;
  int iVar7;
  int iVar8;
  longlong lVar9;
  int iVar10;
  longlong lVar11;
  int iVar12;
  longlong lVar13;
  longlong lVar14;
  uint uVar15;
  uint uVar16;
  double dVar17;
  int aiStack_88 [4];
  int aiStack_78 [8];

  uVar3 = _DAT_183650d50;
  dVar5 = _DAT_183650d00;

  iVar8 = -1;
  lVar9 = 0;
  aiStack_88[0] = 0;
  aiStack_88[1] = 0;
  lVar14 = 0;
  aiStack_88[2] = 0;
  iVar7 = -1;
  lVar13 = -1;
  do {
    dVar17 = 0.0;
    iVar12 = 0;
    lVar11 = 0;
    do {
      if (*(int *)((longlong)aiStack_88 + lVar11) != 1) {
        iVar10 = 0;
        lVar6 = 0;
        do {
          if (aiStack_88[lVar6] == 0) {
            uVar2 = *(uint64_t *)(*(longlong *)p + (lVar11 + lVar6) * 8);
            uVar15 = (uint)uVar2 & (uint)uVar3;
            uVar16 = (uint)((ulonglong)uVar2 >> 0x20) & (uint)((ulonglong)uVar3 >> 0x20);
            if (dVar17 <= hfDouble(CONCAT44(uVar16,uVar15))) {
              dVar17 = hfDouble(CONCAT44(uVar16,uVar15));
              lVar13 = lVar6;
              iVar7 = iVar12;
              iVar8 = iVar10;
            }
          }
          else if (1 < aiStack_88[lVar6]) goto LAB_1827947da;
          iVar10 = iVar10 + 1;
          lVar6 = lVar6 + 1;
        } while (iVar10 < 3);
      }
      iVar12 = iVar12 + 1;
      lVar11 = lVar11 + 4;
    } while (iVar12 < 3);
    aiStack_88[lVar13] = aiStack_88[lVar13] + 1;
    if (iVar7 != iVar8) {
      lVar11 = *(longlong *)p;
      lVar6 = (longlong)iVar7;
      uVar2 = *(uint64_t *)(lVar11 + lVar6 * 0x20);
      *(uint64_t *)(lVar11 + lVar6 * 0x20) = *(uint64_t *)(lVar11 + lVar13 * 0x20);
      *(uint64_t *)(lVar11 + lVar13 * 0x20) = uVar2;
      lVar11 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar11 + 8 + lVar6 * 0x20);
      *(uint64_t *)(lVar11 + 8 + lVar6 * 0x20) = *(uint64_t *)(lVar11 + 8 + lVar13 * 0x20);
      *(uint64_t *)(lVar11 + 8 + lVar13 * 0x20) = uVar2;
      lVar11 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar11 + 0x10 + lVar6 * 0x20);
      *(uint64_t *)(lVar11 + 0x10 + lVar6 * 0x20) = *(uint64_t *)(lVar11 + 0x10 + lVar13 * 0x20)
      ;
      *(uint64_t *)(lVar11 + 0x10 + lVar13 * 0x20) = uVar2;
    }
    lVar11 = *(longlong *)p;
    *(int *)((longlong)aiStack_78 + lVar14 + 0x10) = iVar7;
    *(int *)((longlong)aiStack_78 + lVar14) = iVar8;
    dVar17 = *(double *)(lVar11 + lVar13 * 0x28);
    if (dVar17 == 0.0) goto LAB_1827947da;
    *(uint64_t *)(lVar11 + lVar13 * 0x28) = 0x3ff0000000000000;
    lVar11 = lVar13 * 8;
    dVar17 = dVar5 / dVar17;
    lVar6 = 0;
    *(double *)(*(longlong *)p + lVar13 * 0x20) =
         dVar17 * *(double *)(*(longlong *)p + lVar13 * 0x20);
    *(double *)(*(longlong *)p + 8 + lVar13 * 0x20) =
         dVar17 * *(double *)(*(longlong *)p + 8 + lVar13 * 0x20);
    *(double *)(*(longlong *)p + 0x10 + lVar13 * 0x20) =
         dVar17 * *(double *)(*(longlong *)p + 0x10 + lVar13 * 0x20);
    do {
      if (lVar6 != lVar13) {
        lVar1 = lVar11 + lVar13 * -8;
        dVar17 = *(double *)(*(longlong *)p + lVar11);
        *(uint64_t *)(*(longlong *)p + lVar11) = 0;
        lVar4 = *(longlong *)p;
        *(double *)(lVar4 + lVar1) =
             *(double *)(lVar4 + lVar1) - dVar17 * *(double *)(lVar4 + lVar13 * 0x20);
        lVar4 = *(longlong *)p;
        *(double *)(lVar4 + 8 + lVar1) =
             *(double *)(lVar4 + 8 + lVar1) - dVar17 * *(double *)(lVar4 + 8 + lVar13 * 0x20);
        lVar1 = *(longlong *)p + (2 - lVar13) * 8;
        *(double *)(lVar1 + lVar11) =
             *(double *)(lVar1 + lVar11) -
             dVar17 * *(double *)(*(longlong *)p + 0x10 + lVar13 * 0x20);
      }
      lVar6 = lVar6 + 1;
      lVar11 = lVar11 + 0x20;
    } while (lVar6 < 3);
    lVar14 = lVar14 + 4;
  } while (lVar14 < 0xc);
  do {
    iVar7 = *(int *)((longlong)aiStack_78 + lVar9 + 8);
    lVar13 = (longlong)iVar7;
    iVar8 = *(int *)((longlong)aiStack_78 + lVar9 + 0x18);
    lVar14 = (longlong)iVar8;
    if (iVar8 != iVar7) {
      lVar11 = *(longlong *)p;
      uVar3 = *(uint64_t *)(lVar11 + lVar14 * 8);
      *(uint64_t *)(lVar11 + lVar14 * 8) = *(uint64_t *)(lVar11 + lVar13 * 8);
      *(uint64_t *)(lVar11 + lVar13 * 8) = uVar3;
      lVar11 = *(longlong *)p;
      uVar3 = *(uint64_t *)(lVar11 + 0x20 + lVar14 * 8);
      *(uint64_t *)(lVar11 + 0x20 + lVar14 * 8) = *(uint64_t *)(lVar11 + 0x20 + lVar13 * 8);
      *(uint64_t *)(lVar11 + 0x20 + lVar13 * 8) = uVar3;
      lVar11 = *(longlong *)p;
      uVar3 = *(uint64_t *)(lVar11 + 0x40 + lVar14 * 8);
      *(uint64_t *)(lVar11 + 0x40 + lVar14 * 8) = *(uint64_t *)(lVar11 + 0x40 + lVar13 * 8);
      *(uint64_t *)(lVar11 + 0x40 + lVar13 * 8) = uVar3;
    }
    lVar9 = lVar9 + -4;
  } while (-9 < lVar9);
LAB_1827947da:
  return;
}
void SatchDist_2797350(longlong p)
{
  uint64_t uVar1;
  uint64_t uVar2;
  longlong lVar3;
  double dVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  int iVar8;
  longlong lVar9;
  longlong lVar10;
  int iVar11;
  longlong lVar12;
  int iVar13;
  int iVar14;
  int *piVar15;
  uint uVar16;
  uint uVar17;
  double dVar18;
  double dVar19;
  longlong lStack_a8;
  int stackWork[18]{};int*aiStack_a0=stackWork;
  int*aiStack_74=stackWork+11;
  int iStack_5c;

  uVar2 = _DAT_183650d50;
  dVar4 = _DAT_183650d00;

  lVar9 = 0;
  iVar14 = -1;
  lStack_a8 = 0;
  aiStack_a0[4] = 0;
  aiStack_a0[5] = 0;
  aiStack_a0[0] = 0;
  aiStack_a0[1] = 0;
  aiStack_a0[2] = 0;
  aiStack_a0[3] = 0;
  iVar8 = -1;
  lVar12 = -1;
  do {
    piVar15 = aiStack_a0;
    dVar19 = 0.0;
    iVar13 = 0;
    lVar10 = 0;
    do {
      if (*piVar15 != 1) {
        iVar11 = 0;
        lVar7 = 0;
        do {
          if (aiStack_a0[lVar7] == 0) {
            uVar1 = *(uint64_t *)(*(longlong *)p + (lVar10 + lVar7) * 8);
            uVar16 = (uint)uVar1 & (uint)uVar2;
            uVar17 = (uint)((ulonglong)uVar1 >> 0x20) & (uint)((ulonglong)uVar2 >> 0x20);
            dVar18 = dVar19;
            if (dVar19 <= hfDouble(CONCAT44(uVar17,uVar16))) {
              dVar18 = hfDouble(CONCAT44(uVar17,uVar16));
            }
            iVar5 = iVar11;
            if (hfDouble(CONCAT44(uVar17,uVar16)) < dVar19) {
              iVar5 = iVar14;
            }
            iVar14 = iVar13;
            if (hfDouble(CONCAT44(uVar17,uVar16)) < dVar19) {
              iVar14 = iVar8;
            }
            iVar8 = iVar14;
            lVar6 = lVar7;
            if (hfDouble(CONCAT44(uVar17,uVar16)) < dVar19) {
              lVar6 = lVar12;
            }
            lVar12 = lVar6;
            dVar19 = dVar18;
            iVar14 = iVar5;
          }
          else if (1 < aiStack_a0[lVar7]) goto LAB_1827977d7;
          iVar11 = iVar11 + 1;
          lVar7 = lVar7 + 1;
        } while (iVar11 < 6);
      }
      iVar13 = iVar13 + 1;
      piVar15 = piVar15 + 1;
      lVar10 = lVar10 + 6;
    } while (iVar13 < 6);
    aiStack_a0[lVar12] = aiStack_a0[lVar12] + 1;
    if (iVar8 != iVar14) {
      lVar7 = (longlong)iVar8;
      lVar10 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar10 + lVar7 * 0x30);
      *(uint64_t *)(lVar10 + lVar7 * 0x30) = *(uint64_t *)(lVar10 + lVar12 * 0x30);
      *(uint64_t *)(lVar10 + lVar12 * 0x30) = uVar1;
      lVar10 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar10 + 8 + lVar7 * 0x30);
      *(uint64_t *)(lVar10 + 8 + lVar7 * 0x30) = *(uint64_t *)(lVar10 + 8 + lVar12 * 0x30);
      *(uint64_t *)(lVar10 + 8 + lVar12 * 0x30) = uVar1;
      lVar10 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar10 + 0x10 + lVar7 * 0x30);
      *(uint64_t *)(lVar10 + 0x10 + lVar7 * 0x30) = *(uint64_t *)(lVar10 + 0x10 + lVar12 * 0x30)
      ;
      *(uint64_t *)(lVar10 + 0x10 + lVar12 * 0x30) = uVar1;
      lVar10 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar10 + 0x18 + lVar7 * 0x30);
      *(uint64_t *)(lVar10 + 0x18 + lVar7 * 0x30) = *(uint64_t *)(lVar10 + 0x18 + lVar12 * 0x30)
      ;
      *(uint64_t *)(lVar10 + 0x18 + lVar12 * 0x30) = uVar1;
      lVar10 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar10 + 0x20 + lVar7 * 0x30);
      *(uint64_t *)(lVar10 + 0x20 + lVar7 * 0x30) = *(uint64_t *)(lVar10 + 0x20 + lVar12 * 0x30)
      ;
      *(uint64_t *)(lVar10 + 0x20 + lVar12 * 0x30) = uVar1;
      lVar10 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar10 + 0x28 + lVar7 * 0x30);
      *(uint64_t *)(lVar10 + 0x28 + lVar7 * 0x30) = *(uint64_t *)(lVar10 + 0x28 + lVar12 * 0x30)
      ;
      *(uint64_t *)(lVar10 + 0x28 + lVar12 * 0x30) = uVar1;
    }
    lVar10 = *(longlong *)p;
    *(int *)((longlong)aiStack_74 + lStack_a8 + 4) = iVar8;
    *(int *)((longlong)aiStack_a0 + lStack_a8 + 0x18) = iVar14;
    dVar19 = *(double *)(lVar12 * 0x38 + lVar10);
    if (dVar19 == 0.0) goto LAB_1827977d7;
    *(uint64_t *)(lVar12 * 0x38 + lVar10) = 0x3ff0000000000000;
    lVar10 = lVar12 * 8;
    dVar19 = dVar4 / dVar19;
    lVar7 = 0;
    *(double *)(*(longlong *)p + lVar12 * 0x30) =
         dVar19 * *(double *)(*(longlong *)p + lVar12 * 0x30);
    *(double *)(*(longlong *)p + 8 + lVar12 * 0x30) =
         dVar19 * *(double *)(*(longlong *)p + 8 + lVar12 * 0x30);
    *(double *)(*(longlong *)p + 0x10 + lVar12 * 0x30) =
         dVar19 * *(double *)(*(longlong *)p + 0x10 + lVar12 * 0x30);
    *(double *)(*(longlong *)p + 0x18 + lVar12 * 0x30) =
         dVar19 * *(double *)(*(longlong *)p + 0x18 + lVar12 * 0x30);
    *(double *)(*(longlong *)p + 0x20 + lVar12 * 0x30) =
         dVar19 * *(double *)(*(longlong *)p + 0x20 + lVar12 * 0x30);
    *(double *)(*(longlong *)p + 0x28 + lVar12 * 0x30) =
         dVar19 * *(double *)(*(longlong *)p + 0x28 + lVar12 * 0x30);
    do {
      if (lVar7 != lVar12) {
        lVar6 = lVar10 + lVar12 * -8;
        dVar19 = *(double *)(*(longlong *)p + lVar10);
        *(uint64_t *)(*(longlong *)p + lVar10) = 0;
        lVar3 = *(longlong *)p;
        *(double *)(lVar6 + lVar3) =
             *(double *)(lVar6 + lVar3) - dVar19 * *(double *)(lVar3 + lVar12 * 0x30);
        lVar3 = *(longlong *)p;
        *(double *)(lVar6 + 8 + lVar3) =
             *(double *)(lVar6 + 8 + lVar3) - dVar19 * *(double *)(lVar3 + 8 + lVar12 * 0x30);
        lVar6 = lVar10 + (2 - lVar12) * 8;
        lVar3 = *(longlong *)p;
        *(double *)(lVar6 + lVar3) =
             *(double *)(lVar6 + lVar3) - dVar19 * *(double *)(lVar3 + 0x10 + lVar12 * 0x30);
        lVar6 = lVar10 + (3 - lVar12) * 8;
        lVar3 = *(longlong *)p;
        *(double *)(lVar6 + lVar3) =
             *(double *)(lVar6 + lVar3) - dVar19 * *(double *)(lVar3 + 0x18 + lVar12 * 0x30);
        lVar6 = lVar10 + (4 - lVar12) * 8;
        lVar3 = *(longlong *)p;
        *(double *)(lVar6 + lVar3) =
             *(double *)(lVar6 + lVar3) - dVar19 * *(double *)(lVar3 + 0x20 + lVar12 * 0x30);
        lVar6 = lVar10 + (5 - lVar12) * 8;
        lVar3 = *(longlong *)p;
        *(double *)(lVar6 + lVar3) =
             *(double *)(lVar6 + lVar3) - dVar19 * *(double *)(lVar3 + 0x28 + lVar12 * 0x30);
      }
      lVar7 = lVar7 + 1;
      lVar10 = lVar10 + 0x30;
    } while (lVar7 < 6);
    lStack_a8 = lStack_a8 + 4;
  } while (lStack_a8 < 0x18);
  do {
    lVar12 = (longlong)*(int *)((longlong)aiStack_74 + lVar9);
    iVar14 = *(int *)((longlong)aiStack_74 + lVar9 + 0x18);
    lVar10 = (longlong)iVar14;
    if (iVar14 != *(int *)((longlong)aiStack_74 + lVar9)) {
      lVar7 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar7 + lVar10 * 8);
      *(uint64_t *)(lVar7 + lVar10 * 8) = *(uint64_t *)(lVar7 + lVar12 * 8);
      *(uint64_t *)(lVar7 + lVar12 * 8) = uVar2;
      lVar7 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar7 + 0x30 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0x30 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0x30 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0x30 + lVar12 * 8) = uVar2;
      lVar7 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar7 + 0x60 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0x60 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0x60 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0x60 + lVar12 * 8) = uVar2;
      lVar7 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar7 + 0x90 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0x90 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0x90 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0x90 + lVar12 * 8) = uVar2;
      lVar7 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar7 + 0xc0 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0xc0 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0xc0 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0xc0 + lVar12 * 8) = uVar2;
      lVar7 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar7 + 0xf0 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0xf0 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0xf0 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0xf0 + lVar12 * 8) = uVar2;
    }
    lVar9 = lVar9 + -4;
  } while (-0x15 < lVar9);
LAB_1827977d7:
  return;
}
inline const float _DAT_183ee3ec8=hfFloat(1080452710u);
inline const float _DAT_183fc6a74=hfFloat(807589778u);
inline const float _DAT_183fc6a78=hfFloat(856513312u);
inline const float _DAT_183fc6a80=hfFloat(944054750u);
inline const float _DAT_183fc6a84=hfFloat(945760092u);
inline const float _DAT_183fc6a88=hfFloat(948050809u);
inline const float _DAT_183fc6a8c=hfFloat(948115405u);
inline const float _DAT_183fc6a90=hfFloat(958465267u);
inline const float _DAT_183fc6a94=hfFloat(958571095u);
inline const float _DAT_183fc6a98=hfFloat(963030989u);
inline const float _DAT_183fc6a9c=hfFloat(972450389u);
inline const float _DAT_183fc6aa0=hfFloat(984911678u);
inline const float _DAT_183fc6abc=hfFloat(1032566509u);
inline const float _DAT_183fc6ac0=hfFloat(1039234446u);
inline const float _DAT_183fc6ac4=hfFloat(1041039675u);
inline const float _DAT_183fc6ad0=hfFloat(1080452710u);
inline const float _DAT_183fc6ae0=hfFloat(3225419776u);
inline const float _DAT_1858383fc=hfFloat(1050798235u);
inline const float _DAT_185838400=hfFloat(1078616770u);
inline const float _UNK_183fc6ad4=hfFloat(1080452710u);
inline const float _UNK_183fc6ad8=hfFloat(1080452710u);
inline const float _UNK_183fc6adc=hfFloat(1080452710u);
inline const float _UNK_183fc6ae4=hfFloat(3225419776u);
inline const float _UNK_183fc6ae8=hfFloat(3225419776u);
inline const float _UNK_183fc6aec=hfFloat(3225419776u);
void OCD_2785d70(longlong p,float *input,float *output,uint n);
void OCD_2786780(longlong p);
void OCD_2786800(longlong p,float value);
void OCD_2786830(longlong p,float value);
void OCD_2786860(longlong p,float value);
void OCD_2786890(longlong p,float value);
void OCD_27868b0(longlong p,float value);
void OCD_27868e0(longlong p,uint value);
void OCD_2786900(longlong p,bool value);
void OCD_2785d70(longlong p,float *input,float *output,uint n)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  uint uVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  int iVar11;
  float *pfVar12;
  longlong lVar13;
  float *pfVar14;
  uint uVar15;
  uint uVar16;
  ulonglong uVar17;
  uint uVar18;
  longlong lVar19;
  longlong lVar20;
  uint uVar21;
  int iVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  uint auStackX_20 [2];
  fVar24 = _DAT_185838400 * *(float *)(p + 0x1cc);
  lVar19 = (longlong)(int)n;
  uVar21 = (int)n >> 2;
  if (0 < (int)uVar21) {
    uVar17 = (ulonglong)uVar21;
    pfVar14 = input;
    pfVar12 = output;
    do {
      fVar2 = *pfVar14;
      fVar3 = pfVar14[1];
      fVar4 = pfVar14[2];
      fVar5 = pfVar14[3];
      pfVar14 = pfVar14 + 4;
      *pfVar12 = fVar2 * fVar24;
      pfVar12[1] = fVar3 * fVar24;
      pfVar12[2] = fVar4 * fVar24;
      pfVar12[3] = fVar5 * fVar24;
      uVar17 = uVar17 - 1;
      pfVar12 = pfVar12 + 4;
    } while (uVar17 != 0);
  }
  uVar18 = n & 3;
  if (uVar18 == 1) {
LAB_182785e1e:
    output[lVar19 + -1] = fVar24 * input[lVar19 + -1];
  }
  else {
    if (uVar18 == 2) {
LAB_182785e0e:
      output[lVar19 + -2] = fVar24 * input[lVar19 + -2];
      goto LAB_182785e1e;
    }
    if (uVar18 == 3) {
      output[lVar19 + -3] = fVar24 * input[lVar19 + -3];
      goto LAB_182785e0e;
    }
  }
  FUN_181ff5540(ha(p + 0x108),ha(output),ha(output),n);
  DS1_1ff3100(ha(p + 0x118),hp<float>(output),hp<float>(output),n);
  fVar10 = _UNK_183fc6aec;
  fVar9 = _UNK_183fc6ae8;
  fVar8 = _UNK_183fc6ae4;
  fVar5 = _DAT_183fc6ae0;
  fVar4 = _UNK_183fc6adc;
  fVar3 = _UNK_183fc6ad8;
  fVar2 = _UNK_183fc6ad4;
  fVar24 = _DAT_183fc6ad0;
  if (*(char *)(p + 0x1d8) == '\x01') {
    auStackX_20[0] = n;
    SD1_28bca70(ha(p + 0x16c),hp<float>(output),hp<float>(*(float **)(p + 0x1b0)),hp<uint>(auStackX_20));
    lVar20 = (longlong)(int)auStackX_20[0];
    pfVar14 = *(float **)(p + 0x1b0);
    uVar17 = (ulonglong)(uint)((int)auStackX_20[0] >> 2);
    pfVar12 = pfVar14;
    if (0 < (int)auStackX_20[0] >> 2) {
      do {
        fVar27 = *pfVar12;
        fVar28 = pfVar12[1];
        fVar6 = pfVar12[2];
        fVar1 = pfVar12[3];
        *pfVar12 = std::clamp(*pfVar12,-3.f,3.5999999046325684f);
        pfVar12[1] = std::clamp(pfVar12[1],-3.f,3.5999999046325684f);
        pfVar12[2] = std::clamp(pfVar12[2],-3.f,3.5999999046325684f);
        pfVar12[3] = std::clamp(pfVar12[3],-3.f,3.5999999046325684f);
        uVar17 = uVar17 - 1;
        pfVar12 = pfVar12 + 4;
      } while (uVar17 != 0);
    }
    fVar28 = _DAT_183ee3ec8;
    fVar27 = _DAT_183b90958;
    uVar15 = auStackX_20[0] & 3;
    if (uVar15 == 1) {
LAB_182785f7c:
      if (pfVar14[lVar20 + -1] < fVar28) {
        if (pfVar14[lVar20 + -1] <= fVar27) {
          pfVar14[lVar20 + -1] = -3.0;
        }
      }
      else {
        pfVar14[lVar20 + -1] = 3.6;
      }
    }
    else {
      if (uVar15 == 2) {
LAB_182785f55:
        if (pfVar14[lVar20 + -2] < fVar28) {
          if (pfVar14[lVar20 + -2] <= fVar27) {
            pfVar14[lVar20 + -2] = -3.0;
          }
        }
        else {
          pfVar14[lVar20 + -2] = 3.6;
        }
        goto LAB_182785f7c;
      }
      if (uVar15 == 3) {
        if (pfVar14[lVar20 + -3] < _DAT_183ee3ec8) {
          if (pfVar14[lVar20 + -3] <= _DAT_183b90958) {
            pfVar14[lVar20 + -3] = -3.0;
          }
        }
        else {
          pfVar14[lVar20 + -3] = 3.6;
        }
        goto LAB_182785f55;
      }
    }
    fVar6 = _DAT_183650ce8;
    iVar22 = 0;
    if (0 < (int)auStackX_20[0]) {
      lVar20 = 0;
      do {
        pfVar14 = *(float **)(p + 0xd0);
        fVar1 = *(float *)(lVar20 + *(longlong *)(p + 0x1b0));
        fVar26 = (fVar1 + **(float **)(p + 0x70)) * **(float **)(p + 0x58) +
                 **(float **)(p + 0x50) * **(float **)(p + 0x68) +
                 **(float **)(p + 0x40) * **(float **)(p + 0x80);
        fVar25 = fVar1 * **(float **)(p + 0x30) + fVar26 * **(float **)(p + 0x28);
        if (*pfVar14 < fVar25) {
          iVar11 = *(int *)(p + 0xb0);
          uVar17 = (ulonglong)iVar11;
          if (fVar25 < pfVar14[uVar17 * 3]) {
            uVar15 = 0;
            while (1 < iVar11) {
              uVar16 = (int)((uint)uVar17 + uVar15) >> 1;
              uVar7 = uVar16;
              if (pfVar14[(longlong)(int)uVar16 * 3] <= fVar25) {
                uVar7 = (uint)uVar17;
                uVar15 = uVar16;
              }
              uVar17 = (ulonglong)uVar7;
              iVar11 = uVar7 - uVar15;
            }
            lVar13 = (longlong)(int)uVar15;
            fVar23 = (fVar25 - pfVar14[lVar13 * 3]) /
                     (pfVar14[lVar13 * 3 + 3] - pfVar14[lVar13 * 3]);
            fVar23 = (fVar6 - fVar23) * pfVar14[lVar13 * 3 + 1] + fVar23 * pfVar14[lVar13 * 3 + 4];
          }
          else {
            fVar23 = (fVar25 - pfVar14[uVar17 * 3]) * *(float *)(p + 0xc0) + pfVar14[uVar17 * 3 + 1]
            ;
          }
        }
        else {
          fVar23 = (fVar25 - *pfVar14) * *(float *)(p + 0xbc) + pfVar14[1];
        }
        **(float **)(p + 0x80) = fVar23;
        iVar22 = iVar22 + 1;
        **(float **)(p + 0x68) = **(float **)(p + 0x40) * **(float **)(p + 0x80) + fVar26;
        **(float **)(p + 0x78) = **(float **)(p + 0x60) * **(float **)(p + 0x80) + fVar25;
        **(float **)(p + 0x70) = fVar1;
        *(float *)(lVar20 + *(longlong *)(p + 0x1b0)) = **(float **)(p + 0x68);
        lVar20 = lVar20 + 4;
      } while (iVar22 < (int)auStackX_20[0]);
    }
    SD1_28bcc00(ha(p + 0x18c),hp<float>(*(float **)(p + 0x1b0)),hp<float>(output),hp<uint>(auStackX_20));
  }
  else {
    if (0 < (int)uVar21) {
      uVar17 = (ulonglong)uVar21;
      pfVar14 = output;
      do {
        fVar27 = *pfVar14;
        fVar28 = pfVar14[1];
        fVar6 = pfVar14[2];
        fVar1 = pfVar14[3];
        *pfVar14 = std::clamp(*pfVar14,-3.f,3.5999999046325684f);
        pfVar14[1] = std::clamp(pfVar14[1],-3.f,3.5999999046325684f);
        pfVar14[2] = std::clamp(pfVar14[2],-3.f,3.5999999046325684f);
        pfVar14[3] = std::clamp(pfVar14[3],-3.f,3.5999999046325684f);
        uVar17 = uVar17 - 1;
        pfVar14 = pfVar14 + 4;
      } while (uVar17 != 0);
    }
    fVar28 = _DAT_183ee3ec8;
    fVar27 = _DAT_183b90958;
    if (uVar18 == 1) {
LAB_182786242:
      if (output[lVar19 + -1] < fVar28) {
        if (output[lVar19 + -1] <= fVar27) {
          output[lVar19 + -1] = -3.0;
        }
      }
      else {
        output[lVar19 + -1] = 3.6;
      }
    }
    else {
      if (uVar18 == 2) {
LAB_18278621e:
        if (output[lVar19 + -2] < fVar28) {
          if (output[lVar19 + -2] <= fVar27) {
            output[lVar19 + -2] = -3.0;
          }
        }
        else {
          output[lVar19 + -2] = 3.6;
        }
        goto LAB_182786242;
      }
      if (uVar18 == 3) {
        if (output[lVar19 + -3] < _DAT_183ee3ec8) {
          if (output[lVar19 + -3] <= _DAT_183b90958) {
            output[lVar19 + -3] = -3.0;
          }
        }
        else {
          output[lVar19 + -3] = 3.6;
        }
        goto LAB_18278621e;
      }
    }
    fVar6 = _DAT_183650ce8;
    if (0 < (int)n) {
      lVar20 = 0;
      do {
        fVar1 = output[lVar20];
        pfVar14 = *(float **)(p + 0xd0);
        fVar26 = (fVar1 + **(float **)(p + 0x70)) * **(float **)(p + 0x58) +
                 **(float **)(p + 0x50) * **(float **)(p + 0x68) +
                 **(float **)(p + 0x40) * **(float **)(p + 0x80);
        fVar25 = fVar1 * **(float **)(p + 0x30) + fVar26 * **(float **)(p + 0x28);
        if (*pfVar14 < fVar25) {
          iVar22 = *(int *)(p + 0xb0);
          uVar17 = (ulonglong)iVar22;
          if (fVar25 < pfVar14[uVar17 * 3]) {
            uVar15 = 0;
            while (1 < iVar22) {
              uVar16 = (int)((uint)uVar17 + uVar15) >> 1;
              uVar7 = uVar16;
              if (pfVar14[(longlong)(int)uVar16 * 3] <= fVar25) {
                uVar7 = (uint)uVar17;
                uVar15 = uVar16;
              }
              uVar17 = (ulonglong)uVar7;
              iVar22 = uVar7 - uVar15;
            }
            lVar13 = (longlong)(int)uVar15;
            fVar23 = (fVar25 - pfVar14[lVar13 * 3]) /
                     (pfVar14[lVar13 * 3 + 3] - pfVar14[lVar13 * 3]);
            fVar23 = (fVar6 - fVar23) * pfVar14[lVar13 * 3 + 1] + fVar23 * pfVar14[lVar13 * 3 + 4];
          }
          else {
            fVar23 = (fVar25 - pfVar14[uVar17 * 3]) * *(float *)(p + 0xc0) + pfVar14[uVar17 * 3 + 1]
            ;
          }
        }
        else {
          fVar23 = (fVar25 - *pfVar14) * *(float *)(p + 0xbc) + pfVar14[1];
        }
        **(float **)(p + 0x80) = fVar23;
        **(float **)(p + 0x68) = **(float **)(p + 0x40) * **(float **)(p + 0x80) + fVar26;
        **(float **)(p + 0x78) = **(float **)(p + 0x60) * **(float **)(p + 0x80) + fVar25;
        **(float **)(p + 0x70) = fVar1;
        output[lVar20] = **(float **)(p + 0x68);
        lVar20 = lVar20 + 1;
      } while (lVar20 < lVar19);
    }
  }
  DS1_1ff3100(ha(p + 0x134),hp<float>(output),hp<float>(output),n);
  if (0 < (int)uVar21) {
    uVar17 = (ulonglong)uVar21;
    pfVar14 = output;
    do {
      fVar6 = *pfVar14;
      fVar1 = pfVar14[1];
      fVar25 = pfVar14[2];
      fVar26 = pfVar14[3];
      *pfVar14 = std::clamp(*pfVar14,-3.f,3.5999999046325684f);
      pfVar14[1] = std::clamp(pfVar14[1],-3.f,3.5999999046325684f);
      pfVar14[2] = std::clamp(pfVar14[2],-3.f,3.5999999046325684f);
      pfVar14[3] = std::clamp(pfVar14[3],-3.f,3.5999999046325684f);
      uVar17 = uVar17 - 1;
      pfVar14 = pfVar14 + 4;
    } while (uVar17 != 0);
  }
  if (uVar18 != 1) {
    if (uVar18 != 2) {
      if (uVar18 != 3) goto LAB_1827864fe;
      if (output[lVar19 + -3] < fVar28) {
        if (output[lVar19 + -3] <= fVar27) {
          output[lVar19 + -3] = -3.0;
        }
      }
      else {
        output[lVar19 + -3] = 3.6;
      }
    }
    if (output[lVar19 + -2] < fVar28) {
      if (output[lVar19 + -2] <= fVar27) {
        output[lVar19 + -2] = -3.0;
      }
    }
    else {
      output[lVar19 + -2] = 3.6;
    }
  }
  if (output[lVar19 + -1] < fVar28) {
    if (output[lVar19 + -1] <= fVar27) {
      output[lVar19 + -1] = -3.0;
    }
  }
  else {
    output[lVar19 + -1] = 3.6;
  }
LAB_1827864fe:
  DS1_1ff3100(ha(p + 0x150),hp<float>(output),hp<float>(output),n);
  fVar24 = _DAT_1858383fc * *(float *)(p + 0x1d0) * *(float *)(p + 0x1c0);
  if (0 < (int)uVar21) {
    uVar17 = (ulonglong)uVar21;
    pfVar14 = output;
    do {
      *pfVar14 = fVar24 * *pfVar14;
      pfVar14[1] = fVar24 * pfVar14[1];
      pfVar14[2] = fVar24 * pfVar14[2];
      pfVar14[3] = fVar24 * pfVar14[3];
      uVar17 = uVar17 - 1;
      pfVar14 = pfVar14 + 4;
    } while (uVar17 != 0);
  }
  if (uVar18 != 1) {
    if (uVar18 != 2) {
      if (uVar18 != 3) {
        return;
      }
      output[lVar19 + -3] = fVar24 * output[lVar19 + -3];
    }
    output[lVar19 + -2] = fVar24 * output[lVar19 + -2];
  }
  output[lVar19 + -1] = fVar24 * output[lVar19 + -1];
  return;
}
void OCD_2786780(longlong p)
{
  uint64_t *puVar1;
  puVar1 = *(uint64_t **)(p + 0x68);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x70);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x78);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x80);
  *puVar1 = 0;
  puVar1[1] = 0;
  FUN_181ff5140(ha(p + 0x108));
  SatchBQReset(p + 0x118);
  SatchBQReset(p + 0x134);
  SatchBQReset(p + 0x150);
  SatchOSReset(p + 0x16c);
  *(uint64_t *)(p + 0x18c) = 0;
  *(uint64_t *)(p + 0x194) = 0;
  *(uint64_t *)(p + 0x19c) = 0;
  *(uint64_t *)(p + 0x1a4) = 0;
  return;
}
void OCD_2786800(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x1cc) = fVar1;
  return;
}
void OCD_2786830(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x1d0) = fVar1;
  return;
}
void OCD_2786860(longlong p,float value)
{
  float *pfVar1;
  int iVar2;
  longlong lVar3;
  uint uVar4;
  uint uVar5;
  ulonglong uVar6;
  float fVar7;
  float n2;
  float afStack_28 [2];
  float afStack_20 [4];
  if (*(float *)(p + 0x1d4) == value) {
    return;
  }
  *(float *)(p + 0x1d4) = value;
  pfVar1 = *(float **)(p + 0x100);
  fVar7 = *(float *)(p + 0x1d4);
  if (*pfVar1 < fVar7) {
    iVar2 = *(int *)(p + 0xe0);
    uVar6 = (ulonglong)iVar2;
    if (fVar7 < pfVar1[uVar6 * 3]) {
      uVar5 = 0;
      while (1 < iVar2) {
        uVar4 = (int)((uint)uVar6 + uVar5) >> 1;
        if (pfVar1[(longlong)(int)uVar4 * 3] <= fVar7) {
          uVar5 = uVar4;
          uVar4 = (uint)uVar6;
        }
        uVar6 = (ulonglong)uVar4;
        iVar2 = uVar4 - uVar5;
      }
      lVar3 = (longlong)(int)uVar5;
      fVar7 = (fVar7 - pfVar1[lVar3 * 3]) / (pfVar1[lVar3 * 3 + 3] - pfVar1[lVar3 * 3]);
      fVar7 = (_DAT_183650ce8 - fVar7) * pfVar1[lVar3 * 3 + 1] + fVar7 * pfVar1[lVar3 * 3 + 4];
    }
    else {
      fVar7 = (fVar7 - pfVar1[uVar6 * 3]) * *(float *)(p + 0xf0) + pfVar1[uVar6 * 3 + 1];
    }
  }
  else {
    fVar7 = (fVar7 - *pfVar1) * *(float *)(p + 0xec) + pfVar1[1];
  }
  n2 = fVar7 * _DAT_183fc6a78 + _DAT_183fc6a74;
  Echo_1ff87a0(hp<float>(afStack_20),hp<float>(afStack_28),_DAT_183650ce8,fVar7 * _DAT_183fc6abc + _DAT_183fc6aa0,n2,
                _DAT_183650ce8,fVar7 * _DAT_183fc6a98 + _DAT_183fc6a90,n2,*(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0x118),ha((longlong)afStack_20),ha((longlong)afStack_28));
  return;
}
void OCD_2786890(longlong p,float value)
{
  if (*(float *)(p + 0x1c0) != value) {
    *(float *)(p + 0x1c0) = value;
  }
  return;
}
void OCD_27868b0(longlong p,float value)
{
  float fVar1;
  float d1;
  float d2;
  float afStack_28 [2];
  float afStack_20 [4];
  if (*(float *)(p + 0x1c8) == value) {
    return;
  }
  *(float *)(p + 0x1c8) = value;
  fVar1 = *(float *)(p + 0x1c8);
  if (*(int *)(p + 0x1c4) == 1) {
    d2 = fVar1 * _DAT_183fc6a84 + _DAT_183fc6a88;
    d1 = fVar1 * _DAT_183fc6a9c + _DAT_183fc6ac0;
  }
  else {
    if (*(int *)(p + 0x1c4) != 0) goto LAB_182786ce4;
    d2 = fVar1 * _DAT_183fc6a8c + _DAT_183fc6a94;
    d1 = fVar1 * _DAT_183fc6a9c + _DAT_183fc6ac4;
  }
  Echo_1ff87a0(hp<float>(afStack_20),hp<float>(afStack_28),0.0,_DAT_18365dafc,fVar1 * _DAT_183fc6a80,_DAT_183650ce8,d1,d2
                ,*(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0x150),ha((longlong)afStack_20),ha((longlong)afStack_28));
LAB_182786ce4:
  return;
}
void OCD_27868e0(longlong p,uint value)
{
  float fVar1;
  float d1;
  float d2;
  float afStack_28 [2];
  float afStack_20 [4];
  if (*(uint *)(p + 0x1c4) == value) {
    return;
  }
  *(uint *)(p + 0x1c4) = value;
  fVar1 = *(float *)(p + 0x1c8);
  if (*(int *)(p + 0x1c4) == 1) {
    d2 = fVar1 * _DAT_183fc6a84 + _DAT_183fc6a88;
    d1 = fVar1 * _DAT_183fc6a9c + _DAT_183fc6ac0;
  }
  else {
    if (*(int *)(p + 0x1c4) != 0) goto LAB_182786ce4;
    d2 = fVar1 * _DAT_183fc6a8c + _DAT_183fc6a94;
    d1 = fVar1 * _DAT_183fc6a9c + _DAT_183fc6ac4;
  }
  Echo_1ff87a0(hp<float>(afStack_20),hp<float>(afStack_28),0.0,_DAT_18365dafc,fVar1 * _DAT_183fc6a80,_DAT_183650ce8,d1,d2
                ,*(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0x150),ha((longlong)afStack_20),ha((longlong)afStack_28));
LAB_182786ce4:
  return;
}
void OCD_2786900(longlong p,bool value)
{
  uint64_t *puVar1;
  float *pfVar2;
  float *pfVar3;
  float *pfVar4;
  longlong lVar5;
  float fVar6;
  longlong lVar7;
  int iVar8;
  float fVar9;
  if ((bool)*(char *)(p + 0x1d8) == value) {
    return;
  }
  *(bool *)(p + 0x1d8) = value;
  if (value) {
    SatchOSReset(p + 0x16c);
    SatchOSReset(p + 0x18c);
  }
  puVar1 = *(uint64_t **)(p + 0x10);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x18);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x20);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x28);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x30);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x38);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0x10) = hfFloat(0xc61c4000u);
  **(float **)(p + 0x18) = hfFloat(0x461c4000u);
  **(float **)(p + 0x20) = hfFloat(0xccbebc20u);
  **(float **)(p + 0x28) = hfFloat(0x3f800000u);
  **(float **)(p + 0x30) = 0;
  **(float **)(p + 0x38) = 0;
  if (*(char *)(p + 0x1d8) == '\0') {
    fVar9 = _DAT_183650ce8;
  }
  else {
    fVar9 = _DAT_18365dc28;
  }
  fVar9 = fVar9 * *(float *)(p + 4);
  puVar1 = *(uint64_t **)(p + 0x90);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0x90) = fVar9 + fVar9;
  pfVar2 = *(float **)(p + 0x90);
  pfVar3 = *(float **)(p + 0x10);
  pfVar4 = *(float **)(p + 0x98);
  *pfVar4 = *pfVar2 - *pfVar3;
  pfVar4[1] = pfVar2[1] - pfVar3[1];
  pfVar4[2] = pfVar2[2] - pfVar3[2];
  pfVar4[3] = pfVar2[3] - pfVar3[3];
  SD1Inverse(p + 0x98);
  pfVar2 = *(float **)(p + 0x40);
  fVar9 = **(float **)(p + 0x20);
  pfVar3 = *(float **)(p + 0x98);
  *pfVar2 = fVar9 * *pfVar3;
  pfVar2[1] = fVar9 * pfVar3[1];
  pfVar2[2] = fVar9 * pfVar3[2];
  pfVar2[3] = fVar9 * pfVar3[3];
  **(float **)(p + 0x48) = **(float **)(p + 0x40);
  pfVar2 = *(float **)(p + 0x10);
  pfVar3 = *(float **)(p + 0x90);
  pfVar4 = *(float **)(p + 0xa0);
  *pfVar4 = *pfVar2 + *pfVar3;
  pfVar4[1] = pfVar2[1] + pfVar3[1];
  pfVar4[2] = pfVar2[2] + pfVar3[2];
  pfVar4[3] = pfVar2[3] + pfVar3[3];
  pfVar2 = *(float **)(p + 0x50);
  fVar9 = **(float **)(p + 0xa0);
  pfVar3 = *(float **)(p + 0x98);
  *pfVar2 = fVar9 * *pfVar3;
  pfVar2[1] = fVar9 * pfVar3[1];
  pfVar2[2] = fVar9 * pfVar3[2];
  pfVar2[3] = fVar9 * pfVar3[3];
  pfVar2 = *(float **)(p + 0x98);
  fVar9 = **(float **)(p + 0x18);
  pfVar3 = *(float **)(p + 0x58);
  *pfVar3 = fVar9 * *pfVar2;
  pfVar3[1] = fVar9 * pfVar2[1];
  pfVar3[2] = fVar9 * pfVar2[2];
  pfVar3[3] = fVar9 * pfVar2[3];
  pfVar2 = *(float **)(p + 0x60);
  fVar9 = **(float **)(p + 0x40);
  pfVar3 = *(float **)(p + 0x28);
  *pfVar2 = fVar9 * *pfVar3;
  pfVar2[1] = fVar9 * pfVar3[1];
  pfVar2[2] = fVar9 * pfVar3[2];
  pfVar2[3] = fVar9 * pfVar3[3];
  pfVar2 = *(float **)(p + 0x38);
  pfVar3 = *(float **)(p + 0x60);
  *pfVar3 = *pfVar2 + *pfVar3;
  pfVar3[1] = pfVar2[1] + pfVar3[1];
  pfVar3[2] = pfVar2[2] + pfVar3[2];
  pfVar3[3] = pfVar2[3] + pfVar3[3];
  fVar9 = **(float **)(p + 0x60);
  iVar8 = 0;
  if (0 < *(int *)(p + 0xac)) {
    lVar7 = 0;
    do {
      lVar5 = *(longlong *)(p + 0xd0);
      iVar8 = iVar8 + 1;
      *(float *)(lVar7 + lVar5) =
           *(float *)(lVar7 + 8 + lVar5) - fVar9 * *(float *)(lVar7 + 4 + lVar5);
      lVar7 = lVar7 + 0xc;
    } while (iVar8 < *(int *)(p + 0xac));
  }
  fVar6 = _DAT_183650ce8;
  *(float *)(p + 0xbc) = *(float *)(p + 0xc4) / (_DAT_183650ce8 - *(float *)(p + 0xc4) * fVar9);
  *(float *)(p + 0xc0) = *(float *)(p + 200) / (fVar6 - *(float *)(p + 200) * fVar9);
  return;
}
inline const double _DAT_183658c38=[](){const uint64_t w=4576918229304087675ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_1838ed308=hfFloat(3238002688u);
inline const double _DAT_184008e60=[](){const uint64_t w=4584916622242297676ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013200=[](){const uint64_t w=4369858810315454605ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013208=[](){const uint64_t w=4389809314284476625ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013210=[](){const uint64_t w=4432306146733458064ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013218=[](){const uint64_t w=4452057769752259998ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013220=[](){const uint64_t w=4504563609672246653ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013228=[](){const uint64_t w=4526033931947744215ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013230=[](){const uint64_t w=4534660722271600275ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013238=[](){const uint64_t w=4534661662014976115ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013240=[](){const uint64_t w=4534661662029330536ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013248=[](){const uint64_t w=4536900464102840724ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013250=[](){const uint64_t w=4536900464109119459ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013258=[](){const uint64_t w=4536901091976368726ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013260=[](){const uint64_t w=4536901091982647763ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013268=[](){const uint64_t w=4552413672264329480ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013270=[](){const uint64_t w=4552414235633617421ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013278=[](){const uint64_t w=4552414235636127182ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013280=[](){const uint64_t w=4552414235636210003ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013288=[](){const uint64_t w=4552414243917510663ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013290=[](){const uint64_t w=4553366517413813822ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013298=[](){const uint64_t w=4553366523311587116ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132a0=[](){const uint64_t w=4554723049186680438ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132a8=[](){const uint64_t w=4554723049188525112ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132b0=[](){const uint64_t w=4554723049188585986ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132b8=[](){const uint64_t w=4554723055275341975ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132c0=[](){const uint64_t w=4555590037489672890ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132c8=[](){const uint64_t w=4555590046159989461ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132d0=[](){const uint64_t w=4559413059971167456ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132d8=[](){const uint64_t w=4567052077970157563ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132e0=[](){const uint64_t w=4567052077975062825ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132e8=[](){const uint64_t w=4567052568496351315ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132f0=[](){const uint64_t w=4567052568501256813ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840132f8=[](){const uint64_t w=4574197344351835625ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013300=[](){const uint64_t w=4574197344720527895ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013308=[](){const uint64_t w=4574233690577292365ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013310=[](){const uint64_t w=4574234206467944238ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013318=[](){const uint64_t w=4574234206468022667ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013320=[](){const uint64_t w=4574234206468022668ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013328=[](){const uint64_t w=4574234214310163443ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013330=[](){const uint64_t w=4574476337987093122ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013338=[](){const uint64_t w=4574476337992400303ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013340=[](){const uint64_t w=4574492492085026710ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013348=[](){const uint64_t w=4574493025575712044ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013350=[](){const uint64_t w=4574493025580968831ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013358=[](){const uint64_t w=4574493025581047260ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013360=[](){const uint64_t w=4574493025581047314ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013368=[](){const uint64_t w=4576700903600469284ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013370=[](){const uint64_t w=4576700903871476495ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013378=[](){const uint64_t w=4576727997255827545ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013380=[](){const uint64_t w=4576727997255885191ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013388=[](){const uint64_t w=4576728003019858665ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013390=[](){const uint64_t w=4576905963926423817ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013398=[](){const uint64_t w=4576905963926436081ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133a0=[](){const uint64_t w=4576905965152739302ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133a8=[](){const uint64_t w=4576905965152751565ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133b0=[](){const uint64_t w=4576918229304030029ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133b8=[](){const uint64_t w=4584916622240856524ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133c0=[](){const uint64_t w=4584916622242345233ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133c8=[](){const uint64_t w=4584916626997623350ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133d0=[](){const uint64_t w=4585593956852569378ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133d8=[](){const uint64_t w=4585593963626254198ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133e0=[](){const uint64_t w=4589565855584724303ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133e8=[](){const uint64_t w=4604302504650908104ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133f0=[](){const uint64_t w=4604302504700053302ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840133f8=[](){const uint64_t w=4604302565972904788ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013400=[](){const uint64_t w=4606842847388113673ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013408=[](){const uint64_t w=4606842847811562440ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013410=[](){const uint64_t w=4606885181224610955ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013418=[](){const uint64_t w=4606885181224701027ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013420=[](){const uint64_t w=4606885190230909580ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013428=[](){const uint64_t w=4607163254147417631ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013430=[](){const uint64_t w=4607163254147436793ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013438=[](){const uint64_t w=4607182418799927337ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013440=[](){const uint64_t w=4634487358425644644ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013448=[](){const uint64_t w=4634487358464039330ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013450=[](){const uint64_t w=4634487406333454554ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013458=[](){const uint64_t w=4641689452674781025ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013460=[](){const uint64_t w=4641689527529142206ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013468=[](){const uint64_t w=4641689527536627567ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013470=[](){const uint64_t w=4661699033391611907ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013478=[](){const uint64_t w=4661699083161848633ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013480=[](){const uint64_t w=4661699083166825602ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013488=[](){const uint64_t w=4662830473720704979ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013490=[](){const uint64_t w=4676454709073688849ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013498=[](){const uint64_t w=4696836543549003260ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840134a0=[](){const uint64_t w=4697827197966160945ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840134a8=[](){const uint64_t w=4697827248729515737ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840134b0=[](){const uint64_t w=4752618962181963036ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840134b8=[](){const uint64_t w=13830257218079476834ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840134c0=[](){const uint64_t w=13830535291002193439ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840134c8=[](){const uint64_t w=13830535292918311384ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840134d0=[](){const uint64_t w=13830535292918330545ull;double v;std::memcpy(&v,&w,8);return v;}();
void SatchOver_27dffe0(longlong p,float *input,float *output,uint n);
void SatchOver_27dff20(longlong p);
void SatchOver_27e06b0(longlong p);
void SatchOver_27e1300(longlong p,float rate);
void SatchOver_27d8aa0(longlong p);
void SatchOver_27dffe0(longlong p,float *input,float *output,uint n)
{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double *pdVar8;
  double *pdVar9;
  double *pdVar10;
  double *pdVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  uint uVar20;
  double dVar21;
  int iVar22;
  longlong lVar23;
  float *pfVar24;
  float *pfVar25;
  uint uVar26;
  ulonglong uVar27;
  uint uVar28;
  uint uVar29;
  int iVar30;
  uint uVar31;
  float fVar32;
  float fVar33;
  double dVar34;
  uint auStackX_20 [2];
  auStackX_20[0] = n;
  fVar32 = nativeDecibels(_DAT_1838ed308);
  uVar31 = (int)n >> 2;
  if (0 < (int)uVar31) {
    uVar27 = (ulonglong)uVar31;
    pfVar24 = input;
    pfVar25 = output;
    do {
      fVar33 = *pfVar24;
      fVar17 = pfVar24[1];
      fVar18 = pfVar24[2];
      fVar19 = pfVar24[3];
      pfVar24 = pfVar24 + 4;
      *pfVar25 = fVar33 * fVar32;
      pfVar25[1] = fVar17 * fVar32;
      pfVar25[2] = fVar18 * fVar32;
      pfVar25[3] = fVar19 * fVar32;
      uVar27 = uVar27 - 1;
      pfVar25 = pfVar25 + 4;
    } while (uVar27 != 0);
  }
  uVar28 = n & 3;
  if (uVar28 != 1) {
    if (uVar28 != 2) {
      if (uVar28 != 3) goto LAB_1827e009b;
      output[(longlong)(int)n + -3] = fVar32 * input[(longlong)(int)n + -3];
    }
    output[(longlong)(int)n + -2] = fVar32 * input[(longlong)(int)n + -2];
  }
  output[(longlong)(int)n + -1] = fVar32 * input[(longlong)(int)n + -1];
LAB_1827e009b:
  pfVar24 = output;
  if (*(char *)(p + 0xc) != '\0') {
    SD1_28bca70(ha(p + 0x1c),hp<float>(output),hp<float>(*(float **)(p + 0x60)),hp<uint>(auStackX_20));
    pfVar24 = *(float **)(p + 0x60);
  }
  dVar21 = _DAT_183c96cb8;
  fVar32 = _DAT_183650ce8;
  iVar30 = 0;
  if (0 < (int)auStackX_20[0]) {
    do {
      pdVar8 = *(double **)(p + 0xb0);
      pdVar9 = *(double **)(p + 0xb8);
      pdVar10 = *(double **)(p + 200);
      dVar13 = (double)*pfVar24;
      dVar1 = pdVar10[1];
      dVar2 = *pdVar10;
      dVar3 = pdVar10[2];
      dVar4 = pdVar10[3];
      dVar5 = **(double **)(p + 0xe0);
      dVar12 = dVar13 + (*(double **)(p + 0xd0))[1];
      pdVar10 = *(double **)(p + 0xa0);
      dVar34 = **(double **)(p + 0xd0) + dVar21;
      dVar14 = (dVar1 * pdVar8[1] + dVar2 * *pdVar8 + dVar3 * pdVar8[2] + dVar4 * pdVar8[3])+(dVar12 * pdVar9[1] + dVar34 * *pdVar9)+dVar5 * *pdVar10;
      dVar15 = (dVar2 * pdVar8[4] + dVar1 * pdVar8[5] + dVar3 * pdVar8[6] + dVar4 * pdVar8[7])+(dVar12 * pdVar9[3] + dVar34 * pdVar9[2])+dVar5 * pdVar10[1];
      dVar16 = (dVar2 * pdVar8[8] + dVar1 * pdVar8[9] + dVar3 * pdVar8[10] + dVar4 * pdVar8[0xb])+(dVar12 * pdVar9[5] + dVar34 * pdVar9[4])+dVar5 * pdVar10[2];
      pfVar25 = *(float **)(p + 0x148);
      pdVar11 = *(double **)(p + 0x88);
      dVar1 = (dVar2 * pdVar8[0xc] + dVar1 * pdVar8[0xd] + dVar3 * pdVar8[0xe] + dVar4 * pdVar8[0xf])+(dVar12 * pdVar9[7] + dVar34 * pdVar9[6])+dVar5 * pdVar10[3];
      fVar33 = (float)(dVar15 * pdVar11[1] + dVar14 * *pdVar11 + dVar16 * pdVar11[2] +
                       dVar1 * pdVar11[3] + **(double **)(p + 0x90) * dVar21 +
                      dVar13 * (*(double **)(p + 0x90))[1]);
      if (*pfVar25 < fVar33) {
        iVar22 = *(int *)(p + 0x128);
        uVar27 = (ulonglong)iVar22;
        if (fVar33 < pfVar25[uVar27 * 3]) {
          uVar29 = 0;
          while (1 < iVar22) {
            uVar26 = (int)((uint)uVar27 + uVar29) >> 1;
            uVar20 = uVar26;
            if (pfVar25[(longlong)(int)uVar26 * 3] <= fVar33) {
              uVar20 = (uint)uVar27;
              uVar29 = uVar26;
            }
            uVar27 = (ulonglong)uVar20;
            iVar22 = uVar20 - uVar29;
          }
          lVar23 = (longlong)(int)uVar29;
          fVar33 = (fVar33 - pfVar25[lVar23 * 3]) / (pfVar25[lVar23 * 3 + 3] - pfVar25[lVar23 * 3]);
          fVar33 = (fVar32 - fVar33) * pfVar25[lVar23 * 3 + 1] + fVar33 * pfVar25[lVar23 * 3 + 4];
        }
        else {
          fVar33 = (fVar33 - pfVar25[uVar27 * 3]) * *(float *)(p + 0x138) + pfVar25[uVar27 * 3 + 1];
        }
      }
      else {
        fVar33 = (fVar33 - *pfVar25) * *(float *)(p + 0x134) + pfVar25[1];
      }
      iVar30 = iVar30 + 1;
      **(double **)(p + 0xe0) = (double)fVar33;
      **(double **)(p + 200) = **(double **)(p + 0xa0) * **(double **)(p + 0xe0) + dVar14;
      *(double *)(*(longlong *)(p + 200) + 8) =
           *(double *)(*(longlong *)(p + 0xa0) + 8) * **(double **)(p + 0xe0) + dVar15;
      *(double *)(*(longlong *)(p + 200) + 0x10) =
           *(double *)(*(longlong *)(p + 0xa0) + 0x10) * **(double **)(p + 0xe0) + dVar16;
      *(double *)(*(longlong *)(p + 200) + 0x18) =
           *(double *)(*(longlong *)(p + 0xa0) + 0x18) * **(double **)(p + 0xe0) + dVar1;
      pdVar8 = *(double **)(p + 0xe8);
      pdVar9 = *(double **)(p + 200);
      dVar1 = *pdVar8;
      dVar2 = *pdVar9;
      dVar3 = pdVar9[1];
      dVar4 = pdVar8[1];
      dVar5 = pdVar9[2];
      dVar12 = pdVar8[2];
      dVar14 = pdVar9[3];
      dVar15 = pdVar8[3];
      dVar16 = **(double **)(p + 0xf0);
      dVar34 = (*(double **)(p + 0xf0))[1];
      dVar6 = **(double **)(p + 0xf8);
      dVar7 = **(double **)(p + 0xe0);
      **(uint64_t **)(p + 0xd0) = 0x4012000000000000;
      *(double *)(*(longlong *)(p + 0xd0) + 8) = dVar13;
      *pfVar24 = (float)(dVar3 * dVar4 + dVar1 * dVar2 + dVar5 * dVar12 + dVar14 * dVar15 +
                         dVar16 * dVar21 + dVar13 * dVar34 + dVar6 * dVar7);
      pfVar24 = pfVar24 + 1;
    } while (iVar30 < (int)auStackX_20[0]);
  }
  if (*(char *)(p + 0xc) != '\0') {
    SD1_28bcc00(ha(p + 0x3c),hp<float>(*(float **)(p + 0x60)),hp<float>(output),hp<uint>(auStackX_20));
  }
  fVar32 = nativeDecibels(_DAT_18365dc28);
  if (0 < (int)uVar31) {
    uVar27 = (ulonglong)uVar31;
    pfVar24 = output;
    do {
      *pfVar24 = fVar32 * *pfVar24;
      pfVar24[1] = fVar32 * pfVar24[1];
      pfVar24[2] = fVar32 * pfVar24[2];
      pfVar24[3] = fVar32 * pfVar24[3];
      uVar27 = uVar27 - 1;
      pfVar24 = pfVar24 + 4;
    } while (uVar27 != 0);
  }
  if (uVar28 != 1) {
    if (uVar28 != 2) {
      if (uVar28 != 3) {
        return;
      }
      output[(longlong)(int)n + -3] = fVar32 * output[(longlong)(int)n + -3];
    }
    output[(longlong)(int)n + -2] = fVar32 * output[(longlong)(int)n + -2];
  }
  output[(longlong)(int)n + -1] = fVar32 * output[(longlong)(int)n + -1];
  return;
}
void SatchOver_27dff20(longlong p)
{
  SatchOSReset(p + 0x1c);
  SatchOSReset(p + 0x3c);
  **(uint64_t **)(p + 0xd0) = 0x4012000000000000;
  *(uint64_t *)(*(longlong *)(p + 0xd0) + 8) = 0;
  **(uint64_t **)(p + 0xe0) = 0x3bcfd52e00000000;
  **(uint64_t **)(p + 200) = 0x4011ffffffffffb8;
  *(uint64_t *)(*(longlong *)(p + 200) + 8) = 0xbf0797bfdbff8800;
  *(uint64_t *)(*(longlong *)(p + 200) + 0x10) = 0x4011fff4342310a5;
  *(uint64_t *)(*(longlong *)(p + 200) + 0x18) = 0x3dd8afe40252b1e2;
  return;
}
void SatchOver_27e06b0(longlong p)
{
  longlong *plVar1;
  longlong lVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double x;
  double dVar8;
  float fVar9;
  longlong lVar10;
  int iVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  double dVar30;
  double dVar31;
  double dVar32;
  float fVar33;
  double dVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double dVar40;
  double dVar41;
  double dVar42;
  double dVar43;
  double dVar44;
  double dVar45;
  double dVar46;
  double dVar47;
  double dVar48;
  double dVar49;
  uint uVar50;
  uint uVar51;
  uint uVar52;
  uint uVar53;
  uint uVar54;
  uint uVar55;
  x = (double)*(float *)(p + 0x18);
  dVar8 = (double)*(float *)(p + 0x14);
  dVar12 = reyfx_pow(x,_DAT_183658c50);
  uVar52 = (uint)_DAT_183658d40;
  uVar53 = (uint)((ulonglong)_DAT_183658d40 >> 0x20);
  dVar7 = dVar12 * _DAT_184013358;
  dVar28 = x * _DAT_183658c38;
  dVar5 = dVar8 * x;
  dVar13 = dVar28 + _DAT_183650d00;
  uVar54 = SUB84(dVar7,0) ^ uVar52;
  uVar55 = (uint)(hfBits64(dVar7) >> 0x20) ^ uVar53;
  dVar6 = (hfDouble(CONCAT44((uint)(hfBits64(dVar8) >> 0x20) ^ uVar53,SUB84(dVar8,0) ^ uVar52)) -
          dVar28 * dVar8) + dVar13;
  dVar14 = dVar12 * dVar8;
  dVar15 = hfDouble(CONCAT44((uint)(hfBits64(dVar28) >> 0x20) ^ uVar53,SUB84(dVar28,0) ^ uVar52)) -
           _DAT_183650d00;
  dVar16 = dVar12 * _DAT_184013340;
  dVar17 = x * _DAT_1840132c8;
  dVar18 = dVar5 * _DAT_184013368;
  dVar19 = reyfx_pow(dVar8,_DAT_183658c50);
  dVar38 = dVar8 * _DAT_184013400;
  uVar50 = SUB84(dVar19,0) ^ uVar52;
  uVar51 = (uint)(hfBits64(dVar19) >> 0x20) ^ uVar53;
  dVar37 = dVar19 * dVar28;
  dVar45 = hfDouble(CONCAT44((uint)(hfBits64(dVar37) >> 0x20) ^ uVar53,SUB84(dVar37,0) ^ uVar52));
  dVar20 = dVar38 + hfDouble(CONCAT44(uVar51,uVar50)) + _DAT_1840133d8;
  dVar21 = x * _DAT_1840132a0;
  dVar22 = dVar5 * _DAT_184013380;
  dVar23 = dVar8 * _DAT_184013418;
  dVar49 = hfDouble(CONCAT44(uVar51,uVar50)) + dVar45;
  dVar29 = dVar5 * _DAT_184013390;
  dVar24 = dVar19 * x;
  dVar34 = (dVar19 - dVar23) - _DAT_1840133b8;
  dVar44 = dVar24 * _DAT_184013260;
  dVar35 = dVar19 * _DAT_1840132f0;
  dVar40 = dVar8 * _DAT_184013428 + dVar35;
  dVar47 = dVar7 * dVar19;
  dVar41 = dVar8 * _DAT_1840134c0 - dVar35;
  dVar42 = (dVar37 + dVar19) - dVar47;
  dVar43 = dVar19 * dVar12;
  dVar35 = ((((hfDouble(CONCAT44(uVar55,uVar54)) - dVar29) - dVar44) - dVar35) -
           dVar8 * _DAT_184013428) + dVar43 * _DAT_184013240 + dVar13 + dVar14 * _DAT_184013338;
  dVar36 = dVar8 * _DAT_1840134d0 - dVar19 * _DAT_1840132d8;
  dVar32 = (dVar19 - dVar8 * _DAT_184013410) - _DAT_184008e60;
  dVar4 = ((dVar37 - x * _DAT_1840132a8) - dVar5 * _DAT_184013378) + dVar32;
  dVar25 = dVar12 * _DAT_184013278;
  dVar3 = x * _DAT_1840132a8 + dVar49 + dVar5 * _DAT_184013378 + dVar8 * _DAT_184013410 +
          _DAT_184008e60;
  plVar1 = (longlong *)(p + 0x70);
  dVar26 = dVar14 * _DAT_184013310;
  **(uint64_t **)(p + 0x70) = 0xc0a09f51b3bea367;
  dVar39 = dVar8 * _DAT_184013438;
  dVar26 = ((dVar47 - dVar25) + dVar3) - dVar26;
  *(uint64_t *)(*plVar1 + 8) = 0;
  dVar31 = dVar5 * _DAT_1840133b0;
  dVar25 = dVar14 * _DAT_184013350;
  *(uint64_t *)(*plVar1 + 0x10) = 0;
  dVar30 = dVar6 * _DAT_184013208;
  dVar6 = (dVar7 * dVar8 + hfDouble(CONCAT44(uVar55,uVar54)) + dVar6) * _DAT_184013470;
  *(uint64_t *)(*plVar1 + 0x18) = 0;
  dVar6 = dVar6 / dVar35;
  dVar27 = ((dVar39 + dVar7 + dVar15 + dVar31) - dVar25) * _DAT_184013480;
  *(double *)(*plVar1 + 0x20) = dVar6;
  dVar48 = (dVar18 + dVar17 + dVar45 + dVar20) * _DAT_184013230;
  *(double *)(*plVar1 + 0x28) = dVar27 / dVar35;
  *(double *)(*plVar1 + 0x30) = dVar30 / dVar35;
  dVar30 = (((dVar37 - dVar21) - dVar22) + dVar34) * _DAT_184013230;
  dVar48 = dVar48 / dVar35;
  *(double *)(*plVar1 + 0x38) =
       (((dVar8 - dVar16 * dVar8) + dVar15 + dVar16 + dVar28 * dVar8) * _DAT_184013218) / dVar35;
  *(double *)(*plVar1 + 0x40) = dVar48;
  *(double *)(*plVar1 + 0x48) = dVar30 / dVar35;
  *(double *)(*plVar1 + 0x50) = ((dVar29 + dVar15 + dVar44 + dVar40) * _DAT_184013450) / dVar35;
  dVar28 = dVar14 * _DAT_1840132f8;
  dVar27 = dVar8 * _DAT_1840134c8;
  dVar46 = dVar12 * _DAT_184013298;
  dVar45 = dVar12 * _DAT_184013348;
  *(double *)(*plVar1 + 0x58) = ((((dVar41 - dVar44) + dVar13) - dVar29) * _DAT_184013448) / dVar35;
  dVar37 = dVar24 * _DAT_184013250;
  dVar29 = dVar12 * _DAT_184013270;
  dVar30 = dVar14 * _DAT_184013320;
  dVar17 = ((((((dVar46 - dVar17) - dVar18) - dVar38) + dVar42 + dVar28) - _DAT_1840133d8) *
           _DAT_1840134a0) / dVar35;
  *(double *)(*plVar1 + 0x60) = dVar17;
  dVar28 = dVar19 * _DAT_1840132e0;
  dVar38 = dVar24 * _DAT_184013258;
  *(double *)(*plVar1 + 0x68) =
       (((((dVar21 - dVar29) + dVar22 + dVar23 + dVar47 + dVar49) - dVar30) + _DAT_1840133b8) *
       _DAT_1840134a0) / dVar35;
  dVar29 = dVar8 * _DAT_184013430;
  dVar30 = dVar19 * _DAT_1840132e8;
  *(double *)(*plVar1 + 0x70) =
       (((((dVar27 - dVar28) - dVar37) + dVar13) - dVar5 * _DAT_1840133a0) * _DAT_184013228) /
       dVar35;
  *(double *)(*plVar1 + 0x78) =
       (((((dVar45 + dVar29 + dVar15 + dVar30 + dVar38) - dVar43 * _DAT_184013238) +
         dVar5 * _DAT_184013398) - dVar14 * _DAT_184013330) * _DAT_184013488) / dVar35;
  dVar24 = dVar24 * _DAT_184013248;
  dVar28 = dVar5 * _DAT_1840133a8;
  **(uint64_t **)(p + 0x78) = 0x40a09f51b3bea367;
  dVar43 = dVar43 * _DAT_184013360;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 8) = 0xc0a09f51b3bea367;
  dVar30 = x * _DAT_1840132c0;
  dVar29 = (((dVar36 - dVar24) + dVar13) - dVar28) * _DAT_184013440;
  *(double *)(*(longlong *)(p + 0x78) + 0x10) =
       (((dVar39 + dVar15 + dVar7 + dVar31) - dVar25) * _DAT_184013478) / dVar35;
  *(double *)(*(longlong *)(p + 0x78) + 0x18) = dVar6;
  dVar28 = dVar8 * _DAT_184013408;
  *(double *)(*(longlong *)(p + 0x78) + 0x20) = dVar29 / dVar35;
  dVar39 = dVar12 * _DAT_184013290;
  dVar25 = dVar5 * _DAT_184013370;
  dVar5 = dVar5 * _DAT_184013388;
  *(double *)(*(longlong *)(p + 0x78) + 0x28) = dVar48;
  dVar31 = dVar8 * _DAT_184013420;
  dVar29 = dVar12 * _DAT_184013288;
  *(double *)(*(longlong *)(p + 0x78) + 0x30) =
       ((((((dVar30 + dVar28) - dVar39) + dVar49 + dVar43 + dVar25) - dVar14 * _DAT_184013300) +
        _DAT_1840133d0) * _DAT_1840134a8) / dVar35;
  dVar25 = x * _DAT_1840132b8;
  *(double *)(*(longlong *)(p + 0x78) + 0x38) = dVar17;
  dVar28 = dVar14 * _DAT_184013328;
  **(uint64_t **)(p + 0x80) = 0;
  *(double *)(*(longlong *)(p + 0x80) + 8) =
       ((((((dVar25 + dVar31) - dVar29) + dVar49 + dVar47 + dVar5) - dVar28) + _DAT_1840133c8) *
       _DAT_184013490) / dVar35;
  dVar28 = dVar26 * _DAT_1840134b0;
  dVar8 = dVar8 * _DAT_1840134b8;
  *(double *)(*(longlong *)(p + 0x80) + 0x10) = (dVar4 * _DAT_1840133e0) / dVar35;
  dVar26 = dVar26 * _DAT_184013458;
  *(double *)(*(longlong *)(p + 0x80) + 0x18) = dVar28 / dVar35;
  dVar26 = dVar26 / dVar35;
  dVar28 = dVar34 * x * _DAT_184013220;
  dVar49 = (dVar20 * x * _DAT_184013220) / dVar35;
  **(double **)(p + 0xe8) = dVar49;
  *(double *)(*(longlong *)(p + 0xe8) + 8) = dVar28 / dVar35;
  dVar28 = _DAT_183650d00;
  dVar25 = (dVar36 + _DAT_183650d00) * x * _DAT_1840133e8;
  *(double *)(*(longlong *)(p + 0xe8) + 0x10) =
       ((dVar40 - _DAT_183650d00) * x * _DAT_1840133f8) / dVar35;
  *(double *)(*(longlong *)(p + 0xe8) + 0x18) = ((dVar41 + dVar28) * x * _DAT_1840133f0) / dVar35;
  dVar28 = x * _DAT_1840132b0;
  **(double **)(p + 0xf0) = dVar25 / dVar35;
  dVar32 = dVar32 * x * _DAT_1840132d0;
  *(double *)(*(longlong *)(p + 0xf0) + 8) = dVar49;
  **(double **)(p + 0xf8) = dVar32 / dVar35;
  dVar32 = dVar12 * _DAT_184013280;
  dVar12 = dVar12 * _DAT_184013268;
  **(double **)(p + 0x88) = dVar26;
  dVar28 = ((((dVar8 - dVar28) + dVar32 + dVar42) - dVar22) + dVar14 * _DAT_184013318) -
           _DAT_1840133c0;
  *(double *)(*(longlong *)(p + 0x88) + 8) = (dVar28 * _DAT_184013468) / dVar35;
  *(double *)(*(longlong *)(p + 0x88) + 0x10) = (dVar3 * _DAT_184013200) / dVar35;
  dVar32 = dVar28 * _DAT_184013460;
  dVar28 = dVar28 * _DAT_184013498;
  *(double *)(*(longlong *)(p + 0x88) + 0x18) =
       (((dVar12 - dVar19 * dVar16) + dVar4 + dVar14 * _DAT_184013308) * _DAT_184013210) / dVar35;
  **(double **)(p + 0x90) = dVar32 / dVar35;
  *(double *)(*(longlong *)(p + 0x90) + 8) = dVar26;
  **(double **)(p + 0x98) = dVar28 / dVar35;
  fVar33 = *(float *)(p + 4);
  if (*(char *)(p + 0xc) != '\0') {
    fVar33 = fVar33 * _DAT_18365dc28;
  }
  SatchOver_27e1300(ha(plVar1),fVar33);
  fVar33 = (float)**(double **)(p + 0xc0);
  iVar11 = 0;
  if (0 < *(int *)(p + 0x124)) {
    lVar10 = 0;
    do {
      lVar2 = *(longlong *)(p + 0x148);
      iVar11 = iVar11 + 1;
      *(float *)(lVar10 + lVar2) =
           *(float *)(lVar10 + 8 + lVar2) - fVar33 * *(float *)(lVar10 + 4 + lVar2);
      lVar10 = lVar10 + 0xc;
    } while (iVar11 < *(int *)(p + 0x124));
  }
  fVar9 = _DAT_183650ce8;
  *(float *)(p + 0x134) = *(float *)(p + 0x13c) / (_DAT_183650ce8 - *(float *)(p + 0x13c) * fVar33);
  *(float *)(p + 0x138) = *(float *)(p + 0x140) / (fVar9 - *(float *)(p + 0x140) * fVar33);
  return;
}
void SatchOver_27e1300(longlong p,float rate)
{
  double dVar1;
  uint64_t *puVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  double *pdVar6;
  double *pdVar7;
  double dVar9;
  double dVar10;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  double *pdVar25;
  double *pdVar26;
  double *pdVar27;
  longlong lVar28;
  longlong lVar29;
  longlong lVar30;
  uint8_t (*pauVar31) [16];
  longlong lVar32;
  longlong lVar33;
  puVar2 = *(uint64_t **)(p + 0x98);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  lVar29 = 2;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  dVar9 = (double)(rate + rate);
  **(double **)(p + 0x98) = dVar9;
  *(double *)(*(longlong *)(p + 0x98) + 0x28) = dVar9;
  *(double *)(*(longlong *)(p + 0x98) + 0x50) = dVar9;
  *(double *)(*(longlong *)(p + 0x98) + 0x78) = dVar9;
  uVar3 = *(ulonglong *)p;
  uVar4 = *(ulonglong *)(p + 0xa0);
  uVar5 = *(ulonglong *)(p + 0x98);
    pdVar27 = (double *)(uVar3 + 8);
    lVar28 = uVar5 - uVar3;
    lVar30 = uVar4 - uVar3;
    lVar32 = 4;
    do {
      *(double *)(lVar30 + -8 + (longlong)pdVar27) =
           *(double *)(lVar28 + -8 + (longlong)pdVar27) - pdVar27[-1];
      *(double *)((longlong)pdVar27 + lVar30) = *(double *)((longlong)pdVar27 + lVar28) - *pdVar27;
      *(double *)(lVar30 + 8 + (longlong)pdVar27) =
           *(double *)(lVar28 + 8 + (longlong)pdVar27) - pdVar27[1];
      *(double *)((longlong)pdVar27 + lVar30 + 0x10) =
           *(double *)((longlong)pdVar27 + lVar28 + 0x10) - pdVar27[2];
      pdVar27 = pdVar27 + 4;
      lVar32 = lVar32 + -1;
    } while (lVar32 != 0);
  SatchOver_27d8aa0(ha(p + 0xa0));
  pdVar27 = *(double **)(p + 0xa0);
  lVar28 = 0;
  lVar30 = 4;
  do {
    pdVar6 = *(double **)(p + 0x10);
    dVar9 = *pdVar27;
    pdVar25 = pdVar27 + 1;
    pdVar7 = pdVar27 + 2;
    pdVar26 = pdVar27 + 3;
    pdVar27 = pdVar27 + 4;
    *(double *)(lVar28 + *(longlong *)(p + 0x30)) =
         *pdVar25 * pdVar6[1] + *pdVar26 * pdVar6[3] + dVar9 * *pdVar6 + *pdVar7 * pdVar6[2];
    lVar28 = lVar28 + 8;
    lVar30 = lVar30 + -1;
  } while (lVar30 != 0);
  **(uint64_t **)(p + 0x38) = **(uint64_t **)(p + 0x30);
  *(uint64_t *)(*(longlong *)(p + 0x38) + 8) = *(uint64_t *)(*(longlong *)(p + 0x30) + 8);
  *(uint64_t *)(*(longlong *)(p + 0x38) + 0x10) = *(uint64_t *)(*(longlong *)(p + 0x30) + 0x10);
  *(uint64_t *)(*(longlong *)(p + 0x38) + 0x18) = *(uint64_t *)(*(longlong *)(p + 0x30) + 0x18);
  uVar3 = *(ulonglong *)(p + 0xa8);
  uVar4 = *(ulonglong *)(p + 0x98);
  uVar5 = *(ulonglong *)p;
    pdVar27 = (double *)(uVar4 + 8);
    lVar29 = uVar5 - uVar4;
    lVar28 = uVar3 - uVar4;
    lVar30 = 4;
    do {
      *(double *)(lVar28 + -8 + (longlong)pdVar27) =
           *(double *)(lVar29 + -8 + (longlong)pdVar27) + pdVar27[-1];
      *(double *)(lVar28 + (longlong)pdVar27) = *(double *)(lVar29 + (longlong)pdVar27) + *pdVar27;
      *(double *)(lVar28 + 8 + (longlong)pdVar27) =
           *(double *)(lVar29 + 8 + (longlong)pdVar27) + pdVar27[1];
      *(double *)(lVar28 + 0x10 + (longlong)pdVar27) =
           *(double *)(lVar29 + 0x10 + (longlong)pdVar27) + pdVar27[2];
      pdVar27 = pdVar27 + 4;
      lVar30 = lVar30 + -1;
    } while (lVar30 != 0);
  puVar2 = *(uint64_t **)(p + 0x40);
  lVar29 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  do {
    pauVar31 = (uint8_t (*) [16])(*(longlong *)(p + 0x40) + lVar29);
    lVar28 = 0;
    lVar30 = 4;
    do {
      lVar32 = *(longlong *)(p + 0xa8);
      dVar9 = *(double *)(lVar29 + *(longlong *)(p + 0xa0));
      lVar29 = lVar29 + 8;
      pdVar27 = (double *)(lVar28 + lVar32);
      dVar10 = dVar9 * pdVar27[1] + *(double *)(*pauVar31 + 8);
      {const double packHi=dVar10,packLo=dVar9 * *pdVar27 + *(double *)*pauVar31;auto*packDst=reinterpret_cast<double*>(&(*pauVar31));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar27 = (double *)(lVar28 + 0x10 + lVar32);
      lVar28 = lVar28 + 0x20;
      dVar10 = dVar9 * pdVar27[1] + *(double *)(pauVar31[1] + 8);
      {const double packHi=dVar10,packLo=dVar9 * *pdVar27 + *(double *)pauVar31[1];auto*packDst=reinterpret_cast<double*>(&(pauVar31[1]));packDst[0]=packLo;packDst[1]=packHi;}
      lVar30 = lVar30 + -1;
    } while (lVar30 != 0);
  } while (lVar29 < 0x80);
  puVar2 = *(uint64_t **)(p + 0x48);
  lVar29 = 0;
  lVar28 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  do {
    lVar30 = *(longlong *)(p + 0x48);
    lVar32 = 0;
    pdVar27 = (double *)(lVar28 + lVar30);
    dVar9 = *pdVar27;
    dVar10 = pdVar27[1];
    lVar33 = 4;
    do {
      dVar1 = *(double *)(lVar29 + *(longlong *)(p + 0xa0));
      lVar29 = lVar29 + 8;
      pdVar27 = (double *)(lVar32 + *(longlong *)(p + 8));
      lVar32 = lVar32 + 0x10;
      dVar9 = dVar9 + *pdVar27 * dVar1;
      dVar10 = dVar10 + pdVar27[1] * dVar1;
      {const double packHi=dVar10,packLo=dVar9;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar28 + lVar30)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar33 = lVar33 + -1;
    } while (lVar33 != 0);
    lVar28 = lVar28 + 0x10;
  } while (lVar28 < 0x40);
  pdVar27 = *(double **)(p + 0x18);
  pdVar7 = *(double **)(p + 0x30);
  **(double **)(p + 0x50) =
       pdVar27[1] * pdVar7[1] + pdVar27[3] * pdVar7[3] + *pdVar27 * *pdVar7 + pdVar27[2] * pdVar7[2]
  ;
  pdVar27 = *(double **)(p + 0x50);
  pdVar7 = *(double **)(p + 0x28);
  *pdVar27 = *pdVar27 + *pdVar7;
  pdVar27[1] = pdVar7[1] + pdVar27[1];
  return;
}
void SatchOver_27d8aa0(longlong p)
{
  uint64_t uVar1;
  uint64_t uVar2;
  longlong lVar3;
  double dVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  longlong lVar12;
  longlong lVar13;
  int iVar14;
  longlong lVar15;
  uint uVar16;
  uint uVar17;
  double dVar18;
  double dVar19;
  int aiStack_88 [12];

  uVar2 = _DAT_183650d50;
  dVar4 = _DAT_183650d00;

  iVar10 = -1;
  lVar8 = 0;
  iVar9 = -1;
  aiStack_88[0] = 0;
  aiStack_88[1] = 0;
  aiStack_88[2] = 0;
  aiStack_88[3] = 0;
  lVar13 = -1;
  lVar15 = 0;
  do {
    dVar19 = 0.0;
    iVar14 = 0;
    lVar12 = 0;
    do {
      if (*(int *)((longlong)aiStack_88 + lVar12) != 1) {
        iVar11 = 0;
        lVar7 = 0;
        do {
          if (aiStack_88[lVar7] == 0) {
            uVar1 = *(uint64_t *)(*(longlong *)p + (lVar12 + lVar7) * 8);
            uVar16 = (uint)uVar1 & (uint)uVar2;
            uVar17 = (uint)((ulonglong)uVar1 >> 0x20) & (uint)((ulonglong)uVar2 >> 0x20);
            dVar18 = dVar19;
            if (dVar19 <= hfDouble(CONCAT44(uVar17,uVar16))) {
              dVar18 = hfDouble(CONCAT44(uVar17,uVar16));
            }
            iVar5 = iVar11;
            if (hfDouble(CONCAT44(uVar17,uVar16)) < dVar19) {
              iVar5 = iVar10;
            }
            iVar10 = iVar14;
            if (hfDouble(CONCAT44(uVar17,uVar16)) < dVar19) {
              iVar10 = iVar9;
            }
            iVar9 = iVar10;
            lVar6 = lVar7;
            if (hfDouble(CONCAT44(uVar17,uVar16)) < dVar19) {
              lVar6 = lVar13;
            }
            lVar13 = lVar6;
            dVar19 = dVar18;
            iVar10 = iVar5;
          }
          else if (1 < aiStack_88[lVar7]) goto LAB_1827d8df8;
          iVar11 = iVar11 + 1;
          lVar7 = lVar7 + 1;
        } while (iVar11 < 4);
      }
      iVar14 = iVar14 + 1;
      lVar12 = lVar12 + 4;
    } while (iVar14 < 4);
    aiStack_88[lVar13] = aiStack_88[lVar13] + 1;
    if (iVar9 != iVar10) {
      lVar12 = *(longlong *)p;
      lVar7 = (longlong)iVar9;
      uVar1 = *(uint64_t *)(lVar12 + lVar7 * 0x20);
      *(uint64_t *)(lVar12 + lVar7 * 0x20) = *(uint64_t *)(lVar12 + lVar13 * 0x20);
      *(uint64_t *)(lVar12 + lVar13 * 0x20) = uVar1;
      lVar12 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar12 + 8 + lVar7 * 0x20);
      *(uint64_t *)(lVar12 + 8 + lVar7 * 0x20) = *(uint64_t *)(lVar12 + 8 + lVar13 * 0x20);
      *(uint64_t *)(lVar12 + 8 + lVar13 * 0x20) = uVar1;
      lVar12 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar12 + 0x10 + lVar7 * 0x20);
      *(uint64_t *)(lVar12 + 0x10 + lVar7 * 0x20) = *(uint64_t *)(lVar12 + 0x10 + lVar13 * 0x20)
      ;
      *(uint64_t *)(lVar12 + 0x10 + lVar13 * 0x20) = uVar1;
      lVar12 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar12 + 0x18 + lVar7 * 0x20);
      *(uint64_t *)(lVar12 + 0x18 + lVar7 * 0x20) = *(uint64_t *)(lVar12 + 0x18 + lVar13 * 0x20)
      ;
      *(uint64_t *)(lVar12 + 0x18 + lVar13 * 0x20) = uVar1;
    }
    lVar12 = *(longlong *)p;
    *(int *)((longlong)aiStack_88 + lVar15 + 0x20) = iVar9;
    *(int *)((longlong)aiStack_88 + lVar15 + 0x10) = iVar10;
    dVar19 = *(double *)(lVar12 + lVar13 * 0x28);
    if (dVar19 == 0.0) goto LAB_1827d8df8;
    *(uint64_t *)(lVar12 + lVar13 * 0x28) = 0x3ff0000000000000;
    lVar12 = lVar13 * 8;
    dVar19 = dVar4 / dVar19;
    lVar7 = 0;
    *(double *)(*(longlong *)p + lVar13 * 0x20) =
         dVar19 * *(double *)(*(longlong *)p + lVar13 * 0x20);
    *(double *)(*(longlong *)p + 8 + lVar13 * 0x20) =
         dVar19 * *(double *)(*(longlong *)p + 8 + lVar13 * 0x20);
    *(double *)(*(longlong *)p + 0x10 + lVar13 * 0x20) =
         dVar19 * *(double *)(*(longlong *)p + 0x10 + lVar13 * 0x20);
    *(double *)(*(longlong *)p + 0x18 + lVar13 * 0x20) =
         dVar19 * *(double *)(*(longlong *)p + 0x18 + lVar13 * 0x20);
    do {
      if (lVar7 != lVar13) {
        lVar6 = lVar12 + lVar13 * -8;
        dVar19 = *(double *)(*(longlong *)p + lVar12);
        *(uint64_t *)(*(longlong *)p + lVar12) = 0;
        lVar3 = *(longlong *)p;
        *(double *)(lVar3 + lVar6) =
             *(double *)(lVar3 + lVar6) - dVar19 * *(double *)(lVar3 + lVar13 * 0x20);
        lVar3 = *(longlong *)p;
        *(double *)(lVar3 + 8 + lVar6) =
             *(double *)(lVar3 + 8 + lVar6) - dVar19 * *(double *)(lVar3 + 8 + lVar13 * 0x20);
        lVar6 = *(longlong *)p + (2 - lVar13) * 8;
        *(double *)(lVar6 + lVar12) =
             *(double *)(lVar6 + lVar12) -
             dVar19 * *(double *)(*(longlong *)p + 0x10 + lVar13 * 0x20);
        lVar6 = *(longlong *)p + (3 - lVar13) * 8;
        *(double *)(lVar6 + lVar12) =
             *(double *)(lVar6 + lVar12) -
             dVar19 * *(double *)(*(longlong *)p + 0x18 + lVar13 * 0x20);
      }
      lVar7 = lVar7 + 1;
      lVar12 = lVar12 + 0x20;
    } while (lVar7 < 4);
    lVar15 = lVar15 + 4;
  } while (lVar15 < 0x10);
  do {
    iVar10 = *(int *)((longlong)aiStack_88 + lVar8 + 0x1c);
    lVar13 = (longlong)iVar10;
    iVar9 = *(int *)((longlong)aiStack_88 + lVar8 + 0x2c);
    lVar15 = (longlong)iVar9;
    if (iVar9 != iVar10) {
      lVar12 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar12 + lVar15 * 8);
      *(uint64_t *)(lVar12 + lVar15 * 8) = *(uint64_t *)(lVar12 + lVar13 * 8);
      *(uint64_t *)(lVar12 + lVar13 * 8) = uVar2;
      lVar12 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar12 + 0x20 + lVar15 * 8);
      *(uint64_t *)(lVar12 + 0x20 + lVar15 * 8) = *(uint64_t *)(lVar12 + 0x20 + lVar13 * 8);
      *(uint64_t *)(lVar12 + 0x20 + lVar13 * 8) = uVar2;
      lVar12 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar12 + 0x40 + lVar15 * 8);
      *(uint64_t *)(lVar12 + 0x40 + lVar15 * 8) = *(uint64_t *)(lVar12 + 0x40 + lVar13 * 8);
      *(uint64_t *)(lVar12 + 0x40 + lVar13 * 8) = uVar2;
      lVar12 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar12 + 0x60 + lVar15 * 8);
      *(uint64_t *)(lVar12 + 0x60 + lVar15 * 8) = *(uint64_t *)(lVar12 + 0x60 + lVar13 * 8);
      *(uint64_t *)(lVar12 + 0x60 + lVar13 * 8) = uVar2;
    }
    lVar8 = lVar8 + -4;
  } while (-0xd < lVar8);
LAB_1827d8df8:
  return;
}
inline const double _DAT_183650cf8=[](){const uint64_t w=4602678819172646912ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_183658c28=[](){const uint64_t w=4562254508917369340ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_1836aed9c=hfFloat(3242196992u);
inline const float _DAT_183dd7c20=hfFloat(1078774989u);
inline const float _DAT_183f06600=hfFloat(1065336439u);
inline const double _DAT_184013998=[](){const uint64_t w=4496008031532672640ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013c68=[](){const uint64_t w=4554654796235452387ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013ce0=[](){const uint64_t w=4563965444430205901ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013d18=[](){const uint64_t w=4577787232279366713ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013d48=[](){const uint64_t w=4590674228339389109ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013d80=[](){const uint64_t w=4597069072268378400ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013ea8=[](){const uint64_t w=4616820122002590269ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013eb8=[](){const uint64_t w=4622939387996279931ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013ec0=[](){const uint64_t w=4623226492472524800ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184013f78=[](){const uint64_t w=4670310512404900523ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_184013f98=hfFloat(1095059374u);
inline const double _DAT_184014078=[](){const uint64_t w=13793998619868192535ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184014098=[](){const uint64_t w=13846474680337547919ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_1840140a0=hfFloat(3241043558u);
inline uint32_t SUB84(uint64_t v,int n){return uint32_t(v>>(n*8));}
void TubeDriver_27e22c0(longlong p,float *input,float *output,uint n);
void TubeDriver_27e2130(longlong p);
void TubeDriver_27e5590(longlong p);
void TubeDriver_27e5250(longlong p,float value);
void TubeDriver_2b97e50(longlong p,float*input,float*output,uint n);
void TubeDriver_27a9730(longlong *p);
void TubeDriver_27e9940(longlong p,float rate);
void TubeDriver_27e22c0(longlong p,float *input,float *output,uint n)
{
alignas(32)std::array<unsigned char,1448>nativeStack{};

  int iVar1;
  double *pdVar2;
  double *pdVar3;
  double *pdVar4;
  double *pdVar5;
  double *pdVar6;
  double *pdVar7;
  double *pdVar8;
  float *pfVar9;
  float *pfVar10;
  uint8_t (*pauVar11) [16];
  uint8_t auVar12 [16];
  uint8_t auVar13 [16];
  uint8_t auVar14 [16];
  uint8_t auVar15 [16];
  uint8_t auVar16 [16];
  double dVar17;
  double dVar18;
  uint8_t auVar19 [16];
  uint8_t auVar20 [16];
  double dVar21;
  uint8_t auVar22 [16];
  double dVar23;
  float fVar24;
  float fVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  double dVar30;
  double dVar31;
  double dVar32;
  double dVar33;
  double dVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double dVar40;
  double dVar41;
  double dVar42;
  float *pfVar43;
  longlong lVar44;
  uint uVar45;
  float *pfVar46;
  ulonglong uVar47;
  int iVar48;
  int iVar49;
  int iVar50;
  longlong lVar51;
  float fVar52;
  float fVar53;
  double dVar54;
  double dVar55;
  double dVar56;
  double dVar57;
  double dVar58;
  double dVar59;
  uint8_t auVar60 [16];
  uint8_t auVar61 [16];
  uint8_t auVar62 [16];
  uint8_t auVar63 [16];
  uint8_t auVar64 [16];
  uint8_t auVar65 [16];
  uint8_t auVar66 [16];
  uint8_t auVar67 [16];
  uint8_t auVar68 [16];
  uint8_t auVar69 [16];
  uint8_t auVar70 [16];
  uint8_t auVar71 [16];
  uint8_t auVar72 [16];
  uint8_t auVar73 [16];
  uint8_t auVar74 [16];
  uint8_t auVar75 [16];
  uint8_t auVar76 [16];
  uint8_t auVar77 [16];
  uint8_t auVar78 [16];
  uint8_t auVar79 [16];
  uint8_t auVar80 [16];
  uint8_t auVar81 [16];
  uint8_t auVar82 [16];
  uint8_t auVar83 [16];
  uint8_t auVar84 [16];
  uint8_t auVar85 [16];
  uint8_t auVar86 [16];
  uint8_t auVar87 [16];
  uint8_t auVar88 [16];
  uint8_t auVar89 [16];
  uint8_t auVar90 [16];
  uint uVar91;
  uint uVar92;
  double dVar93;
  double dVar94;
  double dVar95;
  double dVar96;
  double dVar97;
  double dVar98;
  double dVar99;
  uint uVar100;
  uint uVar101;
  uint uVar102;
  uint uVar103;
  uint uVar104;
  uint uVar105;
  uint uVar106;
auto*auStack_588=reinterpret_cast<uint8_t*>(nativeStack.data()+0);
auto*auStack_560=reinterpret_cast<uint*>(nativeStack.data()+40);
auto&dStack_558=*reinterpret_cast<double*>(nativeStack.data()+48);
auto&dStack_550=*reinterpret_cast<double*>(nativeStack.data()+56);
auto&dStack_548=*reinterpret_cast<double*>(nativeStack.data()+64);
auto&dStack_540=*reinterpret_cast<double*>(nativeStack.data()+72);
auto&dStack_538=*reinterpret_cast<double*>(nativeStack.data()+80);
auto&dStack_530=*reinterpret_cast<double*>(nativeStack.data()+88);
auto&dStack_528=*reinterpret_cast<double*>(nativeStack.data()+96);
auto&dStack_520=*reinterpret_cast<double*>(nativeStack.data()+104);
auto&dStack_518=*reinterpret_cast<double*>(nativeStack.data()+112);
auto&dStack_510=*reinterpret_cast<double*>(nativeStack.data()+120);
auto&dStack_508=*reinterpret_cast<double*>(nativeStack.data()+128);
auto&dStack_500=*reinterpret_cast<double*>(nativeStack.data()+136);
auto&dStack_4f8=*reinterpret_cast<double*>(nativeStack.data()+144);
auto&dStack_4f0=*reinterpret_cast<double*>(nativeStack.data()+152);
auto&dStack_4e8=*reinterpret_cast<double*>(nativeStack.data()+160);
auto&dStack_4e0=*reinterpret_cast<double*>(nativeStack.data()+168);
auto&dStack_4d8=*reinterpret_cast<double*>(nativeStack.data()+176);
auto&dStack_4d0=*reinterpret_cast<double*>(nativeStack.data()+184);
auto&dStack_4c8=*reinterpret_cast<double*>(nativeStack.data()+192);
auto&dStack_4c0=*reinterpret_cast<double*>(nativeStack.data()+200);
auto&dStack_4b8=*reinterpret_cast<double*>(nativeStack.data()+208);
auto&dStack_4b0=*reinterpret_cast<double*>(nativeStack.data()+216);
auto&dStack_4a8=*reinterpret_cast<double*>(nativeStack.data()+224);
auto&dStack_4a0=*reinterpret_cast<double*>(nativeStack.data()+232);
auto&dStack_498=*reinterpret_cast<double*>(nativeStack.data()+240);
auto&dStack_490=*reinterpret_cast<double*>(nativeStack.data()+248);
auto&dStack_488=*reinterpret_cast<double*>(nativeStack.data()+256);
auto&dStack_480=*reinterpret_cast<double*>(nativeStack.data()+264);
auto&dStack_478=*reinterpret_cast<double*>(nativeStack.data()+272);
auto&dStack_470=*reinterpret_cast<double*>(nativeStack.data()+280);
auto&dStack_468=*reinterpret_cast<double*>(nativeStack.data()+288);
auto&dStack_460=*reinterpret_cast<double*>(nativeStack.data()+296);
auto*adStack_458=reinterpret_cast<double*>(nativeStack.data()+304);
auto&dStack_448=*reinterpret_cast<double*>(nativeStack.data()+320);
auto&dStack_440=*reinterpret_cast<double*>(nativeStack.data()+328);
auto&dStack_438=*reinterpret_cast<double*>(nativeStack.data()+336);
auto&dStack_430=*reinterpret_cast<double*>(nativeStack.data()+344);
auto&dStack_428=*reinterpret_cast<double*>(nativeStack.data()+352);
auto&dStack_420=*reinterpret_cast<double*>(nativeStack.data()+360);
auto&dStack_418=*reinterpret_cast<double*>(nativeStack.data()+368);
auto&dStack_410=*reinterpret_cast<double*>(nativeStack.data()+376);
auto&dStack_408=*reinterpret_cast<double*>(nativeStack.data()+384);
auto&dStack_400=*reinterpret_cast<double*>(nativeStack.data()+392);
auto&dStack_3f8=*reinterpret_cast<double*>(nativeStack.data()+400);
auto&dStack_3f0=*reinterpret_cast<double*>(nativeStack.data()+408);
auto&dStack_3e8=*reinterpret_cast<double*>(nativeStack.data()+416);
auto&dStack_3e0=*reinterpret_cast<double*>(nativeStack.data()+424);
auto&dStack_3d8=*reinterpret_cast<double*>(nativeStack.data()+432);
auto&dStack_3d0=*reinterpret_cast<double*>(nativeStack.data()+440);
auto&dStack_3c8=*reinterpret_cast<double*>(nativeStack.data()+448);
auto&dStack_3c0=*reinterpret_cast<double*>(nativeStack.data()+456);
auto&dStack_3b8=*reinterpret_cast<double*>(nativeStack.data()+464);
auto&dStack_3b0=*reinterpret_cast<double*>(nativeStack.data()+472);
auto&dStack_3a8=*reinterpret_cast<double*>(nativeStack.data()+480);
auto&dStack_3a0=*reinterpret_cast<double*>(nativeStack.data()+488);
auto&dStack_398=*reinterpret_cast<double*>(nativeStack.data()+496);
auto&dStack_390=*reinterpret_cast<double*>(nativeStack.data()+504);
auto&dStack_388=*reinterpret_cast<double*>(nativeStack.data()+512);
auto&dStack_380=*reinterpret_cast<double*>(nativeStack.data()+520);
auto&dStack_378=*reinterpret_cast<double*>(nativeStack.data()+528);
auto&dStack_370=*reinterpret_cast<double*>(nativeStack.data()+536);
auto&dStack_368=*reinterpret_cast<double*>(nativeStack.data()+544);
auto&dStack_360=*reinterpret_cast<double*>(nativeStack.data()+552);
auto&dStack_358=*reinterpret_cast<double*>(nativeStack.data()+560);
auto&dStack_350=*reinterpret_cast<double*>(nativeStack.data()+568);
auto&dStack_348=*reinterpret_cast<double*>(nativeStack.data()+576);
auto&dStack_340=*reinterpret_cast<double*>(nativeStack.data()+584);
auto&dStack_338=*reinterpret_cast<double*>(nativeStack.data()+592);
auto&dStack_330=*reinterpret_cast<double*>(nativeStack.data()+600);
auto*adStack_328=reinterpret_cast<double*>(nativeStack.data()+608);
auto&uStack_318=*reinterpret_cast<uint*>(nativeStack.data()+624);
auto&uStack_314=*reinterpret_cast<uint*>(nativeStack.data()+628);
auto&uStack_310=*reinterpret_cast<uint*>(nativeStack.data()+632);
auto&uStack_30c=*reinterpret_cast<uint*>(nativeStack.data()+636);
auto*adStack_308=reinterpret_cast<double*>(nativeStack.data()+640);
auto&dStack_2e0=*reinterpret_cast<double*>(nativeStack.data()+680);
auto&dStack_2d8=*reinterpret_cast<double*>(nativeStack.data()+688);
auto&dStack_2d0=*reinterpret_cast<double*>(nativeStack.data()+696);
auto&dStack_2c8=*reinterpret_cast<double*>(nativeStack.data()+704);
auto&dStack_2c0=*reinterpret_cast<double*>(nativeStack.data()+712);
auto&dStack_2b8=*reinterpret_cast<double*>(nativeStack.data()+720);
auto&dStack_2b0=*reinterpret_cast<double*>(nativeStack.data()+728);
auto&dStack_2a8=*reinterpret_cast<double*>(nativeStack.data()+736);
auto&dStack_2a0=*reinterpret_cast<double*>(nativeStack.data()+744);
auto&dStack_298=*reinterpret_cast<double*>(nativeStack.data()+752);
auto&dStack_290=*reinterpret_cast<double*>(nativeStack.data()+760);
auto&dStack_288=*reinterpret_cast<double*>(nativeStack.data()+768);
auto&dStack_280=*reinterpret_cast<double*>(nativeStack.data()+776);
auto&dStack_278=*reinterpret_cast<double*>(nativeStack.data()+784);
auto&dStack_270=*reinterpret_cast<double*>(nativeStack.data()+792);
auto&dStack_268=*reinterpret_cast<double*>(nativeStack.data()+800);
auto&dStack_260=*reinterpret_cast<double*>(nativeStack.data()+808);
auto*auStack_250=reinterpret_cast<uint8_t*>(nativeStack.data()+824);
auto&dStack_240=*reinterpret_cast<double*>(nativeStack.data()+840);
auto&dStack_238=*reinterpret_cast<double*>(nativeStack.data()+848);
auto&dStack_230=*reinterpret_cast<double*>(nativeStack.data()+856);
auto&dStack_228=*reinterpret_cast<double*>(nativeStack.data()+864);
auto*auStack_220=reinterpret_cast<uint8_t*>(nativeStack.data()+872);
auto&dStack_200=*reinterpret_cast<double*>(nativeStack.data()+904);
auto&uStack_1f8=*reinterpret_cast<uint64_t*>(nativeStack.data()+912);
auto*adStack_1f0=reinterpret_cast<double*>(nativeStack.data()+920);
auto*auStack_1c0=reinterpret_cast<uint8_t*>(nativeStack.data()+968);
auto*auStack_1a0=reinterpret_cast<uint8_t*>(nativeStack.data()+1000);
auto*auStack_180=reinterpret_cast<uint8_t*>(nativeStack.data()+1032);
auto*auStack_160=reinterpret_cast<uint8_t*>(nativeStack.data()+1064);
auto&dStack_150=*reinterpret_cast<double*>(nativeStack.data()+1080);
auto&dStack_148=*reinterpret_cast<double*>(nativeStack.data()+1088);
auto&dStack_140=*reinterpret_cast<double*>(nativeStack.data()+1096);
auto&dStack_138=*reinterpret_cast<double*>(nativeStack.data()+1104);
auto&dStack_120=*reinterpret_cast<double*>(nativeStack.data()+1128);
auto&uStack_118=*reinterpret_cast<uint64_t*>(nativeStack.data()+1136);
  fVar52 = nativeDecibels(_DAT_1836aed9c);
  uVar47 = (ulonglong)(uint)((int)n >> 2);
  pfVar43 = input;
  pfVar46 = output;
  if (0 < (int)n >> 2) {
    do {
      fVar53 = pfVar43[1];
      fVar24 = pfVar43[2];
      fVar25 = pfVar43[3];
      *pfVar46 = *pfVar43 * fVar52;
      pfVar46[1] = fVar53 * fVar52;
      pfVar46[2] = fVar24 * fVar52;
      pfVar46[3] = fVar25 * fVar52;
      uVar47 = uVar47 - 1;
      pfVar43 = pfVar43 + 4;
      pfVar46 = pfVar46 + 4;
    } while (uVar47 != 0);
  }
  uVar45 = n & 3;
  if (uVar45 != 1) {
    if (uVar45 != 2) {
      if (uVar45 != 3) goto LAB_1827e23c9;
      output[(longlong)(int)n + -3] = fVar52 * input[(longlong)(int)n + -3];
    }
    output[(longlong)(int)n + -2] = fVar52 * input[(longlong)(int)n + -2];
  }
  output[(longlong)(int)n + -1] = fVar52 * input[(longlong)(int)n + -1];
LAB_1827e23c9:
  auStack_560[0] = n;
  DS1_1ff3100(ha(p + 0x260),hp<float>(output),hp<float>(output),n);
  pfVar43 = output;
  if (*(char *)(p + 0xc) != '\0') {
    SD1_28bca70(ha(p + 0x3c),hp<float>(output),hp<float>(*(float **)(p + 0x80)),hp<uint>(auStack_560));
    pfVar43 = *(float **)(p + 0x80);
  }
  TubeDriver_2b97e50(ha(p + 0x200),pfVar43,pfVar43,auStack_560[0]);
  iVar50 = 0;
  if ((int)auStack_560[0] < 1) {
LAB_1827e50b6:
    if (*(char *)(p + 0xc) != '\0') {
      SD1_28bcc00(ha(p + 0x5c),hp<float>(*(float **)(p + 0x80)),hp<float>(output),hp<uint>(auStack_560));
    }
    DS1_1ff3100(ha(p + 0x27c),hp<float>(output),hp<float>(output),auStack_560[0]);
    return;
  }
  lVar51 = 0;
LAB_1827e2431:
  fVar52 = pfVar43[lVar51];
  fVar53 = _DAT_1840140a0;
  if ((_DAT_1840140a0 < fVar52) && (fVar53 = _DAT_184013f98, fVar52 <= _DAT_184013f98)) {
    fVar53 = fVar52;
  }
  pfVar43[lVar51] = fVar53;
  dVar42 = _DAT_184014098;
  dVar41 = _DAT_184013ec0;
  pdVar2 = *(double **)(p + 0xe8);
  pdVar3 = *(double **)(p + 0xf0);
  pdVar4 = *(double **)(p + 0xd8);
  pdVar5 = *(double **)(p + 0xc0);
  dVar17 = _DAT_184013ec0 + pdVar3[2];
  dVar95 = pdVar3[3] + 0.0;
  pdVar6 = *(double **)(p + 0x100);
  dVar94 = *pdVar2;
  dVar56 = pdVar2[1];
  dVar18 = pdVar2[2];
  dVar97 = pdVar2[3];
  dVar98 = pdVar2[4];
  dVar96 = pdVar2[5];
  dVar58 = pdVar2[6];
  dVar57 = pdVar2[7];
  dVar26 = pdVar2[8];
  dVar27 = pdVar2[9];
  dVar55 = *pdVar6;
  dVar28 = pdVar6[1];
  dVar29 = pdVar6[2];
  dVar30 = pdVar6[3];
  dVar54 = (double)fVar53;
  dStack_200 = _DAT_184013ec0;
  uStack_1f8 = 0;
  (*reinterpret_cast<uint32_t*>(auStack_220+8)) = SUB84(dVar54,0);
  (*reinterpret_cast<double*>(auStack_220)) = _DAT_184014098;
  (*reinterpret_cast<uint32_t*>(auStack_220+12)) = (int)(hfBits64(dVar54) >> 0x20);
  dVar59 = _DAT_184014098 + *pdVar3;
  dVar54 = dVar54 + pdVar3[1];
  uVar91 = SUB84(dVar54,0);
  uVar92 = (uint)(hfBits64(dVar54) >> 0x20);
  pdVar3 = *(double **)(p + 0xd0);
  (*reinterpret_cast<uint32_t*>(auStack_250+8)) = SUB84(dVar95,0);
  (*reinterpret_cast<double*>(auStack_250)) = dVar17;
  (*reinterpret_cast<uint32_t*>(auStack_250+12)) = (int)(hfBits64(dVar95) >> 0x20);
  (*reinterpret_cast<uint32_t*>(auVar60+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar60)) = dVar59;
  (*reinterpret_cast<uint32_t*>(auVar60+12)) = uVar92;
  dVar23 = (dVar97 * pdVar3[3] + dVar56 * pdVar3[1] + dVar96 * pdVar3[5] + dVar57 * pdVar3[7] +
           dVar27 * pdVar3[9] + (*reinterpret_cast<double*>(auVar60+8)) * pdVar4[1] + dVar95 * pdVar4[3] + dVar28 * pdVar5[1]
           + dVar30 * pdVar5[3])+(dVar18 * pdVar3[2] + dVar94 * *pdVar3 + dVar98 * pdVar3[4] + dVar58 * pdVar3[6] +
           dVar26 * pdVar3[8] + dVar59 * *pdVar4 + dVar17 * pdVar4[2] + dVar55 * *pdVar5 +
           dVar29 * pdVar5[2]);
  (*reinterpret_cast<uint32_t*>(auVar61+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar61)) = dVar59;
  (*reinterpret_cast<uint32_t*>(auVar61+12)) = uVar92;
  dVar93 = (dVar97 * pdVar3[0xd] + dVar56 * pdVar3[0xb] + dVar96 * pdVar3[0xf] +
           dVar57 * pdVar3[0x11] + dVar27 * pdVar3[0x13] + (*reinterpret_cast<double*>(auVar61+8)) * pdVar4[5] +
           dVar95 * pdVar4[7] + dVar28 * pdVar5[5] + dVar30 * pdVar5[7])+(dVar18 * pdVar3[0xc] + dVar94 * pdVar3[10] + dVar98 * pdVar3[0xe] + dVar58 * pdVar3[0x10]
           + dVar26 * pdVar3[0x12] + dVar59 * pdVar4[4] + dVar17 * pdVar4[6] + dVar55 * pdVar5[4] +
           dVar29 * pdVar5[6]);
  uVar101 = SUB84(dVar93,0);
  uVar102 = (uint)(hfBits64(dVar93) >> 0x20);
  (*reinterpret_cast<uint32_t*>(auVar62+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar62)) = dVar59;
  (*reinterpret_cast<uint32_t*>(auVar62+12)) = uVar92;
  dVar21 = (dVar97 * pdVar3[0x17] + dVar56 * pdVar3[0x15] + dVar96 * pdVar3[0x19] +
           dVar57 * pdVar3[0x1b] + dVar27 * pdVar3[0x1d] + (*reinterpret_cast<double*>(auVar62+8)) * pdVar4[9] +
           dVar95 * pdVar4[0xb] + dVar28 * pdVar5[9] + dVar30 * pdVar5[0xb])+(dVar18 * pdVar3[0x16] + dVar94 * pdVar3[0x14] + dVar98 * pdVar3[0x18] +
           dVar58 * pdVar3[0x1a] + dVar26 * pdVar3[0x1c] + dVar59 * pdVar4[8] + dVar17 * pdVar4[10]
           + dVar55 * pdVar5[8] + dVar29 * pdVar5[10]);
  (*reinterpret_cast<uint32_t*>(auVar63+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar63)) = dVar59;
  (*reinterpret_cast<uint32_t*>(auVar63+12)) = uVar92;
  dVar99 = (dVar97 * pdVar3[0x21] + dVar56 * pdVar3[0x1f] + dVar96 * pdVar3[0x23] +
           dVar57 * pdVar3[0x25] + dVar27 * pdVar3[0x27] + (*reinterpret_cast<double*>(auVar63+8)) * pdVar4[0xd] +
           dVar95 * pdVar4[0xf] + dVar28 * pdVar5[0xd] + dVar30 * pdVar5[0xf])+(dVar18 * pdVar3[0x20] + dVar94 * pdVar3[0x1e] + dVar98 * pdVar3[0x22] +
           dVar58 * pdVar3[0x24] + dVar26 * pdVar3[0x26] + dVar59 * pdVar4[0xc] +
           dVar17 * pdVar4[0xe] + dVar55 * pdVar5[0xc] + dVar29 * pdVar5[0xe]);
  (*reinterpret_cast<uint32_t*>(auVar64+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar64)) = dVar59;
  (*reinterpret_cast<uint32_t*>(auVar64+12)) = uVar92;
  dVar18 = (dVar97 * pdVar3[0x2b] + dVar56 * pdVar3[0x29] + dVar96 * pdVar3[0x2d] +
           dVar57 * pdVar3[0x2f] + dVar27 * pdVar3[0x31] + (*reinterpret_cast<double*>(auVar64+8)) * pdVar4[0x11] +
           dVar95 * pdVar4[0x13] + dVar28 * pdVar5[0x11] + dVar30 * pdVar5[0x13])+(dVar18 * pdVar3[0x2a] + dVar94 * pdVar3[0x28] + dVar98 * pdVar3[0x2c] +
           dVar58 * pdVar3[0x2e] + dVar26 * pdVar3[0x30] + dVar59 * pdVar4[0x10] +
           dVar17 * pdVar4[0x12] + dVar55 * pdVar5[0x10] + dVar29 * pdVar5[0x12]);
  (*reinterpret_cast<uint32_t*>(auVar65+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar65)) = dVar59;
  (*reinterpret_cast<uint32_t*>(auVar65+12)) = uVar92;
  dVar97 = (pdVar2[3] * pdVar3[0x35] + dVar56 * pdVar3[0x33] + dVar96 * pdVar3[0x37] +
           dVar57 * pdVar3[0x39] + dVar27 * pdVar3[0x3b] + (*reinterpret_cast<double*>(auVar65+8)) * pdVar4[0x15] +
           dVar95 * pdVar4[0x17] + dVar28 * pdVar5[0x15] + dVar30 * pdVar5[0x17])+(pdVar2[2] * pdVar3[0x34] + dVar94 * pdVar3[0x32] + dVar98 * pdVar3[0x36] +
           dVar58 * pdVar3[0x38] + dVar26 * pdVar3[0x3a] + dVar59 * pdVar4[0x14] +
           dVar17 * pdVar4[0x16] + dVar55 * pdVar5[0x14] + dVar29 * pdVar5[0x16]);
  uVar100 = (uint)(hfBits64(dVar97) >> 0x20);
  (*reinterpret_cast<uint32_t*>(auVar66+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar66)) = dVar59;
  (*reinterpret_cast<uint32_t*>(auVar66+12)) = uVar92;
  dVar93 = (pdVar2[3] * pdVar3[0x3f] + dVar56 * pdVar3[0x3d] + dVar96 * pdVar3[0x41] +
           dVar57 * pdVar3[0x43] + dVar27 * pdVar3[0x45] + (*reinterpret_cast<double*>(auVar66+8)) * pdVar4[0x19] +
           dVar95 * pdVar4[0x1b] + dVar28 * pdVar5[0x19] + pdVar6[3] * pdVar5[0x1b])+(pdVar2[2] * pdVar3[0x3e] + dVar94 * pdVar3[0x3c] + dVar98 * pdVar3[0x40] +
           dVar58 * pdVar3[0x42] + dVar26 * pdVar3[0x44] + dVar59 * pdVar4[0x18] +
           dVar17 * pdVar4[0x1a] + dVar55 * pdVar5[0x18] + pdVar6[2] * pdVar5[0x1a]);
  (*reinterpret_cast<uint32_t*>(auVar67+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar67)) = dVar59;
  (*reinterpret_cast<uint32_t*>(auVar67+12)) = uVar92;
  pdVar7 = *(double **)(p + 0xa8);
  pdVar8 = *(double **)(p + 0xb0);
  dVar95 = (pdVar2[3] * pdVar3[0x49] + dVar56 * pdVar3[0x47] + dVar96 * pdVar3[0x4b] +
           dVar57 * pdVar3[0x4d] + dVar27 * pdVar3[0x4f] + (*reinterpret_cast<double*>(auVar67+8)) * pdVar4[0x1d] +
           dVar95 * pdVar4[0x1f] + pdVar6[1] * pdVar5[0x1d] + pdVar6[3] * pdVar5[0x1f])+(pdVar2[2] * pdVar3[0x48] + dVar94 * pdVar3[0x46] + dVar98 * pdVar3[0x4a] +
           dVar58 * pdVar3[0x4c] + dVar26 * pdVar3[0x4e] + dVar59 * pdVar4[0x1c] +
           dVar17 * pdVar4[0x1e] + *pdVar6 * pdVar5[0x1c] + pdVar6[2] * pdVar5[0x1e]);
  uVar91 = SUB84(dVar95,0);
  uVar92 = (uint)(hfBits64(dVar95) >> 0x20);
  dStack_120 = pdVar2[2] * pdVar3[0x52] + dVar94 * pdVar3[0x50] + dVar98 * pdVar3[0x54] +
               dVar58 * pdVar3[0x56] + dVar26 * pdVar3[0x58] + dVar59 * pdVar4[0x20] +
               dVar17 * pdVar4[0x22] + *pdVar6 * pdVar5[0x20] + pdVar6[2] * pdVar5[0x22];
  dVar17 = pdVar2[3] * pdVar3[0x53] + dVar56 * pdVar3[0x51] + dVar96 * pdVar3[0x55] +
           dVar57 * pdVar3[0x57] + dVar27 * pdVar3[0x59] + dVar54 * pdVar4[0x21] +
           (double)(*reinterpret_cast<double*>(auStack_250+8)) * pdVar4[0x23] + pdVar6[1] * pdVar5[0x21] +
           pdVar6[3] * pdVar5[0x23];
  (*reinterpret_cast<uint32_t*>(auStack_160+8)) = SUB84(dVar99,0);
  (*reinterpret_cast<double*>(auStack_160)) = dVar21;
  (*reinterpret_cast<uint32_t*>(auStack_160+12)) = (int)(hfBits64(dVar99) >> 0x20);
  (*reinterpret_cast<uint32_t*>(auVar68+8)) = SUB84(dVar17,0);
  (*reinterpret_cast<double*>(auVar68)) = dStack_120;
  (*reinterpret_cast<uint32_t*>(auVar68+12)) = (int)(hfBits64(dVar17) >> 0x20);
  (*reinterpret_cast<uint32_t*>(auStack_180+8)) = uVar101;
  (*reinterpret_cast<double*>(auStack_180)) = dVar23;
  (*reinterpret_cast<uint32_t*>(auStack_180+12)) = uVar102;
  dStack_120 = (*reinterpret_cast<double*>(auVar68+8)) + dStack_120;
  (*reinterpret_cast<uint32_t*>(auStack_1c0+8)) = SUB84(dVar97,0);
  (*reinterpret_cast<double*>(auStack_1c0)) = dVar18;
  (*reinterpret_cast<uint32_t*>(auStack_1c0+12)) = uVar100;
  (*reinterpret_cast<uint32_t*>(auStack_1a0+8)) = uVar91;
  (*reinterpret_cast<double*>(auStack_1a0)) = dVar93;
  (*reinterpret_cast<uint32_t*>(auStack_1a0+12)) = uVar92;
  (*reinterpret_cast<uint32_t*>(auVar69+8)) = uVar101;
  (*reinterpret_cast<double*>(auVar69)) = dVar23;
  (*reinterpret_cast<uint32_t*>(auVar69+12)) = uVar102;
  (*reinterpret_cast<uint32_t*>(auVar70+8)) = SUB84(dVar97,0);
  (*reinterpret_cast<double*>(auVar70)) = dVar18;
  (*reinterpret_cast<uint32_t*>(auVar70+12)) = uVar100;
  uStack_118 = 0;
  (*reinterpret_cast<uint32_t*>(auVar71+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar71)) = dVar93;
  (*reinterpret_cast<uint32_t*>(auVar71+12)) = uVar92;
  dStack_150 = dVar21 * pdVar7[2] + dVar23 * *pdVar7 + dVar18 * pdVar7[4] + dVar93 * pdVar7[6] +
               dStack_120 * pdVar7[8] + _DAT_184014098 * *pdVar8 + _DAT_184013ec0 * pdVar8[2];
  dVar17 = dVar99 * pdVar7[3] + (*reinterpret_cast<double*>(auVar69+8)) * pdVar7[1] + (*reinterpret_cast<double*>(auVar70+8)) * pdVar7[5] +
           (*reinterpret_cast<double*>(auVar71+8)) * pdVar7[7] + pdVar7[9] * 0.0 + (double)(*reinterpret_cast<double*>(auStack_220+8)) * pdVar8[1] +
           pdVar8[3] * 0.0;
  (*reinterpret_cast<uint32_t*>(auVar72+8)) = SUB84(dVar17,0);
  (*reinterpret_cast<double*>(auVar72)) = dStack_150;
  (*reinterpret_cast<uint32_t*>(auVar72+12)) = (int)(hfBits64(dVar17) >> 0x20);
  dStack_150 = (*reinterpret_cast<double*>(auVar72+8)) + dStack_150;
  iVar1 = *(int *)(p + 0x160);
  (*reinterpret_cast<uint32_t*>(auVar73+8)) = uVar101;
  (*reinterpret_cast<double*>(auVar73)) = dVar23;
  (*reinterpret_cast<uint32_t*>(auVar73+12)) = uVar102;
  (*reinterpret_cast<uint32_t*>(auVar74+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar74)) = dVar93;
  (*reinterpret_cast<uint32_t*>(auVar74+12)) = uVar92;
  dStack_148 = dVar21 * pdVar7[0xc] + dVar23 * pdVar7[10] + dVar18 * pdVar7[0xe] +
               dVar93 * pdVar7[0x10] + dStack_120 * pdVar7[0x12] + _DAT_184014098 * pdVar8[4] +
               _DAT_184013ec0 * pdVar8[6];
  dVar17 = dVar99 * pdVar7[0xd] + (*reinterpret_cast<double*>(auVar73+8)) * pdVar7[0xb] + dVar97 * pdVar7[0xf] +
           (*reinterpret_cast<double*>(auVar74+8)) * pdVar7[0x11] + pdVar7[0x13] * 0.0 + (double)(*reinterpret_cast<double*>(auStack_220+8)) * pdVar8[5]
           + pdVar8[7] * 0.0;
  (*reinterpret_cast<uint32_t*>(auVar75+8)) = SUB84(dVar17,0);
  (*reinterpret_cast<double*>(auVar75)) = dStack_148;
  (*reinterpret_cast<uint32_t*>(auVar75+12)) = (int)(hfBits64(dVar17) >> 0x20);
  dStack_148 = (*reinterpret_cast<double*>(auVar75+8)) + dStack_148;
  (*reinterpret_cast<uint32_t*>(auVar76+8)) = uVar101;
  (*reinterpret_cast<double*>(auVar76)) = dVar23;
  (*reinterpret_cast<uint32_t*>(auVar76+12)) = uVar102;
  (*reinterpret_cast<uint32_t*>(auVar77+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar77)) = dVar93;
  (*reinterpret_cast<uint32_t*>(auVar77+12)) = uVar92;
  dStack_140 = dVar21 * pdVar7[0x16] + dVar23 * pdVar7[0x14] + dVar18 * pdVar7[0x18] +
               dVar93 * pdVar7[0x1a] + dStack_120 * pdVar7[0x1c] + _DAT_184014098 * pdVar8[8] +
               _DAT_184013ec0 * pdVar8[10];
  dVar17 = dVar99 * pdVar7[0x17] + (*reinterpret_cast<double*>(auVar76+8)) * pdVar7[0x15] + dVar97 * pdVar7[0x19] +
           (*reinterpret_cast<double*>(auVar77+8)) * pdVar7[0x1b] + pdVar7[0x1d] * 0.0 + (double)(*reinterpret_cast<double*>(auStack_220+8)) * pdVar8[9]
           + pdVar8[0xb] * 0.0;
  (*reinterpret_cast<uint32_t*>(auVar78+8)) = SUB84(dVar17,0);
  (*reinterpret_cast<double*>(auVar78)) = dStack_140;
  (*reinterpret_cast<uint32_t*>(auVar78+12)) = (int)(hfBits64(dVar17) >> 0x20);
  dStack_140 = (*reinterpret_cast<double*>(auVar78+8)) + dStack_140;
  (*reinterpret_cast<uint32_t*>(auVar79+8)) = uVar101;
  (*reinterpret_cast<double*>(auVar79)) = dVar23;
  (*reinterpret_cast<uint32_t*>(auVar79+12)) = uVar102;
  dVar17 = pdVar7[0x1e];
  dVar95 = pdVar7[0x1f];
  dVar59 = pdVar7[0x20];
  dVar54 = pdVar7[0x21];
  dVar94 = pdVar7[0x22];
  dVar56 = pdVar7[0x23];
  (*reinterpret_cast<uint32_t*>(auVar80+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar80)) = dVar93;
  (*reinterpret_cast<uint32_t*>(auVar80+12)) = uVar92;
  dVar98 = pdVar7[0x24];
  dVar96 = pdVar7[0x25];
  dVar58 = pdVar7[0x26];
  dVar57 = pdVar7[0x27];
  dVar26 = pdVar8[0xd];
  dVar55 = _DAT_184014098 * pdVar8[0xc];
  dVar27 = pdVar8[0xf];
  dStack_138 = _DAT_184013ec0 * pdVar8[0xe];
  *(double **)(p + 0x140) = &dStack_150;
  dStack_138 = dVar21 * dVar59 + dVar23 * dVar17 + dVar18 * dVar94 + dVar93 * dVar98 +
               dStack_120 * dVar58 + dVar55 + dStack_138;
  dVar17 = dVar99 * dVar54 + (*reinterpret_cast<double*>(auVar79+8)) * dVar95 + dVar97 * dVar56 + (*reinterpret_cast<double*>(auVar80+8)) * dVar96 +
           dVar57 * 0.0 + (double)(*reinterpret_cast<double*>(auStack_220+8)) * dVar26 + dVar27 * 0.0;
  (*reinterpret_cast<uint32_t*>(auVar81+8)) = SUB84(dVar17,0);
  (*reinterpret_cast<double*>(auVar81)) = dStack_138;
  (*reinterpret_cast<uint32_t*>(auVar81+12)) = (int)(hfBits64(dVar17) >> 0x20);
  dStack_138 = (*reinterpret_cast<double*>(auVar81+8)) + dStack_138;
  pdVar2 = (double *)**(uint64_t **)(p + 0x178);
  dStack_420 = *pdVar2;
  uVar91 = SUB84(dStack_420,0);
  uVar92 = (uint)(hfBits64(dStack_420) >> 0x20);
  iVar48 = 0;
  dStack_418 = pdVar2[1];
  uVar100 = SUB84(dStack_418,0);
  uVar101 = (uint)(hfBits64(dStack_418) >> 0x20);
  dStack_438 = pdVar2[2];
  uVar102 = SUB84(dStack_438,0);
  uVar103 = (uint)(hfBits64(dStack_438) >> 0x20);
  dStack_430 = pdVar2[3];
  uVar104 = SUB84(dStack_430,0);
  uVar105 = (uint)(hfBits64(dStack_430) >> 0x20);
  dStack_368 = *(double *)(p + 0x148) * *(double *)(p + 0x148);
  dStack_288 = *(double *)(p + 0x150) * *(double *)(p + 0x150);
  dStack_290 = *(double *)(p + 0x158) * *(double *)(p + 0x158);
  adStack_458[0] = dStack_420;
  adStack_458[1] = dStack_418;
  dStack_448 = dStack_438;
  dStack_440 = dStack_430;
  if (0 < iVar1) {
    pdVar2 = (double *)**(uint64_t **)(p + 0x168);
    dStack_280 = pdVar2[4];
    dStack_278 = pdVar2[5];
    dStack_270 = pdVar2[6];
    dStack_268 = pdVar2[7];
    dStack_260 = pdVar2[0xc];
    (*reinterpret_cast<double*>(auStack_250)) = pdVar2[0xd];
    dStack_2d8 = dStack_280 * 0.0;
    dStack_2a8 = dStack_278 * 0.0;
    dStack_240 = dStack_270 * 0.0;
    dStack_238 = dStack_268 * 0.0;
    dStack_230 = dStack_260 * 0.0;
    dStack_228 = (double)(*reinterpret_cast<double*>(auStack_250)) * 0.0;
    dVar17 = pdVar2[0xe];
    adStack_308[4] = dVar17 * 0.0;
    dStack_2e0 = pdVar2[0xf] * 0.0;
    do {
      pfVar46 = *(float **)(p + 0x1a8);
      dVar95 = *pdVar2 * hfDouble(CONCAT44(uVar92,uVar91)) + dStack_150 +
               pdVar2[1] * hfDouble(CONCAT44(uVar101,uVar100)) +
               pdVar2[2] * hfDouble(CONCAT44(uVar103,uVar102)) +
               pdVar2[3] * hfDouble(CONCAT44(uVar105,uVar104));
      dVar54 = dVar95 * _DAT_184013eb8;
      dStack_428 = (double)*(float *)(p + 0x198);
      dVar59 = pdVar2[8] * hfDouble(CONCAT44(uVar92,uVar91)) + dStack_140 +
               pdVar2[9] * hfDouble(CONCAT44(uVar101,uVar100)) +
               pdVar2[10] * hfDouble(CONCAT44(uVar103,uVar102)) +
               pdVar2[0xb] * hfDouble(CONCAT44(uVar105,uVar104));
      dVar99 = dVar54 - dStack_428;
      dStack_2a0 = (double)*(float *)(p + 0x1a0);
      dStack_370 = (double)*(float *)(p + 0x194);
      dStack_298 = (double)*(float *)(p + 0x1a4);
      dVar97 = dVar99 * dStack_370;
      dVar95 = ((dStack_280 * hfDouble(CONCAT44(uVar92,uVar91)) + dStack_148 +
                 dStack_278 * hfDouble(CONCAT44(uVar101,uVar100)) +
                 dStack_270 * hfDouble(CONCAT44(uVar103,uVar102)) +
                dStack_268 * hfDouble(CONCAT44(uVar105,uVar104))) * _DAT_184013d18 + dVar95) *
               _DAT_184013ea8;
      if (0.0 <= dVar97) {
        iVar49 = (int)dVar97;
        if (iVar49 < *(int *)(p + 400)) {
          dVar99 = (double)pfVar46[(longlong)iVar49 + 1] - (double)pfVar46[iVar49];
          dVar54 = dVar99 * dStack_370;
          dVar97 = (dVar97 - (double)iVar49) * dVar99 + (double)pfVar46[iVar49];
        }
        else {
          dVar97 = (dVar54 - (double)*(float *)(p + 0x19c)) * dStack_298 +
                   (double)pfVar46[*(int *)(p + 400)];
          dVar54 = dStack_298;
        }
      }
      else {
        dVar97 = dVar99 * dStack_2a0 + (double)*pfVar46;
        dVar54 = dStack_2a0;
      }
      dVar94 = dVar95 - dStack_428;
      dVar99 = dVar94 * dStack_370;
      if (0.0 <= dVar99) {
        iVar49 = (int)dVar99;
        if (iVar49 < *(int *)(p + 400)) {
          dVar95 = (double)pfVar46[(longlong)iVar49 + 1] - (double)pfVar46[iVar49];
          dVar94 = dVar95 * dStack_370;
          dVar95 = (dVar99 - (double)iVar49) * dVar95 + (double)pfVar46[iVar49];
        }
        else {
          dVar95 = (dVar95 - (double)*(float *)(p + 0x19c)) * dStack_298 +
                   (double)pfVar46[*(int *)(p + 400)];
          dVar94 = dStack_298;
        }
      }
      else {
        dVar95 = dVar94 * dStack_2a0 + (double)*pfVar46;
        dVar94 = dStack_2a0;
      }
      pfVar9 = *(float **)(p + 0x1d0);
      dStack_508 = (double)*(float *)(p + 0x1c0);
      dVar56 = (double)*(float *)(p + 0x1bc);
      dVar99 = dVar97 * _DAT_184013d48 - dStack_508;
      dStack_510 = (double)*(float *)(p + 0x1c8);
      dStack_518 = (double)*(float *)(p + 0x1cc);
      dVar98 = dVar99 * dVar56;
      if (0.0 <= dVar98) {
        iVar49 = (int)dVar98;
        if (iVar49 < *(int *)(p + 0x1b8)) {
          dVar97 = (double)pfVar9[(longlong)iVar49 + 1] - (double)pfVar9[iVar49];
          dVar99 = dVar97 * dVar56;
          dVar97 = (dVar98 - (double)iVar49) * dVar97 + (double)pfVar9[iVar49];
        }
        else {
          dVar97 = (dVar97 * _DAT_184013d48 - (double)*(float *)(p + 0x1c4)) * dStack_518 +
                   (double)pfVar9[*(int *)(p + 0x1b8)];
          dVar99 = dStack_518;
        }
      }
      else {
        dVar97 = dVar99 * dStack_510 + (double)*pfVar9;
        dVar99 = dStack_510;
      }
      pfVar10 = *(float **)(p + 0x1f8);
      dStack_520 = (double)*(float *)(p + 0x1e8);
      dVar98 = (double)*(float *)(p + 500);
      dVar57 = (double)*(float *)(p + 0x1e4);
      dVar96 = dVar95 * _DAT_184013d80 - dStack_520;
      dStack_4f0 = (double)*(float *)(p + 0x1f0);
      dVar58 = dVar96 * dVar57;
      if (0.0 <= dVar58) {
        iVar49 = (int)dVar58;
        if (iVar49 < *(int *)(p + 0x1e0)) {
          dVar95 = (double)pfVar10[(longlong)iVar49 + 1] - (double)pfVar10[iVar49];
          dStack_528 = dVar95 * dVar57;
          dVar95 = (dVar58 - (double)iVar49) * dVar95 + (double)pfVar10[iVar49];
        }
        else {
          dVar95 = (dVar95 * _DAT_184013d80 - (double)*(float *)(p + 0x1ec)) * dVar98 +
                   (double)pfVar10[*(int *)(p + 0x1e0)];
          dStack_528 = dVar98;
        }
      }
      else {
        dVar95 = dVar96 * dStack_4f0 + (double)*pfVar10;
        dStack_528 = dStack_4f0;
      }
      adStack_308[0] = dVar97 * _DAT_184013c68 + _DAT_184013998;
      dVar97 = dVar59 * _DAT_184013eb8;
      dStack_528 = dVar94 * _DAT_184013ce0 * dStack_528;
      adStack_308[1] = dVar95 * _DAT_184013ce0 - adStack_308[0];
      dVar94 = dVar97 - dStack_428;
      dVar99 = dVar54 * _DAT_184013c68 * dVar99;
      dVar59 = ((dStack_260 * hfDouble(CONCAT44(uVar92,uVar91)) + dStack_138 +
                 (double)(*reinterpret_cast<double*>(auStack_250)) * hfDouble(CONCAT44(uVar101,uVar100)) +
                 pdVar2[0xe] * hfDouble(CONCAT44(uVar103,uVar102)) +
                pdVar2[0xf] * hfDouble(CONCAT44(uVar105,uVar104))) * _DAT_184013d18 + dVar59) *
               _DAT_184013ea8;
      dVar54 = dStack_528 * _DAT_184013d18;
      dStack_528 = dStack_528 - dVar99;
      dVar95 = dVar94 * dStack_370;
      if (0.0 <= dVar95) {
        iVar49 = (int)dVar95;
        if (iVar49 < *(int *)(p + 400)) {
          dVar97 = (double)pfVar46[(longlong)iVar49 + 1] - (double)pfVar46[iVar49];
          dVar94 = dVar97 * dStack_370;
          dVar95 = (dVar95 - (double)iVar49) * dVar97 + (double)pfVar46[iVar49];
        }
        else {
          dVar95 = (dVar97 - (double)*(float *)(p + 0x19c)) * dStack_298 +
                   (double)pfVar46[*(int *)(p + 400)];
          dVar94 = dStack_298;
        }
      }
      else {
        dVar95 = dVar94 * dStack_2a0 + (double)*pfVar46;
        dVar94 = dStack_2a0;
      }
      dVar96 = dVar59 - dStack_428;
      dVar97 = dVar96 * dStack_370;
      if (0.0 <= dVar97) {
        iVar49 = (int)dVar97;
        if (iVar49 < *(int *)(p + 400)) {
          dVar59 = (double)pfVar46[(longlong)iVar49 + 1] - (double)pfVar46[iVar49];
          dVar96 = dVar59 * dStack_370;
          dVar97 = (dVar97 - (double)iVar49) * dVar59 + (double)pfVar46[iVar49];
        }
        else {
          dVar97 = (dVar59 - (double)*(float *)(p + 0x19c)) * dStack_298 +
                   (double)pfVar46[*(int *)(p + 400)];
          dVar96 = dStack_298;
        }
      }
      else {
        dVar97 = dVar96 * dStack_2a0 + (double)*pfVar46;
        dVar96 = dStack_2a0;
      }
      dVar58 = dVar95 * _DAT_184013d48 - dStack_508;
      dVar59 = dVar56 * dVar58;
      if (0.0 <= dVar59) {
        iVar49 = (int)dVar59;
        if (iVar49 < *(int *)(p + 0x1b8)) {
          dVar95 = (double)pfVar9[(longlong)iVar49 + 1] - (double)pfVar9[iVar49];
          dVar56 = dVar56 * dVar95;
          dVar95 = (dVar59 - (double)iVar49) * dVar95 + (double)pfVar9[iVar49];
        }
        else {
          dVar95 = (dVar95 * _DAT_184013d48 - (double)*(float *)(p + 0x1c4)) * dStack_518 +
                   (double)pfVar9[*(int *)(p + 0x1b8)];
          dVar56 = dStack_518;
        }
      }
      else {
        dVar95 = dStack_510 * dVar58 + (double)*pfVar9;
        dVar56 = dStack_510;
      }
      dVar58 = dVar97 * _DAT_184013d80 - dStack_520;
      dVar59 = dVar57 * dVar58;
      if (0.0 <= dVar59) {
        iVar49 = (int)dVar59;
        if (iVar49 < *(int *)(p + 0x1e0)) {
          dVar97 = (double)pfVar10[(longlong)iVar49 + 1] - (double)pfVar10[iVar49];
          dVar98 = dVar57 * dVar97;
          dVar97 = (dVar59 - (double)iVar49) * dVar97 + (double)pfVar10[iVar49];
        }
        else {
          dVar97 = (dVar97 * _DAT_184013d80 - (double)*(float *)(p + 0x1ec)) * dVar98 +
                   (double)pfVar10[*(int *)(p + 0x1e0)];
        }
      }
      else {
        dVar97 = dStack_4f0 * dVar58 + (double)*pfVar10;
        dVar98 = dStack_4f0;
      }
      lVar44 = 0;
      adStack_308[2] = dVar95 * _DAT_184013c68 + _DAT_184013998;
      dVar98 = dVar96 * _DAT_184013ce0 * dVar98;
      dVar56 = dVar94 * _DAT_184013c68 * dVar56;
      dVar95 = dVar98 * _DAT_184013d18;
      dVar98 = dVar98 - dVar56;
      adStack_308[3] = dVar97 * _DAT_184013ce0 - adStack_308[2];
      do {
        dVar97 = *(double *)((longlong)adStack_308 + lVar44 + 8) -
                 *(double *)((longlong)adStack_458 + lVar44 + 8);
        {const double packHi=dVar97,packLo=*(double *)((longlong)adStack_308 + lVar44) -
             *(double *)((longlong)adStack_458 + lVar44);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])((longlong)adStack_328 + lVar44 + -0x20)));packDst[0]=packLo;packDst[1]=packHi;}
        lVar44 = lVar44 + 0x10;
      } while (lVar44 < 0x20);
      dStack_4f8 = *pdVar2 * dStack_528 + pdVar2[4] * dVar54;
      dStack_490 = (dVar56 * pdVar2[10] + dVar17 * 0.0) - _DAT_183650d00;
      dStack_4c0 = (*pdVar2 * dVar99 + dStack_2d8) - _DAT_183650d00;
      dStack_4d0 = pdVar2[1] * dVar99 + dStack_2a8;
      dStack_460 = (pdVar2[1] * dStack_528 + pdVar2[5] * dVar54) - _DAT_183650d00;
      dStack_4b0 = pdVar2[2] * dVar99 + dStack_240;
      dStack_488 = pdVar2[3] * dVar99 + dStack_238;
      dStack_4b8 = pdVar2[2] * dStack_528 + pdVar2[6] * dVar54;
      dStack_4c8 = dVar56 * pdVar2[9] + dStack_228;
      dStack_4e8 = dVar54 * pdVar2[7] + pdVar2[3] * dStack_528;
      dStack_540 = dVar56 * pdVar2[8] + dStack_230;
      dStack_530 = dVar56 * pdVar2[0xb] + dStack_2e0;
      dStack_558 = dVar98 * pdVar2[8] + dVar95 * pdVar2[0xc];
      dStack_550 = dVar98 * pdVar2[9] + dVar95 * pdVar2[0xd];
      dStack_538 = dVar98 * pdVar2[10] + dVar95 * pdVar2[0xe];
      dStack_548 = (dVar98 * pdVar2[0xb] + dVar95 * pdVar2[0xf]) - _DAT_183650d00;
      iVar48 = iVar48 + 1;
      dStack_4d8 = dStack_348;
      dStack_478 = dStack_340;
      dStack_470 = dStack_338;
      dStack_468 = dStack_330;
      dStack_4e0 = dStack_348 * dStack_348 + dStack_340 * dStack_340 + dStack_338 * dStack_338 +
                   dStack_330 * dStack_330;
      if (dStack_4e0 < dStack_368) {
        uVar91 = SUB84(dStack_420,0);
        uVar92 = (uint)(hfBits64(dStack_420) >> 0x20);
        uVar100 = SUB84(dStack_418,0);
        uVar101 = (uint)(hfBits64(dStack_418) >> 0x20);
        uVar102 = SUB84(dStack_438,0);
        uVar103 = (uint)(hfBits64(dStack_438) >> 0x20);
        uVar104 = SUB84(dStack_430,0);
        uVar105 = (uint)(hfBits64(dStack_430) >> 0x20);
        adStack_458[0] = dStack_420;
        adStack_458[1] = dStack_418;
        dStack_448 = dStack_438;
        dStack_440 = dStack_430;
        break;
      }

#include "tube_driver_solve4.inc"
      pdVar3 = (double *)**(uint64_t **)(p + 0x168);
      dStack_508 = (double)*(float *)(p + 0x1c0);
      dStack_510 = (double)*(float *)(p + 0x1bc);
      dStack_518 = (double)*(float *)(p + 0x1c8);
      dStack_520 = (double)*(float *)(p + 0x1cc);
      dStack_528 = (double)*(float *)(p + 0x1e8);
      dStack_498 = (double)*(float *)(p + 0x1e4);
      dStack_4a0 = (double)*(float *)(p + 0x1f0);
      dStack_4a8 = (double)*(float *)(p + 500);
      dVar95 = _DAT_183650d00;
      do {
        lVar44 = 0;
        do {
          dVar97 = *(double *)((longlong)adStack_1f0 + lVar44 + 8) * dVar95 +
                   *(double *)((longlong)adStack_458 + lVar44 + 8);
          {const double packHi=dVar97,packLo=*(double *)((longlong)adStack_1f0 + lVar44) * dVar95 +
               *(double *)((longlong)adStack_458 + lVar44);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])((longlong)adStack_328 + lVar44)));packDst[0]=packLo;packDst[1]=packHi;}
          lVar44 = lVar44 + 0x10;
        } while (lVar44 < 0x20);
        dVar54 = hfDouble(CONCAT44(uStack_314,uStack_318));
        pfVar46 = *(float **)(p + 0x1a8);
        dVar94 = hfDouble(CONCAT44(uStack_30c,uStack_310));
        dVar97 = *pdVar3 * adStack_328[0] + dStack_150 + pdVar3[1] * adStack_328[1] +
                 dVar54 * pdVar3[2] + pdVar3[3] * dVar94;
        dVar98 = dVar97 * _DAT_184013eb8;
        dVar59 = pdVar3[8] * adStack_328[0] + dStack_140 + adStack_328[1] * pdVar3[9] +
                 dVar54 * pdVar3[10] + dVar94 * pdVar3[0xb];
        dVar56 = dVar98 - dStack_428;
        dVar99 = dStack_370 * dVar56;
        dVar97 = ((adStack_328[0] * pdVar3[4] + dStack_148 + adStack_328[1] * pdVar3[5] +
                   dVar54 * pdVar3[6] + dVar94 * pdVar3[7]) * _DAT_184013d18 + dVar97) *
                 _DAT_184013ea8;
        if (0.0 <= dVar99) {
          iVar49 = (int)dVar99;
          if (iVar49 < *(int *)(p + 400)) {
            dVar99 = ((double)pfVar46[(longlong)iVar49 + 1] - (double)pfVar46[iVar49]) *
                     (dVar99 - (double)iVar49) + (double)pfVar46[iVar49];
          }
          else {
            dVar99 = (dVar98 - (double)*(float *)(p + 0x19c)) * dStack_298 +
                     (double)pfVar46[*(int *)(p + 400)];
          }
        }
        else {
          dVar99 = dStack_2a0 * dVar56 + (double)*pfVar46;
        }
        dVar98 = dVar97 - dStack_428;
        dVar56 = dStack_370 * dVar98;
        if (0.0 <= dVar56) {
          iVar49 = (int)dVar56;
          if (iVar49 < *(int *)(p + 400)) {
            dVar97 = ((double)pfVar46[(longlong)iVar49 + 1] - (double)pfVar46[iVar49]) *
                     (dVar56 - (double)iVar49) + (double)pfVar46[iVar49];
          }
          else {
            dVar97 = (dVar97 - (double)*(float *)(p + 0x19c)) * dStack_298 +
                     (double)pfVar46[*(int *)(p + 400)];
          }
        }
        else {
          dVar97 = dStack_2a0 * dVar98 + (double)*pfVar46;
        }
        pfVar9 = *(float **)(p + 0x1d0);
        dVar98 = dVar99 * _DAT_184013d48 - dStack_508;
        dVar56 = dStack_510 * dVar98;
        if (0.0 <= dVar56) {
          iVar49 = (int)dVar56;
          if (iVar49 < *(int *)(p + 0x1b8)) {
            dVar99 = ((double)pfVar9[(longlong)iVar49 + 1] - (double)pfVar9[iVar49]) *
                     (dVar56 - (double)iVar49) + (double)pfVar9[iVar49];
          }
          else {
            dVar99 = (dVar99 * _DAT_184013d48 - (double)*(float *)(p + 0x1c4)) * dStack_520 +
                     (double)pfVar9[*(int *)(p + 0x1b8)];
          }
        }
        else {
          dVar99 = dStack_518 * dVar98 + (double)*pfVar9;
        }
        dVar98 = dVar97 * _DAT_184013d80 - dStack_528;
        pfVar10 = *(float **)(p + 0x1f8);
        dVar56 = dStack_498 * dVar98;
        if (0.0 <= dVar56) {
          iVar49 = (int)dVar56;
          if (iVar49 < *(int *)(p + 0x1e0)) {
            dVar97 = ((double)pfVar10[(longlong)iVar49 + 1] - (double)pfVar10[iVar49]) *
                     (dVar56 - (double)iVar49) + (double)pfVar10[iVar49];
          }
          else {
            dVar97 = (dVar97 * _DAT_184013d80 - (double)*(float *)(p + 0x1ec)) * dStack_4a8 +
                     (double)pfVar10[*(int *)(p + 0x1e0)];
          }
        }
        else {
          dVar97 = dStack_4a0 * dVar98 + (double)*pfVar10;
        }
        dVar56 = dVar59 * _DAT_184013eb8;
        adStack_308[0] = dVar99 * _DAT_184013c68 + _DAT_184013998;
        dVar99 = ((adStack_328[0] * pdVar3[0xc] + dStack_138 + adStack_328[1] * pdVar3[0xd] +
                   dVar54 * pdVar3[0xe] + dVar94 * pdVar3[0xf]) * _DAT_184013d18 + dVar59) *
                 _DAT_184013ea8;
        adStack_308[1] = dVar97 * _DAT_184013ce0 - adStack_308[0];
        dVar59 = dVar56 - dStack_428;
        dVar97 = dStack_370 * dVar59;
        if (0.0 <= dVar97) {
          iVar49 = (int)dVar97;
          if (iVar49 < *(int *)(p + 400)) {
            dVar97 = ((double)pfVar46[(longlong)iVar49 + 1] - (double)pfVar46[iVar49]) *
                     (dVar97 - (double)iVar49) + (double)pfVar46[iVar49];
          }
          else {
            dVar97 = (dVar56 - (double)*(float *)(p + 0x19c)) * dStack_298 +
                     (double)pfVar46[*(int *)(p + 400)];
          }
        }
        else {
          dVar97 = dStack_2a0 * dVar59 + (double)*pfVar46;
        }
        dVar56 = dVar99 - dStack_428;
        dVar59 = dVar56 * (double)*(float *)(p + 0x194);
        if (0.0 <= dVar59) {
          iVar49 = (int)dVar59;
          if (iVar49 < *(int *)(p + 400)) {
            dVar99 = ((double)pfVar46[(longlong)iVar49 + 1] - (double)pfVar46[iVar49]) *
                     (dVar59 - (double)iVar49) + (double)pfVar46[iVar49];
          }
          else {
            dVar99 = (dVar99 - (double)*(float *)(p + 0x19c)) * (double)*(float *)(p + 0x1a4) +
                     (double)pfVar46[*(int *)(p + 400)];
          }
        }
        else {
          dVar99 = dVar56 * (double)*(float *)(p + 0x1a0) + (double)*pfVar46;
        }
        dVar59 = dVar97 * _DAT_184013d48 - dStack_508;
        dVar56 = dVar59 * dStack_510;
        if (0.0 <= dVar56) {
          iVar49 = (int)dVar56;
          if (iVar49 < *(int *)(p + 0x1b8)) {
            dVar97 = ((double)pfVar9[(longlong)iVar49 + 1] - (double)pfVar9[iVar49]) *
                     (dVar56 - (double)iVar49) + (double)pfVar9[iVar49];
          }
          else {
            dVar97 = (dVar97 * _DAT_184013d48 - (double)*(float *)(p + 0x1c4)) * dStack_520 +
                     (double)pfVar9[*(int *)(p + 0x1b8)];
          }
        }
        else {
          dVar97 = dVar59 * dStack_518 + (double)*pfVar9;
        }
        dVar59 = dVar99 * _DAT_184013d80 - dStack_528;
        dVar56 = dVar59 * dStack_498;
        if (0.0 <= dVar56) {
          iVar49 = (int)dVar56;
          if (iVar49 < *(int *)(p + 0x1e0)) {
            dVar99 = ((double)pfVar10[(longlong)iVar49 + 1] - (double)pfVar10[iVar49]) *
                     (dVar56 - (double)iVar49) + (double)pfVar10[iVar49];
          }
          else {
            dVar99 = (dVar99 * _DAT_184013d80 - (double)*(float *)(p + 0x1ec)) * dStack_4a8 +
                     (double)pfVar10[*(int *)(p + 0x1e0)];
          }
        }
        else {
          dVar99 = dVar59 * dStack_4a0 + (double)*pfVar10;
        }
        lVar44 = 0;
        adStack_308[2] = dVar97 * _DAT_184013c68 + _DAT_184013998;
        adStack_308[3] = dVar99 * _DAT_184013ce0 - adStack_308[2];
        do {
          dVar97 = *(double *)((longlong)adStack_308 + lVar44 + 8) -
                   *(double *)((longlong)adStack_328 + lVar44 + 8);
          {const double packHi=dVar97,packLo=*(double *)((longlong)adStack_308 + lVar44) -
               *(double *)((longlong)adStack_328 + lVar44);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])((longlong)adStack_328 + lVar44 + -0x20)));packDst[0]=packLo;packDst[1]=packHi;}
          lVar44 = lVar44 + 0x10;
        } while (lVar44 < 0x20);
        dVar97 = dStack_348 * dStack_348 + dStack_340 * dStack_340 + dStack_338 * dStack_338 +
                 dStack_330 * dStack_330;
        uVar100 = SUB84(adStack_328[1],0);
        uVar101 = (uint)(hfBits64(adStack_328[1]) >> 0x20);
        uVar91 = SUB84(adStack_328[0],0);
        uVar92 = (uint)(hfBits64(adStack_328[0]) >> 0x20);
        if ((dVar97 < dStack_368) ||
           (dVar97 * _DAT_183650cf8 <= dVar95 * _DAT_183658c28 * dStack_408 + dStack_4e0)) {
          adStack_458[0]=adStack_328[0];adStack_458[1]=adStack_328[1];dStack_448 = hfDouble(CONCAT44(uStack_314,uStack_318));
          dStack_440 = hfDouble(CONCAT44(uStack_30c,uStack_310));
          dVar95 = (adStack_328[1] * adStack_328[1] + adStack_328[0] * adStack_328[0] +
                    dVar54 * dVar54 + dVar94 * dVar94) * dStack_290;
          if (dVar95 <= dStack_288) {
            dVar95 = dStack_288;
          }
          if ((dVar97 < dStack_368) ||
             ((adStack_328[1] - dStack_418) * (adStack_328[1] - dStack_418) +
              (adStack_328[0] - dStack_420) * (adStack_328[0] - dStack_420) +
              (dVar54 - dStack_438) * (dVar54 - dStack_438) +
              (dVar94 - dStack_430) * (dVar94 - dStack_430) < dVar95)) goto LAB_1827e4df4;
          goto LAB_1827e4d6f;
        }
        dVar95 = dVar95 * _DAT_183650cf8;
      } while (_DAT_183658c28 <= dVar95);
      adStack_458[0]=adStack_328[0];adStack_458[1]=adStack_328[1];dStack_448 = hfDouble(CONCAT44(uStack_314,uStack_318));
      dStack_440 = hfDouble(CONCAT44(uStack_30c,uStack_310));
LAB_1827e4d6f:
      if (iVar1 <= iVar48) goto LAB_1827e4df4;
      uVar104 = SUB84(dStack_440,0);
      uVar105 = (uint)(hfBits64(dStack_440) >> 0x20);
      uVar102 = SUB84(dStack_448,0);
      uVar103 = (uint)(hfBits64(dStack_448) >> 0x20);
      dStack_430 = dStack_440;
      dStack_438 = dStack_448;
      dStack_418 = adStack_458[1];
      dStack_420 = adStack_458[0];
    } while( true );
  }
  goto LAB_1827e4e3a;
LAB_1827e4df4:
  uVar104 = SUB84(dStack_440,0);
  uVar105 = (uint)(hfBits64(dStack_440) >> 0x20);
  uVar102 = SUB84(dStack_448,0);
  uVar103 = (uint)(hfBits64(dStack_448) >> 0x20);
LAB_1827e4e3a:
  *(ulonglong *)**(uint64_t **)(p + 0x178) = CONCAT44(uVar92,uVar91);
  *(ulonglong *)(**(longlong **)(p + 0x178) + 8) = CONCAT44(uVar101,uVar100);
  *(ulonglong *)(**(longlong **)(p + 0x178) + 0x10) = CONCAT44(uVar103,uVar102);
  *(ulonglong *)(**(longlong **)(p + 0x178) + 0x18) = CONCAT44(uVar105,uVar104);
  pdVar2 = *(double **)(p + 0x100);
  pauVar11 = *(uint8_t (**) [16])(p + 0xe8);
  dVar17 = *pdVar2;
  dVar95 = pdVar2[1];
  dVar97 = pdVar2[2];
  dVar99 = pdVar2[3];
  uVar100 = SUB84(dVar99,0);
  uVar101 = (uint)(hfBits64(dVar99) >> 0x20);
  pdVar2 = *(double **)(p + 200);
  uVar91 = SUB84(dVar17,0);
  uVar92 = (uint)(hfBits64(dVar17) >> 0x20);
  (*reinterpret_cast<uint32_t*>(auVar82+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar82)) = dVar17;
  (*reinterpret_cast<uint32_t*>(auVar82+12)) = uVar92;
  (*reinterpret_cast<uint32_t*>(auVar83+8)) = uVar100;
  (*reinterpret_cast<double*>(auVar83)) = dVar99;
  (*reinterpret_cast<uint32_t*>(auVar83+12)) = uVar101;
  (*reinterpret_cast<uint32_t*>(auVar84+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar84)) = dVar17;
  (*reinterpret_cast<uint32_t*>(auVar84+12)) = uVar92;
  dVar23 = dVar95 * pdVar2[10] + dVar17 * *pdVar2 + dVar97 * pdVar2[0x14] + dVar99 * pdVar2[0x1e] +
           dVar23;
  dVar94 = dVar95 * pdVar2[0xb] + (*reinterpret_cast<double*>(auVar82+8)) * pdVar2[1] + dVar97 * pdVar2[0x15] +
           (*reinterpret_cast<double*>(auVar83+8)) * pdVar2[0x1f] + (double)(*reinterpret_cast<double*>(auStack_180+8));
  {const double packHi=dVar94,packLo=dVar23;auto*packDst=reinterpret_cast<double*>(&(*pauVar11));packDst[0]=packLo;packDst[1]=packHi;}
  (*reinterpret_cast<uint32_t*>(auVar85+8)) = uVar100;
  (*reinterpret_cast<double*>(auVar85)) = dVar99;
  (*reinterpret_cast<uint32_t*>(auVar85+12)) = uVar101;
  (*reinterpret_cast<uint32_t*>(auVar86+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar86)) = dVar17;
  (*reinterpret_cast<uint32_t*>(auVar86+12)) = uVar92;
  dVar21 = dVar95 * pdVar2[0xc] + dVar17 * pdVar2[2] + dVar97 * pdVar2[0x16] + dVar99 * pdVar2[0x20]
           + dVar21;
  dVar56 = dVar95 * pdVar2[0xd] + (*reinterpret_cast<double*>(auVar84+8)) * pdVar2[3] + dVar97 * pdVar2[0x17] +
           (*reinterpret_cast<double*>(auVar85+8)) * pdVar2[0x21] + (double)(*reinterpret_cast<double*>(auStack_160+8));
  {const double packHi=dVar56,packLo=dVar21;auto*packDst=reinterpret_cast<double*>(&(pauVar11[1]));packDst[0]=packLo;packDst[1]=packHi;}
  (*reinterpret_cast<uint32_t*>(auVar87+8)) = uVar100;
  (*reinterpret_cast<double*>(auVar87)) = dVar99;
  (*reinterpret_cast<uint32_t*>(auVar87+12)) = uVar101;
  (*reinterpret_cast<uint32_t*>(auVar88+8)) = uVar91;
  (*reinterpret_cast<double*>(auVar88)) = dVar17;
  (*reinterpret_cast<uint32_t*>(auVar88+12)) = uVar92;
  dVar18 = dVar95 * pdVar2[0xe] + dVar17 * pdVar2[4] + dVar97 * pdVar2[0x18] + dVar99 * pdVar2[0x22]
           + dVar18;
  dVar54 = dVar95 * pdVar2[0xf] + (*reinterpret_cast<double*>(auVar86+8)) * pdVar2[5] + dVar97 * pdVar2[0x19] +
           (*reinterpret_cast<double*>(auVar87+8)) * pdVar2[0x23] + (double)(*reinterpret_cast<double*>(auStack_1c0+8));
  {const double packHi=dVar54,packLo=dVar18;auto*packDst=reinterpret_cast<double*>(&(pauVar11[2]));packDst[0]=packLo;packDst[1]=packHi;}
  (*reinterpret_cast<uint32_t*>(auVar89+8)) = uVar100;
  (*reinterpret_cast<double*>(auVar89)) = dVar99;
  (*reinterpret_cast<uint32_t*>(auVar89+12)) = uVar101;
  dVar93 = dVar95 * pdVar2[0x10] + dVar17 * pdVar2[6] + dVar97 * pdVar2[0x1a] +
           dVar99 * pdVar2[0x24] + dVar93;
  dVar59 = dVar95 * pdVar2[0x11] + (*reinterpret_cast<double*>(auVar88+8)) * pdVar2[7] + dVar97 * pdVar2[0x1b] +
           (*reinterpret_cast<double*>(auVar89+8)) * pdVar2[0x25] + (double)(*reinterpret_cast<double*>(auStack_1a0+8));
  {const double packHi=dVar59,packLo=dVar93;auto*packDst=reinterpret_cast<double*>(&(pauVar11[3]));packDst[0]=packLo;packDst[1]=packHi;}
  iVar50 = iVar50 + 1;
  dVar98 = dVar95 * pdVar2[0x12] + dVar17 * pdVar2[8] + dVar97 * pdVar2[0x1c] +
           dVar99 * pdVar2[0x26] + dStack_120;
  dVar95 = dVar95 * pdVar2[0x13] + dVar17 * pdVar2[9] + dVar97 * pdVar2[0x1d] +
           dVar99 * pdVar2[0x27] + 0.0;
  {const double packHi=dVar95,packLo=dVar98;auto*packDst=reinterpret_cast<double*>(&(pauVar11[4]));packDst[0]=packLo;packDst[1]=packHi;}
  pdVar2 = *(double **)(p + 0x108);
  pdVar3 = *(double **)(p + 0x110);
  pdVar4 = *(double **)(p + 0x100);
  pdVar5 = *(double **)(p + 0x118);
  dVar17 = pdVar2[2];
  dVar97 = pdVar2[3];
  dVar99 = pdVar2[4];
  dVar96 = pdVar2[5];
  dVar58 = pdVar2[6];
  dVar57 = pdVar2[7];
  dVar26 = *pdVar2;
  dVar27 = pdVar2[1];
  dVar55 = pdVar2[8];
  dVar28 = pdVar2[9];
  pdVar2 = *(double **)(p + 0xf0);
  dVar29 = *pdVar3;
  dVar30 = pdVar3[1];
  dVar31 = pdVar3[2];
  dVar32 = pdVar3[3];
  dVar33 = *pdVar4;
  dVar34 = pdVar4[1];
  dVar35 = *pdVar5;
  dVar36 = pdVar5[1];
  dVar37 = pdVar4[2];
  dVar38 = pdVar4[3];
  dVar39 = pdVar5[2];
  dVar40 = pdVar5[3];
  *pdVar2 = dVar42;
  pdVar2[1] = (double)(*reinterpret_cast<double*>(auStack_220+8));
  dVar17 = dVar21 * dVar17 + dVar23 * dVar26 + dVar18 * dVar99 + dVar93 * dVar58 + dVar98 * dVar55 +
           dVar42 * dVar29 + dVar41 * dVar31 + dVar33 * dVar35 + dVar37 * dVar39;
  dVar93 = dVar56 * dVar97 + dVar94 * dVar27 + dVar54 * dVar96 + dVar59 * dVar57 + dVar95 * dVar28 +
           (double)(*reinterpret_cast<double*>(auStack_220+8)) * dVar30 + dVar32 * 0.0 + dVar34 * dVar36 + dVar38 * dVar40;
  pdVar2[2] = dVar41;
  pdVar2[3] = 0.0;
  (*reinterpret_cast<uint32_t*>(auVar90+8)) = SUB84(dVar93,0);
  (*reinterpret_cast<double*>(auVar90)) = dVar17;
  (*reinterpret_cast<uint32_t*>(auVar90+12)) = (int)(hfBits64(dVar93) >> 0x20);
  pfVar43[lVar51] = (float)((*reinterpret_cast<double*>(auVar90+8)) + dVar17);
  lVar51 = lVar51 + 1;
  if ((int)auStack_560[0] <= iVar50) goto LAB_1827e50b6;
  goto LAB_1827e2431;
}
void TubeDriver_27e2130(longlong p)
{
  SatchOSReset(p + 0x3c);
  SatchOSReset(p + 0x5c);
  SatchBQReset(p + 0x260);
  **(uint64_t **)(p + 0xe8) = 0xc0289a00c882d923;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 8) = 0xc03237d8fb1c1319;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 0x10) = 0xc018dfb2dfe722ab;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 0x18) = 0xc018dfb2dfe720af;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 0x20) = 0x3d1c2e0000000000;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 0x28) = 0x4018dfb2dfe721b9;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 0x30) = 0x403233a84a15b4e7;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 0x38) = 0x4032891dcd4193e1;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 0x40) = 0x3fc0e293b6d4ca1b;
  **(uint64_t **)(p + 0xf0) = 0xc0288f5c20000000;
  *(uint64_t *)(*(longlong *)(p + 0xf0) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xf0) + 0x10) = 0x4029000000000000;
  **(uint64_t **)(p + 0x100) = 0x3ec17005d17395ca;
  *(uint64_t *)(*(longlong *)(p + 0x100) + 8) = 0x3f21ab8478ff55e4;
  *(uint64_t *)(*(longlong *)(p + 0x100) + 0x10) = 0x3ebc55a727c71318;
  *(uint64_t *)(*(longlong *)(p + 0x100) + 0x18) = 0x3f20c8e0b2480fde;
  return;
}
void TubeDriver_27e5590(longlong p){
#include "tube_driver_poly.inc"
const float rate=*hp<float>(p+4)*(*hp<uint8_t>(p+12)?4.f:1.f);TubeDriver_27e9940(ha(p+0x90),rate);}
void TubeDriver_27e5250(longlong p,float value)
{
  uint8_t (*pauVar1) [16];
  ulonglong *puVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  double *pdVar5;
  ulonglong uVar6;
  uint64_t *puVar7;
  longlong lVar8;
  double *pdVar9;
  uint64_t *puVar10;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double *pdVar38;
  double *pdVar39;
  uint64_t uVar40;
  double *pdVar41;
  longlong lVar42;
  longlong lVar43;
  longlong lVar44;
  uint8_t (*pauVar45) [16];
  longlong lVar46;
  longlong lVar47;
  longlong lVar48;
  float fVar49;
  fVar49 = _DAT_18365dae4;
  if ((_DAT_18365dae4 < value) && (fVar49 = _DAT_183f06600, value <= _DAT_183f06600)) {
    fVar49 = value;
  }
  fVar49 = reyfx_powf(fVar49,_DAT_183dd7c20);
  *(float *)(p + 0x14) = fVar49;
  puVar2 = (ulonglong *)(p + 0x200);
  *(uint64_t *)*puVar2 = 0xc040b7876301c2e2;
  *(uint64_t *)(*puVar2 + 8) = 0xbf35e565777e458a;
  dVar18 = (double)fVar49 * _DAT_184014078;
  *(uint64_t *)(*puVar2 + 0x10) = 0;
  dVar18 = dVar18 - _DAT_183650d00;
  *(uint64_t *)(*puVar2 + 0x18) = 0xc040b77c6e672430;
  dVar18 = dVar18 * _DAT_184013f78;
  *(uint64_t *)(*puVar2 + 0x20) = 0xc1575dce10f675d8;
  *(double *)(*puVar2 + 0x28) = dVar18 / (double)fVar49;
  *(uint64_t *)(*puVar2 + 0x30) = 0;
  *(uint64_t *)(*puVar2 + 0x38) = 0xc1575dbec0c428d4;
  *(uint64_t *)(*puVar2 + 0x40) = 0;
  *(uint64_t *)(*puVar2 + 0x48) = 0;
  *(uint64_t *)(*puVar2 + 0x50) = 0xc0a7ac9b26c9b26d;
  *(uint64_t *)(*puVar2 + 0x58) = 0x40a7ac9b26c9b26d;
  *(uint64_t *)(*puVar2 + 0x60) = 0;
  *(uint64_t *)(*puVar2 + 0x68) = 0;
  *(uint64_t *)(*puVar2 + 0x70) = 0x41403b95c9882b93;
  *(uint64_t *)(*puVar2 + 0x78) = 0xc140652415c9882c;
  **(uint64_t **)(p + 0x208) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x208) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x208) + 0x10) = 0xc0a7ac9b26c9b26d;
  *(uint64_t *)(*(longlong *)(p + 0x208) + 0x18) = 0x41403b95c9882b93;
  **(uint64_t **)(p + 0x210) = 0x3e3f91d0c73b4ba9;
  *(uint64_t *)(*(longlong *)(p + 0x210) + 8) = 0x3fefffeb07583495;
  *(uint64_t *)(*(longlong *)(p + 0x210) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x210) + 0x18) = 0x3e3f91bc16c9345f;
  **(uint64_t **)(p + 0x218) = 0;
  fVar49 = *(float *)(p + 4);
  if (*(char *)(p + 0xc) != '\0') {
    fVar49 = fVar49 * _DAT_18365dc28;
  }
  uVar3 = *(ulonglong *)(p + 0x240);
  lVar43 = 0;
  uVar4 = *puVar2;
  dVar18 = _DAT_183650d00 / ((double)fVar49 + (double)fVar49);
  lVar48 = 2;
    lVar42 = uVar4 - uVar3;
    lVar44 = 4;
    pdVar41 = (double *)(uVar3 + 8);
    do {
      pdVar5 = pdVar41 + 4;
      pdVar41[-1] = dVar18 * *(double *)(lVar42 + -0x28 + (longlong)pdVar5);
      *pdVar41 = dVar18 * *(double *)(lVar42 + -0x20 + (longlong)pdVar5);
      pdVar41[1] = dVar18 * *(double *)(lVar42 + -0x18 + (longlong)pdVar5);
      pdVar41[2] = dVar18 * *(double *)(lVar42 + -0x10 + (longlong)pdVar5);
      lVar44 = lVar44 + -1;
      pdVar41 = pdVar5;
    } while (lVar44 != 0);
  pdVar41 = *(double **)(p + 0x208);
  pdVar5 = *(double **)(p + 0x248);
  *pdVar5 = dVar18 * *pdVar41;
  pdVar5[1] = dVar18 * pdVar41[1];
  pdVar5[2] = dVar18 * pdVar41[2];
  pdVar5[3] = dVar18 * pdVar41[3];
  uVar3 = *(ulonglong *)(p + 0x238);
  uVar4 = *(ulonglong *)(p + 0x240);
  uVar6 = *(ulonglong *)(p + 0x230);
    pdVar41 = (double *)(uVar4 + 8);
    lVar42 = uVar6 - uVar4;
    lVar44 = uVar3 - uVar4;
    lVar46 = 4;
    do {
      *(double *)((longlong)pdVar41 + lVar44 + -8) =
           *(double *)((longlong)pdVar41 + lVar42 + -8) - pdVar41[-1];
      *(double *)((longlong)pdVar41 + lVar44) = *(double *)((longlong)pdVar41 + lVar42) - *pdVar41;
      *(double *)(lVar44 + 8 + (longlong)pdVar41) =
           *(double *)(lVar42 + 8 + (longlong)pdVar41) - pdVar41[1];
      *(double *)((longlong)pdVar41 + lVar44 + 0x10) =
           *(double *)((longlong)pdVar41 + lVar42 + 0x10) - pdVar41[2];
      pdVar41 = pdVar41 + 4;
      lVar46 = lVar46 + -1;
    } while (lVar46 != 0);
  SatchOver_27d8aa0(ha(p + 0x238));
  puVar7 = *(uint64_t **)(p + 0x250);
  lVar47 = 4;
  lVar44 = 0;
  lVar42 = 0;
  lVar46 = 4;
  *puVar7 = 0;
  puVar7[1] = 0;
  puVar7[2] = 0;
  puVar7[3] = 0;
  pauVar45 = *(uint8_t (**) [16])(p + 0x250);
  do {
    lVar8 = *(longlong *)(p + 0x238);
    dVar18 = *(double *)(*(longlong *)(p + 0x210) + lVar44);
    lVar44 = lVar44 + 8;
    pdVar41 = (double *)(lVar42 + lVar8);
    dVar19 = dVar18 * pdVar41[1] + *(double *)(*pauVar45 + 8);
    {const double packHi=dVar19,packLo=dVar18 * *pdVar41 + *(double *)*pauVar45;auto*packDst=reinterpret_cast<double*>(&(*pauVar45));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar41 = (double *)(lVar42 + 0x10 + lVar8);
    lVar42 = lVar42 + 0x20;
    dVar19 = pdVar41[1] * dVar18 + *(double *)(pauVar45[1] + 8);
    {const double packHi=dVar19,packLo=*pdVar41 * dVar18 + *(double *)pauVar45[1];auto*packDst=reinterpret_cast<double*>(&(pauVar45[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar46 = lVar46 + -1;
  } while (lVar46 != 0);
  uVar3 = *(ulonglong *)(p + 0x240);
  uVar4 = *(ulonglong *)(p + 0x230);
    lVar42 = uVar4 - uVar3;
    pdVar41 = (double *)(uVar3 + 8);
    lVar44 = 4;
    do {
      pdVar41[-1] = *(double *)(lVar42 + -8 + (longlong)pdVar41) + pdVar41[-1];
      *pdVar41 = *(double *)(lVar42 + (longlong)pdVar41) + *pdVar41;
      pdVar41[1] = *(double *)(lVar42 + 8 + (longlong)pdVar41) + pdVar41[1];
      pdVar41[2] = *(double *)(lVar42 + 0x10 + (longlong)pdVar41) + pdVar41[2];
      pdVar41 = pdVar41 + 4;
      lVar44 = lVar44 + -1;
    } while (lVar44 != 0);
  puVar7 = (uint64_t *)*puVar2;
  lVar42 = 0;
  *puVar7 = 0;
  puVar7[1] = 0;
  puVar7[2] = 0;
  puVar7[3] = 0;
  puVar7[4] = 0;
  puVar7[5] = 0;
  puVar7[6] = 0;
  puVar7[7] = 0;
  puVar7[8] = 0;
  puVar7[9] = 0;
  puVar7[10] = 0;
  puVar7[0xb] = 0;
  puVar7[0xc] = 0;
  puVar7[0xd] = 0;
  puVar7[0xe] = 0;
  puVar7[0xf] = 0;
  do {
    lVar44 = 0;
    pauVar45 = (uint8_t (*) [16])(*puVar2 + lVar42);
    lVar46 = 4;
    do {
      lVar8 = *(longlong *)(p + 0x238);
      dVar18 = *(double *)(lVar42 + *(longlong *)(p + 0x240));
      lVar42 = lVar42 + 8;
      pdVar41 = (double *)(lVar44 + lVar8);
      dVar19 = dVar18 * pdVar41[1] + *(double *)(*pauVar45 + 8);
      {const double packHi=dVar19,packLo=dVar18 * *pdVar41 + *(double *)*pauVar45;auto*packDst=reinterpret_cast<double*>(&(*pauVar45));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar41 = (double *)(lVar44 + 0x10 + lVar8);
      lVar44 = lVar44 + 0x20;
      dVar19 = dVar18 * pdVar41[1] + *(double *)(pauVar45[1] + 8);
      {const double packHi=dVar19,packLo=dVar18 * *pdVar41 + *(double *)pauVar45[1];auto*packDst=reinterpret_cast<double*>(&(pauVar45[1]));packDst[0]=packLo;packDst[1]=packHi;}
      dVar19 = _UNK_183fc4ad8;
      dVar18 = _DAT_183fc4ad0;
      lVar46 = lVar46 + -1;
    } while (lVar46 != 0);
  } while (lVar42 < 0x80);
  pauVar45 = (uint8_t (*) [16])(*(longlong *)(p + 0x238) + 0x20);
  do {
    dVar20 = *(double *)(pauVar45[-2] + 8) * dVar19;
    {const double packHi=dVar20,packLo=*(double *)pauVar45[-2] * dVar18;auto*packDst=reinterpret_cast<double*>(&(pauVar45[-2]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar20 = dVar19 * *(double *)(pauVar45[-1] + 8);
    {const double packHi=dVar20,packLo=dVar18 * *(double *)pauVar45[-1];auto*packDst=reinterpret_cast<double*>(&(pauVar45[-1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar20 = *(double *)(*pauVar45 + 8) * dVar19;
    {const double packHi=dVar20,packLo=*(double *)*pauVar45 * dVar18;auto*packDst=reinterpret_cast<double*>(&(*pauVar45));packDst[0]=packLo;packDst[1]=packHi;}
    dVar20 = *(double *)(pauVar45[1] + 8) * dVar19;
    {const double packHi=dVar20,packLo=*(double *)pauVar45[1] * dVar18;auto*packDst=reinterpret_cast<double*>(&(pauVar45[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar48 = lVar48 + -1;
    pauVar45 = pauVar45 + 4;
  } while (lVar48 != 0);
  pdVar41 = *(double **)(p + 0x238);
  do {
    pdVar9 = *(double **)(p + 0x248);
    dVar18 = *pdVar41;
    pdVar38 = pdVar41 + 1;
    pdVar5 = pdVar41 + 2;
    pdVar39 = pdVar41 + 3;
    pdVar41 = pdVar41 + 4;
    *(double *)(lVar43 + *(longlong *)(p + 0x208)) =
         *pdVar38 * pdVar9[1] + *pdVar39 * pdVar9[3] + dVar18 * *pdVar9 + *pdVar5 * pdVar9[2];
    lVar43 = lVar43 + 8;
    lVar47 = lVar47 + -1;
  } while (lVar47 != 0);
  puVar7 = *(uint64_t **)(p + 0x250);
  puVar10 = *(uint64_t **)(p + 0x210);
  uVar40 = puVar7[1];
  *puVar10 = *puVar7;
  puVar10[1] = uVar40;
  uVar40 = puVar7[3];
  puVar10[2] = puVar7[2];
  puVar10[3] = uVar40;
  pdVar41 = *(double **)(p + 0x250);
  pdVar5 = *(double **)(p + 0x248);
  **(double **)(p + 600) =
       pdVar41[1] * pdVar5[1] + pdVar41[3] * pdVar5[3] + *pdVar41 * *pdVar5 + pdVar41[2] * pdVar5[2]
  ;
  pdVar41 = *(double **)(p + 0x218);
  pdVar5 = *(double **)(p + 600);
  *pdVar41 = *pdVar41 + *pdVar5;
  pdVar41[1] = pdVar5[1] + pdVar41[1];
  return;
}
void TubeDriver_2b97e50(longlong p,float*input,float*output,uint n){auto*A=*hp<double*>(p);auto*B=*hp<double*>(p+8);auto*C=*hp<double*>(p+16);const double D=**hp<double*>(p+24);auto*S=*hp<double*>(p+32);for(unsigned i=0;i<n;++i){const double x=input[i],s0=S[0],s1=S[1],s2=S[2],s3=S[3];S[0]=(x*B[0]+(s2*A[2]+s0*A[0]))+(s3*A[3]+s1*A[1]);S[1]=(x*B[1]+(s2*A[6]+s0*A[4]))+(s3*A[7]+s1*A[5]);S[2]=((s2*A[10]+s0*A[8])+x*B[2])+(s3*A[11]+s1*A[9]);S[3]=((s2*A[14]+s0*A[12])+x*B[3])+(s3*A[15]+s1*A[13]);output[i]=float(((s3*C[3]+s1*C[1])+(s2*C[2]+s0*C[0]))+x*D);}}
void TubeDriver_27a9730(longlong *p)
{
alignas(32)std::array<unsigned char,280>nativeStack{};

  uint64_t uVar1;
  uint64_t uVar2;
  longlong lVar3;
  double dVar4;
  uint uVar5;
  longlong lVar6;
  longlong lVar7;
  int iVar8;
  longlong lVar9;
  longlong lVar10;
  uint uVar11;
  longlong lVar12;
  ulonglong uVar13;
  int iVar14;
  int *piVar15;
  uint uVar16;
  uint uVar17;
  double dVar18;
  double dVar19;
auto*aiStack_f8=reinterpret_cast<int*>(nativeStack.data()+0);
auto&uStack_f0=*reinterpret_cast<ulonglong*>(nativeStack.data()+8);
auto&lStack_e8=*reinterpret_cast<longlong*>(nativeStack.data()+16);
auto&lStack_e0=*reinterpret_cast<longlong*>(nativeStack.data()+24);
auto&lStack_d0=*reinterpret_cast<longlong*>(nativeStack.data()+40);
auto*aiStack_c8=reinterpret_cast<int*>(nativeStack.data()+48);
auto*aiStack_a0=reinterpret_cast<int*>(nativeStack.data()+88);
auto*aiStack_80=reinterpret_cast<int*>(nativeStack.data()+120);
auto*aiStack_58=reinterpret_cast<int*>(nativeStack.data()+160);

  uVar2 = _DAT_183650d50;
  dVar4 = _DAT_183650d00;

  lVar9 = 0;
  aiStack_c8[8] = 0;
  lStack_e8 = 0;
  uStack_f0 = 0xffffffffffffffff;
  aiStack_f8[0] = -1;
  aiStack_c8[0] = 0;
  aiStack_c8[1] = 0;
  aiStack_c8[2] = 0;
  aiStack_c8[3] = 0;
  lVar12 = -1;
  aiStack_c8[4] = 0;
  aiStack_c8[5] = 0;
  aiStack_c8[6] = 0;
  aiStack_c8[7] = 0;
  do {
    piVar15 = aiStack_c8;
    dVar19 = 0.0;
    iVar8 = 0;
    lVar10 = 0;
    uVar13 = uStack_f0;
    iVar14 = aiStack_f8[0];
    do {
      if (*piVar15 != 1) {
        uVar11 = 0;
        lVar7 = 0;
        do {
          if (aiStack_c8[lVar7] == 0) {
            uVar1 = *(uint64_t *)(*p + (lVar10 + lVar7) * 8);
            uVar16 = (uint)uVar1 & (uint)uVar2;
            uVar17 = (uint)((ulonglong)uVar1 >> 0x20) & (uint)((ulonglong)uVar2 >> 0x20);
            dVar18 = dVar19;
            if (dVar19 <= hfDouble(CONCAT44(uVar17,uVar16))) {
              dVar18 = hfDouble(CONCAT44(uVar17,uVar16));
            }
            uVar5 = uVar11;
            if (hfDouble(CONCAT44(uVar17,uVar16)) < dVar19) {
              uVar5 = (uint)uVar13;
            }
            uVar13 = (ulonglong)uVar5;
            aiStack_f8[0] = iVar8;
            if (hfDouble(CONCAT44(uVar17,uVar16)) < dVar19) {
              aiStack_f8[0] = iVar14;
            }
            lVar6 = lVar7;
            if (hfDouble(CONCAT44(uVar17,uVar16)) < dVar19) {
              lVar6 = lVar12;
            }
            lVar12 = lVar6;
            dVar19 = dVar18;
            uStack_f0 = uVar13;
            iVar14 = aiStack_f8[0];
          }
          else if (1 < aiStack_c8[lVar7]) goto LAB_1827a9d75;
          uVar11 = uVar11 + 1;
          lVar7 = lVar7 + 1;
        } while ((int)uVar11 < 9);
      }
      iVar8 = iVar8 + 1;
      piVar15 = piVar15 + 1;
      lVar10 = lVar10 + 10;
    } while (iVar8 < 9);
    aiStack_c8[lVar12] = aiStack_c8[lVar12] + 1;
    if (iVar14 != (int)uVar13) {
      lVar7 = (longlong)iVar14;
      lVar10 = *p;
      uVar1 = *(uint64_t *)(lVar10 + lVar7 * 0x50);
      *(uint64_t *)(lVar10 + lVar7 * 0x50) = *(uint64_t *)(lVar10 + lVar12 * 0x50);
      *(uint64_t *)(lVar10 + lVar12 * 0x50) = uVar1;
      lVar10 = *p;
      uVar1 = *(uint64_t *)(lVar10 + 8 + lVar7 * 0x50);
      *(uint64_t *)(lVar10 + 8 + lVar7 * 0x50) = *(uint64_t *)(lVar10 + 8 + lVar12 * 0x50);
      *(uint64_t *)(lVar10 + 8 + lVar12 * 0x50) = uVar1;
      lVar10 = *p;
      uVar1 = *(uint64_t *)(lVar10 + 0x10 + lVar7 * 0x50);
      *(uint64_t *)(lVar10 + 0x10 + lVar7 * 0x50) = *(uint64_t *)(lVar10 + 0x10 + lVar12 * 0x50)
      ;
      *(uint64_t *)(lVar10 + 0x10 + lVar12 * 0x50) = uVar1;
      lVar10 = *p;
      uVar1 = *(uint64_t *)(lVar10 + 0x18 + lVar7 * 0x50);
      *(uint64_t *)(lVar10 + 0x18 + lVar7 * 0x50) = *(uint64_t *)(lVar10 + 0x18 + lVar12 * 0x50)
      ;
      *(uint64_t *)(lVar10 + 0x18 + lVar12 * 0x50) = uVar1;
      lVar10 = *p;
      uVar1 = *(uint64_t *)(lVar10 + 0x20 + lVar7 * 0x50);
      *(uint64_t *)(lVar10 + 0x20 + lVar7 * 0x50) = *(uint64_t *)(lVar10 + 0x20 + lVar12 * 0x50)
      ;
      *(uint64_t *)(lVar10 + 0x20 + lVar12 * 0x50) = uVar1;
      lVar10 = *p;
      uVar1 = *(uint64_t *)(lVar10 + 0x28 + lVar7 * 0x50);
      *(uint64_t *)(lVar10 + 0x28 + lVar7 * 0x50) = *(uint64_t *)(lVar10 + 0x28 + lVar12 * 0x50)
      ;
      *(uint64_t *)(lVar10 + 0x28 + lVar12 * 0x50) = uVar1;
      lVar10 = *p;
      uVar1 = *(uint64_t *)(lVar10 + 0x30 + lVar7 * 0x50);
      *(uint64_t *)(lVar10 + 0x30 + lVar7 * 0x50) = *(uint64_t *)(lVar10 + 0x30 + lVar12 * 0x50)
      ;
      *(uint64_t *)(lVar10 + 0x30 + lVar12 * 0x50) = uVar1;
      lVar10 = *p;
      uVar1 = *(uint64_t *)(lVar10 + 0x38 + lVar7 * 0x50);
      *(uint64_t *)(lVar10 + 0x38 + lVar7 * 0x50) = *(uint64_t *)(lVar10 + 0x38 + lVar12 * 0x50)
      ;
      *(uint64_t *)(lVar10 + 0x38 + lVar12 * 0x50) = uVar1;
      lVar10 = *p;
      uVar1 = *(uint64_t *)(lVar10 + 0x40 + lVar7 * 0x50);
      *(uint64_t *)(lVar10 + 0x40 + lVar7 * 0x50) = *(uint64_t *)(lVar10 + 0x40 + lVar12 * 0x50)
      ;
      *(uint64_t *)(lVar10 + 0x40 + lVar12 * 0x50) = uVar1;
    }
    lVar10 = *p;
    *(int *)((longlong)aiStack_80 + lStack_e8 + 8) = iVar14;
    *(int *)((longlong)aiStack_a0 + lStack_e8) = (int)uVar13;
    dVar19 = *(double *)(lVar12 * 0x58 + lVar10);
    if (dVar19 == 0.0) goto LAB_1827a9d75;
    *(uint64_t *)(lVar12 * 0x58 + lVar10) = 0x3ff0000000000000;
    lVar10 = lVar12 * 8;
    dVar19 = dVar4 / dVar19;
    lVar7 = 0;
    *(double *)(*p + lVar12 * 0x50) = dVar19 * *(double *)(*p + lVar12 * 0x50);
    *(double *)(*p + 8 + lVar12 * 0x50) = dVar19 * *(double *)(*p + 8 + lVar12 * 0x50);
    *(double *)(*p + 0x10 + lVar12 * 0x50) = dVar19 * *(double *)(*p + 0x10 + lVar12 * 0x50);
    *(double *)(*p + 0x18 + lVar12 * 0x50) = dVar19 * *(double *)(*p + 0x18 + lVar12 * 0x50);
    *(double *)(*p + 0x20 + lVar12 * 0x50) = dVar19 * *(double *)(*p + 0x20 + lVar12 * 0x50);
    *(double *)(*p + 0x28 + lVar12 * 0x50) = dVar19 * *(double *)(*p + 0x28 + lVar12 * 0x50);
    *(double *)(*p + 0x30 + lVar12 * 0x50) = dVar19 * *(double *)(*p + 0x30 + lVar12 * 0x50);
    *(double *)(*p + 0x38 + lVar12 * 0x50) = dVar19 * *(double *)(*p + 0x38 + lVar12 * 0x50);
    *(double *)(*p + 0x40 + lVar12 * 0x50) = dVar19 * *(double *)(*p + 0x40 + lVar12 * 0x50);
    lStack_e0 = 7 - lVar12;
    lStack_d0 = -lVar12;
    do {
      if (lVar7 != lVar12) {
        lVar6 = lVar10 + lVar12 * -8;
        dVar19 = *(double *)(*p + lVar10);
        *(uint64_t *)(*p + lVar10) = 0;
        lVar3 = *p;
        *(double *)(lVar3 + lVar6) =
             *(double *)(lVar3 + lVar6) - dVar19 * *(double *)(lVar3 + lVar12 * 0x50);
        lVar3 = *p;
        *(double *)(lVar3 + 8 + lVar6) =
             *(double *)(lVar3 + 8 + lVar6) - dVar19 * *(double *)(lVar3 + 8 + lVar12 * 0x50);
        lVar6 = *p + (2 - lVar12) * 8;
        *(double *)(lVar6 + lVar10) =
             *(double *)(lVar6 + lVar10) - dVar19 * *(double *)(*p + 0x10 + lVar12 * 0x50);
        lVar6 = *p + (3 - lVar12) * 8;
        *(double *)(lVar6 + lVar10) =
             *(double *)(lVar6 + lVar10) - dVar19 * *(double *)(*p + 0x18 + lVar12 * 0x50);
        lVar6 = *p + (4 - lVar12) * 8;
        *(double *)(lVar6 + lVar10) =
             *(double *)(lVar6 + lVar10) - dVar19 * *(double *)(*p + 0x20 + lVar12 * 0x50);
        lVar6 = *p + (5 - lVar12) * 8;
        *(double *)(lVar6 + lVar10) =
             *(double *)(lVar6 + lVar10) - dVar19 * *(double *)(*p + 0x28 + lVar12 * 0x50);
        lVar6 = *p + (6 - lVar12) * 8;
        *(double *)(lVar6 + lVar10) =
             *(double *)(lVar6 + lVar10) - dVar19 * *(double *)(*p + 0x30 + lVar12 * 0x50);
        lVar6 = *p + lStack_e0 * 8;
        *(double *)(lVar6 + lVar10) =
             *(double *)(lVar6 + lVar10) - dVar19 * *(double *)(*p + 0x38 + lVar12 * 0x50);
        lVar6 = *p + (8 - lVar12) * 8;
        *(double *)(lVar6 + lVar10) =
             *(double *)(lVar6 + lVar10) - dVar19 * *(double *)(*p + 0x40 + lVar12 * 0x50);
      }
      lVar7 = lVar7 + 1;
      lVar10 = lVar10 + 0x50;
    } while (lVar7 < 9);
    lStack_e8 = lStack_e8 + 4;
  } while (lStack_e8 < 0x24);
  do {
    lVar12 = (longlong)*(int *)((longlong)aiStack_80 + lVar9);
    lVar10 = (longlong)*(int *)((longlong)aiStack_58 + lVar9);
    if (*(int *)((longlong)aiStack_58 + lVar9) != *(int *)((longlong)aiStack_80 + lVar9)) {
      lVar7 = *p;
      uVar2 = *(uint64_t *)(lVar7 + lVar10 * 8);
      *(uint64_t *)(lVar7 + lVar10 * 8) = *(uint64_t *)(lVar7 + lVar12 * 8);
      *(uint64_t *)(lVar7 + lVar12 * 8) = uVar2;
      lVar7 = *p;
      uVar2 = *(uint64_t *)(lVar7 + 0x50 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0x50 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0x50 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0x50 + lVar12 * 8) = uVar2;
      lVar7 = *p;
      uVar2 = *(uint64_t *)(lVar7 + 0xa0 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0xa0 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0xa0 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0xa0 + lVar12 * 8) = uVar2;
      lVar7 = *p;
      uVar2 = *(uint64_t *)(lVar7 + 0xf0 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0xf0 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0xf0 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0xf0 + lVar12 * 8) = uVar2;
      lVar7 = *p;
      uVar2 = *(uint64_t *)(lVar7 + 0x140 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0x140 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0x140 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0x140 + lVar12 * 8) = uVar2;
      lVar7 = *p;
      uVar2 = *(uint64_t *)(lVar7 + 400 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 400 + lVar10 * 8) = *(uint64_t *)(lVar7 + 400 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 400 + lVar12 * 8) = uVar2;
      lVar7 = *p;
      uVar2 = *(uint64_t *)(lVar7 + 0x1e0 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0x1e0 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0x1e0 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0x1e0 + lVar12 * 8) = uVar2;
      lVar7 = *p;
      uVar2 = *(uint64_t *)(lVar7 + 0x230 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0x230 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0x230 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0x230 + lVar12 * 8) = uVar2;
      lVar7 = *p;
      uVar2 = *(uint64_t *)(lVar7 + 0x280 + lVar10 * 8);
      *(uint64_t *)(lVar7 + 0x280 + lVar10 * 8) = *(uint64_t *)(lVar7 + 0x280 + lVar12 * 8);
      *(uint64_t *)(lVar7 + 0x280 + lVar12 * 8) = uVar2;
    }
    lVar9 = lVar9 + -4;
  } while (-0x21 < lVar9);
LAB_1827a9d75:
  return;
}
void TubeDriver_27e9940(longlong p,float rate)
{
  double *pdVar1;
  uint64_t *puVar2;
  ulonglong uVar3;
  double dVar10;
  double dVar11;
  double dVar29;
  double dVar30;
  double dVar31;
  double dVar32;
  double dVar33;
  double *pdVar34;
  uint8_t (*pauVar35) [16];
  longlong lVar36;
  longlong lVar37;
  longlong lVar38;
  ulonglong uVar39;
  longlong lVar40;
  longlong lVar41;
  longlong lVar42;
  ulonglong uVar43;
  longlong lVar44;
  longlong lVar45;
  puVar2 = *(uint64_t **)(p + 0x98);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  lVar37 = 0xb;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  puVar2[0x10] = 0;
  puVar2[0x11] = 0;
  puVar2[0x12] = 0;
  puVar2[0x13] = 0;
  puVar2[0x14] = 0;
  puVar2[0x15] = 0;
  puVar2[0x16] = 0;
  puVar2[0x17] = 0;
  puVar2[0x18] = 0;
  puVar2[0x19] = 0;
  puVar2[0x1a] = 0;
  puVar2[0x1b] = 0;
  puVar2[0x1c] = 0;
  puVar2[0x1d] = 0;
  puVar2[0x1e] = 0;
  puVar2[0x1f] = 0;
  puVar2[0x20] = 0;
  puVar2[0x21] = 0;
  puVar2[0x22] = 0;
  puVar2[0x23] = 0;
  puVar2[0x24] = 0;
  puVar2[0x25] = 0;
  puVar2[0x26] = 0;
  puVar2[0x27] = 0;
  puVar2[0x28] = 0;
  puVar2[0x29] = 0;
  puVar2[0x2a] = 0;
  puVar2[0x2b] = 0;
  puVar2[0x2c] = 0;
  puVar2[0x2d] = 0;
  puVar2[0x2e] = 0;
  puVar2[0x2f] = 0;
  puVar2[0x30] = 0;
  puVar2[0x31] = 0;
  puVar2[0x32] = 0;
  puVar2[0x33] = 0;
  puVar2[0x34] = 0;
  puVar2[0x35] = 0;
  puVar2[0x36] = 0;
  puVar2[0x37] = 0;
  puVar2[0x38] = 0;
  puVar2[0x39] = 0;
  puVar2[0x3a] = 0;
  puVar2[0x3b] = 0;
  puVar2[0x3c] = 0;
  puVar2[0x3d] = 0;
  puVar2[0x3e] = 0;
  puVar2[0x3f] = 0;
  puVar2[0x40] = 0;
  puVar2[0x41] = 0;
  puVar2[0x42] = 0;
  puVar2[0x43] = 0;
  puVar2[0x44] = 0;
  puVar2[0x45] = 0;
  puVar2[0x46] = 0;
  puVar2[0x47] = 0;
  puVar2[0x48] = 0;
  puVar2[0x49] = 0;
  puVar2[0x4a] = 0;
  puVar2[0x4b] = 0;
  puVar2[0x4c] = 0;
  puVar2[0x4d] = 0;
  puVar2[0x4e] = 0;
  puVar2[0x4f] = 0;
  puVar2[0x50] = 0;
  puVar2[0x51] = 0;
  puVar2[0x52] = 0;
  puVar2[0x53] = 0;
  puVar2[0x54] = 0;
  puVar2[0x55] = 0;
  puVar2[0x56] = 0;
  puVar2[0x57] = 0;
  puVar2[0x58] = 0;
  puVar2[0x59] = 0;
  dVar10 = (double)(rate + rate);
  **(double **)(p + 0x98) = dVar10;
  *(double *)(*(longlong *)(p + 0x98) + 0x58) = dVar10;
  *(double *)(*(longlong *)(p + 0x98) + 0xb0) = dVar10;
  *(double *)(*(longlong *)(p + 0x98) + 0x108) = dVar10;
  *(double *)(*(longlong *)(p + 0x98) + 0x160) = dVar10;
  *(double *)(*(longlong *)(p + 0x98) + 0x1b8) = dVar10;
  *(double *)(*(longlong *)(p + 0x98) + 0x210) = dVar10;
  *(double *)(*(longlong *)(p + 0x98) + 0x268) = dVar10;
  *(double *)(*(longlong *)(p + 0x98) + 0x2c0) = dVar10;
  uVar39 = *(ulonglong *)p;
  uVar3 = *(ulonglong *)(p + 0xa0);
  uVar43 = *(ulonglong *)(p + 0x98);
    pdVar34 = (double *)(uVar39 + 8);
    lVar36 = uVar43 - uVar39;
    lVar38 = uVar3 - uVar39;
    lVar40 = 0x16;
    do {
      *(double *)(lVar38 + -8 + (longlong)pdVar34) =
           *(double *)(lVar36 + -8 + (longlong)pdVar34) - pdVar34[-1];
      *(double *)((longlong)pdVar34 + lVar38) = *(double *)((longlong)pdVar34 + lVar36) - *pdVar34;
      *(double *)(lVar38 + 8 + (longlong)pdVar34) =
           *(double *)(lVar36 + 8 + (longlong)pdVar34) - pdVar34[1];
      *(double *)((longlong)pdVar34 + lVar38 + 0x10) =
           *(double *)((longlong)pdVar34 + lVar36 + 0x10) - pdVar34[2];
      pdVar34 = pdVar34 + 4;
      lVar40 = lVar40 + -1;
    } while (lVar40 != 0);
  pdVar34 = (double *)(uVar39 + 0x2c0);
  lVar36 = 2;
  do {
    *(double *)((longlong)pdVar34 + (uVar3 - uVar39)) =
         *(double *)((longlong)pdVar34 + (uVar43 - uVar39)) - *pdVar34;
    pdVar34 = pdVar34 + 1;
    lVar36 = lVar36 + -1;
  } while (lVar36 != 0);
  TubeDriver_27a9730((longlong *)(p + 0xa0));
  puVar2 = *(uint64_t **)(p + 0x30);
  lVar38 = 0;
  lVar36 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  puVar2[0x10] = 0;
  puVar2[0x11] = 0;
  puVar2[0x12] = 0;
  puVar2[0x13] = 0;
  puVar2[0x14] = 0;
  puVar2[0x15] = 0;
  puVar2[0x16] = 0;
  puVar2[0x17] = 0;
  puVar2[0x18] = 0;
  puVar2[0x19] = 0;
  puVar2[0x1a] = 0;
  puVar2[0x1b] = 0;
  puVar2[0x1c] = 0;
  puVar2[0x1d] = 0;
  puVar2[0x1e] = 0;
  puVar2[0x1f] = 0;
  puVar2[0x20] = 0;
  puVar2[0x21] = 0;
  puVar2[0x22] = 0;
  puVar2[0x23] = 0;
  do {
    lVar40 = *(longlong *)(p + 0x30);
    lVar41 = 0;
    lVar42 = lVar38;
    lVar45 = 9;
    do {
      lVar44 = lVar45;
      lVar45 = *(longlong *)(p + 0x10);
      dVar10 = *(double *)(*(longlong *)(p + 0xa0) + lVar42);
      lVar42 = lVar42 + 8;
      pdVar34 = (double *)(lVar41 + lVar45);
      dVar11 = dVar10 * pdVar34[1] + ((double *)(lVar36 + lVar40))[1];
      {const double packHi=dVar11,packLo=dVar10 * *pdVar34 + *(double *)(lVar36 + lVar40);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + lVar40)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar41 + 0x10 + lVar45);
      lVar41 = lVar41 + 0x20;
      pdVar1 = (double *)(lVar36 + 0x10 + lVar40);
      dVar11 = pdVar34[1] * dVar10 + pdVar1[1];
      {const double packHi=dVar11,packLo=*pdVar34 * dVar10 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + 0x10 + lVar40)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar45 = lVar44 + -1;
    } while (lVar45 != 0);
    lVar36 = lVar36 + 0x20;
    lVar38 = lVar38 + 0x50;
  } while (lVar36 < 0x120);
  uVar39 = (ulonglong)((int)lVar44 + 0x17);
  lVar36 = 0x40;
  do {
    lVar38 = lVar36 + 8;
    *(uint64_t *)((uVar39 - 0x18) + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + -0x48 + lVar38);
    *(uint64_t *)((uVar39 - 0x10) + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + -0x28 + lVar38);
    *(uint64_t *)((uVar39 - 8) + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(lVar36 + *(longlong *)(p + 0x30));
    *(uint64_t *)(uVar39 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0x18 + lVar38);
    *(uint64_t *)(uVar39 + 8 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0x38 + lVar38);
    *(uint64_t *)(uVar39 + 0x10 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0x58 + lVar38);
    *(uint64_t *)(uVar39 + 0x18 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0x78 + lVar38);
    *(uint64_t *)(uVar39 + 0x20 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0x98 + lVar38);
    *(uint64_t *)(uVar39 + 0x28 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0xb8 + lVar38);
    uVar39 = uVar39 + 0x50;
    lVar36 = lVar38;
  } while ((longlong)uVar39 < 0x158);
  uVar39 = *(ulonglong *)(p + 0xa8);
  uVar3 = *(ulonglong *)(p + 0x98);
  uVar43 = *(ulonglong *)p;
    pdVar34 = (double *)(uVar3 + 8);
    lVar37 = uVar43 - uVar3;
    lVar36 = uVar39 - uVar3;
    lVar38 = 0x16;
    do {
      *(double *)(lVar36 + -8 + (longlong)pdVar34) =
           *(double *)(lVar37 + -8 + (longlong)pdVar34) + pdVar34[-1];
      *(double *)(lVar36 + (longlong)pdVar34) = *(double *)(lVar37 + (longlong)pdVar34) + *pdVar34;
      *(double *)(lVar36 + 8 + (longlong)pdVar34) =
           *(double *)(lVar37 + 8 + (longlong)pdVar34) + pdVar34[1];
      *(double *)(lVar36 + 0x10 + (longlong)pdVar34) =
           *(double *)(lVar37 + 0x10 + (longlong)pdVar34) + pdVar34[2];
      pdVar34 = pdVar34 + 4;
      lVar38 = lVar38 + -1;
    } while (lVar38 != 0);
  pdVar34 = (double *)(uVar3 + 0x2c0);
  lVar37 = 2;
  do {
    *(double *)((uVar39 - uVar3) + (longlong)pdVar34) =
         *(double *)((uVar43 - uVar3) + (longlong)pdVar34) + *pdVar34;
    pdVar34 = pdVar34 + 1;
    lVar37 = lVar37 + -1;
  } while (lVar37 != 0);
  puVar2 = *(uint64_t **)(p + 0x40);
  lVar37 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  puVar2[0x10] = 0;
  puVar2[0x11] = 0;
  puVar2[0x12] = 0;
  puVar2[0x13] = 0;
  puVar2[0x14] = 0;
  puVar2[0x15] = 0;
  puVar2[0x16] = 0;
  puVar2[0x17] = 0;
  puVar2[0x18] = 0;
  puVar2[0x19] = 0;
  puVar2[0x1a] = 0;
  puVar2[0x1b] = 0;
  puVar2[0x1c] = 0;
  puVar2[0x1d] = 0;
  puVar2[0x1e] = 0;
  puVar2[0x1f] = 0;
  puVar2[0x20] = 0;
  puVar2[0x21] = 0;
  puVar2[0x22] = 0;
  puVar2[0x23] = 0;
  puVar2[0x24] = 0;
  puVar2[0x25] = 0;
  puVar2[0x26] = 0;
  puVar2[0x27] = 0;
  puVar2[0x28] = 0;
  puVar2[0x29] = 0;
  puVar2[0x2a] = 0;
  puVar2[0x2b] = 0;
  puVar2[0x2c] = 0;
  puVar2[0x2d] = 0;
  puVar2[0x2e] = 0;
  puVar2[0x2f] = 0;
  puVar2[0x30] = 0;
  puVar2[0x31] = 0;
  puVar2[0x32] = 0;
  puVar2[0x33] = 0;
  puVar2[0x34] = 0;
  puVar2[0x35] = 0;
  puVar2[0x36] = 0;
  puVar2[0x37] = 0;
  puVar2[0x38] = 0;
  puVar2[0x39] = 0;
  puVar2[0x3a] = 0;
  puVar2[0x3b] = 0;
  puVar2[0x3c] = 0;
  puVar2[0x3d] = 0;
  puVar2[0x3e] = 0;
  puVar2[0x3f] = 0;
  puVar2[0x40] = 0;
  puVar2[0x41] = 0;
  puVar2[0x42] = 0;
  puVar2[0x43] = 0;
  puVar2[0x44] = 0;
  puVar2[0x45] = 0;
  puVar2[0x46] = 0;
  puVar2[0x47] = 0;
  puVar2[0x48] = 0;
  puVar2[0x49] = 0;
  puVar2[0x4a] = 0;
  puVar2[0x4b] = 0;
  puVar2[0x4c] = 0;
  puVar2[0x4d] = 0;
  puVar2[0x4e] = 0;
  puVar2[0x4f] = 0;
  puVar2[0x50] = 0;
  puVar2[0x51] = 0;
  puVar2[0x52] = 0;
  puVar2[0x53] = 0;
  puVar2[0x54] = 0;
  puVar2[0x55] = 0;
  puVar2[0x56] = 0;
  puVar2[0x57] = 0;
  puVar2[0x58] = 0;
  puVar2[0x59] = 0;
  do {
    lVar36 = *(longlong *)(p + 0x40);
    lVar40 = 0;
    lVar42 = 9;
    lVar38 = lVar37;
    do {
      lVar45 = *(longlong *)(p + 0xa8);
      dVar10 = *(double *)(*(longlong *)(p + 0xa0) + lVar38);
      lVar38 = lVar38 + 8;
      dVar11 = dVar10 * ((double *)(lVar40 + lVar45))[1] + ((double *)(lVar37 + lVar36))[1];
      {const double packHi=dVar11,packLo=dVar10 * *(double *)(lVar40 + lVar45) + *(double *)(lVar37 + lVar36);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + lVar36)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar40 + 0x10 + lVar45);
      pdVar1 = (double *)(lVar37 + 0x10 + lVar36);
      dVar11 = dVar10 * pdVar34[1] + pdVar1[1];
      {const double packHi=dVar11,packLo=dVar10 * *pdVar34 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + 0x10 + lVar36)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar40 + 0x20 + lVar45);
      pdVar1 = (double *)(lVar37 + 0x20 + lVar36);
      dVar11 = dVar10 * pdVar34[1] + pdVar1[1];
      {const double packHi=dVar11,packLo=dVar10 * *pdVar34 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + 0x20 + lVar36)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar40 + 0x30 + lVar45);
      pdVar1 = (double *)(lVar37 + 0x30 + lVar36);
      dVar11 = dVar10 * pdVar34[1] + pdVar1[1];
      {const double packHi=dVar11,packLo=dVar10 * *pdVar34 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + 0x30 + lVar36)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar40 + 0x40 + lVar45);
      lVar40 = lVar40 + 0x50;
      pdVar1 = (double *)(lVar37 + 0x40 + lVar36);
      dVar11 = pdVar34[1] * dVar10 + pdVar1[1];
      {const double packHi=dVar11,packLo=*pdVar34 * dVar10 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + 0x40 + lVar36)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar42 = lVar42 + -1;
    } while (lVar42 != 0);
    lVar37 = lVar37 + 0x50;
  } while (lVar37 < 0x2d0);
  puVar2 = *(uint64_t **)(p + 0x48);
  lVar36 = 0;
  lVar37 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  puVar2[0x10] = 0;
  puVar2[0x11] = 0;
  puVar2[0x12] = 0;
  puVar2[0x13] = 0;
  puVar2[0x14] = 0;
  puVar2[0x15] = 0;
  puVar2[0x16] = 0;
  puVar2[0x17] = 0;
  puVar2[0x18] = 0;
  puVar2[0x19] = 0;
  puVar2[0x1a] = 0;
  puVar2[0x1b] = 0;
  puVar2[0x1c] = 0;
  puVar2[0x1d] = 0;
  puVar2[0x1e] = 0;
  puVar2[0x1f] = 0;
  puVar2[0x20] = 0;
  puVar2[0x21] = 0;
  puVar2[0x22] = 0;
  puVar2[0x23] = 0;
  do {
    lVar38 = *(longlong *)(p + 0x48);
    lVar42 = 0;
    lVar45 = 9;
    lVar40 = lVar36;
    do {
      lVar41 = *(longlong *)(p + 8);
      dVar10 = *(double *)(lVar40 + *(longlong *)(p + 0xa0));
      lVar40 = lVar40 + 8;
      pdVar34 = (double *)(lVar42 + lVar41);
      dVar11 = dVar10 * pdVar34[1] + ((double *)(lVar37 + lVar38))[1];
      {const double packHi=dVar11,packLo=dVar10 * *pdVar34 + *(double *)(lVar37 + lVar38);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + lVar38)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar42 + 0x10 + lVar41);
      lVar42 = lVar42 + 0x20;
      pdVar1 = (double *)(lVar37 + 0x10 + lVar38);
      dVar11 = pdVar34[1] * dVar10 + pdVar1[1];
      {const double packHi=dVar11,packLo=*pdVar34 * dVar10 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + 0x10 + lVar38)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar45 = lVar45 + -1;
    } while (lVar45 != 0);
    lVar37 = lVar37 + 0x20;
    lVar36 = lVar36 + 0x50;
  } while (lVar37 < 0x120);
  puVar2 = *(uint64_t **)(p + 0x50);
  lVar37 = 0;
  lVar36 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  uVar39 = *(ulonglong *)(p + 0x50);
  do {
    lVar42 = 0;
    lVar38 = lVar37;
    lVar40 = 9;
    do {
      lVar45 = lVar40;
      lVar40 = *(longlong *)(p + 0x30);
      dVar10 = *(double *)(*(longlong *)(p + 0x18) + lVar38);
      lVar38 = lVar38 + 8;
      pdVar34 = (double *)(lVar42 + lVar40);
      dVar11 = dVar10 * pdVar34[1] + ((double *)(lVar36 + uVar39))[1];
      {const double packHi=dVar11,packLo=dVar10 * *pdVar34 + *(double *)(lVar36 + uVar39);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + uVar39)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar42 + 0x10 + lVar40);
      lVar42 = lVar42 + 0x20;
      pdVar1 = (double *)(lVar36 + 0x10 + uVar39);
      dVar11 = pdVar34[1] * dVar10 + pdVar1[1];
      {const double packHi=dVar11,packLo=*pdVar34 * dVar10 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + 0x10 + uVar39)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar40 = lVar45 + -1;
    } while (lVar40 != 0);
    uVar39 = *(ulonglong *)(p + 0x50);
    lVar36 = lVar36 + 0x20;
    lVar37 = lVar37 + 0x50;
  } while (lVar36 < 0x80);
  uVar3 = *(ulonglong *)(p + 0x28);
    uVar43 = (ulonglong)((int)lVar45 + 0xf);
    lVar37 = uVar3 - uVar39;
    pdVar34 = (double *)(uVar39 + 8);
    lVar36 = 4;
    do {
      pdVar34[-1] = *(double *)((longlong)pdVar34 + lVar37 + -8) + pdVar34[-1];
      *pdVar34 = *(double *)((longlong)pdVar34 + lVar37) + *pdVar34;
      pdVar34[1] = *(double *)(lVar37 + 8 + (longlong)pdVar34) + pdVar34[1];
      pdVar34[2] = *(double *)((longlong)pdVar34 + lVar37 + 0x10) + pdVar34[2];
      pdVar34 = pdVar34 + 4;
      lVar36 = lVar36 + -1;
    } while (lVar36 != 0);
    if (0x10 < uVar43) {
      pdVar34 = (double *)(uVar39 + 0x80);
      lVar37 = uVar43 - 0x10;
      do {
        *pdVar34 = *(double *)((uVar3 - uVar39) + (longlong)pdVar34) + *pdVar34;
        pdVar34 = pdVar34 + 1;
        lVar37 = lVar37 + -1;
      } while (lVar37 != 0);
    }
  return;
}

inline void NumericFirstReset(longlong p){*hp<float>(p+12)=0.f;}
inline void NumericBQReset(longlong p){*hp<float>(p+20)=0.f;*hp<float>(p+24)=0.f;}
inline void NumericThirdReset(longlong p){*hp<uint64_t>(p+28)=0;*hp<float>(p+36)=0.f;}
inline void NumericOSReset(longlong p){std::memset(hp<void>(p),0,32);}
inline void NumericCopy(longlong out,longlong in,longlong n){std::memcpy(hp<void>(out),hp<void>(in),size_t(n));}
inline void NumericZero(longlong out,int value,longlong n){std::memset(hp<void>(out),value,size_t(n));}

inline void ChampReset2(longlong p){std::memset(hp<void>(p),0,16);}
inline void ChampUp2(longlong p,float*in,float*out,uint*n){::reyfx::brit_detail::upsampleTwo(::reyfx::brit_detail::Address(p),::reyfx::brit_detail::Address(in),::reyfx::brit_detail::Address(out),::reyfx::brit_detail::Address(n));}
inline void ChampDown2(longlong p,float*in,float*out,uint*n){::reyfx::brit_detail::downsampleTwo(::reyfx::brit_detail::Address(p),::reyfx::brit_detail::Address(in),::reyfx::brit_detail::Address(out),::reyfx::brit_detail::Address(n));}
inline void ChampPowerLookup(longlong p,float a,float b,float c,float*out){::reyfx::brit_detail::powerLookup(::reyfx::brit_detail::Address(p),a,b,c,::reyfx::brit_detail::Address(out));}
inline const float _DAT_18365dc68=hfFloat(1092616192u);
inline const float _DAT_183672bd8=hfFloat(1088421888u);
inline const float _DAT_183aec704=hfFloat(1107558400u);
inline const float _DAT_183c96d68=hfFloat(1085276160u);
inline const float _DAT_183dda1d0=hfFloat(1135542272u);
inline const float _DAT_1840120e8=hfFloat(1018444120u);
inline const float _DAT_1840c3998=hfFloat(1041026253u);
inline const float _DAT_1840c3a68=hfFloat(3188509901u);
inline const float _DAT_184449374=hfFloat(893188739u);
inline const float _DAT_184449378=hfFloat(939931581u);
inline const float _DAT_18444937c=hfFloat(1040746633u);
inline const float _DAT_184449380=hfFloat(1046394962u);
inline const float _DAT_184449384=hfFloat(1130758144u);
inline const float _DAT_184449388=hfFloat(1135706112u);
inline const float _DAT_184449390=hfFloat(3193878610u);
inline const float _DAT_184449398=hfFloat(3238736691u);
inline const float _DAT_18444939c=hfFloat(3253697003u);
inline const float _DAT_18541f6cc=hfFloat(1135542272u);
inline const float _DAT_18541f6d0=hfFloat(1134067712u);
inline const float _DAT_185857ec4=hfFloat(1053545652u);
void Champ_29314c0(longlong p,float value);
void Champ_29314f0(longlong p,float value);
void Champ_2931520(longlong p,uint8_t value);
void Champ_2931580(longlong p,uint8_t value);
void Champ_29315d0(longlong p,float value);
void Champ_29315f0(longlong p,float value);
void Champ_2931610(longlong p,float value);
void Champ_2931630(longlong p,float value);
void Champ_2931660(longlong p,float value);
void Champ_2930d50(longlong p,float *input,float *output,uint frames);
void Champ_2930800(longlong p,float *input,float *output,uint frames);
void Champ_2931390(longlong p);
void Champ_2931740(longlong p);
void Champ_2931820(longlong p);
void Champ_29318f0(longlong p);
void Champ_29319d0(longlong p);
void Champ_2931a40(longlong p);
void Champ_2931ab0(longlong p);
void Champ_2931d40(longlong p);
void Champ_292a550(longlong p,float rate);
void Champ_2775450(longlong p);
void Champ_1ff9480(float *b,float *a,float low,float high,float gain,float rate);
void Champ_29314c0(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x10) = fVar1;
  return;
}
void Champ_29314f0(longlong p,float value)
{
  if (*(float *)(p + 0x2f8) == value) {
    return;
  }
  *(float *)(p + 0x2f8) = value;
  Champ_2931820(ha(p));
  return;
}
void Champ_2931520(longlong p,uint8_t value)
{
  if ((*(uint8_t *)(p + 0xc) != value) && (*(uint8_t *)(p + 0xc) = value, value != '\0')) {
    NumericOSReset(ha(p + 0x244));
    NumericOSReset(ha(p + 0x264));
    NumericOSReset(ha(p + 0x284));
    NumericOSReset(ha(p + 0x2a4));
  }
  return;
}
void Champ_2931580(longlong p,uint8_t value)
{
  if (*(uint8_t *)(p + 0xd) != value) {
    *(uint8_t *)(p + 0xd) = value;
    Champ_2931ab0(ha(p));
    if (*(char *)(p + 0xd) != '\0') {
      ChampReset2(ha(p + 0x2c4));
      ChampReset2(ha(p + 0x2d4));
      return;
    }
  }
  return;
}
void Champ_29315d0(longlong p,float value)
{
  *(float *)(p + 0x220) = value * _DAT_184449388;
  return;
}
void Champ_29315f0(longlong p,float value)
{
  *(float *)(p + 0x224) = value * _DAT_18365dd00;
  return;
}
void Champ_2931610(longlong p,float value)
{
  *(float *)(p + 0x228) = value * _DAT_18365dd00;
  return;
}
void Champ_2931630(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x23c) = fVar1;
  return;
}
void Champ_2931660(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x240) = fVar1 * _DAT_18444937c;
  return;
}
void Champ_2930d50(longlong p,float *input,float *output,uint frames)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float *pfVar6;
  ulonglong uVar7;
  uint uVar8;
  float *pfVar9;
  uint uVar10;
  uint auStackX_20 [2];
  fVar1 = *(float *)(p + 0x10);
  uVar10 = (int)frames >> 2;
  if (0 < (int)uVar10) {
    uVar7 = (ulonglong)uVar10;
    pfVar6 = input;
    pfVar9 = output;
    do {
      fVar2 = *pfVar6;
      fVar3 = pfVar6[1];
      fVar4 = pfVar6[2];
      fVar5 = pfVar6[3];
      pfVar6 = pfVar6 + 4;
      *pfVar9 = fVar2 * fVar1;
      pfVar9[1] = fVar3 * fVar1;
      pfVar9[2] = fVar4 * fVar1;
      pfVar9[3] = fVar5 * fVar1;
      uVar7 = uVar7 - 1;
      pfVar9 = pfVar9 + 4;
    } while (uVar7 != 0);
  }
  uVar8 = frames & 3;
  if (uVar8 == 1) {
LAB_182930ddd:
    output[(longlong)(int)frames + -1] = fVar1 * input[(longlong)(int)frames + -1];
  }
  else {
    if (uVar8 == 2) {
LAB_182930dce:
      output[(longlong)(int)frames + -2] = fVar1 * input[(longlong)(int)frames + -2];
      goto LAB_182930ddd;
    }
    if (uVar8 == 3) {
      output[(longlong)(int)frames + -3] = fVar1 * input[(longlong)(int)frames + -3];
      goto LAB_182930dce;
    }
  }
  FUN_181ff5540(ha(p + 0x14),ha(output),ha(output),frames);
  if (*(char *)(p + 0xc) == '\0') {
    DS1_21c1010(ha(p + 0x28),hp<float>(output),hp<float>(output),frames);
  }
  else {
    auStackX_20[0] = frames;
    SD1_28bca70(ha(p + 0x244),hp<float>(output),hp<float>(*(float **)(p + 0x2e8)),hp<uint>(auStackX_20));
    DS1_21c1010(ha(p + 0x28),hp<float>(*(float **)(p + 0x2e8)),hp<float>(*(float **)(p + 0x2e8)),auStackX_20[0]);
    SD1_28bcc00(ha(p + 0x264),hp<float>(*(float **)(p + 0x2e8)),hp<float>(output),hp<uint>(auStackX_20));
  }
  DS1_1ff3100(ha(p + 0x50),hp<float>(output),hp<float>(output),frames);
  FUN_181ff5540(ha(p + 0x6c),ha(output),ha(output),frames);
  if (*(char *)(p + 0xc) == '\0') {
    DS1_21c1010(ha(p + 0x80),hp<float>(output),hp<float>(output),frames);
  }
  else {
    auStackX_20[0] = frames;
    SD1_28bca70(ha(p + 0x284),hp<float>(output),hp<float>(*(float **)(p + 0x2e8)),hp<uint>(auStackX_20));
    DS1_21c1010(ha(p + 0x80),hp<float>(*(float **)(p + 0x2e8)),hp<float>(*(float **)(p + 0x2e8)),auStackX_20[0]);
    SD1_28bcc00(ha(p + 0x2a4),hp<float>(*(float **)(p + 0x2e8)),hp<float>(output),hp<uint>(auStackX_20));
  }
  FUN_181ff5540(ha(p + 0xa8),ha(output),ha(output),frames);
  fVar1 = *(float *)(p + 0x23c);
  if (0 < (int)uVar10) {
    uVar7 = (ulonglong)uVar10;
    pfVar6 = output;
    do {
      *pfVar6 = fVar1 * *pfVar6;
      pfVar6[1] = fVar1 * pfVar6[1];
      pfVar6[2] = fVar1 * pfVar6[2];
      pfVar6[3] = fVar1 * pfVar6[3];
      uVar7 = uVar7 - 1;
      pfVar6 = pfVar6 + 4;
    } while (uVar7 != 0);
  }
  if (uVar8 != 1) {
    if (uVar8 != 2) {
      if (uVar8 != 3) goto LAB_182930f80;
      output[(longlong)(int)frames + -3] = fVar1 * output[(longlong)(int)frames + -3];
    }
    output[(longlong)(int)frames + -2] = fVar1 * output[(longlong)(int)frames + -2];
  }
  output[(longlong)(int)frames + -1] = fVar1 * output[(longlong)(int)frames + -1];
LAB_182930f80:
  FUN_181ff5540(ha(p + 0xb8),ha(output),ha(output),frames);
  fVar1 = _DAT_185857ec4;
  if (0 < (int)uVar10) {
    uVar7 = (ulonglong)uVar10;
    pfVar6 = output;
    do {
      *pfVar6 = fVar1 * *pfVar6;
      pfVar6[1] = fVar1 * pfVar6[1];
      pfVar6[2] = fVar1 * pfVar6[2];
      pfVar6[3] = fVar1 * pfVar6[3];
      uVar7 = uVar7 - 1;
      pfVar6 = pfVar6 + 4;
    } while (uVar7 != 0);
  }
  if (uVar8 != 1) {
    if (uVar8 != 2) {
      if (uVar8 != 3) {
        return;
      }
      output[(longlong)(int)frames + -3] = fVar1 * output[(longlong)(int)frames + -3];
    }
    output[(longlong)(int)frames + -2] = fVar1 * output[(longlong)(int)frames + -2];
  }
  output[(longlong)(int)frames + -1] = fVar1 * output[(longlong)(int)frames + -1];
  return;
}
void Champ_2930800(longlong p,float *input,float *output,uint frames)
{
alignas(32)std::array<unsigned char,320>nativeStack{};

  float fVar1;
  float *pfVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  uint uVar6;
  int iVar7;
  longlong lVar8;
  float *pfVar9;
  float *pfVar10;
  uint uVar11;
  ulonglong uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  int iVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
auto*auStack_120=reinterpret_cast<uint*>(nativeStack.data()+0);
  float *pfStack_118;
auto*afStack_100=reinterpret_cast<float*>(nativeStack.data()+32);
auto&uStack_e0=*reinterpret_cast<ulonglong*>(nativeStack.data()+64);
  fVar1 = _DAT_183650ce8;
  fVar18 = _DAT_183650ce8 / _DAT_185857ec4;
  uVar15 = (int)frames >> 2;
  if (0 < (int)uVar15) {
    uVar12 = (ulonglong)uVar15;
    pfVar9 = input;
    pfVar10 = output;
    do {
      fVar19 = *pfVar9;
      fVar20 = pfVar9[1];
      fVar17 = pfVar9[2];
      fVar21 = pfVar9[3];
      pfVar9 = pfVar9 + 4;
      *pfVar10 = fVar19 * fVar18;
      pfVar10[1] = fVar20 * fVar18;
      pfVar10[2] = fVar17 * fVar18;
      pfVar10[3] = fVar21 * fVar18;
      uVar12 = uVar12 - 1;
      pfVar10 = pfVar10 + 4;
    } while (uVar12 != 0);
  }
  uVar13 = frames & 3;
  if (uVar13 == 1) {
LAB_1829308f1:
    output[(longlong)(int)frames + -1] = fVar18 * input[(longlong)(int)frames + -1];
  }
  else {
    if (uVar13 == 2) {
LAB_1829308e0:
      output[(longlong)(int)frames + -2] = fVar18 * input[(longlong)(int)frames + -2];
      goto LAB_1829308f1;
    }
    if (uVar13 == 3) {
      output[(longlong)(int)frames + -3] = fVar18 * input[(longlong)(int)frames + -3];
      goto LAB_1829308e0;
    }
  }
  pfVar9 = output;
  auStack_120[0] = frames;
  pfStack_118 = output;
  if (*(char *)(p + 0xd) != '\0') {
    pfVar9 = *(float **)(p + 0x2e8);
    pfStack_118 = pfVar9;
    ChampUp2(ha(p + 0x2c4),output,pfVar9,auStack_120);
  }
  iVar16 = 0;
  afStack_100[0] = 0.0;
  afStack_100[1] = 0.0;
  afStack_100[2] = 0.0;
  afStack_100[3] = 0.0;
  if (0 < (int)auStack_120[0]) {
    do {
      ChampPowerLookup(ha(p + 200),*pfVar9,**(float **)(p + 0x1b0),(*(float **)(p + 0x1b0))[1],afStack_100)
      ;
      *pfVar9 = afStack_100[0];
      pfVar10 = *(float **)(p + 0x1a0);
      pfVar2 = *(float **)(p + 0x198);
      pfVar3 = *(float **)(p + 0x1b8);
      fVar22 = afStack_100[1] * *(float *)(p + 0x224);
      fVar18 = *(float *)(p + 0x220);
      fVar23 = afStack_100[2] * *(float *)(p + 0x228);
      pfVar4 = *(float **)(p + 0x218);
      fVar19 = **(float **)(p + 0x1c8);
      fVar20 = (*(float **)(p + 0x1b0))[1];
      fVar17 = **(float **)(p + 0x1b0);
      pfVar5 = *(float **)(p + 0x178);
      fVar21 =((fVar22 + pfVar3[1]) * pfVar10[1] + (fVar18 + *pfVar3) * *pfVar10 + (fVar23 + pfVar3[2]) * pfVar10[2]) + (fVar20 * pfVar2[1] + fVar17 * *pfVar2) + (fVar19 * **(float **)(p + 0x188));
      fVar20 =((fVar18 + *pfVar3) * pfVar10[4] + (fVar22 + pfVar3[1]) * pfVar10[5] + (fVar23 + pfVar3[2]) * pfVar10[6]) + (fVar17 * pfVar2[4] + fVar20 * pfVar2[5]) + (fVar19 * (*(float **)(p + 0x188))[1]);
      fVar19 =(fVar22 * pfVar5[1] + fVar18 * *pfVar5 + fVar23 * pfVar5[2]) + (fVar20 * (*(float **)(p + 0x170))[1] + fVar21 * **(float **)(p + 0x170));
      if (*pfVar4 < fVar19) {
        iVar7 = *(int *)(p + 0x1f8);
        uVar12 = (ulonglong)iVar7;
        if (fVar19 < pfVar4[uVar12 * 3]) {
          uVar14 = 0;
          while (1 < iVar7) {
            uVar11 = (int)((uint)uVar12 + uVar14) >> 1;
            uVar6 = uVar11;
            if (pfVar4[(longlong)(int)uVar11 * 3] <= fVar19) {
              uVar6 = (uint)uVar12;
              uVar14 = uVar11;
            }
            uVar12 = (ulonglong)uVar6;
            iVar7 = uVar6 - uVar14;
          }
          lVar8 = (longlong)(int)uVar14;
          fVar17 = (fVar19 - pfVar4[lVar8 * 3]) / (pfVar4[lVar8 * 3 + 3] - pfVar4[lVar8 * 3]);
          fVar17 = (fVar1 - fVar17) * pfVar4[lVar8 * 3 + 1] + fVar17 * pfVar4[lVar8 * 3 + 4];
        }
        else {
          fVar17 = (fVar19 - pfVar4[uVar12 * 3]) * *(float *)(p + 0x208) + pfVar4[uVar12 * 3 + 1];
        }
      }
      else {
        fVar17 = (fVar19 - *pfVar4) * *(float *)(p + 0x204) + pfVar4[1];
      }
      **(float **)(p + 0x1c8) = fVar17;
      iVar16 = iVar16 + 1;
      pfVar9 = pfVar9 + 1;
      **(float **)(p + 0x1b0) = **(float **)(p + 0x1c8) * **(float **)(p + 0x188) + fVar21;
      *(float *)(*(longlong *)(p + 0x1b0) + 4) =
           *(float *)(*(longlong *)(p + 0x188) + 4) * **(float **)(p + 0x1c8) + fVar20;
      **(float **)(p + 0x1c0) = **(float **)(p + 0x1c8) * **(float **)(p + 0x1a8) + fVar19;
      **(float **)(p + 0x1b8) = fVar18;
      *(float *)(*(longlong *)(p + 0x1b8) + 4) = fVar22;
      *(float *)(*(longlong *)(p + 0x1b8) + 8) = fVar23;
    } while (iVar16 < (int)auStack_120[0]);
  }
  if (*(char *)(p + 0xd) != '\0') {
    ChampDown2(ha(p + 0x2d4),pfStack_118,output,auStack_120);
  }
  FUN_181ff5540(ha(p + 0x22c),ha(output),ha(output),frames);
  fVar1 = *(float *)(p + 0x240);
  if (0 < (int)uVar15) {
    uVar12 = (ulonglong)uVar15;
    pfVar9 = output;
    do {
      *pfVar9 = fVar1 * *pfVar9;
      pfVar9[1] = fVar1 * pfVar9[1];
      pfVar9[2] = fVar1 * pfVar9[2];
      pfVar9[3] = fVar1 * pfVar9[3];
      uVar12 = uVar12 - 1;
      pfVar9 = pfVar9 + 4;
    } while (uVar12 != 0);
  }
  if (uVar13 != 1) {
    if (uVar13 != 2) {
      if (uVar13 != 3) goto LAB_182930cf4;
      output[(longlong)(int)frames + -3] = fVar1 * output[(longlong)(int)frames + -3];
    }
    output[(longlong)(int)frames + -2] = fVar1 * output[(longlong)(int)frames + -2];
  }
  output[(longlong)(int)frames + -1] = fVar1 * output[(longlong)(int)frames + -1];
LAB_182930cf4:
  return;
}
void Champ_2931390(longlong p)
{
  uint64_t *puVar1;
  float uVar2;
  NumericFirstReset(ha(p + 0x14));
  NumericBQReset(ha(p + 0x50));
  NumericFirstReset(ha(p + 0x6c));
  NumericFirstReset(ha(p + 0xa8));
  NumericFirstReset(ha(p + 0xb8));
  uVar2 = _DAT_18541f6d0;
  puVar1 = *(uint64_t **)(p + 0x1b0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x1b8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x1c0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x1c8);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0x1b0) = _DAT_18541f6cc;
  *(float *)(*(longlong *)(p + 0x1b0) + 4) = uVar2;
  **(float **)(p + 0x1b8) = *(float *)(p + 0x220);
  *(float *)(*(longlong *)(p + 0x1b8) + 4) = hfFloat(0x3d141e60u);
  *(float *)(*(longlong *)(p + 0x1b8) + 8) = hfFloat(0x3b85320eu);
  **(float **)(p + 0x1c8) = 0;
  NumericFirstReset(ha(p + 0x22c));
  NumericOSReset(ha(p + 0x244));
  NumericOSReset(ha(p + 0x264));
  NumericOSReset(ha(p + 0x284));
  NumericOSReset(ha(p + 0x2a4));
  *(uint64_t *)(p + 0x2c4) = 0;
  *(uint64_t *)(p + 0x2cc) = 0;
  return;
}
void Champ_2931740(longlong p)
{
  float c1;
  float fVar1;
  float d0;
  float afStackX_8 [2];
  float afStackX_10 [6];
  c1 = nativeDecibels(_DAT_183c96d68);
  fVar1 = reyfx_powf(_DAT_18365dc68,_DAT_1840c3998);
  d0 = fVar1 * _DAT_18365dc4c * _DAT_183672bd8;
  fVar1 = reyfx_powf(_DAT_18365dc68,_DAT_1840c3a68);
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),fVar1 * _DAT_18365dc4c * _DAT_183672bd8 * c1,c1,d0,
                     _DAT_183650ce8,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x14),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void Champ_2931820(longlong p)
{
alignas(32)std::array<unsigned char,72>nativeStack{};

  float fVar1;
auto*afStack_28=reinterpret_cast<float*>(nativeStack.data()+0);
auto*afStack_20=reinterpret_cast<float*>(nativeStack.data()+8);
  fVar1 = reyfx_powf(*(float *)(p + 0x2f8),_DAT_183c96d10);
  Echo_1ff87a0(hp<float>(afStack_20),hp<float>(afStack_28),0.0,fVar1 * _DAT_1840120e8,0.0,_DAT_183650ce8,
               fVar1 * _DAT_184449378 + _DAT_1840120e8,
               (_DAT_183650ce8 - fVar1) * _DAT_184449374 * fVar1,*(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0x50),ha((longlong)afStack_20),ha((longlong)afStack_28));
  return;
}
void Champ_29318f0(longlong p)
{
  float c1;
  float fVar1;
  float d0;
  float afStackX_8 [2];
  float afStackX_10 [6];
  c1 = nativeDecibels(_DAT_184449398);
  fVar1 = reyfx_powf(_DAT_18365dc68,_DAT_184449390);
  d0 = fVar1 * _DAT_18365dc4c * _DAT_184449384;
  fVar1 = reyfx_powf(_DAT_18365dc68,_DAT_184449380);
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),fVar1 * _DAT_18365dc4c * _DAT_184449384 * c1,c1,d0,
                     _DAT_183650ce8,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x6c),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void Champ_29319d0(longlong p)
{
  float p2;
  float afStackX_8 [2];
  float afStackX_10 [6];
  p2 = nativeDecibels(_DAT_18444939c);
  Champ_1ff9480(hp<float>(afStackX_10),hp<float>(afStackX_8),0.0,_DAT_183aec704,p2,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0xa8),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void Champ_2931a40(longlong p)
{
  float p1;
  float afStackX_8 [2];
  float afStackX_10 [6];
  p1 = Echo_1ff29c0(_DAT_183dda1d0,*(float *)(p + 4));
  Champ_1ff9480(hp<float>(afStackX_10),hp<float>(afStackX_8),0.0,p1,_DAT_183650ce8,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0xb8),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void Champ_2931ab0(longlong p)
{
  uint64_t *puVar1;
  uint uVar2;
  uint uVar3;
  longlong *p_00;
  float fVar4;
  p_00 = (longlong *)(p + 0x158);
  puVar1 = (uint64_t *)*p_00;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1 = *(uint64_t **)(p + 0x160);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1 = *(uint64_t **)(p + 0x168);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x170);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x178);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x180);
  *puVar1 = 0;
  puVar1[1] = 0;
  *(float *)*p_00 = hfFloat(0xc0c80000u);
  *(float *)(*p_00 + 4) = hfFloat(0x40c80000u);
  *(float *)(*p_00 + 0x10) = hfFloat(0x41480000u);
  *(float *)(*p_00 + 0x14) = hfFloat(0xc1480000u);
  **(float **)(p + 0x160) = 0;
  *(float *)(*(longlong *)(p + 0x160) + 4) = hfFloat(0xc7742400u);
  *(float *)(*(longlong *)(p + 0x160) + 8) = 0;
  *(float *)(*(longlong *)(p + 0x160) + 0x10) = 0;
  *(float *)(*(longlong *)(p + 0x160) + 0x14) = 0;
  *(float *)(*(longlong *)(p + 0x160) + 0x18) = hfFloat(0xc7f42400u);
  **(float **)(p + 0x168) = hfFloat(0x47742400u);
  *(float *)(*(longlong *)(p + 0x168) + 4) = 0;
  **(float **)(p + 0x170) = hfFloat(0xbf800000u);
  *(float *)(*(longlong *)(p + 0x170) + 4) = 0;
  **(float **)(p + 0x178) = hfFloat(0x3f800000u);
  *(float *)(*(longlong *)(p + 0x178) + 4) = 0;
  *(float *)(*(longlong *)(p + 0x178) + 8) = 0;
  **(float **)(p + 0x180) = hfFloat(0xc2480000u);
  if (*(char *)(p + 0xd) == '\0') {
    fVar4 = _DAT_183650ce8;
  }
  else {
    fVar4 = _DAT_18365dbe0;
  }
  Champ_292a550(ha((longlong)p_00),fVar4 * *(float *)(p + 4));
  SD1_2863dc0(ha(p + 0x1f0),**(float **)(p + 0x1a8));
  uVar3 = _DAT_18541f6d0;
  uVar2 = _DAT_18541f6cc;
  puVar1 = *(uint64_t **)(p + 0x1b0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x1b8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x1c0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x1c8);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0x1b0) = uVar2;
  *(float *)(*(longlong *)(p + 0x1b0) + 4) = uVar3;
  **(float **)(p + 0x1b8) = *(float *)(p + 0x220);
  *(float *)(*(longlong *)(p + 0x1b8) + 4) = hfFloat(0x3d141e60u);
  *(float *)(*(longlong *)(p + 0x1b8) + 8) = hfFloat(0x3b85320eu);
  **(float **)(p + 0x1c8) = 0;
  return;
}
void Champ_2931d40(longlong p)
{
  float p1;
  float afStackX_8 [2];
  float afStackX_10 [6];
  p1 = Echo_1ff29c0(_DAT_183672bd8,*(float *)(p + 4));
  Champ_1ff9480(hp<float>(afStackX_10),hp<float>(afStackX_8),0.0,p1,_DAT_183650ce8,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x22c),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void Champ_292a550(longlong p,float rate)
{
  float fVar1;
  uint64_t *puVar2;
  float *pfVar3;
  float *pfVar4;
  longlong lVar5;
  float *pfVar6;
  float *pfVar7;
  longlong lVar8;
  float *pfVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  puVar2 = *(uint64_t **)(p + 0x80);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  **(float **)(p + 0x80) = rate + rate;
  *(float *)(*(longlong *)(p + 0x80) + 0x14) = rate + rate;
  pfVar9 = *(float **)(p + 0x80);
  pfVar3 = *(float **)p;
  pfVar4 = *(float **)(p + 0x88);
  *pfVar4 = *pfVar9 - *pfVar3;
  pfVar4[1] = pfVar9[1] - pfVar3[1];
  pfVar4[2] = pfVar9[2] - pfVar3[2];
  pfVar4[3] = pfVar9[3] - pfVar3[3];
  pfVar4[4] = pfVar9[4] - pfVar3[4];
  pfVar4[5] = pfVar9[5] - pfVar3[5];
  pfVar4[6] = pfVar9[6] - pfVar3[6];
  pfVar4[7] = pfVar9[7] - pfVar3[7];
  Champ_2775450(ha(p + 0x88));
  pfVar9 = *(float **)(p + 0x88);
  lVar8 = 0;
  do {
    pfVar3 = *(float **)(p + 0x10);
    fVar13 = *pfVar9;
    pfVar4 = pfVar9 + 1;
    pfVar6 = pfVar9 + 2;
    pfVar7 = pfVar9 + 3;
    pfVar9 = pfVar9 + 4;
    *(float *)(lVar8 + *(longlong *)(p + 0x30)) =
         fVar13 * *pfVar3 + *pfVar6 * pfVar3[2] + *pfVar4 * pfVar3[1] + *pfVar7 * pfVar3[3];
    lVar8 = lVar8 + 4;
  } while (lVar8 < 8);
  **(float **)(p + 0x38) = **(float **)(p + 0x30);
  *(float *)(*(longlong *)(p + 0x38) + 4) = *(float *)(*(longlong *)(p + 0x30) + 4);
  pfVar9 = *(float **)p;
  pfVar3 = *(float **)(p + 0x80);
  pfVar4 = *(float **)(p + 0x90);
  *pfVar4 = *pfVar3 + *pfVar9;
  pfVar4[1] = pfVar9[1] + pfVar3[1];
  pfVar4[2] = pfVar9[2] + pfVar3[2];
  pfVar4[3] = pfVar9[3] + pfVar3[3];
  pfVar4[4] = pfVar9[4] + pfVar3[4];
  pfVar4[5] = pfVar9[5] + pfVar3[5];
  pfVar4[6] = pfVar9[6] + pfVar3[6];
  pfVar4[7] = pfVar9[7] + pfVar3[7];
  lVar8 = 0;
  puVar2 = *(uint64_t **)(p + 0x40);
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  do {
    lVar5 = *(longlong *)(p + 0x40);
    lVar11 = 0;
    pfVar9 = (float *)(lVar8 + lVar5);
    fVar13 = *pfVar9;
    fVar14 = pfVar9[1];
    fVar15 = pfVar9[2];
    fVar16 = pfVar9[3];
    lVar12 = 2;
    lVar10 = lVar8;
    do {
      fVar1 = *(float *)(*(longlong *)(p + 0x88) + lVar10);
      lVar10 = lVar10 + 4;
      pfVar9 = (float *)(lVar11 + *(longlong *)(p + 0x90));
      lVar11 = lVar11 + 0x10;
      fVar13 = fVar13 + *pfVar9 * fVar1;
      fVar14 = fVar14 + pfVar9[1] * fVar1;
      fVar15 = fVar15 + pfVar9[2] * fVar1;
      fVar16 = fVar16 + pfVar9[3] * fVar1;
      pfVar9 = (float *)(lVar8 + lVar5);
      *pfVar9 = fVar13;
      pfVar9[1] = fVar14;
      pfVar9[2] = fVar15;
      pfVar9[3] = fVar16;
      lVar12 = lVar12 + -1;
    } while (lVar12 != 0);
    lVar8 = lVar8 + 0x10;
  } while (lVar8 < 0x20);
  puVar2 = *(uint64_t **)(p + 0x48);
  lVar8 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  do {
    lVar5 = *(longlong *)(p + 0x48);
    lVar11 = 0;
    pfVar9 = (float *)(lVar8 + lVar5);
    fVar13 = *pfVar9;
    fVar14 = pfVar9[1];
    fVar15 = pfVar9[2];
    fVar16 = pfVar9[3];
    lVar12 = 2;
    lVar10 = lVar8;
    do {
      fVar1 = *(float *)(*(longlong *)(p + 0x88) + lVar10);
      lVar10 = lVar10 + 4;
      pfVar9 = (float *)(lVar11 + *(longlong *)(p + 8));
      lVar11 = lVar11 + 0x10;
      fVar13 = fVar13 + *pfVar9 * fVar1;
      fVar14 = fVar14 + pfVar9[1] * fVar1;
      fVar15 = fVar15 + pfVar9[2] * fVar1;
      fVar16 = fVar16 + pfVar9[3] * fVar1;
      pfVar9 = (float *)(lVar8 + lVar5);
      *pfVar9 = fVar13;
      pfVar9[1] = fVar14;
      pfVar9[2] = fVar15;
      pfVar9[3] = fVar16;
      lVar12 = lVar12 + -1;
    } while (lVar12 != 0);
    lVar8 = lVar8 + 0x10;
  } while (lVar8 < 0x20);
  pfVar9 = *(float **)(p + 0x18);
  pfVar3 = *(float **)(p + 0x30);
  **(float **)(p + 0x50) =
       *pfVar9 * *pfVar3 + pfVar9[2] * pfVar3[2] + pfVar9[1] * pfVar3[1] + pfVar9[3] * pfVar3[3];
  pfVar9 = *(float **)(p + 0x28);
  pfVar3 = *(float **)(p + 0x50);
  *pfVar3 = *pfVar9 + *pfVar3;
  pfVar3[1] = pfVar9[1] + pfVar3[1];
  pfVar3[2] = pfVar9[2] + pfVar3[2];
  pfVar3[3] = pfVar9[3] + pfVar3[3];
  return;
}
void Champ_2775450(longlong p)
{
  longlong lVar1;
  float uVar2;
  float fVar3;
  uint uVar4;
  longlong lVar5;
  int iVar6;
  int iVar7;
  longlong lVar8;
  int iVar9;
  longlong lVar10;
  int iVar11;
  longlong lVar12;
  longlong lVar13;
  float fVar14;
  float fVar15;
  int aiStackX_10 [6];
  uVar4 = _DAT_183650d40;
  fVar3 = _DAT_183650ce8;
  lVar12 = 0;
  iVar6 = -1;
  iVar7 = -1;
  lVar8 = -1;
  aiStackX_10[0] = 0;
  aiStackX_10[1] = 0;
  lVar13 = 0;
  while( true ) {
    fVar15 = 0.0;
    iVar11 = 0;
    lVar10 = 0;
    do {
      if (*(int *)((longlong)aiStackX_10 + lVar10) != 1) {
        iVar9 = 0;
        lVar5 = 0;
        do {
          if (aiStackX_10[lVar5] == 0) {
            fVar14 = hfFloat(*(uint *)(*(longlong *)p + (lVar5 + lVar10) * 4) & uVar4);
            if (fVar15 <= fVar14) {
              lVar8 = lVar5;
              iVar7 = iVar11;
              iVar6 = iVar9;
              fVar15 = fVar14;
            }
          }
          else if (1 < aiStackX_10[lVar5]) {
            return;
          }
          iVar9 = iVar9 + 1;
          lVar5 = lVar5 + 1;
        } while (iVar9 < 2);
      }
      iVar11 = iVar11 + 1;
      lVar10 = lVar10 + 4;
    } while (iVar11 < 2);
    aiStackX_10[lVar8] = aiStackX_10[lVar8] + 1;
    if (iVar7 != iVar6) {
      lVar10 = *(longlong *)p;
      lVar5 = (longlong)iVar7;
      uVar2 = *(float *)(lVar10 + lVar5 * 0x10);
      *(float *)(lVar10 + lVar5 * 0x10) = *(float *)(lVar10 + lVar8 * 0x10);
      *(float *)(lVar10 + lVar8 * 0x10) = uVar2;
      lVar10 = *(longlong *)p;
      uVar2 = *(float *)(lVar10 + 4 + lVar5 * 0x10);
      *(float *)(lVar10 + 4 + lVar5 * 0x10) = *(float *)(lVar10 + 4 + lVar8 * 0x10);
      *(float *)(lVar10 + 4 + lVar8 * 0x10) = uVar2;
    }
    lVar10 = *(longlong *)p;
    *(int *)((longlong)aiStackX_10 + lVar13 + 0x10) = iVar7;
    *(int *)((longlong)aiStackX_10 + lVar13 + 8) = iVar6;
    fVar15 = *(float *)(lVar10 + lVar8 * 0x14);
    if (fVar15 == 0.0) break;
    *(float *)(lVar10 + lVar8 * 0x14) = hfFloat(0x3f800000u);
    lVar5 = 0;
    fVar15 = fVar3 / fVar15;
    lVar10 = 0;
    *(float *)(*(longlong *)p + lVar8 * 0x10) = fVar15 * *(float *)(*(longlong *)p + lVar8 * 0x10);
    *(float *)(*(longlong *)p + 4 + lVar8 * 0x10) =
         fVar15 * *(float *)(*(longlong *)p + 4 + lVar8 * 0x10);
    do {
      if (lVar5 != lVar8) {
        lVar1 = lVar8 * 4 + lVar10;
        fVar15 = *(float *)(lVar1 + *(longlong *)p);
        *(float *)(lVar1 + *(longlong *)p) = 0;
        lVar1 = *(longlong *)p;
        *(float *)(lVar1 + lVar10) =
             *(float *)(lVar1 + lVar10) - fVar15 * *(float *)(lVar1 + lVar8 * 0x10);
        lVar1 = *(longlong *)p;
        *(float *)(lVar1 + 4 + lVar10) =
             *(float *)(lVar1 + 4 + lVar10) - fVar15 * *(float *)(lVar1 + 4 + lVar8 * 0x10);
      }
      lVar5 = lVar5 + 1;
      lVar10 = lVar10 + 0x10;
    } while (lVar10 < 0x20);
    lVar13 = lVar13 + 4;
    if (7 < lVar13) {
      do {
        iVar7 = *(int *)((longlong)aiStackX_10 + lVar12 + 0xc);
        lVar8 = (longlong)iVar7;
        iVar6 = *(int *)((longlong)aiStackX_10 + lVar12 + 0x14);
        lVar13 = (longlong)iVar6;
        if (iVar6 != iVar7) {
          lVar10 = *(longlong *)p;
          uVar2 = *(float *)(lVar10 + lVar13 * 4);
          *(float *)(lVar10 + lVar13 * 4) = *(float *)(lVar10 + lVar8 * 4);
          *(float *)(lVar10 + lVar8 * 4) = uVar2;
          lVar10 = *(longlong *)p;
          uVar2 = *(float *)(lVar10 + 0x10 + lVar13 * 4);
          *(float *)(lVar10 + 0x10 + lVar13 * 4) = *(float *)(lVar10 + 0x10 + lVar8 * 4);
          *(float *)(lVar10 + 0x10 + lVar8 * 4) = uVar2;
        }
        lVar12 = lVar12 + -4;
      } while (-5 < lVar12);
      return;
    }
  }
  return;
}
void Champ_1ff9480(float *b,float *a,float low,float high,float gain,float rate)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  fVar4 = high * _DAT_18365dc4c;
  fVar3 = low * _DAT_18365dc4c * gain;
  fVar2 = rate + rate;
  fVar1 = _DAT_183650ce8 / (fVar2 + fVar4);
  *b = (fVar2 * gain + fVar3) * fVar1;
  b[1] = (fVar3 - fVar2 * gain) * fVar1;
  *a = (fVar4 - fVar2) * fVar1;
  return;
}inline const double _DAT_183658c68=[](){const uint64_t w=4621819117588971520ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_18365daec=hfFloat(1008981770u);
inline const float _DAT_1839a9b90=hfFloat(1065185444u);
inline const float _DAT_183c96e50=hfFloat(1363993622u);
inline const float _DAT_183e04ed8=hfFloat(1075419546u);
inline const float _DAT_183fa731c=hfFloat(1193033728u);
inline const float _DAT_1840262e4=hfFloat(1399379109u);
inline const float _DAT_1840f32fc=hfFloat(1117178852u);
inline const float _DAT_184bc7bf4=hfFloat(1032298767u);
inline const double _DAT_184bc7bf8=[](){const uint64_t w=4588807732320345784ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_184bc7c08=hfFloat(1129628693u);
inline const float _DAT_184bc7c0c=hfFloat(1137809818u);
inline const float _DAT_184bc7c10=hfFloat(1235403434u);
inline const float _DAT_184bc7c14=hfFloat(1342093439u);
inline const float _DAT_184bc7c18=hfFloat(1348437110u);
inline const float _DAT_184bc7c1c=hfFloat(1360331513u);
inline const float _DAT_184bc7c20=hfFloat(1476947097u);
inline const float _DAT_184bc7c24=hfFloat(1515530671u);
inline const float _DAT_184bc7c28=hfFloat(1527651274u);
inline const float _DAT_184bc7c2c=hfFloat(1694991992u);
inline const float _DAT_184bc7c30=hfFloat(1733542428u);
inline const float _DAT_184bc7c34=hfFloat(1862352697u);
inline const float _DAT_184bc7c38=hfFloat(1862352698u);
inline const float _DAT_184bc7c3c=hfFloat(1900671690u);
inline const double _DAT_184bc7c48=[](){const uint64_t w=13812179769175121592ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_184bc7c58=hfFloat(3277112341u);
inline const float _DAT_184bc7c5c=hfFloat(3382887082u);
inline const float _DAT_184bc7c60=hfFloat(3471731496u);
inline const float _DAT_184bc7c64=hfFloat(3489577087u);
inline const float _DAT_185857fd8=hfFloat(1120403457u);
void Deluxe57_29f6ce0(longlong p,float value);
void Deluxe57_29f6d20(longlong p,float value);
void Deluxe57_29f6d60(longlong p,uint8_t value);
void Deluxe57_29f6dc0(longlong p,uint8_t value);
void Deluxe57_29f6e10(longlong p,float value);
void Deluxe57_29f6e30(longlong p,float value);
void Deluxe57_29f6e50(longlong p,float value);
void Deluxe57_29f6e70(longlong p,float value);
void Deluxe57_29f6eb0(longlong p,float value);
void Deluxe57_29f6640(longlong p,float *input,float *output,uint frames);
void Deluxe57_29f60f0(longlong p,float *input,float *output,uint frames);
void Deluxe57_29f6c10(longlong p);
void Deluxe57_29f6ee0(longlong p);
void Deluxe57_29f6fc0(longlong p);
void Deluxe57_29f79e0(longlong p);
void Deluxe57_2b929c0(longlong *model,longlong input,float *output,int frames);
void Deluxe57_2788a60(longlong p);
void Deluxe57_29f6ce0(longlong p,float value)
{
  float fVar1;
  if (*(float *)(p + 0xc) == value) {
    return;
  }
  fVar1 = _DAT_18365daec;
  if ((_DAT_18365daec < value) && (fVar1 = _DAT_1839a9b90, value <= _DAT_1839a9b90)) {
    fVar1 = value;
  }
  *(float *)(p + 0xc) = fVar1;
  Deluxe57_29f6fc0(ha(p));
  return;
}
void Deluxe57_29f6d20(longlong p,float value)
{
  float fVar1;
  if (*(float *)(p + 0x10) == value) {
    return;
  }
  fVar1 = _DAT_18365daec;
  if ((_DAT_18365daec < value) && (fVar1 = _DAT_1839a9b90, value <= _DAT_1839a9b90)) {
    fVar1 = value;
  }
  *(float *)(p + 0x10) = fVar1;
  Deluxe57_29f6fc0(ha(p));
  return;
}
void Deluxe57_29f6d60(longlong p,uint8_t value)
{
  if ((*(uint8_t *)(p + 0x18) != value) && (*(uint8_t *)(p + 0x18) = value, value != '\0')) {
    NumericOSReset(ha(p + 0x110));
    NumericOSReset(ha(p + 0x130));
    NumericOSReset(ha(p + 0x150));
    NumericOSReset(ha(p + 0x170));
  }
  return;
}
void Deluxe57_29f6dc0(longlong p,uint8_t value)
{
  if (*(uint8_t *)(p + 0x19) != value) {
    *(uint8_t *)(p + 0x19) = value;
    Deluxe57_29f79e0(ha(p));
    if (*(char *)(p + 0x19) != '\0') {
      ChampReset2(ha(p + 0x1a0));
      ChampReset2(ha(p + 0x1b0));
      return;
    }
  }
  return;
}
void Deluxe57_29f6e10(longlong p,float value)
{
  *(float *)(p + 0x318) = value * _DAT_184bc7c0c;
  return;
}
void Deluxe57_29f6e30(longlong p,float value)
{
  *(float *)(p + 0x31c) = value * _DAT_18365dd00;
  return;
}
void Deluxe57_29f6e50(longlong p,float value)
{
  *(float *)(p + 800) = value * _DAT_18365dd00;
  return;
}
void Deluxe57_29f6e70(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x334) = fVar1 * _DAT_183672bfc * _DAT_18365db34;
  return;
}
void Deluxe57_29f6eb0(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x338) = fVar1 * _DAT_184bc7bf4;
  return;
}
void Deluxe57_29f6640(longlong p,float *input,float *output,uint frames)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float *pfVar5;
  ulonglong uVar6;
  uint uVar7;
  float *pfVar8;
  uint uVar9;
  float fVar10;
  uint auStackX_20 [2];
  fVar10 = nativeDecibels(*(float *)(p + 0x14));
  uVar9 = (int)frames >> 2;
  if (0 < (int)uVar9) {
    uVar6 = (ulonglong)uVar9;
    pfVar5 = input;
    pfVar8 = output;
    do {
      fVar1 = *pfVar5;
      fVar2 = pfVar5[1];
      fVar3 = pfVar5[2];
      fVar4 = pfVar5[3];
      pfVar5 = pfVar5 + 4;
      *pfVar8 = fVar1 * fVar10;
      pfVar8[1] = fVar2 * fVar10;
      pfVar8[2] = fVar3 * fVar10;
      pfVar8[3] = fVar4 * fVar10;
      uVar6 = uVar6 - 1;
      pfVar8 = pfVar8 + 4;
    } while (uVar6 != 0);
  }
  uVar7 = frames & 3;
  if (uVar7 != 1) {
    if (uVar7 != 2) {
      if (uVar7 != 3) goto LAB_1829f66ec;
      output[(longlong)(int)frames + -3] = fVar10 * input[(longlong)(int)frames + -3];
    }
    output[(longlong)(int)frames + -2] = fVar10 * input[(longlong)(int)frames + -2];
  }
  output[(longlong)(int)frames + -1] = fVar10 * input[(longlong)(int)frames + -1];
LAB_1829f66ec:
  FUN_181ff5540(ha(p + 0x1c),ha(output),ha(output),frames);
  FUN_181ff5540(ha(p + 0x2c),ha(output),ha(output),frames);
  if (*(char *)(p + 0x18) == '\0') {
    DS1_21c1010(ha(p + 0x40),hp<float>(output),hp<float>(output),frames);
  }
  else {
    auStackX_20[0] = frames;
    SD1_28bca70(ha(p + 0x110),hp<float>(output),hp<float>(*(float **)(p + 400)),hp<uint>(auStackX_20));
    DS1_21c1010(ha(p + 0x40),hp<float>(*(float **)(p + 400)),hp<float>(*(float **)(p + 400)),auStackX_20[0]);
    SD1_28bcc00(ha(p + 0x130),hp<float>(*(float **)(p + 400)),hp<float>(output),hp<uint>(auStackX_20));
  }
  Deluxe57_2b929c0(hp<longlong>((longlong *)(p + 0x68)),ha(output),hp<float>(output),frames);
  FUN_181ff5540(ha(p + 200),ha(output),ha(output),frames);
  if (*(char *)(p + 0x18) == '\0') {
    DS1_21c1010(ha(p + 0xd8),hp<float>(output),hp<float>(output),frames);
  }
  else {
    auStackX_20[0] = frames;
    SD1_28bca70(ha(p + 0x150),hp<float>(output),hp<float>(*(float **)(p + 400)),hp<uint>(auStackX_20));
    DS1_21c1010(ha(p + 0xd8),hp<float>(*(float **)(p + 400)),hp<float>(*(float **)(p + 400)),auStackX_20[0]);
    SD1_28bcc00(ha(p + 0x170),hp<float>(*(float **)(p + 400)),hp<float>(output),hp<uint>(auStackX_20));
  }
  FUN_181ff5540(ha(p + 0x100),ha(output),ha(output),frames);
  fVar10 = _DAT_185857fd8;
  if (0 < (int)uVar9) {
    uVar6 = (ulonglong)uVar9;
    pfVar5 = output;
    do {
      *pfVar5 = fVar10 * *pfVar5;
      pfVar5[1] = fVar10 * pfVar5[1];
      pfVar5[2] = fVar10 * pfVar5[2];
      pfVar5[3] = fVar10 * pfVar5[3];
      uVar6 = uVar6 - 1;
      pfVar5 = pfVar5 + 4;
    } while (uVar6 != 0);
  }
  if (uVar7 != 1) {
    if (uVar7 != 2) {
      if (uVar7 != 3) {
        return;
      }
      output[(longlong)(int)frames + -3] = fVar10 * output[(longlong)(int)frames + -3];
    }
    output[(longlong)(int)frames + -2] = fVar10 * output[(longlong)(int)frames + -2];
  }
  output[(longlong)(int)frames + -1] = fVar10 * output[(longlong)(int)frames + -1];
  return;
}
void Deluxe57_29f60f0(longlong p,float *input,float *output,uint frames)
{
alignas(32)std::array<unsigned char,320>nativeStack{};

  float fVar1;
  float *pfVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  uint uVar6;
  int iVar7;
  longlong lVar8;
  float *pfVar9;
  float *pfVar10;
  uint uVar11;
  ulonglong uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  int iVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
auto*auStack_120=reinterpret_cast<uint*>(nativeStack.data()+0);
  float *pfStack_118;
auto*afStack_100=reinterpret_cast<float*>(nativeStack.data()+32);
auto&uStack_e0=*reinterpret_cast<ulonglong*>(nativeStack.data()+64);
  fVar18 = *(float *)(p + 0x334) / _DAT_185857fd8;
  uVar15 = (int)frames >> 2;
  if (0 < (int)uVar15) {
    uVar12 = (ulonglong)uVar15;
    pfVar9 = input;
    pfVar10 = output;
    do {
      fVar1 = *pfVar9;
      fVar19 = pfVar9[1];
      fVar20 = pfVar9[2];
      fVar17 = pfVar9[3];
      pfVar9 = pfVar9 + 4;
      *pfVar10 = fVar1 * fVar18;
      pfVar10[1] = fVar19 * fVar18;
      pfVar10[2] = fVar20 * fVar18;
      pfVar10[3] = fVar17 * fVar18;
      uVar12 = uVar12 - 1;
      pfVar10 = pfVar10 + 4;
    } while (uVar12 != 0);
  }
  uVar13 = frames & 3;
  if (uVar13 == 1) {
LAB_1829f61e1:
    output[(longlong)(int)frames + -1] = fVar18 * input[(longlong)(int)frames + -1];
  }
  else {
    if (uVar13 == 2) {
LAB_1829f61d0:
      output[(longlong)(int)frames + -2] = fVar18 * input[(longlong)(int)frames + -2];
      goto LAB_1829f61e1;
    }
    if (uVar13 == 3) {
      output[(longlong)(int)frames + -3] = fVar18 * input[(longlong)(int)frames + -3];
      goto LAB_1829f61d0;
    }
  }
  pfVar9 = output;
  auStack_120[0] = frames;
  pfStack_118 = output;
  if (*(char *)(p + 0x19) != '\0') {
    pfVar9 = *(float **)(p + 400);
    pfStack_118 = pfVar9;
    ChampUp2(ha(p + 0x1a0),output,pfVar9,auStack_120);
  }
  fVar18 = _DAT_183650ce8;
  iVar16 = 0;
  afStack_100[0] = 0.0;
  afStack_100[1] = 0.0;
  afStack_100[2] = 0.0;
  afStack_100[3] = 0.0;
  if (0 < (int)auStack_120[0]) {
    do {
      ChampPowerLookup(ha(p + 0x1c0),*pfVar9,**(float **)(p + 0x2a8),(*(float **)(p + 0x2a8))[1],
                    afStack_100);
      *pfVar9 = afStack_100[0];
      pfVar10 = *(float **)(p + 0x298);
      pfVar2 = *(float **)(p + 0x290);
      pfVar3 = *(float **)(p + 0x2b0);
      fVar22 = afStack_100[1] * *(float *)(p + 0x31c);
      fVar1 = *(float *)(p + 0x318);
      fVar23 = afStack_100[2] * *(float *)(p + 800);
      pfVar4 = *(float **)(p + 0x310);
      fVar19 = **(float **)(p + 0x2c0);
      fVar20 = (*(float **)(p + 0x2a8))[1];
      fVar17 = **(float **)(p + 0x2a8);
      pfVar5 = *(float **)(p + 0x270);
      fVar21 =((fVar22 + pfVar3[1]) * pfVar10[1] + (fVar1 + *pfVar3) * *pfVar10 + (fVar23 + pfVar3[2]) * pfVar10[2]) + (fVar20 * pfVar2[1] + fVar17 * *pfVar2) + (fVar19 * **(float **)(p + 0x280));
      fVar20 =((fVar1 + *pfVar3) * pfVar10[4] + (fVar22 + pfVar3[1]) * pfVar10[5] + (fVar23 + pfVar3[2]) * pfVar10[6]) + (fVar17 * pfVar2[4] + fVar20 * pfVar2[5]) + (fVar19 * (*(float **)(p + 0x280))[1]);
      fVar19 =(fVar22 * pfVar5[1] + fVar1 * *pfVar5 + fVar23 * pfVar5[2]) + (fVar20 * (*(float **)(p + 0x268))[1] + fVar21 * **(float **)(p + 0x268));
      if (*pfVar4 < fVar19) {
        iVar7 = *(int *)(p + 0x2f0);
        uVar12 = (ulonglong)iVar7;
        if (fVar19 < pfVar4[uVar12 * 3]) {
          uVar14 = 0;
          while (1 < iVar7) {
            uVar11 = (int)((uint)uVar12 + uVar14) >> 1;
            uVar6 = uVar11;
            if (pfVar4[(longlong)(int)uVar11 * 3] <= fVar19) {
              uVar6 = (uint)uVar12;
              uVar14 = uVar11;
            }
            uVar12 = (ulonglong)uVar6;
            iVar7 = uVar6 - uVar14;
          }
          lVar8 = (longlong)(int)uVar14;
          fVar17 = (fVar19 - pfVar4[lVar8 * 3]) / (pfVar4[lVar8 * 3 + 3] - pfVar4[lVar8 * 3]);
          fVar17 = (fVar18 - fVar17) * pfVar4[lVar8 * 3 + 1] + fVar17 * pfVar4[lVar8 * 3 + 4];
        }
        else {
          fVar17 = (fVar19 - pfVar4[uVar12 * 3]) * *(float *)(p + 0x300) + pfVar4[uVar12 * 3 + 1];
        }
      }
      else {
        fVar17 = (fVar19 - *pfVar4) * *(float *)(p + 0x2fc) + pfVar4[1];
      }
      **(float **)(p + 0x2c0) = fVar17;
      iVar16 = iVar16 + 1;
      pfVar9 = pfVar9 + 1;
      **(float **)(p + 0x2a8) = **(float **)(p + 0x2c0) * **(float **)(p + 0x280) + fVar21;
      *(float *)(*(longlong *)(p + 0x2a8) + 4) =
           *(float *)(*(longlong *)(p + 0x280) + 4) * **(float **)(p + 0x2c0) + fVar20;
      **(float **)(p + 0x2b8) = **(float **)(p + 0x2c0) * **(float **)(p + 0x2a0) + fVar19;
      **(float **)(p + 0x2b0) = fVar1;
      *(float *)(*(longlong *)(p + 0x2b0) + 4) = fVar22;
      *(float *)(*(longlong *)(p + 0x2b0) + 8) = fVar23;
    } while (iVar16 < (int)auStack_120[0]);
  }
  if (*(char *)(p + 0x19) != '\0') {
    ChampDown2(ha(p + 0x1b0),pfStack_118,output,auStack_120);
  }
  FUN_181ff5540(ha(p + 0x324),ha(output),ha(output),frames);
  fVar18 = *(float *)(p + 0x338);
  if (0 < (int)uVar15) {
    uVar12 = (ulonglong)uVar15;
    pfVar9 = output;
    do {
      *pfVar9 = fVar18 * *pfVar9;
      pfVar9[1] = fVar18 * pfVar9[1];
      pfVar9[2] = fVar18 * pfVar9[2];
      pfVar9[3] = fVar18 * pfVar9[3];
      uVar12 = uVar12 - 1;
      pfVar9 = pfVar9 + 4;
    } while (uVar12 != 0);
  }
  if (uVar13 != 1) {
    if (uVar13 != 2) {
      if (uVar13 != 3) goto LAB_1829f65e4;
      output[(longlong)(int)frames + -3] = fVar18 * output[(longlong)(int)frames + -3];
    }
    output[(longlong)(int)frames + -2] = fVar18 * output[(longlong)(int)frames + -2];
  }
  output[(longlong)(int)frames + -1] = fVar18 * output[(longlong)(int)frames + -1];
LAB_1829f65e4:
  return;
}
void Deluxe57_29f6c10(longlong p)
{
  uint64_t *puVar1;
  NumericFirstReset(ha(p + 0x1c));
  NumericOSReset(ha(p + 0x110));
  NumericOSReset(ha(p + 0x130));
  puVar1 = *(uint64_t **)(p + 0x88);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  NumericFirstReset(ha(p + 0x2c));
  NumericFirstReset(ha(p + 200));
  NumericOSReset(ha(p + 0x150));
  NumericOSReset(ha(p + 0x170));
  NumericFirstReset(ha(p + 0x100));
  ChampReset2(ha(p + 0x1a0));
  ChampReset2(ha(p + 0x1b0));
  *(float *)(p + 0x330) = 0;
  return;
}
void Deluxe57_29f6ee0(longlong p)
{
  float c1;
  double dVar1;
  float d0;
  float afStackX_8 [2];
  float afStackX_10 [6];
  c1 = nativeDecibels(_DAT_183e04ed8);
  dVar1 = reyfx_pow(_DAT_183658c68,_DAT_184bc7bf8);
  d0 = (float)dVar1 * _DAT_1840f32fc;
  dVar1 = reyfx_pow(_DAT_183658c68,_DAT_184bc7c48);
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),(float)dVar1 * _DAT_1840f32fc * c1,c1,d0,_DAT_183650ce8,
                     *(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x1c),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void Deluxe57_29f6fc0(longlong p)
{
  uint8_t (*pauVar1) [16];
  double *pdVar2;
  ulonglong *puVar3;
  ulonglong uVar4;
  double *pdVar5;
  ulonglong uVar6;
  longlong lVar7;
  double *pdVar8;
  uint64_t *puVar9;
  uint64_t *puVar10;
  double dVar17;
  double dVar30;
  double dVar31;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double *pdVar40;
  double *pdVar41;
  double *pdVar42;
  uint64_t uVar43;
  float fVar44;
  double *pdVar45;
  uint8_t (*pauVar46) [16];
  ulonglong uVar47;
  longlong lVar48;
  longlong lVar49;
  longlong lVar50;
  longlong lVar51;
  longlong lVar52;
  longlong lVar53;
  float fVar54;
  float fVar55;
  float fVar56;
  float fVar57;
  float fVar58;
  float fVar59;
  float fVar60;
  float fVar61;
  float fVar62;
  float fVar63;
  float fVar64;
  float fVar65;
  float fVar66;
  float fVar67;
  float fVar68;
  float fVar69;
  float fVar70;
  float fVar71;
  float fVar72;
  float fVar73;
  float fVar74;
  fVar63 = _DAT_183c96d10;
  fVar54 = reyfx_powf(*(float *)(p + 0xc),_DAT_183c96d10);
  fVar55 = reyfx_powf(*(float *)(p + 0x10),fVar63);
  fVar60 = _DAT_184bc7c24;
  fVar59 = _DAT_184bc7c20;
  puVar10 = *(uint64_t **)(p + 0x68);
  puVar3 = (ulonglong *)(p + 0x68);
  fVar56 = fVar55 * fVar55;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10[4] = 0;
  puVar10[5] = 0;
  puVar10[6] = 0;
  puVar10[7] = 0;
  puVar10[8] = 0;
  puVar10[9] = 0;
  puVar10[10] = 0;
  puVar10[0xb] = 0;
  puVar10[0xc] = 0;
  puVar10[0xd] = 0;
  puVar10[0xe] = 0;
  puVar10[0xf] = 0;
  puVar10[0x10] = 0;
  puVar10[0x11] = 0;
  puVar10[0x12] = 0;
  puVar10[0x13] = 0;
  puVar10[0x14] = 0;
  puVar10[0x15] = 0;
  puVar10[0x16] = 0;
  puVar10[0x17] = 0;
  puVar10[0x18] = 0;
  puVar10[0x19] = 0;
  puVar10[0x1a] = 0;
  puVar10[0x1b] = 0;
  puVar10[0x1c] = 0;
  puVar10[0x1d] = 0;
  puVar10 = *(uint64_t **)(p + 0x70);
  fVar66 = fVar54 * fVar54;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10[4] = 0;
  puVar10[5] = 0;
  puVar10 = *(uint64_t **)(p + 0x78);
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10[4] = 0;
  puVar10[5] = 0;
  puVar10 = *(uint64_t **)(p + 0x80);
  *puVar10 = 0;
  puVar10[1] = 0;
  fVar44 = _DAT_184bc7c5c;
  fVar58 = _DAT_184bc7c1c;
  fVar63 = _DAT_184bc7c18;
  fVar61 = ((((fVar59 - fVar66 * fVar59) - fVar66 * fVar60) - fVar55 * fVar59) + fVar54 * fVar59 +
            fVar54 * fVar60 + fVar55 * fVar60 * fVar66) - fVar55 * fVar60 * fVar54;
  fVar67 = fVar55 * _DAT_1840262e4;
  fVar71 = fVar66 * _DAT_1840262e4;
  fVar68 = fVar54 * _DAT_1840262e4;
  fVar62 = fVar55 * _DAT_184bc7c18;
  fVar65 = fVar66 * _DAT_184bc7c18;
  fVar60 = fVar54 * _DAT_184bc7c18;
  fVar72 = fVar66 * _DAT_184bc7c1c;
  fVar70 = fVar55 * _DAT_184bc7c1c;
  fVar69 = fVar54 * _DAT_184bc7c1c;
  *(double *)*puVar3 =
       (double)((((((((_DAT_183c96e50 - fVar72) - fVar65) - fVar71) - fVar70) - fVar62) + fVar69 +
                  fVar60 + fVar68 + fVar67 * fVar66) - fVar67 * fVar54) * (_DAT_184bc7c5c / fVar61))
  ;
  fVar57 = ((fVar60 - fVar65) + fVar63) - fVar62;
  *(double *)(*puVar3 + 8) = (double)((fVar57 * fVar44) / fVar61);
  fVar59 = _DAT_183c96e30;
  fVar63 = (fVar62 * fVar54 + ((fVar65 - fVar60) - fVar60)) * _DAT_184bc7c10;
  *(double *)(*puVar3 + 0x10) = (double)(((fVar65 - fVar60) * _DAT_184bc7c10) / fVar61);
  *(uint64_t *)(*puVar3 + 0x18) = 0;
  fVar65 = fVar66 * fVar59;
  fVar64 = fVar54 * fVar59;
  *(double *)(*puVar3 + 0x20) = (double)(fVar63 / fVar61);
  fVar63 = _DAT_18365dcd4;
  fVar62 = ((fVar64 - fVar65) + fVar59) - fVar55 * fVar59;
  fVar74 = ((((fVar58 - fVar72) - fVar71) - fVar70) + fVar69 + fVar68 + fVar67 * fVar66) -
           fVar67 * fVar54;
  dVar30 = (double)((fVar62 * _DAT_183c96f78) / fVar74);
  *(double *)(*puVar3 + 0x30) = dVar30;
  *(double *)(*puVar3 + 0x38) = dVar30;
  fVar68 = fVar65 - fVar64;
  *(double *)(*puVar3 + 0x40) = (double)((fVar68 * fVar63) / fVar74);
  fVar60 = fVar68 * _DAT_183c96e4c;
  *(uint64_t *)(*puVar3 + 0x48) = 0;
  fVar44 = _DAT_184bc7c60;
  fVar58 = _DAT_183fa731c;
  *(double *)(*puVar3 + 0x50) =
       (double)(((fVar55 * fVar59 * fVar54 + (fVar68 - fVar64)) * fVar63) / fVar74);
  dVar30 = (double)(fVar60 / fVar74);
  *(double *)(*puVar3 + 0x60) = dVar30;
  *(double *)(*puVar3 + 0x68) = dVar30;
  *(double *)(*puVar3 + 0x70) = (double)((((fVar64 - fVar65) + fVar58) * fVar44) / fVar74);
  *(uint64_t *)(*puVar3 + 0x78) = 0;
  *(double *)(*puVar3 + 0x80) =
       (double)(((((fVar58 - fVar65) - fVar54 * fVar58) + fVar64) * fVar44) / fVar74);
  fVar58 = _DAT_184bc7c58 / fVar55;
  *(uint64_t *)(*puVar3 + 0x90) = 0;
  *(uint64_t *)(*puVar3 + 0x98) = 0;
  *(uint64_t *)(*puVar3 + 0xa0) = 0;
  fVar60 = _DAT_184bc7c30;
  fVar64 = fVar55 * _DAT_184bc7c3c;
  fVar65 = _DAT_184bc7c08 / fVar55;
  fVar69 = fVar55 * _DAT_184bc7c38;
  *(double *)(*puVar3 + 0xa8) = (double)fVar58;
  *(double *)(*puVar3 + 0xb0) = (double)fVar65;
  fVar58 = _DAT_184bc7c2c;
  fVar71 = fVar55 * fVar60 * fVar66;
  fVar72 = fVar55 * fVar60 * fVar54;
  fVar70 = fVar56 * fVar60 * fVar54;
  fVar73 = ((fVar72 - fVar70) - fVar71) + fVar72;
  fVar64 = ((((((fVar56 * _DAT_184bc7c3c * fVar54 - fVar56 * _DAT_184bc7c3c * fVar66) +
               fVar64 * fVar66) - fVar64 * fVar54) + fVar56 * _DAT_184bc7c34) -
            fVar55 * _DAT_184bc7c34) + fVar69 * fVar66) - fVar69 * fVar54;
  fVar59 = fVar55 * _DAT_184bc7c28 * fVar59;
  fVar65 = fVar54 * _DAT_184bc7c2c;
  dVar30 = (double)((fVar73 * _DAT_184bc7c14) / fVar64);
  *(double *)(*puVar3 + 0xc0) = dVar30;
  *(double *)(*puVar3 + 200) = dVar30;
  *(double *)(*puVar3 + 0xd0) =
       (double)(((((fVar67 * _DAT_1840262e4 * fVar54 - fVar67 * _DAT_1840262e4 * fVar66) -
                  fVar59 * fVar54) + fVar59) * _DAT_184bc7c14) / fVar64);
  fVar59 = _DAT_184bc7c64;
  fVar55 = fVar55 * fVar58;
  fVar73 = fVar73 * _DAT_184bc7c64;
  *(double *)(*puVar3 + 0xd8) =
       (double)(((((((((fVar54 * fVar60 + fVar65) - fVar66 * fVar58) - fVar66 * fVar60) + fVar58) -
                   fVar72) + fVar71) - fVar55) * _DAT_184bc7c64) / fVar64);
  *(double *)(*puVar3 + 0xe0) =
       (double)(((((((((((((((((fVar70 - fVar56 * fVar60 * fVar66) + fVar71) - fVar72) + fVar70 +
                            fVar56 * fVar58) - fVar72) - fVar55) + fVar56 * fVar58) - fVar55) +
                       fVar55 * fVar66) - fVar55 * fVar54) + fVar66 * fVar60) - fVar54 * fVar60) +
                   fVar55 * fVar54) - fVar58) + fVar66 * fVar58) - fVar65) * (fVar59 / fVar64));
  **(double **)(p + 0x70) = (double)((fVar57 * _DAT_184bc7c10) / fVar61);
  *(double *)(*(longlong *)(p + 0x70) + 8) = (double)((fVar62 * fVar63) / fVar74);
  *(double *)(*(longlong *)(p + 0x70) + 0x10) = (double)((fVar68 * fVar44) / fVar74);
  *(uint64_t *)(*(longlong *)(p + 0x70) + 0x18) = 0;
  *(double *)(*(longlong *)(p + 0x70) + 0x20) = (double)(fVar73 / fVar64);
  **(uint64_t **)(p + 0x78) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x18) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x20) = 0x3ff0000000000000;
  **(uint64_t **)(p + 0x80) = 0;
  uVar47 = *puVar3;
  lVar52 = 0;
  uVar4 = *(ulonglong *)(p + 0xa8);
  dVar30 = _DAT_183650d00 / ((double)*(float *)(p + 4) + (double)*(float *)(p + 4));
  lVar53 = 0x18;
    lVar48 = 0;
  lVar49 = uVar47 - uVar4;
  lVar51 = (0x1aU - lVar48 >> 2) + 1;
  lVar50 = lVar48 + lVar51 * 4;
  pdVar45 = (double *)(uVar4 + 8 + lVar48 * 8);
  do {
    pdVar5 = pdVar45 + 4;
    pdVar45[-1] = dVar30 * *(double *)(lVar49 + -0x28 + (longlong)pdVar5);
    *pdVar45 = dVar30 * *(double *)((longlong)pdVar45 + lVar49);
    pdVar45[1] = dVar30 * *(double *)(lVar49 + -0x18 + (longlong)pdVar5);
    pdVar45[2] = dVar30 * *(double *)((longlong)pdVar45 + lVar49 + 0x10);
    lVar51 = lVar51 + -1;
    pdVar45 = pdVar5;
  } while (lVar51 != 0);
  if (lVar50 < 0x1e) {
    lVar48 = 0x1e - lVar50;
    pdVar45 = (double *)(uVar4 + lVar50 * 8);
    do {
      *pdVar45 = dVar30 * *(double *)((longlong)pdVar45 + (uVar47 - uVar4));
      lVar48 = lVar48 + -1;
      pdVar45 = pdVar45 + 1;
    } while (lVar48 != 0);
  }
  pdVar45 = *(double **)(p + 0x70);
  pdVar5 = *(double **)(p + 0xb0);
  *pdVar5 = dVar30 * *pdVar45;
  pdVar5[1] = dVar30 * pdVar45[1];
  pdVar5[2] = dVar30 * pdVar45[2];
  pdVar5[3] = dVar30 * pdVar45[3];
  pdVar5[4] = dVar30 * pdVar45[4];
  pdVar5[5] = dVar30 * pdVar45[5];
  uVar47 = *(ulonglong *)(p + 0xa0);
  uVar4 = *(ulonglong *)(p + 0xa8);
  uVar6 = *(ulonglong *)(p + 0x98);
  lVar48=0;lVar48=0;
  pdVar45 = (double *)(uVar4 + 8 + lVar48 * 8);
  lVar50 = uVar6 - uVar4;
  lVar49 = uVar47 - uVar4;
  lVar51 = (0x1aU - lVar48 >> 2) + 1;
  lVar48 = lVar48 + lVar51 * 4;
  do {
    *(double *)(lVar49 + -8 + (longlong)pdVar45) =
         *(double *)(lVar50 + -8 + (longlong)pdVar45) - pdVar45[-1];
    *(double *)(lVar49 + (longlong)pdVar45) = *(double *)(lVar50 + (longlong)pdVar45) - *pdVar45;
    *(double *)(lVar49 + 8 + (longlong)pdVar45) =
         *(double *)(lVar50 + 8 + (longlong)pdVar45) - pdVar45[1];
    *(double *)(lVar49 + 0x10 + (longlong)pdVar45) =
         *(double *)(lVar50 + 0x10 + (longlong)pdVar45) - pdVar45[2];
    pdVar45 = pdVar45 + 4;
    lVar51 = lVar51 + -1;
  } while (lVar51 != 0);
  if (lVar48 < 0x1e) {
    pdVar45 = (double *)(uVar4 + lVar48 * 8);
    lVar48 = 0x1e - lVar48;
    do {
      *(double *)((uVar47 - uVar4) + (longlong)pdVar45) =
           *(double *)((uVar6 - uVar4) + (longlong)pdVar45) - *pdVar45;
      pdVar45 = pdVar45 + 1;
      lVar48 = lVar48 + -1;
    } while (lVar48 != 0);
  }
  Deluxe57_2788a60(ha(p + 0xa0));
  puVar10 = *(uint64_t **)(p + 0xb8);
  lVar51 = 5;
  lVar50 = 0;
  lVar48 = 0;
  lVar49 = 5;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10[4] = 0;
  puVar10[5] = 0;
  pauVar46 = *(uint8_t (**) [16])(p + 0xb8);
  do {
    lVar7 = *(longlong *)(p + 0xa0);
    dVar30 = *(double *)(lVar50 + *(longlong *)(p + 0x78));
    lVar50 = lVar50 + 8;
    dVar17 = dVar30 * ((double *)(lVar48 + lVar7))[1] + *(double *)(*pauVar46 + 8);
    {const double packHi=dVar17,packLo=dVar30 * *(double *)(lVar48 + lVar7) + *(double *)*pauVar46;auto*packDst=reinterpret_cast<double*>(&(*pauVar46));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar45 = (double *)(lVar48 + 0x10 + lVar7);
    dVar17 = dVar30 * pdVar45[1] + *(double *)(pauVar46[1] + 8);
    {const double packHi=dVar17,packLo=dVar30 * *pdVar45 + *(double *)pauVar46[1];auto*packDst=reinterpret_cast<double*>(&(pauVar46[1]));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar45 = (double *)(lVar48 + 0x20 + lVar7);
    lVar48 = lVar48 + 0x30;
    dVar17 = pdVar45[1] * dVar30 + *(double *)(pauVar46[2] + 8);
    {const double packHi=dVar17,packLo=*pdVar45 * dVar30 + *(double *)pauVar46[2];auto*packDst=reinterpret_cast<double*>(&(pauVar46[2]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar49 = lVar49 + -1;
  } while (lVar49 != 0);
  uVar47 = *(ulonglong *)(p + 0xa8);
  uVar4 = *(ulonglong *)(p + 0x98);
    lVar53 = 0;
  lVar48 = uVar4 - uVar47;
  pdVar45 = (double *)(uVar47 + 8 + lVar53 * 8);
  lVar50 = (0x1aU - lVar53 >> 2) + 1;
  lVar53 = lVar53 + lVar50 * 4;
  do {
    pdVar45[-1] = *(double *)(lVar48 + -8 + (longlong)pdVar45) + pdVar45[-1];
    *pdVar45 = *(double *)(lVar48 + (longlong)pdVar45) + *pdVar45;
    pdVar45[1] = *(double *)(lVar48 + 8 + (longlong)pdVar45) + pdVar45[1];
    pdVar45[2] = *(double *)(lVar48 + 0x10 + (longlong)pdVar45) + pdVar45[2];
    pdVar45 = pdVar45 + 4;
    lVar50 = lVar50 + -1;
  } while (lVar50 != 0);
  if (lVar53 < 0x1e) {
    pdVar45 = (double *)(uVar47 + lVar53 * 8);
    lVar53 = 0x1e - lVar53;
    do {
      *pdVar45 = *(double *)((uVar4 - uVar47) + (longlong)pdVar45) + *pdVar45;
      pdVar45 = pdVar45 + 1;
      lVar53 = lVar53 + -1;
    } while (lVar53 != 0);
  }
  puVar10 = (uint64_t *)*puVar3;
  lVar53 = 0;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10[4] = 0;
  puVar10[5] = 0;
  puVar10[6] = 0;
  puVar10[7] = 0;
  puVar10[8] = 0;
  puVar10[9] = 0;
  puVar10[10] = 0;
  puVar10[0xb] = 0;
  puVar10[0xc] = 0;
  puVar10[0xd] = 0;
  puVar10[0xe] = 0;
  puVar10[0xf] = 0;
  puVar10[0x10] = 0;
  puVar10[0x11] = 0;
  puVar10[0x12] = 0;
  puVar10[0x13] = 0;
  puVar10[0x14] = 0;
  puVar10[0x15] = 0;
  puVar10[0x16] = 0;
  puVar10[0x17] = 0;
  puVar10[0x18] = 0;
  puVar10[0x19] = 0;
  puVar10[0x1a] = 0;
  puVar10[0x1b] = 0;
  puVar10[0x1c] = 0;
  puVar10[0x1d] = 0;
  do {
    uVar47 = *puVar3;
    lVar50 = 0;
    lVar49 = 5;
    lVar48 = lVar53;
    do {
      lVar7 = *(longlong *)(p + 0xa0);
      dVar30 = *(double *)(lVar48 + *(longlong *)(p + 0xa8));
      lVar48 = lVar48 + 8;
      dVar17 = dVar30 * ((double *)(lVar50 + lVar7))[1] + ((double *)(lVar53 + uVar47))[1];
      {const double packHi=dVar17,packLo=dVar30 * *(double *)(lVar50 + lVar7) + *(double *)(lVar53 + uVar47);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar53 + uVar47)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar45 = (double *)(lVar50 + 0x10 + lVar7);
      pdVar5 = (double *)(lVar53 + 0x10 + uVar47);
      dVar17 = dVar30 * pdVar45[1] + pdVar5[1];
      {const double packHi=dVar17,packLo=dVar30 * *pdVar45 + *pdVar5;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar53 + 0x10 + uVar47)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar45 = (double *)(lVar50 + 0x20 + lVar7);
      lVar50 = lVar50 + 0x30;
      pdVar5 = (double *)(lVar53 + 0x20 + uVar47);
      dVar17 = dVar30 * pdVar45[1] + pdVar5[1];
      {const double packHi=dVar17,packLo=dVar30 * *pdVar45 + *pdVar5;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar53 + 0x20 + uVar47)));packDst[0]=packLo;packDst[1]=packHi;}
      dVar17 = _UNK_183fc4ad8;
      dVar30 = _DAT_183fc4ad0;
      lVar49 = lVar49 + -1;
    } while (lVar49 != 0);
    lVar53 = lVar53 + 0x30;
  } while (lVar53 < 0xf0);
  lVar53 = *(longlong *)(p + 0xa0);
  pauVar46 = (uint8_t (*) [16])(lVar53 + 0x20);
  lVar48 = 3;
  do {
    lVar50 = lVar48;
    dVar31 = dVar17 * *(double *)(pauVar46[-2] + 8);
    {const double packHi=dVar31,packLo=dVar30 * *(double *)pauVar46[-2];auto*packDst=reinterpret_cast<double*>(&(pauVar46[-2]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar31 = *(double *)(pauVar46[-1] + 8) * dVar17;
    {const double packHi=dVar31,packLo=*(double *)pauVar46[-1] * dVar30;auto*packDst=reinterpret_cast<double*>(&(pauVar46[-1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar31 = dVar17 * *(double *)(*pauVar46 + 8);
    {const double packHi=dVar31,packLo=dVar30 * *(double *)*pauVar46;auto*packDst=reinterpret_cast<double*>(&(*pauVar46));packDst[0]=packLo;packDst[1]=packHi;}
    dVar31 = dVar17 * *(double *)(pauVar46[1] + 8);
    {const double packHi=dVar31,packLo=dVar30 * *(double *)pauVar46[1];auto*packDst=reinterpret_cast<double*>(&(pauVar46[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar48 = lVar50 + -1;
    pauVar46 = pauVar46 + 4;
  } while (lVar48 != 0);
  uVar47 = (ulonglong)((int)lVar50 + 0x1b);
  *(double *)(lVar53 + 0xc0) = *(double *)(lVar53 + 0xc0) + *(double *)(lVar53 + 0xc0);
  *(double *)(lVar53 + 200) = *(double *)(lVar53 + 200) + *(double *)(lVar53 + 200);
  *(double *)(lVar53 + 0xd0) = *(double *)(lVar53 + 0xd0) + *(double *)(lVar53 + 0xd0);
  *(double *)(lVar53 + 0xd8) = *(double *)(lVar53 + 0xd8) + *(double *)(lVar53 + 0xd8);
  do {
    dVar30 = *(double *)(lVar53 + uVar47 * 8);
    *(double *)(lVar53 + uVar47 * 8) = dVar30 + dVar30;
    uVar47 = uVar47 + 1;
  } while ((longlong)uVar47 < 0x1e);
  pdVar45 = *(double **)(p + 0xa0);
  do {
    pdVar8 = *(double **)(p + 0xb0);
    dVar30 = *pdVar45;
    pdVar40 = pdVar45 + 1;
    pdVar5 = pdVar45 + 2;
    pdVar41 = pdVar45 + 3;
    pdVar2 = pdVar45 + 4;
    pdVar42 = pdVar45 + 5;
    pdVar45 = pdVar45 + 6;
    *(double *)(lVar52 + *(longlong *)(p + 0x70)) =(*pdVar40 * pdVar8[1] + pdVar8[3] * *pdVar41 + pdVar8[5] * *pdVar42) + (dVar30 * *pdVar8 + pdVar8[2] * *pdVar5 + pdVar8[4] * *pdVar2);
    lVar52 = lVar52 + 8;
    lVar51 = lVar51 + -1;
  } while (lVar51 != 0);
  puVar10 = *(uint64_t **)(p + 0xb8);
  puVar9 = *(uint64_t **)(p + 0x78);
  uVar43 = puVar10[1];
  *puVar9 = *puVar10;
  puVar9[1] = uVar43;
  uVar43 = puVar10[3];
  puVar9[2] = puVar10[2];
  puVar9[3] = uVar43;
  uVar43 = puVar10[5];
  puVar9[4] = puVar10[4];
  puVar9[5] = uVar43;
  pdVar45 = *(double **)(p + 0xb8);
  pdVar5 = *(double **)(p + 0xb0);
  **(double **)(p + 0xc0) =(pdVar45[1] * pdVar5[1] + pdVar45[3] * pdVar5[3] + pdVar45[5] * pdVar5[5]) + (*pdVar45 * *pdVar5 + pdVar45[2] * pdVar5[2] + pdVar45[4] * pdVar5[4]);
  pdVar45 = *(double **)(p + 0x80);
  pdVar5 = *(double **)(p + 0xc0);
  *pdVar45 = *pdVar45 + *pdVar5;
  pdVar45[1] = pdVar5[1] + pdVar45[1];
  return;
}
void Deluxe57_29f79e0(longlong p)
{
  uint64_t *puVar1;
  longlong *p_00;
  float fVar2;
  p_00 = (longlong *)(p + 0x250);
  puVar1 = (uint64_t *)*p_00;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1 = *(uint64_t **)(p + 600);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1 = *(uint64_t **)(p + 0x260);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x268);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x270);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x278);
  *puVar1 = 0;
  puVar1[1] = 0;
  *(float *)*p_00 = hfFloat(0xc126aaabu);
  *(float *)(*p_00 + 4) = hfFloat(0x4126aaabu);
  *(float *)(*p_00 + 0x10) = hfFloat(0x4126aaabu);
  *(float *)(*p_00 + 0x14) = hfFloat(0xc126aaabu);
  *(float *)(*(longlong *)(p + 600) + 4) = hfFloat(0xc7742400u);
  *(float *)(*(longlong *)(p + 600) + 0x18) = hfFloat(0xc7742400u);
  **(float **)(p + 0x260) = hfFloat(0x47742400u);
  **(float **)(p + 0x268) = hfFloat(0xbf800000u);
  **(float **)(p + 0x270) = hfFloat(0x3f800000u);
  **(float **)(p + 0x278) = hfFloat(0xc2480000u);
  if (*(char *)(p + 0x19) == '\0') {
    fVar2 = _DAT_183650ce8;
  }
  else {
    fVar2 = _DAT_18365dbe0;
  }
  Champ_292a550(ha((longlong)p_00),fVar2 * *(float *)(p + 4));
  SD1_2863dc0(ha(p + 0x2e8),**(float **)(p + 0x2a0));
  puVar1 = *(uint64_t **)(p + 0x2a8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2b0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2b8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2c0);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0x2a8) = hfFloat(0x43b90000u);
  *(float *)(*(longlong *)(p + 0x2a8) + 4) = hfFloat(0x43a00000u);
  **(float **)(p + 0x2b0) = hfFloat(0x43d1999au);
  *(float *)(*(longlong *)(p + 0x2b0) + 4) = hfFloat(0x3d958106u);
  *(float *)(*(longlong *)(p + 0x2b0) + 8) = hfFloat(0x3c08a47fu);
  **(float **)(p + 0x2c0) = 0;
  return;
}
void Deluxe57_2b929c0(longlong *model,longlong input,float *output,int frames){
 auto*A=reinterpret_cast<double*>(model[0]);auto*B=reinterpret_cast<double*>(model[1]);auto*C=reinterpret_cast<double*>(model[2]);auto*D=reinterpret_cast<double*>(model[3]);auto*state=reinterpret_cast<double*>(model[4]);auto*in=reinterpret_cast<float*>(input);
 for(int i=0;i<frames;++i){const double x=in[i];double old[6];std::copy_n(state,6,old);
 for(unsigned row=0;row<5;++row){const auto*ar=A+row*6;double even=old[2]*ar[2]+old[0]*ar[0],odd=old[3]*ar[3]+old[1]*ar[1];for(unsigned k=4;k<6;k+=2){even=even+old[k]*ar[k];odd=odd+old[k+1]*ar[k+1];}
 if(5%2&&row==5-1){state[row]=(odd+even)+x*B[row];state[5]=(even+odd)+x*B[5];}else state[row]=(x*B[row]+even)+odd;}
 double even=old[2]*C[2]+old[0]*C[0],odd=old[3]*C[3]+old[1]*C[1];for(unsigned k=4;k<6;k+=2){even=even+old[k]*C[k];odd=odd+old[k+1]*C[k+1];}output[i]=float((odd+even)+x*D[0]);}}
void Deluxe57_2788a60(longlong p)
{
alignas(32)std::array<unsigned char,184>nativeStack{};

  uint64_t uVar1;
  uint64_t uVar2;
  longlong lVar3;
  double dVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  int iVar10;
  int iVar11;
  longlong lVar12;
  int iVar13;
  longlong lVar14;
  longlong lVar15;
  int *piVar16;
  uint uVar17;
  uint uVar18;
  double dVar19;
  double dVar20;
auto*aiStack_98=reinterpret_cast<int*>(nativeStack.data()+0);
auto*aiStack_80=reinterpret_cast<int*>(nativeStack.data()+24);
auto&uStack_50=*reinterpret_cast<ulonglong*>(nativeStack.data()+72);
  uVar2 = _DAT_183650d50;
  dVar4 = _DAT_183650d00;
  iVar6 = -1;
  lVar9 = 0;
  aiStack_98[4] = 0;
  lVar15 = 0;
  iVar10 = -1;
  aiStack_98[0] = 0;
  aiStack_98[1] = 0;
  aiStack_98[2] = 0;
  aiStack_98[3] = 0;
  lVar12 = -1;
  do {
    dVar20 = 0.0;
    iVar13 = 0;
    lVar14 = 0;
    piVar16 = aiStack_98;
    do {
      if (*piVar16 != 1) {
        iVar11 = 0;
        lVar8 = 0;
        do {
          if (aiStack_98[lVar8] == 0) {
            uVar1 = *(uint64_t *)(*(longlong *)p + (lVar14 + lVar8) * 8);
            uVar17 = (uint)uVar1 & (uint)uVar2;
            uVar18 = (uint)((ulonglong)uVar1 >> 0x20) & (uint)((ulonglong)uVar2 >> 0x20);
            dVar19 = dVar20;
            if (dVar20 <= hfDouble(ha(CONCAT44(uVar18,uVar17)))) {
              dVar19 = hfDouble(ha(CONCAT44(uVar18,uVar17)));
            }
            iVar5 = iVar11;
            if (hfDouble(ha(CONCAT44(uVar18,uVar17))) < dVar20) {
              iVar5 = iVar6;
            }
            iVar6 = iVar13;
            if (hfDouble(ha(CONCAT44(uVar18,uVar17))) < dVar20) {
              iVar6 = iVar10;
            }
            lVar7 = lVar8;
            if (hfDouble(ha(CONCAT44(uVar18,uVar17))) < dVar20) {
              lVar7 = lVar12;
            }
            lVar12 = lVar7;
            dVar20 = dVar19;
            iVar10 = iVar6;
            iVar6 = iVar5;
          }
          else if (1 < aiStack_98[lVar8]) goto LAB_182788e5e;
          iVar11 = iVar11 + 1;
          lVar8 = lVar8 + 1;
        } while (iVar11 < 5);
      }
      iVar13 = iVar13 + 1;
      piVar16 = piVar16 + 1;
      lVar14 = lVar14 + 6;
    } while (iVar13 < 5);
    aiStack_98[lVar12] = aiStack_98[lVar12] + 1;
    if (iVar10 != iVar6) {
      lVar8 = (longlong)iVar10;
      lVar14 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar14 + lVar8 * 0x30);
      *(uint64_t *)(lVar14 + lVar8 * 0x30) = *(uint64_t *)(lVar14 + lVar12 * 0x30);
      *(uint64_t *)(lVar14 + lVar12 * 0x30) = uVar1;
      lVar14 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar14 + 8 + lVar8 * 0x30);
      *(uint64_t *)(lVar14 + 8 + lVar8 * 0x30) = *(uint64_t *)(lVar14 + 8 + lVar12 * 0x30);
      *(uint64_t *)(lVar14 + 8 + lVar12 * 0x30) = uVar1;
      lVar14 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar14 + 0x10 + lVar8 * 0x30);
      *(uint64_t *)(lVar14 + 0x10 + lVar8 * 0x30) = *(uint64_t *)(lVar14 + 0x10 + lVar12 * 0x30)
      ;
      *(uint64_t *)(lVar14 + 0x10 + lVar12 * 0x30) = uVar1;
      lVar14 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar14 + 0x18 + lVar8 * 0x30);
      *(uint64_t *)(lVar14 + 0x18 + lVar8 * 0x30) = *(uint64_t *)(lVar14 + 0x18 + lVar12 * 0x30)
      ;
      *(uint64_t *)(lVar14 + 0x18 + lVar12 * 0x30) = uVar1;
      lVar14 = *(longlong *)p;
      uVar1 = *(uint64_t *)(lVar14 + 0x20 + lVar8 * 0x30);
      *(uint64_t *)(lVar14 + 0x20 + lVar8 * 0x30) = *(uint64_t *)(lVar14 + 0x20 + lVar12 * 0x30)
      ;
      *(uint64_t *)(lVar14 + 0x20 + lVar12 * 0x30) = uVar1;
    }
    lVar14 = *(longlong *)p;
    *(int *)((longlong)aiStack_80 + lVar15 + 0x18) = iVar10;
    *(int *)((longlong)aiStack_80 + lVar15) = iVar6;
    dVar20 = *(double *)(lVar12 * 0x38 + lVar14);
    if (dVar20 == 0.0) goto LAB_182788e5e;
    *(uint64_t *)(lVar12 * 0x38 + lVar14) = 0x3ff0000000000000;
    lVar14 = lVar12 * 8;
    dVar20 = dVar4 / dVar20;
    lVar8 = 0;
    *(double *)(*(longlong *)p + lVar12 * 0x30) =
         dVar20 * *(double *)(*(longlong *)p + lVar12 * 0x30);
    *(double *)(*(longlong *)p + 8 + lVar12 * 0x30) =
         dVar20 * *(double *)(*(longlong *)p + 8 + lVar12 * 0x30);
    *(double *)(*(longlong *)p + 0x10 + lVar12 * 0x30) =
         dVar20 * *(double *)(*(longlong *)p + 0x10 + lVar12 * 0x30);
    *(double *)(*(longlong *)p + 0x18 + lVar12 * 0x30) =
         dVar20 * *(double *)(*(longlong *)p + 0x18 + lVar12 * 0x30);
    *(double *)(*(longlong *)p + 0x20 + lVar12 * 0x30) =
         dVar20 * *(double *)(*(longlong *)p + 0x20 + lVar12 * 0x30);
    do {
      if (lVar8 != lVar12) {
        lVar7 = lVar14 + lVar12 * -8;
        dVar20 = *(double *)(*(longlong *)p + lVar14);
        *(uint64_t *)(*(longlong *)p + lVar14) = 0;
        lVar3 = *(longlong *)p;
        *(double *)(lVar7 + lVar3) =
             *(double *)(lVar7 + lVar3) - dVar20 * *(double *)(lVar3 + lVar12 * 0x30);
        lVar3 = *(longlong *)p;
        *(double *)(lVar7 + 8 + lVar3) =
             *(double *)(lVar7 + 8 + lVar3) - dVar20 * *(double *)(lVar3 + 8 + lVar12 * 0x30);
        lVar7 = *(longlong *)p + (2 - lVar12) * 8;
        *(double *)(lVar7 + lVar14) =
             *(double *)(lVar7 + lVar14) -
             dVar20 * *(double *)(*(longlong *)p + 0x10 + lVar12 * 0x30);
        lVar7 = *(longlong *)p + (3 - lVar12) * 8;
        *(double *)(lVar7 + lVar14) =
             *(double *)(lVar7 + lVar14) -
             dVar20 * *(double *)(*(longlong *)p + 0x18 + lVar12 * 0x30);
        lVar7 = *(longlong *)p + (4 - lVar12) * 8;
        *(double *)(lVar7 + lVar14) =
             *(double *)(lVar7 + lVar14) -
             dVar20 * *(double *)(*(longlong *)p + 0x20 + lVar12 * 0x30);
      }
      lVar8 = lVar8 + 1;
      lVar14 = lVar14 + 0x30;
    } while (lVar8 < 5);
    lVar15 = lVar15 + 4;
  } while (lVar15 < 0x14);
  do {
    iVar10 = *(int *)((longlong)aiStack_80 + lVar9 + 0x10);
    lVar12 = (longlong)iVar10;
    iVar6 = *(int *)((longlong)aiStack_80 + lVar9 + 0x28);
    lVar15 = (longlong)iVar6;
    if (iVar6 != iVar10) {
      lVar14 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar14 + lVar15 * 8);
      *(uint64_t *)(lVar14 + lVar15 * 8) = *(uint64_t *)(lVar14 + lVar12 * 8);
      *(uint64_t *)(lVar14 + lVar12 * 8) = uVar2;
      lVar14 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar14 + 0x30 + lVar15 * 8);
      *(uint64_t *)(lVar14 + 0x30 + lVar15 * 8) = *(uint64_t *)(lVar14 + 0x30 + lVar12 * 8);
      *(uint64_t *)(lVar14 + 0x30 + lVar12 * 8) = uVar2;
      lVar14 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar14 + 0x60 + lVar15 * 8);
      *(uint64_t *)(lVar14 + 0x60 + lVar15 * 8) = *(uint64_t *)(lVar14 + 0x60 + lVar12 * 8);
      *(uint64_t *)(lVar14 + 0x60 + lVar12 * 8) = uVar2;
      lVar14 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar14 + 0x90 + lVar15 * 8);
      *(uint64_t *)(lVar14 + 0x90 + lVar15 * 8) = *(uint64_t *)(lVar14 + 0x90 + lVar12 * 8);
      *(uint64_t *)(lVar14 + 0x90 + lVar12 * 8) = uVar2;
      lVar14 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar14 + 0xc0 + lVar15 * 8);
      *(uint64_t *)(lVar14 + 0xc0 + lVar15 * 8) = *(uint64_t *)(lVar14 + 0xc0 + lVar12 * 8);
      *(uint64_t *)(lVar14 + 0xc0 + lVar12 * 8) = uVar2;
    }
    lVar9 = lVar9 + -4;
  } while (-0x11 < lVar9);
LAB_182788e5e:
  return;
}inline const float _DAT_18365db68=hfFloat(1061997773u);
inline const float _DAT_183672c1c=hfFloat(1109393408u);
inline const float _DAT_183bfef00=hfFloat(1203982336u);
inline const float _DAT_183c96e28=hfFloat(1215570944u);
inline const float _DAT_183cca2c8=hfFloat(1142292480u);
inline const float _DAT_183e40290=hfFloat(1187205120u);
inline const float _DAT_183fab08c=hfFloat(1326777081u);
inline const float _DAT_183fb42a8=hfFloat(1119649501u);
inline const float _DAT_184008364=hfFloat(1371161527u);
inline const float _DAT_18403d11c=hfFloat(1179328512u);
inline const float _DAT_18432d0c0=hfFloat(1030811889u);
inline const float _DAT_18442dbc4=hfFloat(3217870029u);
inline const float _DAT_18491bb64=hfFloat(1332636456u);
inline const float _DAT_18491bb6c=hfFloat(1337607095u);
inline const float _DAT_18491bb70=hfFloat(1354384311u);
inline const float _DAT_18491bb84=hfFloat(1382601893u);
inline const float _DAT_18491bbf0=hfFloat(1504813756u);
inline const float _DAT_18491bdb0=hfFloat(3480120104u);
inline const float _DAT_184c5571c=hfFloat(1471538721u);
inline const float _DAT_184c55720=hfFloat(1477319626u);
inline const float _DAT_184c5574c=hfFloat(3363054592u);
inline const float _DAT_184c55754=hfFloat(3619022369u);
inline const float _DAT_184c99484=hfFloat(937590287u);
inline const float _DAT_184c99490=hfFloat(1140270367u);
inline const float _DAT_184c99494=hfFloat(1143567619u);
inline const float _DAT_184c99498=hfFloat(1162756096u);
inline const float _DAT_184c9949c=hfFloat(1184612416u);
inline const float _DAT_184c994a0=hfFloat(1216599552u);
inline const float _DAT_184c994a4=hfFloat(1224988160u);
inline const float _DAT_184c994a8=hfFloat(1233589052u);
inline const float _DAT_184c994ac=hfFloat(1233594475u);
inline const float _DAT_184c994b0=hfFloat(1295917103u);
inline const float _DAT_184c994b4=hfFloat(1309999865u);
inline const float _DAT_184c994b8=hfFloat(1342333594u);
inline const float _DAT_184c994bc=hfFloat(1353306957u);
inline const float _DAT_184c994c0=hfFloat(1355605014u);
inline const float _DAT_184c994c4=hfFloat(1358656772u);
inline const float _DAT_184c994c8=hfFloat(1386188550u);
inline const float _DAT_184c994cc=hfFloat(1386546054u);
inline const float _DAT_184c994d0=hfFloat(1434873800u);
inline const float _DAT_184c994d4=hfFloat(1449353129u);
inline const float _DAT_184c994d8=hfFloat(1460542410u);
inline const float _DAT_184c994dc=hfFloat(1494096842u);
inline const float _DAT_184c994e0=hfFloat(1496855183u);
inline const float _DAT_184c994e4=hfFloat(1503993123u);
inline const float _DAT_184c994e8=hfFloat(1504394843u);
inline const float _DAT_184c994ec=hfFloat(1521590972u);
inline const float _DAT_184c994f0=hfFloat(1545870411u);
inline const float _DAT_184c994f4=hfFloat(1550998219u);
inline const float _DAT_184c994f8=hfFloat(1553492151u);
inline const float _DAT_184c994fc=hfFloat(1557402523u);
inline const float _DAT_184c99500=hfFloat(1558210312u);
inline const float _DAT_184c99504=hfFloat(1594762278u);
inline const float _DAT_184c99508=hfFloat(1602460859u);
void Bassman59_2a07080(longlong p,float value);
void Bassman59_2a07120(longlong p,float value);
void Bassman59_2a070f0(longlong p,float value);
void Bassman59_2a070c0(longlong p,float value);
void Bassman59_2a07130(longlong p,float value);
void Bassman59_2a07140(longlong p,uint8_t value);
void Bassman59_2a071a0(longlong p,uint8_t value);
void Bassman59_2a071e0(longlong p,float value);
void Bassman59_2a07200(longlong p,float value);
void Bassman59_2a07220(longlong p,float value);
void Bassman59_2a07240(longlong p,float value);
void Bassman59_2a07280(longlong p,float value);
void Bassman59_2a07070(longlong p,float value);
void Bassman59_2a06bb0(longlong p,float *input,float *output,uint frames);
void Bassman59_2a06540(longlong p,float *input,float *output,uint frames);
void Bassman59_2a06fa0(longlong p);
void Bassman59_2a072c0(longlong p);
void Bassman59_2a07500(longlong p);
void Bassman59_2a07580(longlong p);
void Bassman59_2a07650(longlong p);
void Bassman59_2a076d0(longlong p);
void Bassman59_2a07b50(longlong p);
void Bassman59_2a07db0(longlong p);
void Bassman59_2a07e20(longlong p);
void Bassman59_290dc10(longlong p,float rate);
void Bassman59_276a1c0(longlong *matrix);
void Bassman59_2a07080(longlong p,float value)
{
  float fVar1;
  fVar1 = 0.0;
  if ((0.0 < value) && (fVar1 = _DAT_1839a9b90, value <= _DAT_1839a9b90)) {
    fVar1 = value;
  }
  *(float *)(p + 0xc) = fVar1;
  Bassman59_2a072c0(ha(p));
  Bassman59_2a07580(ha(p));
  return;
}
void Bassman59_2a07120(longlong p,float value)
{
  *(float *)(p + 0x18) = value;
  Bassman59_2a076d0(ha(p));
  return;
}
void Bassman59_2a070f0(longlong p,float value)
{
  float fVar1;
  fVar1 = _DAT_18365daec;
  if ((_DAT_18365daec < value) && (fVar1 = _DAT_183650ce8, value <= _DAT_183650ce8)) {
    fVar1 = value;
  }
  *(float *)(p + 0x14) = fVar1;
  Bassman59_2a076d0(ha(p));
  return;
}
void Bassman59_2a070c0(longlong p,float value)
{
  float fVar1;
  fVar1 = _DAT_18365daec;
  if ((_DAT_18365daec < value) && (fVar1 = _DAT_183650ce8, value <= _DAT_183650ce8)) {
    fVar1 = value;
  }
  *(float *)(p + 0x10) = fVar1;
  Bassman59_2a076d0(ha(p));
  return;
}
void Bassman59_2a07130(longlong p,float value)
{
  *(float *)(p + 0x1c) = value;
  Bassman59_2a07e20(ha(p));
  return;
}
void Bassman59_2a07140(longlong p,uint8_t value)
{
  *(uint8_t *)(p + 0x24) = value;
  if (value != '\0') {
    NumericOSReset(ha(p + 0x130));
    NumericOSReset(ha(p + 0x150));
    NumericOSReset(ha(p + 0x170));
    NumericOSReset(ha(p + 400));
  }
  return;
}
void Bassman59_2a071a0(longlong p,uint8_t value)
{
  *(uint8_t *)(p + 0x25) = value;
  Bassman59_2a07b50(ha(p));
  if (*(char *)(p + 0x25) == '\0') {
    return;
  }
  ChampReset2(ha(p + 0x1c0));
  ChampReset2(ha(p + 0x1d0));
  return;
}
void Bassman59_2a071e0(longlong p,float value)
{
  *(float *)(p + 0x360) = value * _DAT_184c99490;
  return;
}
void Bassman59_2a07200(longlong p,float value)
{
  *(float *)(p + 0x364) = value * _DAT_18365dd00;
  return;
}
void Bassman59_2a07220(longlong p,float value)
{
  *(float *)(p + 0x368) = value * _DAT_18365dd00;
  return;
}
void Bassman59_2a07240(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x3a8) = fVar1 * _DAT_18365dc28 * _DAT_18365db34;
  return;
}
void Bassman59_2a07280(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x3ac) = fVar1 * _DAT_18432d0c0;
  return;
}
void Bassman59_2a07070(longlong p,float value)
{
  *(float *)(p + 0x20) = value;
  return;
}
void Bassman59_2a06bb0(longlong p,float *input,float *output,uint frames)
{
  longlong *plVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double *pdVar5;
  double *pdVar6;
  longlong lVar7;
  double dVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float *pfVar12;
  uint uVar13;
  float *pfVar14;
  ulonglong uVar15;
  longlong lVar16;
  longlong lVar17;
  longlong lVar18;
  float fVar19;
  uint auStackX_20 [2];
  fVar19 = nativeDecibels(*(float *)(p + 0x20));
  uVar15 = (ulonglong)(uint)((int)frames >> 2);
  pfVar12 = input;
  pfVar14 = output;
  if (0 < (int)frames >> 2) {
    do {
      fVar9 = pfVar12[1];
      fVar10 = pfVar12[2];
      fVar11 = pfVar12[3];
      *pfVar14 = *pfVar12 * fVar19;
      pfVar14[1] = fVar9 * fVar19;
      pfVar14[2] = fVar10 * fVar19;
      pfVar14[3] = fVar11 * fVar19;
      uVar15 = uVar15 - 1;
      pfVar12 = pfVar12 + 4;
      pfVar14 = pfVar14 + 4;
    } while (uVar15 != 0);
  }
  uVar13 = frames & 3;
  if (uVar13 != 1) {
    if (uVar13 != 2) {
      if (uVar13 != 3) goto LAB_182a06c56;
      output[(longlong)(int)frames + -3] = fVar19 * input[(longlong)(int)frames + -3];
    }
    output[(longlong)(int)frames + -2] = fVar19 * input[(longlong)(int)frames + -2];
  }
  output[(longlong)(int)frames + -1] = fVar19 * input[(longlong)(int)frames + -1];
LAB_182a06c56:
  SD1_2b8b270(ha(p + 0x28),hp<float>(output),hp<float>(output),frames);
  FUN_181ff5540(ha(p + 0x50),ha(output),ha(output),frames);
  if (*(char *)(p + 0x24) == '\0') {
    DS1_21c1010(ha(p + 0x60),hp<float>(output),hp<float>(output),frames);
  }
  else {
    auStackX_20[0] = frames;
    SD1_28bca70(ha(p + 0x130),hp<float>(output),hp<float>(*(float **)(p + 0x1b0)),hp<uint>(auStackX_20));
    DS1_21c1010(ha(p + 0x60),hp<float>(*(float **)(p + 0x1b0)),hp<float>(*(float **)(p + 0x1b0)),auStackX_20[0]);
    SD1_28bcc00(ha(p + 0x150),hp<float>(*(float **)(p + 0x1b0)),hp<float>(output),hp<uint>(auStackX_20));
  }
  FUN_181ff5540(ha(p + 0x88),ha(output),ha(output),frames);
  FUN_181ff5540(ha(p + 0x98),ha(output),ha(output),frames);
  if (*(char *)(p + 0x24) == '\0') {
    DS1_21c1010(ha(p + 0xa8),hp<float>(output),hp<float>(output),frames);
  }
  else {
    auStackX_20[0] = frames;
    SD1_28bca70(ha(p + 0x170),hp<float>(output),hp<float>(*(float **)(p + 0x1b0)),hp<uint>(auStackX_20));
    DS1_21c1010(ha(p + 0xa8),hp<float>(*(float **)(p + 0x1b0)),hp<float>(*(float **)(p + 0x1b0)),auStackX_20[0]);
    SD1_28bcc00(ha(p + 400),hp<float>(*(float **)(p + 0x1b0)),hp<float>(output),hp<uint>(auStackX_20));
  }
  plVar1 = (longlong *)(p + 0xd0);
  lVar18 = (longlong)(int)frames;
  lVar17 = 0;
  if (3 < lVar18) {
    pfVar12 = output + 1;
    lVar16 = (lVar18 - 4U >> 2) + 1;
    lVar17 = lVar16 * 4;
    do {
      pdVar5 = *(double **)(p + 0xf0);
      pdVar6 = (double *)*plVar1;
      dVar8 = (double)pfVar12[-1];
      dVar2 = pdVar5[1];
      dVar3 = *pdVar5;
      dVar4 = pdVar5[2];
      *pdVar5 = dVar2 * pdVar6[1] + dVar3 * *pdVar6 + dVar4 * pdVar6[2] +
                dVar8 * **(double **)(p + 0xd8);
      lVar7 = *plVar1;
      *(double *)(*(longlong *)(p + 0xf0) + 8) =
           dVar3 * *(double *)(lVar7 + 0x20) + dVar2 * *(double *)(lVar7 + 0x28) +
           dVar4 * *(double *)(lVar7 + 0x30) + dVar8 * *(double *)(*(longlong *)(p + 0xd8) + 8);
      lVar7 = *plVar1;
      *(double *)(*(longlong *)(p + 0xf0) + 0x10) =
           dVar3 * *(double *)(lVar7 + 0x40) + dVar2 * *(double *)(lVar7 + 0x48) +
           dVar4 * *(double *)(lVar7 + 0x50) + dVar8 * *(double *)(*(longlong *)(p + 0xd8) + 0x10);
      pdVar5 = *(double **)(p + 0xe0);
      pfVar12[-1] = (float)(dVar2 * pdVar5[1] + dVar3 * *pdVar5 + dVar4 * pdVar5[2] +
                           dVar8 * **(double **)(p + 0xe8));
      pdVar5 = (double *)*plVar1;
      pdVar6 = *(double **)(p + 0xf0);
      dVar8 = (double)*pfVar12;
      dVar2 = *pdVar6;
      dVar3 = pdVar6[1];
      dVar4 = pdVar6[2];
      *pdVar6 = dVar3 * pdVar5[1] + dVar2 * *pdVar5 + dVar4 * pdVar5[2] +
                dVar8 * **(double **)(p + 0xd8);
      lVar7 = *plVar1;
      *(double *)(*(longlong *)(p + 0xf0) + 8) =
           dVar2 * *(double *)(lVar7 + 0x20) + dVar3 * *(double *)(lVar7 + 0x28) +
           dVar4 * *(double *)(lVar7 + 0x30) + dVar8 * *(double *)(*(longlong *)(p + 0xd8) + 8);
      lVar7 = *plVar1;
      *(double *)(*(longlong *)(p + 0xf0) + 0x10) =
           dVar2 * *(double *)(lVar7 + 0x40) + dVar3 * *(double *)(lVar7 + 0x48) +
           dVar4 * *(double *)(lVar7 + 0x50) + dVar8 * *(double *)(*(longlong *)(p + 0xd8) + 0x10);
      pdVar5 = *(double **)(p + 0xe0);
      *pfVar12 = (float)(dVar3 * pdVar5[1] + dVar2 * *pdVar5 + dVar4 * pdVar5[2] +
                        dVar8 * **(double **)(p + 0xe8));
      pdVar5 = (double *)*plVar1;
      pdVar6 = *(double **)(p + 0xf0);
      dVar8 = (double)pfVar12[1];
      dVar2 = *pdVar6;
      dVar3 = pdVar6[1];
      dVar4 = pdVar6[2];
      *pdVar6 = dVar3 * pdVar5[1] + dVar2 * *pdVar5 + dVar4 * pdVar5[2] +
                dVar8 * **(double **)(p + 0xd8);
      lVar7 = *plVar1;
      *(double *)(*(longlong *)(p + 0xf0) + 8) =
           dVar2 * *(double *)(lVar7 + 0x20) + dVar3 * *(double *)(lVar7 + 0x28) +
           dVar4 * *(double *)(lVar7 + 0x30) + dVar8 * *(double *)(*(longlong *)(p + 0xd8) + 8);
      lVar7 = *plVar1;
      *(double *)(*(longlong *)(p + 0xf0) + 0x10) =
           dVar2 * *(double *)(lVar7 + 0x40) + dVar3 * *(double *)(lVar7 + 0x48) +
           dVar4 * *(double *)(lVar7 + 0x50) + dVar8 * *(double *)(*(longlong *)(p + 0xd8) + 0x10);
      pdVar5 = *(double **)(p + 0xe0);
      pfVar12[1] = (float)(dVar3 * pdVar5[1] + dVar2 * *pdVar5 + dVar4 * pdVar5[2] +
                          dVar8 * **(double **)(p + 0xe8));
      pdVar5 = (double *)*plVar1;
      pdVar6 = *(double **)(p + 0xf0);
      dVar8 = (double)pfVar12[2];
      dVar2 = pdVar6[1];
      dVar3 = *pdVar6;
      dVar4 = pdVar6[2];
      *pdVar6 = dVar2 * pdVar5[1] + dVar3 * *pdVar5 + dVar4 * pdVar5[2] +
                dVar8 * **(double **)(p + 0xd8);
      lVar7 = *plVar1;
      *(double *)(*(longlong *)(p + 0xf0) + 8) =
           dVar3 * *(double *)(lVar7 + 0x20) + dVar2 * *(double *)(lVar7 + 0x28) +
           dVar4 * *(double *)(lVar7 + 0x30) + dVar8 * *(double *)(*(longlong *)(p + 0xd8) + 8);
      lVar7 = *plVar1;
      *(double *)(*(longlong *)(p + 0xf0) + 0x10) =
           dVar3 * *(double *)(lVar7 + 0x40) + dVar2 * *(double *)(lVar7 + 0x48) +
           dVar4 * *(double *)(lVar7 + 0x50) + dVar8 * *(double *)(*(longlong *)(p + 0xd8) + 0x10);
      pdVar5 = *(double **)(p + 0xe0);
      pfVar12[2] = (float)(dVar2 * pdVar5[1] + dVar3 * *pdVar5 + dVar4 * pdVar5[2] +
                          dVar8 * **(double **)(p + 0xe8));
      pfVar12 = pfVar12 + 4;
      lVar16 = lVar16 + -1;
    } while (lVar16 != 0);
  }
  if (lVar17 < lVar18) {
    pfVar12 = output + lVar17;
    lVar18 = lVar18 - lVar17;
    do {
      pdVar5 = (double *)*plVar1;
      pdVar6 = *(double **)(p + 0xf0);
      dVar8 = (double)*pfVar12;
      dVar2 = pdVar6[1];
      dVar3 = *pdVar6;
      dVar4 = pdVar6[2];
      *pdVar6 = dVar2 * pdVar5[1] + dVar3 * *pdVar5 + dVar4 * pdVar5[2] +
                dVar8 * **(double **)(p + 0xd8);
      lVar17 = *plVar1;
      *(double *)(*(longlong *)(p + 0xf0) + 8) =
           dVar3 * *(double *)(lVar17 + 0x20) + dVar2 * *(double *)(lVar17 + 0x28) +
           dVar4 * *(double *)(lVar17 + 0x30) + dVar8 * *(double *)(*(longlong *)(p + 0xd8) + 8);
      lVar17 = *plVar1;
      *(double *)(*(longlong *)(p + 0xf0) + 0x10) =
           dVar3 * *(double *)(lVar17 + 0x40) + dVar2 * *(double *)(lVar17 + 0x48) +
           dVar4 * *(double *)(lVar17 + 0x50) + dVar8 * *(double *)(*(longlong *)(p + 0xd8) + 0x10);
      pdVar5 = *(double **)(p + 0xe0);
      *pfVar12 = (float)(dVar2 * pdVar5[1] + dVar3 * *pdVar5 + dVar4 * pdVar5[2] +
                        dVar8 * **(double **)(p + 0xe8));
      pfVar12 = pfVar12 + 1;
      lVar18 = lVar18 + -1;
    } while (lVar18 != 0);
  }
  return;
}
void Bassman59_2a06540(longlong p,float *input,float *output,uint frames)
{
alignas(32)std::array<unsigned char,352>nativeStack{};

  float fVar1;
  float fVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  float *pfVar6;
  float *pfVar7;
  float *pfVar8;
  uint uVar9;
  int iVar10;
  longlong lVar11;
  float *pfVar12;
  ulonglong uVar13;
  uint uVar14;
  longlong lVar15;
  uint uVar16;
  float *pfVar17;
  uint uVar18;
  int iVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  float fVar29;
  float fVar30;
auto*auStack_140=reinterpret_cast<uint*>(nativeStack.data()+0);
auto&uStack_138=*reinterpret_cast<uint*>(nativeStack.data()+8);
auto*afStack_120=reinterpret_cast<float*>(nativeStack.data()+32);
  lVar15 = (longlong)(int)frames;
  if (input != output) {
    NumericCopy(ha((longlong)output),ha((longlong)input),ha(lVar15 << 2));
  }
  fVar21 = *(float *)(p + 0x3a8);
  uVar16 = (int)frames >> 2;
  if (0 < (int)uVar16) {
    uVar13 = (ulonglong)uVar16;
    pfVar12 = output;
    do {
      *pfVar12 = fVar21 * *pfVar12;
      pfVar12[1] = fVar21 * pfVar12[1];
      pfVar12[2] = fVar21 * pfVar12[2];
      pfVar12[3] = fVar21 * pfVar12[3];
      uVar13 = uVar13 - 1;
      pfVar12 = pfVar12 + 4;
    } while (uVar13 != 0);
  }
  uVar18 = frames & 3;
  if (uVar18 == 1) {
LAB_182a0664c:
    output[lVar15 + -1] = fVar21 * output[lVar15 + -1];
  }
  else {
    if (uVar18 == 2) {
LAB_182a0663d:
      output[lVar15 + -2] = fVar21 * output[lVar15 + -2];
      goto LAB_182a0664c;
    }
    if (uVar18 == 3) {
      output[lVar15 + -3] = fVar21 * output[lVar15 + -3];
      goto LAB_182a0663d;
    }
  }
  pfVar12 = output;
  auStack_140[0] = frames;
  uStack_138 = uVar16;
  if (*(char *)(p + 0x25) != '\0') {
    pfVar12 = *(float **)(p + 0x1b0);
    ChampUp2(ha(p + 0x1c0),output,pfVar12,auStack_140);
  }
  fVar21 = _DAT_183650ce8;
  if (*(char *)(p + 0x26) == '\0') {
    DS1_21c1010(ha(p + 0x338),hp<float>(pfVar12),hp<float>(pfVar12),auStack_140[0]);
  }
  else {
    iVar19 = 0;
    afStack_120[0] = 0.0;
    afStack_120[1] = 0.0;
    afStack_120[2] = 0.0;
    afStack_120[3] = 0.0;
    if (0 < (int)auStack_140[0]) {
      pfVar17 = pfVar12;
      do {
        ChampPowerLookup(ha(p + 0x1e0),*pfVar17,**(float **)(p + 0x2c8),(*(float **)(p + 0x2c8))[1],
                      afStack_120);
        *pfVar17 = afStack_120[0];
        pfVar3 = *(float **)(p + 0x2b8);
        pfVar4 = *(float **)(p + 0x2b0);
        pfVar5 = *(float **)(p + 0x2d0);
        fVar29 = afStack_120[1] * *(float *)(p + 0x364);
        fVar1 = *(float *)(p + 0x360);
        fVar30 = afStack_120[2] * *(float *)(p + 0x368);
        fVar23 = fVar1 + *pfVar5;
        fVar22 = **(float **)(p + 0x2e0);
        fVar25 = fVar29 + pfVar5[1];
        fVar24 = fVar30 + pfVar5[2];
        pfVar5 = *(float **)(p + 0x2c8);
        fVar26 = pfVar5[1];
        fVar20 = *pfVar5;
        fVar2 = pfVar5[2];
        pfVar5 = *(float **)(p + 0x2a0);
        fVar27 =(fVar25 * pfVar3[1] + fVar23 * *pfVar3 + fVar24 * pfVar3[2]) + (fVar26 * pfVar4[1] + fVar20 * *pfVar4 + fVar2 * pfVar4[2]) + (fVar22 * *pfVar5);
        fVar28 =(fVar20 * pfVar4[4] + fVar26 * pfVar4[5] + fVar2 * pfVar4[6]) + (fVar25 * pfVar3[5] + fVar23 * pfVar3[4] + fVar24 * pfVar3[6]) + (fVar22 * pfVar5[1]);
        pfVar6 = *(float **)(p + 0x288);
        pfVar7 = *(float **)(p + 0x290);
        pfVar8 = *(float **)(p + 0x330);
        fVar26 =(fVar20 * pfVar4[8] + fVar26 * pfVar4[9] + fVar2 * pfVar4[10]) + (fVar25 * pfVar3[9] + fVar23 * pfVar3[8] + fVar24 * pfVar3[10]) + (fVar22 * pfVar5[2]);
        fVar22 =(fVar29 * pfVar7[1] + fVar1 * *pfVar7 + fVar30 * pfVar7[2]) + (fVar28 * pfVar6[1] + fVar27 * *pfVar6 + fVar26 * pfVar6[2]);
        if (*pfVar8 < fVar22) {
          iVar10 = *(int *)(p + 0x310);
          uVar13 = (ulonglong)iVar10;
          if (fVar22 < pfVar8[uVar13 * 3]) {
            uVar16 = 0;
            while (1 < iVar10) {
              uVar14 = (int)((uint)uVar13 + uVar16) >> 1;
              uVar9 = uVar14;
              if (pfVar8[(longlong)(int)uVar14 * 3] <= fVar22) {
                uVar9 = (uint)uVar13;
                uVar16 = uVar14;
              }
              uVar13 = (ulonglong)uVar9;
              iVar10 = uVar9 - uVar16;
            }
            lVar11 = (longlong)(int)uVar16;
            fVar20 = (fVar22 - pfVar8[lVar11 * 3]) / (pfVar8[lVar11 * 3 + 3] - pfVar8[lVar11 * 3]);
            fVar20 = (fVar21 - fVar20) * pfVar8[lVar11 * 3 + 1] + fVar20 * pfVar8[lVar11 * 3 + 4];
          }
          else {
            fVar20 = (fVar22 - pfVar8[uVar13 * 3]) * *(float *)(p + 800) + pfVar8[uVar13 * 3 + 1];
          }
        }
        else {
          fVar20 = (fVar22 - *pfVar8) * *(float *)(p + 0x31c) + pfVar8[1];
        }
        **(float **)(p + 0x2e0) = fVar20;
        iVar19 = iVar19 + 1;
        pfVar17 = pfVar17 + 1;
        **(float **)(p + 0x2c8) = **(float **)(p + 0x2e0) * **(float **)(p + 0x2a0) + fVar27;
        *(float *)(*(longlong *)(p + 0x2c8) + 4) =
             *(float *)(*(longlong *)(p + 0x2a0) + 4) * **(float **)(p + 0x2e0) + fVar28;
        *(float *)(*(longlong *)(p + 0x2c8) + 8) =
             *(float *)(*(longlong *)(p + 0x2a0) + 8) * **(float **)(p + 0x2e0) + fVar26;
        **(float **)(p + 0x2d8) = **(float **)(p + 0x2c0) * **(float **)(p + 0x2e0) + fVar22;
        **(float **)(p + 0x2d0) = fVar1;
        *(float *)(*(longlong *)(p + 0x2d0) + 4) = fVar29;
        *(float *)(*(longlong *)(p + 0x2d0) + 8) = fVar30;
      } while (iVar19 < (int)auStack_140[0]);
      uVar16 = uStack_138;
    }
  }
  if (*(char *)(p + 0x25) != '\0') {
    ChampDown2(ha(p + 0x1d0),pfVar12,output,auStack_140);
  }
  FUN_181ff5540(ha(p + 0x36c),ha(output),ha(output),frames);
  DS1_1ff3100(ha(p + 0x37c),hp<float>(output),hp<float>(output),frames);
  FUN_181ff5540(ha(p + 0x398),ha(output),ha(output),frames);
  fVar21 = *(float *)(p + 0x3ac) * _DAT_18365db68;
  if (0 < (int)uVar16) {
    uVar13 = (ulonglong)uVar16;
    pfVar12 = output;
    do {
      *pfVar12 = fVar21 * *pfVar12;
      pfVar12[1] = fVar21 * pfVar12[1];
      pfVar12[2] = fVar21 * pfVar12[2];
      pfVar12[3] = fVar21 * pfVar12[3];
      uVar13 = uVar13 - 1;
      pfVar12 = pfVar12 + 4;
    } while (uVar13 != 0);
  }
  if (uVar18 != 1) {
    if (uVar18 != 2) {
      if (uVar18 != 3) goto LAB_182a06b41;
      output[lVar15 + -3] = fVar21 * output[lVar15 + -3];
    }
    output[lVar15 + -2] = fVar21 * output[lVar15 + -2];
  }
  output[lVar15 + -1] = fVar21 * output[lVar15 + -1];
LAB_182a06b41:
  return;
}
void Bassman59_2a06fa0(longlong p)
{
  uint64_t *puVar1;
  NumericThirdReset(ha(p + 0x28));
  NumericFirstReset(ha(p + 0x50));
  NumericOSReset(ha(p + 0x130));
  NumericOSReset(ha(p + 0x150));
  puVar1 = *(uint64_t **)(p + 0xf0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  NumericFirstReset(ha(p + 0x98));
  NumericOSReset(ha(p + 0x170));
  NumericOSReset(ha(p + 400));
  NumericFirstReset(ha(p + 0x88));
  ChampReset2(ha(p + 0x1c0));
  ChampReset2(ha(p + 0x1d0));
  NumericFirstReset(ha(p + 0x36c));
  NumericBQReset(ha(p + 0x37c));
  *(float *)(p + 0x3a4) = 0;
  return;
}
void Bassman59_2a072c0(longlong p)
{
alignas(32)std::array<unsigned char,200>nativeStack{};

  float fVar1;
  float fVar2;
  float fVar3;
auto*afStack_a8=reinterpret_cast<float*>(nativeStack.data()+0);
auto*afStack_98=reinterpret_cast<float*>(nativeStack.data()+16);
auto&uStack_88=*reinterpret_cast<ulonglong*>(nativeStack.data()+32);
  fVar1 = *(float *)(p + 0xc);
  fVar3 = fVar1 * fVar1;
  fVar2 = reyfx_powf(_DAT_18365dc68,_DAT_18442dbc4);
  SD1_1ff89a0(hp<float>(afStack_98),hp<float>(afStack_a8),
                     ((fVar3 * _DAT_184c99508 - fVar1 * _DAT_184c99508) - _DAT_184c99504) * fVar2,
                     ((fVar1 * _DAT_184c994f8 - fVar3 * _DAT_184c994f8) + _DAT_184c994f0) * fVar2,
                     ((fVar3 * _DAT_184c994d0 - fVar1 * _DAT_184c994d0) + _DAT_184c994b0) * fVar2,
                     (fVar1 * _DAT_184c9949c - fVar3 * _DAT_184c9949c) * fVar2,
                     (fVar1 * _DAT_184c99500 - fVar3 * _DAT_184c994fc) + _DAT_184c994f4,
                     (fVar1 * _DAT_184c994e8 - fVar3 * _DAT_184c994e4) + _DAT_184c994e0,
                     (fVar1 * _DAT_184c994c8 - fVar3 * _DAT_184c994cc) + _DAT_184c994bc,
                     (fVar1 * _DAT_184c994a8 - fVar3 * _DAT_184c994ac) + _DAT_184c99494,
                     *(float *)(p + 4));
  SD1_2b8add0(ha(p + 0x28),hp<float>(afStack_98),hp<float>(afStack_a8));
  return;
}
void Bassman59_2a07500(longlong p)
{
  float c1;
  float afStackX_8 [2];
  float afStackX_10 [6];
  c1 = nativeDecibels(0.0);
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),c1 * 0.0,c1,_DAT_183fb42a8,_DAT_183650ce8,
                     *(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x50),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void Bassman59_2a07580(longlong p)
{
  float fVar1;
  float fVar2;
  float fVar3;
  float afStackX_8 [2];
  float afStackX_10 [6];
  fVar1 = *(float *)(p + 0xc);
  fVar2 = fVar1 * _DAT_184c99484 * _DAT_183c96e30;
  fVar3 = fVar1 * fVar1 * _DAT_184c99484 * _DAT_183c96e30;
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),fVar1 * _DAT_184c994a0,fVar2 - fVar3,
                     (fVar1 * _DAT_183c96e30 + _DAT_184c994a4) - fVar1 * fVar1 * _DAT_183c96e30,
                     ((fVar2 + fVar2) - fVar3) - fVar3,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x88),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void Bassman59_2a07650(longlong p)
{
  float fVar1;
  float afStackX_8 [2];
  float afStackX_10 [6];
  fVar1 = Echo_1ff29c0(_DAT_18403d11c,*(float *)(p + 4));
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),fVar1 * _DAT_18365dc4c,0.0,fVar1 * _DAT_18365dc4c,
                     _DAT_183650ce8,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x98),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void Bassman59_2a076d0(longlong p)
{
  ulonglong *puVar1;
  float fVar2;
  uint8_t (*pauVar3) [16];
  ulonglong uVar4;
  uint64_t *puVar5;
  uint64_t *puVar6;
  double dVar15;
  double dVar16;
  double dVar29;
  double dVar30;
  double dVar31;
  double dVar32;
  double dVar33;
  double dVar34;
  double *pdVar35;
  double *pdVar36;
  uint64_t uVar37;
  float fVar38;
  double *pdVar39;
  double *pdVar40;
  longlong lVar41;
  longlong lVar42;
  double *pdVar43;
  longlong lVar44;
  longlong lVar45;
  longlong lVar46;
  longlong lVar47;
  longlong lVar48;
  float fVar49;
  float fVar50;
  float fVar51;
  float fVar52;
  float fVar53;
  float fVar54;
  float fVar55;
  float fVar56;
  float fVar57;
  float fVar58;
  float fVar59;
  float fVar60;
  float fVar61;
  fVar49 = reyfx_powf(*(float *)(p + 0x10),_DAT_183c96d10);
  fVar38 = _DAT_18491bb70;
  fVar52 = *(float *)(p + 0x14);
  puVar1 = (ulonglong *)(p + 0xd0);
  puVar6 = (uint64_t *)*puVar1;
  fVar2 = *(float *)(p + 0x18);
  fVar60 = fVar52 * _DAT_183fab08c;
  fVar61 = fVar52 * _DAT_18491bb6c;
  fVar58 = fVar52 * _DAT_183e40290 + _DAT_183bfef00;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  puVar6[4] = 0;
  puVar6[5] = 0;
  fVar53 = fVar52 * _DAT_184c994b4;
  fVar55 = fVar52 * _DAT_184c994d8;
  puVar6[6] = 0;
  puVar6[7] = 0;
  fVar59 = fVar60 + fVar38 + fVar61;
  puVar6[8] = 0;
  puVar6[9] = 0;
  fVar56 = fVar49 * _DAT_184008364;
  puVar6[10] = 0;
  puVar6[0xb] = 0;
  puVar6 = *(uint64_t **)(p + 0xd8);
  fVar50 = fVar58 * _DAT_18491bdb0;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  puVar6 = *(uint64_t **)(p + 0xe0);
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  puVar6 = *(uint64_t **)(p + 0xe8);
  *puVar6 = 0;
  puVar6[1] = 0;
  fVar51 = fVar58 * _DAT_18491bb64;
  fVar54 = fVar52 * fVar52;
  *(double *)*puVar1 = (double)(fVar50 / fVar59);
  fVar50 = _DAT_184c55754;
  *(double *)(*puVar1 + 8) = (double)(fVar51 / fVar59);
  fVar51 = fVar49 * fVar38 * fVar52;
  *(double *)(*puVar1 + 0x10) = (double)(fVar50 / fVar59);
  fVar53 = (fVar53 - fVar54 * _DAT_184c994b4) + _DAT_183fab08c;
  fVar50 = fVar56 + _DAT_184c994c0 + fVar61;
  fVar57 = fVar49 * _DAT_18491bb84;
  fVar54 = (((((fVar55 + fVar52 * _DAT_184c994d4) - fVar54 * _DAT_184c994d4) -
             fVar54 * _DAT_184c994d8) + _DAT_184c55720 + fVar49 * _DAT_184c994ec) -
           fVar52 * _DAT_184c55720) + fVar49 * _DAT_184c994dc * fVar52 +
           fVar49 * _DAT_18491bbf0 * fVar52;
  fVar52 = _DAT_184c5571c / fVar59;
  fVar49 = (fVar53 + fVar38 + fVar56 + fVar61 + fVar51) * _DAT_183c96f78;
  *(double *)(*puVar1 + 0x20) =
       (double)(((((fVar56 + fVar53) - fVar60) + fVar51) * _DAT_18365dcd4) / fVar54);
  fVar51 = fVar56 + _DAT_183fab08c;
  *(double *)(*puVar1 + 0x28) = (double)(fVar49 / fVar54);
  fVar49 = fVar50 * _DAT_183c96e38;
  fVar51 = fVar51 - fVar60;
  *(double *)(*puVar1 + 0x30) = (double)((fVar50 * _DAT_18365dcd4) / fVar54);
  fVar50 = fVar51 * _DAT_183c96f78;
  *(double *)(*puVar1 + 0x40) = (double)((fVar51 * _DAT_183c96f80) / fVar54);
  *(double *)(*puVar1 + 0x48) = (double)(fVar49 / fVar54);
  *(double *)(*puVar1 + 0x50) =
       (double)(((fVar56 + _DAT_184c994c4 + fVar57) * _DAT_183c96f80) / fVar54);
  **(double **)(p + 0xd8) = (double)fVar52;
  *(double *)(*(longlong *)(p + 0xd8) + 8) = (double)(fVar50 / fVar54);
  fVar52 = fVar2 * _DAT_184c5574c;
  *(double *)(*(longlong *)(p + 0xd8) + 0x10) =
       (double)(((((fVar56 + _DAT_184c994b8 + fVar57) - fVar60) - fVar61) * _DAT_183c96e38) / fVar54
               );
  fVar50 = fVar2 * _DAT_183c96e28;
  **(double **)(p + 0xe0) = (double)((fVar52 * fVar58) / fVar59 - fVar60 / fVar59);
  fVar52 = (fVar2 * fVar38) / fVar59;
  *(double *)(*(longlong *)(p + 0xe0) + 8) =
       (double)((fVar50 * fVar58) / fVar59 - (fVar61 + fVar38) / fVar59);
  *(double *)(*(longlong *)(p + 0xe0) + 0x10) = (double)(fVar38 / fVar59 - fVar52);
  **(double **)(p + 0xe8) = (double)((fVar61 + fVar60) / fVar59 + fVar52);
  pdVar43 = (double *)*puVar1;
  lVar47 = 0;
  pauVar3 = *(uint8_t (**) [16])(p + 0x110);
  dVar29 = _DAT_183650d00 / ((double)*(float *)(p + 4) + (double)*(float *)(p + 4));
  if (((uint8_t (*) [16])(pdVar43 + 0xb) < pauVar3) || (ha(pauVar3[5] + 8) < ha(pdVar43))) {
    dVar15 = pdVar43[2];
    dVar16 = pdVar43[3];
    {const double packHi=dVar29 * pdVar43[1],packLo=dVar29 * *pdVar43;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
    dVar30 = pdVar43[4];
    dVar31 = pdVar43[5];
    {const double packHi=dVar16 * dVar29,packLo=dVar15 * dVar29;auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar15 = pdVar43[6];
    dVar16 = pdVar43[7];
    {const double packHi=dVar31 * dVar29,packLo=dVar30 * dVar29;auto*packDst=reinterpret_cast<double*>(&(pauVar3[2]));packDst[0]=packLo;packDst[1]=packHi;}
    {const double packHi=dVar16 * dVar29,packLo=dVar15 * dVar29;auto*packDst=reinterpret_cast<double*>(&(pauVar3[3]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar48 = 8;
  }
  else {
    lVar48 = 0;
  }
  lVar44 = (8U - lVar48 >> 2) + 1;
  lVar41 = lVar48 + lVar44 * 4;
  pdVar40 = (double *)(*pauVar3 + lVar48 * 8 + 8);
  lVar45 = lVar44;
  do {
    pdVar39 = pdVar40 + 4;
    pdVar40[-1] = dVar29 * *(double *)
                            ((uint8_t *)((longlong)pdVar43 + (-0x28 - (longlong)pauVar3)) +
                            (longlong)pdVar39);
    *pdVar40 = dVar29 * *(double *)
                         ((uint8_t *)((longlong)pdVar43 + (-0x20 - (longlong)pauVar3)) +
                         (longlong)pdVar39);
    pdVar40[1] = dVar29 * *(double *)
                           ((uint8_t *)((longlong)pdVar43 + (-0x18 - (longlong)pauVar3)) +
                           (longlong)pdVar39);
    pdVar40[2] = dVar29 * *(double *)
                           ((uint8_t *)((longlong)pdVar43 + (-0x10 - (longlong)pauVar3)) +
                           (longlong)pdVar39);
    lVar45 = lVar45 + -1;
    pdVar40 = pdVar39;
  } while (lVar45 != 0);
  if (lVar41 < 0xc) {
    lVar41 = 0xc - lVar41;
    pdVar40 = (double *)(pauVar3[lVar44 * 2] + lVar48 * 8);
    do {
      *pdVar40 = dVar29 * *(double *)
                           ((uint8_t *)((longlong)pdVar43 + (-8 - (longlong)pauVar3)) +
                           (longlong)(pdVar40 + 1));
      lVar41 = lVar41 + -1;
      pdVar40 = pdVar40 + 1;
    } while (lVar41 != 0);
  }
  pdVar43 = *(double **)(p + 0xd8);
  pdVar40 = *(double **)(p + 0x118);
  *pdVar40 = dVar29 * *pdVar43;
  pdVar40[1] = dVar29 * pdVar43[1];
  pdVar40[2] = dVar29 * pdVar43[2];
  pdVar40[3] = dVar29 * pdVar43[3];
  pauVar3 = *(uint8_t (**) [16])(p + 0x108);
  pdVar43 = *(double **)(p + 0x110);
  pdVar40 = *(double **)(p + 0x100);
  lVar48=0;lVar48=0;
  pdVar39 = pdVar43 + lVar48 + 1;
  lVar41 = (longlong)pdVar40 - (longlong)pdVar43;
  lVar45 = (longlong)pauVar3 - (longlong)pdVar43;
  lVar44 = (8U - lVar48 >> 2) + 1;
  lVar48 = lVar48 + lVar44 * 4;
  do {
    *(double *)(lVar45 + -8 + (longlong)pdVar39) =
         *(double *)(lVar41 + -8 + (longlong)pdVar39) - pdVar39[-1];
    *(double *)(lVar45 + (longlong)pdVar39) = *(double *)(lVar41 + (longlong)pdVar39) - *pdVar39;
    *(double *)(lVar45 + 8 + (longlong)pdVar39) =
         *(double *)(lVar41 + 8 + (longlong)pdVar39) - pdVar39[1];
    *(double *)(lVar45 + 0x10 + (longlong)pdVar39) =
         *(double *)(lVar41 + 0x10 + (longlong)pdVar39) - pdVar39[2];
    pdVar39 = pdVar39 + 4;
    lVar44 = lVar44 + -1;
  } while (lVar44 != 0);
  if (lVar48 < 0xc) {
    pdVar39 = pdVar43 + lVar48;
    lVar48 = 0xc - lVar48;
    do {
      *(double *)((longlong)pdVar39 + ((longlong)pauVar3 - (longlong)pdVar43)) =
           *(double *)((longlong)pdVar39 + ((longlong)pdVar40 - (longlong)pdVar43)) - *pdVar39;
      pdVar39 = pdVar39 + 1;
      lVar48 = lVar48 + -1;
    } while (lVar48 != 0);
  }
  SatchDist_27944f0(ha(p + 0x108));
  puVar6 = *(uint64_t **)(p + 0x120);
  lVar44 = 3;
  lVar41 = 0;
  lVar48 = 0;
  lVar45 = 3;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  pauVar3 = *(uint8_t (**) [16])(p + 0x120);
  do {
    lVar42 = *(longlong *)(p + 0x108);
    dVar29 = *(double *)(*(longlong *)(p + 0xe0) + lVar41);
    lVar41 = lVar41 + 8;
    pdVar43 = (double *)(lVar48 + lVar42);
    dVar15 = dVar29 * pdVar43[1] + *(double *)(*pauVar3 + 8);
    {const double packHi=dVar15,packLo=dVar29 * *pdVar43 + *(double *)*pauVar3;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar43 = (double *)(lVar48 + 0x10 + lVar42);
    lVar48 = lVar48 + 0x20;
    dVar15 = pdVar43[1] * dVar29 + *(double *)(pauVar3[1] + 8);
    {const double packHi=dVar15,packLo=*pdVar43 * dVar29 + *(double *)pauVar3[1];auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar45 = lVar45 + -1;
  } while (lVar45 != 0);
  pauVar3 = *(uint8_t (**) [16])(p + 0x110);
  pdVar43 = *(double **)(p + 0x100);
  if (((uint8_t (*) [16])(pdVar43 + 0xb) < pauVar3) || (ha(pauVar3[5] + 8) < ha(pdVar43))) {
    dVar29 = pdVar43[1] + *(double *)(*pauVar3 + 8);
    {const double packHi=dVar29,packLo=*pdVar43 + *(double *)*pauVar3;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
    dVar29 = pdVar43[3] + *(double *)(pauVar3[1] + 8);
    {const double packHi=dVar29,packLo=pdVar43[2] + *(double *)pauVar3[1];auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar29 = pdVar43[5] + *(double *)(pauVar3[2] + 8);
    {const double packHi=dVar29,packLo=pdVar43[4] + *(double *)pauVar3[2];auto*packDst=reinterpret_cast<double*>(&(pauVar3[2]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar29 = pdVar43[7] + *(double *)(pauVar3[3] + 8);
    {const double packHi=dVar29,packLo=pdVar43[6] + *(double *)pauVar3[3];auto*packDst=reinterpret_cast<double*>(&(pauVar3[3]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar48 = 8;
  }
  else {
    lVar48 = 0;
  }
  lVar42 = (longlong)pdVar43 - (longlong)pauVar3;
  pdVar40 = (double *)(*pauVar3 + lVar48 * 8 + 8);
  lVar46 = (8U - lVar48 >> 2) + 1;
  lVar41 = lVar48 + lVar46 * 4;
  lVar45 = lVar46;
  do {
    pdVar40[-1] = *(double *)(lVar42 + -8 + (longlong)pdVar40) + pdVar40[-1];
    *pdVar40 = *(double *)(lVar42 + (longlong)pdVar40) + *pdVar40;
    pdVar40[1] = *(double *)(lVar42 + 8 + (longlong)pdVar40) + pdVar40[1];
    pdVar40[2] = *(double *)(lVar42 + 0x10 + (longlong)pdVar40) + pdVar40[2];
    pdVar40 = pdVar40 + 4;
    lVar45 = lVar45 + -1;
  } while (lVar45 != 0);
  if (lVar41 < 0xc) {
    pdVar40 = (double *)(pauVar3[lVar46 * 2] + lVar48 * 8);
    lVar41 = 0xc - lVar41;
    do {
      *pdVar40 = *(double *)((longlong)pdVar40 + ((longlong)pdVar43 - (longlong)pauVar3)) + *pdVar40
      ;
      pdVar40 = pdVar40 + 1;
      lVar41 = lVar41 + -1;
    } while (lVar41 != 0);
  }
  puVar6 = (uint64_t *)*puVar1;
  lVar48 = 0;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  puVar6[4] = 0;
  puVar6[5] = 0;
  puVar6[6] = 0;
  puVar6[7] = 0;
  puVar6[8] = 0;
  puVar6[9] = 0;
  puVar6[10] = 0;
  puVar6[0xb] = 0;
  do {
    uVar4 = *puVar1;
    lVar45 = 0;
    lVar42 = 3;
    lVar41 = lVar48;
    do {
      lVar46 = *(longlong *)(p + 0x108);
      dVar29 = *(double *)(lVar41 + *(longlong *)(p + 0x110));
      lVar41 = lVar41 + 8;
      pdVar43 = (double *)(lVar45 + lVar46);
      dVar15 = dVar29 * pdVar43[1] + ((double *)(lVar48 + uVar4))[1];
      {const double packHi=dVar15,packLo=dVar29 * *pdVar43 + *(double *)(lVar48 + uVar4);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar48 + uVar4)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar43 = (double *)(lVar45 + 0x10 + lVar46);
      lVar45 = lVar45 + 0x20;
      pdVar40 = (double *)(lVar48 + 0x10 + uVar4);
      dVar15 = dVar29 * pdVar43[1] + pdVar40[1];
      {const double packHi=dVar15,packLo=dVar29 * *pdVar43 + *pdVar40;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar48 + 0x10 + uVar4)));packDst[0]=packLo;packDst[1]=packHi;}
      dVar29 = _UNK_183fc4ad8;
      dVar15 = _DAT_183fc4ad0;
      lVar42 = lVar42 + -1;
    } while (lVar42 != 0);
    lVar48 = lVar48 + 0x20;
  } while (lVar48 < 0x60);
  pauVar3 = *(uint8_t (**) [16])(p + 0x108);
  dVar16 = *(double *)(*pauVar3 + 8) * _UNK_183fc4ad8;
  {const double packHi=dVar16,packLo=*(double *)*pauVar3 * _DAT_183fc4ad0;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
  dVar16 = *(double *)(pauVar3[1] + 8) * dVar29;
  {const double packHi=dVar16,packLo=*(double *)pauVar3[1] * dVar15;auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar16 = *(double *)(pauVar3[2] + 8) * dVar29;
  {const double packHi=dVar16,packLo=*(double *)pauVar3[2] * dVar15;auto*packDst=reinterpret_cast<double*>(&(pauVar3[2]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar29 = *(double *)(pauVar3[3] + 8) * dVar29;
  {const double packHi=dVar29,packLo=*(double *)pauVar3[3] * dVar15;auto*packDst=reinterpret_cast<double*>(&(pauVar3[3]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar29 = *(double *)(pauVar3[4] + 8);
  *(double *)pauVar3[4] = *(double *)pauVar3[4] + *(double *)pauVar3[4];
  dVar15 = *(double *)pauVar3[5];
  *(double *)(pauVar3[4] + 8) = dVar29 + dVar29;
  dVar29 = *(double *)(pauVar3[5] + 8);
  *(double *)pauVar3[5] = dVar15 + dVar15;
  *(double *)(pauVar3[5] + 8) = dVar29 + dVar29;
  pdVar43 = *(double **)(p + 0x108);
  do {
    pdVar39 = *(double **)(p + 0x118);
    dVar29 = *pdVar43;
    pdVar35 = pdVar43 + 1;
    pdVar40 = pdVar43 + 2;
    pdVar36 = pdVar43 + 3;
    pdVar43 = pdVar43 + 4;
    *(double *)(lVar47 + *(longlong *)(p + 0xd8)) =(*pdVar35 * pdVar39[1] + *pdVar36 * pdVar39[3]) + (dVar29 * *pdVar39 + *pdVar40 * pdVar39[2]);
    lVar47 = lVar47 + 8;
    lVar44 = lVar44 + -1;
  } while (lVar44 != 0);
  puVar6 = *(uint64_t **)(p + 0x120);
  puVar5 = *(uint64_t **)(p + 0xe0);
  uVar37 = puVar6[1];
  *puVar5 = *puVar6;
  puVar5[1] = uVar37;
  uVar37 = puVar6[3];
  puVar5[2] = puVar6[2];
  puVar5[3] = uVar37;
  pdVar43 = *(double **)(p + 0x120);
  pdVar40 = *(double **)(p + 0x118);
  **(double **)(p + 0x128) =(pdVar43[1] * pdVar40[1] + pdVar43[3] * pdVar40[3]) + (*pdVar43 * *pdVar40 + pdVar43[2] * pdVar40[2]);
  pdVar43 = *(double **)(p + 0xe8);
  pdVar40 = *(double **)(p + 0x128);
  *pdVar43 = *pdVar43 + *pdVar40;
  pdVar43[1] = pdVar40[1] + pdVar43[1];
  return;
}
void Bassman59_2a07b50(longlong p)
{
  uint64_t *puVar1;
  longlong *p_00;
  float fVar2;
  p_00 = (longlong *)(p + 0x270);
  puVar1 = (uint64_t *)*p_00;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1 = *(uint64_t **)(p + 0x278);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1 = *(uint64_t **)(p + 0x280);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x288);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x290);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x298);
  *puVar1 = 0;
  puVar1[1] = 0;
  *(float *)*p_00 = hfFloat(0xbd3a01cau);
  *(float *)(*p_00 + 8) = hfFloat(0xc69c1a70u);
  *(float *)(*p_00 + 0x14) = hfFloat(0xbdc610d6u);
  *(float *)(*p_00 + 0x18) = hfFloat(0x47263931u);
  *(float *)(*p_00 + 0x20) = hfFloat(0x3eaaaaabu);
  *(float *)(*p_00 + 0x24) = hfFloat(0xbeaaaaabu);
  *(float *)(*p_00 + 0x28) = hfFloat(0xc2555555u);
  *(float *)(*(longlong *)(p + 0x278) + 4) = hfFloat(0xc69c1a70u);
  *(float *)(*(longlong *)(p + 0x278) + 0x18) = hfFloat(0xc7263931u);
  **(float **)(p + 0x280) = hfFloat(0x469c1a70u);
  **(float **)(p + 0x288) = hfFloat(0xbf800000u);
  **(float **)(p + 0x290) = hfFloat(0x3f800000u);
  **(float **)(p + 0x298) = hfFloat(0xc2482b02u);
  if (*(char *)(p + 0x25) == '\0') {
    fVar2 = _DAT_183650ce8;
  }
  else {
    fVar2 = _DAT_18365dbe0;
  }
  Bassman59_290dc10(ha((longlong)p_00),fVar2 * *(float *)(p + 4));
  SD1_2863dc0(ha(p + 0x308),**(float **)(p + 0x2c0));
  puVar1 = *(uint64_t **)(p + 0x2c8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2d0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2d8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2e0);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0x2c8) = hfFloat(0x43f58000u);
  *(float *)(*(longlong *)(p + 0x2c8) + 4) = hfFloat(0x43f50000u);
  *(float *)(*(longlong *)(p + 0x2c8) + 8) = hfFloat(0x3b751acau);
  **(float **)(p + 0x2d0) = hfFloat(0x43f7251fu);
  *(float *)(*(longlong *)(p + 0x2d0) + 4) = hfFloat(0x3d39f55au);
  *(float *)(*(longlong *)(p + 0x2d0) + 8) = hfFloat(0x3b751acau);
  **(float **)(p + 0x2e0) = 0;
  return;
}
void Bassman59_2a07db0(longlong p)
{
  float high;
  float afStackX_8 [2];
  float afStackX_10 [6];
  high = Echo_1ff29c0(_DAT_183672bd8,*(float *)(p + 4));
  Champ_1ff9480(hp<float>(afStackX_10),hp<float>(afStackX_8),0.0,high,_DAT_183650ce8,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x36c),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void Bassman59_2a07e20(longlong p)
{
alignas(32)std::array<unsigned char,136>nativeStack{};

  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
auto*afStack_68=reinterpret_cast<float*>(nativeStack.data()+0);
auto*afStack_60=reinterpret_cast<float*>(nativeStack.data()+8);
auto&uStack_50=*reinterpret_cast<ulonglong*>(nativeStack.data()+24);
  fVar2 = Echo_1ff29c0(_DAT_184c99498,*(float *)(p + 4));
  fVar2 = fVar2 * _DAT_18365dc4c;
  fVar3 = reyfx_powf(_DAT_18365dc68,(*(float *)(p + 0x1c) * _DAT_18365dc30) / _DAT_183672c1c);
  fVar1 = _DAT_183650ce8;
  fVar4 = (_DAT_183650ce8 / fVar2) / fVar2;
  Echo_1ff87a0(hp<float>(afStack_60),hp<float>(afStack_68),_DAT_183650ce8,fVar3 / fVar2,fVar4,_DAT_183650ce8,
               (_DAT_183650ce8 / fVar3) / fVar2,fVar4,*(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0x37c),ha((longlong)afStack_60),ha((longlong)afStack_68));
  fVar2 = Echo_1ff29c0(_DAT_183cca2c8,*(float *)(p + 4));
  fVar4 = *(float *)(p + 0x1c) * _DAT_18365dc28;
  fVar3 = (fVar2 * _DAT_18365dc4c) / *(float *)(p + 4);
  fVar2 = reyfx_sinf(fVar3);
  fVar3 = reyfx_cosf(fVar3);
  fVar3 = (fVar1 - fVar2) / fVar3;
  fVar2 = nativeDecibels(fVar4);
  HallCtl_1ff5190(ha(p + 0x398),((fVar2 + fVar1 + fVar2 * fVar3) - fVar3) * _DAT_18365db34,
                  (((fVar1 - fVar2) - fVar2 * fVar3) - fVar3) * _DAT_18365db34,
                  fVar3 * _DAT_183672c74 * _DAT_18365db34);
  return;
}
void Bassman59_290dc10(longlong p,float rate)
{
  float fVar1;
  uint64_t *puVar2;
  float fVar3;
  float *pfVar4;
  float *pfVar5;
  float *pfVar6;
  float *pfVar7;
  float *pfVar8;
  longlong lVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  longlong lVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  puVar2 = *(uint64_t **)(p + 0x80);
  fVar14 = rate + rate;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  **(float **)(p + 0x80) = fVar14;
  *(float *)(*(longlong *)(p + 0x80) + 0x14) = fVar14;
  *(float *)(*(longlong *)(p + 0x80) + 0x28) = fVar14;
  pfVar8 = *(float **)(p + 0x88);
  pfVar7 = *(float **)p;
  pfVar6 = *(float **)(p + 0x80);
  if (((pfVar7 + 0xb < pfVar8) || (pfVar8 + 0xb < pfVar7)) &&
     ((pfVar6 + 0xb < pfVar8 || (pfVar8 + 0xb < pfVar6)))) {
    lVar12 = (longlong)pfVar7 - (longlong)pfVar6;
    lVar9 = 3;
    lVar10 = (longlong)pfVar8 - (longlong)pfVar6;
    do {
      pfVar8 = (float *)(lVar12 + (longlong)pfVar6);
      fVar14 = pfVar8[1];
      fVar15 = pfVar8[2];
      fVar16 = pfVar8[3];
      fVar17 = pfVar6[1];
      fVar1 = pfVar6[2];
      fVar3 = pfVar6[3];
      pfVar7 = (float *)(lVar10 + (longlong)pfVar6);
      *pfVar7 = *pfVar6 - *pfVar8;
      pfVar7[1] = fVar17 - fVar14;
      pfVar7[2] = fVar1 - fVar15;
      pfVar7[3] = fVar3 - fVar16;
      pfVar6 = pfVar6 + 4;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
  }
  else {
    pfVar5 = pfVar7 + 1;
    lVar10 = (longlong)pfVar6 - (longlong)pfVar7;
    lVar12 = (longlong)pfVar8 - (longlong)pfVar7;
    lVar9 = 3;
    do {
      *(float *)(lVar12 + -4 + (longlong)pfVar5) =
           *(float *)(lVar10 + -4 + (longlong)pfVar5) - pfVar5[-1];
      *(float *)(lVar12 + (longlong)pfVar5) = *(float *)(lVar10 + (longlong)pfVar5) - *pfVar5;
      *(float *)(lVar12 + 4 + (longlong)pfVar5) =
           *(float *)(lVar10 + 4 + (longlong)pfVar5) - pfVar5[1];
      *(float *)(lVar12 + 8 + (longlong)pfVar5) =
           *(float *)(lVar10 + 8 + (longlong)pfVar5) - pfVar5[2];
      pfVar5 = pfVar5 + 4;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
  }
  Bassman59_276a1c0(hp<longlong>((longlong *)(p + 0x88)));
  pfVar8 = *(float **)(p + 0x88);
  lVar9 = 0;
  do {
    pfVar7 = *(float **)(p + 0x10);
    fVar14 = *pfVar8;
    pfVar6 = pfVar8 + 1;
    pfVar5 = pfVar8 + 2;
    pfVar4 = pfVar8 + 3;
    pfVar8 = pfVar8 + 4;
    *(float *)(lVar9 + *(longlong *)(p + 0x30)) =
         fVar14 * *pfVar7 + *pfVar5 * pfVar7[2] + *pfVar6 * pfVar7[1] + *pfVar4 * pfVar7[3];
    lVar9 = lVar9 + 4;
  } while (lVar9 < 0xc);
  **(float **)(p + 0x38) = **(float **)(p + 0x30);
  *(float *)(*(longlong *)(p + 0x38) + 4) = *(float *)(*(longlong *)(p + 0x30) + 4);
  *(float *)(*(longlong *)(p + 0x38) + 8) = *(float *)(*(longlong *)(p + 0x30) + 8);
  pfVar8 = *(float **)(p + 0x90);
  pfVar7 = *(float **)(p + 0x80);
  pfVar6 = *(float **)p;
  if (((pfVar7 + 0xb < pfVar8) || (pfVar8 + 0xb < pfVar7)) &&
     ((pfVar6 + 0xb < pfVar8 || (pfVar8 + 0xb < pfVar6)))) {
    lVar10 = (longlong)pfVar6 - (longlong)pfVar7;
    lVar9 = 3;
    lVar12 = (longlong)pfVar8 - (longlong)pfVar7;
    do {
      pfVar8 = (float *)(lVar10 + (longlong)pfVar7);
      fVar14 = pfVar8[1];
      fVar15 = pfVar8[2];
      fVar16 = pfVar8[3];
      fVar17 = pfVar7[1];
      fVar1 = pfVar7[2];
      fVar3 = pfVar7[3];
      pfVar6 = (float *)(lVar12 + (longlong)pfVar7);
      *pfVar6 = *pfVar8 + *pfVar7;
      pfVar6[1] = fVar14 + fVar17;
      pfVar6[2] = fVar15 + fVar1;
      pfVar6[3] = fVar16 + fVar3;
      pfVar7 = pfVar7 + 4;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
  }
  else {
    pfVar5 = pfVar7 + 1;
    lVar9 = (longlong)pfVar6 - (longlong)pfVar7;
    lVar10 = (longlong)pfVar8 - (longlong)pfVar7;
    lVar12 = 3;
    do {
      *(float *)((longlong)pfVar5 + lVar10 + -4) =
           *(float *)((longlong)pfVar5 + lVar9 + -4) + pfVar5[-1];
      *(float *)((longlong)pfVar5 + lVar10) = *(float *)((longlong)pfVar5 + lVar9) + *pfVar5;
      *(float *)((longlong)pfVar5 + lVar10 + 4) =
           *(float *)((longlong)pfVar5 + lVar9 + 4) + pfVar5[1];
      *(float *)((longlong)pfVar5 + lVar10 + 8) =
           *(float *)((longlong)pfVar5 + lVar9 + 8) + pfVar5[2];
      pfVar5 = pfVar5 + 4;
      lVar12 = lVar12 + -1;
    } while (lVar12 != 0);
  }
  puVar2 = *(uint64_t **)(p + 0x40);
  lVar9 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  do {
    lVar10 = *(longlong *)(p + 0x40);
    lVar11 = 0;
    pfVar8 = (float *)(lVar9 + lVar10);
    fVar14 = *pfVar8;
    fVar15 = pfVar8[1];
    fVar16 = pfVar8[2];
    fVar17 = pfVar8[3];
    lVar13 = 3;
    lVar12 = lVar9;
    do {
      pfVar8 = (float *)(lVar11 + *(longlong *)(p + 0x90));
      lVar11 = lVar11 + 0x10;
      fVar1 = *(float *)(*(longlong *)(p + 0x88) + lVar12);
      lVar12 = lVar12 + 4;
      fVar14 = fVar14 + *pfVar8 * fVar1;
      fVar15 = fVar15 + pfVar8[1] * fVar1;
      fVar16 = fVar16 + pfVar8[2] * fVar1;
      fVar17 = fVar17 + pfVar8[3] * fVar1;
      pfVar8 = (float *)(lVar9 + lVar10);
      *pfVar8 = fVar14;
      pfVar8[1] = fVar15;
      pfVar8[2] = fVar16;
      pfVar8[3] = fVar17;
      lVar13 = lVar13 + -1;
    } while (lVar13 != 0);
    lVar9 = lVar9 + 0x10;
  } while (lVar9 < 0x30);
  puVar2 = *(uint64_t **)(p + 0x48);
  lVar9 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  do {
    lVar10 = *(longlong *)(p + 0x48);
    lVar11 = 0;
    pfVar8 = (float *)(lVar9 + lVar10);
    fVar14 = *pfVar8;
    fVar15 = pfVar8[1];
    fVar16 = pfVar8[2];
    fVar17 = pfVar8[3];
    lVar13 = 3;
    lVar12 = lVar9;
    do {
      pfVar8 = (float *)(lVar11 + *(longlong *)(p + 8));
      lVar11 = lVar11 + 0x10;
      fVar1 = *(float *)(lVar12 + *(longlong *)(p + 0x88));
      lVar12 = lVar12 + 4;
      fVar14 = fVar14 + *pfVar8 * fVar1;
      fVar15 = fVar15 + pfVar8[1] * fVar1;
      fVar16 = fVar16 + pfVar8[2] * fVar1;
      fVar17 = fVar17 + pfVar8[3] * fVar1;
      pfVar8 = (float *)(lVar9 + lVar10);
      *pfVar8 = fVar14;
      pfVar8[1] = fVar15;
      pfVar8[2] = fVar16;
      pfVar8[3] = fVar17;
      lVar13 = lVar13 + -1;
    } while (lVar13 != 0);
    lVar9 = lVar9 + 0x10;
  } while (lVar9 < 0x30);
  pfVar8 = *(float **)(p + 0x18);
  pfVar7 = *(float **)(p + 0x30);
  **(float **)(p + 0x50) =
       *pfVar8 * *pfVar7 + pfVar8[2] * pfVar7[2] + pfVar8[1] * pfVar7[1] + pfVar8[3] * pfVar7[3];
  pfVar8 = *(float **)(p + 0x28);
  pfVar7 = *(float **)(p + 0x50);
  *pfVar7 = *pfVar8 + *pfVar7;
  pfVar7[1] = pfVar8[1] + pfVar7[1];
  pfVar7[2] = pfVar8[2] + pfVar7[2];
  pfVar7[3] = pfVar8[3] + pfVar7[3];
  return;
}
void Bassman59_276a1c0(longlong *matrix)
{
alignas(32)std::array<unsigned char,168>nativeStack{};

  longlong lVar1;
  float uVar2;
  longlong lVar3;
  float fVar4;
  uint uVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  int iVar9;
  int iVar10;
  longlong lVar11;
  int iVar12;
  longlong lVar13;
  int iVar14;
  longlong lVar15;
  longlong lVar16;
  float fVar17;
  float fVar18;
auto*aiStack_88=reinterpret_cast<int*>(nativeStack.data()+0);
auto*aiStack_78=reinterpret_cast<int*>(nativeStack.data()+16);
auto&uStack_58=*reinterpret_cast<ulonglong*>(nativeStack.data()+48);
  uVar5 = _DAT_183650d40;
  fVar4 = _DAT_183650ce8;
  iVar10 = -1;
  lVar11 = 0;
  aiStack_88[0] = 0;
  aiStack_88[1] = 0;
  lVar16 = 0;
  aiStack_88[2] = 0;
  iVar9 = -1;
  lVar15 = -1;
  do {
    fVar18 = 0.0;
    iVar14 = 0;
    lVar13 = 0;
    do {
      if (*(int *)((longlong)aiStack_88 + lVar13) != 1) {
        iVar12 = 0;
        lVar7 = 0;
        do {
          if (aiStack_88[lVar7] == 0) {
            fVar17 = hfFloat(*(uint *)(*matrix + (lVar13 + lVar7) * 4) & uVar5);
            if (fVar18 <= fVar17) {
              lVar15 = lVar7;
              iVar9 = iVar14;
              iVar10 = iVar12;
              fVar18 = fVar17;
            }
          }
          else if (1 < aiStack_88[lVar7]) goto LAB_18276a486;
          iVar12 = iVar12 + 1;
          lVar7 = lVar7 + 1;
        } while (iVar12 < 3);
      }
      iVar14 = iVar14 + 1;
      lVar13 = lVar13 + 4;
    } while (iVar14 < 3);
    lVar13 = lVar15 * 4;
    aiStack_88[lVar15] = aiStack_88[lVar15] + 1;
    if (iVar9 != iVar10) {
      lVar7 = *matrix;
      lVar6 = (longlong)iVar9;
      uVar2 = *(float *)(lVar7 + lVar6 * 0x10);
      *(float *)(lVar7 + lVar6 * 0x10) = *(float *)(lVar7 + lVar15 * 0x10);
      *(float *)(lVar7 + lVar15 * 0x10) = uVar2;
      lVar7 = *matrix;
      uVar2 = *(float *)(lVar7 + 4 + lVar6 * 0x10);
      *(float *)(lVar7 + 4 + lVar6 * 0x10) = *(float *)(lVar7 + 4 + lVar15 * 0x10);
      *(float *)(lVar7 + 4 + lVar15 * 0x10) = uVar2;
      lVar7 = *matrix;
      uVar2 = *(float *)(lVar7 + 8 + lVar6 * 0x10);
      *(float *)(lVar7 + 8 + lVar6 * 0x10) = *(float *)(lVar7 + 8 + lVar15 * 0x10);
      *(float *)(lVar7 + 8 + lVar15 * 0x10) = uVar2;
    }
    lVar7 = *matrix;
    *(int *)((longlong)aiStack_78 + lVar16 + 0x10) = iVar9;
    *(int *)((longlong)aiStack_78 + lVar16) = iVar10;
    fVar18 = *(float *)(lVar7 + lVar15 * 0x14);
    if (fVar18 == 0.0) goto LAB_18276a486;
    *(float *)(lVar7 + lVar15 * 0x14) = hfFloat(0x3f800000u);
    lVar6 = lVar15 * 0x10;
    lVar7 = lVar15 * 0x10 + 8;
    fVar18 = fVar4 / fVar18;
    lVar8 = 0;
    *(float *)(*matrix + lVar6) = fVar18 * *(float *)(*matrix + lVar6);
    *(float *)(*matrix + 4 + lVar6) = fVar18 * *(float *)(*matrix + 4 + lVar6);
    *(float *)(*matrix + lVar7) = fVar18 * *(float *)(*matrix + lVar7);
    do {
      if (lVar8 != lVar15) {
        lVar1 = lVar13 + lVar15 * -4;
        fVar18 = *(float *)(*matrix + lVar13);
        *(float *)(*matrix + lVar13) = 0;
        lVar3 = *matrix;
        *(float *)(lVar3 + lVar1) = *(float *)(lVar3 + lVar1) - fVar18 * *(float *)(lVar3 + lVar6);
        lVar3 = *matrix;
        *(float *)(lVar3 + 4 + lVar1) =
             *(float *)(lVar3 + 4 + lVar1) - fVar18 * *(float *)(lVar3 + 4 + lVar6);
        lVar1 = *matrix + (2 - lVar15) * 4;
        *(float *)(lVar1 + lVar13) =
             *(float *)(lVar1 + lVar13) - fVar18 * *(float *)(*matrix + lVar7);
      }
      lVar8 = lVar8 + 1;
      lVar13 = lVar13 + 0x10;
    } while (lVar8 < 3);
    lVar16 = lVar16 + 4;
  } while (lVar16 < 0xc);
  do {
    iVar9 = *(int *)((longlong)aiStack_78 + lVar11 + 8);
    lVar15 = (longlong)iVar9;
    iVar10 = *(int *)((longlong)aiStack_78 + lVar11 + 0x18);
    lVar16 = (longlong)iVar10;
    if (iVar10 != iVar9) {
      lVar13 = *matrix;
      uVar2 = *(float *)(lVar13 + lVar16 * 4);
      *(float *)(lVar13 + lVar16 * 4) = *(float *)(lVar13 + lVar15 * 4);
      *(float *)(lVar13 + lVar15 * 4) = uVar2;
      lVar13 = *matrix;
      uVar2 = *(float *)(lVar13 + 0x10 + lVar16 * 4);
      *(float *)(lVar13 + 0x10 + lVar16 * 4) = *(float *)(lVar13 + 0x10 + lVar15 * 4);
      *(float *)(lVar13 + 0x10 + lVar15 * 4) = uVar2;
      lVar13 = *matrix;
      uVar2 = *(float *)(lVar13 + 0x20 + lVar16 * 4);
      *(float *)(lVar13 + 0x20 + lVar16 * 4) = *(float *)(lVar13 + 0x20 + lVar15 * 4);
      *(float *)(lVar13 + 0x20 + lVar15 * 4) = uVar2;
    }
    lVar11 = lVar11 + -4;
  } while (-9 < lVar11);
LAB_18276a486:
  return;
}inline const double _DAT_183658ce8=[](){const uint64_t w=13830554455654793216ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_18365dcb8=hfFloat(1176256512u);
inline const float _DAT_18390dd9c=hfFloat(1141800960u);
inline const float _DAT_183c96f2c=hfFloat(3230872371u);
inline const double _DAT_183fb40a0=[](){const uint64_t w=4614303235045626430ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_183fd0848=[](){const uint64_t w=4614662735876673198ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840053f0=[](){const uint64_t w=4606763247068142073ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184005408=[](){const uint64_t w=4607402234309682591ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_1840086e8=hfFloat(1079334229u);
inline const float _DAT_1840dc010=hfFloat(1038845214u);
inline const float _DAT_1840dc1ac=hfFloat(3186328862u);
inline const double _DAT_1840f3250=[](){const uint64_t w=4656510908468559872ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840f33b8=[](){const uint64_t w=13879882945323335680ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463a00=[](){const uint64_t w=13822740309769168946ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18447c670=[](){const uint64_t w=4594864673287022642ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18447c7f0=[](){const uint64_t w=4618806834672996926ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848083d8=[](){const uint64_t w=4585770497123806343ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848083e0=[](){const uint64_t w=4588084488509516782ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848083e8=[](){const uint64_t w=4589030497722354540ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848083f0=[](){const uint64_t w=4590098794373471503ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848083f8=[](){const uint64_t w=4592272543857017672ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808400=[](){const uint64_t w=4592471353835827581ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808408=[](){const uint64_t w=4592942338836500347ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808410=[](){const uint64_t w=4593429539548431740ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808418=[](){const uint64_t w=4594952998754811520ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808420=[](){const uint64_t w=4596180115398748873ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808428=[](){const uint64_t w=4597498389280245923ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808430=[](){const uint64_t w=4598299602690767948ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808438=[](){const uint64_t w=4599215167847906708ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808440=[](){const uint64_t w=4600975651917006163ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808448=[](){const uint64_t w=4601511380583055774ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808450=[](){const uint64_t w=4602086403326990979ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808458=[](){const uint64_t w=4602137391702069142ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808460=[](){const uint64_t w=4602538269343883737ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808468=[](){const uint64_t w=4602596559922050993ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808470=[](){const uint64_t w=4602855497568473036ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808478=[](){const uint64_t w=4603083936547285990ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808480=[](){const uint64_t w=4603164412681376405ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808488=[](){const uint64_t w=4603280901296845054ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808490=[](){const uint64_t w=4603349461584563550ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808498=[](){const uint64_t w=4603718767474376484ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084a0=[](){const uint64_t w=4603728976595200497ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084a8=[](){const uint64_t w=4603960198010453232ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084b0=[](){const uint64_t w=4604760954484856344ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084b8=[](){const uint64_t w=4605187314655291305ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084c0=[](){const uint64_t w=4605200228284969307ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084c8=[](){const uint64_t w=4605492702811976736ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084d0=[](){const uint64_t w=4606014980210426270ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084d8=[](){const uint64_t w=4606516371211741473ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084e0=[](){const uint64_t w=4607306801943707501ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084e8=[](){const uint64_t w=4607542034810624646ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084f0=[](){const uint64_t w=4607853061210132606ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848084f8=[](){const uint64_t w=4607885299791215974ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808500=[](){const uint64_t w=4608073376934608401ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808508=[](){const uint64_t w=4609799635418255934ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808510=[](){const uint64_t w=4610421527123513184ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808518=[](){const uint64_t w=4610558075102286353ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808520=[](){const uint64_t w=4610942652511986676ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808528=[](){const uint64_t w=4611346000695250297ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808530=[](){const uint64_t w=4611598989620691500ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808538=[](){const uint64_t w=4611727527134627658ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808540=[](){const uint64_t w=4611974045628146027ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808548=[](){const uint64_t w=4612016343845673856ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808550=[](){const uint64_t w=4612084030135575268ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808558=[](){const uint64_t w=4612325496970665012ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808560=[](){const uint64_t w=4612356660839754902ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808568=[](){const uint64_t w=4612576976561978897ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808570=[](){const uint64_t w=4612725966730018196ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808578=[](){const uint64_t w=4612736175849941489ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808580=[](){const uint64_t w=4613418910220142394ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808588=[](){const uint64_t w=4614499902066717728ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808590=[](){const uint64_t w=4615414587474492318ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808598=[](){const uint64_t w=4616441095423545869ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085a0=[](){const uint64_t w=4617164217731805561ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085a8=[](){const uint64_t w=4617470996893465439ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085b0=[](){const uint64_t w=4618917241508858923ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085b8=[](){const uint64_t w=4621385617340643041ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085c0=[](){const uint64_t w=4623119052967259385ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085c8=[](){const uint64_t w=4625266644723816596ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085d0=[](){const uint64_t w=4627075319872152643ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085d8=[](){const uint64_t w=4627924440764725815ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085e0=[](){const uint64_t w=4631012416001926474ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085e8=[](){const uint64_t w=4631296268675171023ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085f0=[](){const uint64_t w=4631593975870465494ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848085f8=[](){const uint64_t w=4631593975871872869ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808600=[](){const uint64_t w=4635296479387985417ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808608=[](){const uint64_t w=4635856085632604389ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808610=[](){const uint64_t w=4641070387367089941ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808618=[](){const uint64_t w=4645029363568909500ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808620=[](){const uint64_t w=4645573986994460437ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808628=[](){const uint64_t w=4652712595571007128ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808630=[](){const uint64_t w=4655663101955232307ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808638=[](){const uint64_t w=4656101561072391146ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808640=[](){const uint64_t w=4659078775170199097ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808648=[](){const uint64_t w=4660682459531588760ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808650=[](){const uint64_t w=4661095579791957036ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808658=[](){const uint64_t w=4661632922763881259ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808660=[](){const uint64_t w=4665946244255312480ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808668=[](){const uint64_t w=4669079268814933742ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808670=[](){const uint64_t w=4669462596644464126ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808678=[](){const uint64_t w=4670449843882682976ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808680=[](){const uint64_t w=4672599379912072731ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184808688=[](){const uint64_t w=4673286396506322229ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_184808690=hfFloat(1183412695u);
inline const float _DAT_184808694=hfFloat(1197806353u);
inline const float _DAT_184808698=hfFloat(1301517845u);
inline const double _DAT_1848086a0=[](){const uint64_t w=13834149328794221679ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848086a8=[](){const uint64_t w=13834718037550026105ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848086b0=[](){const uint64_t w=13854668305529946831ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848086b8=[](){const uint64_t w=13854966012725241302ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848086c8=[](){const uint64_t w=13869968512491981718ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848086d0=[](){const uint64_t w=13880203162023259581ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848086d8=[](){const uint64_t w=13892085816921559600ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848086e0=[](){const uint64_t w=13892451305669709550ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1848086e8=[](){const uint64_t w=13894524841679676150ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_1854203cc=hfFloat(1140457472u);
inline const float _DAT_1854203d0=hfFloat(1141391360u);
inline const float _DAT_185857f20=hfFloat(1030116804u);
void JTM45_2987e30(longlong p,float value);
void JTM45_2987e60(longlong p,float value);
void JTM45_2987eb0(longlong p,float value);
void JTM45_2987f00(longlong p,uint value);
void JTM45_2987fb0(longlong p,float value);
void JTM45_2987fd0(longlong p,float value);
void JTM45_2987ff0(longlong p,float value);
void JTM45_2988010(longlong p,float value);
void JTM45_2988030(longlong p,uint8_t value);
void JTM45_29880a0(longlong p,uint8_t value);
void JTM45_29880e0(longlong p,float value);
void JTM45_2988100(longlong p,float value);
void JTM45_2988120(longlong p,float value);
void JTM45_2988140(longlong p,float value);
void JTM45_2988170(longlong p,float value);
void JTM45_2986f30(longlong p,float *input,float *output,uint frames);
void JTM45_2987380(longlong p,float *input,float *output,uint frames);
void JTM45_2987cb0(longlong p);
void JTM45_29882b0(longlong p);
void JTM45_2988680(longlong p);
void JTM45_2988a70(longlong p);
void JTM45_2988b80(longlong p);
void JTM45_2988c00(longlong p);
void JTM45_29892c0(longlong p);
void JTM45_2989390(longlong p);
void JTM45_29895e0(longlong p);
void JTM45_2b93320(longlong p,float *input,float *output,uint frames);
void JTM45_2987e30(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x10) = fVar1;
  return;
}
void JTM45_2987e60(longlong p,float value)
{
  uint uVar1;
  uVar1 = *(uint *)(p + 0x4b0);
  *(float *)(p + 0x498) = value;
  if (((uVar1 & 0xfffffffd) == 0) || (uVar1 == 3)) {
    JTM45_2988680(ha(p));
    uVar1 = *(uint *)(p + 0x4b0);
  }
  if (uVar1 - 1 < 3) {
    JTM45_29882b0(ha(p));
    return;
  }
  return;
}
void JTM45_2987eb0(longlong p,float value)
{
  uint uVar1;
  uVar1 = *(uint *)(p + 0x4b0);
  *(float *)(p + 0x49c) = value;
  if (((uVar1 & 0xfffffffd) == 0) || (uVar1 == 3)) {
    JTM45_2988680(ha(p));
    uVar1 = *(uint *)(p + 0x4b0);
  }
  if (uVar1 - 1 < 3) {
    JTM45_29882b0(ha(p));
    return;
  }
  return;
}
void JTM45_2987f00(longlong p,uint value)
{
  uint8_t (*pauVar1) [16];
  ulonglong *puVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  double *pdVar5;
  ulonglong uVar6;
  longlong lVar7;
  double *pdVar8;
  uint64_t *puVar9;
  uint64_t *puVar10;
  double dVar18;
  double dVar29;
  double dVar33;
  double dVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double dVar40;
  double *pdVar41;
  double *pdVar42;
  uint64_t uVar43;
  double dVar44;
  double dVar45;
  double *pdVar46;
  longlong lVar47;
  longlong lVar48;
  longlong lVar49;
  uint8_t (*pauVar50) [16];
  longlong lVar51;
  longlong lVar52;
  longlong lVar53;
  float fVar54;
  float value_00;
  float fVar55;
  float fVar56;
  double dVar57;
  double dVar58;
  *(uint *)(p + 0x4b0) = value;
  if (value == 1) {
    puVar10 = *(uint64_t **)(p + 0x60);
    *puVar10 = 0;
    puVar10[1] = 0;
    puVar10[2] = 0;
    puVar10[3] = 0;
    JTM45_29882b0(ha(p));
    return;
  }
  if (value != 0) {
    if (value - 2 < 2) {
      NumericFirstReset(ha(p + 0x128));
      NumericFirstReset(ha(p + 0x138));
      puVar10 = *(uint64_t **)(p + 0x60);
      *puVar10 = 0;
      puVar10[1] = 0;
      puVar10[2] = 0;
      puVar10[3] = 0;
      JTM45_29882b0(ha(p));
      puVar10 = *(uint64_t **)(p + 0xe8);
      *puVar10 = 0;
      puVar10[1] = 0;
      puVar10[2] = 0;
      puVar10[3] = 0;
      JTM45_2988680(ha(p));
    }
    return;
  }
  puVar10 = *(uint64_t **)(p + 0xe8);
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  fVar56 = _DAT_183c96d10;
  fVar54 = reyfx_powf(*(float *)(p + 0x49c),_DAT_183c96d10);
  fVar55 = *(float *)(p + 0x498);
  value_00 = _DAT_18365daec;
  if ((_DAT_18365daec < fVar55) && (value_00 = _DAT_1839a9b90, fVar55 <= _DAT_1839a9b90)) {
    value_00 = fVar55;
  }
  fVar55 = reyfx_powf(value_00,fVar56);
  dVar18 = _DAT_1848085e8;
  dVar44 = _DAT_184808470;
  puVar2 = (ulonglong *)(p + 200);
  puVar10 = (uint64_t *)*puVar2;
  dVar40 = (double)fVar55;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  dVar33 = dVar40 * _DAT_1840053f0;
  puVar10[4] = 0;
  puVar10[5] = 0;
  puVar10[6] = 0;
  puVar10[7] = 0;
  puVar10[8] = 0;
  puVar10[9] = 0;
  dVar33 = dVar33 - _DAT_184005408;
  puVar10[10] = 0;
  puVar10[0xb] = 0;
  puVar10[0xc] = 0;
  puVar10[0xd] = 0;
  puVar10[0xe] = 0;
  puVar10[0xf] = 0;
  puVar10 = *(uint64_t **)(p + 0xd0);
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10 = *(uint64_t **)(p + 0xd8);
  fVar56 = hfFloat(hfBits(fVar55) ^ _DAT_18365de00);
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  dVar45 = _DAT_184808528;
  puVar10 = *(uint64_t **)(p + 0xe0);
  dVar39 = (double)(fVar55 * fVar55) * _DAT_184808518;
  *puVar10 = 0;
  puVar10[1] = 0;
  dVar29 = _DAT_184808638 / dVar33;
  *(double *)*puVar2 = dVar18 / dVar33;
  *(double *)(*puVar2 + 8) = dVar18 / dVar33;
  dVar18 = _DAT_1848086b0 / dVar33;
  *(uint64_t *)(*puVar2 + 0x10) = 0;
  dVar57 = (double)fVar56 * dVar33;
  *(double *)(*puVar2 + 0x18) = dVar18;
  dVar38 = (double)fVar54;
  *(double *)(*puVar2 + 0x20) = dVar29;
  dVar18 = _DAT_1848086d0;
  dVar39 = dVar39 - dVar40 * dVar45;
  dVar36 = dVar38 * dVar45;
  *(double *)(*puVar2 + 0x28) = ((dVar39 - dVar44) * _DAT_184808650) / dVar57;
  *(uint64_t *)(*puVar2 + 0x30) = 0;
  *(double *)(*puVar2 + 0x38) = dVar18 / (dVar40 * dVar33);
  *(uint64_t *)(*puVar2 + 0x40) = 0;
  *(uint64_t *)(*puVar2 + 0x48) = 0;
  dVar18 = dVar38 * _DAT_183658ce8;
  dVar34 = (double)(fVar54 * fVar54);
  dVar57 = _DAT_184808670 / dVar57;
  dVar58 = dVar40 * _DAT_184808520;
  dVar35 = (dVar36 - dVar34 * dVar45) + dVar44;
  dVar37 = (dVar36 + dVar44) * _DAT_1848085f8;
  *(double *)(*puVar2 + 0x50) = ((dVar38 * _DAT_1848086a8 - dVar44) * _DAT_1848085f8) / dVar35;
  dVar29 = dVar18 * _DAT_184808688;
  dVar36 = (((dVar39 + dVar34 * dVar45) - dVar36) - dVar44) * _DAT_184808670;
  *(double *)(*puVar2 + 0x58) = (dVar18 * _DAT_184808608) / dVar35;
  *(double *)(*puVar2 + 0x60) = _DAT_1848086d8 / dVar33;
  dVar18 = dVar40 * _DAT_184808468;
  *(double *)(*puVar2 + 0x68) = dVar57;
  dVar57 = dVar34 * _DAT_184808538;
  *(double *)(*puVar2 + 0x70) = dVar29 / dVar35;
  dVar29 = dVar38 * _DAT_184808688;
  *(double *)(*puVar2 + 0x78) =
       dVar36 / ((((((dVar38 * _DAT_184808538 - dVar18) + dVar58 * dVar34) - dVar58 * dVar38) -
                  dVar57) + _DAT_184808478) * dVar40);
  **(uint64_t **)(p + 0xd0) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xd0) + 8) = 0;
  *(double *)(*(longlong *)(p + 0xd0) + 0x10) = dVar37 / dVar35;
  *(double *)(*(longlong *)(p + 0xd0) + 0x18) = dVar29 / dVar35;
  **(uint64_t **)(p + 0xd8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xd8) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xd8) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xd8) + 0x18) = 0x3ff0000000000000;
  **(uint64_t **)(p + 0xe0) = 0;
  uVar3 = *(ulonglong *)(p + 0x108);
  lVar48 = 0;
  uVar4 = *puVar2;
  dVar18 = _DAT_183650d00 / ((double)*(float *)(p + 4) + (double)*(float *)(p + 4));
  lVar53 = 2;
    lVar47 = uVar4 - uVar3;
    lVar49 = 4;
    pdVar46 = (double *)(uVar3 + 8);
    do {
      pdVar5 = pdVar46 + 4;
      pdVar46[-1] = dVar18 * *(double *)(lVar47 + -0x28 + (longlong)pdVar5);
      *pdVar46 = dVar18 * *(double *)(lVar47 + -0x20 + (longlong)pdVar5);
      pdVar46[1] = dVar18 * *(double *)(lVar47 + -0x18 + (longlong)pdVar5);
      pdVar46[2] = dVar18 * *(double *)(lVar47 + -0x10 + (longlong)pdVar5);
      lVar49 = lVar49 + -1;
      pdVar46 = pdVar5;
    } while (lVar49 != 0);
  pdVar46 = *(double **)(p + 0xd0);
  pdVar5 = *(double **)(p + 0x110);
  *pdVar5 = dVar18 * *pdVar46;
  pdVar5[1] = dVar18 * pdVar46[1];
  pdVar5[2] = dVar18 * pdVar46[2];
  pdVar5[3] = dVar18 * pdVar46[3];
  uVar3 = *(ulonglong *)(p + 0x100);
  uVar4 = *(ulonglong *)(p + 0x108);
  uVar6 = *(ulonglong *)(p + 0xf8);
    pdVar46 = (double *)(uVar4 + 8);
    lVar47 = uVar6 - uVar4;
    lVar49 = uVar3 - uVar4;
    lVar51 = 4;
    do {
      *(double *)((longlong)pdVar46 + lVar49 + -8) =
           *(double *)((longlong)pdVar46 + lVar47 + -8) - pdVar46[-1];
      *(double *)((longlong)pdVar46 + lVar49) = *(double *)((longlong)pdVar46 + lVar47) - *pdVar46;
      *(double *)(lVar49 + 8 + (longlong)pdVar46) =
           *(double *)(lVar47 + 8 + (longlong)pdVar46) - pdVar46[1];
      *(double *)((longlong)pdVar46 + lVar49 + 0x10) =
           *(double *)((longlong)pdVar46 + lVar47 + 0x10) - pdVar46[2];
      pdVar46 = pdVar46 + 4;
      lVar51 = lVar51 + -1;
    } while (lVar51 != 0);
  SatchOver_27d8aa0(ha(p + 0x100));
  puVar10 = *(uint64_t **)(p + 0x118);
  lVar52 = 4;
  lVar49 = 0;
  lVar47 = 0;
  lVar51 = 4;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  pauVar50 = *(uint8_t (**) [16])(p + 0x118);
  do {
    lVar7 = *(longlong *)(p + 0x100);
    dVar18 = *(double *)(*(longlong *)(p + 0xd8) + lVar49);
    lVar49 = lVar49 + 8;
    pdVar46 = (double *)(lVar47 + lVar7);
    dVar29 = dVar18 * pdVar46[1] + *(double *)(*pauVar50 + 8);
    {const double packHi=dVar29,packLo=dVar18 * *pdVar46 + *(double *)*pauVar50;auto*packDst=reinterpret_cast<double*>(&(*pauVar50));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar46 = (double *)(lVar47 + 0x10 + lVar7);
    lVar47 = lVar47 + 0x20;
    dVar29 = pdVar46[1] * dVar18 + *(double *)(pauVar50[1] + 8);
    {const double packHi=dVar29,packLo=*pdVar46 * dVar18 + *(double *)pauVar50[1];auto*packDst=reinterpret_cast<double*>(&(pauVar50[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar51 = lVar51 + -1;
  } while (lVar51 != 0);
  uVar3 = *(ulonglong *)(p + 0x108);
  uVar4 = *(ulonglong *)(p + 0xf8);
    lVar47 = uVar4 - uVar3;
    pdVar46 = (double *)(uVar3 + 8);
    lVar49 = 4;
    do {
      pdVar46[-1] = *(double *)(lVar47 + -8 + (longlong)pdVar46) + pdVar46[-1];
      *pdVar46 = *(double *)(lVar47 + (longlong)pdVar46) + *pdVar46;
      pdVar46[1] = *(double *)(lVar47 + 8 + (longlong)pdVar46) + pdVar46[1];
      pdVar46[2] = *(double *)(lVar47 + 0x10 + (longlong)pdVar46) + pdVar46[2];
      pdVar46 = pdVar46 + 4;
      lVar49 = lVar49 + -1;
    } while (lVar49 != 0);
  puVar10 = (uint64_t *)*puVar2;
  lVar47 = 0;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10[4] = 0;
  puVar10[5] = 0;
  puVar10[6] = 0;
  puVar10[7] = 0;
  puVar10[8] = 0;
  puVar10[9] = 0;
  puVar10[10] = 0;
  puVar10[0xb] = 0;
  puVar10[0xc] = 0;
  puVar10[0xd] = 0;
  puVar10[0xe] = 0;
  puVar10[0xf] = 0;
  do {
    lVar49 = 0;
    pauVar50 = (uint8_t (*) [16])(*puVar2 + lVar47);
    lVar51 = 4;
    do {
      lVar7 = *(longlong *)(p + 0x100);
      dVar18 = *(double *)(lVar47 + *(longlong *)(p + 0x108));
      lVar47 = lVar47 + 8;
      pdVar46 = (double *)(lVar49 + lVar7);
      dVar29 = dVar18 * pdVar46[1] + *(double *)(*pauVar50 + 8);
      {const double packHi=dVar29,packLo=dVar18 * *pdVar46 + *(double *)*pauVar50;auto*packDst=reinterpret_cast<double*>(&(*pauVar50));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar46 = (double *)(lVar49 + 0x10 + lVar7);
      lVar49 = lVar49 + 0x20;
      dVar29 = dVar18 * pdVar46[1] + *(double *)(pauVar50[1] + 8);
      {const double packHi=dVar29,packLo=dVar18 * *pdVar46 + *(double *)pauVar50[1];auto*packDst=reinterpret_cast<double*>(&(pauVar50[1]));packDst[0]=packLo;packDst[1]=packHi;}
      dVar29 = _UNK_183fc4ad8;
      dVar18 = _DAT_183fc4ad0;
      lVar51 = lVar51 + -1;
    } while (lVar51 != 0);
  } while (lVar47 < 0x80);
  pauVar50 = (uint8_t (*) [16])(*(longlong *)(p + 0x100) + 0x20);
  do {
    dVar57 = *(double *)(pauVar50[-2] + 8) * dVar29;
    {const double packHi=dVar57,packLo=*(double *)pauVar50[-2] * dVar18;auto*packDst=reinterpret_cast<double*>(&(pauVar50[-2]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar57 = dVar29 * *(double *)(pauVar50[-1] + 8);
    {const double packHi=dVar57,packLo=dVar18 * *(double *)pauVar50[-1];auto*packDst=reinterpret_cast<double*>(&(pauVar50[-1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar57 = *(double *)(*pauVar50 + 8) * dVar29;
    {const double packHi=dVar57,packLo=*(double *)*pauVar50 * dVar18;auto*packDst=reinterpret_cast<double*>(&(*pauVar50));packDst[0]=packLo;packDst[1]=packHi;}
    dVar57 = *(double *)(pauVar50[1] + 8) * dVar29;
    {const double packHi=dVar57,packLo=*(double *)pauVar50[1] * dVar18;auto*packDst=reinterpret_cast<double*>(&(pauVar50[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar53 = lVar53 + -1;
    pauVar50 = pauVar50 + 4;
  } while (lVar53 != 0);
  pdVar46 = *(double **)(p + 0x100);
  do {
    pdVar8 = *(double **)(p + 0x110);
    dVar18 = *pdVar46;
    pdVar41 = pdVar46 + 1;
    pdVar5 = pdVar46 + 2;
    pdVar42 = pdVar46 + 3;
    pdVar46 = pdVar46 + 4;
    *(double *)(lVar48 + *(longlong *)(p + 0xd0)) =
         *pdVar41 * pdVar8[1] + *pdVar42 * pdVar8[3] + dVar18 * *pdVar8 + *pdVar5 * pdVar8[2];
    lVar48 = lVar48 + 8;
    lVar52 = lVar52 + -1;
  } while (lVar52 != 0);
  puVar10 = *(uint64_t **)(p + 0x118);
  puVar9 = *(uint64_t **)(p + 0xd8);
  uVar43 = puVar10[1];
  *puVar9 = *puVar10;
  puVar9[1] = uVar43;
  uVar43 = puVar10[3];
  puVar9[2] = puVar10[2];
  puVar9[3] = uVar43;
  pdVar46 = *(double **)(p + 0x118);
  pdVar5 = *(double **)(p + 0x110);
  **(double **)(p + 0x120) =
       pdVar46[1] * pdVar5[1] + pdVar46[3] * pdVar5[3] + *pdVar46 * *pdVar5 + pdVar46[2] * pdVar5[2]
  ;
  pdVar46 = *(double **)(p + 0xe0);
  pdVar5 = *(double **)(p + 0x120);
  *pdVar46 = *pdVar46 + *pdVar5;
  pdVar46[1] = pdVar5[1] + pdVar46[1];
  return;
}
void JTM45_2987fb0(longlong p,float value)
{
  *(float *)(p + 0x4a0) = value;
  JTM45_2988c00(ha(p));
  return;
}
void JTM45_2987fd0(longlong p,float value)
{
  *(float *)(p + 0x4a4) = value;
  JTM45_2988c00(ha(p));
  return;
}
void JTM45_2987ff0(longlong p,float value)
{
  *(float *)(p + 0x4a8) = value;
  JTM45_2988c00(ha(p));
  return;
}
void JTM45_2988010(longlong p,float value)
{
  *(float *)(p + 0x4ac) = value;
  JTM45_29892c0(ha(p));
  return;
}
void JTM45_2988030(longlong p,uint8_t value)
{
  *(uint8_t *)(p + 0xc) = value;
  if (value != '\0') {
    NumericOSReset(ha(p + 0x394));
    NumericOSReset(ha(p + 0x3b4));
    NumericOSReset(ha(p + 0x3d4));
    NumericOSReset(ha(p + 0x3f4));
    NumericOSReset(ha(p + 0x414));
    NumericOSReset(ha(p + 0x434));
  }
  return;
}
void JTM45_29880a0(longlong p,uint8_t value)
{
  *(uint8_t *)(p + 0xd) = value;
  JTM45_2989390(ha(p));
  if (*(char *)(p + 0xd) == '\0') {
    return;
  }
  ChampReset2(ha(p + 0x454));
  ChampReset2(ha(p + 0x464));
  return;
}
void JTM45_29880e0(longlong p,float value)
{
  *(float *)(p + 0x370) = value * _DAT_18390dd9c;
  return;
}
void JTM45_2988100(longlong p,float value)
{
  *(float *)(p + 0x374) = value * _DAT_18365dd00;
  return;
}
void JTM45_2988120(longlong p,float value)
{
  *(float *)(p + 0x378) = value * _DAT_18365dd00;
  return;
}
void JTM45_2988140(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x38c) = fVar1;
  return;
}
void JTM45_2988170(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x390) = fVar1;
  return;
}
void JTM45_2986f30(longlong p,float *input,float *output,uint frames)
{
  float *pfVar1;
  bool bVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  float *pfVar8;
  float *pfVar9;
  longlong lVar10;
  ulonglong uVar11;
  uint uVar12;
  longlong lVar13;
  uint uVar14;
  float fVar15;
  uint auStackX_20 [2];
  lVar13 = (longlong)(int)frames;
  bVar2 = *(int *)(p + 0x4b0) - 2U < 2;
  if (bVar2) {
    fVar15 = nativeDecibels(_DAT_18365dc04);
    fVar15 = fVar15 * *(float *)(p + 0x10);
  }
  else {
    fVar15 = *(float *)(p + 0x10);
  }
  uVar14 = (int)frames >> 2;
  if (0 < (int)uVar14) {
    uVar11 = (ulonglong)uVar14;
    pfVar9 = input;
    pfVar8 = output;
    do {
      fVar3 = *pfVar9;
      fVar4 = pfVar9[1];
      fVar5 = pfVar9[2];
      fVar6 = pfVar9[3];
      pfVar9 = pfVar9 + 4;
      *pfVar8 = fVar3 * fVar15;
      pfVar8[1] = fVar4 * fVar15;
      pfVar8[2] = fVar5 * fVar15;
      pfVar8[3] = fVar6 * fVar15;
      uVar11 = uVar11 - 1;
      pfVar8 = pfVar8 + 4;
    } while (uVar11 != 0);
  }
  uVar12 = frames & 3;
  if (uVar12 == 1) {
LAB_182986fee:
    output[lVar13 + -1] = fVar15 * input[lVar13 + -1];
  }
  else {
    if (uVar12 == 2) {
LAB_182986fde:
      output[lVar13 + -2] = fVar15 * input[lVar13 + -2];
      goto LAB_182986fee;
    }
    if (uVar12 == 3) {
      output[lVar13 + -3] = fVar15 * input[lVar13 + -3];
      goto LAB_182986fde;
    }
  }
  if ((bVar2) && (*(float **)(p + 0x488) != output)) {
    NumericCopy(ha((longlong)*(float **)(p + 0x488)),ha((longlong)output),ha(lVar13 << 2));
  }
  iVar7 = *(int *)(p + 0x4b0);
  if ((iVar7 == 1) || (bVar2)) {
    if (*(char *)(p + 0xc) == '\0') {
      DS1_21c1010(ha(p + 0x18),hp<float>(output),hp<float>(output),frames);
    }
    else {
      auStackX_20[0] = frames;
      SD1_28bca70(ha(p + 0x394),hp<float>(output),hp<float>(*(float **)(p + 0x478)),hp<uint>(auStackX_20));
      DS1_21c1010(ha(p + 0x18),hp<float>(*(float **)(p + 0x478)),hp<float>(*(float **)(p + 0x478)),auStackX_20[0]);
      SD1_28bcc00(ha(p + 0x3b4),hp<float>(*(float **)(p + 0x478)),hp<float>(output),hp<uint>(auStackX_20));
    }
    TubeDriver_2b97e50(ha(p + 0x40),output,output,frames);
    iVar7 = *(int *)(p + 0x4b0);
  }
  if ((iVar7 != 0) && (!bVar2)) goto LAB_182987273;
  pfVar9 = output;
  if (bVar2) {
    pfVar9 = *(float **)(p + 0x488);
  }
  if (*(char *)(p + 0xc) == '\0') {
    DS1_21c1010(ha(p + 0xa0),hp<float>(pfVar9),hp<float>(pfVar9),frames);
  }
  else {
    auStackX_20[0] = frames;
    SD1_28bca70(ha(p + 0x3d4),hp<float>(pfVar9),hp<float>(*(float **)(p + 0x478)),hp<uint>(auStackX_20));
    DS1_21c1010(ha(p + 0xa0),hp<float>(*(float **)(p + 0x478)),hp<float>(*(float **)(p + 0x478)),auStackX_20[0]);
    SD1_28bcc00(ha(p + 0x3f4),hp<float>(*(float **)(p + 0x478)),hp<float>(pfVar9),hp<uint>(auStackX_20));
  }
  TubeDriver_2b97e50(ha(p + 200),pfVar9,pfVar9,frames);
  if (*(int *)(p + 0x4b0) == 2) {
    if (0 < (int)uVar14) {
      uVar11 = (ulonglong)uVar14;
      pfVar8 = output;
      do {
        pfVar1 = (float *)(((longlong)pfVar9 - (longlong)output) + (longlong)pfVar8);
        fVar15 = pfVar1[1];
        fVar3 = pfVar1[2];
        fVar4 = pfVar1[3];
        *pfVar8 = *pfVar1 + *pfVar8;
        pfVar8[1] = fVar15 + pfVar8[1];
        pfVar8[2] = fVar3 + pfVar8[2];
        pfVar8[3] = fVar4 + pfVar8[3];
        pfVar8 = pfVar8 + 4;
        uVar11 = uVar11 - 1;
      } while (uVar11 != 0);
    }
    if (uVar12 == 1) {
LAB_1829871bb:
      output[lVar13 + -1] = pfVar9[lVar13 + -1] + output[lVar13 + -1];
    }
    else {
      if (uVar12 == 2) {
LAB_1829871a8:
        output[lVar13 + -2] = pfVar9[lVar13 + -2] + output[lVar13 + -2];
        goto LAB_1829871bb;
      }
      if (uVar12 == 3) {
        output[lVar13 + -3] = pfVar9[lVar13 + -3] + output[lVar13 + -3];
        goto LAB_1829871a8;
      }
    }
    lVar10 = p + 0x128;
  }
  else {
    if (*(int *)(p + 0x4b0) != 3) goto LAB_182987273;
    if (0 < (int)uVar14) {
      uVar11 = (ulonglong)uVar14;
      pfVar8 = output;
      do {
        pfVar1 = (float *)(((longlong)pfVar9 - (longlong)output) + (longlong)pfVar8);
        fVar15 = pfVar1[1];
        fVar3 = pfVar1[2];
        fVar4 = pfVar1[3];
        *pfVar8 = *pfVar1 + *pfVar8;
        pfVar8[1] = fVar15 + pfVar8[1];
        pfVar8[2] = fVar3 + pfVar8[2];
        pfVar8[3] = fVar4 + pfVar8[3];
        pfVar8 = pfVar8 + 4;
        uVar11 = uVar11 - 1;
      } while (uVar11 != 0);
    }
    if (uVar12 == 1) {
LAB_18298724b:
      output[lVar13 + -1] = pfVar9[lVar13 + -1] + output[lVar13 + -1];
    }
    else {
      if (uVar12 == 2) {
LAB_182987238:
        output[lVar13 + -2] = pfVar9[lVar13 + -2] + output[lVar13 + -2];
        goto LAB_18298724b;
      }
      if (uVar12 == 3) {
        output[lVar13 + -3] = pfVar9[lVar13 + -3] + output[lVar13 + -3];
        goto LAB_182987238;
      }
    }
    lVar10 = p + 0x138;
  }
  FUN_181ff5540(ha(lVar10),ha(output),ha(output),frames);
LAB_182987273:
  if (*(char *)(p + 0xc) == '\0') {
    DS1_21c1010(ha(p + 0x148),hp<float>(output),hp<float>(output),frames);
  }
  else {
    auStackX_20[0] = frames;
    SD1_28bca70(ha(p + 0x414),hp<float>(output),hp<float>(*(float **)(p + 0x478)),hp<uint>(auStackX_20));
    DS1_21c1010(ha(p + 0x148),hp<float>(*(float **)(p + 0x478)),hp<float>(*(float **)(p + 0x478)),auStackX_20[0]);
    SD1_28bcc00(ha(p + 0x434),hp<float>(*(float **)(p + 0x478)),hp<float>(output),hp<uint>(auStackX_20));
  }
  JTM45_2b93320(ha(p + 0x170),hp<float>(output),hp<float>(output),frames);
  fVar15 = _DAT_185857f20;
  if (0 < (int)uVar14) {
    uVar11 = (ulonglong)uVar14;
    pfVar9 = output;
    do {
      *pfVar9 = fVar15 * *pfVar9;
      pfVar9[1] = fVar15 * pfVar9[1];
      pfVar9[2] = fVar15 * pfVar9[2];
      pfVar9[3] = fVar15 * pfVar9[3];
      uVar11 = uVar11 - 1;
      pfVar9 = pfVar9 + 4;
    } while (uVar11 != 0);
  }
  if (uVar12 != 1) {
    if (uVar12 != 2) {
      if (uVar12 != 3) {
        return;
      }
      output[lVar13 + -3] = fVar15 * output[lVar13 + -3];
    }
    output[lVar13 + -2] = fVar15 * output[lVar13 + -2];
  }
  output[lVar13 + -1] = fVar15 * output[lVar13 + -1];
  return;
}
void JTM45_2987380(longlong p,float *input,float *output,uint frames)
{
alignas(32)std::array<unsigned char,352>nativeStack{};

  float fVar1;
  float fVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  float *pfVar6;
  float *pfVar7;
  float *pfVar8;
  uint uVar9;
  int iVar10;
  longlong lVar11;
  float *pfVar12;
  float *pfVar13;
  uint uVar14;
  ulonglong uVar15;
  uint uVar16;
  uint uVar17;
  int iVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  float fVar29;
auto&uStack_140=*reinterpret_cast<uint*>(nativeStack.data()+0);
auto&uStack_13c=*reinterpret_cast<uint*>(nativeStack.data()+4);
auto*afStack_120=reinterpret_cast<float*>(nativeStack.data()+32);
  fVar20 = *(float *)(p + 0x38c) / _DAT_185857f20;
  uVar17 = (int)frames >> 2;
  if (0 < (int)uVar17) {
    uVar15 = (ulonglong)uVar17;
    pfVar12 = input;
    pfVar13 = output;
    do {
      fVar1 = *pfVar12;
      fVar22 = pfVar12[1];
      fVar25 = pfVar12[2];
      fVar19 = pfVar12[3];
      pfVar12 = pfVar12 + 4;
      *pfVar13 = fVar1 * fVar20;
      pfVar13[1] = fVar22 * fVar20;
      pfVar13[2] = fVar25 * fVar20;
      pfVar13[3] = fVar19 * fVar20;
      uVar15 = uVar15 - 1;
      pfVar13 = pfVar13 + 4;
    } while (uVar15 != 0);
  }
  uVar16 = frames & 3;
  if (uVar16 == 1) {
LAB_182987481:
    output[(longlong)(int)frames + -1] = fVar20 * input[(longlong)(int)frames + -1];
  }
  else {
    if (uVar16 == 2) {
LAB_182987470:
      output[(longlong)(int)frames + -2] = fVar20 * input[(longlong)(int)frames + -2];
      goto LAB_182987481;
    }
    if (uVar16 == 3) {
      output[(longlong)(int)frames + -3] = fVar20 * input[(longlong)(int)frames + -3];
      goto LAB_182987470;
    }
  }
  uStack_13c = uVar17;
  DS1_1ff3100(ha(p + 0x1d0),hp<float>(output),hp<float>(output),frames);
  pfVar12 = output;
  uStack_140 = frames;
  if (*(char *)(p + 0xd) != '\0') {
    pfVar12 = *(float **)(p + 0x478);
    ChampUp2(ha(p + 0x454),output,pfVar12,&uStack_140);
  }
  fVar20 = _DAT_183650ce8;
  if (*(char *)(p + 0xe) == '\0') {
    DS1_21c1010(ha(p + 0x348),hp<float>(pfVar12),hp<float>(pfVar12),uStack_140);
  }
  else {
    iVar18 = 0;
    afStack_120[0] = 0.0;
    afStack_120[1] = 0.0;
    afStack_120[2] = 0.0;
    afStack_120[3] = 0.0;
    if (0 < (int)uStack_140) {
      pfVar13 = pfVar12;
      do {
        ChampPowerLookup(ha(p + 0x1f0),*pfVar13,**(float **)(p + 0x2d8),(*(float **)(p + 0x2d8))[1],
                      afStack_120);
        *pfVar13 = afStack_120[0];
        pfVar3 = *(float **)(p + 0x2c8);
        pfVar4 = *(float **)(p + 0x2c0);
        pfVar5 = *(float **)(p + 0x2e0);
        fVar28 = afStack_120[1] * *(float *)(p + 0x374);
        fVar1 = *(float *)(p + 0x370);
        fVar29 = afStack_120[2] * *(float *)(p + 0x378);
        fVar24 = fVar1 + *pfVar5;
        fVar22 = **(float **)(p + 0x2f0);
        fVar23 = fVar28 + pfVar5[1];
        fVar21 = fVar29 + pfVar5[2];
        pfVar5 = *(float **)(p + 0x2d8);
        fVar25 = pfVar5[1];
        fVar19 = *pfVar5;
        fVar2 = pfVar5[2];
        pfVar5 = *(float **)(p + 0x2b0);
        fVar26 =(fVar23 * pfVar3[1] + fVar24 * *pfVar3 + fVar21 * pfVar3[2]) + (fVar25 * pfVar4[1] + fVar19 * *pfVar4 + fVar2 * pfVar4[2]) + (fVar22 * *pfVar5);
        fVar27 =(fVar24 * pfVar3[4] + fVar23 * pfVar3[5] + fVar21 * pfVar3[6]) + (fVar19 * pfVar4[4] + fVar25 * pfVar4[5] + fVar2 * pfVar4[6]) + (fVar22 * pfVar5[1]);
        pfVar6 = *(float **)(p + 0x298);
        pfVar7 = *(float **)(p + 0x2a0);
        pfVar8 = *(float **)(p + 0x340);
        fVar25 =(fVar24 * pfVar3[8] + fVar23 * pfVar3[9] + fVar21 * pfVar3[10]) + (fVar19 * pfVar4[8] + fVar25 * pfVar4[9] + fVar2 * pfVar4[10]) + (fVar22 * pfVar5[2]);
        fVar22 =(fVar28 * pfVar7[1] + fVar1 * *pfVar7 + fVar29 * pfVar7[2]) + (fVar27 * pfVar6[1] + fVar26 * *pfVar6 + fVar25 * pfVar6[2]);
        if (*pfVar8 < fVar22) {
          iVar10 = *(int *)(p + 800);
          uVar15 = (ulonglong)iVar10;
          if (fVar22 < pfVar8[uVar15 * 3]) {
            uVar17 = 0;
            while (1 < iVar10) {
              uVar14 = (int)((uint)uVar15 + uVar17) >> 1;
              uVar9 = uVar14;
              if (pfVar8[(longlong)(int)uVar14 * 3] <= fVar22) {
                uVar9 = (uint)uVar15;
                uVar17 = uVar14;
              }
              uVar15 = (ulonglong)uVar9;
              iVar10 = uVar9 - uVar17;
            }
            lVar11 = (longlong)(int)uVar17;
            fVar19 = (fVar22 - pfVar8[lVar11 * 3]) / (pfVar8[lVar11 * 3 + 3] - pfVar8[lVar11 * 3]);
            fVar19 = (fVar20 - fVar19) * pfVar8[lVar11 * 3 + 1] + fVar19 * pfVar8[lVar11 * 3 + 4];
          }
          else {
            fVar19 = (fVar22 - pfVar8[uVar15 * 3]) * *(float *)(p + 0x330) + pfVar8[uVar15 * 3 + 1];
          }
        }
        else {
          fVar19 = (fVar22 - *pfVar8) * *(float *)(p + 0x32c) + pfVar8[1];
        }
        **(float **)(p + 0x2f0) = fVar19;
        iVar18 = iVar18 + 1;
        pfVar13 = pfVar13 + 1;
        **(float **)(p + 0x2d8) = **(float **)(p + 0x2f0) * **(float **)(p + 0x2b0) + fVar26;
        *(float *)(*(longlong *)(p + 0x2d8) + 4) =
             *(float *)(*(longlong *)(p + 0x2b0) + 4) * **(float **)(p + 0x2f0) + fVar27;
        *(float *)(*(longlong *)(p + 0x2d8) + 8) =
             *(float *)(*(longlong *)(p + 0x2b0) + 8) * **(float **)(p + 0x2f0) + fVar25;
        **(float **)(p + 0x2e8) = **(float **)(p + 0x2f0) * **(float **)(p + 0x2d0) + fVar22;
        **(float **)(p + 0x2e0) = fVar1;
        *(float *)(*(longlong *)(p + 0x2e0) + 4) = fVar28;
        *(float *)(*(longlong *)(p + 0x2e0) + 8) = fVar29;
      } while (iVar18 < (int)uStack_140);
    }
    uVar17 = uStack_13c;
  }
  if (*(char *)(p + 0xd) != '\0') {
    ChampDown2(ha(p + 0x464),pfVar12,output,&uStack_140);
  }
  FUN_181ff5540(ha(p + 0x37c),ha(output),ha(output),frames);
  fVar20 = *(float *)(p + 0x390);
  if (0 < (int)uVar17) {
    uVar15 = (ulonglong)uVar17;
    pfVar12 = output;
    do {
      *pfVar12 = fVar20 * *pfVar12;
      pfVar12[1] = fVar20 * pfVar12[1];
      pfVar12[2] = fVar20 * pfVar12[2];
      pfVar12[3] = fVar20 * pfVar12[3];
      uVar15 = uVar15 - 1;
      pfVar12 = pfVar12 + 4;
    } while (uVar15 != 0);
  }
  if (uVar16 != 1) {
    if (uVar16 != 2) {
      if (uVar16 != 3) goto LAB_182987944;
      output[(longlong)(int)frames + -3] = fVar20 * output[(longlong)(int)frames + -3];
    }
    output[(longlong)(int)frames + -2] = fVar20 * output[(longlong)(int)frames + -2];
  }
  output[(longlong)(int)frames + -1] = fVar20 * output[(longlong)(int)frames + -1];
LAB_182987944:
  return;
}
void JTM45_2987cb0(longlong p)
{
  uint64_t *puVar1;
  uint uVar2;
  puVar1 = *(uint64_t **)(p + 0x60);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1 = *(uint64_t **)(p + 0xe8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  NumericFirstReset(ha(p + 0x128));
  NumericFirstReset(ha(p + 0x138));
  puVar1 = *(uint64_t **)(p + 400);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  NumericBQReset(ha(p + 0x1d0));
  puVar1 = *(uint64_t **)(p + 0x2d8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2e0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2e8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2f0);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0x2d8) = _DAT_1854203cc;
  uVar2 = _DAT_1854203d0;
  *(float *)(*(longlong *)(p + 0x2d8) + 4) = hfFloat(0x3c1f7491u);
  *(float *)(*(longlong *)(p + 0x2d8) + 8) = uVar2;
  **(float **)(p + 0x2e0) = hfFloat(0x440e8000u);
  *(float *)(*(longlong *)(p + 0x2e0) + 4) = hfFloat(0x3e8a8d6cu);
  *(float *)(*(longlong *)(p + 0x2e0) + 8) = hfFloat(0x3c1f7491u);
  **(float **)(p + 0x2f0) = 0;
  NumericFirstReset(ha(p + 0x37c));
  NumericOSReset(ha(p + 0x394));
  NumericOSReset(ha(p + 0x3b4));
  NumericOSReset(ha(p + 0x3d4));
  NumericOSReset(ha(p + 0x3f4));
  NumericOSReset(ha(p + 0x414));
  NumericOSReset(ha(p + 0x434));
  *(uint64_t *)(p + 0x454) = 0;
  *(uint64_t *)(p + 0x45c) = 0;
  return;
}
void JTM45_29882b0(longlong p)
{
  uint8_t (*pauVar1) [16];
  ulonglong *puVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  double *pdVar5;
  ulonglong uVar6;
  longlong lVar7;
  double *pdVar8;
  uint64_t *puVar9;
  uint64_t *puVar10;
  double dVar18;
  double dVar29;
  double dVar33;
  double dVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double *pdVar40;
  double *pdVar41;
  uint64_t uVar42;
  double dVar43;
  double dVar44;
  double dVar45;
  double dVar46;
  double dVar47;
  double *pdVar48;
  longlong lVar49;
  longlong lVar50;
  longlong lVar51;
  uint8_t (*pauVar52) [16];
  longlong lVar53;
  longlong lVar54;
  longlong lVar55;
  float fVar56;
  float fVar57;
  double dVar58;
  float fVar59;
  fVar57 = _DAT_183c96d10;
  fVar56 = *(float *)(p + 0x498);
  fVar59 = _DAT_18365daec;
  if ((_DAT_18365daec < fVar56) && (fVar59 = _DAT_183f06600, fVar56 <= _DAT_183f06600)) {
    fVar59 = fVar56;
  }
  fVar56 = reyfx_powf(fVar59,_DAT_183c96d10);
  fVar57 = reyfx_powf(*(float *)(p + 0x49c),fVar57);
  dVar18 = _DAT_1848085f0;
  dVar46 = _DAT_184808528;
  dVar44 = _DAT_184808470;
  dVar43 = _DAT_1840f33b8;
  puVar10 = *(uint64_t **)(p + 0x40);
  puVar2 = (ulonglong *)(p + 0x40);
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10[4] = 0;
  puVar10[5] = 0;
  puVar10[6] = 0;
  puVar10[7] = 0;
  puVar10[8] = 0;
  puVar10[9] = 0;
  puVar10[10] = 0;
  puVar10[0xb] = 0;
  puVar10[0xc] = 0;
  puVar10[0xd] = 0;
  puVar10[0xe] = 0;
  puVar10[0xf] = 0;
  puVar10 = *(uint64_t **)(p + 0x48);
  dVar39 = (double)fVar56;
  fVar59 = hfFloat(hfBits(fVar56) ^ _DAT_18365de00);
  *puVar10 = 0;
  puVar10[1] = 0;
  dVar58 = dVar39 - _DAT_183650d00;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10 = *(uint64_t **)(p + 0x50);
  dVar37 = (double)(fVar56 * fVar56);
  dVar38 = dVar39 * dVar46;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10 = *(uint64_t **)(p + 0x58);
  dVar18 = dVar18 / dVar58;
  *puVar10 = 0;
  puVar10[1] = 0;
  dVar36 = dVar37 * dVar46;
  *(double *)*puVar2 = dVar18;
  *(double *)(*puVar2 + 8) = dVar18;
  *(uint64_t *)(*puVar2 + 0x10) = 0;
  *(double *)(*puVar2 + 0x18) = dVar18;
  *(double *)(*puVar2 + 0x20) = _DAT_1840f3250 / dVar58;
  *(double *)(*puVar2 + 0x28) = (((dVar38 - dVar36) + dVar44) * _DAT_184808648) / (dVar39 * dVar58);
  *(uint64_t *)(*puVar2 + 0x30) = 0;
  *(double *)(*puVar2 + 0x38) = dVar43 / ((double)fVar59 * dVar58);
  *(uint64_t *)(*puVar2 + 0x40) = 0;
  dVar45 = _DAT_184808518;
  dVar35 = (double)fVar57;
  *(uint64_t *)(*puVar2 + 0x48) = 0;
  dVar47 = _DAT_184808668;
  dVar34 = (double)(fVar57 * fVar57);
  dVar29 = _DAT_184808668 / (dVar39 * dVar58);
  dVar33 = (dVar35 * dVar46 - dVar34 * dVar45) + dVar44;
  *(double *)(*puVar2 + 0x50) = ((dVar35 * _DAT_1848086a8 - dVar44) * _DAT_1848085e0) / dVar33;
  *(double *)(*puVar2 + 0x58) = (dVar35 * _DAT_184808600) / dVar33;
  *(double *)(*puVar2 + 0x60) = dVar47 / dVar58;
  dVar18 = dVar35 * _DAT_184808680;
  *(double *)(*puVar2 + 0x68) = dVar29;
  *(double *)(*puVar2 + 0x70) = dVar18 / dVar33;
  dVar18 = _DAT_1848086b8;
  *(double *)(*puVar2 + 0x78) =
       (((((dVar36 - dVar38) + dVar34 * dVar45) - dVar35 * dVar46) - dVar44) * dVar47) /
       ((((dVar37 * dVar45 * dVar34 - dVar35 * dVar36) - dVar37 * dVar44) - dVar39 * dVar45 * dVar34
        ) + dVar35 * dVar38 + dVar39 * dVar44);
  **(double **)(p + 0x48) = dVar18 / dVar58;
  dVar18 = _DAT_1848086e0 / dVar58;
  *(double *)(*(longlong *)(p + 0x48) + 8) = dVar43 / dVar58;
  *(uint64_t *)(*(longlong *)(p + 0x48) + 0x10) = 0;
  *(double *)(*(longlong *)(p + 0x48) + 0x18) = dVar18;
  **(uint64_t **)(p + 0x50) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x50) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x50) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x50) + 0x18) = 0x3ff0000000000000;
  **(uint64_t **)(p + 0x58) = 0;
  uVar3 = *(ulonglong *)(p + 0x80);
  lVar50 = 0;
  uVar4 = *puVar2;
  dVar18 = _DAT_183650d00 / ((double)*(float *)(p + 4) + (double)*(float *)(p + 4));
  lVar55 = 2;
    lVar49 = uVar4 - uVar3;
    lVar51 = 4;
    pdVar48 = (double *)(uVar3 + 8);
    do {
      pdVar5 = pdVar48 + 4;
      pdVar48[-1] = dVar18 * *(double *)(lVar49 + -0x28 + (longlong)pdVar5);
      *pdVar48 = dVar18 * *(double *)(lVar49 + -0x20 + (longlong)pdVar5);
      pdVar48[1] = dVar18 * *(double *)(lVar49 + -0x18 + (longlong)pdVar5);
      pdVar48[2] = dVar18 * *(double *)(lVar49 + -0x10 + (longlong)pdVar5);
      lVar51 = lVar51 + -1;
      pdVar48 = pdVar5;
    } while (lVar51 != 0);
  pdVar48 = *(double **)(p + 0x48);
  pdVar5 = *(double **)(p + 0x88);
  *pdVar5 = dVar18 * *pdVar48;
  pdVar5[1] = dVar18 * pdVar48[1];
  pdVar5[2] = dVar18 * pdVar48[2];
  pdVar5[3] = dVar18 * pdVar48[3];
  uVar3 = *(ulonglong *)(p + 0x78);
  uVar4 = *(ulonglong *)(p + 0x80);
  uVar6 = *(ulonglong *)(p + 0x70);
    pdVar48 = (double *)(uVar4 + 8);
    lVar49 = uVar6 - uVar4;
    lVar51 = uVar3 - uVar4;
    lVar53 = 4;
    do {
      *(double *)((longlong)pdVar48 + lVar51 + -8) =
           *(double *)((longlong)pdVar48 + lVar49 + -8) - pdVar48[-1];
      *(double *)((longlong)pdVar48 + lVar51) = *(double *)((longlong)pdVar48 + lVar49) - *pdVar48;
      *(double *)(lVar51 + 8 + (longlong)pdVar48) =
           *(double *)(lVar49 + 8 + (longlong)pdVar48) - pdVar48[1];
      *(double *)((longlong)pdVar48 + lVar51 + 0x10) =
           *(double *)((longlong)pdVar48 + lVar49 + 0x10) - pdVar48[2];
      pdVar48 = pdVar48 + 4;
      lVar53 = lVar53 + -1;
    } while (lVar53 != 0);
  SatchOver_27d8aa0(ha(p + 0x78));
  puVar10 = *(uint64_t **)(p + 0x90);
  lVar54 = 4;
  lVar51 = 0;
  lVar49 = 0;
  lVar53 = 4;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  pauVar52 = *(uint8_t (**) [16])(p + 0x90);
  do {
    lVar7 = *(longlong *)(p + 0x78);
    dVar18 = *(double *)(*(longlong *)(p + 0x50) + lVar51);
    lVar51 = lVar51 + 8;
    pdVar48 = (double *)(lVar49 + lVar7);
    dVar29 = dVar18 * pdVar48[1] + *(double *)(*pauVar52 + 8);
    {const double packHi=dVar29,packLo=dVar18 * *pdVar48 + *(double *)*pauVar52;auto*packDst=reinterpret_cast<double*>(&(*pauVar52));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar48 = (double *)(lVar49 + 0x10 + lVar7);
    lVar49 = lVar49 + 0x20;
    dVar29 = pdVar48[1] * dVar18 + *(double *)(pauVar52[1] + 8);
    {const double packHi=dVar29,packLo=*pdVar48 * dVar18 + *(double *)pauVar52[1];auto*packDst=reinterpret_cast<double*>(&(pauVar52[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar53 = lVar53 + -1;
  } while (lVar53 != 0);
  uVar3 = *(ulonglong *)(p + 0x80);
  uVar4 = *(ulonglong *)(p + 0x70);
    lVar49 = uVar4 - uVar3;
    pdVar48 = (double *)(uVar3 + 8);
    lVar51 = 4;
    do {
      pdVar48[-1] = *(double *)(lVar49 + -8 + (longlong)pdVar48) + pdVar48[-1];
      *pdVar48 = *(double *)(lVar49 + (longlong)pdVar48) + *pdVar48;
      pdVar48[1] = *(double *)(lVar49 + 8 + (longlong)pdVar48) + pdVar48[1];
      pdVar48[2] = *(double *)(lVar49 + 0x10 + (longlong)pdVar48) + pdVar48[2];
      pdVar48 = pdVar48 + 4;
      lVar51 = lVar51 + -1;
    } while (lVar51 != 0);
  puVar10 = (uint64_t *)*puVar2;
  lVar49 = 0;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10[4] = 0;
  puVar10[5] = 0;
  puVar10[6] = 0;
  puVar10[7] = 0;
  puVar10[8] = 0;
  puVar10[9] = 0;
  puVar10[10] = 0;
  puVar10[0xb] = 0;
  puVar10[0xc] = 0;
  puVar10[0xd] = 0;
  puVar10[0xe] = 0;
  puVar10[0xf] = 0;
  do {
    lVar51 = 0;
    pauVar52 = (uint8_t (*) [16])(*puVar2 + lVar49);
    lVar53 = 4;
    do {
      lVar7 = *(longlong *)(p + 0x78);
      dVar18 = *(double *)(lVar49 + *(longlong *)(p + 0x80));
      lVar49 = lVar49 + 8;
      pdVar48 = (double *)(lVar51 + lVar7);
      dVar29 = dVar18 * pdVar48[1] + *(double *)(*pauVar52 + 8);
      {const double packHi=dVar29,packLo=dVar18 * *pdVar48 + *(double *)*pauVar52;auto*packDst=reinterpret_cast<double*>(&(*pauVar52));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar48 = (double *)(lVar51 + 0x10 + lVar7);
      lVar51 = lVar51 + 0x20;
      dVar29 = dVar18 * pdVar48[1] + *(double *)(pauVar52[1] + 8);
      {const double packHi=dVar29,packLo=dVar18 * *pdVar48 + *(double *)pauVar52[1];auto*packDst=reinterpret_cast<double*>(&(pauVar52[1]));packDst[0]=packLo;packDst[1]=packHi;}
      dVar29 = _UNK_183fc4ad8;
      dVar18 = _DAT_183fc4ad0;
      lVar53 = lVar53 + -1;
    } while (lVar53 != 0);
  } while (lVar49 < 0x80);
  pauVar52 = (uint8_t (*) [16])(*(longlong *)(p + 0x78) + 0x20);
  do {
    dVar33 = *(double *)(pauVar52[-2] + 8) * dVar29;
    {const double packHi=dVar33,packLo=*(double *)pauVar52[-2] * dVar18;auto*packDst=reinterpret_cast<double*>(&(pauVar52[-2]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar33 = dVar29 * *(double *)(pauVar52[-1] + 8);
    {const double packHi=dVar33,packLo=dVar18 * *(double *)pauVar52[-1];auto*packDst=reinterpret_cast<double*>(&(pauVar52[-1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar33 = *(double *)(*pauVar52 + 8) * dVar29;
    {const double packHi=dVar33,packLo=*(double *)*pauVar52 * dVar18;auto*packDst=reinterpret_cast<double*>(&(*pauVar52));packDst[0]=packLo;packDst[1]=packHi;}
    dVar33 = *(double *)(pauVar52[1] + 8) * dVar29;
    {const double packHi=dVar33,packLo=*(double *)pauVar52[1] * dVar18;auto*packDst=reinterpret_cast<double*>(&(pauVar52[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar55 = lVar55 + -1;
    pauVar52 = pauVar52 + 4;
  } while (lVar55 != 0);
  pdVar48 = *(double **)(p + 0x78);
  do {
    pdVar8 = *(double **)(p + 0x88);
    dVar18 = *pdVar48;
    pdVar40 = pdVar48 + 1;
    pdVar5 = pdVar48 + 2;
    pdVar41 = pdVar48 + 3;
    pdVar48 = pdVar48 + 4;
    *(double *)(lVar50 + *(longlong *)(p + 0x48)) =(*pdVar40 * pdVar8[1] + *pdVar41 * pdVar8[3]) + (dVar18 * *pdVar8 + *pdVar5 * pdVar8[2]);
    lVar50 = lVar50 + 8;
    lVar54 = lVar54 + -1;
  } while (lVar54 != 0);
  puVar10 = *(uint64_t **)(p + 0x90);
  puVar9 = *(uint64_t **)(p + 0x50);
  uVar42 = puVar10[1];
  *puVar9 = *puVar10;
  puVar9[1] = uVar42;
  uVar42 = puVar10[3];
  puVar9[2] = puVar10[2];
  puVar9[3] = uVar42;
  pdVar48 = *(double **)(p + 0x90);
  pdVar5 = *(double **)(p + 0x88);
  **(double **)(p + 0x98) =(pdVar48[1] * pdVar5[1] + pdVar48[3] * pdVar5[3]) + (*pdVar48 * *pdVar5 + pdVar48[2] * pdVar5[2]);
  pdVar48 = *(double **)(p + 0x58);
  pdVar5 = *(double **)(p + 0x98);
  *pdVar48 = *pdVar48 + *pdVar5;
  pdVar48[1] = pdVar5[1] + pdVar48[1];
  return;
}
void JTM45_2988680(longlong p)
{
  uint8_t (*pauVar1) [16];
  ulonglong *puVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  double *pdVar5;
  ulonglong uVar6;
  longlong lVar7;
  double *pdVar8;
  uint64_t *puVar9;
  uint64_t *puVar10;
  double dVar18;
  double dVar29;
  double dVar33;
  double dVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double dVar40;
  double *pdVar41;
  double *pdVar42;
  uint64_t uVar43;
  double dVar44;
  double dVar45;
  double *pdVar46;
  longlong lVar47;
  longlong lVar48;
  longlong lVar49;
  uint8_t (*pauVar50) [16];
  longlong lVar51;
  longlong lVar52;
  longlong lVar53;
  float fVar54;
  float value;
  float fVar55;
  float fVar56;
  double dVar57;
  double dVar58;
  fVar56 = _DAT_183c96d10;
  fVar54 = reyfx_powf(*(float *)(p + 0x49c),_DAT_183c96d10);
  fVar55 = *(float *)(p + 0x498);
  value = _DAT_18365daec;
  if ((_DAT_18365daec < fVar55) && (value = _DAT_1839a9b90, fVar55 <= _DAT_1839a9b90)) {
    value = fVar55;
  }
  fVar55 = reyfx_powf(value,fVar56);
  dVar18 = _DAT_1848085e8;
  dVar44 = _DAT_184808470;
  puVar2 = (ulonglong *)(p + 200);
  puVar10 = (uint64_t *)*puVar2;
  dVar40 = (double)fVar55;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  dVar33 = dVar40 * _DAT_1840053f0;
  puVar10[4] = 0;
  puVar10[5] = 0;
  puVar10[6] = 0;
  puVar10[7] = 0;
  puVar10[8] = 0;
  puVar10[9] = 0;
  dVar33 = dVar33 - _DAT_184005408;
  puVar10[10] = 0;
  puVar10[0xb] = 0;
  puVar10[0xc] = 0;
  puVar10[0xd] = 0;
  puVar10[0xe] = 0;
  puVar10[0xf] = 0;
  puVar10 = *(uint64_t **)(p + 0xd0);
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10 = *(uint64_t **)(p + 0xd8);
  fVar56 = hfFloat(hfBits(fVar55) ^ _DAT_18365de00);
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  dVar45 = _DAT_184808528;
  puVar10 = *(uint64_t **)(p + 0xe0);
  dVar39 = (double)(fVar55 * fVar55) * _DAT_184808518;
  *puVar10 = 0;
  puVar10[1] = 0;
  dVar29 = _DAT_184808638 / dVar33;
  *(double *)*puVar2 = dVar18 / dVar33;
  *(double *)(*puVar2 + 8) = dVar18 / dVar33;
  dVar18 = _DAT_1848086b0 / dVar33;
  *(uint64_t *)(*puVar2 + 0x10) = 0;
  dVar57 = (double)fVar56 * dVar33;
  *(double *)(*puVar2 + 0x18) = dVar18;
  dVar38 = (double)fVar54;
  *(double *)(*puVar2 + 0x20) = dVar29;
  dVar18 = _DAT_1848086d0;
  dVar39 = dVar39 - dVar40 * dVar45;
  dVar36 = dVar38 * dVar45;
  *(double *)(*puVar2 + 0x28) = ((dVar39 - dVar44) * _DAT_184808650) / dVar57;
  *(uint64_t *)(*puVar2 + 0x30) = 0;
  *(double *)(*puVar2 + 0x38) = dVar18 / (dVar40 * dVar33);
  *(uint64_t *)(*puVar2 + 0x40) = 0;
  *(uint64_t *)(*puVar2 + 0x48) = 0;
  dVar18 = dVar38 * _DAT_183658ce8;
  dVar34 = (double)(fVar54 * fVar54);
  dVar57 = _DAT_184808670 / dVar57;
  dVar58 = dVar40 * _DAT_184808520;
  dVar35 = (dVar36 - dVar34 * dVar45) + dVar44;
  dVar37 = (dVar36 + dVar44) * _DAT_1848085f8;
  *(double *)(*puVar2 + 0x50) = ((dVar38 * _DAT_1848086a8 - dVar44) * _DAT_1848085f8) / dVar35;
  dVar29 = dVar18 * _DAT_184808688;
  dVar36 = (((dVar39 + dVar34 * dVar45) - dVar36) - dVar44) * _DAT_184808670;
  *(double *)(*puVar2 + 0x58) = (dVar18 * _DAT_184808608) / dVar35;
  *(double *)(*puVar2 + 0x60) = _DAT_1848086d8 / dVar33;
  dVar18 = dVar40 * _DAT_184808468;
  *(double *)(*puVar2 + 0x68) = dVar57;
  dVar57 = dVar34 * _DAT_184808538;
  *(double *)(*puVar2 + 0x70) = dVar29 / dVar35;
  dVar29 = dVar38 * _DAT_184808688;
  *(double *)(*puVar2 + 0x78) =
       dVar36 / ((((((dVar38 * _DAT_184808538 - dVar18) + dVar58 * dVar34) - dVar58 * dVar38) -
                  dVar57) + _DAT_184808478) * dVar40);
  **(uint64_t **)(p + 0xd0) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xd0) + 8) = 0;
  *(double *)(*(longlong *)(p + 0xd0) + 0x10) = dVar37 / dVar35;
  *(double *)(*(longlong *)(p + 0xd0) + 0x18) = dVar29 / dVar35;
  **(uint64_t **)(p + 0xd8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xd8) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xd8) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xd8) + 0x18) = 0x3ff0000000000000;
  **(uint64_t **)(p + 0xe0) = 0;
  uVar3 = *(ulonglong *)(p + 0x108);
  lVar48 = 0;
  uVar4 = *puVar2;
  dVar18 = _DAT_183650d00 / ((double)*(float *)(p + 4) + (double)*(float *)(p + 4));
  lVar53 = 2;
    lVar47 = uVar4 - uVar3;
    lVar49 = 4;
    pdVar46 = (double *)(uVar3 + 8);
    do {
      pdVar5 = pdVar46 + 4;
      pdVar46[-1] = dVar18 * *(double *)(lVar47 + -0x28 + (longlong)pdVar5);
      *pdVar46 = dVar18 * *(double *)(lVar47 + -0x20 + (longlong)pdVar5);
      pdVar46[1] = dVar18 * *(double *)(lVar47 + -0x18 + (longlong)pdVar5);
      pdVar46[2] = dVar18 * *(double *)(lVar47 + -0x10 + (longlong)pdVar5);
      lVar49 = lVar49 + -1;
      pdVar46 = pdVar5;
    } while (lVar49 != 0);
  pdVar46 = *(double **)(p + 0xd0);
  pdVar5 = *(double **)(p + 0x110);
  *pdVar5 = dVar18 * *pdVar46;
  pdVar5[1] = dVar18 * pdVar46[1];
  pdVar5[2] = dVar18 * pdVar46[2];
  pdVar5[3] = dVar18 * pdVar46[3];
  uVar3 = *(ulonglong *)(p + 0x100);
  uVar4 = *(ulonglong *)(p + 0x108);
  uVar6 = *(ulonglong *)(p + 0xf8);
    pdVar46 = (double *)(uVar4 + 8);
    lVar47 = uVar6 - uVar4;
    lVar49 = uVar3 - uVar4;
    lVar51 = 4;
    do {
      *(double *)((longlong)pdVar46 + lVar49 + -8) =
           *(double *)((longlong)pdVar46 + lVar47 + -8) - pdVar46[-1];
      *(double *)((longlong)pdVar46 + lVar49) = *(double *)((longlong)pdVar46 + lVar47) - *pdVar46;
      *(double *)(lVar49 + 8 + (longlong)pdVar46) =
           *(double *)(lVar47 + 8 + (longlong)pdVar46) - pdVar46[1];
      *(double *)((longlong)pdVar46 + lVar49 + 0x10) =
           *(double *)((longlong)pdVar46 + lVar47 + 0x10) - pdVar46[2];
      pdVar46 = pdVar46 + 4;
      lVar51 = lVar51 + -1;
    } while (lVar51 != 0);
  SatchOver_27d8aa0(ha(p + 0x100));
  puVar10 = *(uint64_t **)(p + 0x118);
  lVar52 = 4;
  lVar49 = 0;
  lVar47 = 0;
  lVar51 = 4;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  pauVar50 = *(uint8_t (**) [16])(p + 0x118);
  do {
    lVar7 = *(longlong *)(p + 0x100);
    dVar18 = *(double *)(*(longlong *)(p + 0xd8) + lVar49);
    lVar49 = lVar49 + 8;
    pdVar46 = (double *)(lVar47 + lVar7);
    dVar29 = dVar18 * pdVar46[1] + *(double *)(*pauVar50 + 8);
    {const double packHi=dVar29,packLo=dVar18 * *pdVar46 + *(double *)*pauVar50;auto*packDst=reinterpret_cast<double*>(&(*pauVar50));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar46 = (double *)(lVar47 + 0x10 + lVar7);
    lVar47 = lVar47 + 0x20;
    dVar29 = pdVar46[1] * dVar18 + *(double *)(pauVar50[1] + 8);
    {const double packHi=dVar29,packLo=*pdVar46 * dVar18 + *(double *)pauVar50[1];auto*packDst=reinterpret_cast<double*>(&(pauVar50[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar51 = lVar51 + -1;
  } while (lVar51 != 0);
  uVar3 = *(ulonglong *)(p + 0x108);
  uVar4 = *(ulonglong *)(p + 0xf8);
    lVar47 = uVar4 - uVar3;
    pdVar46 = (double *)(uVar3 + 8);
    lVar49 = 4;
    do {
      pdVar46[-1] = *(double *)(lVar47 + -8 + (longlong)pdVar46) + pdVar46[-1];
      *pdVar46 = *(double *)(lVar47 + (longlong)pdVar46) + *pdVar46;
      pdVar46[1] = *(double *)(lVar47 + 8 + (longlong)pdVar46) + pdVar46[1];
      pdVar46[2] = *(double *)(lVar47 + 0x10 + (longlong)pdVar46) + pdVar46[2];
      pdVar46 = pdVar46 + 4;
      lVar49 = lVar49 + -1;
    } while (lVar49 != 0);
  puVar10 = (uint64_t *)*puVar2;
  lVar47 = 0;
  *puVar10 = 0;
  puVar10[1] = 0;
  puVar10[2] = 0;
  puVar10[3] = 0;
  puVar10[4] = 0;
  puVar10[5] = 0;
  puVar10[6] = 0;
  puVar10[7] = 0;
  puVar10[8] = 0;
  puVar10[9] = 0;
  puVar10[10] = 0;
  puVar10[0xb] = 0;
  puVar10[0xc] = 0;
  puVar10[0xd] = 0;
  puVar10[0xe] = 0;
  puVar10[0xf] = 0;
  do {
    lVar49 = 0;
    pauVar50 = (uint8_t (*) [16])(*puVar2 + lVar47);
    lVar51 = 4;
    do {
      lVar7 = *(longlong *)(p + 0x100);
      dVar18 = *(double *)(lVar47 + *(longlong *)(p + 0x108));
      lVar47 = lVar47 + 8;
      pdVar46 = (double *)(lVar49 + lVar7);
      dVar29 = dVar18 * pdVar46[1] + *(double *)(*pauVar50 + 8);
      {const double packHi=dVar29,packLo=dVar18 * *pdVar46 + *(double *)*pauVar50;auto*packDst=reinterpret_cast<double*>(&(*pauVar50));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar46 = (double *)(lVar49 + 0x10 + lVar7);
      lVar49 = lVar49 + 0x20;
      dVar29 = dVar18 * pdVar46[1] + *(double *)(pauVar50[1] + 8);
      {const double packHi=dVar29,packLo=dVar18 * *pdVar46 + *(double *)pauVar50[1];auto*packDst=reinterpret_cast<double*>(&(pauVar50[1]));packDst[0]=packLo;packDst[1]=packHi;}
      dVar29 = _UNK_183fc4ad8;
      dVar18 = _DAT_183fc4ad0;
      lVar51 = lVar51 + -1;
    } while (lVar51 != 0);
  } while (lVar47 < 0x80);
  pauVar50 = (uint8_t (*) [16])(*(longlong *)(p + 0x100) + 0x20);
  do {
    dVar57 = *(double *)(pauVar50[-2] + 8) * dVar29;
    {const double packHi=dVar57,packLo=*(double *)pauVar50[-2] * dVar18;auto*packDst=reinterpret_cast<double*>(&(pauVar50[-2]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar57 = dVar29 * *(double *)(pauVar50[-1] + 8);
    {const double packHi=dVar57,packLo=dVar18 * *(double *)pauVar50[-1];auto*packDst=reinterpret_cast<double*>(&(pauVar50[-1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar57 = *(double *)(*pauVar50 + 8) * dVar29;
    {const double packHi=dVar57,packLo=*(double *)*pauVar50 * dVar18;auto*packDst=reinterpret_cast<double*>(&(*pauVar50));packDst[0]=packLo;packDst[1]=packHi;}
    dVar57 = *(double *)(pauVar50[1] + 8) * dVar29;
    {const double packHi=dVar57,packLo=*(double *)pauVar50[1] * dVar18;auto*packDst=reinterpret_cast<double*>(&(pauVar50[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar53 = lVar53 + -1;
    pauVar50 = pauVar50 + 4;
  } while (lVar53 != 0);
  pdVar46 = *(double **)(p + 0x100);
  do {
    pdVar8 = *(double **)(p + 0x110);
    dVar18 = *pdVar46;
    pdVar41 = pdVar46 + 1;
    pdVar5 = pdVar46 + 2;
    pdVar42 = pdVar46 + 3;
    pdVar46 = pdVar46 + 4;
    *(double *)(lVar48 + *(longlong *)(p + 0xd0)) =(*pdVar41 * pdVar8[1] + *pdVar42 * pdVar8[3]) + (dVar18 * *pdVar8 + *pdVar5 * pdVar8[2]);
    lVar48 = lVar48 + 8;
    lVar52 = lVar52 + -1;
  } while (lVar52 != 0);
  puVar10 = *(uint64_t **)(p + 0x118);
  puVar9 = *(uint64_t **)(p + 0xd8);
  uVar43 = puVar10[1];
  *puVar9 = *puVar10;
  puVar9[1] = uVar43;
  uVar43 = puVar10[3];
  puVar9[2] = puVar10[2];
  puVar9[3] = uVar43;
  pdVar46 = *(double **)(p + 0x118);
  pdVar5 = *(double **)(p + 0x110);
  **(double **)(p + 0x120) =(pdVar46[1] * pdVar5[1] + pdVar46[3] * pdVar5[3]) + (*pdVar46 * *pdVar5 + pdVar46[2] * pdVar5[2]);
  pdVar46 = *(double **)(p + 0xe0);
  pdVar5 = *(double **)(p + 0x120);
  *pdVar46 = *pdVar46 + *pdVar5;
  pdVar46[1] = pdVar5[1] + pdVar46[1];
  return;
}
void JTM45_2988a70(longlong p)
{
  float fVar1;
  float c1;
  float fVar2;
  float fVar3;
  float afStackX_8 [2];
  float afStackX_10 [6];
  fVar1 = Echo_1ff29c0(_DAT_18365dcb8,*(float *)(p + 4));
  c1 = nativeDecibels(_DAT_183c96f2c);
  fVar2 = reyfx_powf(_DAT_18365dc68,_DAT_1840dc1ac);
  fVar2 = fVar2 * _DAT_18365dc4c;
  fVar3 = reyfx_powf(_DAT_18365dc68,_DAT_1840dc010);
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),fVar3 * _DAT_18365dc4c * fVar1 * c1,c1,fVar2 * fVar1,
                     _DAT_183650ce8,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x128),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void JTM45_2988b80(longlong p)
{
  float fVar1;
  float afStackX_8 [2];
  float afStackX_10 [6];
  fVar1 = Echo_1ff29c0(_DAT_18403d11c,*(float *)(p + 4));
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),fVar1 * _DAT_18365dc4c,0.0,fVar1 * _DAT_18365dc4c,
                     _DAT_183650ce8,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x138),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void JTM45_2988c00(longlong p)
{
  ulonglong *puVar1;
  float fVar2;
  uint8_t (*pauVar3) [16];
  ulonglong uVar4;
  uint64_t *puVar5;
  uint64_t *puVar6;
  double dVar15;
  double dVar16;
  double dVar27;
  double dVar30;
  double dVar31;
  double dVar32;
  double dVar33;
  double dVar34;
  double dVar35;
  double dVar36;
  double *pdVar37;
  double *pdVar38;
  uint64_t uVar39;
  double *pdVar40;
  double *pdVar41;
  longlong lVar42;
  longlong lVar43;
  double *pdVar44;
  longlong lVar45;
  longlong lVar46;
  longlong lVar47;
  longlong lVar48;
  longlong lVar49;
  float fVar50;
  double dVar51;
  double dVar52;
  double dVar53;
  double dVar54;
  double dVar55;
  double dVar56;
  dVar56 = _DAT_183fd0848;
  fVar2 = *(float *)(p + 0x4a0);
  fVar50 = _DAT_18365daec;
  if ((_DAT_18365daec < fVar2) && (fVar50 = _DAT_183650ce8, fVar2 <= _DAT_183650ce8)) {
    fVar50 = fVar2;
  }
  *(float *)(p + 0x4a0) = fVar50;
  dVar56 = reyfx_pow((double)fVar50,dVar56);
  puVar1 = (ulonglong *)(p + 0x170);
  puVar6 = (uint64_t *)*puVar1;
  fVar2 = *(float *)(p + 0x4a8);
  dVar36 = (double)*(float *)(p + 0x4a4);
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  dVar15 = dVar36 * _DAT_184808550;
  dVar33 = dVar36 * _DAT_184808448;
  puVar6[4] = 0;
  puVar6[5] = 0;
  puVar6[6] = 0;
  puVar6[7] = 0;
  puVar6[8] = 0;
  puVar6[9] = 0;
  puVar6[10] = 0;
  puVar6[0xb] = 0;
  puVar6 = *(uint64_t **)(p + 0x178);
  dVar32 = dVar36 * _DAT_1848084d0;
  dVar51 = (double)fVar2;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  puVar6 = *(uint64_t **)(p + 0x180);
  dVar53 = dVar51 * _DAT_1848084a0;
  dVar34 = dVar51 * dVar51;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  puVar6 = *(uint64_t **)(p + 0x188);
  dVar16 = dVar36 * _DAT_184808440;
  dVar31 = dVar33 * dVar51;
  *puVar6 = 0;
  puVar6[1] = 0;
  dVar55 = dVar36 * dVar36;
  dVar35 = ((((dVar53 + dVar15) - dVar36 * _DAT_184808450 * dVar34) + dVar16 * dVar51) -
           dVar34 * _DAT_1848084a0) + _DAT_184808578;
  *(double *)*puVar1 =
       ((((dVar36 * _DAT_1848086a0 - dVar51 * _DAT_184808490) - dVar31) - _DAT_184808560) *
       _DAT_184808660) / dVar35;
  dVar15 = (dVar32 + _DAT_1848084f0) * _DAT_184808620;
  *(double *)(*puVar1 + 8) = ((dVar32 + _DAT_1848084f0) * _DAT_184808678) / dVar35;
  *(double *)(*puVar1 + 0x10) = _DAT_1848086e8 / dVar35;
  *(double *)(*puVar1 + 0x20) = dVar15 / dVar35;
  dVar54 = ((((((((((dVar56 * _DAT_1848085d8 - dVar36 * _DAT_1848083f0) + dVar51 * _DAT_184808418) -
                  dVar56 * _DAT_1848085b0 * dVar34) + dVar36 * _DAT_1848083d8 * dVar34) -
                dVar55 * _DAT_1848083f8 * dVar51) + dVar55 * _DAT_184808410 * dVar34 +
                dVar56 * _DAT_1848085d0 * dVar36 + dVar56 * _DAT_1848085b0 * dVar51) -
              dVar36 * _DAT_1848083e0 * dVar51) - dVar55 * _DAT_184808488) - dVar34 * _DAT_184808418
            ) - dVar56 * _DAT_1848085a0 * dVar36 * dVar34) +
           dVar56 * _DAT_184808598 * dVar36 * dVar51 + _DAT_1848084a8;
  dVar52 = dVar36 * _DAT_1848084b8;
  dVar15 = dVar56 * _DAT_1848085a8;
  dVar53 = dVar51 * _DAT_184808428;
  dVar27 = dVar56 * _DAT_1848084e0;
  *(double *)(*puVar1 + 0x28) =
       ((((((((((dVar36 * _DAT_184808498 * dVar34 - dVar36 * _DAT_184808580) -
               dVar51 * _DAT_1848084b0) - dVar56 * _DAT_1848085c8) -
             dVar55 * _DAT_1848083e8 * dVar51) - dVar56 * _DAT_1848085c0 * dVar36) +
           dVar56 * _DAT_184808588 * dVar51) - dVar36 * _DAT_184808480 * dVar51) +
          dVar55 * _DAT_184808438 + dVar34 * _DAT_1848084c8 +
         dVar56 * _DAT_184808570 * dVar36 * dVar51) - _DAT_184808590) * _DAT_184808618) / dVar54;
  dVar55 = dVar56 * _DAT_1848085b8;
  dVar30 = dVar56 * _DAT_184808530;
  dVar56 = dVar56 * _DAT_184808510;
  dVar16 = _DAT_1848086c8 / dVar35;
  dVar53 = (((((((dVar52 + dVar15 + dVar53) - dVar36 * _DAT_184808420 * dVar34) - dVar27 * dVar51) +
              dVar36 * _DAT_184808420 * dVar51) - dVar34 * _DAT_184808430) + _DAT_1848084f8) *
           _DAT_184808628) / dVar54;
  *(double *)(*puVar1 + 0x30) = dVar53;
  *(double *)(*puVar1 + 0x40) = dVar16;
  dVar15 = dVar51 * _DAT_184808400;
  *(double *)(*puVar1 + 0x48) = dVar53;
  dVar53 = dVar36 * _DAT_184808500;
  dVar16 = dVar51 * _DAT_184808508;
  *(double *)(*puVar1 + 0x50) =
       ((((((dVar30 * dVar34 - dVar15) - dVar55) - dVar56 * dVar51) + dVar34 * _DAT_184808408) -
        _DAT_184808460) * _DAT_184808658) / dVar54;
  dVar34 = dVar34 * _DAT_184808458;
  **(double **)(p + 0x178) =
       ((dVar36 * _DAT_18447c670 + dVar16 + dVar53 * dVar51 + _DAT_18447c7f0) * _DAT_184808640) /
       dVar35;
  dVar56 = dVar51 * _DAT_183fb40a0;
  dVar53 = dVar36 * _DAT_184463a00;
  dVar15 = dVar51 * _DAT_1848084f0;
  dVar16 = ((dVar51 * _DAT_184808458 - dVar34) + _DAT_184808540) * _DAT_184808630;
  *(double *)(*(longlong *)(p + 0x178) + 8) =
       (((dVar33 - dVar31) - _DAT_184808560) * _DAT_184808610) / dVar35;
  dVar15 = ((dVar15 - dVar32) + dVar32 * dVar51) - _DAT_1848084f0;
  *(double *)(*(longlong *)(p + 0x178) + 0x10) = dVar16 / dVar35;
  dVar16 = dVar36 * _DAT_1848084d8;
  dVar15 = dVar15 * _DAT_184808548;
  **(double **)(p + 0x180) =
       (((dVar53 - dVar56) - dVar36 * _DAT_184808568 * dVar51) * _DAT_1848084c0) / dVar35;
  *(double *)(*(longlong *)(p + 0x180) + 8) = dVar15 / dVar35;
  dVar56 = (dVar51 * _DAT_1848084e8 + dVar16) * _DAT_184808558;
  *(double *)(*(longlong *)(p + 0x180) + 0x10) =
       ((_DAT_183650d00 - dVar51) * _DAT_184808578) / dVar35;
  **(double **)(p + 0x188) = dVar56 / dVar35;
  pdVar44 = (double *)*puVar1;
  lVar48 = 0;
  pauVar3 = *(uint8_t (**) [16])(p + 0x1b0);
  dVar56 = _DAT_183650d00 / ((double)*(float *)(p + 4) + (double)*(float *)(p + 4));
  if (((uint8_t (*) [16])(pdVar44 + 0xb) < pauVar3) || (ha(pauVar3[5] + 8) < ha(pdVar44))) {
    dVar15 = pdVar44[2];
    dVar16 = pdVar44[3];
    {const double packHi=dVar56 * pdVar44[1],packLo=dVar56 * *pdVar44;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
    dVar53 = pdVar44[4];
    dVar27 = pdVar44[5];
    {const double packHi=dVar16 * dVar56,packLo=dVar15 * dVar56;auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar15 = pdVar44[6];
    dVar16 = pdVar44[7];
    {const double packHi=dVar27 * dVar56,packLo=dVar53 * dVar56;auto*packDst=reinterpret_cast<double*>(&(pauVar3[2]));packDst[0]=packLo;packDst[1]=packHi;}
    {const double packHi=dVar16 * dVar56,packLo=dVar15 * dVar56;auto*packDst=reinterpret_cast<double*>(&(pauVar3[3]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar49 = 8;
  }
  else {
    lVar49 = 0;
  }
  lVar45 = (8U - lVar49 >> 2) + 1;
  lVar42 = lVar49 + lVar45 * 4;
  pdVar41 = (double *)(*pauVar3 + lVar49 * 8 + 8);
  lVar46 = lVar45;
  do {
    pdVar40 = pdVar41 + 4;
    pdVar41[-1] = dVar56 * *(double *)
                            ((uint8_t *)((longlong)pdVar44 + (-0x28 - (longlong)pauVar3)) +
                            (longlong)pdVar40);
    *pdVar41 = dVar56 * *(double *)
                         ((uint8_t *)((longlong)pdVar44 + (-0x20 - (longlong)pauVar3)) +
                         (longlong)pdVar40);
    pdVar41[1] = dVar56 * *(double *)
                           ((uint8_t *)((longlong)pdVar44 + (-0x18 - (longlong)pauVar3)) +
                           (longlong)pdVar40);
    pdVar41[2] = dVar56 * *(double *)
                           ((uint8_t *)((longlong)pdVar44 + (-0x10 - (longlong)pauVar3)) +
                           (longlong)pdVar40);
    lVar46 = lVar46 + -1;
    pdVar41 = pdVar40;
  } while (lVar46 != 0);
  if (lVar42 < 0xc) {
    lVar42 = 0xc - lVar42;
    pdVar41 = (double *)(pauVar3[lVar45 * 2] + lVar49 * 8);
    do {
      *pdVar41 = dVar56 * *(double *)
                           ((uint8_t *)((longlong)pdVar44 + (-8 - (longlong)pauVar3)) +
                           (longlong)(pdVar41 + 1));
      lVar42 = lVar42 + -1;
      pdVar41 = pdVar41 + 1;
    } while (lVar42 != 0);
  }
  pdVar44 = *(double **)(p + 0x178);
  pdVar41 = *(double **)(p + 0x1b8);
  *pdVar41 = dVar56 * *pdVar44;
  pdVar41[1] = dVar56 * pdVar44[1];
  pdVar41[2] = dVar56 * pdVar44[2];
  pdVar41[3] = dVar56 * pdVar44[3];
  pauVar3 = *(uint8_t (**) [16])(p + 0x1a8);
  pdVar44 = *(double **)(p + 0x1b0);
  pdVar41 = *(double **)(p + 0x1a0);
  lVar49=0;lVar49=0;
  pdVar40 = pdVar44 + lVar49 + 1;
  lVar42 = (longlong)pdVar41 - (longlong)pdVar44;
  lVar46 = (longlong)pauVar3 - (longlong)pdVar44;
  lVar45 = (8U - lVar49 >> 2) + 1;
  lVar49 = lVar49 + lVar45 * 4;
  do {
    *(double *)(lVar46 + -8 + (longlong)pdVar40) =
         *(double *)(lVar42 + -8 + (longlong)pdVar40) - pdVar40[-1];
    *(double *)(lVar46 + (longlong)pdVar40) = *(double *)(lVar42 + (longlong)pdVar40) - *pdVar40;
    *(double *)(lVar46 + 8 + (longlong)pdVar40) =
         *(double *)(lVar42 + 8 + (longlong)pdVar40) - pdVar40[1];
    *(double *)(lVar46 + 0x10 + (longlong)pdVar40) =
         *(double *)(lVar42 + 0x10 + (longlong)pdVar40) - pdVar40[2];
    pdVar40 = pdVar40 + 4;
    lVar45 = lVar45 + -1;
  } while (lVar45 != 0);
  if (lVar49 < 0xc) {
    pdVar40 = pdVar44 + lVar49;
    lVar49 = 0xc - lVar49;
    do {
      *(double *)((longlong)pdVar40 + ((longlong)pauVar3 - (longlong)pdVar44)) =
           *(double *)((longlong)pdVar40 + ((longlong)pdVar41 - (longlong)pdVar44)) - *pdVar40;
      pdVar40 = pdVar40 + 1;
      lVar49 = lVar49 + -1;
    } while (lVar49 != 0);
  }
  SatchDist_27944f0(ha(p + 0x1a8));
  puVar6 = *(uint64_t **)(p + 0x1c0);
  lVar45 = 3;
  lVar42 = 0;
  lVar49 = 0;
  lVar46 = 3;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  pauVar3 = *(uint8_t (**) [16])(p + 0x1c0);
  do {
    lVar43 = *(longlong *)(p + 0x1a8);
    dVar56 = *(double *)(*(longlong *)(p + 0x180) + lVar42);
    lVar42 = lVar42 + 8;
    pdVar44 = (double *)(lVar49 + lVar43);
    dVar15 = dVar56 * pdVar44[1] + *(double *)(*pauVar3 + 8);
    {const double packHi=dVar15,packLo=dVar56 * *pdVar44 + *(double *)*pauVar3;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar44 = (double *)(lVar49 + 0x10 + lVar43);
    lVar49 = lVar49 + 0x20;
    dVar15 = pdVar44[1] * dVar56 + *(double *)(pauVar3[1] + 8);
    {const double packHi=dVar15,packLo=*pdVar44 * dVar56 + *(double *)pauVar3[1];auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar46 = lVar46 + -1;
  } while (lVar46 != 0);
  pauVar3 = *(uint8_t (**) [16])(p + 0x1b0);
  pdVar44 = *(double **)(p + 0x1a0);
  if (((uint8_t (*) [16])(pdVar44 + 0xb) < pauVar3) || (ha(pauVar3[5] + 8) < ha(pdVar44))) {
    dVar56 = pdVar44[1] + *(double *)(*pauVar3 + 8);
    {const double packHi=dVar56,packLo=*pdVar44 + *(double *)*pauVar3;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
    dVar56 = pdVar44[3] + *(double *)(pauVar3[1] + 8);
    {const double packHi=dVar56,packLo=pdVar44[2] + *(double *)pauVar3[1];auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar56 = pdVar44[5] + *(double *)(pauVar3[2] + 8);
    {const double packHi=dVar56,packLo=pdVar44[4] + *(double *)pauVar3[2];auto*packDst=reinterpret_cast<double*>(&(pauVar3[2]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar56 = pdVar44[7] + *(double *)(pauVar3[3] + 8);
    {const double packHi=dVar56,packLo=pdVar44[6] + *(double *)pauVar3[3];auto*packDst=reinterpret_cast<double*>(&(pauVar3[3]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar49 = 8;
  }
  else {
    lVar49 = 0;
  }
  lVar43 = (longlong)pdVar44 - (longlong)pauVar3;
  pdVar41 = (double *)(*pauVar3 + lVar49 * 8 + 8);
  lVar47 = (8U - lVar49 >> 2) + 1;
  lVar42 = lVar49 + lVar47 * 4;
  lVar46 = lVar47;
  do {
    pdVar41[-1] = *(double *)(lVar43 + -8 + (longlong)pdVar41) + pdVar41[-1];
    *pdVar41 = *(double *)(lVar43 + (longlong)pdVar41) + *pdVar41;
    pdVar41[1] = *(double *)(lVar43 + 8 + (longlong)pdVar41) + pdVar41[1];
    pdVar41[2] = *(double *)(lVar43 + 0x10 + (longlong)pdVar41) + pdVar41[2];
    pdVar41 = pdVar41 + 4;
    lVar46 = lVar46 + -1;
  } while (lVar46 != 0);
  if (lVar42 < 0xc) {
    pdVar41 = (double *)(pauVar3[lVar47 * 2] + lVar49 * 8);
    lVar42 = 0xc - lVar42;
    do {
      *pdVar41 = *(double *)((longlong)pdVar41 + ((longlong)pdVar44 - (longlong)pauVar3)) + *pdVar41
      ;
      pdVar41 = pdVar41 + 1;
      lVar42 = lVar42 + -1;
    } while (lVar42 != 0);
  }
  puVar6 = (uint64_t *)*puVar1;
  lVar49 = 0;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  puVar6[4] = 0;
  puVar6[5] = 0;
  puVar6[6] = 0;
  puVar6[7] = 0;
  puVar6[8] = 0;
  puVar6[9] = 0;
  puVar6[10] = 0;
  puVar6[0xb] = 0;
  do {
    uVar4 = *puVar1;
    lVar46 = 0;
    lVar43 = 3;
    lVar42 = lVar49;
    do {
      lVar47 = *(longlong *)(p + 0x1a8);
      dVar56 = *(double *)(lVar42 + *(longlong *)(p + 0x1b0));
      lVar42 = lVar42 + 8;
      pdVar44 = (double *)(lVar46 + lVar47);
      dVar15 = dVar56 * pdVar44[1] + ((double *)(lVar49 + uVar4))[1];
      {const double packHi=dVar15,packLo=dVar56 * *pdVar44 + *(double *)(lVar49 + uVar4);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar49 + uVar4)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar44 = (double *)(lVar46 + 0x10 + lVar47);
      lVar46 = lVar46 + 0x20;
      pdVar41 = (double *)(lVar49 + 0x10 + uVar4);
      dVar15 = dVar56 * pdVar44[1] + pdVar41[1];
      {const double packHi=dVar15,packLo=dVar56 * *pdVar44 + *pdVar41;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar49 + 0x10 + uVar4)));packDst[0]=packLo;packDst[1]=packHi;}
      dVar56 = _UNK_183fc4ad8;
      dVar15 = _DAT_183fc4ad0;
      lVar43 = lVar43 + -1;
    } while (lVar43 != 0);
    lVar49 = lVar49 + 0x20;
  } while (lVar49 < 0x60);
  pauVar3 = *(uint8_t (**) [16])(p + 0x1a8);
  dVar16 = *(double *)(*pauVar3 + 8) * _UNK_183fc4ad8;
  {const double packHi=dVar16,packLo=*(double *)*pauVar3 * _DAT_183fc4ad0;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
  dVar16 = *(double *)(pauVar3[1] + 8) * dVar56;
  {const double packHi=dVar16,packLo=*(double *)pauVar3[1] * dVar15;auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar16 = *(double *)(pauVar3[2] + 8) * dVar56;
  {const double packHi=dVar16,packLo=*(double *)pauVar3[2] * dVar15;auto*packDst=reinterpret_cast<double*>(&(pauVar3[2]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar56 = *(double *)(pauVar3[3] + 8) * dVar56;
  {const double packHi=dVar56,packLo=*(double *)pauVar3[3] * dVar15;auto*packDst=reinterpret_cast<double*>(&(pauVar3[3]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar56 = *(double *)(pauVar3[4] + 8);
  *(double *)pauVar3[4] = *(double *)pauVar3[4] + *(double *)pauVar3[4];
  dVar15 = *(double *)pauVar3[5];
  *(double *)(pauVar3[4] + 8) = dVar56 + dVar56;
  dVar56 = *(double *)(pauVar3[5] + 8);
  *(double *)pauVar3[5] = dVar15 + dVar15;
  *(double *)(pauVar3[5] + 8) = dVar56 + dVar56;
  pdVar44 = *(double **)(p + 0x1a8);
  do {
    pdVar40 = *(double **)(p + 0x1b8);
    dVar56 = *pdVar44;
    pdVar37 = pdVar44 + 1;
    pdVar41 = pdVar44 + 2;
    pdVar38 = pdVar44 + 3;
    pdVar44 = pdVar44 + 4;
    *(double *)(lVar48 + *(longlong *)(p + 0x178)) =(*pdVar37 * pdVar40[1] + *pdVar38 * pdVar40[3]) + (dVar56 * *pdVar40 + *pdVar41 * pdVar40[2]);
    lVar48 = lVar48 + 8;
    lVar45 = lVar45 + -1;
  } while (lVar45 != 0);
  puVar6 = *(uint64_t **)(p + 0x1c0);
  puVar5 = *(uint64_t **)(p + 0x180);
  uVar39 = puVar6[1];
  *puVar5 = *puVar6;
  puVar5[1] = uVar39;
  uVar39 = puVar6[3];
  puVar5[2] = puVar6[2];
  puVar5[3] = uVar39;
  pdVar44 = *(double **)(p + 0x1c0);
  pdVar41 = *(double **)(p + 0x1b8);
  **(double **)(p + 0x1c8) =(pdVar44[1] * pdVar41[1] + pdVar44[3] * pdVar41[3]) + (*pdVar44 * *pdVar41 + pdVar44[2] * pdVar41[2]);
  pdVar44 = *(double **)(p + 0x188);
  pdVar41 = *(double **)(p + 0x1c8);
  *pdVar44 = *pdVar44 + *pdVar41;
  pdVar44[1] = pdVar41[1] + pdVar44[1];
  return;
}
void JTM45_29892c0(longlong p)
{
alignas(32)std::array<unsigned char,72>nativeStack{};

  float fVar1;
auto*afStack_28=reinterpret_cast<float*>(nativeStack.data()+0);
auto*afStack_20=reinterpret_cast<float*>(nativeStack.data()+8);
  fVar1 = reyfx_powf(_DAT_18365dc68,(*(float *)(p + 0x4ac) * _DAT_18365dc68) / _DAT_183672bfc);
  Echo_1ff87a0(hp<float>(afStack_20),hp<float>(afStack_28),_DAT_184808698,fVar1 * _DAT_1840086e8 * _DAT_184808690,
               _DAT_183650ce8,_DAT_184808698,_DAT_184808694,_DAT_183650ce8,*(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0x1d0),ha((longlong)afStack_20),ha((longlong)afStack_28));
  return;
}
void JTM45_2989390(longlong p)
{
  uint64_t *puVar1;
  uint uVar2;
  longlong *p_00;
  float fVar3;
  p_00 = (longlong *)(p + 0x280);
  puVar1 = (uint64_t *)*p_00;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1 = *(uint64_t **)(p + 0x288);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1 = *(uint64_t **)(p + 0x290);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x298);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2a0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2a8);
  *puVar1 = 0;
  puVar1[1] = 0;
  *(float *)(*p_00 + 4) = hfFloat(0xc6f42400u);
  *(float *)(*p_00 + 0x10) = hfFloat(0x3f000000u);
  *(float *)(*p_00 + 0x14) = hfFloat(0xc2480000u);
  *(float *)(*p_00 + 0x18) = hfFloat(0xbf000000u);
  *(float *)(*p_00 + 0x24) = hfFloat(0x47742400u);
  *(float *)(*(longlong *)(p + 0x288) + 4) = hfFloat(0xc6f42400u);
  *(float *)(*(longlong *)(p + 0x288) + 0x28) = hfFloat(0xc7742400u);
  **(float **)(p + 0x290) = hfFloat(0x46f42400u);
  **(float **)(p + 0x298) = hfFloat(0xbf800000u);
  **(float **)(p + 0x2a0) = hfFloat(0x3f800000u);
  **(float **)(p + 0x2a8) = hfFloat(0xc2488106u);
  if (*(char *)(p + 0xd) == '\0') {
    fVar3 = _DAT_183650ce8;
  }
  else {
    fVar3 = _DAT_18365dbe0;
  }
  Bassman59_290dc10(ha((longlong)p_00),fVar3 * *(float *)(p + 4));
  SD1_2863dc0(ha(p + 0x318),**(float **)(p + 0x2d0));
  uVar2 = _DAT_1854203cc;
  puVar1 = *(uint64_t **)(p + 0x2d8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2e0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2e8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x2f0);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0x2d8) = uVar2;
  uVar2 = _DAT_1854203d0;
  *(float *)(*(longlong *)(p + 0x2d8) + 4) = hfFloat(0x3c1f7491u);
  *(float *)(*(longlong *)(p + 0x2d8) + 8) = uVar2;
  **(float **)(p + 0x2e0) = hfFloat(0x440e8000u);
  *(float *)(*(longlong *)(p + 0x2e0) + 4) = hfFloat(0x3e8a8d6cu);
  *(float *)(*(longlong *)(p + 0x2e0) + 8) = hfFloat(0x3c1f7491u);
  **(float **)(p + 0x2f0) = 0;
  return;
}
void JTM45_29895e0(longlong p)
{
  float afStackX_8 [2];
  float afStackX_10 [6];
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),0.0,_DAT_183650ce8,_DAT_183fb42a8,_DAT_183650ce8,
                     *(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x37c),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void JTM45_2b93320(longlong p,float *input,float *output,uint frames)
{
  double dVar1;
  double dVar2;
  double dVar3;
  double *pdVar4;
  double *pdVar5;
  longlong lVar6;
  double dVar7;
  longlong lVar8;
  float *pfVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  lVar12 = (longlong)(int)frames;
  lVar11 = 0;
  if (3 < lVar12) {
    pfVar9 = output + 1;
    lVar10 = (longlong)input - (longlong)output;
    lVar8 = (lVar12 - 4U >> 2) + 1;
    lVar11 = lVar8 * 4;
    do {
      pdVar4 = *(double **)(p + 0x20);
      pdVar5 = *(double **)p;
      dVar7 = (double)*(float *)(lVar10 + -4 + (longlong)pfVar9);
      dVar1 = pdVar4[1];
      dVar2 = *pdVar4;
      dVar3 = pdVar4[2];
      *pdVar4 = dVar1 * pdVar5[1] + dVar2 * *pdVar5 + dVar3 * pdVar5[2] +
                dVar7 * **(double **)(p + 8);
      lVar6 = *(longlong *)p;
      *(double *)(*(longlong *)(p + 0x20) + 8) =
           dVar2 * *(double *)(lVar6 + 0x20) + dVar1 * *(double *)(lVar6 + 0x28) +
           dVar3 * *(double *)(lVar6 + 0x30) + dVar7 * *(double *)(*(longlong *)(p + 8) + 8);
      lVar6 = *(longlong *)p;
      *(double *)(*(longlong *)(p + 0x20) + 0x10) =
           dVar2 * *(double *)(lVar6 + 0x40) + dVar1 * *(double *)(lVar6 + 0x48) +
           dVar3 * *(double *)(lVar6 + 0x50) + dVar7 * *(double *)(*(longlong *)(p + 8) + 0x10);
      pdVar4 = *(double **)(p + 0x10);
      pfVar9[-1] = (float)(dVar1 * pdVar4[1] + dVar2 * *pdVar4 + dVar3 * pdVar4[2] +
                          dVar7 * **(double **)(p + 0x18));
      pdVar4 = *(double **)p;
      pdVar5 = *(double **)(p + 0x20);
      dVar7 = (double)*(float *)(lVar10 + (longlong)pfVar9);
      dVar1 = *pdVar5;
      dVar2 = pdVar5[1];
      dVar3 = pdVar5[2];
      *pdVar5 = dVar2 * pdVar4[1] + dVar1 * *pdVar4 + dVar3 * pdVar4[2] +
                dVar7 * **(double **)(p + 8);
      lVar6 = *(longlong *)p;
      *(double *)(*(longlong *)(p + 0x20) + 8) =
           dVar1 * *(double *)(lVar6 + 0x20) + dVar2 * *(double *)(lVar6 + 0x28) +
           dVar3 * *(double *)(lVar6 + 0x30) + dVar7 * *(double *)(*(longlong *)(p + 8) + 8);
      lVar6 = *(longlong *)p;
      *(double *)(*(longlong *)(p + 0x20) + 0x10) =
           dVar1 * *(double *)(lVar6 + 0x40) + dVar2 * *(double *)(lVar6 + 0x48) +
           dVar3 * *(double *)(lVar6 + 0x50) + dVar7 * *(double *)(*(longlong *)(p + 8) + 0x10);
      pdVar4 = *(double **)(p + 0x10);
      *pfVar9 = (float)(dVar2 * pdVar4[1] + dVar1 * *pdVar4 + dVar3 * pdVar4[2] +
                       dVar7 * **(double **)(p + 0x18));
      pdVar4 = *(double **)p;
      pdVar5 = *(double **)(p + 0x20);
      dVar7 = (double)*(float *)(lVar10 + 4 + (longlong)pfVar9);
      dVar1 = *pdVar5;
      dVar2 = pdVar5[1];
      dVar3 = pdVar5[2];
      *pdVar5 = dVar2 * pdVar4[1] + dVar1 * *pdVar4 + dVar3 * pdVar4[2] +
                dVar7 * **(double **)(p + 8);
      lVar6 = *(longlong *)p;
      *(double *)(*(longlong *)(p + 0x20) + 8) =
           dVar1 * *(double *)(lVar6 + 0x20) + dVar2 * *(double *)(lVar6 + 0x28) +
           dVar3 * *(double *)(lVar6 + 0x30) + dVar7 * *(double *)(*(longlong *)(p + 8) + 8);
      lVar6 = *(longlong *)p;
      *(double *)(*(longlong *)(p + 0x20) + 0x10) =
           dVar1 * *(double *)(lVar6 + 0x40) + dVar2 * *(double *)(lVar6 + 0x48) +
           dVar3 * *(double *)(lVar6 + 0x50) + dVar7 * *(double *)(*(longlong *)(p + 8) + 0x10);
      pdVar4 = *(double **)(p + 0x10);
      pfVar9[1] = (float)(dVar2 * pdVar4[1] + dVar1 * *pdVar4 + dVar3 * pdVar4[2] +
                         dVar7 * **(double **)(p + 0x18));
      pdVar4 = *(double **)p;
      pdVar5 = *(double **)(p + 0x20);
      dVar7 = (double)*(float *)(lVar10 + 8 + (longlong)pfVar9);
      dVar1 = pdVar5[1];
      dVar2 = *pdVar5;
      dVar3 = pdVar5[2];
      *pdVar5 = dVar1 * pdVar4[1] + dVar2 * *pdVar4 + dVar3 * pdVar4[2] +
                dVar7 * **(double **)(p + 8);
      lVar6 = *(longlong *)p;
      *(double *)(*(longlong *)(p + 0x20) + 8) =
           dVar2 * *(double *)(lVar6 + 0x20) + dVar1 * *(double *)(lVar6 + 0x28) +
           dVar3 * *(double *)(lVar6 + 0x30) + dVar7 * *(double *)(*(longlong *)(p + 8) + 8);
      lVar6 = *(longlong *)p;
      *(double *)(*(longlong *)(p + 0x20) + 0x10) =
           dVar2 * *(double *)(lVar6 + 0x40) + dVar1 * *(double *)(lVar6 + 0x48) +
           dVar3 * *(double *)(lVar6 + 0x50) + dVar7 * *(double *)(*(longlong *)(p + 8) + 0x10);
      pdVar4 = *(double **)(p + 0x10);
      pfVar9[2] = (float)(dVar1 * pdVar4[1] + dVar2 * *pdVar4 + dVar3 * pdVar4[2] +
                         dVar7 * **(double **)(p + 0x18));
      pfVar9 = pfVar9 + 4;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
  }
  if (lVar11 < lVar12) {
    pfVar9 = output + lVar11;
    lVar12 = lVar12 - lVar11;
    do {
      pdVar4 = *(double **)p;
      pdVar5 = *(double **)(p + 0x20);
      dVar7 = (double)*(float *)((longlong)pfVar9 + ((longlong)input - (longlong)output));
      dVar1 = pdVar5[1];
      dVar2 = *pdVar5;
      dVar3 = pdVar5[2];
      *pdVar5 = dVar1 * pdVar4[1] + dVar2 * *pdVar4 + dVar3 * pdVar4[2] +
                dVar7 * **(double **)(p + 8);
      lVar11 = *(longlong *)p;
      *(double *)(*(longlong *)(p + 0x20) + 8) =
           dVar2 * *(double *)(lVar11 + 0x20) + dVar1 * *(double *)(lVar11 + 0x28) +
           dVar3 * *(double *)(lVar11 + 0x30) + dVar7 * *(double *)(*(longlong *)(p + 8) + 8);
      lVar11 = *(longlong *)p;
      *(double *)(*(longlong *)(p + 0x20) + 0x10) =
           dVar2 * *(double *)(lVar11 + 0x40) + dVar1 * *(double *)(lVar11 + 0x48) +
           dVar3 * *(double *)(lVar11 + 0x50) + dVar7 * *(double *)(*(longlong *)(p + 8) + 0x10);
      pdVar4 = *(double **)(p + 0x10);
      *pfVar9 = (float)(dVar1 * pdVar4[1] + dVar2 * *pdVar4 + dVar3 * pdVar4[2] +
                       dVar7 * **(double **)(p + 0x18));
      pfVar9 = pfVar9 + 1;
      lVar12 = lVar12 + -1;
    } while (lVar12 != 0);
  }
  return;
}inline const float _DAT_183c96df8=hfFloat(1157234688u);
inline const float _DAT_183fa7200=hfFloat(925353388u);
inline const double _DAT_183fd0828=[](){const uint64_t w=4612217596254013557ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1840053a8=[](){const uint64_t w=4597224304216929263ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184005470=[](){const uint64_t w=4616721195882509953ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463750=[](){const uint64_t w=4589461867927959577ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463758=[](){const uint64_t w=4589959029176967503ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463760=[](){const uint64_t w=4590402420037615707ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463768=[](){const uint64_t w=4591184874497964607ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463770=[](){const uint64_t w=4591628265358612810ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463778=[](){const uint64_t w=4592462883451236904ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463780=[](){const uint64_t w=4595005135742350166ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463788=[](){const uint64_t w=4595297246895520941ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463798=[](){const uint64_t w=4595412779761580269ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844637a8=[](){const uint64_t w=4596364191188447974ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844637b0=[](){const uint64_t w=4596753450447546759ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844637b8=[](){const uint64_t w=4597527242106470470ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844637c0=[](){const uint64_t w=4599800846522891437ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844637d0=[](){const uint64_t w=4600088893829519736ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844637d8=[](){const uint64_t w=4600527845421398798ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844637e0=[](){const uint64_t w=4600801924264343653ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844637e8=[](){const uint64_t w=4601257050073115815ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844637f0=[](){const uint64_t w=4602043131028601905ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844637f8=[](){const uint64_t w=4602820327885324749ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463800=[](){const uint64_t w=4603330090918919806ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463808=[](){const uint64_t w=4603572347718710829ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463810=[](){const uint64_t w=4604018632136355010ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463818=[](){const uint64_t w=4604172028626269728ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463820=[](){const uint64_t w=4604304446150261933ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463828=[](){const uint64_t w=4604744394758934422ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463830=[](){const uint64_t w=4605335319183530556ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463838=[](){const uint64_t w=4606375069543950025ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463840=[](){const uint64_t w=4606908023225215800ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463848=[](){const uint64_t w=4607524398264123900ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463850=[](){const uint64_t w=4607752119653783748ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463858=[](){const uint64_t w=4608035390931738177ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463860=[](){const uint64_t w=4608315819708744596ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463868=[](){const uint64_t w=4608344217876770921ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463870=[](){const uint64_t w=4608853843873035077ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463878=[](){const uint64_t w=4609287364273283039ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463880=[](){const uint64_t w=4609575149617230372ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463888=[](){const uint64_t w=4609620793329237795ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463890=[](){const uint64_t w=4609746822700721278ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463898=[](){const uint64_t w=4609809123520886085ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844638a8=[](){const uint64_t w=4610254155603666765ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844638b0=[](){const uint64_t w=4610382618792446473ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844638b8=[](){const uint64_t w=4611411622852586296ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844638c0=[](){const uint64_t w=4611482195371136299ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844638c8=[](){const uint64_t w=4612027997891494396ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844638d0=[](){const uint64_t w=4612603216951840958ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844638d8=[](){const uint64_t w=4613179227880110000ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844638e0=[](){const uint64_t w=4613664969416304565ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844638e8=[](){const uint64_t w=4613800679441820267ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844638f0=[](){const uint64_t w=4615332986093066646ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_1844638f8=[](){const uint64_t w=4617033746687441384ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463900=[](){const uint64_t w=4617323018963485588ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463908=[](){const uint64_t w=4618635481659205638ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463910=[](){const uint64_t w=4619347551683619800ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463918=[](){const uint64_t w=4620681232048652692ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463920=[](){const uint64_t w=4621414131689717804ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463928=[](){const uint64_t w=4623851151310990296ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463930=[](){const uint64_t w=4624645118856653127ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463938=[](){const uint64_t w=4642013130978821360ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463940=[](){const uint64_t w=4643489702606321932ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463948=[](){const uint64_t w=4644229493949678197ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463950=[](){const uint64_t w=4650772358338442608ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463958=[](){const uint64_t w=4655474446896917478ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463960=[](){const uint64_t w=4658831200320602868ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463968=[](){const uint64_t w=4661223604766454437ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463970=[](){const uint64_t w=4666417844657342185ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463978=[](){const uint64_t w=4668568536878733884ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463a08=[](){const uint64_t w=13831132604549891762ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463a18=[](){const uint64_t w=13869650870376819482ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184463a28=[](){const uint64_t w=13894135304885993482ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_18449c838=hfFloat(945101210u);
inline const float _DAT_18449c83c=hfFloat(1025826095u);
inline const float _DAT_18449c840=hfFloat(1034248258u);
inline const float _DAT_18449c848=hfFloat(1042462852u);
inline const float _DAT_18449c858=hfFloat(1066821222u);
inline const float _DAT_18449c85c=hfFloat(1069657411u);
inline const float _DAT_18449c860=hfFloat(1070083611u);
inline const float _DAT_18449c878=hfFloat(1139146752u);
inline const float _DAT_18449c87c=hfFloat(1140015104u);
inline const float _DAT_18449c884=hfFloat(1150476288u);
inline const float _DAT_18449c88c=hfFloat(1152360448u);
inline const float _DAT_18449c890=hfFloat(1154080768u);
inline const float _DAT_18449c894=hfFloat(1164292096u);
inline const float _DAT_18449c898=hfFloat(1165177651u);
inline const float _DAT_18449c8ac=hfFloat(1201422336u);
inline const float _DAT_18449c8b0=hfFloat(1243125376u);
inline const float _DAT_18449c8b8=hfFloat(1251513984u);
inline const float _DAT_18541f9cc=hfFloat(1139802112u);
inline const float _DAT_18541f9d0=hfFloat(1139638272u);
inline const float _DAT_185857ed0=hfFloat(1085534977u);
void Jca100_293aec0(longlong p,float value);
void Jca100_293aef0(longlong p,float value);
void Jca100_293af20(longlong p,float value);
void Jca100_293af50(longlong p,float value);
void Jca100_293af80(longlong p,float value);
void Jca100_293afb0(longlong p,float value);
void Jca100_293afe0(longlong p,float value);
void Jca100_293b020(longlong p,float value);
void Jca100_293b060(longlong p,float value);
void Jca100_293b090(longlong p,uint8_t value);
void Jca100_293b0f0(longlong p,uint8_t value);
void Jca100_293b1c0(longlong p,uint8_t value);
void Jca100_293b210(longlong p,float value);
void Jca100_293b230(longlong p,float value);
void Jca100_293b250(longlong p,float value);
void Jca100_293b270(longlong p,float value);
void Jca100_293b2a0(longlong p,float value);
void Jca100_29396b0(longlong p,float *input,float *output,uint frames);
void Jca100_2939cf0(longlong p,float *input,float *output,uint frames);
void Jca100_293aca0(longlong p);
void Jca100_293b550(longlong p);
void Jca100_293b9b0(longlong p);
void Jca100_293c080(longlong p);
void Jca100_293c830(longlong p);
void Jca100_293c950(longlong p);
void Jca100_293aec0(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x10) = fVar1;
  return;
}
void Jca100_293aef0(longlong p,float value)
{
  if (*(float *)(p + 0x660) == value) {
    return;
  }
  *(float *)(p + 0x660) = value;
  Jca100_293b550(ha(p));
  return;
}
void Jca100_293af20(longlong p,float value)
{
  if (*(float *)(p + 0x664) == value) {
    return;
  }
  *(float *)(p + 0x664) = value;
  Jca100_293b9b0(ha(p));
  return;
}
void Jca100_293af50(longlong p,float value)
{
  if (*(float *)(p + 0x670) == value) {
    return;
  }
  *(float *)(p + 0x670) = value;
  Jca100_293c080(ha(p));
  return;
}
void Jca100_293af80(longlong p,float value)
{
  if (*(float *)(p + 0x674) == value) {
    return;
  }
  *(float *)(p + 0x674) = value;
  Jca100_293c080(ha(p));
  return;
}
void Jca100_293afb0(longlong p,float value)
{
  if (*(float *)(p + 0x678) == value) {
    return;
  }
  *(float *)(p + 0x678) = value;
  Jca100_293c080(ha(p));
  return;
}
void Jca100_293afe0(longlong p,float value)
{
  float fVar1;
  *(float *)(p + 0x668) = value;
  if (*(char *)(p + 0x680) == '\0') {
    fVar1 = reyfx_powf(value,_DAT_183c96d10);
    *(float *)(p + 0x2f0) = fVar1;
  }
  return;
}
void Jca100_293b020(longlong p,float value)
{
  float fVar1;
  *(float *)(p + 0x66c) = value;
  if (*(char *)(p + 0x680) != '\0') {
    fVar1 = reyfx_powf(value,_DAT_183c96d10);
    *(float *)(p + 0x2f0) = fVar1;
  }
  return;
}
void Jca100_293b060(longlong p,float value)
{
  if (*(float *)(p + 0x67c) == value) {
    return;
  }
  *(float *)(p + 0x67c) = value;
  Jca100_293c830(ha(p));
  return;
}
void Jca100_293b090(longlong p,uint8_t value)
{
  float fVar1;
  fVar1 = _DAT_183c96d10;
  *(uint8_t *)(p + 0x680) = value;
  if (value == '\0') {
    fVar1 = reyfx_powf(*(float *)(p + 0x668),fVar1);
    *(float *)(p + 0x2f0) = fVar1;
    return;
  }
  fVar1 = reyfx_powf(*(float *)(p + 0x66c),fVar1);
  *(float *)(p + 0x2f0) = fVar1;
  return;
}
void Jca100_293b0f0(longlong p,uint8_t value)
{
  if ((*(uint8_t *)(p + 0xc) != value) && (*(uint8_t *)(p + 0xc) = value, value != '\0')) {
    NumericOSReset(ha(p + 0x49c));
    NumericOSReset(ha(p + 0x4bc));
    NumericOSReset(ha(p + 0x4dc));
    NumericOSReset(ha(p + 0x4fc));
    NumericOSReset(ha(p + 0x51c));
    NumericOSReset(ha(p + 0x53c));
    NumericOSReset(ha(p + 0x55c));
    NumericOSReset(ha(p + 0x57c));
    NumericOSReset(ha(p + 0x59c));
    NumericOSReset(ha(p + 0x5bc));
    NumericOSReset(ha(p + 0x5dc));
    NumericOSReset(ha(p + 0x5fc));
  }
  return;
}
void Jca100_293b1c0(longlong p,uint8_t value)
{
  if (*(uint8_t *)(p + 0xd) != value) {
    *(uint8_t *)(p + 0xd) = value;
    Jca100_293c950(ha(p));
    if (*(char *)(p + 0xd) != '\0') {
      ChampReset2(ha(p + 0x61c));
      ChampReset2(ha(p + 0x62c));
      return;
    }
  }
  return;
}
void Jca100_293b210(longlong p,float value)
{
  *(float *)(p + 0x478) = value * _DAT_18449c87c;
  return;
}
void Jca100_293b230(longlong p,float value)
{
  *(float *)(p + 0x47c) = value * _DAT_18365dd00;
  return;
}
void Jca100_293b250(longlong p,float value)
{
  *(float *)(p + 0x480) = value * _DAT_18365dd00;
  return;
}
void Jca100_293b270(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x494) = fVar1;
  return;
}
void Jca100_293b2a0(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x498) = fVar1;
  return;
}
void Jca100_29396b0(longlong p,float *input,float *output,uint frames)
{
  float fVar1;
  longlong lVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float *pfVar7;
  float *pfVar8;
  ulonglong uVar9;
  uint uVar10;
  longlong lVar11;
  uint uVar12;
  uint auStackX_20 [2];
  fVar1 = *(float *)(p + 0x10);
  lVar11 = (longlong)(int)frames;
  uVar12 = (int)frames >> 2;
  if (0 < (int)uVar12) {
    uVar9 = (ulonglong)uVar12;
    pfVar7 = input;
    pfVar8 = output;
    do {
      fVar3 = *pfVar7;
      fVar4 = pfVar7[1];
      fVar5 = pfVar7[2];
      fVar6 = pfVar7[3];
      pfVar7 = pfVar7 + 4;
      *pfVar8 = fVar3 * fVar1;
      pfVar8[1] = fVar4 * fVar1;
      pfVar8[2] = fVar5 * fVar1;
      pfVar8[3] = fVar6 * fVar1;
      uVar9 = uVar9 - 1;
      pfVar8 = pfVar8 + 4;
    } while (uVar9 != 0);
  }
  uVar10 = frames & 3;
  if (uVar10 == 1) {
LAB_18293974e:
    output[lVar11 + -1] = fVar1 * input[lVar11 + -1];
  }
  else {
    if (uVar10 == 2) {
LAB_18293973e:
      output[lVar11 + -2] = fVar1 * input[lVar11 + -2];
      goto LAB_18293974e;
    }
    if (uVar10 == 3) {
      output[lVar11 + -3] = fVar1 * input[lVar11 + -3];
      goto LAB_18293973e;
    }
  }
  FUN_181ff5540(ha(p + 0x14),ha(output),ha(output),frames);
  if (*(char *)(p + 0xc) == '\0') {
    DS1_21c1010(ha(p + 0x28),hp<float>(output),hp<float>(output),frames);
  }
  else {
    auStackX_20[0] = frames;
    SD1_28bca70(ha(p + 0x49c),hp<float>(output),hp<float>(*(float **)(p + 0x640)),hp<uint>(auStackX_20));
    DS1_21c1010(ha(p + 0x28),hp<float>(*(float **)(p + 0x640)),hp<float>(*(float **)(p + 0x640)),auStackX_20[0]);
    SD1_28bcc00(ha(p + 0x4bc),hp<float>(*(float **)(p + 0x640)),hp<float>(output),hp<uint>(auStackX_20));
  }
  FUN_181ff5540(ha(p + 0x50),ha(output),ha(output),frames);
  if ((*(char *)(p + 0x680) != '\0') && (*(float **)(p + 0x650) != output)) {
    NumericCopy(ha((longlong)*(float **)(p + 0x650)),ha((longlong)output),ha(lVar11 << 2));
  }
  SD1_2b8b270(ha(p + 0x60),hp<float>(output),hp<float>(output),frames);
  FUN_181ff5540(ha(p + 0x88),ha(output),ha(output),frames);
  if (*(char *)(p + 0xc) == '\0') {
    DS1_21c1010(ha(p + 0x98),hp<float>(output),hp<float>(output),frames);
  }
  else {
    auStackX_20[0] = frames;
    SD1_28bca70(ha(p + 0x4dc),hp<float>(output),hp<float>(*(float **)(p + 0x640)),hp<uint>(auStackX_20));
    DS1_21c1010(ha(p + 0x98),hp<float>(*(float **)(p + 0x640)),hp<float>(*(float **)(p + 0x640)),auStackX_20[0]);
    SD1_28bcc00(ha(p + 0x4fc),hp<float>(*(float **)(p + 0x640)),hp<float>(output),hp<uint>(auStackX_20));
  }
  FUN_181ff5540(ha(p + 0xc0),ha(output),ha(output),frames);
  if (*(char *)(p + 0x680) == '\0') {
    DS1_1ff3100(ha(p + 0xd0),hp<float>(output),hp<float>(output),frames);
  }
  else {
    SD1_2b8b270(ha(p + 0xec),hp<float>(output),hp<float>(output),frames);
  }
  if (*(char *)(p + 0x680) != '\0') {
    FUN_181ff5540(ha(p + 0x114),ha(*(uint64_t *)(p + 0x650)),ha(*(uint64_t *)(p + 0x650)),frames);
    SD1_2b8b270(ha(p + 0x124),hp<float>(*(float **)(p + 0x650)),hp<float>(*(float **)(p + 0x650)),frames);
    FUN_181ff5540(ha(p + 0x14c),ha(*(uint64_t *)(p + 0x650)),ha(*(uint64_t *)(p + 0x650)),frames);
    pfVar7 = *(float **)(p + 0x650);
    if (*(char *)(p + 0xc) == '\0') {
      DS1_21c1010(ha(p + 0x160),hp<float>(pfVar7),hp<float>(pfVar7),frames);
    }
    else {
      auStackX_20[0] = frames;
      SD1_28bca70(ha(p + 0x59c),hp<float>(pfVar7),hp<float>(*(float **)(p + 0x640)),hp<uint>(auStackX_20));
      DS1_21c1010(ha(p + 0x160),hp<float>(*(float **)(p + 0x640)),hp<float>(*(float **)(p + 0x640)),auStackX_20[0]);
      SD1_28bcc00(ha(p + 0x5bc),hp<float>(*(float **)(p + 0x640)),hp<float>(*(float **)(p + 0x650)),hp<uint>(auStackX_20));
    }
    FUN_181ff5540(ha(p + 0x188),ha(*(uint64_t *)(p + 0x650)),ha(*(uint64_t *)(p + 0x650)),frames);
    FUN_181ff5540(ha(p + 0x198),ha(*(uint64_t *)(p + 0x650)),ha(*(uint64_t *)(p + 0x650)),frames);
    pfVar7 = *(float **)(p + 0x650);
    if (*(char *)(p + 0xc) == '\0') {
      DS1_21c1010(ha(p + 0x1a8),hp<float>(pfVar7),hp<float>(pfVar7),frames);
    }
    else {
      auStackX_20[0] = frames;
      SD1_28bca70(ha(p + 0x5dc),hp<float>(pfVar7),hp<float>(*(float **)(p + 0x640)),hp<uint>(auStackX_20));
      DS1_21c1010(ha(p + 0x1a8),hp<float>(*(float **)(p + 0x640)),hp<float>(*(float **)(p + 0x640)),auStackX_20[0]);
      SD1_28bcc00(ha(p + 0x5fc),hp<float>(*(float **)(p + 0x640)),hp<float>(*(float **)(p + 0x650)),hp<uint>(auStackX_20));
    }
    FUN_181ff5540(ha(p + 0x1d0),ha(*(uint64_t *)(p + 0x650)),ha(*(uint64_t *)(p + 0x650)),frames);
    FUN_181ff5540(ha(p + 0x1e0),ha(*(uint64_t *)(p + 0x650)),ha(*(uint64_t *)(p + 0x650)),frames);
    FUN_181ff5540(ha(p + 0x1f0),ha(*(uint64_t *)(p + 0x650)),ha(*(uint64_t *)(p + 0x650)),frames);
    lVar2 = *(longlong *)(p + 0x650);
    if (0 < (int)uVar12) {
      uVar9 = (ulonglong)uVar12;
      pfVar7 = output;
      do {
        pfVar8 = (float *)((lVar2 - (longlong)output) + (longlong)pfVar7);
        fVar1 = pfVar8[1];
        fVar3 = pfVar8[2];
        fVar4 = pfVar8[3];
        *pfVar7 = *pfVar8 + *pfVar7;
        pfVar7[1] = fVar1 + pfVar7[1];
        pfVar7[2] = fVar3 + pfVar7[2];
        pfVar7[3] = fVar4 + pfVar7[3];
        pfVar7 = pfVar7 + 4;
        uVar9 = uVar9 - 1;
      } while (uVar9 != 0);
    }
    if (uVar10 != 1) {
      if (uVar10 != 2) {
        if (uVar10 != 3) goto LAB_182939b1e;
        output[lVar11 + -3] = *(float *)(lVar2 + -0xc + lVar11 * 4) + output[lVar11 + -3];
      }
      output[lVar11 + -2] = *(float *)(lVar2 + -8 + lVar11 * 4) + output[lVar11 + -2];
    }
    output[lVar11 + -1] = *(float *)(lVar2 + -4 + lVar11 * 4) + output[lVar11 + -1];
  }
LAB_182939b1e:
  FUN_181ff5540(ha(p + 0x200),ha(output),ha(output),frames);
  if (*(char *)(p + 0xc) == '\0') {
    DS1_21c1010(ha(p + 0x210),hp<float>(output),hp<float>(output),frames);
  }
  else {
    auStackX_20[0] = frames;
    SD1_28bca70(ha(p + 0x51c),hp<float>(output),hp<float>(*(float **)(p + 0x640)),hp<uint>(auStackX_20));
    DS1_21c1010(ha(p + 0x210),hp<float>(*(float **)(p + 0x640)),hp<float>(*(float **)(p + 0x640)),auStackX_20[0]);
    SD1_28bcc00(ha(p + 0x53c),hp<float>(*(float **)(p + 0x640)),hp<float>(output),hp<uint>(auStackX_20));
  }
  FUN_181ff5540(ha(p + 0x238),ha(output),ha(output),frames);
  JTM45_2b93320(ha(p + 0x280),hp<float>(output),hp<float>(output),frames);
  FUN_181ff5540(ha(p + 0x2e0),ha(output),ha(output),frames);
  fVar1 = *(float *)(p + 0x2f0);
  if (0 < (int)uVar12) {
    uVar9 = (ulonglong)uVar12;
    pfVar7 = output;
    do {
      *pfVar7 = fVar1 * *pfVar7;
      pfVar7[1] = fVar1 * pfVar7[1];
      pfVar7[2] = fVar1 * pfVar7[2];
      pfVar7[3] = fVar1 * pfVar7[3];
      uVar9 = uVar9 - 1;
      pfVar7 = pfVar7 + 4;
    } while (uVar9 != 0);
  }
  if (uVar10 != 1) {
    if (uVar10 != 2) {
      if (uVar10 != 3) goto LAB_182939c50;
      output[lVar11 + -3] = fVar1 * output[lVar11 + -3];
    }
    output[lVar11 + -2] = fVar1 * output[lVar11 + -2];
  }
  output[lVar11 + -1] = fVar1 * output[lVar11 + -1];
LAB_182939c50:
  FUN_181ff5540(ha(p + 0x2f4),ha(output),ha(output),frames);
  fVar1 = _DAT_185857ed0;
  if (0 < (int)uVar12) {
    uVar9 = (ulonglong)uVar12;
    pfVar7 = output;
    do {
      *pfVar7 = fVar1 * *pfVar7;
      pfVar7[1] = fVar1 * pfVar7[1];
      pfVar7[2] = fVar1 * pfVar7[2];
      pfVar7[3] = fVar1 * pfVar7[3];
      uVar9 = uVar9 - 1;
      pfVar7 = pfVar7 + 4;
    } while (uVar9 != 0);
  }
  if (uVar10 != 1) {
    if (uVar10 != 2) {
      if (uVar10 != 3) {
        return;
      }
      output[lVar11 + -3] = fVar1 * output[lVar11 + -3];
    }
    output[lVar11 + -2] = fVar1 * output[lVar11 + -2];
  }
  output[lVar11 + -1] = fVar1 * output[lVar11 + -1];
  return;
}
void Jca100_2939cf0(longlong p,float *input,float *output,uint frames)
{
alignas(32)std::array<unsigned char,352>nativeStack{};

  float fVar1;
  float fVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  float *pfVar6;
  float *pfVar7;
  uint uVar8;
  int iVar9;
  longlong lVar10;
  float *pfVar11;
  float *pfVar12;
  uint uVar13;
  ulonglong uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  int iVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  float fVar29;
auto*auStack_140=reinterpret_cast<uint*>(nativeStack.data()+0);
  float *pfStack_138;
auto*afStack_120=reinterpret_cast<float*>(nativeStack.data()+32);
  fVar20 = *(float *)(p + 0x494) / _DAT_185857ed0;
  uVar17 = (int)frames >> 2;
  if (0 < (int)uVar17) {
    uVar14 = (ulonglong)uVar17;
    pfVar11 = input;
    pfVar12 = output;
    do {
      fVar1 = *pfVar11;
      fVar22 = pfVar11[1];
      fVar25 = pfVar11[2];
      fVar19 = pfVar11[3];
      pfVar11 = pfVar11 + 4;
      *pfVar12 = fVar1 * fVar20;
      pfVar12[1] = fVar22 * fVar20;
      pfVar12[2] = fVar25 * fVar20;
      pfVar12[3] = fVar19 * fVar20;
      uVar14 = uVar14 - 1;
      pfVar12 = pfVar12 + 4;
    } while (uVar14 != 0);
  }
  uVar15 = frames & 3;
  if (uVar15 == 1) {
LAB_182939df1:
    output[(longlong)(int)frames + -1] = fVar20 * input[(longlong)(int)frames + -1];
  }
  else {
    if (uVar15 == 2) {
LAB_182939de0:
      output[(longlong)(int)frames + -2] = fVar20 * input[(longlong)(int)frames + -2];
      goto LAB_182939df1;
    }
    if (uVar15 == 3) {
      output[(longlong)(int)frames + -3] = fVar20 * input[(longlong)(int)frames + -3];
      goto LAB_182939de0;
    }
  }
  DS1_1ff3100(ha(p + 0x304),hp<float>(output),hp<float>(output),frames);
  pfVar11 = output;
  auStack_140[0] = frames;
  pfStack_138 = output;
  if (*(char *)(p + 0xd) != '\0') {
    pfVar11 = *(float **)(p + 0x640);
    pfStack_138 = pfVar11;
    ChampUp2(ha(p + 0x61c),output,pfVar11,auStack_140);
  }
  fVar20 = _DAT_183650ce8;
  iVar18 = 0;
  afStack_120[0] = 0.0;
  afStack_120[1] = 0.0;
  afStack_120[2] = 0.0;
  afStack_120[3] = 0.0;
  if (0 < (int)auStack_140[0]) {
    do {
      ChampPowerLookup(ha(p + 800),*pfVar11,**(float **)(p + 0x408),(*(float **)(p + 0x408))[1],afStack_120
                   );
      *pfVar11 = afStack_120[0];
      pfVar12 = *(float **)(p + 0x3f8);
      pfVar3 = *(float **)(p + 0x3f0);
      pfVar4 = *(float **)(p + 0x410);
      fVar28 = afStack_120[1] * *(float *)(p + 0x47c);
      fVar1 = *(float *)(p + 0x478);
      fVar29 = afStack_120[2] * *(float *)(p + 0x480);
      fVar24 = fVar1 + *pfVar4;
      fVar22 = **(float **)(p + 0x420);
      fVar23 = fVar28 + pfVar4[1];
      fVar21 = fVar29 + pfVar4[2];
      pfVar4 = *(float **)(p + 0x408);
      fVar25 = pfVar4[1];
      fVar19 = *pfVar4;
      fVar2 = pfVar4[2];
      pfVar4 = *(float **)(p + 0x3e0);
      fVar26 =(fVar23 * pfVar12[1] + fVar24 * *pfVar12 + fVar21 * pfVar12[2]) + (fVar25 * pfVar3[1] + fVar19 * *pfVar3 + fVar2 * pfVar3[2]) + (fVar22 * *pfVar4);
      fVar27 =(fVar24 * pfVar12[4] + fVar23 * pfVar12[5] + fVar21 * pfVar12[6]) + (fVar19 * pfVar3[4] + fVar25 * pfVar3[5] + fVar2 * pfVar3[6]) + (fVar22 * pfVar4[1]);
      pfVar5 = *(float **)(p + 0x3d0);
      pfVar6 = *(float **)(p + 0x3c8);
      pfVar7 = *(float **)(p + 0x470);
      fVar25 =(fVar24 * pfVar12[8] + fVar23 * pfVar12[9] + fVar21 * pfVar12[10]) + (fVar19 * pfVar3[8] + fVar25 * pfVar3[9] + fVar2 * pfVar3[10]) + (fVar22 * pfVar4[2]);
      fVar22 =(fVar27 * pfVar6[1] + fVar26 * *pfVar6 + fVar25 * pfVar6[2]) + (fVar28 * pfVar5[1] + fVar1 * *pfVar5 + fVar29 * pfVar5[2]);
      if (*pfVar7 < fVar22) {
        iVar9 = *(int *)(p + 0x450);
        uVar14 = (ulonglong)iVar9;
        if (fVar22 < pfVar7[uVar14 * 3]) {
          uVar16 = 0;
          while (1 < iVar9) {
            uVar13 = (int)((uint)uVar14 + uVar16) >> 1;
            uVar8 = uVar13;
            if (pfVar7[(longlong)(int)uVar13 * 3] <= fVar22) {
              uVar8 = (uint)uVar14;
              uVar16 = uVar13;
            }
            uVar14 = (ulonglong)uVar8;
            iVar9 = uVar8 - uVar16;
          }
          lVar10 = (longlong)(int)uVar16;
          fVar19 = (fVar22 - pfVar7[lVar10 * 3]) / (pfVar7[lVar10 * 3 + 3] - pfVar7[lVar10 * 3]);
          fVar19 = (fVar20 - fVar19) * pfVar7[lVar10 * 3 + 1] + fVar19 * pfVar7[lVar10 * 3 + 4];
        }
        else {
          fVar19 = (fVar22 - pfVar7[uVar14 * 3]) * *(float *)(p + 0x460) + pfVar7[uVar14 * 3 + 1];
        }
      }
      else {
        fVar19 = (fVar22 - *pfVar7) * *(float *)(p + 0x45c) + pfVar7[1];
      }
      **(float **)(p + 0x420) = fVar19;
      iVar18 = iVar18 + 1;
      pfVar11 = pfVar11 + 1;
      **(float **)(p + 0x408) = **(float **)(p + 0x420) * **(float **)(p + 0x3e0) + fVar26;
      *(float *)(*(longlong *)(p + 0x408) + 4) =
           *(float *)(*(longlong *)(p + 0x3e0) + 4) * **(float **)(p + 0x420) + fVar27;
      *(float *)(*(longlong *)(p + 0x408) + 8) =
           *(float *)(*(longlong *)(p + 0x3e0) + 8) * **(float **)(p + 0x420) + fVar25;
      **(float **)(p + 0x418) = **(float **)(p + 0x420) * **(float **)(p + 0x400) + fVar22;
      **(float **)(p + 0x410) = fVar1;
      *(float *)(*(longlong *)(p + 0x410) + 4) = fVar28;
      *(float *)(*(longlong *)(p + 0x410) + 8) = fVar29;
    } while (iVar18 < (int)auStack_140[0]);
  }
  if (*(char *)(p + 0xd) != '\0') {
    ChampDown2(ha(p + 0x62c),pfStack_138,output,auStack_140);
  }
  FUN_181ff5540(ha(p + 0x484),ha(output),ha(output),frames);
  fVar20 = *(float *)(p + 0x498);
  if (0 < (int)uVar17) {
    uVar14 = (ulonglong)uVar17;
    pfVar11 = output;
    do {
      *pfVar11 = fVar20 * *pfVar11;
      pfVar11[1] = fVar20 * pfVar11[1];
      pfVar11[2] = fVar20 * pfVar11[2];
      pfVar11[3] = fVar20 * pfVar11[3];
      uVar14 = uVar14 - 1;
      pfVar11 = pfVar11 + 4;
    } while (uVar14 != 0);
  }
  if (uVar15 != 1) {
    if (uVar15 != 2) {
      if (uVar15 != 3) goto LAB_18293a2b4;
      output[(longlong)(int)frames + -3] = fVar20 * output[(longlong)(int)frames + -3];
    }
    output[(longlong)(int)frames + -2] = fVar20 * output[(longlong)(int)frames + -2];
  }
  output[(longlong)(int)frames + -1] = fVar20 * output[(longlong)(int)frames + -1];
LAB_18293a2b4:
  return;
}
void Jca100_293aca0(longlong p)
{
  uint64_t *puVar1;
  uint uVar2;
  NumericFirstReset(ha(p + 0x14));
  NumericFirstReset(ha(p + 0x50));
  NumericThirdReset(ha(p + 0x60));
  NumericFirstReset(ha(p + 0x88));
  NumericFirstReset(ha(p + 0xc0));
  NumericBQReset(ha(p + 0xd0));
  NumericThirdReset(ha(p + 0xec));
  NumericFirstReset(ha(p + 0x114));
  NumericThirdReset(ha(p + 0x124));
  NumericFirstReset(ha(p + 0x14c));
  NumericFirstReset(ha(p + 0x188));
  NumericFirstReset(ha(p + 0x198));
  NumericFirstReset(ha(p + 0x1d0));
  NumericFirstReset(ha(p + 0x1e0));
  NumericFirstReset(ha(p + 0x1f0));
  NumericFirstReset(ha(p + 0x200));
  NumericFirstReset(ha(p + 0x238));
  NumericFirstReset(ha(p + 0x248));
  puVar1 = *(uint64_t **)(p + 0x2a0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  NumericFirstReset(ha(p + 0x2e0));
  NumericFirstReset(ha(p + 0x2f4));
  NumericBQReset(ha(p + 0x304));
  uVar2 = _DAT_18541f9d0;
  puVar1 = *(uint64_t **)(p + 0x408);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x410);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x418);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x420);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0x408) = _DAT_18541f9cc;
  *(float *)(*(longlong *)(p + 0x408) + 4) = uVar2;
  **(float **)(p + 0x410) = *(float *)(p + 0x478);
  *(float *)(*(longlong *)(p + 0x410) + 4) = hfFloat(0x3da9d899u);
  *(float *)(*(longlong *)(p + 0x410) + 8) = hfFloat(0x3b45d693u);
  **(float **)(p + 0x420) = 0;
  NumericFirstReset(ha(p + 0x484));
  NumericOSReset(ha(p + 0x49c));
  NumericOSReset(ha(p + 0x4bc));
  NumericOSReset(ha(p + 0x4dc));
  NumericOSReset(ha(p + 0x4fc));
  NumericOSReset(ha(p + 0x51c));
  NumericOSReset(ha(p + 0x53c));
  *(uint64_t *)(p + 0x61c) = 0;
  *(uint64_t *)(p + 0x624) = 0;
  return;
}
void Jca100_293b550(longlong p)
{
alignas(32)std::array<unsigned char,88>nativeStack{};

  float fVar1;
auto*afStack_38=reinterpret_cast<float*>(nativeStack.data()+0);
auto*afStack_28=reinterpret_cast<float*>(nativeStack.data()+16);
auto&uStack_18=*reinterpret_cast<ulonglong*>(nativeStack.data()+32);
  fVar1 = reyfx_powf(*(float *)(p + 0x660),_DAT_183c96d10);
  SD1_1ff89a0(hp<float>(afStack_28),hp<float>(afStack_38),0.0,fVar1 * _DAT_18390dda4,fVar1 * _DAT_183672aac,0.0,
                     _DAT_18449c8ac,(_DAT_18365dc28 - fVar1) * fVar1 + _DAT_18449c890,
                     (_DAT_18449c840 - fVar1 * _DAT_18449c83c) * fVar1 + _DAT_183672aac,
                     (_DAT_183fa7200 - fVar1 * _DAT_183fa7200) * fVar1,*(float *)(p + 4));
  SD1_2b8add0(ha(p + 0x60),hp<float>(afStack_28),hp<float>(afStack_38));
  return;
}
void Jca100_293b9b0(longlong p)
{
alignas(32)std::array<unsigned char,104>nativeStack{};

  float fVar1;
auto*afStack_48=reinterpret_cast<float*>(nativeStack.data()+0);
auto*afStack_38=reinterpret_cast<float*>(nativeStack.data()+16);
auto&uStack_28=*reinterpret_cast<ulonglong*>(nativeStack.data()+32);
  fVar1 = reyfx_powf(*(float *)(p + 0x664),_DAT_183c96d10);
  SD1_1ff89a0(hp<float>(afStack_38),hp<float>(afStack_48),fVar1 * _DAT_18449c8b0,
                     (_DAT_18449c894 - fVar1 * _DAT_18449c884) * fVar1,
                     (_DAT_18449c858 - fVar1 * _DAT_18449c858) * fVar1,0.0,_DAT_18449c8b8,
                     (_DAT_18449c878 - fVar1 * _DAT_18449c88c) * fVar1 + _DAT_18449c898,
                     (_DAT_18449c85c - fVar1 * _DAT_18449c860) * fVar1 + _DAT_18449c848,
                     (_DAT_18449c838 - fVar1 * _DAT_18449c838) * fVar1,*(float *)(p + 4));
  SD1_2b8add0(ha(p + 0x124),hp<float>(afStack_38),hp<float>(afStack_48));
  return;
}
void Jca100_293c080(longlong p)
{
  ulonglong *puVar1;
  float fVar2;
  uint8_t (*pauVar3) [16];
  ulonglong uVar4;
  uint64_t *puVar5;
  uint64_t *puVar6;
  double dVar15;
  double dVar16;
  double dVar27;
  double dVar30;
  double dVar31;
  double dVar32;
  double dVar33;
  double dVar34;
  double dVar35;
  double dVar36;
  double *pdVar37;
  double *pdVar38;
  uint64_t uVar39;
  double *pdVar40;
  double *pdVar41;
  longlong lVar42;
  longlong lVar43;
  double *pdVar44;
  longlong lVar45;
  longlong lVar46;
  longlong lVar47;
  longlong lVar48;
  longlong lVar49;
  float fVar50;
  double dVar51;
  double dVar52;
  double dVar53;
  double dVar54;
  double dVar55;
  double dVar56;
  dVar56 = _DAT_183fd0848;
  fVar2 = *(float *)(p + 0x670);
  fVar50 = _DAT_18365daec;
  if ((_DAT_18365daec < fVar2) && (fVar50 = _DAT_183650ce8, fVar2 <= _DAT_183650ce8)) {
    fVar50 = fVar2;
  }
  *(float *)(p + 0x670) = fVar50;
  dVar56 = reyfx_pow((double)fVar50,dVar56);
  puVar1 = (ulonglong *)(p + 0x280);
  puVar6 = (uint64_t *)*puVar1;
  fVar2 = *(float *)(p + 0x678);
  dVar36 = (double)*(float *)(p + 0x674);
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  dVar33 = dVar36 * _DAT_1844637f8;
  dVar53 = dVar36 * _DAT_184463878;
  puVar6[4] = 0;
  puVar6[5] = 0;
  puVar6[6] = 0;
  puVar6[7] = 0;
  puVar6[8] = 0;
  puVar6[9] = 0;
  puVar6[10] = 0;
  puVar6[0xb] = 0;
  puVar6 = *(uint64_t **)(p + 0x288);
  dVar32 = dVar36 * _DAT_184463828;
  dVar51 = (double)fVar2;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  dVar15 = dVar51 * _DAT_184463848;
  puVar6 = *(uint64_t **)(p + 0x290);
  dVar34 = dVar51 * dVar51;
  dVar31 = dVar33 * dVar51;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  dVar16 = dVar36 * _DAT_1844637f0;
  puVar6 = *(uint64_t **)(p + 0x298);
  dVar55 = dVar36 * dVar36;
  *puVar6 = 0;
  puVar6[1] = 0;
  dVar35 = ((((dVar53 + dVar15) - dVar36 * _DAT_184463800 * dVar34) + dVar16 * dVar51) -
           dVar34 * _DAT_184463848) + _DAT_1844638c8;
  *(double *)*puVar1 =
       ((((dVar36 * _DAT_184463a08 - dVar51 * _DAT_184463840) - dVar31) - _DAT_1844638b8) *
       _DAT_184463970) / dVar35;
  dVar15 = (dVar32 + _DAT_184463870) * _DAT_184463948;
  *(double *)(*puVar1 + 8) = ((dVar32 + _DAT_184463870) * _DAT_184463978) / dVar35;
  *(double *)(*puVar1 + 0x10) = _DAT_184463a28 / dVar35;
  *(double *)(*puVar1 + 0x20) = dVar15 / dVar35;
  dVar54 = ((((((((((dVar56 * _DAT_184463928 - dVar36 * _DAT_184463778) + dVar51 * _DAT_184463788) -
                  dVar56 * _DAT_184463910 * dVar34) + dVar36 * _DAT_184463760 * dVar34) -
                dVar55 * _DAT_184463758 * dVar51) + dVar55 * _DAT_184463768 * dVar34 +
                dVar56 * _DAT_184463920 * dVar36 + dVar56 * _DAT_184463910 * dVar51) -
              dVar36 * _DAT_184463770 * dVar51) - dVar55 * _DAT_1844637b8) - dVar34 * _DAT_184463788
            ) - dVar56 * _DAT_1844638f0 * dVar36 * dVar34) +
           dVar56 * _DAT_1844638e8 * dVar36 * dVar51 + _DAT_1844637c0;
  dVar52 = dVar56 * _DAT_1844638f8;
  dVar15 = dVar36 * _DAT_1844637e8;
  dVar53 = dVar51 * _DAT_1844637d0;
  dVar27 = dVar56 * _DAT_184463898;
  *(double *)(*puVar1 + 0x28) =
       ((((((((((dVar36 * _DAT_184463818 * dVar34 - dVar36 * _DAT_184463880) -
               dVar51 * _DAT_184463850) - dVar56 * _DAT_184463930) -
             dVar55 * _DAT_184463750 * dVar51) - dVar56 * _DAT_184463918 * dVar36) +
           dVar56 * _DAT_184463900 * dVar51) - dVar36 * _DAT_184463808 * dVar51) +
          dVar55 * _DAT_1844637a8 + dVar34 * _DAT_184463860 +
         dVar56 * _DAT_1844638d8 * dVar36 * dVar51) - _DAT_1844638e0) * _DAT_184463940) / dVar54;
  dVar55 = dVar56 * _DAT_184463908;
  dVar30 = dVar56 * _DAT_1844638d0;
  dVar56 = dVar56 * _DAT_1844638c0;
  dVar16 = _DAT_184463a18 / dVar35;
  dVar53 = (((((((dVar52 + dVar15 + dVar53) - dVar36 * _DAT_1844637b0 * dVar34) - dVar27 * dVar51) +
              dVar36 * _DAT_1844637b0 * dVar51) - dVar34 * _DAT_1844637e0) + _DAT_184463838) *
           _DAT_184463950) / dVar54;
  *(double *)(*puVar1 + 0x30) = dVar53;
  *(double *)(*puVar1 + 0x40) = dVar16;
  dVar15 = dVar51 * _DAT_184463780;
  *(double *)(*puVar1 + 0x48) = dVar53;
  dVar53 = dVar36 * _DAT_184463858;
  dVar16 = dVar36 * _DAT_1840053a8;
  *(double *)(*puVar1 + 0x50) =
       ((((((dVar30 * dVar34 - dVar15) - dVar55) - dVar56 * dVar51) + dVar34 * _DAT_184463798) -
        _DAT_1844637d8) * _DAT_184463960) / dVar54;
  dVar34 = dVar34 * _DAT_184463810;
  **(double **)(p + 0x288) =
       ((dVar51 * _DAT_183fd0828 + dVar16 + dVar53 * dVar51 + _DAT_184005470) * _DAT_184463968) /
       dVar35;
  dVar56 = dVar51 * _DAT_183fb40a0;
  dVar53 = dVar36 * _DAT_184463a00;
  dVar15 = dVar51 * _DAT_184463870;
  dVar16 = ((dVar51 * _DAT_184463810 - dVar34) + _DAT_184463888) * _DAT_184463958;
  *(double *)(*(longlong *)(p + 0x288) + 8) =
       (((dVar33 - dVar31) - _DAT_1844638b8) * _DAT_184463938) / dVar35;
  dVar15 = ((dVar15 - dVar32) + dVar32 * dVar51) - _DAT_184463870;
  *(double *)(*(longlong *)(p + 0x288) + 0x10) = dVar16 / dVar35;
  dVar16 = dVar36 * _DAT_184463830;
  dVar15 = dVar15 * _DAT_184463890;
  **(double **)(p + 0x290) =
       (((dVar53 - dVar56) - dVar36 * _DAT_1844638a8 * dVar51) * _DAT_184463820) / dVar35;
  *(double *)(*(longlong *)(p + 0x290) + 8) = dVar15 / dVar35;
  dVar56 = (dVar51 * _DAT_184463868 + dVar16) * _DAT_1844638b0;
  *(double *)(*(longlong *)(p + 0x290) + 0x10) =
       ((_DAT_183650d00 - dVar51) * _DAT_1844638c8) / dVar35;
  **(double **)(p + 0x298) = dVar56 / dVar35;
  pdVar44 = (double *)*puVar1;
  lVar48 = 0;
  pauVar3 = *(uint8_t (**) [16])(p + 0x2c0);
  dVar56 = _DAT_183650d00 / ((double)*(float *)(p + 4) + (double)*(float *)(p + 4));
  if (((uint8_t (*) [16])(pdVar44 + 0xb) < pauVar3) || (ha(pauVar3[5] + 8) < ha(pdVar44))) {
    dVar15 = pdVar44[2];
    dVar16 = pdVar44[3];
    {const double packHi=dVar56 * pdVar44[1],packLo=dVar56 * *pdVar44;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
    dVar53 = pdVar44[4];
    dVar27 = pdVar44[5];
    {const double packHi=dVar16 * dVar56,packLo=dVar15 * dVar56;auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar15 = pdVar44[6];
    dVar16 = pdVar44[7];
    {const double packHi=dVar27 * dVar56,packLo=dVar53 * dVar56;auto*packDst=reinterpret_cast<double*>(&(pauVar3[2]));packDst[0]=packLo;packDst[1]=packHi;}
    {const double packHi=dVar16 * dVar56,packLo=dVar15 * dVar56;auto*packDst=reinterpret_cast<double*>(&(pauVar3[3]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar49 = 8;
  }
  else {
    lVar49 = 0;
  }
  lVar45 = (8U - lVar49 >> 2) + 1;
  lVar42 = lVar49 + lVar45 * 4;
  pdVar41 = (double *)(*pauVar3 + lVar49 * 8 + 8);
  lVar46 = lVar45;
  do {
    pdVar40 = pdVar41 + 4;
    pdVar41[-1] = dVar56 * *(double *)
                            ((uint8_t *)((longlong)pdVar44 + (-0x28 - (longlong)pauVar3)) +
                            (longlong)pdVar40);
    *pdVar41 = dVar56 * *(double *)
                         ((uint8_t *)((longlong)pdVar44 + (-0x20 - (longlong)pauVar3)) +
                         (longlong)pdVar40);
    pdVar41[1] = dVar56 * *(double *)
                           ((uint8_t *)((longlong)pdVar44 + (-0x18 - (longlong)pauVar3)) +
                           (longlong)pdVar40);
    pdVar41[2] = dVar56 * *(double *)
                           ((uint8_t *)((longlong)pdVar44 + (-0x10 - (longlong)pauVar3)) +
                           (longlong)pdVar40);
    lVar46 = lVar46 + -1;
    pdVar41 = pdVar40;
  } while (lVar46 != 0);
  if (lVar42 < 0xc) {
    lVar42 = 0xc - lVar42;
    pdVar41 = (double *)(pauVar3[lVar45 * 2] + lVar49 * 8);
    do {
      *pdVar41 = dVar56 * *(double *)
                           ((uint8_t *)((longlong)pdVar44 + (-8 - (longlong)pauVar3)) +
                           (longlong)(pdVar41 + 1));
      lVar42 = lVar42 + -1;
      pdVar41 = pdVar41 + 1;
    } while (lVar42 != 0);
  }
  pdVar44 = *(double **)(p + 0x288);
  pdVar41 = *(double **)(p + 0x2c8);
  *pdVar41 = dVar56 * *pdVar44;
  pdVar41[1] = dVar56 * pdVar44[1];
  pdVar41[2] = dVar56 * pdVar44[2];
  pdVar41[3] = dVar56 * pdVar44[3];
  pauVar3 = *(uint8_t (**) [16])(p + 0x2b8);
  pdVar44 = *(double **)(p + 0x2c0);
  pdVar41 = *(double **)(p + 0x2b0);
  lVar49=0;lVar49=0;
  pdVar40 = pdVar44 + lVar49 + 1;
  lVar42 = (longlong)pdVar41 - (longlong)pdVar44;
  lVar46 = (longlong)pauVar3 - (longlong)pdVar44;
  lVar45 = (8U - lVar49 >> 2) + 1;
  lVar49 = lVar49 + lVar45 * 4;
  do {
    *(double *)(lVar46 + -8 + (longlong)pdVar40) =
         *(double *)(lVar42 + -8 + (longlong)pdVar40) - pdVar40[-1];
    *(double *)(lVar46 + (longlong)pdVar40) = *(double *)(lVar42 + (longlong)pdVar40) - *pdVar40;
    *(double *)(lVar46 + 8 + (longlong)pdVar40) =
         *(double *)(lVar42 + 8 + (longlong)pdVar40) - pdVar40[1];
    *(double *)(lVar46 + 0x10 + (longlong)pdVar40) =
         *(double *)(lVar42 + 0x10 + (longlong)pdVar40) - pdVar40[2];
    pdVar40 = pdVar40 + 4;
    lVar45 = lVar45 + -1;
  } while (lVar45 != 0);
  if (lVar49 < 0xc) {
    pdVar40 = pdVar44 + lVar49;
    lVar49 = 0xc - lVar49;
    do {
      *(double *)((longlong)pdVar40 + ((longlong)pauVar3 - (longlong)pdVar44)) =
           *(double *)((longlong)pdVar40 + ((longlong)pdVar41 - (longlong)pdVar44)) - *pdVar40;
      pdVar40 = pdVar40 + 1;
      lVar49 = lVar49 + -1;
    } while (lVar49 != 0);
  }
  SatchDist_27944f0(ha(p + 0x2b8));
  puVar6 = *(uint64_t **)(p + 0x2d0);
  lVar45 = 3;
  lVar42 = 0;
  lVar49 = 0;
  lVar46 = 3;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  pauVar3 = *(uint8_t (**) [16])(p + 0x2d0);
  do {
    lVar43 = *(longlong *)(p + 0x2b8);
    dVar56 = *(double *)(*(longlong *)(p + 0x290) + lVar42);
    lVar42 = lVar42 + 8;
    pdVar44 = (double *)(lVar49 + lVar43);
    dVar15 = dVar56 * pdVar44[1] + *(double *)(*pauVar3 + 8);
    {const double packHi=dVar15,packLo=dVar56 * *pdVar44 + *(double *)*pauVar3;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
    pdVar44 = (double *)(lVar49 + 0x10 + lVar43);
    lVar49 = lVar49 + 0x20;
    dVar15 = pdVar44[1] * dVar56 + *(double *)(pauVar3[1] + 8);
    {const double packHi=dVar15,packLo=*pdVar44 * dVar56 + *(double *)pauVar3[1];auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar46 = lVar46 + -1;
  } while (lVar46 != 0);
  pauVar3 = *(uint8_t (**) [16])(p + 0x2c0);
  pdVar44 = *(double **)(p + 0x2b0);
  if (((uint8_t (*) [16])(pdVar44 + 0xb) < pauVar3) || (ha(pauVar3[5] + 8) < ha(pdVar44))) {
    dVar56 = pdVar44[1] + *(double *)(*pauVar3 + 8);
    {const double packHi=dVar56,packLo=*pdVar44 + *(double *)*pauVar3;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
    dVar56 = pdVar44[3] + *(double *)(pauVar3[1] + 8);
    {const double packHi=dVar56,packLo=pdVar44[2] + *(double *)pauVar3[1];auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar56 = pdVar44[5] + *(double *)(pauVar3[2] + 8);
    {const double packHi=dVar56,packLo=pdVar44[4] + *(double *)pauVar3[2];auto*packDst=reinterpret_cast<double*>(&(pauVar3[2]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar56 = pdVar44[7] + *(double *)(pauVar3[3] + 8);
    {const double packHi=dVar56,packLo=pdVar44[6] + *(double *)pauVar3[3];auto*packDst=reinterpret_cast<double*>(&(pauVar3[3]));packDst[0]=packLo;packDst[1]=packHi;}
    lVar49 = 8;
  }
  else {
    lVar49 = 0;
  }
  lVar43 = (longlong)pdVar44 - (longlong)pauVar3;
  pdVar41 = (double *)(*pauVar3 + lVar49 * 8 + 8);
  lVar47 = (8U - lVar49 >> 2) + 1;
  lVar42 = lVar49 + lVar47 * 4;
  lVar46 = lVar47;
  do {
    pdVar41[-1] = *(double *)(lVar43 + -8 + (longlong)pdVar41) + pdVar41[-1];
    *pdVar41 = *(double *)(lVar43 + (longlong)pdVar41) + *pdVar41;
    pdVar41[1] = *(double *)(lVar43 + 8 + (longlong)pdVar41) + pdVar41[1];
    pdVar41[2] = *(double *)(lVar43 + 0x10 + (longlong)pdVar41) + pdVar41[2];
    pdVar41 = pdVar41 + 4;
    lVar46 = lVar46 + -1;
  } while (lVar46 != 0);
  if (lVar42 < 0xc) {
    pdVar41 = (double *)(pauVar3[lVar47 * 2] + lVar49 * 8);
    lVar42 = 0xc - lVar42;
    do {
      *pdVar41 = *(double *)((longlong)pdVar41 + ((longlong)pdVar44 - (longlong)pauVar3)) + *pdVar41
      ;
      pdVar41 = pdVar41 + 1;
      lVar42 = lVar42 + -1;
    } while (lVar42 != 0);
  }
  puVar6 = (uint64_t *)*puVar1;
  lVar49 = 0;
  *puVar6 = 0;
  puVar6[1] = 0;
  puVar6[2] = 0;
  puVar6[3] = 0;
  puVar6[4] = 0;
  puVar6[5] = 0;
  puVar6[6] = 0;
  puVar6[7] = 0;
  puVar6[8] = 0;
  puVar6[9] = 0;
  puVar6[10] = 0;
  puVar6[0xb] = 0;
  do {
    uVar4 = *puVar1;
    lVar46 = 0;
    lVar43 = 3;
    lVar42 = lVar49;
    do {
      lVar47 = *(longlong *)(p + 0x2b8);
      dVar56 = *(double *)(lVar42 + *(longlong *)(p + 0x2c0));
      lVar42 = lVar42 + 8;
      pdVar44 = (double *)(lVar46 + lVar47);
      dVar15 = dVar56 * pdVar44[1] + ((double *)(lVar49 + uVar4))[1];
      {const double packHi=dVar15,packLo=dVar56 * *pdVar44 + *(double *)(lVar49 + uVar4);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar49 + uVar4)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar44 = (double *)(lVar46 + 0x10 + lVar47);
      lVar46 = lVar46 + 0x20;
      pdVar41 = (double *)(lVar49 + 0x10 + uVar4);
      dVar15 = dVar56 * pdVar44[1] + pdVar41[1];
      {const double packHi=dVar15,packLo=dVar56 * *pdVar44 + *pdVar41;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar49 + 0x10 + uVar4)));packDst[0]=packLo;packDst[1]=packHi;}
      dVar56 = _UNK_183fc4ad8;
      dVar15 = _DAT_183fc4ad0;
      lVar43 = lVar43 + -1;
    } while (lVar43 != 0);
    lVar49 = lVar49 + 0x20;
  } while (lVar49 < 0x60);
  pauVar3 = *(uint8_t (**) [16])(p + 0x2b8);
  dVar16 = *(double *)(*pauVar3 + 8) * _UNK_183fc4ad8;
  {const double packHi=dVar16,packLo=*(double *)*pauVar3 * _DAT_183fc4ad0;auto*packDst=reinterpret_cast<double*>(&(*pauVar3));packDst[0]=packLo;packDst[1]=packHi;}
  dVar16 = *(double *)(pauVar3[1] + 8) * dVar56;
  {const double packHi=dVar16,packLo=*(double *)pauVar3[1] * dVar15;auto*packDst=reinterpret_cast<double*>(&(pauVar3[1]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar16 = *(double *)(pauVar3[2] + 8) * dVar56;
  {const double packHi=dVar16,packLo=*(double *)pauVar3[2] * dVar15;auto*packDst=reinterpret_cast<double*>(&(pauVar3[2]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar56 = *(double *)(pauVar3[3] + 8) * dVar56;
  {const double packHi=dVar56,packLo=*(double *)pauVar3[3] * dVar15;auto*packDst=reinterpret_cast<double*>(&(pauVar3[3]));packDst[0]=packLo;packDst[1]=packHi;}
  dVar56 = *(double *)(pauVar3[4] + 8);
  *(double *)pauVar3[4] = *(double *)pauVar3[4] + *(double *)pauVar3[4];
  dVar15 = *(double *)pauVar3[5];
  *(double *)(pauVar3[4] + 8) = dVar56 + dVar56;
  dVar56 = *(double *)(pauVar3[5] + 8);
  *(double *)pauVar3[5] = dVar15 + dVar15;
  *(double *)(pauVar3[5] + 8) = dVar56 + dVar56;
  pdVar44 = *(double **)(p + 0x2b8);
  do {
    pdVar40 = *(double **)(p + 0x2c8);
    dVar56 = *pdVar44;
    pdVar37 = pdVar44 + 1;
    pdVar41 = pdVar44 + 2;
    pdVar38 = pdVar44 + 3;
    pdVar44 = pdVar44 + 4;
    *(double *)(lVar48 + *(longlong *)(p + 0x288)) =(*pdVar37 * pdVar40[1] + *pdVar38 * pdVar40[3]) + (dVar56 * *pdVar40 + *pdVar41 * pdVar40[2]);
    lVar48 = lVar48 + 8;
    lVar45 = lVar45 + -1;
  } while (lVar45 != 0);
  puVar6 = *(uint64_t **)(p + 0x2d0);
  puVar5 = *(uint64_t **)(p + 0x290);
  uVar39 = puVar6[1];
  *puVar5 = *puVar6;
  puVar5[1] = uVar39;
  uVar39 = puVar6[3];
  puVar5[2] = puVar6[2];
  puVar5[3] = uVar39;
  pdVar44 = *(double **)(p + 0x2d0);
  pdVar41 = *(double **)(p + 0x2c8);
  **(double **)(p + 0x2d8) =(pdVar44[1] * pdVar41[1] + pdVar44[3] * pdVar41[3]) + (*pdVar44 * *pdVar41 + pdVar44[2] * pdVar41[2]);
  pdVar44 = *(double **)(p + 0x298);
  pdVar41 = *(double **)(p + 0x2d8);
  *pdVar44 = *pdVar44 + *pdVar41;
  pdVar44[1] = pdVar41[1] + pdVar44[1];
  return;
}
void Jca100_293c830(longlong p)
{
alignas(32)std::array<unsigned char,104>nativeStack{};

  float fVar1;
  float fVar2;
  float n2;
auto*afStack_48=reinterpret_cast<float*>(nativeStack.data()+0);
auto*afStack_40=reinterpret_cast<float*>(nativeStack.data()+8);
auto&uStack_30=*reinterpret_cast<ulonglong*>(nativeStack.data()+24);
  fVar2 = *(float *)(p + 0x67c);
  fVar1 = Echo_1ff29c0(_DAT_183c96df8,*(float *)(p + 4));
  fVar1 = fVar1 * _DAT_18365dc4c;
  fVar2 = reyfx_powf(_DAT_18365dc68,(fVar2 * fVar2 * _DAT_18365dc68) / _DAT_183672c1c);
  n2 = (_DAT_183650ce8 / fVar1) / fVar1;
  Echo_1ff87a0(hp<float>(afStack_40),hp<float>(afStack_48),_DAT_183650ce8,(fVar2 / fVar1) / _DAT_18365db30,n2,
               _DAT_183650ce8,((_DAT_183650ce8 / fVar2) / fVar1) / _DAT_18365db30,n2,
               *(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0x304),ha((longlong)afStack_40),ha((longlong)afStack_48));
  return;
}
void Jca100_293c950(longlong p)
{
  uint64_t *puVar1;
  uint uVar2;
  uint uVar3;
  longlong *p_00;
  float fVar4;
  p_00 = (longlong *)(p + 0x3b0);
  puVar1 = (uint64_t *)*p_00;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1 = *(uint64_t **)(p + 0x3b8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1 = *(uint64_t **)(p + 0x3c0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x3c8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x3d0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x3d8);
  *puVar1 = 0;
  puVar1[1] = 0;
  *(float *)*p_00 = hfFloat(0xbca94196u);
  *(float *)(*p_00 + 4) = 0;
  *(float *)(*p_00 + 8) = hfFloat(0xc60e0ba3u);
  *(float *)(*p_00 + 0x10) = 0;
  *(float *)(*p_00 + 0x14) = 0;
  *(float *)(*p_00 + 0x18) = hfFloat(0x469c4000u);
  *(float *)(*p_00 + 0x20) = hfFloat(0x3eaaaaabu);
  *(float *)(*p_00 + 0x24) = hfFloat(0xbeaaaaabu);
  *(float *)(*p_00 + 0x28) = hfFloat(0xc43faaabu);
  **(float **)(p + 0x3b8) = 0;
  *(float *)(*(longlong *)(p + 0x3b8) + 4) = hfFloat(0xc60e0ba3u);
  *(float *)(*(longlong *)(p + 0x3b8) + 8) = 0;
  *(float *)(*(longlong *)(p + 0x3b8) + 0x10) = 0;
  *(float *)(*(longlong *)(p + 0x3b8) + 0x14) = 0;
  *(float *)(*(longlong *)(p + 0x3b8) + 0x18) = hfFloat(0xc69c4000u);
  *(float *)(*(longlong *)(p + 0x3b8) + 0x20) = 0;
  *(float *)(*(longlong *)(p + 0x3b8) + 0x24) = 0;
  *(float *)(*(longlong *)(p + 0x3b8) + 0x28) = 0;
  **(float **)(p + 0x3c0) = hfFloat(0x460e0ba3u);
  *(float *)(*(longlong *)(p + 0x3c0) + 4) = 0;
  *(float *)(*(longlong *)(p + 0x3c0) + 8) = 0;
  **(float **)(p + 0x3c8) = hfFloat(0xbf800000u);
  *(float *)(*(longlong *)(p + 0x3c8) + 4) = 0;
  *(float *)(*(longlong *)(p + 0x3c8) + 8) = 0;
  **(float **)(p + 0x3d0) = hfFloat(0x3f800000u);
  *(float *)(*(longlong *)(p + 0x3d0) + 4) = 0;
  *(float *)(*(longlong *)(p + 0x3d0) + 8) = 0;
  **(float **)(p + 0x3d8) = hfFloat(0xc2485604u);
  if (*(char *)(p + 0xd) == '\0') {
    fVar4 = _DAT_183650ce8;
  }
  else {
    fVar4 = _DAT_18365dbe0;
  }
  Bassman59_290dc10(ha((longlong)p_00),fVar4 * *(float *)(p + 4));
  SD1_2863dc0(ha(p + 0x448),**(float **)(p + 0x400));
  uVar3 = _DAT_18541f9d0;
  uVar2 = _DAT_18541f9cc;
  puVar1 = *(uint64_t **)(p + 0x408);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x410);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x418);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x420);
  *puVar1 = 0;
  puVar1[1] = 0;
  **(float **)(p + 0x408) = uVar2;
  *(float *)(*(longlong *)(p + 0x408) + 4) = uVar3;
  **(float **)(p + 0x410) = *(float *)(p + 0x478);
  *(float *)(*(longlong *)(p + 0x410) + 4) = hfFloat(0x3da9d899u);
  *(float *)(*(longlong *)(p + 0x410) + 8) = hfFloat(0x3b45d693u);
  **(float **)(p + 0x420) = 0;
  return;
}}
