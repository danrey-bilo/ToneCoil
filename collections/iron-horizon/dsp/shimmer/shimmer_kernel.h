#pragma once
#include "shimmer_support.h"
#include <array>
#include <algorithm>
#include <type_traits>
namespace reyfx::shimmer_native {
using namespace hall_native;
template<class T,class V>T*hp(V p){if constexpr(std::is_pointer_v<V>)return reinterpret_cast<T*>(p);else return reinterpret_cast<T*>(uintptr_t(p));}
inline void Black76Zero(longlong p,int v,uint64_t n){std::memset(reinterpret_cast<void*>(p),v,size_t(n));}
inline float CrtCeilFloat(float v){return std::ceil(v);}
inline float shimmerWindow(longlong p,float x){const auto mode=*reinterpret_cast<const uint64_t*>(p+0x88);if(mode==1)return std::sin((x*3.1415927410125732f)*.5f);if(mode==2)return x;throw std::logic_error("Shimmer window mode");}
void ShimmerNumeric_1ff2c60(longlong p);
void ShimmerNumeric_1ff2d20(longlong p,longlong b,longlong a);
void ShimmerNumeric_1ff3320(longlong p);
void ShimmerNumeric_1ff5140(longlong p);
void ShimmerNumeric_1ff51d0(float *param_1,float *param_2);
void ShimmerNumeric_1ff6c90(float *b,float *a,float gain,float frequency,float q,float rate);
void ShimmerNumeric_1ff7170
               (float *b,float *a,float gain,float db,float frequency,float q,float rate);
void ShimmerNumeric_284d940(longlong p,float value);
void ShimmerNumeric_284da70(longlong p,float value);
void ShimmerNumeric_284db00(longlong p,float value);
void ShimmerNumeric_284db80(longlong p,float value);
void ShimmerNumeric_284dc00(longlong p,float value);
void ShimmerNumeric_284dc90(longlong p,float value);
void ShimmerNumeric_2b83360(longlong p,float value);
void ShimmerNumeric_2b83370(longlong p,float value);
void ShimmerNumeric_2b83380(longlong p,float value);
void ShimmerNumeric_2b83f10(longlong p);
void ShimmerNumeric_2bb6e10(longlong param_1);
void ShimmerNumeric_2bd24d0(longlong param_1);
void ShimmerNumeric_2bd27b0(longlong p,longlong *input,longlong *output,int frames);
void ShimmerNumeric_2bd3080(longlong param_1,float param_2);
void ShimmerNumeric_2bd30c0(longlong param_1,float param_2);
void ShimmerNumeric_2bd3100(longlong param_1,float param_2);
void ShimmerNumeric_2bd3180(longlong p,float value);
void ShimmerNumeric_2bd3190(longlong p,float value);
void ShimmerNumeric_2bd3210(longlong param_1,float param_2);
void ShimmerNumeric_2bd3270(longlong p,uint mode);
void ShimmerNumeric_2bd3280(longlong param_1,float param_2);
void ShimmerNumeric_2ea2d00(longlong param_1);
void ShimmerNumeric_2ea3010(longlong p,float value);
void ShimmerNumeric_2ea3020(longlong p,float value);
void ShimmerNumeric_2f3c2b0(longlong param_1);
void ShimmerNumeric_2f3c5e0(longlong p,longlong q);
void ShimmerNumeric_2f3c630(longlong p,float a,float b,float c,float d,float e,float f);
void ShimmerNumeric_2f3ca60(longlong p,float v);
void ShimmerNumeric_2f3cab0(longlong p,float v);
void ShimmerNumeric_2f3cb00(longlong p,float v);
float ShimmerNumeric_2f3d590(longlong p,float x,float modulation);
float ShimmerNumeric_2f3d8f0(longlong p,float x,float modulation);
void ShimmerNumeric_2f3dc90(longlong param_1);
void ShimmerNumeric_2f3dcd0(longlong param_1);
void ShimmerNumeric_2f3dd10(longlong p);
void ShimmerNumeric_2f3de30(longlong p);
void ShimmerNumeric_2f3e340(longlong p,float value);
void ShimmerNumeric_2f3e350(longlong p,float value);
void ShimmerNumeric_2f3fa60(longlong param_1);
float ShimmerNumeric_2f3fad0(longlong p,float x);
void ShimmerNumeric_2f40200(longlong p,float value);
void ShimmerNumeric_2f40210(float *param_1,float param_2);
void ShimmerNumeric_2f40230(float *param_1,float param_2);
float ShimmerNumeric_2f40280(float x);
float ShimmerNumeric_2f402a0(float x);
float ShimmerNumeric_2f402b0(longlong ring,uint mask,float position);
#define func_0x000181ce1320 ::floorf

void ShimmerNumeric_1ff2c60(longlong p)
{
  *(uint64_t *)(p + 0x14) = 0;
  return;
}

void ShimmerNumeric_1ff2d20(longlong p,longlong b,longlong a)
{
  *(float *)p = *(float *)b;
  *(float *)(p + 4) = *(float *)(b + 4);
  *(float *)(p + 8) = *(float *)(b + 8);
  *(float *)(p + 0xc) = *(float *)a;
  *(float *)(p + 0x10) = *(float *)(a + 4);
  return;
}

void ShimmerNumeric_1ff3320(longlong p)
{
  *(uint64_t *)(p + 0x28) = 0;
  *(uint64_t *)(p + 0x30) = 0;
  return;
}

void ShimmerNumeric_1ff5140(longlong p)
{
  *(float *)(p + 0xc) = 0;
  return;
}

void ShimmerNumeric_1ff51d0(float *param_1,float *param_2)
{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  return;
}

void ShimmerNumeric_1ff6c90(float *b,float *a,float gain,float frequency,float q,float rate)
{
  bool bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  fVar4 = (frequency * 6.2831855f) / rate;
  fVar2 = fVar4;
  if (1.5707964f < fVar4) {
    if (fVar4 <= 3.1415927f) {
      bVar1 = false;
      fVar2 = 3.1415927f - fVar4;
      goto LAB_181ff6d01;
    }
    if (fVar4 <= 4.712389f) {
      bVar1 = false;
      fVar2 = fVar4 - 3.1415927f;
      goto LAB_181ff6d01;
    }
    fVar2 = 6.2831855f - fVar4;
  }
  bVar1 = true;
LAB_181ff6d01:
  fVar2 = fVar2 * fVar2;
  fVar2 = ((((2.4801588e-05f - fVar2 * 2.755732e-07f) * fVar2 - 0.0013888889f) * fVar2 + 0.041666668f) *
           fVar2 - 0.5f) * fVar2 + 1.0f;
  if (!bVar1) {
    fVar2 = -fVar2;
  }
  if (1.5707964f < fVar4) {
    if (3.1415927f < fVar4) {
      bVar1 = false;
      if (4.712389f < fVar4) {
        fVar4 = 6.2831855f - fVar4;
      }
      else {
        fVar4 = fVar4 - 3.1415927f;
      }
    }
    else {
      fVar4 = 3.1415927f - fVar4;
      bVar1 = true;
    }
  }
  else {
    bVar1 = true;
  }
  fVar3 = fVar4 * fVar4;
  fVar4 = (((((2.7557319e-06f - fVar3 * 2.5052108e-08f) * fVar3 - 0.0001984127f) * fVar3 + 0.008333334f)
            * fVar3 - 0.16666667f) * fVar3 + 1.0f) * fVar4;
  if (!bVar1) {
    fVar4 = -fVar4;
  }
  fVar4 = fVar4 / (q + q);
  fVar3 = 1.0f / (fVar4 + 1.0f);
  b[1] = fVar2 * -2.0f * gain * fVar3;
  *b = fVar3 * gain;
  b[2] = fVar3 * gain;
  a[1] = (1.0f - fVar4) * fVar3;
  *a = fVar3 * fVar2 * -2.0f;
  return;
}

void ShimmerNumeric_1ff7170
               (float *b,float *a,float gain,float db,float frequency,float q,float rate)
{
  bool bVar1;
  float v;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  v = nativeDecibels(db * 0.5f);
  fVar4 = (frequency * 6.2831855f) / rate;
  fVar2 = fVar4;
  if (1.5707964f < fVar4) {
    if (fVar4 <= 3.1415927f) {
      bVar1 = false;
      fVar2 = 3.1415927f - fVar4;
      goto LAB_181ff7220;
    }
    if (fVar4 <= 4.712389f) {
      bVar1 = false;
      fVar2 = fVar4 - 3.1415927f;
      goto LAB_181ff7220;
    }
    fVar2 = 6.2831855f - fVar4;
  }
  bVar1 = true;
LAB_181ff7220:
  fVar2 = fVar2 * fVar2;
  fVar2 = ((((2.4801588e-05f - fVar2 * 2.755732e-07f) * fVar2 - 0.0013888889f) * fVar2 + 0.041666668f) *
           fVar2 - 0.5f) * fVar2 + 1.0f;
  if (!bVar1) {
    fVar2 = -fVar2;
  }
  if (1.5707964f < fVar4) {
    if (3.1415927f < fVar4) {
      bVar1 = false;
      if (4.712389f < fVar4) {
        fVar4 = 6.2831855f - fVar4;
      }
      else {
        fVar4 = fVar4 - 3.1415927f;
      }
    }
    else {
      fVar4 = 3.1415927f - fVar4;
      bVar1 = true;
    }
  }
  else {
    bVar1 = true;
  }
  fVar3 = fVar4 * fVar4;
  fVar4 = (((((2.7557319e-06f - fVar3 * 2.5052108e-08f) * fVar3 - 0.0001984127f) * fVar3 + 0.008333334f)
            * fVar3 - 0.16666667f) * fVar3 + 1.0f) * fVar4;
  if (!bVar1) {
    fVar4 = -fVar4;
  }
  if (v < 0.0f) {
    fVar3 = reyfx_sqrtf(v);
  }
  else {
    fVar3 = SQRT(v);
  }
  fVar5 = v + 1.0f;
  fVar6 = v - 1.0f;
  fVar8 = (fVar4 / (q + q)) * (fVar3 + fVar3);
  fVar3 = fVar5 - fVar6 * fVar2;
  fVar4 = fVar6 * fVar2 + fVar5;
  fVar7 = fVar6 - fVar5 * fVar2;
  fVar9 = 1.0f / (fVar3 + fVar8);
  b[2] = (fVar4 - fVar8) * v * gain * fVar9;
  *b = (fVar4 + fVar8) * v * gain * fVar9;
  b[1] = (fVar5 * fVar2 + fVar6) * v * -2.0f * gain * fVar9;
  *a = (fVar7 + fVar7) * fVar9;
  a[1] = (fVar3 - fVar8) * fVar9;
  return;
}

void ShimmerNumeric_284d940(longlong p,float value)
{
  float fVar1;
  float uVar2;
  fVar1 = (float)HallHelper_234a560(hfFloat(0x41200000u),hfFloat(0x42c80000u),value);
  *(float *)(p + 0x644) = fVar1;
  fVar1 = (fVar1 * 0.75f + 0.534f) - 0.5f;
  if (0.0f < fVar1) {
    if (1.0f <= fVar1) {
      fVar1 = 1.0f;
    }
  }
  else {
    fVar1 = 0.0f;
  }
  uVar2 = HallHelper_234a580(0,hfFloat(0x3f800000u),fVar1);
  ShimmerNumeric_2bd3080(ha(p),uVar2);
  fVar1 = (*(float *)(p + 0x644) * 0.75f + 0.601f) - 0.5f;
  if (0.0f < fVar1) {
    if (1.0f <= fVar1) {
      fVar1 = 1.0f;
    }
  }
  else {
    fVar1 = 0.0f;
  }
  uVar2 = HallHelper_234a580(0,hfFloat(0x3f800000u),fVar1);
  ShimmerNumeric_2bd30c0(ha(p),uVar2);
  fVar1 = (*(float *)(p + 0x644) * 0.75f + 0.655f) - 0.5f;
  if (0.0f < fVar1) {
    if (1.0f <= fVar1) {
      fVar1 = 1.0f;
    }
  }
  else {
    fVar1 = 0.0f;
  }
  uVar2 = HallHelper_234a580(0,hfFloat(0x3f800000u),fVar1);
  ShimmerNumeric_2bd3100(ha(p),uVar2);
  return;
}

void ShimmerNumeric_284da70(longlong p,float value)
{
  float fVar1;
  fVar1 = (float)HallHelper_234a560(hfFloat(0x3f800000u),hfFloat(0x40000000u),value);
  *(float *)(p + 0x648) = fVar1;
  fVar1 = fVar1 * 0.5f + 0.5f + 0.0f;
  if (0.0f < fVar1) {
    if (1.0f <= fVar1) {
      fVar1 = 1.0f;
    }
  }
  else {
    fVar1 = 0.0f;
  }
  fVar1 = (float)HallHelper_234a580(0,hfFloat(0x40000000u),fVar1);
  ShimmerNumeric_2bd3270(ha(p),(int)fVar1);
  return;
}

void ShimmerNumeric_284db00(longlong p,float value)
{
  float fVar1;
  fVar1 = (float)HallHelper_234a560(0,hfFloat(0x42c80000u),value);
  *(float *)(p + 0x64c) = fVar1;
  fVar1 = fVar1 + 0.0f + 0.0f;
  if (0.0f < fVar1) {
    if (1.0f <= fVar1) {
      fVar1 = 1.0f;
    }
  }
  else {
    fVar1 = 0.0f;
  }
  fVar1 = (float)HallHelper_234a580(0,hfFloat(0x3f800000u),fVar1);
  ShimmerNumeric_2bd3190(ha(p),fVar1);
  return;
}

void ShimmerNumeric_284db80(longlong p,float value)
{
  float fVar1;
  float uVar2;
  fVar1 = (float)HallHelper_234a560(hfFloat(0xc1400000u),hfFloat(0x41400000u),value);
  *(float *)(p + 0x650) = fVar1;
  fVar1 = fVar1 + 0.0f + 0.0f;
  if (0.0f < fVar1) {
    if (1.0f <= fVar1) {
      fVar1 = 1.0f;
    }
  }
  else {
    fVar1 = 0.0f;
  }
  uVar2 = FUN_18234a630(hfFloat(0x3f000000u),hfFloat(0x40000000u),fVar1);
  ShimmerNumeric_2bd3280(ha(p),uVar2);
  return;
}

void ShimmerNumeric_284dc00(longlong p,float value)
{
  float fVar1;
  float uVar2;
  fVar1 = (float)HallHelper_234a560(0,hfFloat(0x42c80000u),value);
  *(float *)(p + 0x654) = fVar1;
  fVar1 = (fVar1 * 0.5f + 0.303f) - 0.3f;
  if (0.0f < fVar1) {
    if (1.0f <= fVar1) {
      fVar1 = 1.0f;
    }
  }
  else {
    fVar1 = 0.0f;
  }
  uVar2 = HallHelper_234a580(hfFloat(0x3dcccccdu),hfFloat(0x3f800000u),fVar1);
  ShimmerNumeric_2bd3210(ha(p),uVar2);
  return;
}

void ShimmerNumeric_284dc90(longlong p,float value)
{
  float fVar1;
  fVar1 = (float)HallHelper_234a560(0,hfFloat(0x42c80000u),value);
  *(float *)(p + 0x658) = fVar1;
  fVar1 = fVar1 + 0.0f + 0.0f;
  if (0.0f < fVar1) {
    if (1.0f <= fVar1) {
      fVar1 = 1.0f;
    }
  }
  else {
    fVar1 = 0.0f;
  }
  fVar1 = (float)FUN_18234a630(hfFloat(0x3dcccccdu),hfFloat(0x41200000u),fVar1);
  ShimmerNumeric_2bd3180(ha(p),fVar1);
  return;
}

void ShimmerNumeric_2b83360(longlong p,float value)
{
  *(float *)(p + 4) = value;
  return;
}

void ShimmerNumeric_2b83370(longlong p,float value)
{
  *(float *)(p + 8) = value;
  return;
}

void ShimmerNumeric_2b83380(longlong p,float value)
{
  *(float *)(p + 0xc) = value;
  if (*(float *)p != 0.0f) {
    *(float *)(p + 0x10) = value / *(float *)p;
  }
  return;
}

void ShimmerNumeric_2b83f10(longlong p)
{
  ShimmerNumeric_1ff3320(ha(p));
  return;
}

void ShimmerNumeric_2bb6e10(longlong param_1)
{
  ShimmerNumeric_1ff2c60(ha(param_1));
  ShimmerNumeric_1ff2c60(ha(param_1 + 0x1c));
  ShimmerNumeric_1ff5140(ha(param_1 + 0x38));
  ShimmerNumeric_1ff2c60(ha(param_1 + 0x48));
  return;
}

void ShimmerNumeric_2bd24d0(longlong param_1)
{
  ShimmerNumeric_2f3dcd0(ha(param_1 + 0xd8));
  ShimmerNumeric_2f3dc90(ha(param_1 + 0x4c0));
  ShimmerNumeric_2f3dc90(ha(param_1 + 0x580));
  ShimmerNumeric_2f3fa60(ha(param_1 + 0x218));
  ShimmerNumeric_2f3fa60(ha(param_1 + 0x2b0));
  *(float *)(param_1 + 0x18) = 0;
  ShimmerNumeric_2bb6e10(ha(param_1 + 0x3c8));
  ShimmerNumeric_1ff5140(ha(param_1 + 0x42c));
  ShimmerNumeric_1ff5140(ha(param_1 + 0x43c));
  ShimmerNumeric_2f3c2b0(ha(param_1 + 0x490));
  ShimmerNumeric_2ea2d00(ha(param_1 + 0x68));
  *(float *)(param_1 + 0x28) = *(float *)(param_1 + 0x2c);
  FUN_181ff3340(ha(param_1 + 0x30),(double)*(float *)(param_1 + 0x2c));
  ShimmerNumeric_2f3e350(ha(param_1 + 0xd8),*(float *)(param_1 + 0x28));
  ShimmerNumeric_2f3e340(ha(param_1 + 0x4c0),*(float *)(param_1 + 0x28));
  ShimmerNumeric_2f3e340(ha(param_1 + 0x580),*(float *)(param_1 + 0x28));
  return;
}

void ShimmerNumeric_2bd27b0(longlong p,longlong *input,longlong *output,int frames)
{
  float fVar1;
  char cVar2;
  bool bVar3;
  int iVar4;
  longlong lVar5;
  float fVar6;
  float fVar7;
  double dVar8;
  float fVar9;
  double dVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  lVar5 = 0;
  fVar12 = *(float *)(p + 0x18);
  iVar4 = 0;
  if (*(float *)(p + 0x20) != 1.0f) {
    iVar4 = *(int *)(p + 0x1c);
  }
  fVar1 = *(float *)(p + 0x24);
  if (frames < 1) {
    *(float *)(p + 0x18) = fVar12;
  }
  else {
    do {
      if (*(float *)(p + 0x28) != *(float *)(p + 0x2c)) {
        dVar10 = (double)*(float *)(p + 0x2c);
        dVar8 = dVar10 * *(double *)(p + 0x30) + *(double *)(p + 0x58);
        *(double *)(p + 0x58) =
             (dVar10 * *(double *)(p + 0x38) - dVar8 * *(double *)(p + 0x48)) +
             *(double *)(p + 0x60);
        *(double *)(p + 0x60) = dVar10 * *(double *)(p + 0x40) - dVar8 * *(double *)(p + 0x50);
        *(float *)(p + 0x28) = (float)dVar8;
        ShimmerNumeric_2f3e350(ha(p + 0xd8),(float)dVar8);
        ShimmerNumeric_2f3e340(ha(p + 0x4c0),*(float *)(p + 0x28));
        ShimmerNumeric_2f3e340(ha(p + 0x580),*(float *)(p + 0x28));
      }
      fVar7 = *(float *)(p + 0x70) * 6.2831855f;
      if (1.5707964f < fVar7) {
        if (3.1415927f < fVar7) {
          bVar3 = false;
          if (fVar7 <= 4.712389f) {
            fVar7 = fVar7 + -3.1415927f;
            goto LAB_182bd2990;
          }
          fVar6 = 6.2831855f;
          bVar3 = false;
        }
        else {
          fVar6 = 3.1415927f;
          bVar3 = true;
        }
        fVar7 = fVar6 - fVar7;
      }
      else {
        bVar3 = true;
      }
LAB_182bd2990:
      fVar6 = fVar7 * fVar7;
      fVar7 = (((((2.7557319e-06f - fVar6 * 2.5052108e-08f) * fVar6 - 0.0001984127f) * fVar6 +
                0.008333334f) * fVar6 - 0.16666667f) * fVar6 + 1.0f) * fVar7;
      if (!bVar3) {
        fVar7 = -fVar7;
      }
      fVar6 = *(float *)(p + 0x70) + *(float *)(p + 0x78);
      *(float *)(p + 0x70) = fVar6;
      if (1.0f < fVar6) {
        *(float *)(p + 0x70) = fVar6 - 1.0f;
      }
      _DAT_1853f43d0 = _DAT_1853f43d0 * 0x41c64e6d + 0x3039;
      dVar8 = (double)((float)(_DAT_1853f43d0 & 0x3fffffff) * 1.8626451e-09f - 1.0f);
      dVar10 = dVar8 * *(double *)(p + 0x80) + *(double *)(p + 0xa8);
      fVar6 = (float)dVar10;
      *(double *)(p + 0xa8) =
           (dVar8 * *(double *)(p + 0x88) - dVar10 * *(double *)(p + 0x98)) + *(double *)(p + 0xb0);
      *(double *)(p + 0xb0) = dVar8 * *(double *)(p + 0x90) - dVar10 * *(double *)(p + 0xa0);
      if (fVar6 < 1.0f) {
        if (fVar6 <= -1.0f) {
          fVar6 = -1.0f;
        }
      }
      else {
        fVar6 = 1.0f;
      }
      fVar7 = fVar6 * *(float *)(p + 0xb8) + fVar7 * *(float *)(p + 0x6c);
      fVar6 = fVar7 * *(float *)(p + 0xc0) + *(float *)(p + 0xcc);
      *(float *)(p + 0xcc) = fVar7 * *(float *)(p + 0xc4) - fVar6 * *(float *)(p + 200);
      fVar7 = *(float *)(p + 0xd4);
      fVar6 = fVar7 * fVar6;
      if (fVar7 <= fVar6) {
        fVar6 = fVar7;
      }
      if (fVar6 <= -fVar7) {
        fVar6 = -fVar7;
      }
      fVar7 = (*(float *)(input[1] + lVar5 * 4) + *(float *)(*input + lVar5 * 4)) * 0.5f;
      fVar11 = fVar7 * *(float *)(p + 0x3c8) + *(float *)(p + 0x3dc);
      fVar9 = fVar11 * *(float *)(p + 0x3e4) + *(float *)(p + 0x3f8);
      *(float *)(p + 0x3dc) =
           (fVar7 * *(float *)(p + 0x3cc) - fVar11 * *(float *)(p + 0x3d4)) + *(float *)(p + 0x3e0);
      *(float *)(p + 0x3e0) = fVar7 * *(float *)(p + 0x3d0) - fVar11 * *(float *)(p + 0x3d8);
      *(float *)(p + 0x3f8) =
           (fVar11 * *(float *)(p + 1000) - fVar9 * *(float *)(p + 0x3f0)) + *(float *)(p + 0x3fc);
      *(float *)(p + 0x3fc) = fVar11 * *(float *)(p + 0x3ec) - fVar9 * *(float *)(p + 0x3f4);
      fVar11 = fVar9 * *(float *)(p + 0x400) + *(float *)(p + 0x40c);
      fVar7 = fVar11 * *(float *)(p + 0x410) + *(float *)(p + 0x424);
      *(float *)(p + 0x40c) = fVar9 * *(float *)(p + 0x404) - fVar11 * *(float *)(p + 0x408);
      *(float *)(p + 0x424) =
           (fVar11 * *(float *)(p + 0x414) - fVar7 * *(float *)(p + 0x41c)) + *(float *)(p + 0x428);
      *(float *)(p + 0x428) = fVar11 * *(float *)(p + 0x418) - fVar7 * *(float *)(p + 0x420);
      fVar7 = ShimmerNumeric_2f3d8f0(ha(p + 0xd8),fVar7 + fVar12,fVar6);
      if (iVar4 == 1) {
        cVar2 = *(char *)(p + 0x2ac);
        *(uint8_t *)(p + 0x2ac) = 0;
        if (cVar2 != '\0') {
          _DAT_1853f43d0 = _DAT_1853f43d0 * 0x41c64e6d + 0x3039;
          fVar12 = ((float)(_DAT_1853f43d0 & 0x3fffffff) * 1.8626451e-09f - 1.0f) * *(float *)(p + 8)
                   + *(float *)(p + 4);
          ShimmerNumeric_2f40210(hp<float>(p + 0x218),fVar12);
          ShimmerNumeric_2f40230(hp<float>(p + 0x218),fVar12);
        }
        fVar12 = ShimmerNumeric_2f3fad0(ha(p + 0x218),fVar7);
      }
      else {
        fVar12 = fVar7;
        if (iVar4 == 2) {
          cVar2 = *(char *)(p + 0x2ac);
          *(uint8_t *)(p + 0x2ac) = 0;
          if (cVar2 != '\0') {
            _DAT_1853f43d0 = _DAT_1853f43d0 * 0x41c64e6d + 0x3039;
            fVar12 = ((float)(_DAT_1853f43d0 & 0x3fffffff) * 1.8626451e-09f - 1.0f) *
                     *(float *)(p + 8) + *(float *)(p + 4);
            ShimmerNumeric_2f40210(hp<float>(p + 0x218),fVar12);
            ShimmerNumeric_2f40230(hp<float>(p + 0x218),fVar12);
          }
          cVar2 = *(char *)(p + 0x344);
          *(uint8_t *)(p + 0x344) = 0;
          if (cVar2 != '\0') {
            _DAT_1853f43d0 = _DAT_1853f43d0 * 0x41c64e6d + 0x3039;
            fVar12 = ((float)(_DAT_1853f43d0 & 0x3fffffff) * 1.8626451e-09f - 1.0f) *
                     *(float *)(p + 8) + *(float *)(p + 4);
            ShimmerNumeric_2f40210(hp<float>(p + 0x2b0),fVar12);
            ShimmerNumeric_2f40230(hp<float>(p + 0x2b0),fVar12);
          }
          fVar12 = ShimmerNumeric_2f3fad0(ha(p + 0x2b0),fVar7);
          fVar9 = ShimmerNumeric_2f3fad0(ha(p + 0x218),fVar7);
          fVar12 = (fVar9 + fVar12) * 0.707f;
        }
      }
      fVar9 = fVar12 * *(float *)(p + 0x42c) + *(float *)(p + 0x438);
      fVar13 = fVar9 * *(float *)(p + 0x43c) + *(float *)(p + 0x448);
      fVar11 = fVar13 * *(float *)(p + 0x4ac) + *(float *)(p + 0x4b8);
      *(float *)(p + 0x438) = fVar12 * *(float *)(p + 0x430) - fVar9 * *(float *)(p + 0x434);
      fVar12 = fVar13 * *(float *)(p + 0x49c) + *(float *)(p + 0x4a8);
      *(float *)(p + 0x448) = fVar9 * *(float *)(p + 0x440) - fVar13 * *(float *)(p + 0x444);
      *(float *)(p + 0x4a8) = fVar13 * *(float *)(p + 0x4a0) - fVar12 * *(float *)(p + 0x4a4);
      *(float *)(p + 0x4b8) = fVar13 * *(float *)(p + 0x4b0) - fVar11 * *(float *)(p + 0x4b4);
      fVar12 = (fVar13 - (fVar11 + fVar12)) * *(float *)(p + 0x494) + fVar12 * *(float *)(p + 0x490)
               + fVar11 * *(float *)(p + 0x498);
      fVar9 = ShimmerNumeric_2f3d590(ha(p + 0x4c0),fVar7,fVar6);
      *(float *)(*output + lVar5 * 4) = fVar9 * fVar1;
      fVar7 = ShimmerNumeric_2f3d590(ha(p + 0x580),fVar7,fVar6);
      *(float *)(output[1] + lVar5 * 4) = fVar7 * fVar1;
      lVar5 = lVar5 + 1;
    } while (lVar5 < frames);
    *(float *)(p + 0x18) = fVar12;
  }
  return;
}

void ShimmerNumeric_2bd3080(longlong param_1,float param_2)
{
  ShimmerNumeric_2f3ca60(ha(param_1 + 0x44c),param_2);
  ShimmerNumeric_2f3c5e0(ha(param_1 + 0x490),ha(param_1 + 0x44c));
  return;
}

void ShimmerNumeric_2bd30c0(longlong param_1,float param_2)
{
  ShimmerNumeric_2f3cab0(ha(param_1 + 0x44c),param_2);
  ShimmerNumeric_2f3c5e0(ha(param_1 + 0x490),ha(param_1 + 0x44c));
  return;
}

void ShimmerNumeric_2bd3100(longlong param_1,float param_2)
{
  ShimmerNumeric_2f3cb00(ha(param_1 + 0x44c),param_2);
  ShimmerNumeric_2f3c5e0(ha(param_1 + 0x490),ha(param_1 + 0x44c));
  return;
}

void ShimmerNumeric_2bd3180(longlong p,float value)
{
  ShimmerNumeric_2ea3010(ha(p + 0x68),value);
  return;
}

void ShimmerNumeric_2bd3190(longlong p,float value)
{
  ShimmerNumeric_2ea3020(ha(p + 0x68),value);
  return;
}

void ShimmerNumeric_2bd3210(longlong param_1,float param_2)
{
  *(float *)(param_1 + 0x2c) = param_2;
  return;
}

void ShimmerNumeric_2bd3270(longlong p,uint mode)
{
  *(uint *)(p + 0x1c) = mode;
  return;
}

void ShimmerNumeric_2bd3280(longlong param_1,float param_2)
{
  *(float *)(param_1 + 0x20) = param_2;
  ShimmerNumeric_2f40200(ha(param_1 + 0x218),param_2);
  ShimmerNumeric_2f40200(ha(param_1 + 0x2b0),1.0f / *(float *)(param_1 + 0x20));
  return;
}

void ShimmerNumeric_2ea2d00(longlong param_1)
{
  ShimmerNumeric_2b83370(ha(param_1),*(float *)(param_1 + 0x68));
  ShimmerNumeric_2b83f10(ha(param_1 + 0x18));
  ShimmerNumeric_1ff5140(ha(param_1 + 0x58));
  return;
}

void ShimmerNumeric_2ea3010(longlong p,float value)
{
  ShimmerNumeric_2b83380(ha(p),value);
  return;
}

void ShimmerNumeric_2ea3020(longlong p,float value)
{
  ShimmerNumeric_2b83360(ha(p),value);
  return;
}

void ShimmerNumeric_2f3c2b0(longlong param_1)
{
  ShimmerNumeric_1ff5140(ha(param_1 + 0xc));
  ShimmerNumeric_1ff5140(ha(param_1 + 0x1c));
  return;
}

void ShimmerNumeric_2f3c5e0(longlong p,longlong q)
{
  *(float *)p = *(float *)q;
  *(float *)(p + 4) = *(float *)(q + 4);
  *(float *)(p + 8) = *(float *)(q + 8);
  ShimmerNumeric_1ff51d0(hp<float>(p + 0xc),hp<float>(q + 0xc));
  ShimmerNumeric_1ff51d0(hp<float>(p + 0x1c),hp<float>(q + 0x1c));
  return;
}

void ShimmerNumeric_2f3c630(longlong p,float a,float b,float c,float d,float e,float f)
{
alignas(32)std::array<unsigned char,232>nativeStack{};

  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
auto*afStack_c8=reinterpret_cast<float *>(nativeStack.data()+0);
auto&uStack_c0=*reinterpret_cast<uint64_t *>(nativeStack.data()+8);
auto&uStack_b8=*reinterpret_cast<ulonglong *>(nativeStack.data()+16);
  fVar2 = b * 6.2831855f;
  if (b == 0.0f) {
    HallCtl_1ff5190(ha(p + 0xc),1.0f,0.0f,0.0f);
  }
  else {
    Phase90FirstDesign(hp<float>((float *)&uStack_c0),hp<float>(afStack_c8),fVar2,0.0f,fVar2,1.0f,a);
    FUN_181ff51b0(ha(p + 0xc),ha((longlong)&uStack_c0),ha((longlong)afStack_c8));
  }
  if (c == 0.0f) {
    HallCtl_1ff5190(ha(p + 0x1c),1.0f,0.0f,0.0f);
  }
  else {
    Phase90FirstDesign(hp<float>((float *)&uStack_c0),hp<float>(afStack_c8),0.0f,1.0f,c * 6.2831855f,1.0f,a);
    FUN_181ff51b0(ha(p + 0x1c),ha((longlong)&uStack_c0),ha((longlong)afStack_c8));
  }
  fVar2 = c * 6.2831855f * fVar2;
  afStack_c8[0] = 0.0f;
  afStack_c8[1] = 0.0f;
  uStack_c0 = 0;
  if (fVar2 < 0.0f) {
    fVar2 = reyfx_sqrtf(fVar2);
  }
  else {
    fVar2 = SQRT(fVar2);
  }
  FUN_181ff53b0(ha(p + 0xc),fVar2 / a,ha((longlong)afStack_c8));
  FUN_181ff53b0(ha(p + 0x1c),fVar2 / a,ha((longlong)&uStack_c0));
  fVar6 = (0.0f - afStack_c8[1]) - reinterpret_cast<float*>(&uStack_c0)[1];
  fVar5 = (1.0f - afStack_c8[0]) - reinterpret_cast<float*>(&uStack_c0)[0];
  fVar3 = (reinterpret_cast<float*>(&uStack_c0)[0] * f - reinterpret_cast<float*>(&uStack_c0)[1] * 0.0f) + (afStack_c8[0] * d - afStack_c8[1] * 0.0f)
  ;
  fVar1 = reinterpret_cast<float*>(&uStack_c0)[1] * f + reinterpret_cast<float*>(&uStack_c0)[0] * 0.0f + afStack_c8[1] * d + afStack_c8[0] * 0.0f;
  fVar4 = fVar6 * fVar6 + fVar5 * fVar5;
  fVar2 = (e * e - fVar1 * fVar1) * (fVar5 * fVar5) + (fVar5 + fVar5) * fVar6 * fVar3 * fVar1 +
          (e * e - fVar3 * fVar3) * (fVar6 * fVar6);
  if ((fVar2 < 0.0f) || (fVar4 == 0.0f)) {
    fVar2 = 0.0f;
  }
  else {
    if (fVar2 < 0.0f) {
      fVar2 = reyfx_sqrtf(fVar2);
    }
    else {
      fVar2 = SQRT(fVar2);
    }
    fVar2 = ((fVar2 - fVar3 * fVar5) - fVar1 * fVar6) * (1.0f / fVar4);
    if (fVar2 <= 0.0f) {
      fVar2 = 0.0f;
    }
  }
  *(float *)p = d;
  *(float *)(p + 8) = f;
  *(float *)(p + 4) = fVar2;
  return;
}

void ShimmerNumeric_2f3ca60(longlong p,float v)
{
  *(float *)(p + 0x38) = v;
  ShimmerNumeric_2f3c630(ha(p),*(float *)(p + 0x2c),*(float *)(p + 0x30),*(float *)(p + 0x34),v,
                *(float *)(p + 0x3c),*(float *)(p + 0x40));
  return;
}

void ShimmerNumeric_2f3cab0(longlong p,float v)
{
  *(float *)(p + 0x3c) = v;
  ShimmerNumeric_2f3c630(ha(p),*(float *)(p + 0x2c),*(float *)(p + 0x30),*(float *)(p + 0x34),
                *(float *)(p + 0x38),v,*(float *)(p + 0x40));
  return;
}

void ShimmerNumeric_2f3cb00(longlong p,float v)
{
  *(float *)(p + 0x40) = v;
  ShimmerNumeric_2f3c630(ha(p),*(float *)(p + 0x2c),*(float *)(p + 0x30),*(float *)(p + 0x34),
                *(float *)(p + 0x38),*(float *)(p + 0x3c),v);
  return;
}

float ShimmerNumeric_2f3d590(longlong p,float x,float modulation)
{
  ulonglong uVar1;
  longlong lVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  longlong lVar6;
  uint uVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  puVar5 = (uint *)(p + 0x6c);
  lVar6 = 2;
  uVar7 = *(int *)(p + 0x58) - 1;
  uVar1 = (longlong)*(int *)(p + 0x58) - 1;
  fVar12 = x * *(float *)(p + 0x30) + *(float *)(p + 0x3c);
  *(float *)(p + 0x3c) = x * *(float *)(p + 0x34) - fVar12 * *(float *)(p + 0x38);
  do {
    fVar9 = *(float *)(p + 0x28);
    lVar2 = *(longlong *)(p + 0x50);
    fVar8 = (float)(int)puVar5[-3] + modulation;
    iVar4 = (int)fVar8;
    fVar10 = (float)iVar4;
    fVar11 = fVar10;
    if (fVar8 < fVar10) {
      fVar11 = fVar10 + -1.0f;
    }
    iVar3 = iVar4 + -1;
    if (fVar10 <= fVar8) {
      iVar3 = iVar4;
    }
    fVar10 = ((fVar8 - fVar11) / (2.0f - (fVar8 - fVar11))) *
             (*(float *)(lVar2 + ((longlong)iVar3 + 1U & uVar1) * 4) - hfFloat(puVar5[-2])) +
             *(float *)(lVar2 + (uVar1 & (longlong)iVar3) * 4);
    puVar5[-2] = hfBits(fVar10);
    fVar10 = fVar10 - fVar9 * fVar12;
    *(float *)(lVar2 + (longlong)(int)puVar5[-4] * 4) = fVar10 * fVar9 + fVar12;
    puVar5[-4] = puVar5[-4] + 1 & uVar7;
    puVar5[-3] = puVar5[-3] + 1 & uVar7;
    fVar12 = *(float *)(p + 0x28);
    lVar2 = *(longlong *)(p + 0x50);
    fVar8 = (float)(int)*puVar5 - modulation;
    iVar4 = (int)fVar8;
    fVar11 = (float)iVar4;
    fVar9 = fVar11;
    if (fVar8 < fVar11) {
      fVar9 = fVar11 + -1.0f;
    }
    iVar3 = iVar4 + -1;
    if (fVar11 <= fVar8) {
      iVar3 = iVar4;
    }
    fVar8 = ((fVar8 - fVar9) / (2.0f - (fVar8 - fVar9))) *
            (*(float *)(lVar2 + ((longlong)iVar3 + 1U & uVar1) * 4) - hfFloat(puVar5[1])) +
            *(float *)(lVar2 + (uVar1 & (longlong)iVar3) * 4);
    puVar5[1] = hfBits(fVar8);
    fVar8 = fVar8 - fVar10 * fVar12;
    *(float *)(lVar2 + (longlong)(int)puVar5[-1] * 4) = fVar8 * fVar12 + fVar10;
    puVar5[-1] = puVar5[-1] + 1 & uVar7;
    *puVar5 = *puVar5 + 1 & uVar7;
    fVar12 = *(float *)(p + 0x28);
    lVar2 = *(longlong *)(p + 0x50);
    fVar10 = (float)(int)puVar5[3] + modulation;
    iVar4 = (int)fVar10;
    fVar11 = (float)iVar4;
    fVar9 = fVar11;
    if (fVar10 < fVar11) {
      fVar9 = fVar11 + -1.0f;
    }
    iVar3 = iVar4 + -1;
    if (fVar11 <= fVar10) {
      iVar3 = iVar4;
    }
    fVar10 = ((fVar10 - fVar9) / (2.0f - (fVar10 - fVar9))) *
             (*(float *)(lVar2 + ((longlong)iVar3 + 1U & uVar1) * 4) - hfFloat(puVar5[4])) +
             *(float *)(lVar2 + (uVar1 & (longlong)iVar3) * 4);
    puVar5[4] = hfBits(fVar10);
    fVar10 = fVar10 - fVar8 * fVar12;
    *(float *)(lVar2 + (longlong)(int)puVar5[2] * 4) = fVar10 * fVar12 + fVar8;
    puVar5[2] = puVar5[2] + 1 & uVar7;
    puVar5[3] = puVar5[3] + 1 & uVar7;
    fVar9 = *(float *)(p + 0x28);
    lVar2 = *(longlong *)(p + 0x50);
    fVar8 = (float)(int)puVar5[6] - modulation;
    iVar4 = (int)fVar8;
    fVar11 = (float)iVar4;
    fVar12 = fVar11;
    if (fVar8 < fVar11) {
      fVar12 = fVar11 + -1.0f;
    }
    iVar3 = iVar4 + -1;
    if (fVar11 <= fVar8) {
      iVar3 = iVar4;
    }
    fVar12 = ((fVar8 - fVar12) / (2.0f - (fVar8 - fVar12))) *
             (*(float *)(lVar2 + ((longlong)iVar3 + 1U & uVar1) * 4) - hfFloat(puVar5[7])) +
             *(float *)(lVar2 + (uVar1 & (longlong)iVar3) * 4);
    puVar5[7] = hfBits(fVar12);
    fVar12 = fVar12 - fVar10 * fVar9;
    *(float *)(lVar2 + (longlong)(int)puVar5[5] * 4) = fVar12 * fVar9 + fVar10;
    puVar5[5] = puVar5[5] + 1 & uVar7;
    puVar5[6] = puVar5[6] + 1 & uVar7;
    puVar5 = puVar5 + 0xc;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  fVar9 = fVar12 * *(float *)(p + 0x40) + *(float *)(p + 0x4c);
  *(float *)(p + 0x4c) = fVar12 * *(float *)(p + 0x44) - fVar9 * *(float *)(p + 0x48);
  return fVar9;
}

float ShimmerNumeric_2f3d8f0(longlong p,float x,float modulation)
{
  ulonglong uVar1;
  longlong lVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  longlong lVar6;
  uint uVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  puVar5 = (uint *)(p + 0x8c);
  lVar6 = 4;
  uVar7 = *(int *)(p + 0x78) - 1;
  uVar1 = (longlong)*(int *)(p + 0x78) - 1;
  fVar12 = x * *(float *)(p + 0x50) + *(float *)(p + 0x5c);
  *(float *)(p + 0x5c) = x * *(float *)(p + 0x54) - fVar12 * *(float *)(p + 0x58);
  do {
    fVar9 = *(float *)(p + 0x48);
    lVar2 = *(longlong *)(p + 0x70);
    fVar8 = (float)(int)puVar5[-3] + modulation;
    iVar4 = (int)fVar8;
    fVar10 = (float)iVar4;
    fVar11 = fVar10;
    if (fVar8 < fVar10) {
      fVar11 = fVar10 + -1.0f;
    }
    iVar3 = iVar4 + -1;
    if (fVar10 <= fVar8) {
      iVar3 = iVar4;
    }
    fVar10 = ((fVar8 - fVar11) / (2.0f - (fVar8 - fVar11))) *
             (*(float *)(lVar2 + ((longlong)iVar3 + 1U & uVar1) * 4) - hfFloat(puVar5[-2])) +
             *(float *)(lVar2 + (uVar1 & (longlong)iVar3) * 4);
    puVar5[-2] = hfBits(fVar10);
    fVar10 = fVar10 - fVar9 * fVar12;
    *(float *)(lVar2 + (longlong)(int)puVar5[-4] * 4) = fVar10 * fVar9 + fVar12;
    puVar5[-4] = puVar5[-4] + 1 & uVar7;
    puVar5[-3] = puVar5[-3] + 1 & uVar7;
    fVar12 = *(float *)(p + 0x48);
    lVar2 = *(longlong *)(p + 0x70);
    fVar8 = (float)(int)*puVar5 - modulation;
    iVar4 = (int)fVar8;
    fVar11 = (float)iVar4;
    fVar9 = fVar11;
    if (fVar8 < fVar11) {
      fVar9 = fVar11 + -1.0f;
    }
    iVar3 = iVar4 + -1;
    if (fVar11 <= fVar8) {
      iVar3 = iVar4;
    }
    fVar8 = ((fVar8 - fVar9) / (2.0f - (fVar8 - fVar9))) *
            (*(float *)(lVar2 + ((longlong)iVar3 + 1U & uVar1) * 4) - hfFloat(puVar5[1])) +
            *(float *)(lVar2 + (uVar1 & (longlong)iVar3) * 4);
    puVar5[1] = hfBits(fVar8);
    fVar8 = fVar8 - fVar10 * fVar12;
    *(float *)(lVar2 + (longlong)(int)puVar5[-1] * 4) = fVar8 * fVar12 + fVar10;
    puVar5[-1] = puVar5[-1] + 1 & uVar7;
    *puVar5 = *puVar5 + 1 & uVar7;
    fVar12 = *(float *)(p + 0x48);
    lVar2 = *(longlong *)(p + 0x70);
    fVar10 = (float)(int)puVar5[3] + modulation;
    iVar4 = (int)fVar10;
    fVar11 = (float)iVar4;
    fVar9 = fVar11;
    if (fVar10 < fVar11) {
      fVar9 = fVar11 + -1.0f;
    }
    iVar3 = iVar4 + -1;
    if (fVar11 <= fVar10) {
      iVar3 = iVar4;
    }
    fVar10 = ((fVar10 - fVar9) / (2.0f - (fVar10 - fVar9))) *
             (*(float *)(lVar2 + ((longlong)iVar3 + 1U & uVar1) * 4) - hfFloat(puVar5[4])) +
             *(float *)(lVar2 + (uVar1 & (longlong)iVar3) * 4);
    puVar5[4] = hfBits(fVar10);
    fVar10 = fVar10 - fVar8 * fVar12;
    *(float *)(lVar2 + (longlong)(int)puVar5[2] * 4) = fVar10 * fVar12 + fVar8;
    puVar5[2] = puVar5[2] + 1 & uVar7;
    puVar5[3] = puVar5[3] + 1 & uVar7;
    fVar9 = *(float *)(p + 0x48);
    lVar2 = *(longlong *)(p + 0x70);
    fVar8 = (float)(int)puVar5[6] - modulation;
    iVar4 = (int)fVar8;
    fVar11 = (float)iVar4;
    fVar12 = fVar11;
    if (fVar8 < fVar11) {
      fVar12 = fVar11 + -1.0f;
    }
    iVar3 = iVar4 + -1;
    if (fVar11 <= fVar8) {
      iVar3 = iVar4;
    }
    fVar12 = ((fVar8 - fVar12) / (2.0f - (fVar8 - fVar12))) *
             (*(float *)(lVar2 + ((longlong)iVar3 + 1U & uVar1) * 4) - hfFloat(puVar5[7])) +
             *(float *)(lVar2 + (uVar1 & (longlong)iVar3) * 4);
    puVar5[7] = hfBits(fVar12);
    fVar12 = fVar12 - fVar10 * fVar9;
    *(float *)(lVar2 + (longlong)(int)puVar5[5] * 4) = fVar12 * fVar9 + fVar10;
    puVar5[5] = puVar5[5] + 1 & uVar7;
    puVar5[6] = puVar5[6] + 1 & uVar7;
    puVar5 = puVar5 + 0xc;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  fVar9 = fVar12 * *(float *)(p + 0x60) + *(float *)(p + 0x6c);
  *(float *)(p + 0x6c) = fVar12 * *(float *)(p + 100) - fVar9 * *(float *)(p + 0x68);
  return fVar9;
}

void ShimmerNumeric_2f3dc90(longlong param_1)
{
  Black76Zero(ha(*(longlong *)(param_1 + 0x50)),0,ha((longlong)*(int *)(param_1 + 0x58) << 2));
  ShimmerNumeric_1ff5140(ha(param_1 + 0x30));
  ShimmerNumeric_1ff5140(ha(param_1 + 0x40));
  return;
}

void ShimmerNumeric_2f3dcd0(longlong param_1)
{
  Black76Zero(ha(*(longlong *)(param_1 + 0x70)),0,ha((longlong)*(int *)(param_1 + 0x78) << 2));
  ShimmerNumeric_1ff5140(ha(param_1 + 0x50));
  ShimmerNumeric_1ff5140(ha(param_1 + 0x60));
  return;
}

void ShimmerNumeric_2f3dd10(longlong p)
{
  uint uVar1;
  float fVar2;
  fVar2 = *(float *)(p + 0x2c) * *(float *)p;
  uVar1 = *(int *)(p + 0x58) - 1;
  *(uint *)(p + 0x60) = *(int *)(p + 0x5c) - (int)(fVar2 * *(float *)(p + 4) + 0.5f) & uVar1;
  *(uint *)(p + 0x6c) = *(int *)(p + 0x68) - (int)(fVar2 * *(float *)(p + 8) + 0.5f) & uVar1;
  *(uint *)(p + 0x78) = *(int *)(p + 0x74) - (int)(fVar2 * *(float *)(p + 0xc) + 0.5f) & uVar1;
  *(uint *)(p + 0x84) = *(int *)(p + 0x80) - (int)(fVar2 * *(float *)(p + 0x10) + 0.5f) & uVar1;
  *(uint *)(p + 0x90) = *(int *)(p + 0x8c) - (int)(fVar2 * *(float *)(p + 0x14) + 0.5f) & uVar1;
  *(uint *)(p + 0x9c) = *(int *)(p + 0x98) - (int)(fVar2 * *(float *)(p + 0x18) + 0.5f) & uVar1;
  *(uint *)(p + 0xa8) = *(int *)(p + 0xa4) - (int)(fVar2 * *(float *)(p + 0x1c) + 0.5f) & uVar1;
  *(uint *)(p + 0xb4) = *(int *)(p + 0xb0) - (int)(fVar2 * *(float *)(p + 0x20) + 0.5f) & uVar1;
  return;
}

void ShimmerNumeric_2f3de30(longlong p)
{
  uint uVar1;
  float fVar2;
  fVar2 = *(float *)(p + 0x4c) * *(float *)p;
  uVar1 = *(int *)(p + 0x78) - 1;
  *(uint *)(p + 0x80) = *(int *)(p + 0x7c) - (int)(fVar2 * *(float *)(p + 4) + 0.5f) & uVar1;
  *(uint *)(p + 0x8c) = *(int *)(p + 0x88) - (int)(fVar2 * *(float *)(p + 8) + 0.5f) & uVar1;
  *(uint *)(p + 0x98) = *(int *)(p + 0x94) - (int)(fVar2 * *(float *)(p + 0xc) + 0.5f) & uVar1;
  *(uint *)(p + 0xa4) = *(int *)(p + 0xa0) - (int)(fVar2 * *(float *)(p + 0x10) + 0.5f) & uVar1;
  *(uint *)(p + 0xb0) = *(int *)(p + 0xac) - (int)(fVar2 * *(float *)(p + 0x14) + 0.5f) & uVar1;
  *(uint *)(p + 0xbc) = *(int *)(p + 0xb8) - (int)(fVar2 * *(float *)(p + 0x18) + 0.5f) & uVar1;
  *(uint *)(p + 200) = *(int *)(p + 0xc4) - (int)(fVar2 * *(float *)(p + 0x1c) + 0.5f) & uVar1;
  *(uint *)(p + 0xd4) = *(int *)(p + 0xd0) - (int)(fVar2 * *(float *)(p + 0x20) + 0.5f) & uVar1;
  *(uint *)(p + 0xe0) = *(int *)(p + 0xdc) - (int)(fVar2 * *(float *)(p + 0x24) + 0.5f) & uVar1;
  *(uint *)(p + 0xec) = *(int *)(p + 0xe8) - (int)(fVar2 * *(float *)(p + 0x28) + 0.5f) & uVar1;
  *(uint *)(p + 0xf8) = *(int *)(p + 0xf4) - (int)(fVar2 * *(float *)(p + 0x2c) + 0.5f) & uVar1;
  *(uint *)(p + 0x104) = *(int *)(p + 0x100) - (int)(fVar2 * *(float *)(p + 0x30) + 0.5f) & uVar1;
  *(uint *)(p + 0x110) = *(int *)(p + 0x10c) - (int)(fVar2 * *(float *)(p + 0x34) + 0.5f) & uVar1;
  *(uint *)(p + 0x11c) = *(int *)(p + 0x118) - (int)(fVar2 * *(float *)(p + 0x38) + 0.5f) & uVar1;
  *(uint *)(p + 0x128) = *(int *)(p + 0x124) - (int)(fVar2 * *(float *)(p + 0x3c) + 0.5f) & uVar1;
  *(uint *)(p + 0x134) = *(int *)(p + 0x130) - (int)(fVar2 * *(float *)(p + 0x40) + 0.5f) & uVar1;
  return;
}

void ShimmerNumeric_2f3e340(longlong p,float value)
{
  *(float *)(p + 0x2c) = value;
  ShimmerNumeric_2f3dd10(ha(p));
  return;
}

void ShimmerNumeric_2f3e350(longlong p,float value)
{
  *(float *)(p + 0x4c) = value;
  ShimmerNumeric_2f3de30(ha(p));
  return;
}

void ShimmerNumeric_2f3fa60(longlong param_1)
{
  Black76Zero(ha(*(longlong *)(param_1 + 0x10)),0,ha((longlong)*(int *)(param_1 + 8) << 2));
  *(float *)(param_1 + 0x1c) = 0;
  *(int *)(param_1 + 0x18) = (int)(*(float *)(param_1 + 0x3c) + 1.0f);
  ShimmerNumeric_1ff2c60(ha(param_1 + 0x40));
  ShimmerNumeric_1ff2c60(ha(param_1 + 0x5c));
  *(uint64_t *)(param_1 + 0x78) = 0;
  *(float *)(param_1 + 0x80) = 0;
  *(uint8_t *)(param_1 + 0x94) = 0;
  return;
}

float ShimmerNumeric_2f3fad0(longlong p,float x)
{
alignas(32)std::array<unsigned char,224>nativeStack{};

  uint uVar2;
  uint64_t pcVar3;
  uint uVar4;
  uint mask;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float rate;
auto*afStack_c0=reinterpret_cast<float *>(nativeStack.data()+0);
auto*afStack_b8=reinterpret_cast<float *>(nativeStack.data()+8);
auto&uStack_a8=*reinterpret_cast<ulonglong *>(nativeStack.data()+24);
  fVar7 = *(float *)(p + 0x24);
  rate = ABS(fVar7);
  fVar11 = (float)*(int *)(p + 0x18) - *(float *)(p + 0x1c);
  fVar5 = (float)*(int *)(p + 8);
  if (fVar11 < 0.0f) {
    fVar11 = fVar11 + fVar5;
  }
  if (fVar5 <= fVar11) {
    fVar11 = fVar11 - fVar5;
  }
  if (*(float *)(p + 0x78) != *(float *)(p + 0x7c)) goto LAB_182f3fe8b;
  fVar5 = *(float *)(p + 0x20);
  if (fVar7 != fVar5) {
    rate = ABS(fVar5);
    if (rate < 1.0f) {
      ShimmerNumeric_1ff7170(hp<float>(afStack_b8),hp<float>(afStack_c0),1.0f,-24.0f,0.5f,0.707f,1.0f / rate);
      ShimmerNumeric_1ff2d20(ha(p + 0x40),ha((longlong)afStack_b8),ha((longlong)afStack_c0));
      ShimmerNumeric_1ff6c90(hp<float>(afStack_b8),hp<float>(afStack_c0),1.0f,0.5f,0.707f,1.0f / rate);
      ShimmerNumeric_1ff2d20(ha(p + 0x5c),ha((longlong)afStack_b8),ha((longlong)afStack_c0));
    }
    fVar7 = fVar5;
    if (1.0f < rate) {
      ShimmerNumeric_1ff7170(hp<float>(afStack_b8),hp<float>(afStack_c0),1.0f,-24.0f,0.5f,0.707f,rate);
      ShimmerNumeric_1ff2d20(ha(p + 0x40),ha((longlong)afStack_b8),ha((longlong)afStack_c0));
      ShimmerNumeric_1ff6c90(hp<float>(afStack_b8),hp<float>(afStack_c0),1.0f,0.5f,0.707f,rate);
      ShimmerNumeric_1ff2d20(ha(p + 0x5c),ha((longlong)afStack_b8),ha((longlong)afStack_c0));
    }
  }
  fVar5 = 1.0f - fVar7;
  if (0.0f <= fVar5) {
    if (((fVar5 <= 0.0f) || (fVar8 = *(float *)(p + 0x38), fVar8 <= 0.0f)) ||
       (fVar6 = (float)func_0x000181ce1320((fVar11 - (*(float *)(p + 0x3c) + 1.0f)) / fVar8),
       fVar6 < 1.0f)) goto LAB_182f3fe8b;
    fVar5 = (*(float *)(p + 0x34) / rate) * fVar5 + fVar11;
    if (fVar11 == fVar5) {
      fVar5 = *(float *)(p + 0x1c) - fVar6 * fVar8;
      fVar8 = (float)*(int *)(p + 8);
      if (fVar5 < 0.0f) {
        fVar5 = fVar5 + fVar8;
      }
      if (fVar8 <= fVar5) {
        fVar5 = fVar5 - fVar8;
      }
      *(float *)(p + 0x1c) = fVar5;
      goto LAB_182f3fe8b;
    }
    *(float *)(p + 0x7c) = fVar5;
    *(float *)(p + 0x80) = fVar6 * fVar8;
  }
  else {
    fVar8 = *(float *)(p + 0x3c) + 1.0f + fVar7;
    if ((fVar8 < (*(float *)(p + 0x34) / fVar7) * fVar5 + fVar11) ||
       (fVar6 = *(float *)(p + 0x38), fVar6 <= 0.0f)) goto LAB_182f3fe8b;
    fVar8 = fVar8 - fVar11;
    fVar10 = 0.0f;
    if (fVar8 <= 0.0f) {
      fVar10 = fVar8;
    }
    fVar5 = CrtCeilFloat(fVar10 / ((fVar6 / fVar7) * fVar5));
    if (fVar5 <= 1.0f) {
      fVar5 = 1.0f;
    }
    if (fVar11 == fVar11 + fVar10) {
      fVar5 = *(float *)(p + 0x1c) - fVar5 * fVar6;
      fVar8 = (float)*(int *)(p + 8);
      if (fVar5 < 0.0f) {
        fVar5 = fVar5 + fVar8;
      }
      if (fVar8 <= fVar5) {
        fVar5 = fVar5 - fVar8;
      }
      *(float *)(p + 0x1c) = fVar5;
      goto LAB_182f3fe8b;
    }
    *(float *)(p + 0x80) = -(fVar5 * fVar6);
    *(float *)(p + 0x7c) = fVar11 + fVar10;
  }
  pcVar3 = 2;
  *(float *)(p + 0x78) = fVar11;
  if (*(int *)(p + 0x90) == 0) {
    pcVar3 = 1;
  }
  *(uint64_t *)(p + 0x88) = pcVar3;
LAB_182f3fe8b:
  if (1.0f < rate) {
    fVar5 = x * *(float *)(p + 0x40) + *(float *)(p + 0x54);
    *(float *)(p + 0x54) =
         (x * *(float *)(p + 0x44) - fVar5 * *(float *)(p + 0x4c)) + *(float *)(p + 0x58);
    *(float *)(p + 0x58) = x * *(float *)(p + 0x48) - fVar5 * *(float *)(p + 0x50);
    x = fVar5 * *(float *)(p + 0x5c) + *(float *)(p + 0x70);
    *(float *)(p + 0x70) =
         (fVar5 * *(float *)(p + 0x60) - x * *(float *)(p + 0x68)) + *(float *)(p + 0x74);
    *(float *)(p + 0x74) = fVar5 * *(float *)(p + 100) - x * *(float *)(p + 0x6c);
  }
  *(float *)(*(longlong *)(p + 0x10) + (longlong)*(int *)(p + 0x18) * 4) = x;
  fVar5 = *(float *)(p + 0x78);
  fVar8 = *(float *)(p + 0x7c);
  fVar6 = *(float *)(p + 0x1c);
  if (fVar5 == fVar8) {
    mask = *(uint *)(p + 0xc);
    uVar4 = (uint)fVar6;
    fVar5 = (float)(int)uVar4;
    fVar11 = fVar5;
    if (fVar6 < fVar5) {
      fVar11 = fVar5 + -1.0f;
    }
    uVar2 = uVar4 - 1;
    if (fVar5 <= fVar6) {
      uVar2 = uVar4;
    }
    fVar5 = *(float *)(*(longlong *)(p + 0x10) + (longlong)(int)(mask & uVar2) * 4);
    fVar5 = (*(float *)(*(longlong *)(p + 0x10) +
                       ((longlong)(int)uVar2 + 1U & (longlong)(int)mask) * 4) - fVar5) *
            (fVar6 - fVar11) + fVar5;
    fVar10 = fVar6;
  }
  else {
    fVar10 = fVar6 + *(float *)(p + 0x80);
    fVar9 = (float)*(int *)(p + 8);
    fVar5 = (fVar11 - fVar5) / (fVar8 - fVar5);
    if (fVar10 < 0.0f) {
      fVar10 = fVar10 + fVar9;
    }
    if (fVar9 <= fVar10) {
      fVar10 = fVar10 - fVar9;
    }
    mask = *(uint *)(p + 0xc);
    if (1.0f <= fVar5) {
      *(float *)(p + 0x78) = fVar8;
      *(float *)(p + 0x1c) = fVar10;
      *(uint8_t *)(p + 0x94) = 1;
      fVar5 = ShimmerNumeric_2f402b0(ha(*(longlong *)(p + 0x10)),mask,fVar10);
    }
    else {
      fVar11 = ShimmerNumeric_2f402b0(ha(*(longlong *)(p + 0x10)),mask,fVar6);
      const float nativeBlend=fVar5;
      fVar5=shimmerWindow(p,1.f-nativeBlend);
      fVar8=ShimmerNumeric_2f402b0(ha(*(longlong *)(p+0x10)),*(uint *)(p+0xc),fVar10);
      fVar6=shimmerWindow(p,nativeBlend);
      mask = *(uint *)(p + 0xc);
      fVar10 = *(float *)(p + 0x1c);
      fVar5 = fVar6 * fVar8 + fVar5 * fVar11;
    }
  }
  fVar10 = fVar10 + fVar7;
  *(uint *)(p + 0x18) = *(int *)(p + 0x18) + 1U & mask;
  fVar11 = (float)*(int *)(p + 8);
  if (fVar10 < 0.0f) {
    fVar10 = fVar10 + fVar11;
  }
  if (fVar11 <= fVar10) {
    fVar10 = fVar10 - fVar11;
  }
  *(float *)(p + 0x24) = fVar7;
  *(float *)(p + 0x1c) = fVar10;
  if (rate < 1.0f) {
    fVar11 = fVar5 * *(float *)(p + 0x40) + *(float *)(p + 0x54);
    fVar7 = fVar11 * *(float *)(p + 0x5c) + *(float *)(p + 0x70);
    *(float *)(p + 0x54) =
         (fVar5 * *(float *)(p + 0x44) - fVar11 * *(float *)(p + 0x4c)) + *(float *)(p + 0x58);
    *(float *)(p + 0x58) = fVar5 * *(float *)(p + 0x48) - fVar11 * *(float *)(p + 0x50);
    *(float *)(p + 0x70) =
         (fVar11 * *(float *)(p + 0x60) - fVar7 * *(float *)(p + 0x68)) + *(float *)(p + 0x74);
    *(float *)(p + 0x74) = fVar11 * *(float *)(p + 100) - fVar7 * *(float *)(p + 0x6c);
  }
  return rate<1.f?fVar7:fVar5;
}

void ShimmerNumeric_2f40200(longlong p,float value)
{
  *(float *)(p + 0x20) = value;
  return;
}

void ShimmerNumeric_2f40210(float *param_1,float param_2)
{
  param_1[10] = param_2;
  param_1[0xd] = param_2 * *param_1;
  return;
}

void ShimmerNumeric_2f40230(float *param_1,float param_2)
{
  param_1[0xb] = param_2;
  param_1[0xe] = param_2 * *param_1;
  return;
}

float ShimmerNumeric_2f40280(float x)
{
  float fVar1;
  fVar1 = reyfx_sinf(x * 3.1415927f * 0.5f);
  return fVar1;
}

float ShimmerNumeric_2f402a0(float x)
{
  return x;
}

float ShimmerNumeric_2f402b0(longlong ring,uint mask,float position)
{
  uint uVar1;
  uint uVar2;
  float fVar3;
  float fVar4;
  uVar2 = (uint)position;
  fVar3 = (float)(int)uVar2;
  fVar4 = fVar3;
  if (position < fVar3) {
    fVar4 = fVar3 + -1.0f;
  }
  uVar1 = uVar2 - 1;
  if (fVar3 <= position) {
    uVar1 = uVar2;
  }
  fVar3 = *(float *)(ring + (longlong)(int)(uVar1 & mask) * 4);
  return (*(float *)(ring + ((longlong)(int)uVar1 + 1U & (longlong)(int)mask) * 4) - fVar3) *
         (position - fVar4) + fVar3;
}
}
