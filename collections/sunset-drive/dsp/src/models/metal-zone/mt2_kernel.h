#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#include <stdexcept>
#include <type_traits>
namespace reyfx::mt2_native {inline uint32_t hfBits(float x){uint32_t w;std::memcpy(&w,&x,4);return w;}inline float hfFloat(uint32_t w){float x;std::memcpy(&x,&w,4);return x;}inline int32_t& hi(float*p,unsigned i){return reinterpret_cast<int32_t*>(p)[i];}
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
inline const float _DAT_18400561c=hfFloat(1167115222u);
inline const float _DAT_184005620=hfFloat(1170918471u);
inline const float _DAT_184005624=hfFloat(1184684646u);
inline const float _DAT_184005628=hfFloat(1285149696u);
inline const float _DAT_18400562c=hfFloat(1286366484u);
inline const float _DAT_184005630=hfFloat(1287269220u);
inline const float _DAT_184005634=hfFloat(1374664945u);
inline const float _DAT_184005638=hfFloat(1378884181u);
inline const float _DAT_18400563c=hfFloat(1380846164u);
inline const float _DAT_184005640=hfFloat(1384473454u);
inline const float _DAT_184005644=hfFloat(1440579870u);
inline const float _DAT_184005648=hfFloat(3431496714u);
inline const float _DAT_18400564c=hfFloat(3540530360u);
void BigPig_2799610(longlong p,float *input,float *output,uint n);
void BigPig_2799570(longlong p);
void BigPig_279a300(longlong p,float value);
void BigPig_279a390(longlong p,float value);
void BigPig_279a380(longlong p,float value);
void BigPig_279a3b0(longlong p,bool value);
void BigPig_279a400(longlong p,float value);
void BigPig_279a480(longlong p,float value);
void BigPig_28cdea0(float *b,float *a,float gain,float frequency,float rate);
void BigPig_2b8acb0(longlong p);
void BigPig_276a4c0(longlong p,float rate);
void BigPig_276a1c0(longlong *matrix);
void BigPig_2799610(longlong p,float *input,float *output,uint n)
{
  float fVar1;
  float *pfVar2;
  float *pfVar3;
  float *pfVar4;
  float *pfVar5;
  uint uVar6;
  int iVar7;
  longlong lVar8;
  float *pfVar9;
  uint uVar10;
  ulonglong uVar11;
  uint uVar12;
  int iVar13;
  longlong lVar14;
  longlong lVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  uint auStackX_20 [2];
  lVar15 = (longlong)(int)n;
  FUN_181ff5540(ha(p + 0x28),ha(input),ha(output),n);
  fVar1 = _DAT_183650ce8;
  if (*(char *)(p + 0x18) == '\x01') {
    auStackX_20[0] = n;
    SD1_28bca70(ha(p + 0x208),hp<float>(output),hp<float>(*(float **)(p + 0x248)),hp<uint>(auStackX_20));
    fVar1 = _DAT_183650ce8;
    iVar13 = 0;
    if (0 < (int)auStackX_20[0]) {
      lVar14 = 0;
      do {
        pfVar9 = *(float **)(p + 0x78);
        pfVar2 = *(float **)(p + 0x68);
        pfVar3 = *(float **)(p + 0xf8);
        fVar18 = *(float *)(lVar14 + *(longlong *)(p + 0x248));
        pfVar4 = *(float **)(p + 0x90);
        fVar17 = **(float **)(p + 0xa8);
        fVar23 = *pfVar4;
        fVar16 = pfVar4[2];
        fVar20 = pfVar4[1];
        fVar19 = fVar18 + **(float **)(p + 0x98);
        pfVar4 = *(float **)(p + 0x80);
        fVar22 = fVar20 * pfVar9[1] + fVar23 * *pfVar9 + fVar16 * pfVar9[2] + fVar19 * *pfVar4 +
                 fVar17 * *pfVar2;
        pfVar5 = *(float **)(p + 0x50);
        fVar21 = fVar23 * pfVar9[8] + fVar20 * pfVar9[9] + fVar16 * pfVar9[10] + fVar19 * pfVar4[2]
                 + fVar17 * pfVar2[2];
        fVar23 = fVar23 * pfVar9[4] + fVar20 * pfVar9[5] + fVar16 * pfVar9[6] + fVar19 * pfVar4[1] +
                 fVar17 * pfVar2[1];
        fVar17 = fVar23 * pfVar5[1] + fVar22 * *pfVar5 + fVar21 * pfVar5[2] +
                 fVar18 * **(float **)(p + 0x58);
        if (*pfVar3 < fVar17) {
          iVar7 = *(int *)(p + 0xd8);
          uVar11 = (ulonglong)iVar7;
          if (fVar17 < pfVar3[uVar11 * 3]) {
            uVar10 = 0;
            while (1 < iVar7) {
              uVar12 = (int)((uint)uVar11 + uVar10) >> 1;
              uVar6 = uVar12;
              if (pfVar3[(longlong)(int)uVar12 * 3] <= fVar17) {
                uVar6 = (uint)uVar11;
                uVar10 = uVar12;
              }
              uVar11 = (ulonglong)uVar6;
              iVar7 = uVar6 - uVar10;
            }
            lVar8 = (longlong)(int)uVar10;
            fVar16 = (fVar17 - pfVar3[lVar8 * 3]) / (pfVar3[lVar8 * 3 + 3] - pfVar3[lVar8 * 3]);
            fVar16 = (fVar1 - fVar16) * pfVar3[lVar8 * 3 + 1] + fVar16 * pfVar3[lVar8 * 3 + 4];
          }
          else {
            fVar16 = (fVar17 - pfVar3[uVar11 * 3]) * *(float *)(p + 0xe8) + pfVar3[uVar11 * 3 + 1];
          }
        }
        else {
          fVar16 = (fVar17 - *pfVar3) * *(float *)(p + 0xe4) + pfVar3[1];
        }
        **(float **)(p + 0xa8) = fVar16;
        **(float **)(p + 0x90) = **(float **)(p + 0x68) * **(float **)(p + 0xa8) + fVar22;
        *(float *)(*(longlong *)(p + 0x90) + 4) =
             *(float *)(*(longlong *)(p + 0x68) + 4) * **(float **)(p + 0xa8) + fVar23;
        *(float *)(*(longlong *)(p + 0x90) + 8) =
             *(float *)(*(longlong *)(p + 0x68) + 8) * **(float **)(p + 0xa8) + fVar21;
        **(float **)(p + 0xa0) = **(float **)(p + 0x88) * **(float **)(p + 0xa8) + fVar17;
        **(float **)(p + 0x98) = fVar18;
        pfVar9 = *(float **)(p + 0x140);
        pfVar2 = *(float **)(p + 0x90);
        pfVar3 = *(float **)(p + 0x130);
        pfVar4 = *(float **)(p + 0x158);
        fVar18 = **(float **)(p + 0x170);
        fVar17 = *pfVar4;
        fVar23 = pfVar4[1];
        fVar16 = pfVar4[2];
        fVar22 = pfVar2[1] * *(float *)(p + 0x1cc) + *(float *)(p + 0x1c8) * *pfVar2 +
                 pfVar2[2] * *(float *)(p + 0x1d0);
        fVar20 = fVar22 + **(float **)(p + 0x160);
        pfVar2 = *(float **)(p + 0x148);
        fVar19 = fVar23 * pfVar9[1] + fVar17 * *pfVar9 + fVar16 * pfVar9[2] + fVar20 * *pfVar2 +
                 fVar18 * *pfVar3;
        fVar21 = fVar17 * pfVar9[4] + fVar23 * pfVar9[5] + fVar16 * pfVar9[6] + fVar20 * pfVar2[1] +
                 fVar18 * pfVar3[1];
        pfVar4 = *(float **)(p + 0x1c0);
        pfVar5 = *(float **)(p + 0x118);
        fVar17 = fVar17 * pfVar9[8] + fVar23 * pfVar9[9] + fVar16 * pfVar9[10] + fVar20 * pfVar2[2]
                 + fVar18 * pfVar3[2];
        fVar18 = fVar21 * pfVar5[1] + fVar19 * *pfVar5 + fVar17 * pfVar5[2] +
                 fVar22 * **(float **)(p + 0x120);
        if (*pfVar4 < fVar18) {
          iVar7 = *(int *)(p + 0x1a0);
          uVar11 = (ulonglong)iVar7;
          if (fVar18 < pfVar4[uVar11 * 3]) {
            uVar10 = 0;
            while (1 < iVar7) {
              uVar12 = (int)((uint)uVar11 + uVar10) >> 1;
              uVar6 = uVar12;
              if (pfVar4[(longlong)(int)uVar12 * 3] <= fVar18) {
                uVar6 = (uint)uVar11;
                uVar10 = uVar12;
              }
              uVar11 = (ulonglong)uVar6;
              iVar7 = uVar6 - uVar10;
            }
            lVar8 = (longlong)(int)uVar10;
            fVar23 = (fVar18 - pfVar4[lVar8 * 3]) / (pfVar4[lVar8 * 3 + 3] - pfVar4[lVar8 * 3]);
            fVar23 = (fVar1 - fVar23) * pfVar4[lVar8 * 3 + 1] + fVar23 * pfVar4[lVar8 * 3 + 4];
          }
          else {
            fVar23 = (fVar18 - pfVar4[uVar11 * 3]) * *(float *)(p + 0x1b0) + pfVar4[uVar11 * 3 + 1];
          }
        }
        else {
          fVar23 = (fVar18 - *pfVar4) * *(float *)(p + 0x1ac) + pfVar4[1];
        }
        **(float **)(p + 0x170) = fVar23;
        iVar13 = iVar13 + 1;
        **(float **)(p + 0x158) = **(float **)(p + 0x130) * **(float **)(p + 0x170) + fVar19;
        *(float *)(*(longlong *)(p + 0x158) + 4) =
             *(float *)(*(longlong *)(p + 0x130) + 4) * **(float **)(p + 0x170) + fVar21;
        *(float *)(*(longlong *)(p + 0x158) + 8) =
             *(float *)(*(longlong *)(p + 0x130) + 8) * **(float **)(p + 0x170) + fVar17;
        **(float **)(p + 0x168) = **(float **)(p + 0x150) * **(float **)(p + 0x170) + fVar18;
        **(float **)(p + 0x160) = fVar22;
        pfVar9 = *(float **)(p + 0x158);
        *(float *)(lVar14 + *(longlong *)(p + 0x248)) =
             pfVar9[1] * *(float *)(p + 0x1d8) + *pfVar9 * *(float *)(p + 0x1d4) +
             pfVar9[2] * *(float *)(p + 0x1dc);
        lVar14 = lVar14 + 4;
      } while (iVar13 < (int)auStackX_20[0]);
    }
    SD1_28bcc00(ha(p + 0x228),hp<float>(*(float **)(p + 0x248)),hp<float>(output),hp<uint>(auStackX_20));
  }
  else if (0 < (int)n) {
    lVar14 = 0;
    do {
      pfVar9 = *(float **)(p + 0x78);
      pfVar2 = *(float **)(p + 0x90);
      pfVar3 = *(float **)(p + 0x68);
      fVar18 = output[lVar14];
      fVar17 = *pfVar2;
      fVar23 = pfVar2[2];
      pfVar4 = *(float **)(p + 0xf8);
      fVar16 = pfVar2[1];
      fVar19 = fVar18 + **(float **)(p + 0x98);
      pfVar2 = *(float **)(p + 0x80);
      fVar20 = **(float **)(p + 0xa8);
      fVar22 = fVar16 * pfVar9[1] + fVar17 * *pfVar9 + fVar23 * pfVar9[2] + fVar19 * *pfVar2 +
               fVar20 * *pfVar3;
      pfVar5 = *(float **)(p + 0x50);
      fVar21 = fVar17 * pfVar9[8] + fVar16 * pfVar9[9] + fVar23 * pfVar9[10] + fVar19 * pfVar2[2] +
               fVar20 * pfVar3[2];
      fVar23 = fVar17 * pfVar9[4] + fVar16 * pfVar9[5] + fVar23 * pfVar9[6] + fVar19 * pfVar2[1] +
               fVar20 * pfVar3[1];
      fVar17 = fVar23 * pfVar5[1] + fVar22 * *pfVar5 + fVar21 * pfVar5[2] +
               fVar18 * **(float **)(p + 0x58);
      if (*pfVar4 < fVar17) {
        iVar13 = *(int *)(p + 0xd8);
        uVar11 = (ulonglong)iVar13;
        if (fVar17 < pfVar4[uVar11 * 3]) {
          uVar10 = 0;
          while (1 < iVar13) {
            uVar12 = (int)((uint)uVar11 + uVar10) >> 1;
            uVar6 = uVar12;
            if (pfVar4[(longlong)(int)uVar12 * 3] <= fVar17) {
              uVar6 = (uint)uVar11;
              uVar10 = uVar12;
            }
            uVar11 = (ulonglong)uVar6;
            iVar13 = uVar6 - uVar10;
          }
          lVar8 = (longlong)(int)uVar10;
          fVar16 = (fVar17 - pfVar4[lVar8 * 3]) / (pfVar4[lVar8 * 3 + 3] - pfVar4[lVar8 * 3]);
          fVar16 = (fVar1 - fVar16) * pfVar4[lVar8 * 3 + 1] + fVar16 * pfVar4[lVar8 * 3 + 4];
        }
        else {
          fVar16 = (fVar17 - pfVar4[uVar11 * 3]) * *(float *)(p + 0xe8) + pfVar4[uVar11 * 3 + 1];
        }
      }
      else {
        fVar16 = (fVar17 - *pfVar4) * *(float *)(p + 0xe4) + pfVar4[1];
      }
      **(float **)(p + 0xa8) = fVar16;
      **(float **)(p + 0x90) = **(float **)(p + 0x68) * **(float **)(p + 0xa8) + fVar22;
      *(float *)(*(longlong *)(p + 0x90) + 4) =
           *(float *)(*(longlong *)(p + 0x68) + 4) * **(float **)(p + 0xa8) + fVar23;
      *(float *)(*(longlong *)(p + 0x90) + 8) =
           *(float *)(*(longlong *)(p + 0x68) + 8) * **(float **)(p + 0xa8) + fVar21;
      **(float **)(p + 0xa0) = **(float **)(p + 0x88) * **(float **)(p + 0xa8) + fVar17;
      **(float **)(p + 0x98) = fVar18;
      pfVar9 = *(float **)(p + 0x140);
      pfVar2 = *(float **)(p + 0x90);
      pfVar3 = *(float **)(p + 0x130);
      pfVar4 = *(float **)(p + 0x158);
      fVar18 = **(float **)(p + 0x170);
      fVar17 = *pfVar4;
      fVar23 = pfVar4[1];
      fVar16 = pfVar4[2];
      fVar22 = pfVar2[1] * *(float *)(p + 0x1cc) + *(float *)(p + 0x1c8) * *pfVar2 +
               pfVar2[2] * *(float *)(p + 0x1d0);
      fVar20 = fVar22 + **(float **)(p + 0x160);
      pfVar2 = *(float **)(p + 0x148);
      fVar19 = fVar23 * pfVar9[1] + fVar17 * *pfVar9 + fVar16 * pfVar9[2] + fVar20 * *pfVar2 +
               fVar18 * *pfVar3;
      fVar21 = fVar17 * pfVar9[4] + fVar23 * pfVar9[5] + fVar16 * pfVar9[6] + fVar20 * pfVar2[1] +
               fVar18 * pfVar3[1];
      pfVar4 = *(float **)(p + 0x1c0);
      pfVar5 = *(float **)(p + 0x118);
      fVar17 = fVar17 * pfVar9[8] + fVar23 * pfVar9[9] + fVar16 * pfVar9[10] + fVar20 * pfVar2[2] +
               fVar18 * pfVar3[2];
      fVar18 = fVar21 * pfVar5[1] + fVar19 * *pfVar5 + fVar17 * pfVar5[2] +
               fVar22 * **(float **)(p + 0x120);
      if (*pfVar4 < fVar18) {
        iVar13 = *(int *)(p + 0x1a0);
        uVar11 = (ulonglong)iVar13;
        if (fVar18 < pfVar4[uVar11 * 3]) {
          uVar10 = 0;
          while (1 < iVar13) {
            uVar12 = (int)((uint)uVar11 + uVar10) >> 1;
            uVar6 = uVar12;
            if (pfVar4[(longlong)(int)uVar12 * 3] <= fVar18) {
              uVar6 = (uint)uVar11;
              uVar10 = uVar12;
            }
            uVar11 = (ulonglong)uVar6;
            iVar13 = uVar6 - uVar10;
          }
          lVar8 = (longlong)(int)uVar10;
          fVar23 = (fVar18 - pfVar4[lVar8 * 3]) / (pfVar4[lVar8 * 3 + 3] - pfVar4[lVar8 * 3]);
          fVar23 = (fVar1 - fVar23) * pfVar4[lVar8 * 3 + 1] + fVar23 * pfVar4[lVar8 * 3 + 4];
        }
        else {
          fVar23 = (fVar18 - pfVar4[uVar11 * 3]) * *(float *)(p + 0x1b0) + pfVar4[uVar11 * 3 + 1];
        }
      }
      else {
        fVar23 = (fVar18 - *pfVar4) * *(float *)(p + 0x1ac) + pfVar4[1];
      }
      **(float **)(p + 0x170) = fVar23;
      **(float **)(p + 0x158) = **(float **)(p + 0x130) * **(float **)(p + 0x170) + fVar19;
      *(float *)(*(longlong *)(p + 0x158) + 4) =
           *(float *)(*(longlong *)(p + 0x130) + 4) * **(float **)(p + 0x170) + fVar21;
      *(float *)(*(longlong *)(p + 0x158) + 8) =
           *(float *)(*(longlong *)(p + 0x130) + 8) * **(float **)(p + 0x170) + fVar17;
      **(float **)(p + 0x168) = **(float **)(p + 0x150) * **(float **)(p + 0x170) + fVar18;
      **(float **)(p + 0x160) = fVar22;
      pfVar9 = *(float **)(p + 0x158);
      output[lVar14] =
           pfVar9[1] * *(float *)(p + 0x1d8) + *pfVar9 * *(float *)(p + 0x1d4) +
           pfVar9[2] * *(float *)(p + 0x1dc);
      lVar14 = lVar14 + 1;
    } while (lVar14 < lVar15);
  }
  SD1_2b8b270(ha(p + 0x1e0),hp<float>(output),hp<float>(output),n);
  fVar1 = *(float *)(p + 0x24);
  uVar11 = (ulonglong)(uint)((int)n >> 2);
  pfVar9 = output;
  if (0 < (int)n >> 2) {
    do {
      *pfVar9 = fVar1 * *pfVar9;
      pfVar9[1] = fVar1 * pfVar9[1];
      pfVar9[2] = fVar1 * pfVar9[2];
      pfVar9[3] = fVar1 * pfVar9[3];
      uVar11 = uVar11 - 1;
      pfVar9 = pfVar9 + 4;
    } while (uVar11 != 0);
  }
  uVar10 = n & 3;
  if (uVar10 != 1) {
    if (uVar10 != 2) {
      if (uVar10 != 3) {
        return;
      }
      output[lVar15 + -3] = fVar1 * output[lVar15 + -3];
    }
    output[lVar15 + -2] = fVar1 * output[lVar15 + -2];
  }
  output[lVar15 + -1] = fVar1 * output[lVar15 + -1];
  return;
}
void BigPig_2799570(longlong p)
{
  uint64_t *puVar1;
  FUN_181ff5140(ha(p + 0x28));
  puVar1 = *(uint64_t **)(p + 0x90);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x98);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0xa0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0xa8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x158);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x160);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x168);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x170);
  *puVar1 = 0;
  puVar1[1] = 0;
  BigPig_2b8acb0(ha(p + 0x1e0));
  SatchOSReset(p + 0x208);
  *(uint64_t *)(p + 0x228) = 0;
  *(uint64_t *)(p + 0x230) = 0;
  *(uint64_t *)(p + 0x238) = 0;
  *(uint64_t *)(p + 0x240) = 0;
  return;
}
void BigPig_279a300(longlong p,float value)
{
  float fVar1;
  float afStackX_8 [4];
  float afStackX_18 [4];
  fVar1 = reyfx_powf(value,_DAT_183c96d10);
  *(float *)(p + 0xc) = fVar1;
  fVar1 = nativeDecibels(_DAT_183672bfc);
  BigPig_28cdea0(hp<float>(afStackX_18),hp<float>(afStackX_8),fVar1 * *(float *)(p + 0xc) * *(float *)(p + 0x1c),
                _DAT_183672c5c,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x28),ha((longlong)afStackX_18),ha((longlong)afStackX_8));
  return;
}
void BigPig_279a390(longlong p,float value)
{
  *(float *)(p + 0x14) = value;
  *(float *)(p + 0x24) = value * *(float *)(p + 0x20);
  return;
}
void BigPig_279a380(longlong p,float value)
{
  float fVar1;
  float fVar2;
  float afStack_48 [4];
  float afStack_38 [4];

  *(float *)(p + 0x10) = value;
  fVar2 = _DAT_183650ce8 - *(float *)(p + 0x10);
  fVar1 = fVar2 * fVar2;
  SD1_1ff89a0(hp<float>(afStack_38),hp<float>(afStack_48),0.0,fVar2 * _DAT_18400564c - _DAT_184005634,
                     _DAT_184005648,fVar2 * _DAT_184005624 - _DAT_184005624,_DAT_184005644,
                     (fVar2 * _DAT_18400563c - fVar1 * _DAT_184005638) + _DAT_184005640,
                     (fVar2 * _DAT_184005628 - fVar1 * _DAT_18400562c) + _DAT_184005630,
                     (fVar2 * _DAT_184005620 - fVar1 * _DAT_184005620) + _DAT_18400561c,
                     *(float *)(p + 4));
  SD1_2b8add0(ha(p + 0x1e0),hp<float>(afStack_38),hp<float>(afStack_48));
  return;
}
void BigPig_279a3b0(longlong p,bool value)
{
  uint64_t *puVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong lVar4;
  int iVar5;
  float fVar6;
  float fVar7;
  if ((bool)*(char *)(p + 0x18) == value) {
    return;
  }
  *(bool *)(p + 0x18) = value;
  if (value) {
    SatchOSReset(p + 0x208);
    SatchOSReset(p + 0x228);
  }
  fVar7 = _DAT_18365dc28;
  puVar1 = *(uint64_t **)(p + 0x38);
  plVar3 = (longlong *)(p + 0x38);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1 = *(uint64_t **)(p + 0x40);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x48);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x50);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x58);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x60);
  *puVar1 = 0;
  puVar1[1] = 0;
  *(float *)*plVar3 = hfFloat(0xc4952870u);
  *(float *)(*plVar3 + 4) = 0;
  *(float *)(*plVar3 + 8) = hfFloat(0x41659649u);
  *(float *)(*plVar3 + 0x10) = 0;
  *(float *)(*plVar3 + 0x14) = 0;
  *(float *)(*plVar3 + 0x18) = 0;
  *(float *)(*plVar3 + 0x20) = hfFloat(0x4867e672u);
  *(float *)(*plVar3 + 0x24) = 0;
  *(float *)(*plVar3 + 0x28) = hfFloat(0xc5f2f03cu);
  **(float **)(p + 0x40) = hfFloat(0x44952870u);
  *(float *)(*(longlong *)(p + 0x40) + 4) = 0;
  *(float *)(*(longlong *)(p + 0x40) + 8) = hfFloat(0xc867e672u);
  **(float **)(p + 0x48) = 0;
  *(float *)(*(longlong *)(p + 0x48) + 4) = hfFloat(0x49742400u);
  *(float *)(*(longlong *)(p + 0x48) + 8) = hfFloat(0xceee6b28u);
  **(float **)(p + 0x50) = 0;
  *(float *)(*(longlong *)(p + 0x50) + 4) = hfFloat(0xbf800000u);
  *(float *)(*(longlong *)(p + 0x50) + 8) = hfFloat(0x3f800000u);
  *(float *)(p + 0x1c8) = hfFloat(0xbcb052a6u);
  *(float *)(p + 0x1cc) = 0;
  *(float *)(p + 0x1d0) = hfFloat(0x3f7cfce2u);
  if (*(char *)(p + 0x18) == '\0') {
    fVar6 = _DAT_183650ce8;
  }
  else {
    fVar6 = fVar7;
  }
  BigPig_276a4c0(ha((longlong)plVar3),fVar6 * *(float *)(p + 4));
  SD1_2863dc0(ha(p + 0xd0),**(float **)(p + 0x88));
  plVar3 = (longlong *)(p + 0x100);
  puVar1 = (uint64_t *)*plVar3;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1 = *(uint64_t **)(p + 0x108);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x110);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x118);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x120);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x128);
  *puVar1 = 0;
  puVar1[1] = 0;
  *(float *)*plVar3 = hfFloat(0xc49526f4u);
  *(float *)(*plVar3 + 4) = 0;
  *(float *)(*plVar3 + 8) = hfFloat(0x4165fe33u);
  *(float *)(*plVar3 + 0x10) = 0;
  *(float *)(*plVar3 + 0x14) = 0;
  *(float *)(*plVar3 + 0x18) = 0;
  *(float *)(*plVar3 + 0x20) = hfFloat(0x48684f68u);
  *(float *)(*plVar3 + 0x24) = 0;
  *(float *)(*plVar3 + 0x28) = hfFloat(0xc5ebc410u);
  **(float **)(p + 0x108) = hfFloat(0x449526f4u);
  *(float *)(*(longlong *)(p + 0x108) + 4) = 0;
  *(float *)(*(longlong *)(p + 0x108) + 8) = hfFloat(0xc8684f68u);
  **(float **)(p + 0x110) = 0;
  *(float *)(*(longlong *)(p + 0x110) + 4) = hfFloat(0x49742400u);
  *(float *)(*(longlong *)(p + 0x110) + 8) = hfFloat(0xceee6b28u);
  **(float **)(p + 0x118) = 0;
  *(float *)(*(longlong *)(p + 0x118) + 4) = hfFloat(0xbf800000u);
  *(float *)(*(longlong *)(p + 0x118) + 8) = hfFloat(0x3f800000u);
  *(float *)(p + 0x1d4) = hfFloat(0xbcb0a275u);
  *(float *)(p + 0x1d8) = 0;
  *(float *)(p + 0x1dc) = hfFloat(0x3f7cfb85u);
  if (*(char *)(p + 0x18) == '\0') {
    fVar7 = _DAT_183650ce8;
  }
  BigPig_276a4c0(ha((longlong)plVar3),fVar7 * *(float *)(p + 4));
  fVar7 = **(float **)(p + 0x150);
  iVar5 = 0;
  if (0 < *(int *)(p + 0x19c)) {
    lVar4 = 0;
    do {
      lVar2 = *(longlong *)(p + 0x1c0);
      iVar5 = iVar5 + 1;
      *(float *)(lVar4 + lVar2) =
           *(float *)(lVar4 + 8 + lVar2) - fVar7 * *(float *)(lVar4 + 4 + lVar2);
      lVar4 = lVar4 + 0xc;
    } while (iVar5 < *(int *)(p + 0x19c));
  }
  fVar6 = _DAT_183650ce8;
  *(float *)(p + 0x1ac) = *(float *)(p + 0x1b4) / (_DAT_183650ce8 - *(float *)(p + 0x1b4) * fVar7);
  *(float *)(p + 0x1b0) = *(float *)(p + 0x1b8) / (fVar6 - *(float *)(p + 0x1b8) * fVar7);
  return;
}
void BigPig_279a400(longlong p,float value)
{
  float fVar1;
  float afStackX_8 [4];
  float afStackX_18 [4];
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x1c) = fVar1;
  fVar1 = nativeDecibels(_DAT_183672bfc);
  BigPig_28cdea0(hp<float>(afStackX_18),hp<float>(afStackX_8),fVar1 * *(float *)(p + 0xc) * *(float *)(p + 0x1c),
                _DAT_183672c5c,*(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x28),ha((longlong)afStackX_18),ha((longlong)afStackX_8));
  return;
}
void BigPig_279a480(longlong p,float value)
{
  float fVar1;
  fVar1 = nativeDecibels(value);
  *(float *)(p + 0x20) = fVar1;
  *(float *)(p + 0x24) = fVar1 * *(float *)(p + 0x14);
  return;
}
void BigPig_28cdea0(float *b,float *a,float gain,float frequency,float rate)
{
  float fVar1;
  float fVar2;
  float fVar3;
  fVar2 = frequency * _DAT_18365dc08;
  fVar3 = _DAT_183650ce8 / (fVar2 + rate);
  fVar1 = fVar3 * fVar2 * gain;
  *b = fVar1;
  b[1] = fVar1;
  *a = (fVar2 - rate) * fVar3;
  return;
}
void BigPig_2b8acb0(longlong p)
{
  *(uint64_t *)(p + 0x1c) = 0;
  *(float *)(p + 0x24) = 0;
  return;
}
void BigPig_276a4c0(longlong p,float rate)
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
  longlong lVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  puVar2 = *(uint64_t **)(p + 0x80);
  fVar15 = rate + rate;
  lVar10 = 0;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  **(float **)(p + 0x80) = fVar15;
  *(float *)(*(longlong *)(p + 0x80) + 0x14) = fVar15;
  *(float *)(*(longlong *)(p + 0x80) + 0x28) = fVar15;
  pfVar8 = *(float **)(p + 0x88);
  pfVar7 = *(float **)p;
  pfVar6 = *(float **)(p + 0x80);
  if (((pfVar7 + 0xb < pfVar8) || (pfVar8 + 0xb < pfVar7)) &&
     ((pfVar6 + 0xb < pfVar8 || (pfVar8 + 0xb < pfVar6)))) {
    lVar13 = (longlong)pfVar7 - (longlong)pfVar6;
    lVar9 = 3;
    lVar11 = (longlong)pfVar8 - (longlong)pfVar6;
    do {
      pfVar8 = (float *)(lVar13 + (longlong)pfVar6);
      fVar15 = pfVar8[1];
      fVar16 = pfVar8[2];
      fVar17 = pfVar8[3];
      fVar18 = pfVar6[1];
      fVar1 = pfVar6[2];
      fVar3 = pfVar6[3];
      pfVar7 = (float *)(lVar11 + (longlong)pfVar6);
      *pfVar7 = *pfVar6 - *pfVar8;
      pfVar7[1] = fVar18 - fVar15;
      pfVar7[2] = fVar1 - fVar16;
      pfVar7[3] = fVar3 - fVar17;
      pfVar6 = pfVar6 + 4;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
  }
  else {
    pfVar5 = pfVar7 + 1;
    lVar11 = (longlong)pfVar6 - (longlong)pfVar7;
    lVar13 = (longlong)pfVar8 - (longlong)pfVar7;
    lVar9 = 3;
    do {
      *(float *)(lVar13 + -4 + (longlong)pfVar5) =
           *(float *)(lVar11 + -4 + (longlong)pfVar5) - pfVar5[-1];
      *(float *)(lVar13 + (longlong)pfVar5) = *(float *)(lVar11 + (longlong)pfVar5) - *pfVar5;
      *(float *)(lVar13 + 4 + (longlong)pfVar5) =
           *(float *)(lVar11 + 4 + (longlong)pfVar5) - pfVar5[1];
      *(float *)(lVar13 + 8 + (longlong)pfVar5) =
           *(float *)(lVar11 + 8 + (longlong)pfVar5) - pfVar5[2];
      pfVar5 = pfVar5 + 4;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
  }
  BigPig_276a1c0((longlong *)(p + 0x88));
  pfVar8 = *(float **)(p + 0x88);
  lVar9 = 0;
  do {
    pfVar7 = *(float **)(p + 0x10);
    fVar15 = *pfVar8;
    pfVar6 = pfVar8 + 1;
    pfVar5 = pfVar8 + 2;
    pfVar4 = pfVar8 + 3;
    pfVar8 = pfVar8 + 4;
    *(float *)(lVar9 + *(longlong *)(p + 0x30)) =
         fVar15 * *pfVar7 + *pfVar5 * pfVar7[2] + *pfVar6 * pfVar7[1] + *pfVar4 * pfVar7[3];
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
    lVar11 = (longlong)pfVar6 - (longlong)pfVar7;
    lVar9 = 3;
    lVar13 = (longlong)pfVar8 - (longlong)pfVar7;
    do {
      pfVar8 = (float *)(lVar11 + (longlong)pfVar7);
      fVar15 = pfVar8[1];
      fVar16 = pfVar8[2];
      fVar17 = pfVar8[3];
      fVar18 = pfVar7[1];
      fVar1 = pfVar7[2];
      fVar3 = pfVar7[3];
      pfVar6 = (float *)(lVar13 + (longlong)pfVar7);
      *pfVar6 = *pfVar8 + *pfVar7;
      pfVar6[1] = fVar15 + fVar18;
      pfVar6[2] = fVar16 + fVar1;
      pfVar6[3] = fVar17 + fVar3;
      pfVar7 = pfVar7 + 4;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
  }
  else {
    pfVar5 = pfVar7 + 1;
    lVar9 = (longlong)pfVar6 - (longlong)pfVar7;
    lVar11 = (longlong)pfVar8 - (longlong)pfVar7;
    lVar13 = 3;
    do {
      *(float *)((longlong)pfVar5 + lVar11 + -4) =
           *(float *)((longlong)pfVar5 + lVar9 + -4) + pfVar5[-1];
      *(float *)((longlong)pfVar5 + lVar11) = *(float *)((longlong)pfVar5 + lVar9) + *pfVar5;
      *(float *)(lVar11 + 4 + (longlong)pfVar5) =
           *(float *)(lVar9 + 4 + (longlong)pfVar5) + pfVar5[1];
      *(float *)((longlong)pfVar5 + lVar11 + 8) =
           *(float *)(lVar9 + 8 + (longlong)pfVar5) + pfVar5[2];
      pfVar5 = pfVar5 + 4;
      lVar13 = lVar13 + -1;
    } while (lVar13 != 0);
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
    lVar11 = *(longlong *)(p + 0x40);
    lVar12 = 0;
    lVar14 = 3;
    pfVar8 = (float *)(lVar9 + lVar11);
    fVar15 = *pfVar8;
    fVar16 = pfVar8[1];
    fVar17 = pfVar8[2];
    fVar18 = pfVar8[3];
    lVar13 = lVar9;
    do {
      pfVar8 = (float *)(lVar12 + *(longlong *)(p + 0x90));
      lVar12 = lVar12 + 0x10;
      fVar1 = *(float *)(*(longlong *)(p + 0x88) + lVar13);
      lVar13 = lVar13 + 4;
      fVar15 = fVar15 + *pfVar8 * fVar1;
      fVar16 = fVar16 + pfVar8[1] * fVar1;
      fVar17 = fVar17 + pfVar8[2] * fVar1;
      fVar18 = fVar18 + pfVar8[3] * fVar1;
      pfVar8 = (float *)(lVar9 + lVar11);
      *pfVar8 = fVar15;
      pfVar8[1] = fVar16;
      pfVar8[2] = fVar17;
      pfVar8[3] = fVar18;
      lVar14 = lVar14 + -1;
    } while (lVar14 != 0);
    lVar9 = lVar9 + 0x10;
  } while (lVar9 < 0x30);
  pfVar8 = *(float **)(p + 0x88);
  do {
    pfVar7 = *(float **)(p + 8);
    fVar15 = *pfVar8;
    pfVar6 = pfVar8 + 1;
    pfVar5 = pfVar8 + 2;
    pfVar4 = pfVar8 + 3;
    pfVar8 = pfVar8 + 4;
    *(float *)(lVar10 + *(longlong *)(p + 0x48)) =
         fVar15 * *pfVar7 + *pfVar5 * pfVar7[2] + *pfVar6 * pfVar7[1] + *pfVar4 * pfVar7[3];
    lVar10 = lVar10 + 4;
  } while (lVar10 < 0xc);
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
void BigPig_276a1c0(longlong *matrix)
{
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
  int aiStack_88 [4];
  int aiStack_78 [8];
  ulonglong uStack_58;
  uVar5 = _DAT_183650d40;
  fVar4 = _DAT_183650ce8;
  uStack_58 = _DAT_1853e7ff8 ^ (ulonglong)aiStack_88;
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
}
inline const float _DAT_18365db68=hfFloat(1061997773u);
inline const float _DAT_18365db9c=hfFloat(1070386381u);
inline const float _DAT_183d7b220=hfFloat(1091238247u);
inline const float _DAT_183d7b254=hfFloat(1051816472u);
inline const float _DAT_183fb0034=hfFloat(934841508u);
inline const float _DAT_1840120e8=hfFloat(1018444120u);
inline const float _DAT_184025e38=hfFloat(805384528u);
inline const float _DAT_184025e3c=hfFloat(868867340u);
inline const float _DAT_184025e40=hfFloat(907365630u);
inline const float _DAT_184025e44=hfFloat(924693682u);
inline const float _DAT_184025e48=hfFloat(964542818u);
inline const float _DAT_184025e4c=hfFloat(972931426u);
inline const float _DAT_184025e58=hfFloat(1000249565u);
inline const float _DAT_184025e5c=hfFloat(1001288947u);
inline const float _DAT_184025e60=hfFloat(1008981820u);
inline const float _DAT_184025e68=hfFloat(1017370403u);
inline const float _DAT_184025e6c=hfFloat(1066290049u);
inline const double _DAT_184025e78=[](){const uint64_t w=4745694448869638668ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184025e80=[](){const uint64_t w=4746452064584881123ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184025e88=[](){const uint64_t w=4750568193389071486ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184025e98=[](){const uint64_t w=4776845962012524544ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184025ea8=[](){const uint64_t w=4791810267432851866ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184025eb0=[](){const uint64_t w=4792112109380173824ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184025ec0=[](){const uint64_t w=4801310038349578240ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184025ec8=[](){const uint64_t w=4801542977869578240ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184025ed0=[](){const uint64_t w=4802506464720912384ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184025ed8=[](){const uint64_t w=4802666410765251379ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184025ee0=[](){const uint64_t w=4821463455739060224ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_184025ee8=[](){const uint64_t w=4841829785979912704ull;double v;std::memcpy(&v,&w,8);return v;}();
inline float mt2_logf(float v){return std::log(v);}inline float mt2_sinhf(float v){return std::sinh(v);}inline void MT2FirstReset(longlong p){*hp<float>(p+12)=0.f;}
void MT2_2812e80(longlong p,float *input,float *output,uint frames);
void MT2_2812df0(longlong p);
void MT2_28133c0(longlong p,float value);
void MT2_28133d0(longlong p,float value);
void MT2_28133e0(longlong p,float value);
void MT2_28133f0(longlong p,float value);
void MT2_2813400(longlong p,float value);
void MT2_2813410(longlong p,float value);
void MT2_2813420(longlong p,uint8_t enabled);
float MT2_1ff2a20(float amplitude);
void MT2_1ff6830(float *b,float *a,float gain,float gain_db,float frequency,float bandwidth,
                        float rate);
void MT2_1ff87a0(float *b,float *a,float n0,float n1,float n2,float d0,float d1,float d2,float rate
                 );
void MT2_2812e80(longlong p,float *input,float *output,uint frames)
{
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
  uint uVar12;
  ulonglong uVar13;
  uint uVar14;
  int iVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  uint auStackX_20 [2];
  FUN_181ff5540(ha(p + 0x3c),ha(input),ha(output),frames);
  SD1_2b8b270(ha(p + 0x4c),hp<float>(output),hp<float>(output),frames);
  DS1_1ff3100(ha(p + 0x74),hp<float>(output),hp<float>(output),frames);
  DS1_1ff3100(ha(p + 0x90),hp<float>(output),hp<float>(output),frames);
  pfVar11 = output;
  auStackX_20[0] = frames;
  if (*(char *)(p + 0xc) == '\x01') {
    SD1_28bca70(ha(p + 0x13c),hp<float>(output),hp<float>(*(float **)(p + 0x180)),hp<uint>(auStackX_20));
    pfVar11 = *(float **)(p + 0x180);
  }
  fVar17 = _DAT_183650ce8;
  iVar15 = 0;
  if (0 < (int)auStackX_20[0]) {
    do {
      pfVar3 = *(float **)(p + 0x1d0);
      pfVar4 = *(float **)(p + 0x1e8);
      pfVar5 = *(float **)(p + 0x1c0);
      fVar1 = *pfVar11;
      fVar18 = *pfVar4;
      fVar22 = pfVar4[2];
      pfVar6 = *(float **)(p + 0x250);
      fVar16 = pfVar4[1];
      fVar19 = fVar1 + **(float **)(p + 0x1f0);
      pfVar4 = *(float **)(p + 0x1d8);
      fVar2 = **(float **)(p + 0x200);
      fVar21 = fVar16 * pfVar3[1] + fVar18 * *pfVar3 + fVar22 * pfVar3[2] + fVar19 * *pfVar4 +
               fVar2 * *pfVar5;
      pfVar7 = *(float **)(p + 0x1a8);
      fVar20 = fVar18 * pfVar3[8] + fVar16 * pfVar3[9] + fVar22 * pfVar3[10] + fVar19 * pfVar4[2] +
               fVar2 * pfVar5[2];
      fVar22 = fVar18 * pfVar3[4] + fVar16 * pfVar3[5] + fVar22 * pfVar3[6] + fVar19 * pfVar4[1] +
               fVar2 * pfVar5[1];
      fVar18 = fVar22 * pfVar7[1] + fVar21 * *pfVar7 + fVar20 * pfVar7[2] +
               fVar1 * **(float **)(p + 0x1b0);
      if (*pfVar6 < fVar18) {
        iVar9 = *(int *)(p + 0x230);
        uVar13 = (ulonglong)iVar9;
        if (fVar18 < pfVar6[uVar13 * 3]) {
          uVar12 = 0;
          while (1 < iVar9) {
            uVar14 = (int)((uint)uVar13 + uVar12) >> 1;
            uVar8 = uVar14;
            if (pfVar6[(longlong)(int)uVar14 * 3] <= fVar18) {
              uVar8 = (uint)uVar13;
              uVar12 = uVar14;
            }
            uVar13 = (ulonglong)uVar8;
            iVar9 = uVar8 - uVar12;
          }
          lVar10 = (longlong)(int)uVar12;
          fVar16 = (fVar18 - pfVar6[lVar10 * 3]) / (pfVar6[lVar10 * 3 + 3] - pfVar6[lVar10 * 3]);
          fVar16 = (fVar17 - fVar16) * pfVar6[lVar10 * 3 + 1] + fVar16 * pfVar6[lVar10 * 3 + 4];
        }
        else {
          fVar16 = (fVar18 - pfVar6[uVar13 * 3]) * *(float *)(p + 0x240) + pfVar6[uVar13 * 3 + 1];
        }
      }
      else {
        fVar16 = (fVar18 - *pfVar6) * *(float *)(p + 0x23c) + pfVar6[1];
      }
      **(float **)(p + 0x200) = fVar16;
      iVar15 = iVar15 + 1;
      **(float **)(p + 0x1e8) = **(float **)(p + 0x200) * **(float **)(p + 0x1c0) + fVar21;
      *(float *)(*(longlong *)(p + 0x1e8) + 4) =
           *(float *)(*(longlong *)(p + 0x1c0) + 4) * **(float **)(p + 0x200) + fVar22;
      *(float *)(*(longlong *)(p + 0x1e8) + 8) =
           *(float *)(*(longlong *)(p + 0x1c0) + 8) * **(float **)(p + 0x200) + fVar20;
      **(float **)(p + 0x1f8) = **(float **)(p + 0x200) * **(float **)(p + 0x1e0) + fVar18;
      **(float **)(p + 0x1f0) = fVar1;
      pfVar3 = *(float **)(p + 0x1e8);
      *pfVar11 = pfVar3[1] * *(float *)(p + 0x2c) + *(float *)(p + 0x28) * *pfVar3 +
                 pfVar3[2] * *(float *)(p + 0x30) + **(float **)(p + 0x1f0) * *(float *)(p + 0x34) +
                 **(float **)(p + 0x200) * *(float *)(p + 0x38);
      pfVar11 = pfVar11 + 1;
    } while (iVar15 < (int)auStackX_20[0]);
  }
  if (*(char *)(p + 0xc) == '\x01') {
    SD1_28bcc00(ha(p + 0x15c),hp<float>(*(float **)(p + 0x180)),hp<float>(output),hp<uint>(auStackX_20));
  }
  FUN_181ff5540(ha(p + 0xac),ha(output),ha(output),frames);
  DS1_1ff3100(ha(p + 0xbc),hp<float>(output),hp<float>(output),frames);
  DS1_1ff3100(ha(p + 0xd8),hp<float>(output),hp<float>(output),frames);
  DS1_1ff3100(ha(p + 0xf4),hp<float>(output),hp<float>(output),frames);
  FUN_181ff5540(ha(p + 0x110),ha(output),ha(output),frames);
  DS1_1ff3100(ha(p + 0x120),hp<float>(output),hp<float>(output),frames);
  fVar17 = *(float *)(p + 0x24) * _DAT_184025e6c;
  uVar13 = (ulonglong)(uint)((int)frames >> 2);
  pfVar11 = output;
  if (0 < (int)frames >> 2) {
    do {
      *pfVar11 = fVar17 * *pfVar11;
      pfVar11[1] = fVar17 * pfVar11[1];
      pfVar11[2] = fVar17 * pfVar11[2];
      pfVar11[3] = fVar17 * pfVar11[3];
      uVar13 = uVar13 - 1;
      pfVar11 = pfVar11 + 4;
    } while (uVar13 != 0);
  }
  uVar12 = frames & 3;
  if (uVar12 != 1) {
    if (uVar12 != 2) {
      if (uVar12 != 3) {
        return;
      }
      output[(longlong)(int)frames + -3] = fVar17 * output[(longlong)(int)frames + -3];
    }
    output[(longlong)(int)frames + -2] = fVar17 * output[(longlong)(int)frames + -2];
  }
  output[(longlong)(int)frames + -1] = fVar17 * output[(longlong)(int)frames + -1];
  return;
}
void MT2_2812df0(longlong p)
{
  uint64_t *puVar1;
  MT2FirstReset(p + 0x3c);
  BigPig_2b8acb0(ha(p + 0x4c));
  SatchBQReset(p + 0x74);
  SatchBQReset(p + 0x90);
  puVar1 = *(uint64_t **)(p + 0x1e8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x1f0);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x1f8);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1 = *(uint64_t **)(p + 0x200);
  *puVar1 = 0;
  puVar1[1] = 0;
  SatchBQReset(p + 0xf4);
  MT2FirstReset(p + 0x110);
  *(uint64_t *)(p + 0x134) = 0;
  return;
}
void MT2_28133c0(longlong p,float value)
{
  float fVar1;
  float n2;
  float afStack_28 [2];
  float afStack_20 [4];
  *(float *)(p + 0x10) = value;
  fVar1 = reyfx_powf(*(float *)(p + 0x10),_DAT_183c96d10);
  n2 = fVar1 * _DAT_184025e3c + _DAT_184025e38;
  MT2_1ff87a0(hp<float>(afStack_20),hp<float>(afStack_28),_DAT_183650ce8,
               fVar1 + fVar1 + _DAT_184025e68 + fVar1 * _DAT_184025e44,n2,_DAT_183650ce8,
               fVar1 * _DAT_184025e44 + _DAT_184025e60,n2,*(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0x90),ha((longlong)afStack_20),ha((longlong)afStack_28));
  return;
}
void MT2_28133d0(longlong p,float value)
{
  float fVar1;
  float fVar2;
  float afStack_28 [2];
  float afStack_20 [4];
  *(float *)(p + 0x14) = value;
  fVar1 = reyfx_powf(*(float *)(p + 0x14),_DAT_183c96d10);
  fVar2 = fVar1 * fVar1 * _DAT_1840120e8;
  MT2_1ff87a0(hp<float>(afStack_20),hp<float>(afStack_28),_DAT_183650ce8,
               (_DAT_184025e4c - fVar2) + fVar1 * _DAT_1840120e8 + fVar1 * _DAT_184025e58,
               _DAT_184025e40,_DAT_183650ce8,
               ((_DAT_184025e5c - fVar2) + fVar1 * _DAT_1840120e8) - fVar1 * _DAT_184025e58,
               _DAT_184025e40,*(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0xf4),ha((longlong)afStack_20),ha((longlong)afStack_28));
  return;
}
void MT2_28133e0(longlong p,float value)
{
alignas(32)std::array<unsigned char,152>nativeStack{};

  double dVar1;
  float fVar2;
  float fVar3;
  double dVar4;
  float fVar5;
  double dVar6;
  double dVar7;
  float fVar8;
  float fVar9;
  float fVar10;
auto*afStack_78=reinterpret_cast<float*>(nativeStack.data()+0);
auto*afStack_70=reinterpret_cast<float*>(nativeStack.data()+8);
  *(float *)(p + 0x18) = value;
  fVar2 = *(float *)(p + 0x1c);
  if (_DAT_18365db34 <= fVar2) {
    fVar2 = (fVar2 - _DAT_18365db34) * _DAT_183672aac;
    fVar2 = fVar2 + fVar2 + _DAT_18365db68;
  }
  else {
    fVar2 = fVar2 * _DAT_18365db9c;
  }
  dVar6 = (double)fVar2;
  dVar4 = (double)*(float *)(p + 0x18) * _DAT_184025ec8;
  dVar1 = (double)*(float *)(p + 0x18) * _DAT_184025ec0 * dVar6;
  dVar7 = dVar6 * dVar6 * _DAT_184025e98;
  fVar5 = (float)((dVar6 * dVar6 * _DAT_184025e78 - dVar6 * _DAT_184025e88) + _DAT_184025e80);
  fVar10 = (float)(_DAT_184025ee8 - dVar6 * _DAT_184025ee0) / fVar5;
  fVar9 = (float)(((dVar4 - dVar6 * _DAT_184025eb0) - dVar1) + dVar7 + _DAT_184025ea8) / fVar5;
  fVar5 = (float)(((dVar1 - dVar6 * _DAT_184025ed0) - dVar4) + dVar7 + _DAT_184025ed8) / fVar5;
  fVar2 = MT2_1ff2a20(fVar9 / fVar5);
  fVar5 = fVar10 / (fVar5 * fVar9);
  if (fVar5 < 0.0) {
    fVar5 = reyfx_sqrtf(fVar5);
  }
  else {
    fVar5 = SQRT(fVar5);
  }
  fVar9 = _DAT_183650ce8;
  fVar8 = _DAT_183650ce8 / (fVar5 + fVar5);
  fVar5 = fVar8 * fVar8 + _DAT_183650ce8;
  if (fVar5 < 0.0) {
    fVar5 = reyfx_sqrtf(fVar5);
  }
  else {
    fVar5 = SQRT(fVar5);
  }
  fVar8 = mt2_logf(fVar5 + fVar8);
  fVar5 = _DAT_18365dbe0;
  fVar3 = mt2_logf(_DAT_18365dbe0);
  if (fVar10 < 0.0) {
    fVar10 = reyfx_sqrtf(fVar10);
  }
  else {
    fVar10 = SQRT(fVar10);
  }
  MT2_1ff6830(hp<float>(afStack_70),hp<float>(afStack_78),fVar9,fVar2,fVar10 / _DAT_18365dc4c,
                      fVar8 * (fVar5 / fVar3),*(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0x120),ha((longlong)afStack_70),ha((longlong)afStack_78));
  return;
}
void MT2_28133f0(longlong p,float value)
{
alignas(32)std::array<unsigned char,152>nativeStack{};

  double dVar1;
  float fVar2;
  float fVar3;
  double dVar4;
  float fVar5;
  double dVar6;
  double dVar7;
  float fVar8;
  float fVar9;
  float fVar10;
auto*afStack_78=reinterpret_cast<float*>(nativeStack.data()+0);
auto*afStack_70=reinterpret_cast<float*>(nativeStack.data()+8);
  *(float *)(p + 0x1c) = value;
  fVar2 = *(float *)(p + 0x1c);
  if (_DAT_18365db34 <= fVar2) {
    fVar2 = (fVar2 - _DAT_18365db34) * _DAT_183672aac;
    fVar2 = fVar2 + fVar2 + _DAT_18365db68;
  }
  else {
    fVar2 = fVar2 * _DAT_18365db9c;
  }
  dVar6 = (double)fVar2;
  dVar4 = (double)*(float *)(p + 0x18) * _DAT_184025ec8;
  dVar1 = (double)*(float *)(p + 0x18) * _DAT_184025ec0 * dVar6;
  dVar7 = dVar6 * dVar6 * _DAT_184025e98;
  fVar5 = (float)((dVar6 * dVar6 * _DAT_184025e78 - dVar6 * _DAT_184025e88) + _DAT_184025e80);
  fVar10 = (float)(_DAT_184025ee8 - dVar6 * _DAT_184025ee0) / fVar5;
  fVar9 = (float)(((dVar4 - dVar6 * _DAT_184025eb0) - dVar1) + dVar7 + _DAT_184025ea8) / fVar5;
  fVar5 = (float)(((dVar1 - dVar6 * _DAT_184025ed0) - dVar4) + dVar7 + _DAT_184025ed8) / fVar5;
  fVar2 = MT2_1ff2a20(fVar9 / fVar5);
  fVar5 = fVar10 / (fVar5 * fVar9);
  if (fVar5 < 0.0) {
    fVar5 = reyfx_sqrtf(fVar5);
  }
  else {
    fVar5 = SQRT(fVar5);
  }
  fVar9 = _DAT_183650ce8;
  fVar8 = _DAT_183650ce8 / (fVar5 + fVar5);
  fVar5 = fVar8 * fVar8 + _DAT_183650ce8;
  if (fVar5 < 0.0) {
    fVar5 = reyfx_sqrtf(fVar5);
  }
  else {
    fVar5 = SQRT(fVar5);
  }
  fVar8 = mt2_logf(fVar5 + fVar8);
  fVar5 = _DAT_18365dbe0;
  fVar3 = mt2_logf(_DAT_18365dbe0);
  if (fVar10 < 0.0) {
    fVar10 = reyfx_sqrtf(fVar10);
  }
  else {
    fVar10 = SQRT(fVar10);
  }
  MT2_1ff6830(hp<float>(afStack_70),hp<float>(afStack_78),fVar9,fVar2,fVar10 / _DAT_18365dc4c,
                      fVar8 * (fVar5 / fVar3),*(float *)(p + 4));
  FUN_181ff2d20(ha(p + 0x120),ha((longlong)afStack_70),ha((longlong)afStack_78));
  return;
}
void MT2_2813400(longlong p,float value)
{
  float fVar1;
  float fVar2;
  float afStackX_8 [2];
  float afStackX_10 [6];
  *(float *)(p + 0x20) = value;
  fVar1 = reyfx_powf(*(float *)(p + 0x20),_DAT_183c96d10);
  fVar2 = fVar1 * fVar1 * _DAT_18365dae4;
  Phase90FirstDesign(hp<float>(afStackX_10),hp<float>(afStackX_8),_DAT_183650ce8,
                     (_DAT_183fb0034 - fVar2) + fVar1 * _DAT_18365dae4 + fVar1 * _DAT_183fc6a98,
                     _DAT_183650ce8,
                     ((_DAT_184025e48 - fVar2) + fVar1 * _DAT_18365dae4) - fVar1 * _DAT_183fc6a98,
                     *(float *)(p + 4));
  FUN_181ff51b0(ha(p + 0x110),ha((longlong)afStackX_10),ha((longlong)afStackX_8));
  return;
}
void MT2_2813410(longlong p,float value)
{
  *(float *)(p + 0x24) = value;
  return;
}
void MT2_2813420(longlong p,uint8_t enabled)
{
  longlong lVar1;
  float fVar2;
  longlong *p_00;
  longlong lVar3;
  int iVar4;
  float fVar5;
  *(uint8_t *)(p + 0xc) = enabled;
  if (enabled != '\0') {
    SatchOSReset(p + 0x13c);
    SatchOSReset(p + 0x15c);
  }
  p_00 = (longlong *)(p + 400);
  *(float *)*p_00 = hfFloat(0xc0bfbe2du);
  *(float *)(*p_00 + 4) = hfFloat(0xc0b722b0u);
  *(float *)(*p_00 + 8) = hfFloat(0xbe89b7c8u);
  *(float *)(*p_00 + 0x10) = hfFloat(0xc56e752cu);
  *(float *)(*p_00 + 0x14) = hfFloat(0xc585c657u);
  *(float *)(*p_00 + 0x18) = hfFloat(0x43e8bc16u);
  *(float *)(*p_00 + 0x20) = hfFloat(0xc02c25bbu);
  *(float *)(*p_00 + 0x24) = hfFloat(0x40df6ce1u);
  *(float *)(*p_00 + 0x28) = hfFloat(0xc11abfdfu);
  **(float **)(p + 0x198) = hfFloat(0x40bfbe2du);
  *(float *)(*(longlong *)(p + 0x198) + 4) = hfFloat(0x456e752cu);
  *(float *)(*(longlong *)(p + 0x198) + 8) = hfFloat(0x402c25bbu);
  **(float **)(p + 0x1a0) = hfFloat(0x47a990d6u);
  *(float *)(*(longlong *)(p + 0x1a0) + 4) = hfFloat(0xcb0013efu);
  *(float *)(*(longlong *)(p + 0x1a0) + 8) = hfFloat(0xc5b8ec87u);
  **(float **)(p + 0x1a8) = hfFloat(0xbf5e40d4u);
  *(float *)(*(longlong *)(p + 0x1a8) + 4) = hfFloat(0x3e00ed6au);
  *(float *)(*(longlong *)(p + 0x1a8) + 8) = hfFloat(0x3bc1e824u);
  **(float **)(p + 0x1b0) = hfFloat(0x3f5e40d4u);
  **(float **)(p + 0x1b8) = hfFloat(0xc4eebfa4u);
  *(float *)(p + 0x28) = hfFloat(0xbe89b7c8u);
  *(float *)(p + 0x2c) = hfFloat(0x3f32bd81u);
  *(float *)(p + 0x30) = hfFloat(0x3f779965u);
  fVar5 = *(float *)(p + 4);
  *(float *)(p + 0x34) = hfFloat(0x3e89b7c8u);
  *(float *)(p + 0x38) = hfFloat(0xc413f06cu);
  if (*(char *)(p + 0xc) != '\0') {
    fVar5 = fVar5 * _DAT_18365dc28;
  }
  BigPig_276a4c0(ha((longlong)p_00),fVar5);
  fVar5 = **(float **)(p + 0x1e0);
  iVar4 = 0;
  if (0 < *(int *)(p + 0x22c)) {
    lVar3 = 0;
    do {
      lVar1 = *(longlong *)(p + 0x250);
      iVar4 = iVar4 + 1;
      *(float *)(lVar3 + lVar1) =
           *(float *)(lVar3 + 8 + lVar1) - fVar5 * *(float *)(lVar3 + 4 + lVar1);
      lVar3 = lVar3 + 0xc;
    } while (iVar4 < *(int *)(p + 0x22c));
  }
  fVar2 = _DAT_183650ce8;
  *(float *)(p + 0x23c) = *(float *)(p + 0x244) / (_DAT_183650ce8 - *(float *)(p + 0x244) * fVar5);
  *(float *)(p + 0x240) = *(float *)(p + 0x248) / (fVar2 - *(float *)(p + 0x248) * fVar5);
  return;
}
float MT2_1ff2a20(float amplitude)
{
  float fVar1;
  fVar1 = mt2_logf(amplitude);
  return fVar1 * _DAT_183d7b220;
}
void MT2_1ff6830(float *b,float *a,float gain,float gain_db,float frequency,float bandwidth,
                        float rate)
{
  bool bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  fVar7 = _DAT_18365db34;
  fVar3 = nativeDecibels(gain_db * _DAT_18365db34);
  fVar2 = _DAT_183650ce8;
  fVar6 = (frequency * _DAT_18365dc4c) / rate;
  fVar4 = fVar6;
  if (fVar6 <= _DAT_18365db98) {
LAB_181ff68e0:
    bVar1 = true;
  }
  else if (_DAT_18365dc08 < fVar6) {
    if (_DAT_18365dc2c < fVar6) {
      fVar4 = _DAT_18365dc4c - fVar6;
      goto LAB_181ff68e0;
    }
    bVar1 = false;
    fVar4 = fVar6 - _DAT_18365dc08;
  }
  else {
    bVar1 = false;
    fVar4 = _DAT_18365dc08 - fVar6;
  }
  fVar4 = fVar4 * fVar4;
  fVar7 = ((((_DAT_183d7b240 - fVar4 * _DAT_183d7b238) * fVar4 - _DAT_183d7b248) * fVar4 +
           _DAT_183d7b250) * fVar4 - fVar7) * fVar4 + _DAT_183650ce8;
  if (!bVar1) {
    fVar7 = hfFloat(hfBits(fVar7) ^ _DAT_18365de00);
  }
  if (_DAT_18365db98 < fVar6) {
    if (_DAT_18365dc08 < fVar6) {
      bVar1 = false;
      if (fVar6 <= _DAT_18365dc2c) {
        fVar4 = fVar6 - _DAT_18365dc08;
        goto LAB_181ff6969;
      }
      fVar4 = _DAT_18365dc4c;
    }
    else {
      bVar1 = true;
      fVar4 = _DAT_18365dc08;
    }
    fVar4 = fVar4 - fVar6;
  }
  else {
    bVar1 = true;
    fVar4 = fVar6;
  }
LAB_181ff6969:
  fVar5 = fVar4 * fVar4;
  fVar4 = (((((_DAT_183d7b23c - fVar5 * _DAT_183d7b234) * fVar5 - _DAT_183d7b244) * fVar5 +
            _DAT_183d7b24c) * fVar5 - _DAT_18365db04) * fVar5 + _DAT_183650ce8) * fVar4;
  if (!bVar1) {
    fVar4 = hfFloat(hfBits(fVar4) ^ _DAT_18365de00);
  }
  fVar6 = (float)mt2_sinhf((bandwidth * _DAT_183d7b254 * fVar6) / fVar4);
  fVar7 = fVar7 * _DAT_183672c74;
  fVar5 = fVar6 * fVar4 * fVar3;
  fVar3 = (fVar6 * fVar4) / fVar3;
  fVar4 = fVar2 / (fVar3 + fVar2);
  b[1] = fVar7 * gain * fVar4;
  *b = (fVar5 + fVar2) * gain * fVar4;
  b[2] = (fVar2 - fVar5) * gain * fVar4;
  *a = fVar7 * fVar4;
  a[1] = (fVar2 - fVar3) * fVar4;
  return;
}
void MT2_1ff87a0(float *b,float *a,float n0,float n1,float n2,float d0,float d1,float d2,float rate
                 )
{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  fVar3 = rate + rate;
  fVar4 = fVar3 * fVar3 * d2;
  fVar2 = fVar3 * fVar3 * n2;
  fVar1 = _DAT_183650ce8 / (fVar3 * d1 + d0 + fVar4);
  b[1] = ((n0 - fVar2) + (n0 - fVar2)) * fVar1;
  *b = (fVar3 * n1 + n0 + fVar2) * fVar1;
  b[2] = ((n0 - fVar3 * n1) + fVar2) * fVar1;
  a[1] = ((d0 - fVar3 * d1) + fVar4) * fVar1;
  *a = ((d0 - fVar4) + (d0 - fVar4)) * fVar1;
  return;
}}
