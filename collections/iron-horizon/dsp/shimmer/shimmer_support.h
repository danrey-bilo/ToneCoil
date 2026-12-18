#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#include <stdexcept>
#include <type_traits>
namespace reyfx::hall_native {inline uint32_t hfBits(float x){uint32_t w;std::memcpy(&w,&x,4);return w;}inline float hfFloat(uint32_t w){float x;std::memcpy(&x,&w,4);return x;}inline int32_t& hi(float*p,unsigned i){return reinterpret_cast<int32_t*>(p)[i];}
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
}
