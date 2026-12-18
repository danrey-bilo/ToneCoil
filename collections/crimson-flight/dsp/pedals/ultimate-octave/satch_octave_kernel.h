#include <cmath>
inline double at5_pow(double a,double b){return std::pow(a,b);}
#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#include <stdexcept>
#include <type_traits>
namespace reyfx::satch_octave_native {inline uint32_t hfBits(float x){uint32_t w;std::memcpy(&w,&x,4);return w;}inline float hfFloat(uint32_t w){float x;std::memcpy(&x,&w,4);return x;}inline int32_t& hi(float*p,unsigned i){return reinterpret_cast<int32_t*>(p)[i];}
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
    lVar5 = ((lVar8 - 4U) >> 2) + 1;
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
    lVar9 = ((lVar13 - 4U) >> 2) + 1;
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
  lVar42 = ((8U - lVar46) >> 2) + 1;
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
  lVar42 = ((8U - lVar46) >> 2) + 1;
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
  lVar44 = ((8U - lVar46) >> 2) + 1;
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
  lVar37 = ((0x20U - lVar33) >> 2) + 1;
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
  lVar36 = ((0x20U - lVar33) >> 2) + 1;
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
  lVar47 = ((8U - lVar51) >> 2) + 1;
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
  lVar47 = ((8U - lVar51) >> 2) + 1;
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
  lVar47 = ((8U - lVar51) >> 2) + 1;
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
  lVar49 = ((8U - lVar51) >> 2) + 1;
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

inline double Black76Exp(double x){return std::exp(x);}
inline const double _DAT_1839a9b40=[](){const uint64_t w=4472406533629990549ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const float _DAT_1839a9f20=hfFloat(1065353216u);
inline const double _DAT_18401cdf0=[](){const uint64_t w=4395441706139871893ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce00=[](){const uint64_t w=4497191267678620458ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce08=[](){const uint64_t w=4531766349064017760ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce10=[](){const uint64_t w=4532673915524683600ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce18=[](){const uint64_t w=4533389393650765398ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce20=[](){const uint64_t w=4535909783784476735ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce28=[](){const uint64_t w=4541273739453325989ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce30=[](){const uint64_t w=4542503522391573293ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce40=[](){const uint64_t w=4571722876773953071ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce48=[](){const uint64_t w=4571741545693599431ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce50=[](){const uint64_t w=4572436860427488899ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce58=[](){const uint64_t w=4572898710134489542ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce60=[](){const uint64_t w=4583371797704961043ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce68=[](){const uint64_t w=4589120497801830534ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce70=[](){const uint64_t w=4590589689777448419ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce78=[](){const uint64_t w=4591136763918879812ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce80=[](){const uint64_t w=4591167724208006951ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce88=[](){const uint64_t w=4591215111030249286ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce90=[](){const uint64_t w=4591437834502730154ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ce98=[](){const uint64_t w=4591522660095711653ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cea0=[](){const uint64_t w=4592047993487798799ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cea8=[](){const uint64_t w=4593541090760109409ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ceb0=[](){const uint64_t w=4593968019893381676ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ceb8=[](){const uint64_t w=4594647018590204509ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cec0=[](){const uint64_t w=4597170764381534317ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cec8=[](){const uint64_t w=4597386517740039051ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ced0=[](){const uint64_t w=4597818330717736100ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401ced8=[](){const uint64_t w=4598372928523858881ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cee0=[](){const uint64_t w=4598597806637127547ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cee8=[](){const uint64_t w=4598611263166221929ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cef0=[](){const uint64_t w=4598631361771974192ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cef8=[](){const uint64_t w=4598633772650211878ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf00=[](){const uint64_t w=4598633773251692624ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf08=[](){const uint64_t w=4598663901046660909ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf10=[](){const uint64_t w=4598700354137308199ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf18=[](){const uint64_t w=4598769516975565910ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf20=[](){const uint64_t w=4599010302300889120ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf28=[](){const uint64_t w=4599075336032770887ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf30=[](){const uint64_t w=4599115028758138882ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf38=[](){const uint64_t w=4599308870671905790ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf40=[](){const uint64_t w=4599407928521386567ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf48=[](){const uint64_t w=4599454514771836365ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf50=[](){const uint64_t w=4600486268818943421ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf58=[](){const uint64_t w=4600694870566221616ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf60=[](){const uint64_t w=4601422682973917289ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf68=[](){const uint64_t w=4602258255208677265ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf70=[](){const uint64_t w=4602721901046544840ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf78=[](){const uint64_t w=4602902552634979415ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf80=[](){const uint64_t w=4602989529256945685ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf88=[](){const uint64_t w=4603306887272011724ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf90=[](){const uint64_t w=4603445779904053263ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cf98=[](){const uint64_t w=4603456053796498202ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cfa0=[](){const uint64_t w=4603482085737143096ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cfa8=[](){const uint64_t w=4603693246215545299ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cfb0=[](){const uint64_t w=4603723138355866716ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cfb8=[](){const uint64_t w=4603812470299276286ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cfc0=[](){const uint64_t w=4604214871247610720ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cfc8=[](){const uint64_t w=4604535037740137667ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cfd0=[](){const uint64_t w=4604643502561527522ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cfd8=[](){const uint64_t w=4604660295683224123ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cfe0=[](){const uint64_t w=4604726042370906290ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cfe8=[](){const uint64_t w=4604788574456212305ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cff0=[](){const uint64_t w=4604841501777433485ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401cff8=[](){const uint64_t w=4604924717778909191ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d000=[](){const uint64_t w=4604994213652152445ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d008=[](){const uint64_t w=4605171259993478646ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d010=[](){const uint64_t w=4605188619456750187ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d018=[](){const uint64_t w=4605203729939304950ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d020=[](){const uint64_t w=4605218320952072217ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d028=[](){const uint64_t w=4605507793623180224ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d030=[](){const uint64_t w=4605708716220234818ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d038=[](){const uint64_t w=4605708842207321408ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d040=[](){const uint64_t w=4605892178056974732ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d048=[](){const uint64_t w=4606244919633407762ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d050=[](){const uint64_t w=4606328008899457397ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d058=[](){const uint64_t w=4606335742070071755ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d060=[](){const uint64_t w=4606403559134382080ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d068=[](){const uint64_t w=4606492798726649627ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d070=[](){const uint64_t w=4606539685505147002ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d078=[](){const uint64_t w=4606560440479434457ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d080=[](){const uint64_t w=4606595951587241475ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d088=[](){const uint64_t w=4606655358400040604ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d090=[](){const uint64_t w=4606806939003581152ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d098=[](){const uint64_t w=4606881528485150405ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0a0=[](){const uint64_t w=4606898480879711890ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0a8=[](){const uint64_t w=4606942045112818209ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0b0=[](){const uint64_t w=4607097435443143121ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0b8=[](){const uint64_t w=4607112198768861441ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0c0=[](){const uint64_t w=4607189071088979551ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0c8=[](){const uint64_t w=4608226737983237212ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0d0=[](){const uint64_t w=4609221169197197352ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0d8=[](){const uint64_t w=4610212441834691904ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0e0=[](){const uint64_t w=4610748519260778258ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0e8=[](){const uint64_t w=4611698420379046704ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0f0=[](){const uint64_t w=4611719166367100902ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d0f8=[](){const uint64_t w=4611890584445186540ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d100=[](){const uint64_t w=4612151336629284284ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d110=[](){const uint64_t w=4615700729926314284ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d118=[](){const uint64_t w=4615938748702905686ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d120=[](){const uint64_t w=4615961482110412028ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d128=[](){const uint64_t w=4630122629401935872ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d130=[](){const uint64_t w=4630644251499769774ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d138=[](){const uint64_t w=4641367637011679822ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d140=[](){const uint64_t w=4646533689404990421ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d148=[](){const uint64_t w=4650290929188576519ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d150=[](){const uint64_t w=4650632083208340230ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d158=[](){const uint64_t w=4653211190434494329ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d160=[](){const uint64_t w=4662272163018070921ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d168=[](){const uint64_t w=4663494376530426727ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d170=[](){const uint64_t w=4667997976157797223ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d178=[](){const uint64_t w=4668738777192261818ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d180=[](){const uint64_t w=4668749772308539578ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d188=[](){const uint64_t w=4671168409013554809ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d190=[](){const uint64_t w=4671999429905467361ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d198=[](){const uint64_t w=4673281062045572449ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1a0=[](){const uint64_t w=4675374946915634043ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1a8=[](){const uint64_t w=4675375084319681040ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1b0=[](){const uint64_t w=4675497886100264899ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1b8=[](){const uint64_t w=4675591128591990131ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1c0=[](){const uint64_t w=4675991912609347892ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1c8=[](){const uint64_t w=4677170498979426923ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1d0=[](){const uint64_t w=4678698265869871680ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1d8=[](){const uint64_t w=4678834575597974661ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1e0=[](){const uint64_t w=4682982750418894848ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1e8=[](){const uint64_t w=4710400239209166895ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1f0=[](){const uint64_t w=4715658471621413340ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d1f8=[](){const uint64_t w=4834202854350425435ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d210=[](){const uint64_t w=13819138962697432678ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d218=[](){const uint64_t w=13821548983659076516ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d220=[](){const uint64_t w=13821992835936772812ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d228=[](){const uint64_t w=13829691602972869772ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d230=[](){const uint64_t w=13904322093385676544ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d240=[](){const uint64_t w=4472406533629990549ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _DAT_18401d250=[](){const uint64_t w=4621256167635550208ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const uint32_t _UNK_183658d44=2147483648u;
inline const float _UNK_1839a9f24=hfFloat(1065353216u);
inline const float _UNK_1839a9f28=hfFloat(1065353216u);
inline const float _UNK_1839a9f2c=hfFloat(1065353216u);
inline const double _UNK_18401d248=[](){const uint64_t w=4472406533629990549ull;double v;std::memcpy(&v,&w,8);return v;}();
inline const double _UNK_18401d258=[](){const uint64_t w=4511722097721031790ull;double v;std::memcpy(&v,&w,8);return v;}();
void SatchOctave_27eb550(longlong p,float *input,float *output,uint frames);
void SatchOctave_27eb510(longlong p);
void SatchOctave_27ec610(longlong p,uint8_t value);
void SatchOctave_27ec620(longlong p,float value);
void SatchOctave_27ec630(longlong p,float value);
void SatchOctave_27ec640(longlong p,float value);
void SatchOctave_27ec670(longlong p,uint8_t value);
void SatchOctave_27ec680(longlong p,uint8_t enabled);
void SatchOctave_27ec6b0(longlong p);
void SatchOctave_27ed0b0(longlong p);
void SatchOctave_27ee1e0(longlong p);
void SatchOctave_27efc20(longlong p,uint rate);
void SatchOctave_27f4080(longlong p);
void SatchOctave_27f0610(longlong p,uint rate);
void SatchOctave_27f0fa0(longlong p,uint rate);
void SatchOctave_27f3ee0(longlong p,double *input);
void SatchOctave_27f3fb0(longlong p,double *input);
void SatchOctave_27ee330(longlong p);
bool SatchOctave_27ee850(double *values,longlong context,double bound0,double bound1,double bound2,
                       double bound3,double bound4,double bound5,double bound6,double bound7,
                       double bound8,double bound9,double bound10,double bound11,int maximum);
bool SatchOctave_27eef30(double *values,longlong context,double bound0,double bound1,double bound2,
                        double bound3,double bound4,double bound5,double bound6,double bound7,
                        double bound8,double bound9,double bound10,double bound11,int maximum);
void SatchOctave_2784200(longlong *matrix);
void SatchOctave_27f12a0
               (longlong context,double *values,double *residual,uint8_t derivatives,double *jacobian);
void SatchOctave_27f2170
               (longlong context,double *values,double *residual,uint8_t derivatives,double *jacobian);
void Black76Inverse2(longlong p);
void SatchOctave_27eb550(longlong p,float *input,float *output,uint frames)
{
alignas(32)std::array<unsigned char,488>nativeStack{};

alignas(16)uint8_t auVar100[16]{};
alignas(16)uint8_t auVar101[16]{};
alignas(16)uint8_t auVar71[16]{};
alignas(16)uint8_t auVar72[16]{};
alignas(16)uint8_t auVar73[16]{};
alignas(16)uint8_t auVar74[16]{};
alignas(16)uint8_t auVar75[16]{};
alignas(16)uint8_t auVar76[16]{};
alignas(16)uint8_t auVar77[16]{};
alignas(16)uint8_t auVar78[16]{};
alignas(16)uint8_t auVar79[16]{};
alignas(16)uint8_t auVar80[16]{};
alignas(16)uint8_t auVar81[16]{};
alignas(16)uint8_t auVar82[16]{};
alignas(16)uint8_t auVar83[16]{};
alignas(16)uint8_t auVar84[16]{};
alignas(16)uint8_t auVar85[16]{};
alignas(16)uint8_t auVar86[16]{};
alignas(16)uint8_t auVar87[16]{};
alignas(16)uint8_t auVar88[16]{};
alignas(16)uint8_t auVar89[16]{};
alignas(16)uint8_t auVar90[16]{};
alignas(16)uint8_t auVar91[16]{};
alignas(16)uint8_t auVar92[16]{};
alignas(16)uint8_t auVar93[16]{};
alignas(16)uint8_t auVar94[16]{};
alignas(16)uint8_t auVar95[16]{};
alignas(16)uint8_t auVar96[16]{};
alignas(16)uint8_t auVar97[16]{};
alignas(16)uint8_t auVar98[16]{};
alignas(16)uint8_t auVar99[16]{};

  double dVar1;
  double *pdVar2;
  double *pdVar3;
  double *pdVar4;
  double *pdVar5;
  double *pdVar6;
  double *pdVar7;
  uint8_t (*pauVar8) [16];
  double dVar11;
  double dVar13;
  double dVar15;
  double dVar18;
  double dVar20;
  double dVar22;
  double dVar23;
  double dVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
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
  double dVar43;
  double dVar44;
  double dVar45;
  double dVar46;
  double dVar47;
  double dVar48;
  double dVar49;
  double dVar50;
  double dVar51;
  double dVar52;
  double dVar53;
  double dVar54;
  double dVar55;
  float fVar56;
  float fVar57;
  float fVar58;
  float fVar59;
  double dVar60;
  double dVar61;
  double uVar62;
  double uVar63;
  float *pfVar64;
  uint uVar65;
  float *pfVar66;
  int iVar67;
  ulonglong uVar68;
  int iVar69;
  double dVar70;
  double dVar102;
  double dVar103;
  uint uVar104;
  uint uVar105;
  double dVar106;
  double dVar107;
  double dVar108;
  uint uVar109;
  uint uVar110;
auto*auStack_1c8=reinterpret_cast<uint8_t*>(nativeStack.data()+0);
auto*auStack_1a0=reinterpret_cast<uint*>(nativeStack.data()+40);
auto*auStack_180=reinterpret_cast<uint8_t*>(nativeStack.data()+72);
auto*auStack_160=reinterpret_cast<uint8_t*>(nativeStack.data()+104);
auto&dStack_140=*reinterpret_cast<double*>(nativeStack.data()+136);
auto&dStack_138=*reinterpret_cast<double*>(nativeStack.data()+144);
auto&dStack_130=*reinterpret_cast<double*>(nativeStack.data()+152);
auto&dStack_120=*reinterpret_cast<double*>(nativeStack.data()+168);
auto&dStack_118=*reinterpret_cast<double*>(nativeStack.data()+176);
auto&dStack_110=*reinterpret_cast<double*>(nativeStack.data()+184);
  fVar59 = _UNK_1839a9f2c;
  fVar58 = _UNK_1839a9f28;
  fVar57 = _UNK_1839a9f24;
  fVar56 = _DAT_1839a9f20;
  uVar68 = (ulonglong)(uint)((int)frames >> 2);
  pfVar64 = input;
  pfVar66 = output;
  if (0 < (int)frames >> 2) {
    do {
      fVar25 = *pfVar64;
      fVar26 = pfVar64[1];
      fVar27 = pfVar64[2];
      fVar28 = pfVar64[3];
      pfVar64 = pfVar64 + 4;
      *pfVar66 = fVar25 * fVar56;
      pfVar66[1] = fVar26 * fVar57;
      pfVar66[2] = fVar27 * fVar58;
      pfVar66[3] = fVar28 * fVar59;
      uVar68 = uVar68 - 1;
      pfVar66 = pfVar66 + 4;
    } while (uVar68 != 0);
  }
  uVar65 = frames & 3;
  if (uVar65 != 1) {
    if (uVar65 != 2) {
      if (uVar65 != 3) goto LAB_1827eb634;
      output[(longlong)(int)frames + -3] = input[(longlong)(int)frames + -3];
    }
    output[(longlong)(int)frames + -2] = input[(longlong)(int)frames + -2];
  }
  output[(longlong)(int)frames + -1] = input[(longlong)(int)frames + -1];
LAB_1827eb634:
  pfVar64 = output;
  auStack_1a0[0] = frames;
  if (*(char *)(p + 0xc) != '\0') {
    SD1_28bca70(ha(p + 0x20),hp<float>(output),hp<float>(*(float **)(p + 0x60)),hp<uint>(auStack_1a0));
    pfVar64 = *(float **)(p + 0x60);
  }
  iVar69 = 0;
  if (0 < (int)auStack_1a0[0]) {
    (*reinterpret_cast<double*>(auStack_180)) = _DAT_18365dbf8;
    (*reinterpret_cast<double*>(auStack_160)) = _DAT_18365dbf8;
    do {
      pdVar2 = *(double **)(p + 0xa0);
      pdVar3 = *(double **)(p + 200);
      pdVar4 = *(double **)(p + 0xe0);
      uVar62 = (*reinterpret_cast<double*>(auStack_180));
      dVar103 = *pdVar3;
      dVar107 = pdVar3[1];
      dVar1 = pdVar3[2];
      dVar11 = pdVar3[3];
      dVar22 = pdVar3[4];
      dVar23 = pdVar3[5];
      dVar24 = pdVar3[6];
      dVar29 = pdVar3[7];
      dVar30 = *pdVar4;
      dVar31 = pdVar4[1];
      dVar32 = pdVar4[2];
      dVar33 = pdVar4[3];
      dVar34 = pdVar4[4];
      dVar35 = pdVar4[5];
      pdVar4 = *(double **)(p + 0xb8);
      dVar70 = (double)*pfVar64;
      (*reinterpret_cast<uint32_t*>(auStack_180+8)) = SUB84(dVar70,0);
      (*reinterpret_cast<uint32_t*>(auStack_180+12)) = (int)(hfBits64(dVar70) >> 0x20);
      dVar108 = (double)(*reinterpret_cast<double*>(auStack_180)) + **(double **)(p + 0xd0);
      dVar70 = dVar70 + (*(double **)(p + 0xd0))[1];
      pdVar5 = *(double **)(p + 0xb0);
      dVar20 = (dVar11 * pdVar5[3] + dVar107 * pdVar5[1] + dVar23 * pdVar5[5] + dVar29 * pdVar5[7] + dVar70 * pdVar4[1] + dVar31 * pdVar2[1] + dVar33 * pdVar2[3] + dVar35 * pdVar2[5]) + (dVar1 * pdVar5[2] + dVar103 * *pdVar5 + dVar22 * pdVar5[4] + dVar24 * pdVar5[6] + dVar108 * *pdVar4 + dVar30 * *pdVar2 + dVar32 * pdVar2[2] + dVar34 * pdVar2[4]);
      dVar18 = (dVar11 * pdVar5[0xb] + dVar107 * pdVar5[9] + dVar23 * pdVar5[0xd] + dVar29 * pdVar5[0xf] + dVar70 * pdVar4[3] + dVar31 * pdVar2[7] + dVar33 * pdVar2[9] + dVar35 * pdVar2[0xb]) + (dVar1 * pdVar5[10] + dVar103 * pdVar5[8] + dVar22 * pdVar5[0xc] + dVar24 * pdVar5[0xe] + dVar108 * pdVar4[2] + dVar30 * pdVar2[6] + dVar32 * pdVar2[8] + dVar34 * pdVar2[10]);
      uVar104 = SUB84(dVar18,0);
      uVar105 = (uint)(hfBits64(dVar18) >> 0x20);
      dVar15 = (dVar11 * pdVar5[0x13] + dVar107 * pdVar5[0x11] + dVar23 * pdVar5[0x15] + dVar29 * pdVar5[0x17] + dVar70 * pdVar4[5] + dVar31 * pdVar2[0xd] + dVar33 * pdVar2[0xf] + dVar35 * pdVar2[0x11]) + (dVar1 * pdVar5[0x12] + dVar103 * pdVar5[0x10] + dVar22 * pdVar5[0x14] + dVar24 * pdVar5[0x16] + dVar108 * pdVar4[4] + dVar30 * pdVar2[0xc] + dVar32 * pdVar2[0xe] + dVar34 * pdVar2[0x10]);
      dVar13 = (dVar11 * pdVar5[0x1b] + dVar107 * pdVar5[0x19] + dVar23 * pdVar5[0x1d] + dVar29 * pdVar5[0x1f] + dVar70 * pdVar4[7] + dVar31 * pdVar2[0x13] + dVar33 * pdVar2[0x15] + dVar35 * pdVar2[0x17]) + (dVar1 * pdVar5[0x1a] + dVar103 * pdVar5[0x18] + dVar22 * pdVar5[0x1c] + dVar24 * pdVar5[0x1e] + dVar108 * pdVar4[6] + dVar30 * pdVar2[0x12] + dVar32 * pdVar2[0x14] + dVar34 * pdVar2[0x16]);
      dVar106 = (dVar11 * pdVar5[0x23] + dVar107 * pdVar5[0x21] + dVar23 * pdVar5[0x25] + dVar29 * pdVar5[0x27] + dVar70 * pdVar4[9] + dVar31 * pdVar2[0x19] + dVar33 * pdVar2[0x1b] + dVar35 * pdVar2[0x1d]) + (dVar1 * pdVar5[0x22] + dVar103 * pdVar5[0x20] + dVar22 * pdVar5[0x24] + dVar24 * pdVar5[0x26] + dVar108 * pdVar4[8] + dVar30 * pdVar2[0x18] + dVar32 * pdVar2[0x1a] + dVar34 * pdVar2[0x1c]);
      pdVar6 = *(double **)(p + 0x88);
      pdVar7 = *(double **)(p + 0x90);
      (*reinterpret_cast<uint32_t*>(auVar71+8)) = uVar104;
      (*reinterpret_cast<double*>(auVar71)) = dVar20;
      (*reinterpret_cast<uint32_t*>(auVar71+12)) = uVar105;
      dVar11 = (dVar11 * pdVar5[0x2b] + dVar107 * pdVar5[0x29] + dVar23 * pdVar5[0x2d] + dVar29 * pdVar5[0x2f] + dVar70 * pdVar4[0xb] + dVar31 * pdVar2[0x1f] + dVar33 * pdVar2[0x21] + dVar35 * pdVar2[0x23]) + (dVar1 * pdVar5[0x2a] + dVar103 * pdVar5[0x28] + dVar22 * pdVar5[0x2c] + dVar24 * pdVar5[0x2e] + dVar108 * pdVar4[10] + dVar30 * pdVar2[0x1e] + dVar32 * pdVar2[0x20] + dVar34 * pdVar2[0x22]);
      uVar63 = (*reinterpret_cast<double*>(auStack_180+8));
      (*reinterpret_cast<uint32_t*>(auVar72+8)) = SUB84(dVar11,0);
      (*reinterpret_cast<double*>(auVar72)) = dVar106;
      (*reinterpret_cast<uint32_t*>(auVar72+12)) = (int)(hfBits64(dVar11) >> 0x20);
      dVar22 = (pdVar3[3] * pdVar5[0x33] + dVar107 * pdVar5[0x31] + dVar23 * pdVar5[0x35] + dVar29 * pdVar5[0x37] + dVar70 * pdVar4[0xd] + dVar31 * pdVar2[0x25] + dVar33 * pdVar2[0x27] + dVar35 * pdVar2[0x29]) + (pdVar3[2] * pdVar5[0x32] + dVar103 * pdVar5[0x30] + dVar22 * pdVar5[0x34] + dVar24 * pdVar5[0x36] + dVar108 * pdVar4[0xc] + dVar30 * pdVar2[0x24] + dVar32 * pdVar2[0x26] + dVar34 * pdVar2[0x28]);
      dStack_140 = dVar15 * pdVar6[2] + dVar20 * *pdVar6 + dVar106 * pdVar6[4] + dVar22 * pdVar6[6]
                   + (double)(*reinterpret_cast<double*>(auStack_180)) * *pdVar7;
      dVar108 = dVar13 * pdVar6[3] + (*reinterpret_cast<double*>(auVar71+8)) * pdVar6[1] + (*reinterpret_cast<double*>(auVar72+8)) * pdVar6[5] +
                pdVar6[7] * 0.0 + (double)(*reinterpret_cast<double*>(auStack_180+8)) * pdVar7[1];
      (*reinterpret_cast<uint32_t*>(auVar73+8)) = SUB84(dVar108,0);
      (*reinterpret_cast<double*>(auVar73)) = dStack_140;
      (*reinterpret_cast<uint32_t*>(auVar73+12)) = (int)(hfBits64(dVar108) >> 0x20);
      dStack_140 = (*reinterpret_cast<double*>(auVar73+8)) + dStack_140;
      (*reinterpret_cast<uint32_t*>(auVar74+8)) = uVar104;
      (*reinterpret_cast<double*>(auVar74)) = dVar20;
      (*reinterpret_cast<uint32_t*>(auVar74+12)) = uVar105;
      dStack_138 = dVar15 * pdVar6[10] + dVar20 * pdVar6[8] + dVar106 * pdVar6[0xc] +
                   dVar22 * pdVar6[0xe] + (double)(*reinterpret_cast<double*>(auStack_180)) * pdVar7[2];
      dVar108 = dVar13 * pdVar6[0xb] + (*reinterpret_cast<double*>(auVar74+8)) * pdVar6[9] + dVar11 * pdVar6[0xd] +
                pdVar6[0xf] * 0.0 + (double)(*reinterpret_cast<double*>(auStack_180+8)) * pdVar7[3];
      (*reinterpret_cast<uint32_t*>(auVar75+8)) = SUB84(dVar108,0);
      (*reinterpret_cast<double*>(auVar75)) = dStack_138;
      (*reinterpret_cast<uint32_t*>(auVar75+12)) = (int)(hfBits64(dVar108) >> 0x20);
      dStack_138 = (*reinterpret_cast<double*>(auVar75+8)) + dStack_138;
      (*reinterpret_cast<uint32_t*>(auVar76+8)) = uVar104;
      (*reinterpret_cast<double*>(auVar76)) = dVar20;
      (*reinterpret_cast<uint32_t*>(auVar76+12)) = uVar105;
      dStack_130 = dVar15 * pdVar6[0x12] + dVar20 * pdVar6[0x10] + dVar106 * pdVar6[0x14] +
                   dVar22 * pdVar6[0x16] + (double)(*reinterpret_cast<double*>(auStack_180)) * pdVar7[4];
      dVar108 = dVar13 * pdVar6[0x13] + (*reinterpret_cast<double*>(auVar76+8)) * pdVar6[0x11] + dVar11 * pdVar6[0x15] +
                pdVar6[0x17] * 0.0 + (double)(*reinterpret_cast<double*>(auStack_180+8)) * pdVar7[5];
      (*reinterpret_cast<uint32_t*>(auVar77+8)) = SUB84(dVar108,0);
      (*reinterpret_cast<double*>(auVar77)) = dStack_130;
      (*reinterpret_cast<uint32_t*>(auVar77+12)) = (int)(hfBits64(dVar108) >> 0x20);
      dStack_130 = (*reinterpret_cast<double*>(auVar77+8)) + dStack_130;
      SatchOctave_27f3ee0(ha(p + 0x120),hp<double>(&dStack_140));
      pdVar2 = *(double **)(p + 0xe0);
      pauVar8 = *(uint8_t (**) [16])(p + 200);
      dVar108 = *pdVar2;
      uVar104 = SUB84(dVar108,0);
      uVar105 = (uint)(hfBits64(dVar108) >> 0x20);
      dVar70 = pdVar2[1];
      dVar103 = pdVar2[2];
      dVar107 = pdVar2[3];
      uVar109 = SUB84(dVar107,0);
      uVar110 = (uint)(hfBits64(dVar107) >> 0x20);
      dVar1 = pdVar2[4];
      pdVar2 = *(double **)(p + 0xa8);
      (*reinterpret_cast<uint32_t*>(auVar78+8)) = uVar104;
      (*reinterpret_cast<double*>(auVar78)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar78+12)) = uVar105;
      (*reinterpret_cast<uint32_t*>(auVar79+8)) = uVar109;
      (*reinterpret_cast<double*>(auVar79)) = dVar107;
      (*reinterpret_cast<uint32_t*>(auVar79+12)) = uVar110;
      (*reinterpret_cast<uint32_t*>(auVar80+8)) = uVar104;
      (*reinterpret_cast<double*>(auVar80)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar80+12)) = uVar105;
      dVar20 = dVar70 * pdVar2[8] + dVar108 * *pdVar2 + dVar103 * pdVar2[0x10] +
               dVar107 * pdVar2[0x18] + dVar1 * pdVar2[0x20] + dVar20;
      dVar18 = dVar70 * pdVar2[9] + (*reinterpret_cast<double*>(auVar78+8)) * pdVar2[1] + dVar103 * pdVar2[0x11] +
               (*reinterpret_cast<double*>(auVar79+8)) * pdVar2[0x19] + dVar1 * pdVar2[0x21] + dVar18;
      {const double packHi=dVar18,packLo=dVar20;auto*packDst=reinterpret_cast<double*>(&(*pauVar8));packDst[0]=packLo;packDst[1]=packHi;}
      (*reinterpret_cast<uint32_t*>(auVar81+8)) = uVar109;
      (*reinterpret_cast<double*>(auVar81)) = dVar107;
      (*reinterpret_cast<uint32_t*>(auVar81+12)) = uVar110;
      (*reinterpret_cast<uint32_t*>(auVar82+8)) = uVar104;
      (*reinterpret_cast<double*>(auVar82)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar82+12)) = uVar105;
      dVar15 = dVar70 * pdVar2[10] + dVar108 * pdVar2[2] + dVar103 * pdVar2[0x12] +
               dVar107 * pdVar2[0x1a] + dVar1 * pdVar2[0x22] + dVar15;
      dVar13 = dVar70 * pdVar2[0xb] + (*reinterpret_cast<double*>(auVar80+8)) * pdVar2[3] + dVar103 * pdVar2[0x13] +
               (*reinterpret_cast<double*>(auVar81+8)) * pdVar2[0x1b] + dVar1 * pdVar2[0x23] + dVar13;
      {const double packHi=dVar13,packLo=dVar15;auto*packDst=reinterpret_cast<double*>(&(pauVar8[1]));packDst[0]=packLo;packDst[1]=packHi;}
      (*reinterpret_cast<uint32_t*>(auVar83+8)) = uVar109;
      (*reinterpret_cast<double*>(auVar83)) = dVar107;
      (*reinterpret_cast<uint32_t*>(auVar83+12)) = uVar110;
      dVar106 = dVar70 * pdVar2[0xc] + dVar108 * pdVar2[4] + dVar103 * pdVar2[0x14] +
                dVar107 * pdVar2[0x1c] + dVar1 * pdVar2[0x24] + dVar106;
      dVar11 = dVar70 * pdVar2[0xd] + (*reinterpret_cast<double*>(auVar82+8)) * pdVar2[5] + dVar103 * pdVar2[0x15] +
               (*reinterpret_cast<double*>(auVar83+8)) * pdVar2[0x1d] + dVar1 * pdVar2[0x25] + dVar11;
      {const double packHi=dVar11,packLo=dVar106;auto*packDst=reinterpret_cast<double*>(&(pauVar8[2]));packDst[0]=packLo;packDst[1]=packHi;}
      dVar24 = _UNK_18401d258;
      dVar23 = _DAT_18401d250;
      dVar22 = dVar70 * pdVar2[0xe] + dVar108 * pdVar2[6] + dVar103 * pdVar2[0x16] +
               dVar107 * pdVar2[0x1e] + dVar1 * pdVar2[0x26] + dVar22;
      dVar108 = dVar70 * pdVar2[0xf] + dVar108 * pdVar2[7] + dVar103 * pdVar2[0x17] +
                dVar107 * pdVar2[0x1f] + dVar1 * pdVar2[0x27] + 0.0;
      {const double packHi=dVar108,packLo=dVar22;auto*packDst=reinterpret_cast<double*>(&(pauVar8[3]));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar2 = *(double **)(p + 0xe8);
      pdVar3 = *(double **)(p + 0xe0);
      pdVar4 = *(double **)(p + 0xf8);
      dVar70 = pdVar2[4];
      dVar103 = pdVar2[5];
      dVar107 = pdVar2[2];
      dVar1 = pdVar2[3];
      dVar29 = *pdVar2;
      dVar30 = pdVar2[1];
      dVar31 = pdVar2[6];
      dVar32 = pdVar2[7];
      dVar33 = **(double **)(p + 0xf0);
      dVar34 = (*(double **)(p + 0xf0))[1];
      pdVar2 = *(double **)(p + 0xd0);
      dVar35 = *pdVar3;
      dVar36 = pdVar3[1];
      dVar37 = *pdVar4;
      dVar38 = pdVar4[1];
      dVar39 = pdVar3[2];
      dVar40 = pdVar3[3];
      dVar41 = pdVar4[2];
      dVar42 = pdVar4[3];
      dVar102 = pdVar3[4];
      dVar43 = pdVar3[5];
      dVar44 = pdVar4[4];
      dVar45 = pdVar4[5];
      *pdVar2 = (double)uVar62;
      pdVar2[1] = (double)uVar63;
      dVar61 = _UNK_18401d258;
      dVar60 = _DAT_18401d250;
      pdVar2 = *(double **)(p + 0x308);
      pdVar3 = *(double **)(p + 0x310);
      pdVar4 = *(double **)(p + 800);
      pdVar5 = *(double **)(p + 0x2e0);
      dVar46 = pdVar2[2];
      dVar47 = pdVar2[3];
      dVar23 = dVar23 + *pdVar3;
      dVar24 = dVar24 + pdVar3[1];
      dVar48 = *pdVar4;
      dVar49 = pdVar4[1];
      dVar50 = pdVar4[2];
      dVar51 = pdVar4[3];
      pdVar4 = *(double **)(p + 0x2f8);
      dVar52 = pdVar2[4];
      dVar53 = pdVar2[5];
      dVar54 = pdVar2[6];
      dVar55 = pdVar2[7];
      dVar102 = (dVar13 * dVar1 + dVar18 * dVar30 + dVar11 * dVar103 + dVar108 * dVar32 + (double)uVar63 * dVar34 + dVar36 * dVar38 + dVar40 * dVar42 + dVar43 * dVar45) + (dVar15 * dVar107 + dVar20 * dVar29 + dVar106 * dVar70 + dVar22 * dVar31 + (double)uVar62 * dVar33 + dVar35 * dVar37 + dVar39 * dVar41 + dVar102 * dVar44);
      dVar103 = *pdVar2;
      dVar18 = pdVar2[1];
      dStack_138 = 0.0;
      dVar108 = dVar102 + pdVar3[2];
      dVar70 = pdVar3[3] + 0.0;
      uVar105 = SUB84(dVar70,0);
      uVar109 = (uint)(hfBits64(dVar70) >> 0x20);
      pdVar3 = *(double **)(p + 0x2f0);
      (*reinterpret_cast<uint32_t*>(auVar84+8)) = uVar105;
      (*reinterpret_cast<double*>(auVar84)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar84+12)) = uVar109;
      dVar11 = (dVar47 * pdVar3[3] + dVar18 * pdVar3[1] + dVar53 * pdVar3[5] + dVar55 * pdVar3[7] + dVar24 * pdVar4[1] + (*reinterpret_cast<double*>(auVar84+8)) * pdVar4[3] + dVar49 * pdVar5[1] + dVar51 * pdVar5[3]) + (dVar46 * pdVar3[2] + dVar103 * *pdVar3 + dVar52 * pdVar3[4] + dVar54 * pdVar3[6] + dVar23 * *pdVar4 + dVar108 * pdVar4[2] + dVar48 * *pdVar5 + dVar50 * pdVar5[2]);
      (*reinterpret_cast<uint32_t*>(auVar85+8)) = uVar105;
      (*reinterpret_cast<double*>(auVar85)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar85+12)) = uVar109;
      dVar13 = (dVar47 * pdVar3[0xb] + dVar18 * pdVar3[9] + dVar53 * pdVar3[0xd] + dVar55 * pdVar3[0xf] + dVar24 * pdVar4[5] + (*reinterpret_cast<double*>(auVar85+8)) * pdVar4[7] + dVar49 * pdVar5[5] + dVar51 * pdVar5[7]) + (dVar46 * pdVar3[10] + dVar103 * pdVar3[8] + dVar52 * pdVar3[0xc] + dVar54 * pdVar3[0xe] + dVar23 * pdVar4[4] + dVar108 * pdVar4[6] + dVar48 * pdVar5[4] + dVar50 * pdVar5[6]);
      (*reinterpret_cast<uint32_t*>(auVar86+8)) = uVar105;
      (*reinterpret_cast<double*>(auVar86)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar86+12)) = uVar109;
      dVar15 = (dVar47 * pdVar3[0x13] + dVar18 * pdVar3[0x11] + dVar53 * pdVar3[0x15] + dVar55 * pdVar3[0x17] + dVar24 * pdVar4[9] + (*reinterpret_cast<double*>(auVar86+8)) * pdVar4[0xb] + dVar49 * pdVar5[9] + dVar51 * pdVar5[0xb]) + (dVar46 * pdVar3[0x12] + dVar103 * pdVar3[0x10] + dVar52 * pdVar3[0x14] + dVar54 * pdVar3[0x16] + dVar23 * pdVar4[8] + dVar108 * pdVar4[10] + dVar48 * pdVar5[8] + dVar50 * pdVar5[10]);
      (*reinterpret_cast<uint32_t*>(auVar87+8)) = uVar105;
      (*reinterpret_cast<double*>(auVar87)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar87+12)) = uVar109;
      dVar106 = (dVar47 * pdVar3[0x1b] + dVar18 * pdVar3[0x19] + dVar53 * pdVar3[0x1d] + dVar55 * pdVar3[0x1f] + dVar24 * pdVar4[0xd] + (*reinterpret_cast<double*>(auVar87+8)) * pdVar4[0xf] + dVar49 * pdVar5[0xd] + dVar51 * pdVar5[0xf]) + (dVar46 * pdVar3[0x1a] + dVar103 * pdVar3[0x18] + dVar52 * pdVar3[0x1c] + dVar54 * pdVar3[0x1e] + dVar23 * pdVar4[0xc] + dVar108 * pdVar4[0xe] + dVar48 * pdVar5[0xc] + dVar50 * pdVar5[0xe]);
      uVar104 = (uint)(hfBits64(dVar106) >> 0x20);
      (*reinterpret_cast<uint32_t*>(auVar88+8)) = uVar105;
      (*reinterpret_cast<double*>(auVar88)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar88+12)) = uVar109;
      dVar107 = (dVar47 * pdVar3[0x23] + dVar18 * pdVar3[0x21] + dVar53 * pdVar3[0x25] + dVar55 * pdVar3[0x27] + dVar24 * pdVar4[0x11] + (*reinterpret_cast<double*>(auVar88+8)) * pdVar4[0x13] + dVar49 * pdVar5[0x11] + dVar51 * pdVar5[0x13]) + (dVar46 * pdVar3[0x22] + dVar103 * pdVar3[0x20] + dVar52 * pdVar3[0x24] + dVar54 * pdVar3[0x26] + dVar23 * pdVar4[0x10] + dVar108 * pdVar4[0x12] + dVar48 * pdVar5[0x10] + dVar50 * pdVar5[0x12]);
      (*reinterpret_cast<uint32_t*>(auVar89+8)) = uVar105;
      (*reinterpret_cast<double*>(auVar89)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar89+12)) = uVar109;
      pdVar6 = *(double **)(p + 0x2c8);
      pdVar7 = *(double **)(p + 0x2d0);
      (*reinterpret_cast<uint32_t*>(auVar90+8)) = SUB84(dVar13,0);
      (*reinterpret_cast<double*>(auVar90)) = dVar11;
      (*reinterpret_cast<uint32_t*>(auVar90+12)) = (int)(hfBits64(dVar13) >> 0x20);
      dVar1 = (dVar47 * pdVar3[0x2b] + dVar18 * pdVar3[0x29] + dVar53 * pdVar3[0x2d] + dVar55 * pdVar3[0x2f] + dVar24 * pdVar4[0x15] + (*reinterpret_cast<double*>(auVar89+8)) * pdVar4[0x17] + dVar49 * pdVar5[0x15] + dVar51 * pdVar5[0x17]) + (dVar46 * pdVar3[0x2a] + dVar103 * pdVar3[0x28] + dVar52 * pdVar3[0x2c] + dVar54 * pdVar3[0x2e] + dVar23 * pdVar4[0x14] + dVar108 * pdVar4[0x16] + dVar48 * pdVar5[0x14] + dVar50 * pdVar5[0x16]);
      dVar18 = (pdVar2[3] * pdVar3[0x33] + dVar18 * pdVar3[0x31] + dVar53 * pdVar3[0x35] + dVar55 * pdVar3[0x37] + dVar24 * pdVar4[0x19] + dVar70 * pdVar4[0x1b] + dVar49 * pdVar5[0x19] + dVar51 * pdVar5[0x1b]) + (pdVar2[2] * pdVar3[0x32] + dVar103 * pdVar3[0x30] + dVar52 * pdVar3[0x34] + dVar54 * pdVar3[0x36] + dVar23 * pdVar4[0x18] + dVar108 * pdVar4[0x1a] + dVar48 * pdVar5[0x18] + dVar50 * pdVar5[0x1a]);
      (*reinterpret_cast<uint32_t*>(auVar91+8)) = SUB84(dVar1,0);
      (*reinterpret_cast<double*>(auVar91)) = dVar107;
      (*reinterpret_cast<uint32_t*>(auVar91+12)) = (int)(hfBits64(dVar1) >> 0x20);
      dStack_120 = dVar15 * pdVar6[2] + dVar11 * *pdVar6 + dVar107 * pdVar6[4] + dVar18 * pdVar6[6]
                   + _DAT_18401d250 * *pdVar7 + dVar102 * pdVar7[2];
      dVar108 = dVar106 * pdVar6[3] + (*reinterpret_cast<double*>(auVar90+8)) * pdVar6[1] + (*reinterpret_cast<double*>(auVar91+8)) * pdVar6[5] +
                pdVar6[7] * 0.0 + _UNK_18401d258 * pdVar7[1] + pdVar7[3] * 0.0;
      (*reinterpret_cast<uint32_t*>(auVar92+8)) = SUB84(dVar108,0);
      (*reinterpret_cast<double*>(auVar92)) = dStack_120;
      (*reinterpret_cast<uint32_t*>(auVar92+12)) = (int)(hfBits64(dVar108) >> 0x20);
      dStack_120 = (*reinterpret_cast<double*>(auVar92+8)) + dStack_120;
      (*reinterpret_cast<uint32_t*>(auVar93+8)) = SUB84(dVar106,0);
      (*reinterpret_cast<double*>(auVar93)) = dVar15;
      (*reinterpret_cast<uint32_t*>(auVar93+12)) = uVar104;
      dStack_118 = dVar11 * pdVar6[8] + dVar15 * pdVar6[10] + dVar107 * pdVar6[0xc] +
                   dVar18 * pdVar6[0xe] + _DAT_18401d250 * pdVar7[4] + dVar102 * pdVar7[6];
      dVar108 = dVar13 * pdVar6[9] + (*reinterpret_cast<double*>(auVar93+8)) * pdVar6[0xb] + dVar1 * pdVar6[0xd] +
                pdVar6[0xf] * 0.0 + _UNK_18401d258 * pdVar7[5] + pdVar7[7] * 0.0;
      (*reinterpret_cast<uint32_t*>(auVar94+8)) = SUB84(dVar108,0);
      (*reinterpret_cast<double*>(auVar94)) = dStack_118;
      (*reinterpret_cast<uint32_t*>(auVar94+12)) = (int)(hfBits64(dVar108) >> 0x20);
      dStack_118 = (*reinterpret_cast<double*>(auVar94+8)) + dStack_118;
      (*reinterpret_cast<uint32_t*>(auVar95+8)) = SUB84(dVar106,0);
      (*reinterpret_cast<double*>(auVar95)) = dVar15;
      (*reinterpret_cast<uint32_t*>(auVar95+12)) = uVar104;
      dStack_110 = dVar11 * pdVar6[0x10] + dVar15 * pdVar6[0x12] + dVar107 * pdVar6[0x14] +
                   dVar18 * pdVar6[0x16] + _DAT_18401d250 * pdVar7[8] + dVar102 * pdVar7[10];
      dVar108 = dVar13 * pdVar6[0x11] + (*reinterpret_cast<double*>(auVar95+8)) * pdVar6[0x13] + dVar1 * pdVar6[0x15] +
                pdVar6[0x17] * 0.0 + _UNK_18401d258 * pdVar7[9] + pdVar7[0xb] * 0.0;
      (*reinterpret_cast<uint32_t*>(auVar96+8)) = SUB84(dVar108,0);
      (*reinterpret_cast<double*>(auVar96)) = dStack_110;
      (*reinterpret_cast<uint32_t*>(auVar96+12)) = (int)(hfBits64(dVar108) >> 0x20);
      dStack_110 = (*reinterpret_cast<double*>(auVar96+8)) + dStack_110;
      dStack_140 = dVar102;
      SatchOctave_27f3fb0(ha(p + 0x360),hp<double>(&dStack_120));
      pdVar2 = *(double **)(p + 800);
      pauVar8 = *(uint8_t (**) [16])(p + 0x308);
      dVar108 = *pdVar2;
      uVar104 = SUB84(dVar108,0);
      uVar105 = (uint)(hfBits64(dVar108) >> 0x20);
      dVar70 = pdVar2[1];
      dVar103 = pdVar2[2];
      pdVar2 = *(double **)(p + 0x2e8);
      (*reinterpret_cast<uint32_t*>(auVar97+8)) = uVar104;
      (*reinterpret_cast<double*>(auVar97)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar97+12)) = uVar105;
      (*reinterpret_cast<uint32_t*>(auVar98+8)) = uVar104;
      (*reinterpret_cast<double*>(auVar98)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar98+12)) = uVar105;
      dVar11 = dVar70 * pdVar2[8] + dVar108 * *pdVar2 + dVar103 * pdVar2[0x10] + dVar11;
      dVar13 = dVar70 * pdVar2[9] + (*reinterpret_cast<double*>(auVar97+8)) * pdVar2[1] + dVar103 * pdVar2[0x11] + dVar13;
      {const double packHi=dVar13,packLo=dVar11;auto*packDst=reinterpret_cast<double*>(&(*pauVar8));packDst[0]=packLo;packDst[1]=packHi;}
      (*reinterpret_cast<uint32_t*>(auVar99+8)) = uVar104;
      (*reinterpret_cast<double*>(auVar99)) = dVar108;
      (*reinterpret_cast<uint32_t*>(auVar99+12)) = uVar105;
      dVar15 = dVar70 * pdVar2[10] + dVar108 * pdVar2[2] + dVar103 * pdVar2[0x12] + dVar15;
      dVar106 = dVar70 * pdVar2[0xb] + (*reinterpret_cast<double*>(auVar98+8)) * pdVar2[3] + dVar103 * pdVar2[0x13] + dVar106;
      {const double packHi=dVar106,packLo=dVar15;auto*packDst=reinterpret_cast<double*>(&(pauVar8[1]));packDst[0]=packLo;packDst[1]=packHi;}
      dVar107 = dVar70 * pdVar2[0xc] + dVar108 * pdVar2[4] + dVar103 * pdVar2[0x14] + dVar107;
      dVar1 = dVar70 * pdVar2[0xd] + (*reinterpret_cast<double*>(auVar99+8)) * pdVar2[5] + dVar103 * pdVar2[0x15] + dVar1;
      {const double packHi=dVar1,packLo=dVar107;auto*packDst=reinterpret_cast<double*>(&(pauVar8[2]));packDst[0]=packLo;packDst[1]=packHi;}
      dVar18 = dVar70 * pdVar2[0xe] + dVar108 * pdVar2[6] + dVar103 * pdVar2[0x16] + dVar18;
      dVar108 = dVar70 * pdVar2[0xf] + dVar108 * pdVar2[7] + dVar103 * pdVar2[0x17] + 0.0;
      {const double packHi=dVar108,packLo=dVar18;auto*packDst=reinterpret_cast<double*>(&(pauVar8[3]));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar2 = *(double **)(p + 0x328);
      pdVar3 = *(double **)(p + 0x330);
      pdVar4 = *(double **)(p + 800);
      pdVar5 = *(double **)(p + 0x338);
      dVar70 = pdVar2[2];
      dVar103 = pdVar2[3];
      dVar20 = pdVar2[4];
      dVar22 = pdVar2[5];
      dVar23 = *pdVar3;
      dVar24 = pdVar3[1];
      dVar29 = pdVar3[2];
      dVar30 = pdVar3[3];
      dVar31 = *pdVar2;
      dVar32 = pdVar2[1];
      dVar33 = pdVar2[6];
      dVar34 = pdVar2[7];
      pdVar2 = *(double **)(p + 0x310);
      dVar35 = *pdVar4;
      dVar36 = pdVar4[1];
      dVar37 = *pdVar5;
      dVar38 = pdVar5[1];
      dVar39 = pdVar4[2];
      dVar40 = pdVar4[3];
      dVar41 = pdVar5[2];
      dVar42 = pdVar5[3];
      *pdVar2 = dVar60;
      pdVar2[1] = dVar61;
      pdVar2[2] = dVar102;
      pdVar2[3] = 0.0;
      dVar108 = (dVar106 * dVar103 + dVar13 * dVar32 + dVar1 * dVar22 + dVar108 * dVar34 + dVar61 * dVar24 + dVar30 * 0.0 + dVar36 * dVar38 + dVar40 * dVar42) + (dVar15 * dVar70 + dVar11 * dVar31 + dVar107 * dVar20 + dVar18 * dVar33 + dVar60 * dVar23 + dVar102 * dVar29 + dVar35 * dVar37 + dVar39 * dVar41);
      dVar103 = dVar108 - (double)*(float *)(p + 0x418);
      dVar70 = (double)*(float *)(p + 0x414) * dVar103;
      if (0.0 <= dVar70) {
        iVar67 = (int)dVar70;
        if (iVar67 < *(int *)(p + 0x410)) {
          dVar108 = (double)*(float *)(*(longlong *)(p + 0x428) + (longlong)iVar67 * 4);
          dVar108 = ((double)*(float *)(*(longlong *)(p + 0x428) + 4 + (longlong)iVar67 * 4) -
                    dVar108) * (dVar70 - (double)iVar67) + dVar108;
        }
        else {
          dVar108 = (dVar108 - (double)*(float *)(p + 0x41c)) * (double)*(float *)(p + 0x424) +
                    (double)*(float *)(*(longlong *)(p + 0x428) + (longlong)*(int *)(p + 0x410) * 4)
          ;
        }
      }
      else {
        dVar108 = (double)*(float *)(p + 0x420) * dVar103 + (double)**(float **)(p + 0x428);
      }
      pdVar2 = *(double **)(p + 0x3b0);
      iVar69 = iVar69 + 1;
      pdVar3 = *(double **)(p + 0x3a8);
      pdVar4 = *(double **)(p + 0x3c8);
      (*reinterpret_cast<uint32_t*>(auStack_160+8)) = SUB84(dVar108,0);
      (*reinterpret_cast<uint32_t*>(auStack_160+12)) = (int)(hfBits64(dVar108) >> 0x20);
      dVar107 = *pdVar4;
      dVar1 = pdVar4[1];
      dVar106 = pdVar2[2];
      dVar11 = pdVar2[3];
      dVar70 = (double)(*reinterpret_cast<double*>(auStack_160)) * *pdVar2 + dVar107 * *pdVar3;
      dVar103 = dVar108 * pdVar2[1] + dVar1 * pdVar3[1];
      dVar13 = pdVar3[2];
      dVar15 = pdVar3[3];
      (*reinterpret_cast<uint32_t*>(auVar100+8)) = SUB84(dVar103,0);
      (*reinterpret_cast<double*>(auVar100)) = dVar70;
      (*reinterpret_cast<uint32_t*>(auVar100+12)) = (int)(hfBits64(dVar103) >> 0x20);
      *pdVar4 = (*reinterpret_cast<double*>(auVar100+8)) + dVar70;
      pdVar4[1] = (dVar108 * dVar11 + dVar1 * dVar15) + ((double)(*reinterpret_cast<double*>(auStack_160)) * dVar106 + dVar107 * dVar13);
      dStack_140 = dVar107 * **(double **)(p + 0x3b8) +
                   (double)(*reinterpret_cast<double*>(auStack_160)) * **(double **)(p + 0x3c0);
      dVar108 = dVar1 * (*(double **)(p + 0x3b8))[1] + dVar108 * (*(double **)(p + 0x3c0))[1];
      (*reinterpret_cast<uint32_t*>(auVar101+8)) = SUB84(dVar108,0);
      (*reinterpret_cast<double*>(auVar101)) = dStack_140;
      (*reinterpret_cast<uint32_t*>(auVar101+12)) = (int)(hfBits64(dVar108) >> 0x20);
      dStack_140 = (*reinterpret_cast<double*>(auVar101+8)) + dStack_140;
      *pfVar64 = (float)dStack_140;
      pfVar64 = pfVar64 + 1;
    } while (iVar69 < (int)auStack_1a0[0]);
  }
  if (*(char *)(p + 0xc) != '\0') {
    SD1_28bcc00(ha(p + 0x40),hp<float>(*(float **)(p + 0x60)),hp<float>(output),hp<uint>(auStack_1a0));
  }
  return;
}
void SatchOctave_27eb510(longlong p)
{
  SatchOSReset(p + 0x20);
  SatchOSReset(p + 0x40);
  SatchOctave_27ee330(ha(p));
  return;
}
void SatchOctave_27ec610(longlong p,uint8_t value)
{
  *(uint8_t *)(p + 0x230) = value;
  return;
}
void SatchOctave_27ec620(longlong p,float value)
{
  longlong *p_00;
  double dVar1;
  float fVar2;
  double dVar3;
  double dVar4;
  *(float *)(p + 0x10) = value;
  dVar1 = (double)*(float *)(p + 0x10) * _DAT_18401ce30;
  dVar3 = reyfx_pow((double)*(float *)(p + 0x10),_DAT_183658c50);
  p_00 = (longlong *)(p + 0x3a8);
  dVar4 = dVar3 * _DAT_18401ce28;
  dVar3 = dVar3 * _DAT_18401ce30;
  *(uint64_t *)*p_00 = 0xc024000000000000;
  *(uint64_t *)(*p_00 + 8) = 0x4024000000000000;
  dVar3 = (dVar3 - dVar1) - _DAT_183650d00;
  dVar1 = (dVar1 - dVar4) + _DAT_183650d00;
  *(uint64_t *)(*p_00 + 0x10) = 0x40f86a0000000000;
  *(double *)(*p_00 + 0x18) = (dVar1 * _DAT_18401d1e0) / dVar3;
  **(uint64_t **)(p + 0x3b0) = 0xc024000000000000;
  *(uint64_t *)(*(longlong *)(p + 0x3b0) + 8) = 0x40f86a0000000000;
  *(uint64_t *)(*(longlong *)(p + 0x3b0) + 0x10) = 0x40f86a0000000000;
  *(uint64_t *)(*(longlong *)(p + 0x3b0) + 0x18) = 0xc1cdcd6500000000;
  **(uint64_t **)(p + 0x3b8) = 0;
  *(double *)(*(longlong *)(p + 0x3b8) + 8) =
       (double)hfFloat(*(uint *)(p + 0x10) ^ _DAT_18365de00) / dVar3;
  **(uint64_t **)(p + 0x3c0) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x3c0) + 8) = 0;
  fVar2 = *(float *)(p + 4);
  if (*(char *)(p + 0xc) != '\0') {
    fVar2 = fVar2 * _DAT_18365dc28;
  }
  SatchOctave_27f0fa0(ha((longlong)p_00),(double)fVar2);
  return;
}
void SatchOctave_27ec630(longlong p,float value)
{
  longlong *p_00;
  float fVar1;
  double dVar2;
  double dVar3;
  double x;
  float fVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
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
  uint uVar32;
  double dVar33;
  uint uVar37;
  double dVar34;
  double dVar35;
  double dVar36;
  *(float *)(p + 0x14) = value;
  if (*(char *)(p + 0x1c) == '\0') {
    dVar13 = _DAT_1839a9b40;
  }
  else {
    dVar13 = _DAT_18401ce00;
  }
  fVar4 = *(float *)(p + 0x14);
  dVar20 = (double)fVar4;
  dVar27 = dVar20 * _DAT_18401d098;
  dVar5 = reyfx_pow(dVar20,_DAT_183658c50);
  dVar23 = dVar5 * _DAT_18401cfd0;
  dVar30 = dVar5 * _DAT_18401cff0;
  fVar1 = *(float *)(p + 0x18);
  dVar22 = dVar5 * _DAT_18401d048;
  dVar3 = dVar20 * _DAT_18401d080;
  dVar6 = (dVar27 - dVar23) + _DAT_183650d00;
  x = (double)fVar1;
  dVar33 = (dVar22 - dVar3) - _DAT_183650d00;
  dVar21 = dVar20 * _DAT_18401cf90 - _DAT_183650d00;
  dVar7 = dVar20 * _DAT_18401cfc0;
  dVar8 = dVar20 + _DAT_18401d060;
  dVar28 = (dVar30 - dVar7) - _DAT_183650d00;
  dVar9 = dVar20 + _DAT_18401ce90;
  dVar10 = dVar20 * _DAT_18401cfa0;
  dVar36 = _DAT_183650d00 - dVar10;
  dVar11 = x + _DAT_18401cf08;
  dVar12 = x + _DAT_18401ce40;
  dVar13 = dVar33 * dVar13;
  dVar14 = reyfx_pow(x,_DAT_183658c50);
  dVar2 = dVar14 * _DAT_18401d038;
  uVar32 = (uint)_DAT_183658d40;
  uVar37 = (uint)((ulonglong)_DAT_183658d40 >> 0x20);
  dVar24 = hfDouble(CONCAT44((uint)(hfBits64(dVar9) >> 0x20) ^ uVar37,SUB84(dVar9,0) ^ uVar32));
  dVar15 = dVar2 - x;
  dVar16 = dVar15 - _DAT_18401cf10;
  dVar10 = dVar10 - _DAT_183650d00;
  p_00 = (longlong *)(p + 0x2b0);
  dVar17 = hfDouble(CONCAT44((uint)(hfBits64(dVar12) >> 0x20) ^ uVar37,SUB84(dVar12,0) ^ uVar32));
  dVar29 = dVar20 * _DAT_18401d058;
  *(uint64_t *)*p_00 = 0xc059000000000000;
  dVar25 = (double)(fVar1 * fVar4);
  *(uint64_t *)(*p_00 + 8) = 0;
  *(uint64_t *)(*p_00 + 0x10) = 0;
  dVar18 = (dVar29 - dVar5) + _DAT_18401d0b0;
  *(uint64_t *)(*p_00 + 0x18) = 0;
  *(uint64_t *)(*p_00 + 0x20) = 0;
  dVar19 = (dVar7 - dVar30) + _DAT_183650d00;
  *(uint64_t *)(*p_00 + 0x28) = 0;
  *(uint64_t *)(*p_00 + 0x30) = 0;
  dVar30 = dVar20 * dVar14;
  fVar4 = hfFloat(hfBits(fVar4) ^ _DAT_18365de00);
  dVar34 = (dVar5 - dVar29) - _DAT_18401d0b0;
  dVar20 = dVar20 * _DAT_18401ced8;
  dVar7 = x - dVar2;
  *(uint64_t *)(*p_00 + 0x40) = 0;
  dVar29 = dVar7 + _DAT_18401ce50;
  dVar35 = (((dVar5 * _DAT_18401d218 - x * dVar22) + x * dVar3) - dVar30 * _DAT_18401d020) +
           dVar14 * dVar5 * _DAT_18401cff8 + dVar7 + dVar20 + _DAT_18401cf10;
  dVar26 = dVar28 * _DAT_18401d110;
  *(double *)(*p_00 + 0x48) = (dVar6 * _DAT_18401d120) / dVar33;
  dVar22 = _DAT_18401d0c8;
  dVar3 = _DAT_183650d00;
  dVar20 = dVar8 * _DAT_18401d0c8;
  *(double *)(*p_00 + 0x50) = dVar26 / dVar33;
  *(double *)(*p_00 + 0x58) = dVar20 / dVar33;
  dVar20 = dVar28 * _DAT_18401d148;
  dVar31 = (dVar9 * dVar22) / dVar33;
  *(double *)(*p_00 + 0x60) = dVar31;
  *(uint64_t *)(*p_00 + 0x68) = 0;
  *(uint64_t *)(*p_00 + 0x70) = 0;
  *(uint64_t *)(*p_00 + 0x80) = 0;
  *(double *)(*p_00 + 0x88) = dVar20 / dVar33;
  dVar20 = dVar21 * _DAT_18401d138;
  dVar21 = dVar21 * _DAT_18401ce08;
  *(double *)(*p_00 + 0x90) =
       ((((double)*(float *)(p + 0x14) * _DAT_18401cec0 - dVar5 * _DAT_18401cf68) + dVar3) *
       _DAT_18401d158) / dVar33;
  dVar26 = dVar36 * _DAT_18401d140;
  *(double *)(*p_00 + 0x98) = dVar20 / dVar33;
  dVar20 = dVar8 * _DAT_18401ce18;
  *(double *)(*p_00 + 0xa0) = dVar26 / dVar33;
  *(uint64_t *)(*p_00 + 0xa8) = 0;
  *(uint64_t *)(*p_00 + 0xb0) = 0;
  *(uint64_t *)(*p_00 + 0xc0) = 0;
  *(double *)(*p_00 + 200) = dVar20 / dVar13;
  dVar20 = dVar8 * _DAT_18401ce20;
  *(double *)(*p_00 + 0xd0) = dVar21 / dVar13;
  *(double *)(*p_00 + 0xd8) = dVar20 / dVar13;
  *(double *)(*p_00 + 0xe0) = (dVar9 * _DAT_18401ce20) / dVar13;
  *(uint64_t *)(*p_00 + 0xe8) = 0;
  dVar20 = dVar9 * _DAT_18401d0e0;
  dVar36 = dVar36 * _DAT_18401d0f8;
  *(uint64_t *)(*p_00 + 0xf0) = 0;
  dVar11 = dVar11 * _DAT_18401d0d8;
  *(uint64_t *)(*p_00 + 0x100) = 0;
  *(double *)(*p_00 + 0x108) = dVar31;
  dVar26 = (dVar12 * _DAT_18401d0d8) / dVar16;
  *(double *)(*p_00 + 0x110) = dVar36 / dVar33;
  dVar11 = dVar11 / dVar16;
  *(double *)(*p_00 + 0x118) = dVar20 / dVar33;
  *(double *)(*p_00 + 0x120) = _DAT_18401d100 / dVar33;
  dVar20 = _DAT_18401d0f0 / dVar16;
  *(uint64_t *)(*p_00 + 0x128) = 0;
  *(uint64_t *)(*p_00 + 0x130) = 0;
  *(uint64_t *)(*p_00 + 0x140) = 0;
  *(uint64_t *)(*p_00 + 0x148) = 0;
  *(uint64_t *)(*p_00 + 0x150) = 0;
  *(uint64_t *)(*p_00 + 0x158) = 0;
  *(uint64_t *)(*p_00 + 0x160) = 0;
  *(double *)(*p_00 + 0x168) = dVar11;
  *(double *)(*p_00 + 0x170) = dVar26;
  *(uint64_t *)(*p_00 + 0x180) = 0;
  *(uint64_t *)(*p_00 + 0x188) = 0;
  *(uint64_t *)(*p_00 + 400) = 0;
  *(uint64_t *)(*p_00 + 0x198) = 0;
  *(uint64_t *)(*p_00 + 0x1a0) = 0;
  *(double *)(*p_00 + 0x1a8) = dVar26;
  *(double *)(*p_00 + 0x1b0) = dVar20;
  dVar20 = dVar5 * _DAT_18401cfd8;
  **(uint64_t **)(p + 0x2b8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x10) = 0;
  dVar21 = dVar24 * _DAT_18401d1c8;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x20) =
       ((((double)*(float *)(p + 0x14) * _DAT_18401d088 - dVar20) + dVar3) * _DAT_18401d118) /
       dVar33;
  dVar20 = dVar5 * _DAT_18401cfc8;
  dVar36 = dVar24 * _DAT_18401cfe8;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x28) = dVar21 / dVar33;
  dVar6 = dVar6 * _DAT_18401d1b8;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x30) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x40) =
       (((dVar20 - (double)*(float *)(p + 0x14) * _DAT_18401cfa8) - dVar3) * _DAT_18401d150) /
       dVar33;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x48) = (dVar10 * _DAT_18401d1f0) / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x50) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x60) =
       (((double)*(float *)(p + 0x14) * _DAT_18401d0a0 + dVar3) * _DAT_18401ce10) / dVar13;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x68) = dVar36 / dVar13;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x70) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x80) =
       (((double)*(float *)(p + 0x14) - _DAT_18401ce68) * dVar22) / dVar33;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x88) = _DAT_18401d230 / dVar33;
  dVar22 = dVar17 * _DAT_18401ceb8;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x90) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xa0) = dVar22 / dVar16;
  dVar22 = _DAT_18401d210 / dVar16;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0xa8) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xb0) = dVar11;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xc0) = dVar22;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 200) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xd0) = dVar26;
  **(uint64_t **)(p + 0x2c0) = 0x40f86a0000000000;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x20) = 0;
  dVar20 = _DAT_18401cea8;
  dVar21 = dVar18 * _DAT_18401d1d0;
  dVar10 = dVar10 * _DAT_18401d040;
  dVar22 = (dVar12 * _DAT_18401d190) / dVar16;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x28) = dVar6 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x30) = dVar21 / dVar33;
  dVar21 = dVar28 * _DAT_18401d1e8;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x40) = 0;
  dVar6 = hfDouble(CONCAT44((uint)(hfBits64(dVar8) >> 0x20) ^ uVar37,SUB84(dVar8,0) ^ uVar32)) *
          dVar20;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x48) = dVar21 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x50) = (dVar19 * _DAT_18401d1e8) / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x60) = 0;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x68) = (dVar8 * dVar20) / dVar13;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x70) = dVar6 / dVar13;
  dVar13 = dVar9 * _DAT_18401d170;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x80) = 0;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x88) = dVar13 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x90) = (dVar24 * _DAT_18401d170) / dVar33;
  dVar13 = _DAT_18401d198 / dVar16;
  *(double *)(*(longlong *)(p + 0x2c0) + 0xa0) = dVar22;
  *(double *)(*(longlong *)(p + 0x2c0) + 0xa8) = dVar22;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0xb0) = 0;
  *(double *)(*(longlong *)(p + 0x2c0) + 0xc0) = dVar13;
  *(double *)(*(longlong *)(p + 0x2c0) + 200) = dVar13;
  dVar13 = dVar24 * _DAT_18401cf70;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0xd0) = 0;
  **(uint64_t **)(p + 0x328) = 0;
  *(double *)(*(longlong *)(p + 0x328) + 8) = dVar13 / dVar33;
  dVar13 = _DAT_18401d228 / dVar33;
  *(double *)(*(longlong *)(p + 0x328) + 0x10) = dVar10 / dVar33;
  *(double *)(*(longlong *)(p + 0x328) + 0x18) = dVar36 / dVar33;
  *(double *)(*(longlong *)(p + 0x328) + 0x20) = dVar13;
  dVar21 = dVar24 * _DAT_18401d160;
  dVar22 = dVar5 * _DAT_18401d090;
  *(uint64_t *)(*(longlong *)(p + 0x328) + 0x28) = 0;
  dVar13 = dVar5 * _DAT_18401ceb0;
  *(uint64_t *)(*(longlong *)(p + 0x328) + 0x30) = 0;
  dVar17 = dVar17 * _DAT_18401cec8;
  dVar22 = ((dVar22 + (double)fVar4) - _DAT_18401cea0) * _DAT_18401d1b0;
  dVar19 = dVar19 * _DAT_18401cf50;
  dVar21 = dVar21 / dVar33;
  **(double **)(p + 0x330) = (((dVar13 + (double)fVar4) - _DAT_18401ce98) * _DAT_18401cf98) / dVar33
  ;
  dVar13 = _DAT_18401d220;
  dVar10 = dVar9 * _DAT_18401d160;
  *(double *)(*(longlong *)(p + 0x330) + 8) = dVar22 / dVar33;
  dVar10 = dVar10 / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x330) + 0x10) = 0;
  **(uint64_t **)(p + 0x338) = 0;
  *(double *)(*(longlong *)(p + 0x338) + 8) = dVar21;
  dVar17 = dVar17 / dVar16;
  dVar27 = ((dVar23 - dVar27) - dVar3) * _DAT_18401cf58;
  *(double *)(*(longlong *)(p + 0x338) + 0x10) = dVar10;
  **(uint64_t **)(p + 0x2c8) = 0xbff0000000000000;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x18) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x20) = 0;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x28) = dVar17;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x30) = dVar13 / dVar16;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x40) = 0;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x48) = dVar27 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x50) = dVar19 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x58) = dVar6 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x60) = (dVar24 * dVar20) / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x68) = dVar17;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x70) = dVar13 / dVar16;
  dVar13 = dVar34 * _DAT_18401cfb0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x80) = 0;
  dVar6 = dVar5 * _DAT_18401cf48;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x88) = dVar13 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x90) = (dVar28 * _DAT_18401cf50) / dVar33;
  dVar13 = dVar15 - _DAT_18401ce48;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x98) = (dVar8 * dVar20) / dVar33;
  dVar13 = dVar13 * _DAT_18401ce88;
  *(double *)(*(longlong *)(p + 0x2c8) + 0xa0) = (dVar9 * dVar20) / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0xa8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0xb0) = 0;
  dVar27 = dVar25 * _DAT_18401d050;
  **(double **)(p + 0x2d0) = dVar13 / dVar16;
  *(uint64_t *)(*(longlong *)(p + 0x2d0) + 8) = 0;
  dVar13 = dVar14 * _DAT_18401d028;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x10) = dVar17;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x20) =
       (((((((dVar6 - dVar2 * dVar5) + dVar13 + x * dVar5 + dVar30 * _DAT_18401d000) - dVar27) -
          (double)*(float *)(p + 0x18) * _DAT_18401d0a8) -
         (double)*(float *)(p + 0x14) * _DAT_18401cf20) - _DAT_18401cf40) * _DAT_18401cf80) / dVar35
  ;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x28) = dVar10;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x30) = dVar17;
  dVar17 = dVar5 * _DAT_18401ce80;
  dVar13 = x * dVar5 * _DAT_18401d078;
  dVar27 = (dVar7 + _DAT_18401ce58) * _DAT_18401d180;
  dVar2 = (dVar29 * _DAT_18401d178) / dVar16;
  dVar30 = dVar30 * _DAT_18401d008;
  dVar25 = dVar25 * _DAT_18401d070;
  dVar34 = dVar34 * _DAT_18401d168;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x40) =
       (((dVar5 - (double)*(float *)(p + 0x14) * _DAT_18401d068) - _DAT_18401d0b8) * _DAT_18401cfb0)
       / dVar33;
  dVar18 = dVar18 * _DAT_18401d168;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x48) = dVar21;
  dVar34 = dVar34 / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2d0) + 0x50) = 0;
  **(double **)(p + 0x2d8) = dVar27 / dVar16;
  dVar27 = dVar14 * dVar5 * _DAT_18401d010;
  *(double *)(*(longlong *)(p + 0x2d8) + 8) = dVar2;
  *(uint64_t *)(*(longlong *)(p + 0x2d8) + 0x10) = 0;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x20) = dVar2;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x28) =
       ((((((dVar17 + dVar15 + dVar13 + dVar30) - dVar25) - dVar27) -
         (double)*(float *)(p + 0x14) * _DAT_18401ce70) - _DAT_18401ce78) * _DAT_18401d188) / dVar35
  ;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x30) = dVar34;
  *(uint64_t *)(*(longlong *)(p + 0x2d8) + 0x40) = 0;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x48) = dVar34;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x50) = dVar18 / dVar33;
  fVar4 = *(float *)(p + 4);
  if (*(char *)(p + 0xc) != '\0') {
    fVar4 = fVar4 * _DAT_18365dc28;
  }
  SatchOctave_27f0610(ha((longlong)p_00),(double)(ulonglong)(uint)fVar4);
  return;
}
void SatchOctave_27ec640(longlong p,float value)
{
  *(float *)(p + 0x18) = value;
  SatchOctave_27ec6b0(ha(p));
  SatchOctave_27ed0b0(ha(p));
  return;
}
void SatchOctave_27ec670(longlong p,uint8_t value)
{
  longlong *p_00;
  float fVar1;
  double dVar2;
  double dVar3;
  double x;
  float fVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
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
  uint uVar32;
  double dVar33;
  uint uVar37;
  double dVar34;
  double dVar35;
  double dVar36;
  *(uint8_t *)(p + 0x1c) = value;
  if (*(char *)(p + 0x1c) == '\0') {
    dVar13 = _DAT_1839a9b40;
  }
  else {
    dVar13 = _DAT_18401ce00;
  }
  fVar4 = *(float *)(p + 0x14);
  dVar20 = (double)fVar4;
  dVar27 = dVar20 * _DAT_18401d098;
  dVar5 = reyfx_pow(dVar20,_DAT_183658c50);
  dVar23 = dVar5 * _DAT_18401cfd0;
  dVar30 = dVar5 * _DAT_18401cff0;
  fVar1 = *(float *)(p + 0x18);
  dVar22 = dVar5 * _DAT_18401d048;
  dVar3 = dVar20 * _DAT_18401d080;
  dVar6 = (dVar27 - dVar23) + _DAT_183650d00;
  x = (double)fVar1;
  dVar33 = (dVar22 - dVar3) - _DAT_183650d00;
  dVar21 = dVar20 * _DAT_18401cf90 - _DAT_183650d00;
  dVar7 = dVar20 * _DAT_18401cfc0;
  dVar8 = dVar20 + _DAT_18401d060;
  dVar28 = (dVar30 - dVar7) - _DAT_183650d00;
  dVar9 = dVar20 + _DAT_18401ce90;
  dVar10 = dVar20 * _DAT_18401cfa0;
  dVar36 = _DAT_183650d00 - dVar10;
  dVar11 = x + _DAT_18401cf08;
  dVar12 = x + _DAT_18401ce40;
  dVar13 = dVar33 * dVar13;
  dVar14 = reyfx_pow(x,_DAT_183658c50);
  dVar2 = dVar14 * _DAT_18401d038;
  uVar32 = (uint)_DAT_183658d40;
  uVar37 = (uint)((ulonglong)_DAT_183658d40 >> 0x20);
  dVar24 = hfDouble(CONCAT44((uint)(hfBits64(dVar9) >> 0x20) ^ uVar37,SUB84(dVar9,0) ^ uVar32));
  dVar15 = dVar2 - x;
  dVar16 = dVar15 - _DAT_18401cf10;
  dVar10 = dVar10 - _DAT_183650d00;
  p_00 = (longlong *)(p + 0x2b0);
  dVar17 = hfDouble(CONCAT44((uint)(hfBits64(dVar12) >> 0x20) ^ uVar37,SUB84(dVar12,0) ^ uVar32));
  dVar29 = dVar20 * _DAT_18401d058;
  *(uint64_t *)*p_00 = 0xc059000000000000;
  dVar25 = (double)(fVar1 * fVar4);
  *(uint64_t *)(*p_00 + 8) = 0;
  *(uint64_t *)(*p_00 + 0x10) = 0;
  dVar18 = (dVar29 - dVar5) + _DAT_18401d0b0;
  *(uint64_t *)(*p_00 + 0x18) = 0;
  *(uint64_t *)(*p_00 + 0x20) = 0;
  dVar19 = (dVar7 - dVar30) + _DAT_183650d00;
  *(uint64_t *)(*p_00 + 0x28) = 0;
  *(uint64_t *)(*p_00 + 0x30) = 0;
  dVar30 = dVar20 * dVar14;
  fVar4 = hfFloat(hfBits(fVar4) ^ _DAT_18365de00);
  dVar34 = (dVar5 - dVar29) - _DAT_18401d0b0;
  dVar20 = dVar20 * _DAT_18401ced8;
  dVar7 = x - dVar2;
  *(uint64_t *)(*p_00 + 0x40) = 0;
  dVar29 = dVar7 + _DAT_18401ce50;
  dVar35 = (((dVar5 * _DAT_18401d218 - x * dVar22) + x * dVar3) - dVar30 * _DAT_18401d020) +
           dVar14 * dVar5 * _DAT_18401cff8 + dVar7 + dVar20 + _DAT_18401cf10;
  dVar26 = dVar28 * _DAT_18401d110;
  *(double *)(*p_00 + 0x48) = (dVar6 * _DAT_18401d120) / dVar33;
  dVar22 = _DAT_18401d0c8;
  dVar3 = _DAT_183650d00;
  dVar20 = dVar8 * _DAT_18401d0c8;
  *(double *)(*p_00 + 0x50) = dVar26 / dVar33;
  *(double *)(*p_00 + 0x58) = dVar20 / dVar33;
  dVar20 = dVar28 * _DAT_18401d148;
  dVar31 = (dVar9 * dVar22) / dVar33;
  *(double *)(*p_00 + 0x60) = dVar31;
  *(uint64_t *)(*p_00 + 0x68) = 0;
  *(uint64_t *)(*p_00 + 0x70) = 0;
  *(uint64_t *)(*p_00 + 0x80) = 0;
  *(double *)(*p_00 + 0x88) = dVar20 / dVar33;
  dVar20 = dVar21 * _DAT_18401d138;
  dVar21 = dVar21 * _DAT_18401ce08;
  *(double *)(*p_00 + 0x90) =
       ((((double)*(float *)(p + 0x14) * _DAT_18401cec0 - dVar5 * _DAT_18401cf68) + dVar3) *
       _DAT_18401d158) / dVar33;
  dVar26 = dVar36 * _DAT_18401d140;
  *(double *)(*p_00 + 0x98) = dVar20 / dVar33;
  dVar20 = dVar8 * _DAT_18401ce18;
  *(double *)(*p_00 + 0xa0) = dVar26 / dVar33;
  *(uint64_t *)(*p_00 + 0xa8) = 0;
  *(uint64_t *)(*p_00 + 0xb0) = 0;
  *(uint64_t *)(*p_00 + 0xc0) = 0;
  *(double *)(*p_00 + 200) = dVar20 / dVar13;
  dVar20 = dVar8 * _DAT_18401ce20;
  *(double *)(*p_00 + 0xd0) = dVar21 / dVar13;
  *(double *)(*p_00 + 0xd8) = dVar20 / dVar13;
  *(double *)(*p_00 + 0xe0) = (dVar9 * _DAT_18401ce20) / dVar13;
  *(uint64_t *)(*p_00 + 0xe8) = 0;
  dVar20 = dVar9 * _DAT_18401d0e0;
  dVar36 = dVar36 * _DAT_18401d0f8;
  *(uint64_t *)(*p_00 + 0xf0) = 0;
  dVar11 = dVar11 * _DAT_18401d0d8;
  *(uint64_t *)(*p_00 + 0x100) = 0;
  *(double *)(*p_00 + 0x108) = dVar31;
  dVar26 = (dVar12 * _DAT_18401d0d8) / dVar16;
  *(double *)(*p_00 + 0x110) = dVar36 / dVar33;
  dVar11 = dVar11 / dVar16;
  *(double *)(*p_00 + 0x118) = dVar20 / dVar33;
  *(double *)(*p_00 + 0x120) = _DAT_18401d100 / dVar33;
  dVar20 = _DAT_18401d0f0 / dVar16;
  *(uint64_t *)(*p_00 + 0x128) = 0;
  *(uint64_t *)(*p_00 + 0x130) = 0;
  *(uint64_t *)(*p_00 + 0x140) = 0;
  *(uint64_t *)(*p_00 + 0x148) = 0;
  *(uint64_t *)(*p_00 + 0x150) = 0;
  *(uint64_t *)(*p_00 + 0x158) = 0;
  *(uint64_t *)(*p_00 + 0x160) = 0;
  *(double *)(*p_00 + 0x168) = dVar11;
  *(double *)(*p_00 + 0x170) = dVar26;
  *(uint64_t *)(*p_00 + 0x180) = 0;
  *(uint64_t *)(*p_00 + 0x188) = 0;
  *(uint64_t *)(*p_00 + 400) = 0;
  *(uint64_t *)(*p_00 + 0x198) = 0;
  *(uint64_t *)(*p_00 + 0x1a0) = 0;
  *(double *)(*p_00 + 0x1a8) = dVar26;
  *(double *)(*p_00 + 0x1b0) = dVar20;
  dVar20 = dVar5 * _DAT_18401cfd8;
  **(uint64_t **)(p + 0x2b8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x10) = 0;
  dVar21 = dVar24 * _DAT_18401d1c8;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x20) =
       ((((double)*(float *)(p + 0x14) * _DAT_18401d088 - dVar20) + dVar3) * _DAT_18401d118) /
       dVar33;
  dVar20 = dVar5 * _DAT_18401cfc8;
  dVar36 = dVar24 * _DAT_18401cfe8;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x28) = dVar21 / dVar33;
  dVar6 = dVar6 * _DAT_18401d1b8;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x30) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x40) =
       (((dVar20 - (double)*(float *)(p + 0x14) * _DAT_18401cfa8) - dVar3) * _DAT_18401d150) /
       dVar33;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x48) = (dVar10 * _DAT_18401d1f0) / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x50) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x60) =
       (((double)*(float *)(p + 0x14) * _DAT_18401d0a0 + dVar3) * _DAT_18401ce10) / dVar13;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x68) = dVar36 / dVar13;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x70) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x80) =
       (((double)*(float *)(p + 0x14) - _DAT_18401ce68) * dVar22) / dVar33;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x88) = _DAT_18401d230 / dVar33;
  dVar22 = dVar17 * _DAT_18401ceb8;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x90) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xa0) = dVar22 / dVar16;
  dVar22 = _DAT_18401d210 / dVar16;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0xa8) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xb0) = dVar11;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xc0) = dVar22;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 200) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xd0) = dVar26;
  **(uint64_t **)(p + 0x2c0) = 0x40f86a0000000000;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x20) = 0;
  dVar20 = _DAT_18401cea8;
  dVar21 = dVar18 * _DAT_18401d1d0;
  dVar10 = dVar10 * _DAT_18401d040;
  dVar22 = (dVar12 * _DAT_18401d190) / dVar16;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x28) = dVar6 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x30) = dVar21 / dVar33;
  dVar21 = dVar28 * _DAT_18401d1e8;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x40) = 0;
  dVar6 = hfDouble(CONCAT44((uint)(hfBits64(dVar8) >> 0x20) ^ uVar37,SUB84(dVar8,0) ^ uVar32)) *
          dVar20;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x48) = dVar21 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x50) = (dVar19 * _DAT_18401d1e8) / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x60) = 0;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x68) = (dVar8 * dVar20) / dVar13;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x70) = dVar6 / dVar13;
  dVar13 = dVar9 * _DAT_18401d170;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x80) = 0;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x88) = dVar13 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x90) = (dVar24 * _DAT_18401d170) / dVar33;
  dVar13 = _DAT_18401d198 / dVar16;
  *(double *)(*(longlong *)(p + 0x2c0) + 0xa0) = dVar22;
  *(double *)(*(longlong *)(p + 0x2c0) + 0xa8) = dVar22;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0xb0) = 0;
  *(double *)(*(longlong *)(p + 0x2c0) + 0xc0) = dVar13;
  *(double *)(*(longlong *)(p + 0x2c0) + 200) = dVar13;
  dVar13 = dVar24 * _DAT_18401cf70;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0xd0) = 0;
  **(uint64_t **)(p + 0x328) = 0;
  *(double *)(*(longlong *)(p + 0x328) + 8) = dVar13 / dVar33;
  dVar13 = _DAT_18401d228 / dVar33;
  *(double *)(*(longlong *)(p + 0x328) + 0x10) = dVar10 / dVar33;
  *(double *)(*(longlong *)(p + 0x328) + 0x18) = dVar36 / dVar33;
  *(double *)(*(longlong *)(p + 0x328) + 0x20) = dVar13;
  dVar21 = dVar24 * _DAT_18401d160;
  dVar22 = dVar5 * _DAT_18401d090;
  *(uint64_t *)(*(longlong *)(p + 0x328) + 0x28) = 0;
  dVar13 = dVar5 * _DAT_18401ceb0;
  *(uint64_t *)(*(longlong *)(p + 0x328) + 0x30) = 0;
  dVar17 = dVar17 * _DAT_18401cec8;
  dVar22 = ((dVar22 + (double)fVar4) - _DAT_18401cea0) * _DAT_18401d1b0;
  dVar19 = dVar19 * _DAT_18401cf50;
  dVar21 = dVar21 / dVar33;
  **(double **)(p + 0x330) = (((dVar13 + (double)fVar4) - _DAT_18401ce98) * _DAT_18401cf98) / dVar33
  ;
  dVar13 = _DAT_18401d220;
  dVar10 = dVar9 * _DAT_18401d160;
  *(double *)(*(longlong *)(p + 0x330) + 8) = dVar22 / dVar33;
  dVar10 = dVar10 / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x330) + 0x10) = 0;
  **(uint64_t **)(p + 0x338) = 0;
  *(double *)(*(longlong *)(p + 0x338) + 8) = dVar21;
  dVar17 = dVar17 / dVar16;
  dVar27 = ((dVar23 - dVar27) - dVar3) * _DAT_18401cf58;
  *(double *)(*(longlong *)(p + 0x338) + 0x10) = dVar10;
  **(uint64_t **)(p + 0x2c8) = 0xbff0000000000000;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x18) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x20) = 0;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x28) = dVar17;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x30) = dVar13 / dVar16;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x40) = 0;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x48) = dVar27 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x50) = dVar19 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x58) = dVar6 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x60) = (dVar24 * dVar20) / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x68) = dVar17;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x70) = dVar13 / dVar16;
  dVar13 = dVar34 * _DAT_18401cfb0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x80) = 0;
  dVar6 = dVar5 * _DAT_18401cf48;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x88) = dVar13 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x90) = (dVar28 * _DAT_18401cf50) / dVar33;
  dVar13 = dVar15 - _DAT_18401ce48;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x98) = (dVar8 * dVar20) / dVar33;
  dVar13 = dVar13 * _DAT_18401ce88;
  *(double *)(*(longlong *)(p + 0x2c8) + 0xa0) = (dVar9 * dVar20) / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0xa8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0xb0) = 0;
  dVar27 = dVar25 * _DAT_18401d050;
  **(double **)(p + 0x2d0) = dVar13 / dVar16;
  *(uint64_t *)(*(longlong *)(p + 0x2d0) + 8) = 0;
  dVar13 = dVar14 * _DAT_18401d028;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x10) = dVar17;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x20) =
       (((((((dVar6 - dVar2 * dVar5) + dVar13 + x * dVar5 + dVar30 * _DAT_18401d000) - dVar27) -
          (double)*(float *)(p + 0x18) * _DAT_18401d0a8) -
         (double)*(float *)(p + 0x14) * _DAT_18401cf20) - _DAT_18401cf40) * _DAT_18401cf80) / dVar35
  ;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x28) = dVar10;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x30) = dVar17;
  dVar17 = dVar5 * _DAT_18401ce80;
  dVar13 = x * dVar5 * _DAT_18401d078;
  dVar27 = (dVar7 + _DAT_18401ce58) * _DAT_18401d180;
  dVar2 = (dVar29 * _DAT_18401d178) / dVar16;
  dVar30 = dVar30 * _DAT_18401d008;
  dVar25 = dVar25 * _DAT_18401d070;
  dVar34 = dVar34 * _DAT_18401d168;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x40) =
       (((dVar5 - (double)*(float *)(p + 0x14) * _DAT_18401d068) - _DAT_18401d0b8) * _DAT_18401cfb0)
       / dVar33;
  dVar18 = dVar18 * _DAT_18401d168;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x48) = dVar21;
  dVar34 = dVar34 / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2d0) + 0x50) = 0;
  **(double **)(p + 0x2d8) = dVar27 / dVar16;
  dVar27 = dVar14 * dVar5 * _DAT_18401d010;
  *(double *)(*(longlong *)(p + 0x2d8) + 8) = dVar2;
  *(uint64_t *)(*(longlong *)(p + 0x2d8) + 0x10) = 0;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x20) = dVar2;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x28) =
       ((((((dVar17 + dVar15 + dVar13 + dVar30) - dVar25) - dVar27) -
         (double)*(float *)(p + 0x14) * _DAT_18401ce70) - _DAT_18401ce78) * _DAT_18401d188) / dVar35
  ;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x30) = dVar34;
  *(uint64_t *)(*(longlong *)(p + 0x2d8) + 0x40) = 0;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x48) = dVar34;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x50) = dVar18 / dVar33;
  fVar4 = *(float *)(p + 4);
  if (*(char *)(p + 0xc) != '\0') {
    fVar4 = fVar4 * _DAT_18365dc28;
  }
  SatchOctave_27f0610(ha((longlong)p_00),(double)(ulonglong)(uint)fVar4);
  return;
}
void SatchOctave_27ec680(longlong p,uint8_t enabled)
{
  *(uint8_t *)(p + 0xc) = enabled;
  SatchOctave_27ec6b0(ha(p));
  SatchOctave_27ed0b0(ha(p));
  SatchOctave_27ee1e0(ha(p));
  return;
}
void SatchOctave_27ec6b0(longlong p)
{
  longlong *p_00;
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  float fVar7;
  uint uVar8;
  uint uVar10;
  double dVar9;
  uint uVar11;
  uint uVar12;
  double dVar13;
  double dVar14;
  dVar3 = (double)*(float *)(p + 0x18);
  dVar6 = (double)hfFloat(hfBits(*(float *)(p + 0x18)) ^ _DAT_18365de00);
  dVar1 = dVar3 + _DAT_18401cee0;
  dVar9 = dVar3 + _DAT_18401ce40;
  dVar4 = reyfx_pow(dVar3,_DAT_183658c50);
  p_00 = (longlong *)(p + 0x70);
  **(uint64_t **)(p + 0x70) = 0xc0b51bc9b4bd6f99;
  dVar2 = dVar4 * _DAT_18401cf38;
  dVar13 = dVar4 * _DAT_18401cfe0;
  *(uint64_t *)(*p_00 + 8) = 0x4084ca52e2e6519d;
  dVar5 = dVar4 * _DAT_18401d038;
  uVar8 = SUB84(dVar1,0) ^ _DAT_183658d40;
  uVar10 = (uint)(hfBits64(dVar1) >> 0x20) ^ _UNK_183658d44;
  *(uint64_t *)(*p_00 + 0x10) = 0xc0b3573598bd01e8;
  dVar2 = (dVar2 + dVar6) - _DAT_18401cee8;
  uVar11 = SUB84(dVar9,0) ^ _DAT_183658d40;
  uVar12 = (uint)(hfBits64(dVar9) >> 0x20) ^ _UNK_183658d44;
  dVar14 = (dVar13 + dVar6) - _DAT_18401ced0;
  *(uint64_t *)(*p_00 + 0x18) = 0;
  dVar3 = (dVar3 - dVar5) + _DAT_18401cf00;
  *(uint64_t *)(*p_00 + 0x20) = 0;
  *(uint64_t *)(*p_00 + 0x28) = 0;
  *(uint64_t *)(*p_00 + 0x30) = 0x406a96c80b8b906e;
  *(uint64_t *)(*p_00 + 0x40) = 0x4084ca52e2e6519d;
  *(uint64_t *)(*p_00 + 0x48) = 0xc08b71a316cffccf;
  *(uint64_t *)(*p_00 + 0x50) = 0x406a938e22945810;
  *(uint64_t *)(*p_00 + 0x58) = 0;
  *(uint64_t *)(*p_00 + 0x60) = 0;
  *(uint64_t *)(*p_00 + 0x68) = 0;
  *(uint64_t *)(*p_00 + 0x70) = 0x3f7b40138305be1f;
  *(uint64_t *)(*p_00 + 0x80) = 0xc10c6816b8559acd;
  *(uint64_t *)(*p_00 + 0x88) = 0x40c3845c6164f0ac;
  *(uint64_t *)(*p_00 + 0x90) = 0xc10c683e54694234;
  *(uint64_t *)(*p_00 + 0x98) = 0;
  dVar13 = _DAT_18401d0e8;
  dVar5 = _DAT_18401cfb8;
  dVar1 = dVar1 * _DAT_18401cfb8;
  *(uint64_t *)(*p_00 + 0xa0) = 0;
  dVar1 = dVar1 / dVar2;
  *(uint64_t *)(*p_00 + 0xa8) = 0;
  *(uint64_t *)(*p_00 + 0xb0) = 0x40c386d6229f6712;
  *(uint64_t *)(*p_00 + 0xc0) = 0;
  *(uint64_t *)(*p_00 + 200) = 0;
  *(uint64_t *)(*p_00 + 0xd0) = 0;
  dVar6 = (dVar9 * dVar5) / dVar2;
  *(double *)(*p_00 + 0xd8) = dVar1;
  *(double *)(*p_00 + 0xe0) = dVar6;
  *(uint64_t *)(*p_00 + 0xe8) = 0;
  *(uint64_t *)(*p_00 + 0xf0) = 0;
  *(uint64_t *)(*p_00 + 0x100) = 0;
  *(uint64_t *)(*p_00 + 0x108) = 0;
  *(uint64_t *)(*p_00 + 0x110) = 0;
  *(double *)(*p_00 + 0x118) = dVar6;
  *(double *)(*p_00 + 0x120) = dVar13 / dVar2;
  *(uint64_t *)(*p_00 + 0x128) = 0;
  *(uint64_t *)(*p_00 + 0x130) = 0;
  *(uint64_t *)(*p_00 + 0x140) = 0;
  *(uint64_t *)(*p_00 + 0x148) = 0;
  *(uint64_t *)(*p_00 + 0x150) = 0;
  *(uint64_t *)(*p_00 + 0x158) = 0;
  *(uint64_t *)(*p_00 + 0x160) = 0;
  *(uint64_t *)(*p_00 + 0x168) = 0xbfee90428196dc8c;
  *(uint64_t *)(*p_00 + 0x170) = 0;
  *(uint64_t *)(*p_00 + 0x180) = 0x3feffdeb5e9514ff;
  *(uint64_t *)(*p_00 + 0x188) = 0x3f0064ceb5391cc5;
  *(uint64_t *)(*p_00 + 400) = 0x3feffe17fa777194;
  *(uint64_t *)(*p_00 + 0x198) = 0;
  *(uint64_t *)(*p_00 + 0x1a0) = 0;
  *(uint64_t *)(*p_00 + 0x1a8) = 0;
  *(uint64_t *)(*p_00 + 0x1b0) = 0xbfefffeb08a787b0;
  **(uint64_t **)(p + 0x78) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 8) = 0xc0b51bc9b4bd6f99;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x10) = 0;
  dVar9 = hfDouble(CONCAT44(uVar10,uVar8)) * _DAT_18401d1d8;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x18) = 0x4084ca52e2e6519d;
  dVar9 = dVar9 / dVar2;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x20) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x28) = 0xc10c6816b8559acd;
  *(double *)(*(longlong *)(p + 0x78) + 0x30) =
       (((double)*(float *)(p + 0x18) + _DAT_18401cf28) * _DAT_18401cf88) / dVar2;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x38) = 0;
  *(double *)(*(longlong *)(p + 0x78) + 0x40) =
       (((double)*(float *)(p + 0x18) - _DAT_18401cf18) * dVar5) / dVar2;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x48) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x50) = 0xbfee90428196dc8c;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x58) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x60) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x78) + 0x68) = 0x3feffdeb5e9514ff;
  **(uint64_t **)(p + 0x80) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 8) = 0xc17449297f4eeaa1;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x10) = 0xc17449297f4eeaa1;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x18) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x20) = 0x417449297f4eeaa1;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x30) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x38) = 0xc084ca52e2e6519d;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x40) = 0xc084ca52e2e6519d;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x48) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x50) = 0x4084ca52e2e6519d;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x60) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x68) = 0xc1cdcb9e7e947aa6;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x70) = 0x410c6816b8559acd;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x78) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x80) = 0x41cdcb9e7e947aa6;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x90) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x98) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0xa0) = 0;
  *(double *)(*(longlong *)(p + 0x80) + 0xa8) = dVar9;
  *(double *)(*(longlong *)(p + 0x80) + 0xb0) = dVar9;
  dVar9 = hfDouble(CONCAT44(uVar12,uVar11)) * _DAT_18401d1d8;
  dVar14 = dVar14 * _DAT_18401cf60;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0xc0) = 0;
  dVar3 = dVar3 * _DAT_18401d1a0;
  dVar9 = dVar9 / dVar2;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 200) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0xd0) = 0;
  dVar3 = dVar3 / dVar2;
  *(double *)(*(longlong *)(p + 0x80) + 0xd8) = dVar9;
  dVar14 = dVar14 / dVar2;
  *(double *)(*(longlong *)(p + 0x80) + 0xe0) = dVar9;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0xf0) = 0x40b1890428196dc9;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0xf8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x100) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x108) = 0x40f7516fbd7e6923;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x110) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x120) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x128) = 0xbfeffdeb5e9514ff;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x130) = 0xbfeffdeb5e9514ff;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x138) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x80) + 0x140) = 0xc0f869f0010a50b5;
  **(uint64_t **)(p + 0xe8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 0x10) = 0;
  *(double *)(*(longlong *)(p + 0xe8) + 0x18) = dVar1;
  *(double *)(*(longlong *)(p + 0xe8) + 0x20) = dVar6;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 0x28) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xe8) + 0x30) = 0;
  **(double **)(p + 0xf0) = dVar14;
  *(uint64_t *)(*(longlong *)(p + 0xf0) + 8) = 0;
  **(uint64_t **)(p + 0xf8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xf8) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0xf8) + 0x10) = 0;
  *(double *)(*(longlong *)(p + 0xf8) + 0x18) = dVar3;
  *(double *)(*(longlong *)(p + 0xf8) + 0x20) = dVar3;
  **(uint64_t **)(p + 0x88) = 0x3feffdeb5e9514ff;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 8) = 0x3f0064ceb5391cc5;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x10) = 0xbf2e805888e6c6f1;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x18) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x20) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x28) = 0;
  dVar9 = dVar4 * _DAT_18401ce60;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x30) = 0x3ee4f758785001f7;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x40) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x48) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x50) = 0;
  *(double *)(*(longlong *)(p + 0x88) + 0x58) = dVar1;
  *(double *)(*(longlong *)(p + 0x88) + 0x60) = dVar6;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x68) = 0xbfee90428196dc8c;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x70) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x80) = 0xbfeffdeb5e9514ff;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x88) = 0xbf0064ceb5391cc5;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0x90) = 0xbfeffe17fa777194;
  *(double *)(*(longlong *)(p + 0x88) + 0x98) = dVar1;
  *(double *)(*(longlong *)(p + 0x88) + 0xa0) = dVar6;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0xa8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x88) + 0xb0) = 0x3fefffeb08a787b0;
  **(uint64_t **)(p + 0x90) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x90) + 8) = 0x3feffdeb5e9514ff;
  dVar6 = dVar4 * _DAT_18401d018;
  *(double *)(*(longlong *)(p + 0x90) + 0x10) =
       ((dVar9 + (double)*(float *)(p + 0x18) + _DAT_18401cf30) * _DAT_18401cf78) / dVar2;
  *(uint64_t *)(*(longlong *)(p + 0x90) + 0x18) = 0;
  *(double *)(*(longlong *)(p + 0x90) + 0x20) = dVar14;
  *(uint64_t *)(*(longlong *)(p + 0x90) + 0x28) = 0xbfeffdeb5e9514ff;
  **(uint64_t **)(p + 0x98) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x98) + 8) = 0xbfeffdeb5e9514ff;
  *(uint64_t *)(*(longlong *)(p + 0x98) + 0x10) = 0xbfeffdeb5e9514ff;
  *(uint64_t *)(*(longlong *)(p + 0x98) + 0x18) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x98) + 0x20) = 0x3feffdeb5e9514ff;
  *(uint64_t *)(*(longlong *)(p + 0x98) + 0x30) = 0x40b1890428196dc9;
  *(uint64_t *)(*(longlong *)(p + 0x98) + 0x38) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x98) + 0x40) = 0;
  *(double *)(*(longlong *)(p + 0x98) + 0x48) =
       ((((double)*(float *)(p + 0x18) - dVar6) + _DAT_18401cef0) * _DAT_18401d1c0) / dVar2;
  dVar4 = dVar4 * _DAT_18401d030;
  *(double *)(*(longlong *)(p + 0x98) + 0x50) = dVar3;
  *(uint64_t *)(*(longlong *)(p + 0x98) + 0x60) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x98) + 0x68) = 0x3feffdeb5e9514ff;
  *(uint64_t *)(*(longlong *)(p + 0x98) + 0x70) = 0x3feffdeb5e9514ff;
  *(double *)(*(longlong *)(p + 0x98) + 0x78) = dVar3;
  *(double *)(*(longlong *)(p + 0x98) + 0x80) =
       ((((double)*(float *)(p + 0x18) - dVar4) + _DAT_18401cef8) * _DAT_18401d1a8) / dVar2;
  fVar7 = *(float *)(p + 4);
  if (*(char *)(p + 0xc) != '\0') {
    fVar7 = fVar7 * _DAT_18365dc28;
  }
  SatchOctave_27efc20(ha((longlong)p_00),(double)(ulonglong)(uint)fVar7);
  SatchOctave_27f4080(ha(p + 0x120));
  return;
}
void SatchOctave_27ed0b0(longlong p)
{
  longlong *p_00;
  float fVar1;
  double dVar2;
  double dVar3;
  double x;
  float fVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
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
  uint uVar32;
  double dVar33;
  uint uVar37;
  double dVar34;
  double dVar35;
  double dVar36;
  if (*(char *)(p + 0x1c) == '\0') {
    dVar13 = _DAT_1839a9b40;
  }
  else {
    dVar13 = _DAT_18401ce00;
  }
  fVar4 = *(float *)(p + 0x14);
  dVar20 = (double)fVar4;
  dVar27 = dVar20 * _DAT_18401d098;
  dVar5 = reyfx_pow(dVar20,_DAT_183658c50);
  dVar23 = dVar5 * _DAT_18401cfd0;
  dVar30 = dVar5 * _DAT_18401cff0;
  fVar1 = *(float *)(p + 0x18);
  dVar22 = dVar5 * _DAT_18401d048;
  dVar3 = dVar20 * _DAT_18401d080;
  dVar6 = (dVar27 - dVar23) + _DAT_183650d00;
  x = (double)fVar1;
  dVar33 = (dVar22 - dVar3) - _DAT_183650d00;
  dVar21 = dVar20 * _DAT_18401cf90 - _DAT_183650d00;
  dVar7 = dVar20 * _DAT_18401cfc0;
  dVar8 = dVar20 + _DAT_18401d060;
  dVar28 = (dVar30 - dVar7) - _DAT_183650d00;
  dVar9 = dVar20 + _DAT_18401ce90;
  dVar10 = dVar20 * _DAT_18401cfa0;
  dVar36 = _DAT_183650d00 - dVar10;
  dVar11 = x + _DAT_18401cf08;
  dVar12 = x + _DAT_18401ce40;
  dVar13 = dVar33 * dVar13;
  dVar14 = reyfx_pow(x,_DAT_183658c50);
  dVar2 = dVar14 * _DAT_18401d038;
  uVar32 = (uint)_DAT_183658d40;
  uVar37 = (uint)((ulonglong)_DAT_183658d40 >> 0x20);
  dVar24 = hfDouble(CONCAT44((uint)(hfBits64(dVar9) >> 0x20) ^ uVar37,SUB84(dVar9,0) ^ uVar32));
  dVar15 = dVar2 - x;
  dVar16 = dVar15 - _DAT_18401cf10;
  dVar10 = dVar10 - _DAT_183650d00;
  p_00 = (longlong *)(p + 0x2b0);
  dVar17 = hfDouble(CONCAT44((uint)(hfBits64(dVar12) >> 0x20) ^ uVar37,SUB84(dVar12,0) ^ uVar32));
  dVar29 = dVar20 * _DAT_18401d058;
  *(uint64_t *)*p_00 = 0xc059000000000000;
  dVar25 = (double)(fVar1 * fVar4);
  *(uint64_t *)(*p_00 + 8) = 0;
  *(uint64_t *)(*p_00 + 0x10) = 0;
  dVar18 = (dVar29 - dVar5) + _DAT_18401d0b0;
  *(uint64_t *)(*p_00 + 0x18) = 0;
  *(uint64_t *)(*p_00 + 0x20) = 0;
  dVar19 = (dVar7 - dVar30) + _DAT_183650d00;
  *(uint64_t *)(*p_00 + 0x28) = 0;
  *(uint64_t *)(*p_00 + 0x30) = 0;
  dVar30 = dVar20 * dVar14;
  fVar4 = hfFloat(hfBits(fVar4) ^ _DAT_18365de00);
  dVar34 = (dVar5 - dVar29) - _DAT_18401d0b0;
  dVar20 = dVar20 * _DAT_18401ced8;
  dVar7 = x - dVar2;
  *(uint64_t *)(*p_00 + 0x40) = 0;
  dVar29 = dVar7 + _DAT_18401ce50;
  dVar35 = (((dVar5 * _DAT_18401d218 - x * dVar22) + x * dVar3) - dVar30 * _DAT_18401d020) +
           dVar14 * dVar5 * _DAT_18401cff8 + dVar7 + dVar20 + _DAT_18401cf10;
  dVar26 = dVar28 * _DAT_18401d110;
  *(double *)(*p_00 + 0x48) = (dVar6 * _DAT_18401d120) / dVar33;
  dVar22 = _DAT_18401d0c8;
  dVar3 = _DAT_183650d00;
  dVar20 = dVar8 * _DAT_18401d0c8;
  *(double *)(*p_00 + 0x50) = dVar26 / dVar33;
  *(double *)(*p_00 + 0x58) = dVar20 / dVar33;
  dVar20 = dVar28 * _DAT_18401d148;
  dVar31 = (dVar9 * dVar22) / dVar33;
  *(double *)(*p_00 + 0x60) = dVar31;
  *(uint64_t *)(*p_00 + 0x68) = 0;
  *(uint64_t *)(*p_00 + 0x70) = 0;
  *(uint64_t *)(*p_00 + 0x80) = 0;
  *(double *)(*p_00 + 0x88) = dVar20 / dVar33;
  dVar20 = dVar21 * _DAT_18401d138;
  dVar21 = dVar21 * _DAT_18401ce08;
  *(double *)(*p_00 + 0x90) =
       ((((double)*(float *)(p + 0x14) * _DAT_18401cec0 - dVar5 * _DAT_18401cf68) + dVar3) *
       _DAT_18401d158) / dVar33;
  dVar26 = dVar36 * _DAT_18401d140;
  *(double *)(*p_00 + 0x98) = dVar20 / dVar33;
  dVar20 = dVar8 * _DAT_18401ce18;
  *(double *)(*p_00 + 0xa0) = dVar26 / dVar33;
  *(uint64_t *)(*p_00 + 0xa8) = 0;
  *(uint64_t *)(*p_00 + 0xb0) = 0;
  *(uint64_t *)(*p_00 + 0xc0) = 0;
  *(double *)(*p_00 + 200) = dVar20 / dVar13;
  dVar20 = dVar8 * _DAT_18401ce20;
  *(double *)(*p_00 + 0xd0) = dVar21 / dVar13;
  *(double *)(*p_00 + 0xd8) = dVar20 / dVar13;
  *(double *)(*p_00 + 0xe0) = (dVar9 * _DAT_18401ce20) / dVar13;
  *(uint64_t *)(*p_00 + 0xe8) = 0;
  dVar20 = dVar9 * _DAT_18401d0e0;
  dVar36 = dVar36 * _DAT_18401d0f8;
  *(uint64_t *)(*p_00 + 0xf0) = 0;
  dVar11 = dVar11 * _DAT_18401d0d8;
  *(uint64_t *)(*p_00 + 0x100) = 0;
  *(double *)(*p_00 + 0x108) = dVar31;
  dVar26 = (dVar12 * _DAT_18401d0d8) / dVar16;
  *(double *)(*p_00 + 0x110) = dVar36 / dVar33;
  dVar11 = dVar11 / dVar16;
  *(double *)(*p_00 + 0x118) = dVar20 / dVar33;
  *(double *)(*p_00 + 0x120) = _DAT_18401d100 / dVar33;
  dVar20 = _DAT_18401d0f0 / dVar16;
  *(uint64_t *)(*p_00 + 0x128) = 0;
  *(uint64_t *)(*p_00 + 0x130) = 0;
  *(uint64_t *)(*p_00 + 0x140) = 0;
  *(uint64_t *)(*p_00 + 0x148) = 0;
  *(uint64_t *)(*p_00 + 0x150) = 0;
  *(uint64_t *)(*p_00 + 0x158) = 0;
  *(uint64_t *)(*p_00 + 0x160) = 0;
  *(double *)(*p_00 + 0x168) = dVar11;
  *(double *)(*p_00 + 0x170) = dVar26;
  *(uint64_t *)(*p_00 + 0x180) = 0;
  *(uint64_t *)(*p_00 + 0x188) = 0;
  *(uint64_t *)(*p_00 + 400) = 0;
  *(uint64_t *)(*p_00 + 0x198) = 0;
  *(uint64_t *)(*p_00 + 0x1a0) = 0;
  *(double *)(*p_00 + 0x1a8) = dVar26;
  *(double *)(*p_00 + 0x1b0) = dVar20;
  dVar20 = dVar5 * _DAT_18401cfd8;
  **(uint64_t **)(p + 0x2b8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x10) = 0;
  dVar21 = dVar24 * _DAT_18401d1c8;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x20) =
       ((((double)*(float *)(p + 0x14) * _DAT_18401d088 - dVar20) + dVar3) * _DAT_18401d118) /
       dVar33;
  dVar20 = dVar5 * _DAT_18401cfc8;
  dVar36 = dVar24 * _DAT_18401cfe8;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x28) = dVar21 / dVar33;
  dVar6 = dVar6 * _DAT_18401d1b8;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x30) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x40) =
       (((dVar20 - (double)*(float *)(p + 0x14) * _DAT_18401cfa8) - dVar3) * _DAT_18401d150) /
       dVar33;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x48) = (dVar10 * _DAT_18401d1f0) / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x50) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x60) =
       (((double)*(float *)(p + 0x14) * _DAT_18401d0a0 + dVar3) * _DAT_18401ce10) / dVar13;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x68) = dVar36 / dVar13;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x70) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x80) =
       (((double)*(float *)(p + 0x14) - _DAT_18401ce68) * dVar22) / dVar33;
  *(double *)(*(longlong *)(p + 0x2b8) + 0x88) = _DAT_18401d230 / dVar33;
  dVar22 = dVar17 * _DAT_18401ceb8;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0x90) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xa0) = dVar22 / dVar16;
  dVar22 = _DAT_18401d210 / dVar16;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 0xa8) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xb0) = dVar11;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xc0) = dVar22;
  *(uint64_t *)(*(longlong *)(p + 0x2b8) + 200) = 0;
  *(double *)(*(longlong *)(p + 0x2b8) + 0xd0) = dVar26;
  **(uint64_t **)(p + 0x2c0) = 0x40f86a0000000000;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x20) = 0;
  dVar20 = _DAT_18401cea8;
  dVar21 = dVar18 * _DAT_18401d1d0;
  dVar10 = dVar10 * _DAT_18401d040;
  dVar22 = (dVar12 * _DAT_18401d190) / dVar16;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x28) = dVar6 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x30) = dVar21 / dVar33;
  dVar21 = dVar28 * _DAT_18401d1e8;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x40) = 0;
  dVar6 = hfDouble(CONCAT44((uint)(hfBits64(dVar8) >> 0x20) ^ uVar37,SUB84(dVar8,0) ^ uVar32)) *
          dVar20;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x48) = dVar21 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x50) = (dVar19 * _DAT_18401d1e8) / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x60) = 0;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x68) = (dVar8 * dVar20) / dVar13;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x70) = dVar6 / dVar13;
  dVar13 = dVar9 * _DAT_18401d170;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0x80) = 0;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x88) = dVar13 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c0) + 0x90) = (dVar24 * _DAT_18401d170) / dVar33;
  dVar13 = _DAT_18401d198 / dVar16;
  *(double *)(*(longlong *)(p + 0x2c0) + 0xa0) = dVar22;
  *(double *)(*(longlong *)(p + 0x2c0) + 0xa8) = dVar22;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0xb0) = 0;
  *(double *)(*(longlong *)(p + 0x2c0) + 0xc0) = dVar13;
  *(double *)(*(longlong *)(p + 0x2c0) + 200) = dVar13;
  dVar13 = dVar24 * _DAT_18401cf70;
  *(uint64_t *)(*(longlong *)(p + 0x2c0) + 0xd0) = 0;
  **(uint64_t **)(p + 0x328) = 0;
  *(double *)(*(longlong *)(p + 0x328) + 8) = dVar13 / dVar33;
  dVar13 = _DAT_18401d228 / dVar33;
  *(double *)(*(longlong *)(p + 0x328) + 0x10) = dVar10 / dVar33;
  *(double *)(*(longlong *)(p + 0x328) + 0x18) = dVar36 / dVar33;
  *(double *)(*(longlong *)(p + 0x328) + 0x20) = dVar13;
  dVar21 = dVar24 * _DAT_18401d160;
  dVar22 = dVar5 * _DAT_18401d090;
  *(uint64_t *)(*(longlong *)(p + 0x328) + 0x28) = 0;
  dVar13 = dVar5 * _DAT_18401ceb0;
  *(uint64_t *)(*(longlong *)(p + 0x328) + 0x30) = 0;
  dVar17 = dVar17 * _DAT_18401cec8;
  dVar22 = ((dVar22 + (double)fVar4) - _DAT_18401cea0) * _DAT_18401d1b0;
  dVar19 = dVar19 * _DAT_18401cf50;
  dVar21 = dVar21 / dVar33;
  **(double **)(p + 0x330) = (((dVar13 + (double)fVar4) - _DAT_18401ce98) * _DAT_18401cf98) / dVar33
  ;
  dVar13 = _DAT_18401d220;
  dVar10 = dVar9 * _DAT_18401d160;
  *(double *)(*(longlong *)(p + 0x330) + 8) = dVar22 / dVar33;
  dVar10 = dVar10 / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x330) + 0x10) = 0;
  **(uint64_t **)(p + 0x338) = 0;
  *(double *)(*(longlong *)(p + 0x338) + 8) = dVar21;
  dVar17 = dVar17 / dVar16;
  dVar27 = ((dVar23 - dVar27) - dVar3) * _DAT_18401cf58;
  *(double *)(*(longlong *)(p + 0x338) + 0x10) = dVar10;
  **(uint64_t **)(p + 0x2c8) = 0xbff0000000000000;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x10) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x18) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x20) = 0;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x28) = dVar17;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x30) = dVar13 / dVar16;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x40) = 0;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x48) = dVar27 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x50) = dVar19 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x58) = dVar6 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x60) = (dVar24 * dVar20) / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x68) = dVar17;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x70) = dVar13 / dVar16;
  dVar13 = dVar34 * _DAT_18401cfb0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0x80) = 0;
  dVar6 = dVar5 * _DAT_18401cf48;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x88) = dVar13 / dVar33;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x90) = (dVar28 * _DAT_18401cf50) / dVar33;
  dVar13 = dVar15 - _DAT_18401ce48;
  *(double *)(*(longlong *)(p + 0x2c8) + 0x98) = (dVar8 * dVar20) / dVar33;
  dVar13 = dVar13 * _DAT_18401ce88;
  *(double *)(*(longlong *)(p + 0x2c8) + 0xa0) = (dVar9 * dVar20) / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0xa8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x2c8) + 0xb0) = 0;
  dVar27 = dVar25 * _DAT_18401d050;
  **(double **)(p + 0x2d0) = dVar13 / dVar16;
  *(uint64_t *)(*(longlong *)(p + 0x2d0) + 8) = 0;
  dVar13 = dVar14 * _DAT_18401d028;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x10) = dVar17;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x20) =
       (((((((dVar6 - dVar2 * dVar5) + dVar13 + x * dVar5 + dVar30 * _DAT_18401d000) - dVar27) -
          (double)*(float *)(p + 0x18) * _DAT_18401d0a8) -
         (double)*(float *)(p + 0x14) * _DAT_18401cf20) - _DAT_18401cf40) * _DAT_18401cf80) / dVar35
  ;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x28) = dVar10;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x30) = dVar17;
  dVar17 = dVar5 * _DAT_18401ce80;
  dVar13 = x * dVar5 * _DAT_18401d078;
  dVar27 = (dVar7 + _DAT_18401ce58) * _DAT_18401d180;
  dVar2 = (dVar29 * _DAT_18401d178) / dVar16;
  dVar30 = dVar30 * _DAT_18401d008;
  dVar25 = dVar25 * _DAT_18401d070;
  dVar34 = dVar34 * _DAT_18401d168;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x40) =
       (((dVar5 - (double)*(float *)(p + 0x14) * _DAT_18401d068) - _DAT_18401d0b8) * _DAT_18401cfb0)
       / dVar33;
  dVar18 = dVar18 * _DAT_18401d168;
  *(double *)(*(longlong *)(p + 0x2d0) + 0x48) = dVar21;
  dVar34 = dVar34 / dVar33;
  *(uint64_t *)(*(longlong *)(p + 0x2d0) + 0x50) = 0;
  **(double **)(p + 0x2d8) = dVar27 / dVar16;
  dVar27 = dVar14 * dVar5 * _DAT_18401d010;
  *(double *)(*(longlong *)(p + 0x2d8) + 8) = dVar2;
  *(uint64_t *)(*(longlong *)(p + 0x2d8) + 0x10) = 0;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x20) = dVar2;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x28) =
       ((((((dVar17 + dVar15 + dVar13 + dVar30) - dVar25) - dVar27) -
         (double)*(float *)(p + 0x14) * _DAT_18401ce70) - _DAT_18401ce78) * _DAT_18401d188) / dVar35
  ;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x30) = dVar34;
  *(uint64_t *)(*(longlong *)(p + 0x2d8) + 0x40) = 0;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x48) = dVar34;
  *(double *)(*(longlong *)(p + 0x2d8) + 0x50) = dVar18 / dVar33;
  fVar4 = *(float *)(p + 4);
  if (*(char *)(p + 0xc) != '\0') {
    fVar4 = fVar4 * _DAT_18365dc28;
  }
  SatchOctave_27f0610(ha((longlong)p_00),(double)(ulonglong)(uint)fVar4);
  return;
}
void SatchOctave_27ee1e0(longlong p)
{
  longlong *p_00;
  double dVar1;
  float fVar2;
  double dVar3;
  double dVar4;
  dVar1 = (double)*(float *)(p + 0x10) * _DAT_18401ce30;
  dVar3 = reyfx_pow((double)*(float *)(p + 0x10),_DAT_183658c50);
  p_00 = (longlong *)(p + 0x3a8);
  dVar4 = dVar3 * _DAT_18401ce28;
  dVar3 = dVar3 * _DAT_18401ce30;
  *(uint64_t *)*p_00 = 0xc024000000000000;
  *(uint64_t *)(*p_00 + 8) = 0x4024000000000000;
  dVar3 = (dVar3 - dVar1) - _DAT_183650d00;
  dVar1 = (dVar1 - dVar4) + _DAT_183650d00;
  *(uint64_t *)(*p_00 + 0x10) = 0x40f86a0000000000;
  *(double *)(*p_00 + 0x18) = (dVar1 * _DAT_18401d1e0) / dVar3;
  **(uint64_t **)(p + 0x3b0) = 0xc024000000000000;
  *(uint64_t *)(*(longlong *)(p + 0x3b0) + 8) = 0x40f86a0000000000;
  *(uint64_t *)(*(longlong *)(p + 0x3b0) + 0x10) = 0x40f86a0000000000;
  *(uint64_t *)(*(longlong *)(p + 0x3b0) + 0x18) = 0xc1cdcd6500000000;
  **(uint64_t **)(p + 0x3b8) = 0;
  *(double *)(*(longlong *)(p + 0x3b8) + 8) =
       (double)hfFloat(*(uint *)(p + 0x10) ^ _DAT_18365de00) / dVar3;
  **(uint64_t **)(p + 0x3c0) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x3c0) + 8) = 0;
  fVar2 = *(float *)(p + 4);
  if (*(char *)(p + 0xc) != '\0') {
    fVar2 = fVar2 * _DAT_18365dc28;
  }
  SatchOctave_27f0fa0(ha((longlong)p_00),(double)fVar2);
  return;
}
void SatchOctave_27efc20(longlong p,uint rate)
{
  double *pdVar1;
  double dVar2;
  uint64_t *puVar3;
  ulonglong uVar4;
  double dVar11;
  double dVar12;
  double dVar30;
  double dVar31;
  double dVar32;
  double dVar33;
  double *pdVar34;
  uint8_t (*pauVar35) [16];
  longlong lVar36;
  longlong lVar37;
  ulonglong uVar38;
  longlong lVar39;
  ulonglong uVar40;
  longlong lVar41;
  longlong lVar42;
  longlong lVar43;
  longlong lVar44;
  puVar3 = *(uint64_t **)(p + 0x98);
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
  puVar3[0x24] = 0;
  puVar3[0x25] = 0;
  puVar3[0x26] = 0;
  puVar3[0x27] = 0;
  puVar3[0x28] = 0;
  puVar3[0x29] = 0;
  puVar3[0x2a] = 0;
  puVar3[0x2b] = 0;
  puVar3[0x2c] = 0;
  puVar3[0x2d] = 0;
  puVar3[0x2e] = 0;
  puVar3[0x2f] = 0;
  puVar3[0x30] = 0;
  puVar3[0x31] = 0;
  puVar3[0x32] = 0;
  puVar3[0x33] = 0;
  puVar3[0x34] = 0;
  puVar3[0x35] = 0;
  puVar3[0x36] = 0;
  puVar3[0x37] = 0;
  dVar11 = (double)(rate + rate);
  **(double **)(p + 0x98) = dVar11;
  *(double *)(*(longlong *)(p + 0x98) + 0x48) = dVar11;
  *(double *)(*(longlong *)(p + 0x98) + 0x90) = dVar11;
  *(double *)(*(longlong *)(p + 0x98) + 0xd8) = dVar11;
  *(double *)(*(longlong *)(p + 0x98) + 0x120) = dVar11;
  *(double *)(*(longlong *)(p + 0x98) + 0x168) = dVar11;
  *(double *)(*(longlong *)(p + 0x98) + 0x1b0) = dVar11;
  uVar38 = *(ulonglong *)p;
  uVar4 = *(ulonglong *)(p + 0xa0);
  uVar40 = *(ulonglong *)(p + 0x98);
  if (((uVar38 + 0x1b8 < uVar4) || (uVar4 + 0x1b8 < uVar38)) &&
     ((uVar40 + 0x1b8 < uVar4 || (uVar4 + 0x1b8 < uVar40)))) {
    lVar41 = uVar40 - uVar38;
    pdVar34 = (double *)(uVar38 + 0x10);
    lVar37 = uVar4 - uVar38;
    lVar36 = 7;
    do {
      pdVar1 = (double *)(lVar41 + -0x10 + (longlong)pdVar34);
      dVar2 = *(double *)(lVar41 + (longlong)pdVar34);
      dVar12 = ((double *)(lVar41 + (longlong)pdVar34))[1];
      dVar11 = pdVar1[1] - pdVar34[-1];
      dVar30 = *pdVar34;
      dVar31 = pdVar34[1];
      {const double packHi=dVar11,packLo=*pdVar1 - pdVar34[-2];auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + -0x10 + (longlong)pdVar34)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar1 = (double *)(lVar41 + 0x10 + (longlong)pdVar34);
      dVar32 = *pdVar1;
      dVar11 = pdVar1[1];
      dVar12 = dVar12 - dVar31;
      dVar31 = pdVar34[2];
      dVar33 = pdVar34[3];
      {const double packHi=dVar12,packLo=dVar2 - dVar30;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + (longlong)pdVar34)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar1 = (double *)(lVar41 + 0x20 + (longlong)pdVar34);
      dVar2 = *pdVar1;
      dVar12 = pdVar1[1];
      dVar11 = dVar11 - dVar33;
      dVar30 = pdVar34[4];
      dVar33 = pdVar34[5];
      {const double packHi=dVar11,packLo=dVar32 - dVar31;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + 0x10 + (longlong)pdVar34)));packDst[0]=packLo;packDst[1]=packHi;}
      dVar12 = dVar12 - dVar33;
      {const double packHi=dVar12,packLo=dVar2 - dVar30;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + 0x20 + (longlong)pdVar34)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = pdVar34 + 8;
      lVar36 = lVar36 + -1;
    } while (lVar36 != 0);
  }
  else {
    pdVar34 = (double *)(uVar38 + 8);
    lVar36 = uVar40 - uVar38;
    lVar37 = uVar4 - uVar38;
    lVar41 = 0xe;
    do {
      *(double *)(lVar37 + -8 + (longlong)pdVar34) =
           *(double *)(lVar36 + -8 + (longlong)pdVar34) - pdVar34[-1];
      *(double *)(lVar37 + (longlong)pdVar34) = *(double *)(lVar36 + (longlong)pdVar34) - *pdVar34;
      *(double *)(lVar37 + 8 + (longlong)pdVar34) =
           *(double *)(lVar36 + 8 + (longlong)pdVar34) - pdVar34[1];
      *(double *)(lVar37 + 0x10 + (longlong)pdVar34) =
           *(double *)(lVar36 + 0x10 + (longlong)pdVar34) - pdVar34[2];
      pdVar34 = pdVar34 + 4;
      lVar41 = lVar41 + -1;
    } while (lVar41 != 0);
  }
  SatchOctave_2784200((longlong *)(p + 0xa0));
  puVar3 = *(uint64_t **)(p + 0x30);
  lVar37 = 0;
  lVar36 = 0;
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
  puVar3[0x24] = 0;
  puVar3[0x25] = 0;
  puVar3[0x26] = 0;
  puVar3[0x27] = 0;
  puVar3[0x28] = 0;
  puVar3[0x29] = 0;
  do {
    lVar41 = *(longlong *)(p + 0x30);
    lVar39 = 0;
    lVar42 = lVar37;
    lVar44 = 7;
    do {
      lVar43 = lVar44;
      lVar44 = *(longlong *)(p + 0x10);
      dVar11 = *(double *)(lVar42 + *(longlong *)(p + 0xa0));
      lVar42 = lVar42 + 8;
      dVar12 = dVar11 * ((double *)(lVar39 + lVar44))[1] + ((double *)(lVar36 + lVar41))[1];
      {const double packHi=dVar12,packLo=dVar11 * *(double *)(lVar39 + lVar44) + *(double *)(lVar36 + lVar41);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + lVar41)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar39 + 0x10 + lVar44);
      pdVar1 = (double *)(lVar36 + 0x10 + lVar41);
      dVar12 = dVar11 * pdVar34[1] + pdVar1[1];
      {const double packHi=dVar12,packLo=dVar11 * *pdVar34 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + 0x10 + lVar41)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar39 + 0x20 + lVar44);
      lVar39 = lVar39 + 0x30;
      pdVar1 = (double *)(lVar36 + 0x20 + lVar41);
      dVar12 = pdVar34[1] * dVar11 + pdVar1[1];
      {const double packHi=dVar12,packLo=*pdVar34 * dVar11 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + 0x20 + lVar41)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar44 = lVar43 + -1;
    } while (lVar44 != 0);
    lVar36 = lVar36 + 0x30;
    lVar37 = lVar37 + 0x40;
  } while (lVar36 < 0x150);
  uVar38 = (ulonglong)((int)lVar43 + 0x17);
  lVar36 = 0x60;
  do {
    lVar37 = lVar36 + 8;
    *(uint64_t *)((uVar38 - 0x18) + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(lVar36 + -0x60 + *(longlong *)(p + 0x30));
    *(uint64_t *)((uVar38 - 0x10) + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(lVar36 + -0x30 + *(longlong *)(p + 0x30));
    *(uint64_t *)((uVar38 - 8) + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(lVar36 + *(longlong *)(p + 0x30));
    *(uint64_t *)(uVar38 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(lVar36 + 0x30 + *(longlong *)(p + 0x30));
    *(uint64_t *)(uVar38 + 8 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(lVar36 + 0x60 + *(longlong *)(p + 0x30));
    *(uint64_t *)(uVar38 + 0x10 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0x88 + lVar37);
    *(uint64_t *)(uVar38 + 0x18 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0xb8 + lVar37);
    uVar38 = uVar38 + 0x40;
    lVar36 = lVar37;
  } while ((longlong)uVar38 < 0x158);
  uVar38 = *(ulonglong *)(p + 0xa8);
  uVar4 = *(ulonglong *)(p + 0x98);
  uVar40 = *(ulonglong *)p;
  if (((uVar4 + 0x1b8 < uVar38) || (uVar38 + 0x1b8 < uVar4)) &&
     ((uVar40 + 0x1b8 < uVar38 || (uVar38 + 0x1b8 < uVar40)))) {
    lVar37 = uVar40 - uVar4;
    pdVar34 = (double *)(uVar4 + 0x10);
    lVar36 = uVar38 - uVar4;
    lVar41 = 7;
    do {
      pdVar1 = (double *)(lVar37 + -0x10 + (longlong)pdVar34);
      dVar2 = *(double *)(lVar37 + (longlong)pdVar34);
      dVar12 = ((double *)(lVar37 + (longlong)pdVar34))[1];
      dVar11 = pdVar1[1] + pdVar34[-1];
      dVar30 = *pdVar34;
      dVar31 = pdVar34[1];
      {const double packHi=dVar11,packLo=*pdVar1 + pdVar34[-2];auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + -0x10 + (longlong)pdVar34)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar1 = (double *)(lVar37 + 0x10 + (longlong)pdVar34);
      dVar32 = *pdVar1;
      dVar11 = pdVar1[1];
      dVar12 = dVar12 + dVar31;
      dVar31 = pdVar34[2];
      dVar33 = pdVar34[3];
      {const double packHi=dVar12,packLo=dVar2 + dVar30;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + (longlong)pdVar34)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar1 = (double *)(lVar37 + 0x20 + (longlong)pdVar34);
      dVar2 = *pdVar1;
      dVar12 = pdVar1[1];
      dVar11 = dVar11 + dVar33;
      dVar30 = pdVar34[4];
      dVar33 = pdVar34[5];
      {const double packHi=dVar11,packLo=dVar32 + dVar31;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + 0x10 + (longlong)pdVar34)));packDst[0]=packLo;packDst[1]=packHi;}
      dVar12 = dVar12 + dVar33;
      {const double packHi=dVar12,packLo=dVar2 + dVar30;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + 0x20 + (longlong)pdVar34)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = pdVar34 + 8;
      lVar41 = lVar41 + -1;
    } while (lVar41 != 0);
  }
  else {
    pdVar34 = (double *)(uVar4 + 8);
    lVar36 = uVar40 - uVar4;
    lVar37 = uVar38 - uVar4;
    lVar41 = 0xe;
    do {
      *(double *)((longlong)pdVar34 + lVar37 + -8) =
           *(double *)(lVar36 + -8 + (longlong)pdVar34) + pdVar34[-1];
      *(double *)((longlong)pdVar34 + lVar37) = *(double *)((longlong)pdVar34 + lVar36) + *pdVar34;
      *(double *)(lVar37 + 8 + (longlong)pdVar34) =
           *(double *)(lVar36 + 8 + (longlong)pdVar34) + pdVar34[1];
      *(double *)((longlong)pdVar34 + lVar37 + 0x10) =
           *(double *)((longlong)pdVar34 + lVar36 + 0x10) + pdVar34[2];
      pdVar34 = pdVar34 + 4;
      lVar41 = lVar41 + -1;
    } while (lVar41 != 0);
  }
  puVar3 = *(uint64_t **)(p + 0x40);
  lVar36 = 0;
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
  puVar3[0x24] = 0;
  puVar3[0x25] = 0;
  puVar3[0x26] = 0;
  puVar3[0x27] = 0;
  puVar3[0x28] = 0;
  puVar3[0x29] = 0;
  puVar3[0x2a] = 0;
  puVar3[0x2b] = 0;
  puVar3[0x2c] = 0;
  puVar3[0x2d] = 0;
  puVar3[0x2e] = 0;
  puVar3[0x2f] = 0;
  puVar3[0x30] = 0;
  puVar3[0x31] = 0;
  puVar3[0x32] = 0;
  puVar3[0x33] = 0;
  puVar3[0x34] = 0;
  puVar3[0x35] = 0;
  puVar3[0x36] = 0;
  puVar3[0x37] = 0;
  do {
    lVar37 = *(longlong *)(p + 0x40);
    lVar42 = 0;
    lVar44 = 7;
    lVar41 = lVar36;
    do {
      lVar39 = *(longlong *)(p + 0xa8);
      dVar11 = *(double *)(lVar41 + *(longlong *)(p + 0xa0));
      lVar41 = lVar41 + 8;
      dVar12 = dVar11 * ((double *)(lVar42 + lVar39))[1] + ((double *)(lVar36 + lVar37))[1];
      {const double packHi=dVar12,packLo=dVar11 * *(double *)(lVar42 + lVar39) + *(double *)(lVar36 + lVar37);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + lVar37)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar42 + 0x10 + lVar39);
      pdVar1 = (double *)(lVar36 + 0x10 + lVar37);
      dVar12 = dVar11 * pdVar34[1] + pdVar1[1];
      {const double packHi=dVar12,packLo=dVar11 * *pdVar34 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + 0x10 + lVar37)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar42 + 0x20 + lVar39);
      pdVar1 = (double *)(lVar36 + 0x20 + lVar37);
      dVar12 = dVar11 * pdVar34[1] + pdVar1[1];
      {const double packHi=dVar12,packLo=dVar11 * *pdVar34 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + 0x20 + lVar37)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar42 + 0x30 + lVar39);
      lVar42 = lVar42 + 0x40;
      pdVar1 = (double *)(lVar36 + 0x30 + lVar37);
      dVar12 = pdVar34[1] * dVar11 + pdVar1[1];
      {const double packHi=dVar12,packLo=*pdVar34 * dVar11 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar36 + 0x30 + lVar37)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar44 = lVar44 + -1;
    } while (lVar44 != 0);
    lVar36 = lVar36 + 0x40;
  } while (lVar36 < 0x1c0);
  puVar3 = *(uint64_t **)(p + 0x48);
  lVar36 = 0;
  lVar37 = 0;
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
  do {
    lVar41 = *(longlong *)(p + 0x48);
    lVar44 = 0;
    lVar39 = 7;
    pdVar34 = (double *)(lVar37 + lVar41);
    dVar11 = *pdVar34;
    dVar12 = pdVar34[1];
    lVar42 = lVar36;
    do {
      dVar2 = *(double *)(lVar42 + *(longlong *)(p + 0xa0));
      lVar42 = lVar42 + 8;
      pdVar34 = (double *)(lVar44 + *(longlong *)(p + 8));
      lVar44 = lVar44 + 0x10;
      dVar11 = dVar11 + *pdVar34 * dVar2;
      dVar12 = dVar12 + pdVar34[1] * dVar2;
      {const double packHi=dVar12,packLo=dVar11;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar37 + lVar41)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar39 = lVar39 + -1;
    } while (lVar39 != 0);
    lVar37 = lVar37 + 0x10;
    lVar36 = lVar36 + 0x40;
  } while (lVar37 < 0x70);
  puVar3 = *(uint64_t **)(p + 0x50);
  lVar37 = 0;
  lVar36 = 0;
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
  uVar38 = *(ulonglong *)(p + 0x50);
  do {
    lVar44 = 0;
    lVar41 = lVar37;
    lVar42 = 7;
    do {
      lVar39 = lVar42;
      lVar42 = *(longlong *)(p + 0x30);
      dVar11 = *(double *)(lVar41 + *(longlong *)(p + 0x18));
      lVar41 = lVar41 + 8;
      dVar12 = dVar11 * ((double *)(lVar44 + lVar42))[1] + ((double *)(uVar38 + lVar36))[1];
      {const double packHi=dVar12,packLo=dVar11 * *(double *)(lVar44 + lVar42) + *(double *)(uVar38 + lVar36);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(uVar38 + lVar36)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar44 + 0x10 + lVar42);
      pdVar1 = (double *)(uVar38 + 0x10 + lVar36);
      dVar12 = dVar11 * pdVar34[1] + pdVar1[1];
      {const double packHi=dVar12,packLo=dVar11 * *pdVar34 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(uVar38 + 0x10 + lVar36)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar44 + 0x20 + lVar42);
      lVar44 = lVar44 + 0x30;
      pdVar1 = (double *)(uVar38 + 0x20 + lVar36);
      dVar12 = pdVar34[1] * dVar11 + pdVar1[1];
      {const double packHi=dVar12,packLo=*pdVar34 * dVar11 + *pdVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(uVar38 + 0x20 + lVar36)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar42 = lVar39 + -1;
    } while (lVar42 != 0);
    uVar38 = *(ulonglong *)(p + 0x50);
    lVar36 = lVar36 + 0x30;
    lVar37 = lVar37 + 0x40;
  } while (lVar36 < 0x90);
  uVar4 = *(ulonglong *)(p + 0x28);
  uVar40 = (ulonglong)((int)lVar39 + 0x11);
  if ((uVar4 + 0x88 < uVar38) || (uVar38 + 0x88 < uVar4)) {
    pauVar35 = (uint8_t (*) [16])(uVar38 + 0x10);
    lVar36 = uVar4 - uVar38;
    lVar37 = 2;
    do {
      pdVar34 = (double *)(lVar36 + -0x10 + (longlong)pauVar35);
      dVar2 = *(double *)(lVar36 + (longlong)pauVar35);
      dVar12 = ((double *)(lVar36 + (longlong)pauVar35))[1];
      dVar11 = pdVar34[1] + *(double *)(pauVar35[-1] + 8);
      {const double packHi=dVar11,packLo=*pdVar34 + *(double *)pauVar35[-1];auto*packDst=reinterpret_cast<double*>(&(pauVar35[-1]));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar36 + 0x10 + (longlong)pauVar35);
      dVar30 = *pdVar34;
      dVar11 = pdVar34[1];
      dVar12 = dVar12 + *(double *)(*pauVar35 + 8);
      {const double packHi=dVar12,packLo=dVar2 + *(double *)*pauVar35;auto*packDst=reinterpret_cast<double*>(&(*pauVar35));packDst[0]=packLo;packDst[1]=packHi;}
      dVar11 = dVar11 + *(double *)(pauVar35[1] + 8);
      {const double packHi=dVar11,packLo=dVar30 + *(double *)pauVar35[1];auto*packDst=reinterpret_cast<double*>(&(pauVar35[1]));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar34 = (double *)(lVar36 + 0x20 + (longlong)pauVar35);
      dVar11 = pdVar34[1] + *(double *)(pauVar35[2] + 8);
      {const double packHi=dVar11,packLo=*pdVar34 + *(double *)pauVar35[2];auto*packDst=reinterpret_cast<double*>(&(pauVar35[2]));packDst[0]=packLo;packDst[1]=packHi;}
      pauVar35 = pauVar35 + 4;
      lVar37 = lVar37 + -1;
    } while (lVar37 != 0);
  }
  else {
    pdVar34 = (double *)(uVar38 + 8);
    lVar36 = uVar4 - uVar38;
    lVar37 = 4;
    do {
      pdVar34[-1] = *(double *)(lVar36 + -8 + (longlong)pdVar34) + pdVar34[-1];
      *pdVar34 = *(double *)((longlong)pdVar34 + lVar36) + *pdVar34;
      pdVar34[1] = *(double *)(lVar36 + 8 + (longlong)pdVar34) + pdVar34[1];
      pdVar34[2] = *(double *)((longlong)pdVar34 + lVar36 + 0x10) + pdVar34[2];
      pdVar34 = pdVar34 + 4;
      lVar37 = lVar37 + -1;
    } while (lVar37 != 0);
    if (uVar40 < 0x11) {
      return;
    }
  }
  pdVar34 = (double *)(uVar38 + 0x80);
  lVar36 = uVar40 - 0x10;
  do {
    *pdVar34 = *(double *)((longlong)pdVar34 + (uVar4 - uVar38)) + *pdVar34;
    pdVar34 = pdVar34 + 1;
    lVar36 = lVar36 + -1;
  } while (lVar36 != 0);
  return;
}
void SatchOctave_27f4080(longlong p)
{
  longlong *plVar1;
  longlong lVar2;
  double *pdVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  plVar1 = *(longlong **)(p + 8);
  lVar2 = *plVar1;
  dVar9 = *(double *)(lVar2 + 0x48) * *(double *)(lVar2 + 0x80) -
          *(double *)(lVar2 + 0x50) * *(double *)(lVar2 + 0x78);
  dVar10 = _DAT_183650d00 /
           ((*(double *)(lVar2 + 0x70) * *(double *)(lVar2 + 0x50) -
            *(double *)(lVar2 + 0x40) * *(double *)(lVar2 + 0x80)) * *(double *)(lVar2 + 0x18) +
            dVar9 * *(double *)(lVar2 + 0x10) +
           (*(double *)(lVar2 + 0x40) * *(double *)(lVar2 + 0x78) -
           *(double *)(lVar2 + 0x70) * *(double *)(lVar2 + 0x48)) * *(double *)(lVar2 + 0x20));
  dVar9 = dVar9 * dVar10;
  *(double *)(p + 0x118) = dVar9;
  lVar2 = *plVar1;
  dVar8 = (*(double *)(lVar2 + 0x78) * *(double *)(lVar2 + 0x20) -
          *(double *)(lVar2 + 0x80) * *(double *)(lVar2 + 0x18)) * dVar10;
  *(double *)(p + 0x120) = dVar8;
  lVar2 = *plVar1;
  dVar4 = (*(double *)(lVar2 + 0x50) * *(double *)(lVar2 + 0x18) -
          *(double *)(lVar2 + 0x48) * *(double *)(lVar2 + 0x20)) * dVar10;
  *(double *)(p + 0x128) = dVar4;
  lVar2 = *plVar1;
  dVar7 = (*(double *)(lVar2 + 0x70) * *(double *)(lVar2 + 0x50) -
          *(double *)(lVar2 + 0x80) * *(double *)(lVar2 + 0x40)) * dVar10;
  *(double *)(p + 0x130) = dVar7;
  lVar2 = *plVar1;
  dVar6 = (*(double *)(lVar2 + 0x80) * *(double *)(lVar2 + 0x10) -
          *(double *)(lVar2 + 0x70) * *(double *)(lVar2 + 0x20)) * dVar10;
  *(double *)(p + 0x138) = dVar6;
  lVar2 = *plVar1;
  dVar11 = (*(double *)(lVar2 + 0x40) * *(double *)(lVar2 + 0x20) -
           *(double *)(lVar2 + 0x50) * *(double *)(lVar2 + 0x10)) * dVar10;
  *(double *)(p + 0x140) = dVar11;
  lVar2 = *plVar1;
  dVar5 = (*(double *)(lVar2 + 0x78) * *(double *)(lVar2 + 0x40) -
          *(double *)(lVar2 + 0x70) * *(double *)(lVar2 + 0x48)) * dVar10;
  *(double *)(p + 0x148) = dVar5;
  lVar2 = *plVar1;
  dVar12 = (*(double *)(lVar2 + 0x70) * *(double *)(lVar2 + 0x18) -
           *(double *)(lVar2 + 0x78) * *(double *)(lVar2 + 0x10)) * dVar10;
  *(double *)(p + 0x150) = dVar12;
  lVar2 = *plVar1;
  dVar10 = (*(double *)(lVar2 + 0x48) * *(double *)(lVar2 + 0x10) -
           *(double *)(lVar2 + 0x40) * *(double *)(lVar2 + 0x18)) * dVar10;
  *(double *)(p + 0x158) = dVar10;
  pdVar3 = (double *)*plVar1;
  *(double *)(p + 0x160) = dVar8 * pdVar3[6] + dVar9 * *pdVar3 + dVar4 * pdVar3[0xc];
  lVar2 = *plVar1;
  *(double *)(p + 0x168) =
       dVar8 * *(double *)(lVar2 + 0x38) + dVar9 * *(double *)(lVar2 + 8) +
       dVar4 * *(double *)(lVar2 + 0x68);
  pdVar3 = (double *)*plVar1;
  *(double *)(p + 0x170) = dVar6 * pdVar3[6] + dVar7 * *pdVar3 + dVar11 * pdVar3[0xc];
  lVar2 = *plVar1;
  *(double *)(p + 0x178) =
       dVar6 * *(double *)(lVar2 + 0x38) + dVar7 * *(double *)(lVar2 + 8) +
       dVar11 * *(double *)(lVar2 + 0x68);
  pdVar3 = (double *)*plVar1;
  *(double *)(p + 0x180) = dVar12 * pdVar3[6] + dVar5 * *pdVar3 + dVar10 * pdVar3[0xc];
  lVar2 = *plVar1;
  *(double *)(p + 0x188) =
       dVar12 * *(double *)(lVar2 + 0x38) + dVar5 * *(double *)(lVar2 + 8) +
       dVar10 * *(double *)(lVar2 + 0x68);
  return;
}
void SatchOctave_27f0610(longlong p,uint rate)
{
  uint64_t *puVar1;
  ulonglong uVar2;
  double dVar8;
  double dVar9;
  double dVar27;
  double dVar28;
  double dVar29;
  double dVar30;
  double dVar31;
  double *pdVar32;
  double *pdVar33;
  longlong lVar34;
  longlong lVar35;
  ulonglong uVar36;
  uint8_t (*pauVar37) [16];
  ulonglong uVar38;
  longlong lVar39;
  longlong lVar40;
  longlong lVar41;
  longlong lVar42;
  longlong lVar43;
  puVar1 = *(uint64_t **)(p + 0x98);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
  puVar1[10] = 0;
  puVar1[0xb] = 0;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0;
  puVar1[0x10] = 0;
  puVar1[0x11] = 0;
  puVar1[0x12] = 0;
  puVar1[0x13] = 0;
  puVar1[0x14] = 0;
  puVar1[0x15] = 0;
  puVar1[0x16] = 0;
  puVar1[0x17] = 0;
  puVar1[0x18] = 0;
  puVar1[0x19] = 0;
  puVar1[0x1a] = 0;
  puVar1[0x1b] = 0;
  puVar1[0x1c] = 0;
  puVar1[0x1d] = 0;
  puVar1[0x1e] = 0;
  puVar1[0x1f] = 0;
  puVar1[0x20] = 0;
  puVar1[0x21] = 0;
  puVar1[0x22] = 0;
  puVar1[0x23] = 0;
  puVar1[0x24] = 0;
  puVar1[0x25] = 0;
  puVar1[0x26] = 0;
  puVar1[0x27] = 0;
  puVar1[0x28] = 0;
  puVar1[0x29] = 0;
  puVar1[0x2a] = 0;
  puVar1[0x2b] = 0;
  puVar1[0x2c] = 0;
  puVar1[0x2d] = 0;
  puVar1[0x2e] = 0;
  puVar1[0x2f] = 0;
  puVar1[0x30] = 0;
  puVar1[0x31] = 0;
  puVar1[0x32] = 0;
  puVar1[0x33] = 0;
  puVar1[0x34] = 0;
  puVar1[0x35] = 0;
  puVar1[0x36] = 0;
  puVar1[0x37] = 0;
  dVar8 = (double)(rate + rate);
  **(double **)(p + 0x98) = dVar8;
  *(double *)(*(longlong *)(p + 0x98) + 0x48) = dVar8;
  *(double *)(*(longlong *)(p + 0x98) + 0x90) = dVar8;
  *(double *)(*(longlong *)(p + 0x98) + 0xd8) = dVar8;
  *(double *)(*(longlong *)(p + 0x98) + 0x120) = dVar8;
  *(double *)(*(longlong *)(p + 0x98) + 0x168) = dVar8;
  *(double *)(*(longlong *)(p + 0x98) + 0x1b0) = dVar8;
  uVar36 = *(ulonglong *)p;
  uVar38 = *(ulonglong *)(p + 0xa0);
  uVar2 = *(ulonglong *)(p + 0x98);
  if (((uVar36 + 0x1b8 < uVar38) || (uVar38 + 0x1b8 < uVar36)) &&
     ((uVar2 + 0x1b8 < uVar38 || (uVar38 + 0x1b8 < uVar2)))) {
    lVar40 = uVar2 - uVar36;
    pdVar32 = (double *)(uVar36 + 0x10);
    lVar35 = uVar38 - uVar36;
    lVar34 = 7;
    do {
      pdVar33 = (double *)(lVar40 + -0x10 + (longlong)pdVar32);
      dVar27 = *(double *)(lVar40 + (longlong)pdVar32);
      dVar9 = ((double *)(lVar40 + (longlong)pdVar32))[1];
      dVar8 = pdVar33[1] - pdVar32[-1];
      dVar28 = *pdVar32;
      dVar29 = pdVar32[1];
      {const double packHi=dVar8,packLo=*pdVar33 - pdVar32[-2];auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar35 + -0x10 + (longlong)pdVar32)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar33 = (double *)(lVar40 + 0x10 + (longlong)pdVar32);
      dVar30 = *pdVar33;
      dVar8 = pdVar33[1];
      dVar9 = dVar9 - dVar29;
      dVar29 = pdVar32[2];
      dVar31 = pdVar32[3];
      {const double packHi=dVar9,packLo=dVar27 - dVar28;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar35 + (longlong)pdVar32)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar33 = (double *)(lVar40 + 0x20 + (longlong)pdVar32);
      dVar27 = *pdVar33;
      dVar9 = pdVar33[1];
      dVar8 = dVar8 - dVar31;
      dVar28 = pdVar32[4];
      dVar31 = pdVar32[5];
      {const double packHi=dVar8,packLo=dVar30 - dVar29;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar35 + 0x10 + (longlong)pdVar32)));packDst[0]=packLo;packDst[1]=packHi;}
      dVar9 = dVar9 - dVar31;
      {const double packHi=dVar9,packLo=dVar27 - dVar28;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar35 + 0x20 + (longlong)pdVar32)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar32 = pdVar32 + 8;
      lVar34 = lVar34 + -1;
    } while (lVar34 != 0);
  }
  else {
    pdVar32 = (double *)(uVar36 + 8);
    lVar34 = uVar2 - uVar36;
    lVar35 = uVar38 - uVar36;
    lVar40 = 0xe;
    do {
      *(double *)(lVar35 + -8 + (longlong)pdVar32) =
           *(double *)(lVar34 + -8 + (longlong)pdVar32) - pdVar32[-1];
      *(double *)(lVar35 + (longlong)pdVar32) = *(double *)(lVar34 + (longlong)pdVar32) - *pdVar32;
      *(double *)(lVar35 + 8 + (longlong)pdVar32) =
           *(double *)(lVar34 + 8 + (longlong)pdVar32) - pdVar32[1];
      *(double *)(lVar35 + 0x10 + (longlong)pdVar32) =
           *(double *)(lVar34 + 0x10 + (longlong)pdVar32) - pdVar32[2];
      pdVar32 = pdVar32 + 4;
      lVar40 = lVar40 + -1;
    } while (lVar40 != 0);
  }
  SatchOctave_2784200((longlong *)(p + 0xa0));
  puVar1 = *(uint64_t **)(p + 0x30);
  lVar35 = 0;
  lVar34 = 0;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
  puVar1[10] = 0;
  puVar1[0xb] = 0;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0;
  puVar1[0x10] = 0;
  puVar1[0x11] = 0;
  puVar1[0x12] = 0;
  puVar1[0x13] = 0;
  puVar1[0x14] = 0;
  puVar1[0x15] = 0;
  puVar1[0x16] = 0;
  puVar1[0x17] = 0;
  puVar1[0x18] = 0;
  puVar1[0x19] = 0;
  puVar1[0x1a] = 0;
  puVar1[0x1b] = 0;
  do {
    lVar40 = *(longlong *)(p + 0x30);
    lVar39 = 0;
    lVar41 = lVar35;
    lVar43 = 7;
    do {
      lVar42 = lVar43;
      lVar43 = *(longlong *)(p + 0x10);
      dVar8 = *(double *)(lVar41 + *(longlong *)(p + 0xa0));
      lVar41 = lVar41 + 8;
      pdVar32 = (double *)(lVar39 + lVar43);
      dVar9 = dVar8 * pdVar32[1] + ((double *)(lVar34 + lVar40))[1];
      {const double packHi=dVar9,packLo=dVar8 * *pdVar32 + *(double *)(lVar34 + lVar40);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + lVar40)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar32 = (double *)(lVar39 + 0x10 + lVar43);
      lVar39 = lVar39 + 0x20;
      pdVar33 = (double *)(lVar34 + 0x10 + lVar40);
      dVar9 = pdVar32[1] * dVar8 + pdVar33[1];
      {const double packHi=dVar9,packLo=*pdVar32 * dVar8 + *pdVar33;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + 0x10 + lVar40)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar43 = lVar42 + -1;
    } while (lVar43 != 0);
    lVar34 = lVar34 + 0x20;
    lVar35 = lVar35 + 0x40;
  } while (lVar34 < 0xe0);
  uVar36 = (ulonglong)((int)lVar42 + 0x17);
  lVar34 = 0x40;
  do {
    lVar35 = lVar34 + 8;
    *(uint64_t *)((uVar36 - 0x18) + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + -0x48 + lVar35);
    *(uint64_t *)((uVar36 - 0x10) + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + -0x28 + lVar35);
    *(uint64_t *)((uVar36 - 8) + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(lVar34 + *(longlong *)(p + 0x30));
    *(uint64_t *)(uVar36 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0x18 + lVar35);
    *(uint64_t *)(uVar36 + 8 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0x38 + lVar35);
    *(uint64_t *)(uVar36 + 0x10 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0x58 + lVar35);
    *(uint64_t *)(uVar36 + 0x18 + *(longlong *)(p + 0x38)) =
         *(uint64_t *)(*(longlong *)(p + 0x30) + 0x78 + lVar35);
    uVar36 = uVar36 + 0x40;
    lVar34 = lVar35;
  } while ((longlong)uVar36 < 0xd8);
  uVar36 = *(ulonglong *)(p + 0xa8);
  uVar38 = *(ulonglong *)(p + 0x98);
  uVar2 = *(ulonglong *)p;
  if (((uVar38 + 0x1b8 < uVar36) || (uVar36 + 0x1b8 < uVar38)) &&
     ((uVar2 + 0x1b8 < uVar36 || (uVar36 + 0x1b8 < uVar2)))) {
    lVar40 = uVar2 - uVar38;
    pdVar32 = (double *)(uVar38 + 0x10);
    lVar34 = uVar36 - uVar38;
    lVar35 = 7;
    do {
      pdVar33 = (double *)(lVar40 + -0x10 + (longlong)pdVar32);
      dVar27 = *(double *)(lVar40 + (longlong)pdVar32);
      dVar9 = ((double *)(lVar40 + (longlong)pdVar32))[1];
      dVar8 = pdVar33[1] + pdVar32[-1];
      dVar28 = *pdVar32;
      dVar29 = pdVar32[1];
      {const double packHi=dVar8,packLo=*pdVar33 + pdVar32[-2];auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + -0x10 + (longlong)pdVar32)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar33 = (double *)(lVar40 + 0x10 + (longlong)pdVar32);
      dVar30 = *pdVar33;
      dVar8 = pdVar33[1];
      dVar9 = dVar9 + dVar29;
      dVar29 = pdVar32[2];
      dVar31 = pdVar32[3];
      {const double packHi=dVar9,packLo=dVar27 + dVar28;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + (longlong)pdVar32)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar33 = (double *)(lVar40 + 0x20 + (longlong)pdVar32);
      dVar27 = *pdVar33;
      dVar9 = pdVar33[1];
      dVar8 = dVar8 + dVar31;
      dVar28 = pdVar32[4];
      dVar31 = pdVar32[5];
      {const double packHi=dVar8,packLo=dVar30 + dVar29;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + 0x10 + (longlong)pdVar32)));packDst[0]=packLo;packDst[1]=packHi;}
      dVar9 = dVar9 + dVar31;
      {const double packHi=dVar9,packLo=dVar27 + dVar28;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + 0x20 + (longlong)pdVar32)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar32 = pdVar32 + 8;
      lVar35 = lVar35 + -1;
    } while (lVar35 != 0);
  }
  else {
    pdVar32 = (double *)(uVar38 + 8);
    lVar34 = uVar2 - uVar38;
    lVar35 = uVar36 - uVar38;
    lVar40 = 0xe;
    do {
      *(double *)(lVar35 + -8 + (longlong)pdVar32) =
           *(double *)(lVar34 + -8 + (longlong)pdVar32) + pdVar32[-1];
      *(double *)((longlong)pdVar32 + lVar35) = *(double *)((longlong)pdVar32 + lVar34) + *pdVar32;
      *(double *)(lVar35 + 8 + (longlong)pdVar32) =
           *(double *)(lVar34 + 8 + (longlong)pdVar32) + pdVar32[1];
      *(double *)((longlong)pdVar32 + lVar35 + 0x10) =
           *(double *)((longlong)pdVar32 + lVar34 + 0x10) + pdVar32[2];
      pdVar32 = pdVar32 + 4;
      lVar40 = lVar40 + -1;
    } while (lVar40 != 0);
  }
  puVar1 = *(uint64_t **)(p + 0x40);
  lVar34 = 0;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
  puVar1[10] = 0;
  puVar1[0xb] = 0;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0;
  puVar1[0x10] = 0;
  puVar1[0x11] = 0;
  puVar1[0x12] = 0;
  puVar1[0x13] = 0;
  puVar1[0x14] = 0;
  puVar1[0x15] = 0;
  puVar1[0x16] = 0;
  puVar1[0x17] = 0;
  puVar1[0x18] = 0;
  puVar1[0x19] = 0;
  puVar1[0x1a] = 0;
  puVar1[0x1b] = 0;
  puVar1[0x1c] = 0;
  puVar1[0x1d] = 0;
  puVar1[0x1e] = 0;
  puVar1[0x1f] = 0;
  puVar1[0x20] = 0;
  puVar1[0x21] = 0;
  puVar1[0x22] = 0;
  puVar1[0x23] = 0;
  puVar1[0x24] = 0;
  puVar1[0x25] = 0;
  puVar1[0x26] = 0;
  puVar1[0x27] = 0;
  puVar1[0x28] = 0;
  puVar1[0x29] = 0;
  puVar1[0x2a] = 0;
  puVar1[0x2b] = 0;
  puVar1[0x2c] = 0;
  puVar1[0x2d] = 0;
  puVar1[0x2e] = 0;
  puVar1[0x2f] = 0;
  puVar1[0x30] = 0;
  puVar1[0x31] = 0;
  puVar1[0x32] = 0;
  puVar1[0x33] = 0;
  puVar1[0x34] = 0;
  puVar1[0x35] = 0;
  puVar1[0x36] = 0;
  puVar1[0x37] = 0;
  do {
    lVar35 = *(longlong *)(p + 0x40);
    lVar41 = 0;
    lVar43 = 7;
    lVar40 = lVar34;
    do {
      lVar39 = *(longlong *)(p + 0xa8);
      dVar8 = *(double *)(lVar40 + *(longlong *)(p + 0xa0));
      lVar40 = lVar40 + 8;
      dVar9 = dVar8 * ((double *)(lVar41 + lVar39))[1] + ((double *)(lVar34 + lVar35))[1];
      {const double packHi=dVar9,packLo=dVar8 * *(double *)(lVar41 + lVar39) + *(double *)(lVar34 + lVar35);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + lVar35)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar32 = (double *)(lVar41 + 0x10 + lVar39);
      pdVar33 = (double *)(lVar34 + 0x10 + lVar35);
      dVar9 = dVar8 * pdVar32[1] + pdVar33[1];
      {const double packHi=dVar9,packLo=dVar8 * *pdVar32 + *pdVar33;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + 0x10 + lVar35)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar32 = (double *)(lVar41 + 0x20 + lVar39);
      pdVar33 = (double *)(lVar34 + 0x20 + lVar35);
      dVar9 = dVar8 * pdVar32[1] + pdVar33[1];
      {const double packHi=dVar9,packLo=dVar8 * *pdVar32 + *pdVar33;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + 0x20 + lVar35)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar32 = (double *)(lVar41 + 0x30 + lVar39);
      lVar41 = lVar41 + 0x40;
      pdVar33 = (double *)(lVar34 + 0x30 + lVar35);
      dVar9 = pdVar32[1] * dVar8 + pdVar33[1];
      {const double packHi=dVar9,packLo=*pdVar32 * dVar8 + *pdVar33;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + 0x30 + lVar35)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar43 = lVar43 + -1;
    } while (lVar43 != 0);
    lVar34 = lVar34 + 0x40;
  } while (lVar34 < 0x1c0);
  puVar1 = *(uint64_t **)(p + 0x48);
  lVar35 = 0;
  lVar34 = 0;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
  puVar1[10] = 0;
  puVar1[0xb] = 0;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0;
  puVar1[0x10] = 0;
  puVar1[0x11] = 0;
  puVar1[0x12] = 0;
  puVar1[0x13] = 0;
  puVar1[0x14] = 0;
  puVar1[0x15] = 0;
  puVar1[0x16] = 0;
  puVar1[0x17] = 0;
  puVar1[0x18] = 0;
  puVar1[0x19] = 0;
  puVar1[0x1a] = 0;
  puVar1[0x1b] = 0;
  do {
    lVar40 = *(longlong *)(p + 0x48);
    lVar43 = 0;
    lVar39 = 7;
    lVar41 = lVar35;
    do {
      lVar42 = *(longlong *)(p + 8);
      dVar8 = *(double *)(lVar41 + *(longlong *)(p + 0xa0));
      lVar41 = lVar41 + 8;
      pdVar32 = (double *)(lVar43 + lVar42);
      dVar9 = dVar8 * pdVar32[1] + ((double *)(lVar34 + lVar40))[1];
      {const double packHi=dVar9,packLo=dVar8 * *pdVar32 + *(double *)(lVar34 + lVar40);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + lVar40)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar32 = (double *)(lVar43 + 0x10 + lVar42);
      lVar43 = lVar43 + 0x20;
      pdVar33 = (double *)(lVar34 + 0x10 + lVar40);
      dVar9 = pdVar32[1] * dVar8 + pdVar33[1];
      {const double packHi=dVar9,packLo=*pdVar32 * dVar8 + *pdVar33;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar34 + 0x10 + lVar40)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar39 = lVar39 + -1;
    } while (lVar39 != 0);
    lVar34 = lVar34 + 0x20;
    lVar35 = lVar35 + 0x40;
  } while (lVar34 < 0xe0);
  puVar1 = *(uint64_t **)(p + 0x50);
  lVar34 = 0;
  lVar35 = 0;
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[4] = 0;
  puVar1[5] = 0;
  puVar1[6] = 0;
  puVar1[7] = 0;
  puVar1[8] = 0;
  puVar1[9] = 0;
  puVar1[10] = 0;
  puVar1[0xb] = 0;
  pauVar37 = *(uint8_t (**) [16])(p + 0x50);
  do {
    lVar43 = 0;
    lVar40 = lVar34;
    lVar41 = 7;
    do {
      lVar39 = lVar41;
      lVar41 = *(longlong *)(p + 0x30);
      dVar8 = *(double *)(lVar40 + *(longlong *)(p + 0x18));
      lVar40 = lVar40 + 8;
      pdVar32 = (double *)(lVar43 + lVar41);
      dVar9 = dVar8 * pdVar32[1] + *(double *)((longlong)(*pauVar37 + lVar35) + 8);
      {const double packHi=dVar9,packLo=dVar8 * *pdVar32 + *(double *)(*pauVar37 + lVar35);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(*pauVar37 + lVar35)));packDst[0]=packLo;packDst[1]=packHi;}
      pdVar32 = (double *)(lVar43 + 0x10 + lVar41);
      lVar43 = lVar43 + 0x20;
      dVar9 = pdVar32[1] * dVar8 + *(double *)((longlong)(pauVar37[1] + lVar35) + 8);
      {const double packHi=dVar9,packLo=*pdVar32 * dVar8 + *(double *)(pauVar37[1] + lVar35);auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(pauVar37[1] + lVar35)));packDst[0]=packLo;packDst[1]=packHi;}
      lVar41 = lVar39 + -1;
    } while (lVar41 != 0);
    pauVar37 = *(uint8_t (**) [16])(p + 0x50);
    lVar35 = lVar35 + 0x20;
    lVar34 = lVar34 + 0x40;
  } while (lVar35 < 0x60);
  pdVar32 = *(double **)(p + 0x28);
  uVar36 = (ulonglong)((int)lVar39 + 7);
  if (((uint8_t (*) [16])(pdVar32 + 0xb) < pauVar37) || (uVar38 = 0, ha(pauVar37[5] + 8) < ha(pdVar32)))
  {
    dVar8 = pdVar32[1] + *(double *)(*pauVar37 + 8);
    {const double packHi=dVar8,packLo=*pdVar32 + *(double *)*pauVar37;auto*packDst=reinterpret_cast<double*>(&(*pauVar37));packDst[0]=packLo;packDst[1]=packHi;}
    dVar8 = pdVar32[3] + *(double *)(pauVar37[1] + 8);
    {const double packHi=dVar8,packLo=pdVar32[2] + *(double *)pauVar37[1];auto*packDst=reinterpret_cast<double*>(&(pauVar37[1]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar8 = pdVar32[5] + *(double *)(pauVar37[2] + 8);
    {const double packHi=dVar8,packLo=pdVar32[4] + *(double *)pauVar37[2];auto*packDst=reinterpret_cast<double*>(&(pauVar37[2]));packDst[0]=packLo;packDst[1]=packHi;}
    dVar8 = pdVar32[7] + *(double *)(pauVar37[3] + 8);
    {const double packHi=dVar8,packLo=pdVar32[6] + *(double *)pauVar37[3];auto*packDst=reinterpret_cast<double*>(&(pauVar37[3]));packDst[0]=packLo;packDst[1]=packHi;}
    uVar38 = uVar36;
  }
  lVar40 = (longlong)pdVar32 - (longlong)pauVar37;
  pdVar33 = (double *)(*pauVar37 + uVar38 * 8 + 8);
  lVar41 = ((uVar36 - uVar38) >> 2) + 1;
  lVar34 = uVar38 + lVar41 * 4;
  lVar35 = lVar41;
  do {
    pdVar33[-1] = *(double *)(lVar40 + -8 + (longlong)pdVar33) + pdVar33[-1];
    *pdVar33 = *(double *)(lVar40 + (longlong)pdVar33) + *pdVar33;
    pdVar33[1] = *(double *)(lVar40 + 8 + (longlong)pdVar33) + pdVar33[1];
    pdVar33[2] = *(double *)(lVar40 + 0x10 + (longlong)pdVar33) + pdVar33[2];
    pdVar33 = pdVar33 + 4;
    lVar35 = lVar35 + -1;
  } while (lVar35 != 0);
  if (lVar34 < 0xc) {
    pdVar33 = (double *)(pauVar37[lVar41 * 2] + uVar38 * 8);
    lVar34 = 0xc - lVar34;
    do {
      *pdVar33 = *(double *)((longlong)pdVar33 + ((longlong)pdVar32 - (longlong)pauVar37)) +
                 *pdVar33;
      pdVar33 = pdVar33 + 1;
      lVar34 = lVar34 + -1;
    } while (lVar34 != 0);
  }
  return;
}
void SatchOctave_27f0fa0(longlong p,uint rate)
{
  double dVar1;
  double *pdVar2;
  double *pdVar3;
  double *pdVar4;
  uint64_t *puVar5;
  double dVar11;
  double dVar12;
  uint64_t uVar13;
  double dVar14;
  longlong lVar15;
  longlong lVar16;
  longlong lVar17;
  longlong lVar18;
  uint8_t (*pauVar19) [16];
  longlong lVar20;
  pdVar2 = *(double **)p;
  pdVar3 = *(double **)(p + 0x40);
  dVar11 = _DAT_183650d00 / (rate + rate);
  *pdVar3 = dVar11 * *pdVar2;
  pdVar3[1] = dVar11 * pdVar2[1];
  pdVar3[2] = dVar11 * pdVar2[2];
  pdVar3[3] = dVar11 * pdVar2[3];
  pdVar2 = *(double **)(p + 8);
  pdVar3 = *(double **)(p + 0x48);
  *pdVar3 = dVar11 * *pdVar2;
  pdVar3[1] = dVar11 * pdVar2[1];
  pdVar3[2] = dVar11 * pdVar2[2];
  pdVar3[3] = dVar11 * pdVar2[3];
  pdVar2 = *(double **)(p + 0x40);
  pdVar3 = *(double **)(p + 0x30);
  pdVar4 = *(double **)(p + 0x38);
  *pdVar4 = *pdVar3 - *pdVar2;
  pdVar4[1] = pdVar3[1] - pdVar2[1];
  pdVar4[2] = pdVar3[2] - pdVar2[2];
  pdVar4[3] = pdVar3[3] - pdVar2[3];
  Black76Inverse2(ha(p + 0x38));
  puVar5 = *(uint64_t **)(p + 0x50);
  lVar20 = 0;
  lVar16 = 2;
  lVar15 = 0;
  lVar17 = 0;
  lVar18 = 2;
  *puVar5 = 0;
  puVar5[1] = 0;
  pauVar19 = *(uint8_t (**) [16])(p + 0x50);
  dVar11 = *(double *)*pauVar19;
  dVar12 = *(double *)(*pauVar19 + 8);
  do {
    dVar1 = *(double *)(*(longlong *)(p + 0x10) + lVar15);
    lVar15 = lVar15 + 8;
    pdVar2 = (double *)(lVar17 + *(longlong *)(p + 0x38));
    lVar17 = lVar17 + 0x10;
    dVar11 = dVar11 + *pdVar2 * dVar1;
    dVar12 = dVar12 + pdVar2[1] * dVar1;
    {const double packHi=dVar12,packLo=dVar11;auto*packDst=reinterpret_cast<double*>(&(*pauVar19));packDst[0]=packLo;packDst[1]=packHi;}
    lVar18 = lVar18 + -1;
  } while (lVar18 != 0);
  pdVar2 = *(double **)(p + 0x30);
  lVar15 = 0;
  pdVar3 = *(double **)(p + 0x40);
  *pdVar3 = *pdVar2 + *pdVar3;
  pdVar3[1] = pdVar2[1] + pdVar3[1];
  pdVar3[2] = pdVar2[2] + pdVar3[2];
  pdVar3[3] = pdVar2[3] + pdVar3[3];
  puVar5 = *(uint64_t **)p;
  *puVar5 = 0;
  puVar5[1] = 0;
  puVar5[2] = 0;
  puVar5[3] = 0;
  do {
    lVar17 = 0;
    pauVar19 = (uint8_t (*) [16])(*(longlong *)p + lVar15);
    lVar18 = 2;
    dVar11 = *(double *)*pauVar19;
    dVar12 = *(double *)(*pauVar19 + 8);
    do {
      dVar1 = *(double *)(*(longlong *)(p + 0x40) + lVar15);
      lVar15 = lVar15 + 8;
      pdVar2 = (double *)(lVar17 + *(longlong *)(p + 0x38));
      lVar17 = lVar17 + 0x10;
      dVar11 = dVar11 + *pdVar2 * dVar1;
      dVar12 = dVar12 + pdVar2[1] * dVar1;
      {const double packHi=dVar12,packLo=dVar11;auto*packDst=reinterpret_cast<double*>(&(*pauVar19));packDst[0]=packLo;packDst[1]=packHi;}
      dVar14 = _UNK_183fc4ad8;
      dVar1 = _DAT_183fc4ad0;
      lVar18 = lVar18 + -1;
    } while (lVar18 != 0);
  } while (lVar15 < 0x20);
  lVar15 = *(longlong *)(p + 0x38);
  lVar17 = 0;
  do {
    pdVar2 = (double *)(lVar15 + lVar17 * 8);
    dVar11 = pdVar2[1] * dVar14;
    {const double packHi=dVar11,packLo=*pdVar2 * dVar1;auto*packDst=reinterpret_cast<double*>(&(*(uint8_t (*) [16])(lVar15 + lVar17 * 8)));packDst[0]=packLo;packDst[1]=packHi;}
    lVar17 = lVar17 + 2;
  } while (lVar17 < 4);
  puVar5 = *(uint64_t **)(p + 8);
  lVar15 = 0;
  *puVar5 = 0;
  puVar5[1] = 0;
  puVar5[2] = 0;
  puVar5[3] = 0;
  do {
    lVar17 = 0;
    pauVar19 = (uint8_t (*) [16])(*(longlong *)(p + 8) + lVar15);
    lVar18 = 2;
    dVar11 = *(double *)*pauVar19;
    dVar12 = *(double *)(*pauVar19 + 8);
    do {
      dVar1 = *(double *)(lVar15 + *(longlong *)(p + 0x38));
      lVar15 = lVar15 + 8;
      pdVar2 = (double *)(lVar17 + *(longlong *)(p + 0x48));
      lVar17 = lVar17 + 0x10;
      dVar11 = dVar11 + *pdVar2 * dVar1;
      dVar12 = dVar12 + pdVar2[1] * dVar1;
      {const double packHi=dVar12,packLo=dVar11;auto*packDst=reinterpret_cast<double*>(&(*pauVar19));packDst[0]=packLo;packDst[1]=packHi;}
      lVar18 = lVar18 + -1;
    } while (lVar18 != 0);
  } while (lVar15 < 0x20);
  lVar15 = 0;
  puVar5 = *(uint64_t **)(p + 0x10);
  uVar13 = (*(uint64_t **)(p + 0x50))[1];
  *puVar5 = **(uint64_t **)(p + 0x50);
  puVar5[1] = uVar13;
  puVar5 = *(uint64_t **)(p + 0x58);
  *puVar5 = 0;
  puVar5[1] = 0;
  pauVar19 = *(uint8_t (**) [16])(p + 0x58);
  dVar11 = *(double *)*pauVar19;
  dVar12 = *(double *)(*pauVar19 + 8);
  do {
    dVar1 = *(double *)(lVar20 + *(longlong *)(p + 0x50));
    lVar20 = lVar20 + 8;
    pdVar2 = (double *)(lVar15 + *(longlong *)(p + 0x48));
    lVar15 = lVar15 + 0x10;
    dVar11 = dVar11 + *pdVar2 * dVar1;
    dVar12 = dVar12 + pdVar2[1] * dVar1;
    {const double packHi=dVar12,packLo=dVar11;auto*packDst=reinterpret_cast<double*>(&(*pauVar19));packDst[0]=packLo;packDst[1]=packHi;}
    lVar16 = lVar16 + -1;
  } while (lVar16 != 0);
  pdVar2 = *(double **)(p + 0x18);
  pdVar3 = *(double **)(p + 0x58);
  *pdVar2 = *pdVar2 + *pdVar3;
  pdVar2[1] = pdVar3[1] + pdVar2[1];
  return;
}
void SatchOctave_27f3ee0(longlong p,double *input)
{
alignas(32)std::array<unsigned char,72>nativeStack{};

  double *pdVar1;
  double bound3;
  double bound0;
  double bound5;
auto&dStack_28=*reinterpret_cast<double*>(nativeStack.data()+0);
auto&dStack_20=*reinterpret_cast<double*>(nativeStack.data()+8);
auto&dStack_18=*reinterpret_cast<double*>(nativeStack.data()+16);
  bound5 = _UNK_18401d248;
  bound0 = _DAT_18401d240;
  bound3 = _DAT_183650d00;
  *(double **)p = input;
  pdVar1 = (double *)**(longlong **)(p + 0x10);
  dStack_28 = *pdVar1;
  dStack_20 = pdVar1[1];
  dStack_18 = pdVar1[2];
  SatchOctave_27ee850(hp<double>(&dStack_28),ha(p),bound0,bound0,_DAT_183658c28,bound3,bound0,bound5,_DAT_183658c28,
                     bound3,bound0,bound5,_DAT_183658c28,bound3,0x32);
  *(double *)**(uint64_t **)(p + 0x10) = dStack_28;
  *(double *)(**(longlong **)(p + 0x10) + 8) = dStack_20;
  *(double *)(**(longlong **)(p + 0x10) + 0x10) = dStack_18;
  return;
}
void SatchOctave_27f3fb0(longlong p,double *input)
{
alignas(32)std::array<unsigned char,72>nativeStack{};

  double *pdVar1;
  double bound3;
  double bound0;
  double bound5;
auto&dStack_28=*reinterpret_cast<double*>(nativeStack.data()+0);
auto&dStack_20=*reinterpret_cast<double*>(nativeStack.data()+8);
auto&dStack_18=*reinterpret_cast<double*>(nativeStack.data()+16);
  bound5 = _UNK_18401d248;
  bound0 = _DAT_18401d240;
  bound3 = _DAT_183650d00;
  *(double **)p = input;
  pdVar1 = (double *)**(longlong **)(p + 0x18);
  dStack_28 = *pdVar1;
  dStack_20 = pdVar1[1];
  dStack_18 = pdVar1[2];
  SatchOctave_27eef30(hp<double>(&dStack_28),ha(p),bound0,bound0,_DAT_183658c28,bound3,bound0,bound5,_DAT_183658c28,
                      bound3,bound0,bound5,_DAT_183658c28,bound3,0x32);
  *(double *)**(uint64_t **)(p + 0x18) = dStack_28;
  *(double *)(**(longlong **)(p + 0x18) + 8) = dStack_20;
  *(double *)(**(longlong **)(p + 0x18) + 0x10) = dStack_18;
  return;
}
void SatchOctave_27ee330(longlong p)
{
  **(uint64_t **)(p + 200) = 0x3fe82c8894ab3e56;
  *(uint64_t *)(*(longlong *)(p + 200) + 8) = 0x3fe8c635d4d9a4c2;
  *(uint64_t *)(*(longlong *)(p + 200) + 0x10) = 0x3feaa6d80f403c9a;
  *(uint64_t *)(*(longlong *)(p + 200) + 0x18) = 0xc0088e87e4e00af1;
  *(uint64_t *)(*(longlong *)(p + 200) + 0x20) = 0x3fe9d4606e32556b;
  *(uint64_t *)(*(longlong *)(p + 200) + 0x28) = 0xc01193f5e3eb9367;
  *(uint64_t *)(*(longlong *)(p + 200) + 0x30) = 0xbff607c5c28d6de5;
  **(uint64_t **)(p + 0xd8) = 0x3fe82c889e806f81;
  *(uint64_t *)(*(longlong *)(p + 0xd8) + 8) = 0x3fbab96d8db098a2;
  *(uint64_t *)(*(longlong *)(p + 0xd8) + 0x10) = 0x3fbab9876f063777;
  **(uint64_t **)(p + 0xe0) = 0x3f36df3f9142c50e;
  *(uint64_t *)(*(longlong *)(p + 0xe0) + 8) = 0xbf36ae368309a238;
  *(uint64_t *)(*(longlong *)(p + 0xe0) + 0x10) = 0x3e9ac91b488c7a9b;
  *(uint64_t *)(*(longlong *)(p + 0xe0) + 0x18) = 0x3eff177c6d2961cd;
  *(uint64_t *)(*(longlong *)(p + 0xe0) + 0x20) = 0x3eff17cfd1bd9c1c;
  **(uint64_t **)(p + 0xd0) = 0x4022000000000000;
  *(uint64_t *)(*(longlong *)(p + 0xd0) + 8) = 0;
  **(uint64_t **)(p + 0x308) = 0x3fc85459523bec39;
  *(uint64_t *)(*(longlong *)(p + 0x308) + 8) = 0xc01c13277d517772;
  *(uint64_t *)(*(longlong *)(p + 0x308) + 0x10) = 0x3fb55befca81d4b5;
  *(uint64_t *)(*(longlong *)(p + 0x308) + 0x18) = 0x3f310e20c112e990;
  *(uint64_t *)(*(longlong *)(p + 0x308) + 0x20) = 0x3fe6fd8fc446212f;
  *(uint64_t *)(*(longlong *)(p + 0x308) + 0x28) = 0xc0088e87e4e039a2;
  *(uint64_t *)(*(longlong *)(p + 0x308) + 0x30) = 0x3fea0f3a74396564;
  **(uint64_t **)(p + 800) = 0x3f28e9e4db8cd473;
  *(uint64_t *)(*(longlong *)(p + 800) + 8) = 0xbf28e07caf6f15cf;
  *(uint64_t *)(*(longlong *)(p + 800) + 0x10) = 0x3e4c87a264352493;
  **(uint64_t **)(p + 0x318) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x318) + 8) = 0;
  *(uint64_t *)(*(longlong *)(p + 0x318) + 0x10) = 0;
  **(uint64_t **)(p + 0x310) = 0x4022000000000000;
  *(uint64_t *)(*(longlong *)(p + 0x310) + 8) = 0x3e9cdb57fff13c6e;
  *(uint64_t *)(*(longlong *)(p + 0x310) + 0x10) = 0x40088e87512081d3;
  **(uint64_t **)(p + 0x3c8) = 0xc01ed2b4633023a9;
  *(uint64_t *)(*(longlong *)(p + 0x3c8) + 8) = 0x3eebf9653f900000;
  return;
}
bool SatchOctave_27ee850(double *values,longlong context,double bound0,double bound1,double bound2,
                       double bound3,double bound4,double bound5,double bound6,double bound7,
                       double bound8,double bound9,double bound10,double bound11,int maximum)
{
alignas(32)std::array<unsigned char,456>nativeStack{};

  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  bool bVar6;
  bool bVar7;
  int iVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  uint uVar18;
  uint uVar19;
auto&dStack_1a8=*reinterpret_cast<double*>(nativeStack.data()+0);
auto&dStack_1a0=*reinterpret_cast<double*>(nativeStack.data()+8);
auto&dStack_198=*reinterpret_cast<double*>(nativeStack.data()+16);
auto&dStack_190=*reinterpret_cast<double*>(nativeStack.data()+24);
auto&dStack_188=*reinterpret_cast<double*>(nativeStack.data()+32);
auto&dStack_180=*reinterpret_cast<double*>(nativeStack.data()+40);
auto&dStack_178=*reinterpret_cast<double*>(nativeStack.data()+48);
auto&dStack_170=*reinterpret_cast<double*>(nativeStack.data()+56);
auto&dStack_168=*reinterpret_cast<double*>(nativeStack.data()+64);
auto&dStack_160=*reinterpret_cast<double*>(nativeStack.data()+72);
auto&dStack_158=*reinterpret_cast<double*>(nativeStack.data()+80);
auto&dStack_150=*reinterpret_cast<double*>(nativeStack.data()+88);
auto&dStack_148=*reinterpret_cast<double*>(nativeStack.data()+96);
auto&dStack_138=*reinterpret_cast<double*>(nativeStack.data()+112);
auto&dStack_130=*reinterpret_cast<double*>(nativeStack.data()+120);
auto&dStack_128=*reinterpret_cast<double*>(nativeStack.data()+128);
auto&dStack_120=*reinterpret_cast<double*>(nativeStack.data()+136);
auto&dStack_118=*reinterpret_cast<double*>(nativeStack.data()+144);
auto&dStack_110=*reinterpret_cast<double*>(nativeStack.data()+152);
auto&dStack_108=*reinterpret_cast<double*>(nativeStack.data()+160);
auto&dStack_100=*reinterpret_cast<double*>(nativeStack.data()+168);
auto&dStack_f8=*reinterpret_cast<double*>(nativeStack.data()+176);
auto&dStack_e8=*reinterpret_cast<double*>(nativeStack.data()+192);
auto&dStack_e0=*reinterpret_cast<double*>(nativeStack.data()+200);
auto&dStack_d8=*reinterpret_cast<double*>(nativeStack.data()+208);
  dVar10 = values[1];
  iVar8 = 0;
  dVar14 = values[2];
  dVar1 = *values;
  dVar15 = bound3 * bound3;
  dVar16 = bound7 * bound7;
  dVar17 = bound11 * bound11;
  if (0 < maximum) {
    uVar18 = (uint)_DAT_183650d50;
    uVar19 = (uint)((ulonglong)_DAT_183650d50 >> 0x20);
    dStack_160 = dVar1;
    dStack_158 = dVar10;
    dStack_150 = dVar14;
    do {
      dVar1 = dStack_160;
      dStack_188 = dStack_158;
      dStack_180 = dStack_150;
      dStack_168 = dStack_160;
      SatchOctave_27f12a0(ha(context),hp<double>(&dStack_160),hp<double>(&dStack_1a8),'\x01',hp<double>(&dStack_138));
      dVar11 = dStack_168;
      dVar13 = dStack_180;
      dVar12 = dStack_188;
      dVar9 = _DAT_183650cf8;
      iVar8 = iVar8 + 1;
      if (((hfDouble(CONCAT44((uint)(hfBits64(dStack_1a8) >> 0x20) & uVar19,
                             SUB84(dStack_1a8,0) & uVar18)) < bound0) &&
          (hfDouble(CONCAT44((uint)(hfBits64(dStack_1a0) >> 0x20) & uVar19,
                            SUB84(dStack_1a0,0) & uVar18)) < bound4)) &&
         (hfDouble(CONCAT44((uint)(hfBits64(dStack_198) >> 0x20) & uVar19,
                           SUB84(dStack_198,0) & uVar18)) < bound8)) {
LAB_1827eeecd:
        bVar7 = true;
        goto LAB_1827eeed3;
      }
      dStack_170 = _DAT_183650d00 /
                   ((dStack_118 * dStack_f8 - dStack_100 * dStack_110) * dStack_138 +
                    (dStack_108 * dStack_110 - dStack_120 * dStack_f8) * dStack_130 +
                   (dStack_120 * dStack_100 - dStack_108 * dStack_118) * dStack_128);
      dStack_190 = ((dStack_130 * dStack_f8 - dStack_128 * dStack_100) * dStack_1a0 +
                    (dStack_100 * dStack_110 - dStack_118 * dStack_f8) * dStack_1a8 +
                   (dStack_128 * dStack_118 - dStack_130 * dStack_110) * dStack_198) * dStack_170;
      dStack_178 = ((dStack_128 * dStack_108 - dStack_138 * dStack_f8) * dStack_1a0 +
                    (dStack_120 * dStack_f8 - dStack_108 * dStack_110) * dStack_1a8 +
                   (dStack_138 * dStack_110 - dStack_128 * dStack_120) * dStack_198) * dStack_170;
      dStack_170 = ((dStack_138 * dStack_100 - dStack_130 * dStack_108) * dStack_1a0 +
                    (dStack_108 * dStack_118 - dStack_120 * dStack_100) * dStack_1a8 +
                   (dStack_130 * dStack_120 - dStack_138 * dStack_118) * dStack_198) * dStack_170;
      dStack_148 = (dStack_1a8 * dStack_1a8 * dVar15 + dStack_1a0 * dStack_1a0 * dVar16 +
                   dStack_198 * dStack_198 * dVar17) * _DAT_183650cf8;
      uVar18 = (uint)_DAT_183650d50;
      uVar19 = (uint)((ulonglong)_DAT_183650d50 >> 0x20);
      dVar4 = (dStack_138 * dStack_1a8 * dVar15 + dStack_120 * dStack_1a0 * dVar16 +
              dStack_108 * dStack_198 * dVar17) * dStack_190;
      dVar2 = (dStack_130 * dStack_1a8 * dVar15 + dStack_118 * dStack_1a0 * dVar16 +
              dStack_100 * dStack_198 * dVar17) * dStack_178;
      dVar5 = (dStack_128 * dStack_1a8 * dVar15 + dStack_110 * dStack_1a0 * dVar16 +
              dStack_f8 * dStack_198 * dVar17) * dStack_170;
      dVar3 = _DAT_183650d00;
      do {
        dVar10 = dStack_178 * dVar3 + dVar12;
        dVar14 = dStack_170 * dVar3 + dVar13;
        dVar1 = dStack_190 * dVar3 + dVar11;
        dStack_e8 = dVar1;
        dStack_e0 = dVar10;
        dStack_d8 = dVar14;
        SatchOctave_27f12a0(ha(context),hp<double>(&dStack_e8),hp<double>(&dStack_1a8),'\0',hp<double>(&dStack_138));
        if (((hfDouble(CONCAT44((uint)(hfBits64(dStack_1a8) >> 0x20) & uVar19,
                               SUB84(dStack_1a8,0) & uVar18)) < bound0) &&
            (hfDouble(CONCAT44((uint)(hfBits64(dStack_1a0) >> 0x20) & uVar19,
                              SUB84(dStack_1a0,0) & uVar18)) < bound4)) &&
           (hfDouble(CONCAT44((uint)(hfBits64(dStack_198) >> 0x20) & uVar19,
                             SUB84(dStack_198,0) & uVar18)) < bound8)) {
          bVar7 = true;
LAB_1827eedd2:
          dVar11 = dVar1 - dVar11;
          dVar9 = hfDouble(CONCAT44((uint)(hfBits64(dVar1) >> 0x20) & uVar19,SUB84(dVar1,0) & uVar18
                                  )) * bound2;
          if (dVar9 <= bound1) {
            dVar9 = bound1;
          }
          if (dVar9 <= hfDouble(CONCAT44((uint)(hfBits64(dVar11) >> 0x20) & uVar19,
                                        SUB84(dVar11,0) & uVar18))) {
LAB_1827eee75:
            bVar6 = false;
          }
          else {
            dVar12 = dVar10 - dVar12;
            dVar9 = hfDouble(CONCAT44((uint)(hfBits64(dVar10) >> 0x20) & uVar19,
                                     SUB84(dVar10,0) & uVar18)) * bound6;
            if (dVar9 <= bound5) {
              dVar9 = bound5;
            }
            if (dVar9 <= hfDouble(CONCAT44((uint)(hfBits64(dVar12) >> 0x20) & uVar19,
                                          SUB84(dVar12,0) & uVar18))) goto LAB_1827eee75;
            dVar13 = dVar14 - dVar13;
            dVar9 = hfDouble(CONCAT44((uint)(hfBits64(dVar14) >> 0x20) & uVar19,
                                     SUB84(dVar14,0) & uVar18)) * bound10;
            if (dVar9 <= bound9) {
              dVar9 = bound9;
            }
            if (dVar9 <= hfDouble(CONCAT44((uint)(hfBits64(dVar13) >> 0x20) & uVar19,
                                          SUB84(dVar13,0) & uVar18))) goto LAB_1827eee75;
            bVar6 = true;
          }
          dStack_188 = dVar10;
          dStack_180 = dVar14;
          if ((bVar7) || (bVar6)) goto LAB_1827eeecd;
          break;
        }
        bVar7 = false;
        if ((dStack_1a8 * dStack_1a8 * dVar15 + dStack_1a0 * dStack_1a0 * dVar16 +
            dStack_198 * dStack_198 * dVar17) * dVar9 <=
            dVar3 * _DAT_183658c28 * (dVar2 + dVar4 + dVar5) + dStack_148) goto LAB_1827eedd2;
        dVar3 = dVar3 * dVar9;
      } while (_DAT_183658c28 <= dVar3);
      dStack_160 = dVar1;
      dStack_158 = dVar10;
      dStack_150 = dVar14;
    } while (iVar8 < maximum);
  }
  bVar7 = false;
  dStack_188 = dVar10;
  dStack_180 = dVar14;
LAB_1827eeed3:
  *values = dVar1;
  values[1] = dStack_188;
  values[2] = dStack_180;
  return bVar7;
}
bool SatchOctave_27eef30(double *values,longlong context,double bound0,double bound1,double bound2,
                        double bound3,double bound4,double bound5,double bound6,double bound7,
                        double bound8,double bound9,double bound10,double bound11,int maximum)
{
alignas(32)std::array<unsigned char,392>nativeStack{};

  double dVar1;
  double *pdVar2;
  double *pdVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  bool bVar7;
  double dVar8;
  double dVar9;
  bool bVar10;
  int iVar11;
  int iVar12;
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
  uint uVar29;
  uint uVar30;
  uint uVar31;
  uint uVar32;
auto&dStack_168=*reinterpret_cast<double*>(nativeStack.data()+0);
auto&dStack_160=*reinterpret_cast<double*>(nativeStack.data()+8);
auto&dStack_158=*reinterpret_cast<double*>(nativeStack.data()+16);
auto&dStack_150=*reinterpret_cast<double*>(nativeStack.data()+24);
auto&dStack_148=*reinterpret_cast<double*>(nativeStack.data()+32);
auto&dStack_140=*reinterpret_cast<double*>(nativeStack.data()+40);
auto&dStack_138=*reinterpret_cast<double*>(nativeStack.data()+48);
auto&dStack_128=*reinterpret_cast<double*>(nativeStack.data()+64);
auto&dStack_120=*reinterpret_cast<double*>(nativeStack.data()+72);
auto&dStack_118=*reinterpret_cast<double*>(nativeStack.data()+80);
auto&dStack_110=*reinterpret_cast<double*>(nativeStack.data()+88);
auto&dStack_108=*reinterpret_cast<double*>(nativeStack.data()+96);
auto&dStack_100=*reinterpret_cast<double*>(nativeStack.data()+104);
auto&dStack_f8=*reinterpret_cast<double*>(nativeStack.data()+112);
auto&dStack_f0=*reinterpret_cast<double*>(nativeStack.data()+120);
auto&dStack_e8=*reinterpret_cast<double*>(nativeStack.data()+128);
  iVar12 = 0;
  dVar19 = *values;
  dVar22 = values[1];
  dVar24 = values[2];
  dVar25 = bound3 * bound3;
  dVar26 = bound7 * bound7;
  dVar27 = bound11 * bound11;
  if (0 < maximum) {
    uVar29 = (uint)_DAT_183650d50;
    uVar30 = (uint)((ulonglong)_DAT_183650d50 >> 0x20);
    dStack_150 = dVar19;
    dStack_148 = dVar22;
    dStack_140 = dVar24;
    do {
      dVar23 = dStack_140;
      dVar21 = dStack_148;
      dVar9 = dStack_150;
      SatchOctave_27f2170(ha(context),hp<double>(&dStack_150),hp<double>(&dStack_168),'\x01',hp<double>(&dStack_128));
      dVar8 = _DAT_18401d128;
      dVar18 = _DAT_18401cdf0;
      iVar12 = iVar12 + 1;
      if (((hfDouble(CONCAT44((uint)(hfBits64(dStack_168) >> 0x20) & uVar30,
                             SUB84(dStack_168,0) & uVar29)) < bound0) &&
          (hfDouble(CONCAT44((uint)(hfBits64(dStack_160) >> 0x20) & uVar30,
                            SUB84(dStack_160,0) & uVar29)) < bound4)) &&
         (hfDouble(CONCAT44((uint)(hfBits64(dStack_158) >> 0x20) & uVar30,
                           SUB84(dStack_158,0) & uVar29)) < bound8)) {
        dVar19 = dVar9;
LAB_1827ef79b:
        bVar10 = true;
        goto LAB_1827ef7a1;
      }
      dVar15 = _DAT_183650d00 /
               ((dStack_108 * dStack_e8 - dStack_f0 * dStack_100) * dStack_128 +
                (dStack_f8 * dStack_100 - dStack_110 * dStack_e8) * dStack_120 +
               (dStack_110 * dStack_f0 - dStack_f8 * dStack_108) * dStack_118);
      dVar13 = ((dStack_120 * dStack_e8 - dStack_118 * dStack_f0) * dStack_160 +
                (dStack_f0 * dStack_100 - dStack_108 * dStack_e8) * dStack_168 +
               (dStack_118 * dStack_108 - dStack_120 * dStack_100) * dStack_158) * dVar15;
      dVar14 = ((dStack_118 * dStack_f8 - dStack_128 * dStack_e8) * dStack_160 +
                (dStack_110 * dStack_e8 - dStack_f8 * dStack_100) * dStack_168 +
               (dStack_128 * dStack_100 - dStack_118 * dStack_110) * dStack_158) * dVar15;
      pdVar2 = *(double **)context;
      pdVar3 = (double *)**(uint64_t **)(context + 8);
      dVar15 = ((dStack_128 * dStack_f0 - dStack_120 * dStack_f8) * dStack_160 +
                (dStack_f8 * dStack_108 - dStack_110 * dStack_f0) * dStack_168 +
               (dStack_120 * dStack_110 - dStack_128 * dStack_108) * dStack_158) * dVar15;
      dVar5 = (dStack_160 * dStack_160 * dVar26 + dStack_168 * dStack_168 * dVar25 +
              dStack_158 * dStack_158 * dVar27) * _DAT_183650cf8;
      dStack_138 = (dStack_120 * dStack_168 * dVar25 + dStack_108 * dStack_160 * dVar26 +
                   dStack_f0 * dStack_158 * dVar27) * dVar14 +
                   (dStack_110 * dStack_160 * dVar26 + dStack_128 * dStack_168 * dVar25 +
                   dStack_f8 * dStack_158 * dVar27) * dVar13 +
                   (dStack_118 * dStack_168 * dVar25 + dStack_100 * dStack_160 * dVar26 +
                   dStack_e8 * dStack_158 * dVar27) * dVar15;
      dVar6 = _DAT_183650d00;
      do {
        dVar22 = dVar6 * dVar14 + dVar21;
        dVar24 = dVar6 * dVar15 + dVar23;
        dVar19 = dVar6 * dVar13 + dVar9;
        dVar17 = pdVar3[5];
        dVar1 = pdVar3[6];
        dVar20 = pdVar3[4];
        dVar28 = pdVar2[1];
        dVar4 = dVar19 * pdVar3[8] + pdVar2[2] + dVar22 * pdVar3[9] + dVar24 * pdVar3[10];
        dVar16 = (dVar19 * *pdVar3 + *pdVar2 + dVar22 * pdVar3[1] + dVar24 * pdVar3[2]) *
                 _DAT_18401d130;
        if (dVar8 <= dVar16) {
          uVar31 = SUB84(_DAT_18401d1f8,0);
          uVar32 = (uint)(hfBits64(_DAT_18401d1f8) >> 0x20);
          dVar16 = (dVar16 - dVar8) * _DAT_18401d1f8 + _DAT_18401d1f8;
        }
        else {
          dVar16 = Black76Exp(dVar16);
          uVar31 = SUB84(_DAT_18401d1f8,0);
          uVar32 = (uint)(hfBits64(_DAT_18401d1f8) >> 0x20);
        }
        dVar17 = (dVar19 * dVar20 + dVar28 + dVar22 * dVar17 + dVar24 * dVar1) * _DAT_18401d130;
        if (dVar8 <= dVar17) {
          dVar17 = (dVar17 - dVar8) * hfDouble(CONCAT44(uVar32,uVar31)) +
                   hfDouble(CONCAT44(uVar32,uVar31));
        }
        else {
          dVar17 = Black76Exp(dVar17);
        }
        dVar1 = dVar16 * dVar18 - dVar18;
        dVar17 = dVar17 * dVar18 - dVar18;
        dVar20 = dVar4 - (double)*(float *)(context + 0x30);
        dVar28 = (double)*(float *)(context + 0x2c) * dVar20;
        if (0.0 <= dVar28) {
          iVar11 = (int)dVar28;
          if (iVar11 < *(int *)(context + 0x28)) {
            dStack_158 = (double)*(float *)(*(longlong *)(context + 0x40) + (longlong)iVar11 * 4);
            dStack_158 = ((double)*(float *)(*(longlong *)(context + 0x40) + 4 +
                                            (longlong)iVar11 * 4) - dStack_158) *
                         (dVar28 - (double)iVar11) + dStack_158;
          }
          else {
            dStack_158 = (dVar4 - (double)*(float *)(context + 0x34)) *
                         (double)*(float *)(context + 0x3c) +
                         (double)*(float *)(*(longlong *)(context + 0x40) +
                                           (longlong)*(int *)(context + 0x28) * 4);
          }
        }
        else {
          dStack_158 = (double)*(float *)(context + 0x38) * dVar20 +
                       (double)**(float **)(context + 0x40);
        }
        uVar29 = (uint)_DAT_183650d50;
        uVar30 = (uint)((ulonglong)_DAT_183650d50 >> 0x20);
        dStack_168 = (dVar1 * _DAT_18401d0c0 - dVar17) - dVar19;
        dStack_160 = (dVar17 * _DAT_18401d0d0 - dVar1) - dVar22;
        dStack_158 = dStack_158 - dVar24;
        if (((hfDouble(CONCAT44((uint)(hfBits64(dStack_168) >> 0x20) & uVar30,
                               SUB84(dStack_168,0) & uVar29)) < bound0) &&
            (hfDouble(CONCAT44((uint)(hfBits64(dStack_160) >> 0x20) & uVar30,
                              SUB84(dStack_160,0) & uVar29)) < bound4)) &&
           (hfDouble(CONCAT44((uint)(hfBits64(dStack_158) >> 0x20) & uVar30,
                             SUB84(dStack_158,0) & uVar29)) < bound8)) {
          bVar10 = true;
LAB_1827ef683:
          dVar18 = hfDouble(CONCAT44((uint)(hfBits64(dVar19) >> 0x20) & uVar30,
                                    SUB84(dVar19,0) & uVar29)) * bound2;
          if (dVar18 <= bound1) {
            dVar18 = bound1;
          }
          if (dVar18 <= hfDouble(CONCAT44((uint)(hfBits64(dVar19 - dVar9) >> 0x20) & uVar30,
                                         SUB84(dVar19 - dVar9,0) & uVar29))) {
LAB_1827ef73f:
            bVar7 = false;
          }
          else {
            dVar18 = hfDouble(CONCAT44((uint)(hfBits64(dVar22) >> 0x20) & uVar30,
                                      SUB84(dVar22,0) & uVar29)) * bound6;
            if (dVar18 <= bound5) {
              dVar18 = bound5;
            }
            if (dVar18 <= hfDouble(CONCAT44((uint)(hfBits64(dVar22 - dVar21) >> 0x20) & uVar30,
                                           SUB84(dVar22 - dVar21,0) & uVar29))) goto LAB_1827ef73f;
            dVar18 = hfDouble(CONCAT44((uint)(hfBits64(dVar24) >> 0x20) & uVar30,
                                      SUB84(dVar24,0) & uVar29)) * bound10;
            if (dVar18 <= bound9) {
              dVar18 = bound9;
            }
            if (dVar18 <= hfDouble(CONCAT44((uint)(hfBits64(dVar24 - dVar23) >> 0x20) & uVar30,
                                           SUB84(dVar24 - dVar23,0) & uVar29))) goto LAB_1827ef73f;
            bVar7 = true;
          }
          dVar21 = dVar22;
          dVar23 = dVar24;
          if ((bVar10) || (bVar7)) goto LAB_1827ef79b;
          break;
        }
        bVar10 = false;
        if ((dStack_160 * dStack_160 * dVar26 + dStack_168 * dStack_168 * dVar25 +
            dStack_158 * dStack_158 * dVar27) * _DAT_183650cf8 <=
            dVar6 * _DAT_183658c28 * dStack_138 + dVar5) goto LAB_1827ef683;
        dVar6 = dVar6 * _DAT_183650cf8;
      } while (_DAT_183658c28 <= dVar6);
      dStack_150 = dVar19;
      dStack_148 = dVar22;
      dStack_140 = dVar24;
    } while (iVar12 < maximum);
  }
  bVar10 = false;
  dVar21 = dVar22;
  dVar23 = dVar24;
LAB_1827ef7a1:
  *values = dVar19;
  values[1] = dVar21;
  values[2] = dVar23;
  return bVar10;
}
void SatchOctave_2784200(longlong *matrix)
{
alignas(32)std::array<unsigned char,280>nativeStack{};

  longlong lVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  longlong lVar8;
  double dVar9;
  int iVar10;
  ulonglong uVar11;
  longlong lVar12;
  longlong lVar13;
  longlong lVar14;
  int iVar15;
  longlong lVar16;
  longlong lVar17;
  int iVar18;
  longlong lVar19;
  int iVar20;
  ulonglong uVar21;
  int *piVar22;
  uint uVar23;
  uint uVar24;
  double dVar25;
  double dVar26;
auto*aiStack_f8=reinterpret_cast<int*>(nativeStack.data()+0);
auto&uStack_f0=*reinterpret_cast<ulonglong*>(nativeStack.data()+8);
auto&lStack_e8=*reinterpret_cast<longlong*>(nativeStack.data()+16);
auto&lStack_e0=*reinterpret_cast<longlong*>(nativeStack.data()+24);
auto&lStack_d8=*reinterpret_cast<longlong*>(nativeStack.data()+32);
auto&lStack_d0=*reinterpret_cast<longlong*>(nativeStack.data()+40);
auto&lStack_c8=*reinterpret_cast<longlong*>(nativeStack.data()+48);
auto&lStack_c0=*reinterpret_cast<longlong*>(nativeStack.data()+56);
auto&lStack_b8=*reinterpret_cast<longlong*>(nativeStack.data()+64);
auto*aiStack_b0=reinterpret_cast<int*>(nativeStack.data()+72);
auto*aiStack_90=reinterpret_cast<int*>(nativeStack.data()+104);
auto*aiStack_78=reinterpret_cast<int*>(nativeStack.data()+128);
auto*aiStack_58=reinterpret_cast<int*>(nativeStack.data()+160);
  uVar7 = _DAT_183650d50;
  dVar9 = _DAT_183650d00;
  lVar16 = 0;
  aiStack_b0[4] = 0;
  aiStack_b0[5] = 0;
  lStack_e8 = 0;
  aiStack_f8[0] = -1;
  aiStack_b0[6] = 0;
  uStack_f0 = 0xffffffffffffffff;
  aiStack_b0[0] = 0;
  aiStack_b0[1] = 0;
  aiStack_b0[2] = 0;
  aiStack_b0[3] = 0;
  lVar19 = -1;
  do {
    piVar22 = aiStack_b0;
    dVar26 = 0.0;
    iVar20 = 0;
    lVar17 = 0;
    uVar21 = uStack_f0;
    iVar15 = aiStack_f8[0];
    do {
      if (*piVar22 != 1) {
        uVar11 = 0;
        lVar13 = 0;
        do {
          iVar18 = (int)uVar11;
          if (aiStack_b0[lVar13] == 0) {
            uVar6 = *(uint64_t *)(*matrix + (lVar13 + lVar17) * 8);
            uVar23 = (uint)uVar6 & (uint)uVar7;
            uVar24 = (uint)((ulonglong)uVar6 >> 0x20) & (uint)((ulonglong)uVar7 >> 0x20);
            dVar25 = dVar26;
            if (dVar26 <= hfDouble(CONCAT44(uVar24,uVar23))) {
              dVar25 = hfDouble(CONCAT44(uVar24,uVar23));
            }
            if (hfDouble(CONCAT44(uVar24,uVar23)) < dVar26) {
              uVar11 = uVar21 & 0xffffffff;
            }
            iVar10 = iVar20;
            if (hfDouble(CONCAT44(uVar24,uVar23)) < dVar26) {
              iVar10 = iVar15;
            }
            iVar15 = iVar10;
            lVar12 = lVar13;
            if (hfDouble(CONCAT44(uVar24,uVar23)) < dVar26) {
              lVar12 = lVar19;
            }
            lVar19 = lVar12;
            uVar21 = uVar11;
            dVar26 = dVar25;
            aiStack_f8[0] = iVar15;
            uStack_f0 = uVar11;
          }
          else if (1 < aiStack_b0[lVar13]) goto LAB_18278478c;
          uVar23 = iVar18 + 1;
          uVar11 = (ulonglong)uVar23;
          lVar13 = lVar13 + 1;
        } while ((int)uVar23 < 7);
      }
      iVar20 = iVar20 + 1;
      piVar22 = piVar22 + 1;
      lVar17 = lVar17 + 8;
    } while (iVar20 < 7);
    aiStack_b0[lVar19] = aiStack_b0[lVar19] + 1;
    lVar17 = lVar19 * 8;
    if (iVar15 != (int)uVar21) {
      lVar13 = *matrix;
      lVar12 = (longlong)iVar15;
      uVar6 = *(uint64_t *)(lVar13 + lVar12 * 0x40);
      *(uint64_t *)(lVar13 + lVar12 * 0x40) = *(uint64_t *)(lVar13 + lVar19 * 0x40);
      *(uint64_t *)(lVar13 + lVar19 * 0x40) = uVar6;
      lVar13 = *matrix;
      uVar6 = *(uint64_t *)(lVar13 + 8 + lVar12 * 0x40);
      *(uint64_t *)(lVar13 + 8 + lVar12 * 0x40) = *(uint64_t *)(lVar13 + 8 + lVar19 * 0x40);
      *(uint64_t *)(lVar13 + 8 + lVar19 * 0x40) = uVar6;
      lVar13 = *matrix;
      uVar6 = *(uint64_t *)(lVar13 + 0x10 + lVar12 * 0x40);
      *(uint64_t *)(lVar13 + 0x10 + lVar12 * 0x40) =
           *(uint64_t *)(lVar13 + 0x10 + lVar19 * 0x40);
      *(uint64_t *)(lVar13 + 0x10 + lVar19 * 0x40) = uVar6;
      lVar13 = *matrix;
      uVar6 = *(uint64_t *)(lVar13 + 0x18 + lVar12 * 0x40);
      *(uint64_t *)(lVar13 + 0x18 + lVar12 * 0x40) =
           *(uint64_t *)(lVar13 + 0x18 + lVar19 * 0x40);
      *(uint64_t *)(lVar13 + 0x18 + lVar19 * 0x40) = uVar6;
      lVar13 = *matrix;
      uVar6 = *(uint64_t *)(lVar13 + 0x20 + lVar12 * 0x40);
      *(uint64_t *)(lVar13 + 0x20 + lVar12 * 0x40) =
           *(uint64_t *)(lVar13 + 0x20 + lVar19 * 0x40);
      *(uint64_t *)(lVar13 + 0x20 + lVar19 * 0x40) = uVar6;
      lVar13 = *matrix;
      uVar6 = *(uint64_t *)(lVar13 + 0x28 + lVar12 * 0x40);
      *(uint64_t *)(lVar13 + 0x28 + lVar12 * 0x40) =
           *(uint64_t *)(lVar13 + 0x28 + lVar19 * 0x40);
      *(uint64_t *)(lVar13 + 0x28 + lVar19 * 0x40) = uVar6;
      lVar13 = *matrix;
      uVar6 = *(uint64_t *)(lVar13 + 0x30 + lVar12 * 0x40);
      *(uint64_t *)(lVar13 + 0x30 + lVar12 * 0x40) =
           *(uint64_t *)(lVar13 + 0x30 + lVar19 * 0x40);
      *(uint64_t *)(lVar13 + 0x30 + lVar19 * 0x40) = uVar6;
    }
    lVar13 = *matrix;
    *(int *)((longlong)aiStack_78 + lStack_e8 + 8) = iVar15;
    *(int *)((longlong)aiStack_90 + lStack_e8) = (int)uVar21;
    dVar26 = *(double *)(lVar13 + lVar19 * 0x48);
    if (dVar26 == 0.0) goto LAB_18278478c;
    *(uint64_t *)(lVar13 + lVar19 * 0x48) = 0x3ff0000000000000;
    lVar5 = lVar19 * 0x40;
    lVar13 = lVar19 * 0x40 + 0x10;
    lVar12 = lVar19 * 0x40 + 0x18;
    dVar26 = dVar9 / dVar26;
    lVar2 = lVar19 * 0x40 + 0x20;
    lVar3 = lVar19 * 0x40 + 0x28;
    lVar14 = 0;
    lVar4 = lVar19 * 0x40 + 0x30;
    *(double *)(*matrix + lVar5) = dVar26 * *(double *)(*matrix + lVar5);
    *(double *)(*matrix + 8 + lVar5) = dVar26 * *(double *)(*matrix + 8 + lVar5);
    *(double *)(*matrix + lVar13) = dVar26 * *(double *)(*matrix + lVar13);
    *(double *)(*matrix + lVar12) = dVar26 * *(double *)(*matrix + lVar12);
    *(double *)(*matrix + lVar2) = dVar26 * *(double *)(*matrix + lVar2);
    *(double *)(*matrix + lVar3) = dVar26 * *(double *)(*matrix + lVar3);
    *(double *)(*matrix + lVar4) = dVar26 * *(double *)(*matrix + lVar4);
    lStack_e0 = 2 - lVar19;
    lStack_d8 = 3 - lVar19;
    lStack_d0 = 4 - lVar19;
    lStack_c8 = 5 - lVar19;
    lStack_c0 = 6 - lVar19;
    lStack_b8 = -lVar19;
    do {
      if (lVar14 != lVar19) {
        lVar1 = lVar17 + lVar19 * -8;
        dVar26 = *(double *)(*matrix + lVar17);
        *(uint64_t *)(*matrix + lVar17) = 0;
        lVar8 = *matrix;
        *(double *)(lVar1 + lVar8) =
             *(double *)(lVar1 + lVar8) - dVar26 * *(double *)(lVar8 + lVar5);
        lVar8 = *matrix;
        *(double *)(lVar1 + 8 + lVar8) =
             *(double *)(lVar1 + 8 + lVar8) - dVar26 * *(double *)(lVar8 + 8 + lVar5);
        lVar1 = lVar17 + lStack_e0 * 8;
        lVar8 = *matrix;
        *(double *)(lVar1 + lVar8) =
             *(double *)(lVar1 + lVar8) - dVar26 * *(double *)(lVar8 + lVar13);
        lVar1 = lVar17 + lStack_d8 * 8;
        lVar8 = *matrix;
        *(double *)(lVar1 + lVar8) =
             *(double *)(lVar1 + lVar8) - dVar26 * *(double *)(lVar8 + lVar12);
        lVar8 = *matrix;
        lVar1 = lVar17 + lStack_d0 * 8;
        *(double *)(lVar1 + lVar8) =
             *(double *)(lVar1 + lVar8) - dVar26 * *(double *)(lVar8 + lVar2);
        lVar8 = *matrix;
        lVar1 = lVar17 + lStack_c8 * 8;
        *(double *)(lVar1 + lVar8) =
             *(double *)(lVar1 + lVar8) - dVar26 * *(double *)(lVar8 + lVar3);
        lVar8 = *matrix;
        lVar1 = lVar17 + lStack_c0 * 8;
        *(double *)(lVar1 + lVar8) =
             *(double *)(lVar1 + lVar8) - dVar26 * *(double *)(lVar8 + lVar4);
      }
      lVar14 = lVar14 + 1;
      lVar17 = lVar17 + 0x40;
    } while (lVar14 < 7);
    lStack_e8 = lStack_e8 + 4;
  } while (lStack_e8 < 0x1c);
  do {
    lVar19 = (longlong)*(int *)((longlong)aiStack_78 + lVar16);
    lVar17 = (longlong)*(int *)((longlong)aiStack_58 + lVar16);
    if (*(int *)((longlong)aiStack_58 + lVar16) != *(int *)((longlong)aiStack_78 + lVar16)) {
      lVar13 = *matrix;
      uVar7 = *(uint64_t *)(lVar13 + lVar17 * 8);
      *(uint64_t *)(lVar13 + lVar17 * 8) = *(uint64_t *)(lVar13 + lVar19 * 8);
      *(uint64_t *)(lVar13 + lVar19 * 8) = uVar7;
      lVar13 = *matrix;
      uVar7 = *(uint64_t *)(lVar13 + 0x40 + lVar17 * 8);
      *(uint64_t *)(lVar13 + 0x40 + lVar17 * 8) = *(uint64_t *)(lVar13 + 0x40 + lVar19 * 8);
      *(uint64_t *)(lVar13 + 0x40 + lVar19 * 8) = uVar7;
      lVar13 = *matrix;
      uVar7 = *(uint64_t *)(lVar13 + 0x80 + lVar17 * 8);
      *(uint64_t *)(lVar13 + 0x80 + lVar17 * 8) = *(uint64_t *)(lVar13 + 0x80 + lVar19 * 8);
      *(uint64_t *)(lVar13 + 0x80 + lVar19 * 8) = uVar7;
      lVar13 = *matrix;
      uVar7 = *(uint64_t *)(lVar13 + 0xc0 + lVar17 * 8);
      *(uint64_t *)(lVar13 + 0xc0 + lVar17 * 8) = *(uint64_t *)(lVar13 + 0xc0 + lVar19 * 8);
      *(uint64_t *)(lVar13 + 0xc0 + lVar19 * 8) = uVar7;
      lVar13 = *matrix;
      uVar7 = *(uint64_t *)(lVar13 + 0x100 + lVar17 * 8);
      *(uint64_t *)(lVar13 + 0x100 + lVar17 * 8) = *(uint64_t *)(lVar13 + 0x100 + lVar19 * 8);
      *(uint64_t *)(lVar13 + 0x100 + lVar19 * 8) = uVar7;
      lVar13 = *matrix;
      uVar7 = *(uint64_t *)(lVar13 + 0x140 + lVar17 * 8);
      *(uint64_t *)(lVar13 + 0x140 + lVar17 * 8) = *(uint64_t *)(lVar13 + 0x140 + lVar19 * 8);
      *(uint64_t *)(lVar13 + 0x140 + lVar19 * 8) = uVar7;
      lVar13 = *matrix;
      uVar7 = *(uint64_t *)(lVar13 + 0x180 + lVar17 * 8);
      *(uint64_t *)(lVar13 + 0x180 + lVar17 * 8) = *(uint64_t *)(lVar13 + 0x180 + lVar19 * 8);
      *(uint64_t *)(lVar13 + 0x180 + lVar19 * 8) = uVar7;
    }
    lVar16 = lVar16 + -4;
  } while (-0x19 < lVar16);
LAB_18278478c:
  return;
}
void SatchOctave_27f12a0
               (longlong context,double *values,double *residual,uint8_t derivatives,double *jacobian)
{
  longlong lVar1;
  double *pdVar2;
  uint64_t uVar3;
  int iVar4;
  double dVar5;
  uint uVar6;
  double dVar7;
  uint uVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  if (derivatives == '\0') {
    dVar5 = *values - (double)*(float *)(context + 0x58);
    dVar9 = (double)*(float *)(context + 0x54) * dVar5;
    if (0.0 <= dVar9) {
      iVar4 = (int)dVar9;
      if (iVar4 < *(int *)(context + 0x50)) {
        dVar5 = (double)*(float *)(*(longlong *)(context + 0x68) + (longlong)iVar4 * 4);
        dVar5 = ((double)*(float *)(*(longlong *)(context + 0x68) + 4 + (longlong)iVar4 * 4) - dVar5
                ) * (dVar9 - (double)iVar4) + dVar5;
      }
      else {
        dVar5 = (*values - (double)*(float *)(context + 0x5c)) * (double)*(float *)(context + 100) +
                (double)*(float *)(*(longlong *)(context + 0x68) +
                                  (longlong)*(int *)(context + 0x50) * 4);
      }
    }
    else {
      dVar5 = (double)*(float *)(context + 0x60) * dVar5 + (double)**(float **)(context + 0x68);
    }
    *(double *)(**(longlong **)(context + 0x18) + 0x10) = dVar5;
    dVar5 = values[1] - (double)*(float *)(context + 0x30);
    dVar9 = (double)*(float *)(context + 0x2c) * dVar5;
    if (0.0 <= dVar9) {
      iVar4 = (int)dVar9;
      if (iVar4 < *(int *)(context + 0x28)) {
        dVar5 = (double)*(float *)(*(longlong *)(context + 0x40) + (longlong)iVar4 * 4);
        dVar5 = ((double)*(float *)(*(longlong *)(context + 0x40) + 4 + (longlong)iVar4 * 4) - dVar5
                ) * (dVar9 - (double)iVar4) + dVar5;
      }
      else {
        dVar5 = (values[1] - (double)*(float *)(context + 0x34)) *
                (double)*(float *)(context + 0x3c) +
                (double)*(float *)(*(longlong *)(context + 0x40) +
                                  (longlong)*(int *)(context + 0x28) * 4);
      }
    }
    else {
      dVar5 = (double)*(float *)(context + 0x38) * dVar5 + (double)**(float **)(context + 0x40);
    }
    *(double *)(**(longlong **)(context + 0x18) + 0x18) = dVar5;
    dVar5 = *values;
    if (*(char *)(context + 0x110) == '\0') {
      dVar9 = dVar5 - (double)*(float *)(context + 0x80);
      dVar10 = (double)*(float *)(context + 0x7c) * dVar9;
      if (0.0 <= dVar10) {
        iVar4 = (int)dVar10;
        if (iVar4 < *(int *)(context + 0x78)) {
          dVar5 = (double)*(float *)(*(longlong *)(context + 0x90) + (longlong)iVar4 * 4);
          dVar5 = ((double)*(float *)(*(longlong *)(context + 0x90) + 4 + (longlong)iVar4 * 4) -
                  dVar5) * (dVar10 - (double)iVar4) + dVar5;
        }
        else {
          dVar5 = (dVar5 - (double)*(float *)(context + 0x84)) * (double)*(float *)(context + 0x8c)
                  + (double)*(float *)(*(longlong *)(context + 0x90) +
                                      (longlong)*(int *)(context + 0x78) * 4);
        }
      }
      else {
        dVar5 = (double)*(float *)(context + 0x88) * dVar9 + (double)**(float **)(context + 0x90);
      }
      *(double *)**(uint64_t **)(context + 0x18) = dVar5;
      dVar5 = *values - (double)*(float *)(context + 0xa8);
      dVar9 = (double)*(float *)(context + 0xa4) * dVar5;
      if (0.0 <= dVar9) {
        iVar4 = (int)dVar9;
        if (iVar4 < *(int *)(context + 0xa0)) {
          dVar5 = (double)*(float *)(*(longlong *)(context + 0xb8) + (longlong)iVar4 * 4);
          dVar5 = ((double)*(float *)(*(longlong *)(context + 0xb8) + 4 + (longlong)iVar4 * 4) -
                  dVar5) * (dVar9 - (double)iVar4) + dVar5;
        }
        else {
          dVar5 = (*values - (double)*(float *)(context + 0xac)) *
                  (double)*(float *)(context + 0xb4) +
                  (double)*(float *)(*(longlong *)(context + 0xb8) +
                                    (longlong)*(int *)(context + 0xa0) * 4);
        }
      }
      else {
        dVar5 = (double)*(float *)(context + 0xb0) * dVar5 + (double)**(float **)(context + 0xb8);
      }
      *(double *)(**(longlong **)(context + 0x18) + 8) = dVar5;
      *(uint64_t *)(**(longlong **)(context + 0x18) + 0x20) = 0;
    }
    else {
      dVar9 = dVar5 - (double)*(float *)(context + 0xd0);
      dVar10 = (double)*(float *)(context + 0xcc) * dVar9;
      if (0.0 <= dVar10) {
        iVar4 = (int)dVar10;
        if (iVar4 < *(int *)(context + 200)) {
          dVar5 = (double)*(float *)(*(longlong *)(context + 0xe0) + (longlong)iVar4 * 4);
          dVar5 = ((double)*(float *)(*(longlong *)(context + 0xe0) + 4 + (longlong)iVar4 * 4) -
                  dVar5) * (dVar10 - (double)iVar4) + dVar5;
        }
        else {
          dVar5 = (dVar5 - (double)*(float *)(context + 0xd4)) * (double)*(float *)(context + 0xdc)
                  + (double)*(float *)(*(longlong *)(context + 0xe0) +
                                      (longlong)*(int *)(context + 200) * 4);
        }
      }
      else {
        dVar5 = (double)*(float *)(context + 0xd8) * dVar9 + (double)**(float **)(context + 0xe0);
      }
      *(double *)**(uint64_t **)(context + 0x18) = dVar5;
      dVar5 = *values - (double)*(float *)(context + 0xf8);
      dVar9 = (double)*(float *)(context + 0xf4) * dVar5;
      if (0.0 <= dVar9) {
        iVar4 = (int)dVar9;
        if (iVar4 < *(int *)(context + 0xf0)) {
          dVar5 = (double)*(float *)(*(longlong *)(context + 0x108) + (longlong)iVar4 * 4);
          dVar5 = ((double)*(float *)(*(longlong *)(context + 0x108) + 4 + (longlong)iVar4 * 4) -
                  dVar5) * (dVar9 - (double)iVar4) + dVar5;
        }
        else {
          dVar5 = (*values - (double)*(float *)(context + 0xfc)) *
                  (double)*(float *)(context + 0x104) +
                  (double)*(float *)(*(longlong *)(context + 0x108) +
                                    (longlong)*(int *)(context + 0xf0) * 4);
        }
      }
      else {
        dVar5 = (double)*(float *)(context + 0x100) * dVar5 + (double)**(float **)(context + 0x108);
      }
      *(double *)(**(longlong **)(context + 0x18) + 8) = dVar5;
      dVar5 = values[2] - (double)*(float *)(context + 0x30);
      dVar9 = (double)*(float *)(context + 0x2c) * dVar5;
      if (0.0 <= dVar9) {
        iVar4 = (int)dVar9;
        if (iVar4 < *(int *)(context + 0x28)) {
          dVar5 = (double)*(float *)(*(longlong *)(context + 0x40) + (longlong)iVar4 * 4);
          *(double *)(**(longlong **)(context + 0x18) + 0x20) =
               ((double)*(float *)(*(longlong *)(context + 0x40) + 4 + (longlong)iVar4 * 4) - dVar5)
               * (dVar9 - (double)iVar4) + dVar5;
        }
        else {
          *(double *)(**(longlong **)(context + 0x18) + 0x20) =
               (values[2] - (double)*(float *)(context + 0x34)) * (double)*(float *)(context + 0x3c)
               + (double)*(float *)(*(longlong *)(context + 0x40) +
                                   (longlong)*(int *)(context + 0x28) * 4);
        }
      }
      else {
        *(double *)(**(longlong **)(context + 0x18) + 0x20) =
             (double)*(float *)(context + 0x38) * dVar5 + (double)**(float **)(context + 0x40);
      }
    }
  }
  else {
    dVar9 = *values - (double)*(float *)(context + 0x58);
    dVar10 = (double)*(float *)(context + 0x54) * dVar9;
    dVar5 = (double)*(float *)(context + 0x60);
    if (0.0 <= dVar10) {
      iVar4 = (int)dVar10;
      if (iVar4 < *(int *)(context + 0x50)) {
        dVar11 = (double)*(float *)(*(longlong *)(context + 0x68) + (longlong)iVar4 * 4);
        dVar9 = (double)*(float *)(*(longlong *)(context + 0x68) + 4 + (longlong)iVar4 * 4) - dVar11
        ;
        dVar5 = (double)*(float *)(context + 0x54) * dVar9;
        dVar11 = (dVar10 - (double)iVar4) * dVar9 + dVar11;
      }
      else {
        dVar5 = (double)*(float *)(context + 100);
        dVar11 = (*values - (double)*(float *)(context + 0x5c)) * dVar5 +
                 (double)*(float *)(*(longlong *)(context + 0x68) +
                                   (longlong)*(int *)(context + 0x50) * 4);
      }
    }
    else {
      dVar11 = dVar5 * dVar9 + (double)**(float **)(context + 0x68);
    }
    *(double *)(**(longlong **)(context + 0x18) + 0x10) = dVar11;
    dVar10 = values[1] - (double)*(float *)(context + 0x30);
    dVar9 = (double)*(float *)(context + 0x38);
    dVar11 = (double)*(float *)(context + 0x2c) * dVar10;
    if (0.0 <= dVar11) {
      iVar4 = (int)dVar11;
      if (iVar4 < *(int *)(context + 0x28)) {
        dVar12 = (double)*(float *)(*(longlong *)(context + 0x40) + (longlong)iVar4 * 4);
        dVar10 = (double)*(float *)(*(longlong *)(context + 0x40) + 4 + (longlong)iVar4 * 4) -
                 dVar12;
        dVar9 = (double)*(float *)(context + 0x2c) * dVar10;
        dVar12 = (dVar11 - (double)iVar4) * dVar10 + dVar12;
      }
      else {
        dVar9 = (double)*(float *)(context + 0x3c);
        dVar12 = (values[1] - (double)*(float *)(context + 0x34)) * dVar9 +
                 (double)*(float *)(*(longlong *)(context + 0x40) +
                                   (longlong)*(int *)(context + 0x28) * 4);
      }
    }
    else {
      dVar12 = dVar9 * dVar10 + (double)**(float **)(context + 0x40);
    }
    *(double *)(**(longlong **)(context + 0x18) + 0x18) = dVar12;
    dVar10 = *values;
    if (*(char *)(context + 0x110) == '\0') {
      dVar12 = dVar10 - (double)*(float *)(context + 0x80);
      dVar14 = (double)*(float *)(context + 0x88);
      dVar11 = dVar12 * (double)*(float *)(context + 0x7c);
      if (0.0 <= dVar11) {
        iVar4 = (int)dVar11;
        if (iVar4 < *(int *)(context + 0x78)) {
          dVar12 = (double)*(float *)(*(longlong *)(context + 0x90) + (longlong)iVar4 * 4);
          dVar10 = (double)*(float *)(*(longlong *)(context + 0x90) + 4 + (longlong)iVar4 * 4) -
                   dVar12;
          dVar14 = dVar10 * (double)*(float *)(context + 0x7c);
          dVar12 = (dVar11 - (double)iVar4) * dVar10 + dVar12;
        }
        else {
          dVar14 = (double)*(float *)(context + 0x8c);
          dVar12 = (dVar10 - (double)*(float *)(context + 0x84)) * dVar14 +
                   (double)*(float *)(*(longlong *)(context + 0x90) +
                                     (longlong)*(int *)(context + 0x78) * 4);
        }
      }
      else {
        dVar12 = dVar12 * dVar14 + (double)**(float **)(context + 0x90);
      }
      *(double *)**(uint64_t **)(context + 0x18) = dVar12;
      dVar11 = *values - (double)*(float *)(context + 0xa8);
      dVar12 = (double)*(float *)(context + 0xb0);
      dVar10 = dVar11 * (double)*(float *)(context + 0xa4);
      if (0.0 <= dVar10) {
        iVar4 = (int)dVar10;
        if (iVar4 < *(int *)(context + 0xa0)) {
          dVar13 = (double)*(float *)(*(longlong *)(context + 0xb8) + (longlong)iVar4 * 4);
          dVar11 = (double)*(float *)(*(longlong *)(context + 0xb8) + 4 + (longlong)iVar4 * 4) -
                   dVar13;
          dVar12 = dVar11 * (double)*(float *)(context + 0xa4);
          dVar13 = (dVar10 - (double)iVar4) * dVar11 + dVar13;
        }
        else {
          dVar12 = (double)*(float *)(context + 0xb4);
          dVar13 = (*values - (double)*(float *)(context + 0xac)) * dVar12 +
                   (double)*(float *)(*(longlong *)(context + 0xb8) +
                                     (longlong)*(int *)(context + 0xa0) * 4);
        }
      }
      else {
        dVar13 = dVar11 * dVar12 + (double)**(float **)(context + 0xb8);
      }
      *(double *)(**(longlong **)(context + 0x18) + 8) = dVar13;
      dVar10 = 0.0;
      *(uint64_t *)(**(longlong **)(context + 0x18) + 0x20) = 0;
    }
    else {
      dVar11 = dVar10 - (double)*(float *)(context + 0xd0);
      dVar14 = (double)*(float *)(context + 0xd8);
      dVar12 = (double)*(float *)(context + 0xcc) * dVar11;
      if (0.0 <= dVar12) {
        iVar4 = (int)dVar12;
        if (iVar4 < *(int *)(context + 200)) {
          dVar11 = (double)*(float *)(*(longlong *)(context + 0xe0) + (longlong)iVar4 * 4);
          dVar10 = (double)*(float *)(*(longlong *)(context + 0xe0) + 4 + (longlong)iVar4 * 4) -
                   dVar11;
          dVar14 = (double)*(float *)(context + 0xcc) * dVar10;
          dVar11 = (dVar12 - (double)iVar4) * dVar10 + dVar11;
        }
        else {
          dVar14 = (double)*(float *)(context + 0xdc);
          dVar11 = (dVar10 - (double)*(float *)(context + 0xd4)) * dVar14 +
                   (double)*(float *)(*(longlong *)(context + 0xe0) +
                                     (longlong)*(int *)(context + 200) * 4);
        }
      }
      else {
        dVar11 = dVar14 * dVar11 + (double)**(float **)(context + 0xe0);
      }
      *(double *)**(uint64_t **)(context + 0x18) = dVar11;
      dVar11 = *values - (double)*(float *)(context + 0xf8);
      dVar12 = (double)*(float *)(context + 0x100);
      dVar10 = (double)*(float *)(context + 0xf4) * dVar11;
      if (0.0 <= dVar10) {
        iVar4 = (int)dVar10;
        if (iVar4 < *(int *)(context + 0xf0)) {
          dVar13 = (double)*(float *)(*(longlong *)(context + 0x108) + (longlong)iVar4 * 4);
          dVar11 = (double)*(float *)(*(longlong *)(context + 0x108) + 4 + (longlong)iVar4 * 4) -
                   dVar13;
          dVar12 = dVar11 * (double)*(float *)(context + 0xf4);
          dVar13 = (dVar10 - (double)iVar4) * dVar11 + dVar13;
        }
        else {
          dVar12 = (double)*(float *)(context + 0x104);
          dVar13 = (*values - (double)*(float *)(context + 0xfc)) * dVar12 +
                   (double)*(float *)(*(longlong *)(context + 0x108) +
                                     (longlong)*(int *)(context + 0xf0) * 4);
        }
      }
      else {
        dVar13 = dVar12 * dVar11 + (double)**(float **)(context + 0x108);
      }
      *(double *)(**(longlong **)(context + 0x18) + 8) = dVar13;
      lVar1 = **(longlong **)(context + 0x18);
      dVar13 = values[2] - (double)*(float *)(context + 0x30);
      dVar10 = (double)*(float *)(context + 0x38);
      dVar11 = (double)*(float *)(context + 0x2c) * dVar13;
      if (0.0 <= dVar11) {
        iVar4 = (int)dVar11;
        if (iVar4 < *(int *)(context + 0x28)) {
          dVar7 = (double)*(float *)(*(longlong *)(context + 0x40) + (longlong)iVar4 * 4);
          dVar13 = (double)*(float *)(*(longlong *)(context + 0x40) + 4 + (longlong)iVar4 * 4) -
                   dVar7;
          dVar10 = dVar13 * (double)*(float *)(context + 0x2c);
          *(double *)(lVar1 + 0x20) = (dVar11 - (double)iVar4) * dVar13 + dVar7;
        }
        else {
          dVar10 = (double)*(float *)(context + 0x3c);
          *(double *)(lVar1 + 0x20) =
               (values[2] - (double)*(float *)(context + 0x34)) * dVar10 +
               (double)*(float *)(*(longlong *)(context + 0x40) +
                                 (longlong)*(int *)(context + 0x28) * 4);
        }
      }
      else {
        *(double *)(lVar1 + 0x20) = dVar10 * dVar13 + (double)**(float **)(context + 0x40);
      }
    }
    uVar3 = _DAT_183658d40;
    *jacobian = (dVar14 * *(double *)(context + 0x160) - *(double *)(context + 0x118)) +
                dVar12 * *(double *)(context + 0x168) + dVar5;
    uVar6 = (uint)uVar3;
    uVar8 = (uint)((ulonglong)uVar3 >> 0x20);
    jacobian[1] = hfDouble(CONCAT44((uint)((ulonglong)*(uint64_t *)(context + 0x120) >> 0x20) ^
                                   uVar8,(uint)*(uint64_t *)(context + 0x120) ^ uVar6));
    jacobian[2] = hfDouble(CONCAT44((uint)((ulonglong)*(uint64_t *)(context + 0x128) >> 0x20) ^
                                   uVar8,(uint)*(uint64_t *)(context + 0x128) ^ uVar6));
    jacobian[3] = (dVar14 * *(double *)(context + 0x170) - *(double *)(context + 0x130)) +
                  dVar12 * *(double *)(context + 0x178);
    jacobian[4] = dVar9 - *(double *)(context + 0x138);
    jacobian[5] = hfDouble(CONCAT44((uint)((ulonglong)*(uint64_t *)(context + 0x140) >> 0x20) ^
                                   uVar8,(uint)*(uint64_t *)(context + 0x140) ^ uVar6));
    jacobian[6] = (dVar14 * *(double *)(context + 0x180) - *(double *)(context + 0x148)) +
                  dVar12 * *(double *)(context + 0x188);
    jacobian[7] = hfDouble(CONCAT44((uint)((ulonglong)*(uint64_t *)(context + 0x150) >> 0x20) ^
                                   uVar8,(uint)*(uint64_t *)(context + 0x150) ^ uVar6));
    jacobian[8] = dVar10 - *(double *)(context + 0x158);
  }
  pdVar2 = *(double **)context;
  dVar10 = *pdVar2 - *values;
  dVar5 = pdVar2[1] - values[1];
  dVar9 = pdVar2[2] - values[2];
  pdVar2 = (double *)**(uint64_t **)(context + 0x18);
  *residual = dVar5 * *(double *)(context + 0x120) + dVar10 * *(double *)(context + 0x118) +
              dVar9 * *(double *)(context + 0x128) + *(double *)(context + 0x160) * *pdVar2 +
              *(double *)(context + 0x168) * pdVar2[1] + pdVar2[2];
  pdVar2 = (double *)**(uint64_t **)(context + 0x18);
  residual[1] = dVar10 * *(double *)(context + 0x130) + dVar5 * *(double *)(context + 0x138) +
                dVar9 * *(double *)(context + 0x140) + *(double *)(context + 0x170) * *pdVar2 +
                pdVar2[1] * *(double *)(context + 0x178) + pdVar2[3];
  pdVar2 = (double *)**(uint64_t **)(context + 0x18);
  residual[2] = dVar10 * *(double *)(context + 0x148) + dVar5 * *(double *)(context + 0x150) +
                dVar9 * *(double *)(context + 0x158) + *(double *)(context + 0x180) * *pdVar2 +
                pdVar2[1] * *(double *)(context + 0x188) + pdVar2[4];
  return;
}
void SatchOctave_27f2170
               (longlong context,double *values,double *residual,uint8_t derivatives,double *jacobian)
{
  double dVar1;
  double dVar2;
  longlong *plVar3;
  double *pdVar4;
  double *pdVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  int iVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  uint uVar18;
  uint uVar19;
  dVar12 = _DAT_18401d1f8;
  dVar7 = _DAT_18401d130;
  dVar8 = _DAT_18401d128;
  dVar11 = values[1];
  dVar1 = values[2];
  plVar3 = *(longlong **)(context + 8);
  pdVar4 = (double *)*plVar3;
  pdVar5 = *(double **)context;
  dVar13 = *values;
  uVar18 = SUB84(dVar13,0);
  uVar19 = (uint)(hfBits64(dVar13) >> 0x20);
  dVar15 = pdVar4[4];
  dVar2 = *pdVar4;
  dVar6 = dVar13 * dVar15 + pdVar5[1] + dVar11 * pdVar4[5] + dVar1 * pdVar4[6];
  dVar14 = dVar13 * pdVar4[8] + pdVar5[2] + dVar11 * pdVar4[9] + dVar1 * pdVar4[10];
  dVar11 = (dVar13 * dVar2 + *pdVar5 + dVar11 * pdVar4[1] + dVar1 * pdVar4[2]) * _DAT_18401d130;
  if (derivatives == '\0') {
    if (_DAT_18401d128 <= dVar11) {
      dVar11 = (dVar11 - _DAT_18401d128) * _DAT_18401d1f8 + _DAT_18401d1f8;
    }
    else {
      dVar11 = Black76Exp(dVar11);
    }
    dVar1 = _DAT_18401cdf0;
    dVar6 = dVar6 * dVar7;
    dVar11 = dVar11 * _DAT_18401cdf0;
    if (dVar8 <= dVar6) {
      dVar12 = (dVar6 - dVar8) * dVar12 + dVar12;
    }
    else {
      dVar12 = Black76Exp(dVar6);
    }
    dVar11 = dVar11 - dVar1;
    dVar1 = dVar12 * dVar1 - dVar1;
    dVar13 = dVar14 - (double)*(float *)(context + 0x30);
    dVar17 = dVar11 * _DAT_18401d0c0 - dVar1;
    dVar15 = (double)*(float *)(context + 0x2c) * dVar13;
    dVar11 = dVar1 * _DAT_18401d0d0 - dVar11;
    if (0.0 <= dVar15) {
      iVar10 = (int)dVar15;
      if (iVar10 < *(int *)(context + 0x28)) {
        dVar14 = (double)*(float *)(*(longlong *)(context + 0x40) + (longlong)iVar10 * 4);
        dVar14 = ((double)*(float *)(*(longlong *)(context + 0x40) + 4 + (longlong)iVar10 * 4) -
                 dVar14) * (dVar15 - (double)iVar10) + dVar14;
      }
      else {
        dVar14 = (dVar14 - (double)*(float *)(context + 0x34)) * (double)*(float *)(context + 0x3c)
                 + (double)*(float *)(*(longlong *)(context + 0x40) +
                                     (longlong)*(int *)(context + 0x28) * 4);
      }
    }
    else {
      dVar14 = (double)*(float *)(context + 0x38) * dVar13 + (double)**(float **)(context + 0x40);
    }
  }
  else {
    if (_DAT_18401d128 <= dVar11) {
      dVar11 = (dVar11 - _DAT_18401d128) * _DAT_18401d1f8 + _DAT_18401d1f8;
      dVar1 = _DAT_18401d1f8;
    }
    else {
      dVar11 = Black76Exp(dVar11);
      dVar1 = dVar11;
    }
    dVar6 = dVar6 * dVar7;
    if (dVar8 <= dVar6) {
      dVar13 = (dVar6 - dVar8) * dVar12 + dVar12;
    }
    else {
      dVar13 = Black76Exp(dVar6);
      dVar12 = dVar13;
    }
    dVar9 = _DAT_183650d00;
    dVar1 = dVar1 * _DAT_18401cdf0;
    dVar11 = dVar11 * _DAT_18401cdf0 - _DAT_18401cdf0;
    dVar12 = dVar12 * _DAT_18401cdf0;
    dVar13 = dVar13 * _DAT_18401cdf0 - _DAT_18401cdf0;
    dVar8 = hfDouble(CONCAT44((uint)(hfBits64(dVar1) >> 0x20) ^ _UNK_183658d44,
                             SUB84(dVar1,0) ^ _DAT_183658d40)) * dVar7;
    dVar17 = dVar11 * _DAT_18401d0c0 - dVar13;
    dVar6 = dVar1 * _DAT_18401d0c0 * dVar7;
    dVar16 = dVar14 - (double)*(float *)(context + 0x30);
    dVar11 = dVar13 * _DAT_18401d0d0 - dVar11;
    dVar1 = hfDouble(CONCAT44((uint)(hfBits64(dVar12) >> 0x20) ^ _UNK_183658d44,
                             SUB84(dVar12,0) ^ _DAT_183658d40)) * dVar7;
    dVar7 = dVar12 * _DAT_18401d0d0 * dVar7;
    dVar13 = (double)*(float *)(context + 0x3c);
    dVar12 = dVar16 * (double)*(float *)(context + 0x2c);
    if (0.0 <= dVar12) {
      iVar10 = (int)dVar12;
      if (iVar10 < *(int *)(context + 0x28)) {
        dVar14 = (double)*(float *)(*(longlong *)(context + 0x40) + (longlong)iVar10 * 4);
        dVar16 = (double)*(float *)(*(longlong *)(context + 0x40) + 4 + (longlong)iVar10 * 4) -
                 dVar14;
        dVar13 = dVar16 * (double)*(float *)(context + 0x2c);
        dVar14 = (dVar12 - (double)iVar10) * dVar16 + dVar14;
      }
      else {
        dVar14 = (dVar14 - (double)*(float *)(context + 0x34)) * dVar13 +
                 (double)*(float *)(*(longlong *)(context + 0x40) +
                                   (longlong)*(int *)(context + 0x28) * 4);
      }
    }
    else {
      dVar14 = dVar16 * (double)*(float *)(context + 0x38) + (double)**(float **)(context + 0x40);
      dVar13 = (double)*(float *)(context + 0x38);
    }
    *jacobian = (dVar15 * dVar1 + dVar2 * dVar6) - _DAT_183650d00;
    jacobian[1] = dVar1 * *(double *)(*plVar3 + 0x28) + dVar6 * *(double *)(*plVar3 + 8);
    jacobian[2] = dVar1 * *(double *)(*plVar3 + 0x30) + dVar6 * *(double *)(*plVar3 + 0x10);
    jacobian[3] = dVar7 * ((double *)*plVar3)[4] + dVar8 * *(double *)*plVar3;
    jacobian[4] = (dVar7 * *(double *)(*plVar3 + 0x28) + dVar8 * *(double *)(*plVar3 + 8)) - dVar9;
    jacobian[5] = dVar7 * *(double *)(*plVar3 + 0x30) + dVar8 * *(double *)(*plVar3 + 0x10);
    jacobian[6] = dVar13 * *(double *)(*plVar3 + 0x40);
    jacobian[7] = dVar13 * *(double *)(*plVar3 + 0x48);
    jacobian[8] = dVar13 * *(double *)(*plVar3 + 0x50) - dVar9;
    uVar18 = SUB84(*values,0);
    uVar19 = (uint)(hfBits64(*values) >> 0x20);
  }
  *residual = dVar17 - hfDouble(CONCAT44(uVar19,uVar18));
  residual[1] = dVar11 - values[1];
  residual[2] = dVar14 - values[2];
  return;
}
void Black76Inverse2(longlong p)
{
  longlong lVar1;
  uint64_t uVar2;
  uint64_t uVar3;
  double dVar4;
  longlong lVar5;
  longlong lVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  longlong lVar10;
  longlong lVar11;
  int iVar12;
  int iVar13;
  longlong lVar14;
  uint uVar15;
  uint uVar16;
  double dVar17;
  int aiStackX_10 [6];
  uVar3 = _DAT_183650d50;
  dVar4 = _DAT_183650d00;
  lVar6 = 0;
  iVar7 = -1;
  iVar13 = -1;
  lVar11 = -1;
  aiStackX_10[0] = 0;
  aiStackX_10[1] = 0;
  lVar14 = 0;
  while( true ) {
    dVar17 = 0.0;
    piVar8 = aiStackX_10;
    iVar12 = 0;
    lVar10 = 0;
    do {
      if (*piVar8 != 1) {
        iVar9 = 0;
        lVar5 = 0;
        do {
          if (aiStackX_10[lVar5] == 0) {
            uVar2 = *(uint64_t *)(*(longlong *)p + (lVar5 + lVar10) * 8);
            uVar15 = (uint)uVar2 & (uint)uVar3;
            uVar16 = (uint)((ulonglong)uVar2 >> 0x20) & (uint)((ulonglong)uVar3 >> 0x20);
            if (dVar17 <= hfDouble(CONCAT44(uVar16,uVar15))) {
              dVar17 = hfDouble(CONCAT44(uVar16,uVar15));
              lVar11 = lVar5;
              iVar13 = iVar12;
              iVar7 = iVar9;
            }
          }
          else if (1 < aiStackX_10[lVar5]) {
            return;
          }
          iVar9 = iVar9 + 1;
          lVar5 = lVar5 + 1;
        } while (iVar9 < 2);
      }
      iVar12 = iVar12 + 1;
      piVar8 = piVar8 + 1;
      lVar10 = lVar10 + 2;
    } while (iVar12 < 2);
    aiStackX_10[lVar11] = aiStackX_10[lVar11] + 1;
    if (iVar13 != iVar7) {
      lVar10 = *(longlong *)p;
      lVar5 = (longlong)iVar13;
      uVar2 = *(uint64_t *)(lVar10 + lVar5 * 0x10);
      *(uint64_t *)(lVar10 + lVar5 * 0x10) = *(uint64_t *)(lVar10 + lVar11 * 0x10);
      *(uint64_t *)(lVar10 + lVar11 * 0x10) = uVar2;
      lVar10 = *(longlong *)p;
      uVar2 = *(uint64_t *)(lVar10 + 8 + lVar5 * 0x10);
      *(uint64_t *)(lVar10 + 8 + lVar5 * 0x10) = *(uint64_t *)(lVar10 + 8 + lVar11 * 0x10);
      *(uint64_t *)(lVar10 + 8 + lVar11 * 0x10) = uVar2;
    }
    lVar10 = *(longlong *)p;
    *(int *)((longlong)aiStackX_10 + lVar14 + 0x10) = iVar13;
    *(int *)((longlong)aiStackX_10 + lVar14 + 8) = iVar7;
    dVar17 = *(double *)(lVar10 + lVar11 * 0x18);
    if (dVar17 == 0.0) break;
    *(uint64_t *)(lVar10 + lVar11 * 0x18) = 0x3ff0000000000000;
    dVar17 = dVar4 / dVar17;
    lVar5 = 0;
    lVar10 = 0;
    *(double *)(*(longlong *)p + lVar11 * 0x10) =
         dVar17 * *(double *)(*(longlong *)p + lVar11 * 0x10);
    *(double *)(*(longlong *)p + 8 + lVar11 * 0x10) =
         dVar17 * *(double *)(*(longlong *)p + 8 + lVar11 * 0x10);
    do {
      if (lVar5 != lVar11) {
        lVar1 = lVar10 + lVar11 * 8;
        dVar17 = *(double *)(lVar1 + *(longlong *)p);
        *(uint64_t *)(lVar1 + *(longlong *)p) = 0;
        lVar1 = *(longlong *)p;
        *(double *)(lVar1 + lVar10) =
             *(double *)(lVar1 + lVar10) - dVar17 * *(double *)(lVar1 + lVar11 * 0x10);
        lVar1 = *(longlong *)p;
        *(double *)(lVar1 + 8 + lVar10) =
             *(double *)(lVar1 + 8 + lVar10) - dVar17 * *(double *)(lVar1 + 8 + lVar11 * 0x10);
      }
      lVar5 = lVar5 + 1;
      lVar10 = lVar10 + 0x10;
    } while (lVar10 < 0x20);
    lVar14 = lVar14 + 4;
    if (7 < lVar14) {
      do {
        iVar13 = *(int *)((longlong)aiStackX_10 + lVar6 + 0xc);
        lVar11 = (longlong)iVar13;
        iVar7 = *(int *)((longlong)aiStackX_10 + lVar6 + 0x14);
        lVar14 = (longlong)iVar7;
        if (iVar7 != iVar13) {
          lVar10 = *(longlong *)p;
          uVar3 = *(uint64_t *)(lVar10 + lVar14 * 8);
          *(uint64_t *)(lVar10 + lVar14 * 8) = *(uint64_t *)(lVar10 + lVar11 * 8);
          *(uint64_t *)(lVar10 + lVar11 * 8) = uVar3;
          lVar10 = *(longlong *)p;
          uVar3 = *(uint64_t *)(lVar10 + 0x10 + lVar14 * 8);
          *(uint64_t *)(lVar10 + 0x10 + lVar14 * 8) = *(uint64_t *)(lVar10 + 0x10 + lVar11 * 8);
          *(uint64_t *)(lVar10 + 0x10 + lVar11 * 8) = uVar3;
        }
        lVar6 = lVar6 + -4;
      } while (-5 < lVar6);
      return;
    }
  }
  return;
}}
