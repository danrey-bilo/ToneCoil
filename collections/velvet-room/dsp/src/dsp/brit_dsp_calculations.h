// Shared two-times resampling and power stage lookup for both combo models.
#pragma once
#include <array>
#include <bit>
#include <cstdint>
#include <type_traits>

namespace reyfx::brit_detail {
using longlong = std::intptr_t;
using ulonglong = std::uintptr_t;
using uint = unsigned;
struct Address {
 std::uintptr_t value;
 template<class T> requires std::is_integral_v<T>
 Address(T p):value(std::uintptr_t(p)){}
 template<class T> Address(T* p):value(reinterpret_cast<std::uintptr_t>(p)){}
};

static const std::array<unsigned char,64> quadrantBytes{{0,0,0,0,1,0,0,0,3,0,0,0,4,0,0,0,1,0,0,0,2,0,0,0,4,0,0,0,5,0,0,0,3,0,0,0,4,0,0,0,6,0,0,0,7,0,0,0,4,0,0,0,5,0,0,0,7,0,0,0,8,0,0,0}};

void upsampleTwo(Address argument0,Address argument1,Address argument2,Address argument3){
float * param_1 = reinterpret_cast<float *>(argument0.value);
float * param_2 = reinterpret_cast<float *>(argument1.value);
longlong param_3 = static_cast<longlong>(argument2.value);
int * param_4 = reinterpret_cast<int *>(argument3.value);
  int iVar1;
  float fVar2;
  float fVar3;
  float *pfVar4;
  int iVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  fVar3 = std::bit_cast<float>(0x3f2c31d0u);
  fVar2 = std::bit_cast<float>(0x3e457884u);
  fVar9 = *param_1;
  iVar5 = 0;
  fVar6 = param_1[2];
  fVar7 = param_1[3];
  fVar8 = param_1[1];
  if (0 < *param_4) {
    pfVar4 = (float *)(param_3 + 4);
    fVar8 = fVar9;
    fVar10 = param_1[1];
    do {
      fVar9 = *param_2;
      iVar1 = iVar5 * 2;
      iVar5 = iVar5 + 1;
      param_2 = param_2 + 1;
      fVar6 = (fVar9 - fVar6) * fVar2 + fVar8;
      *(float *)(param_3 + (longlong)iVar1 * 4) = fVar6;
      fVar7 = (fVar9 - fVar7) * fVar3 + fVar10;
      *pfVar4 = fVar7;
      pfVar4 = pfVar4 + 2;
      fVar8 = fVar9;
      fVar10 = fVar9;
    } while (iVar5 < *param_4);
  }
  *param_1 = fVar9;
  param_1[1] = fVar8;
  param_1[2] = fVar6;
  param_1[3] = fVar7;
  *param_4 = *param_4 << 1;
  return;
}
void downsampleTwo(Address argument0,Address argument1,Address argument2,Address argument3){
float * param_1 = reinterpret_cast<float *>(argument0.value);
float * param_2 = reinterpret_cast<float *>(argument1.value);
longlong param_3 = static_cast<longlong>(argument2.value);
int * param_4 = reinterpret_cast<int *>(argument3.value);
  float fVar1;
  float fVar2;
  float fVar3;
  longlong lVar4;
  int iVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  fVar3 = std::bit_cast<float>(0x3f2c31d0u);
  fVar2 = std::bit_cast<float>(0x3e457884u);
  fVar1 = .5f;
  fVar8 = *param_1;
  iVar5 = 0;
  fVar10 = param_1[1];
  fVar6 = param_1[2];
  fVar7 = param_1[3];
  fVar9 = fVar8;
  fVar11 = fVar10;
  if (0 < *param_4) {
    do {
      fVar9 = *param_2;
      fVar11 = param_2[1];
      lVar4 = (longlong)iVar5;
      iVar5 = iVar5 + 2;
      param_2 = param_2 + 2;
      fVar6 = (fVar9 - fVar6) * fVar2 + fVar8;
      *(float *)(param_3 + (lVar4 >> 1) * 4) = (fVar6 + fVar7) * fVar1;
      fVar7 = (fVar11 - fVar7) * fVar3 + fVar10;
      fVar8 = fVar9;
      fVar10 = fVar11;
    } while (iVar5 < *param_4);
  }
  *param_1 = fVar9;
  param_1[1] = fVar11;
  param_1[2] = fVar6;
  param_1[3] = fVar7;
  *param_4 = *param_4 >> 1;
  return;
}
void powerLookup(Address argument0,float param_2,float param_3,float param_4,Address argument4){
longlong param_1 = static_cast<longlong>(argument0.value);
float * param_5 = reinterpret_cast<float *>(argument4.value);
  float *pfVar1;
  float *pfVar2;
  bool bVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  uint uVar7;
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
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  fVar8 = *(float *)(param_1 + 8);
  if ((*(float *)(param_1 + 8) < param_3) &&
     (fVar8 = *(float *)(param_1 + 0x10), param_3 <= *(float *)(param_1 + 0x10))) {
    fVar8 = param_3;
  }
  fVar10 = *(float *)(param_1 + 0x14);
  if ((*(float *)(param_1 + 0x14) < param_4) &&
     (fVar10 = *(float *)(param_1 + 0x1c), param_4 <= *(float *)(param_1 + 0x1c))) {
    fVar10 = param_4;
  }
  bVar3 = *(float *)(param_1 + 0xc) <= fVar8;
  if (bVar3) {
    uVar7 = 3;
  }
  else {
    uVar7 = 2;
  }
  fVar16 = *(float *)(param_1 + 0x34);
  if (fVar10 < *(float *)(param_1 + 0x18)) {
    uVar7 = (uint)bVar3;
  }
  lVar6 = (ulonglong)uVar7 * 0x10;
  if ((param_2 <= fVar16) || (*(float *)(param_1 + 0x38) <= param_2)) {
    pfVar1 = *(float **)(param_1 + 0x40 + (longlong)*(int *)((quadrantBytes.data() + 0) + lVar6) * 8);
    if (fVar16 < param_2) {
      lVar5 = (longlong)*(int *)(param_1 + 4) * 0x20;
      pfVar1 = pfVar1 + (longlong)*(int *)(param_1 + 4) * 8;
      fVar16 = *pfVar1;
      fVar17 = pfVar1[1];
      fVar18 = pfVar1[2];
      fVar19 = pfVar1[3];
      pfVar1 = (float *)(lVar5 + *(longlong *)
                                  (param_1 + 0x40 + (longlong)*(int *)((quadrantBytes.data() + 4) + lVar6) * 8))
      ;
      fVar20 = *pfVar1;
      fVar21 = pfVar1[1];
      fVar22 = pfVar1[2];
      fVar23 = pfVar1[3];
      pfVar1 = (float *)(lVar5 + *(longlong *)
                                  (param_1 + 0x40 + (longlong)*(int *)((quadrantBytes.data() + 8) + lVar6) * 8))
      ;
      fVar24 = *pfVar1;
      fVar25 = pfVar1[1];
      fVar26 = pfVar1[2];
      fVar27 = pfVar1[3];
      pfVar1 = (float *)(lVar5 + *(longlong *)
                                  (param_1 + 0x40 + (longlong)*(int *)((quadrantBytes.data() + 12) + lVar6) * 8))
      ;
      fVar12 = *pfVar1;
      fVar13 = pfVar1[1];
      fVar14 = pfVar1[2];
      fVar15 = pfVar1[3];
    }
    else {
      fVar16 = *pfVar1;
      fVar17 = pfVar1[1];
      fVar18 = pfVar1[2];
      fVar19 = pfVar1[3];
      pfVar1 = *(float **)(param_1 + 0x40 + (longlong)*(int *)((quadrantBytes.data() + 4) + lVar6) * 8);
      fVar20 = *pfVar1;
      fVar21 = pfVar1[1];
      fVar22 = pfVar1[2];
      fVar23 = pfVar1[3];
      pfVar1 = *(float **)(param_1 + 0x40 + (longlong)*(int *)((quadrantBytes.data() + 8) + lVar6) * 8);
      fVar24 = *pfVar1;
      fVar25 = pfVar1[1];
      fVar26 = pfVar1[2];
      fVar27 = pfVar1[3];
      pfVar1 = *(float **)(param_1 + 0x40 + (longlong)*(int *)((quadrantBytes.data() + 12) + lVar6) * 8);
      fVar12 = *pfVar1;
      fVar13 = pfVar1[1];
      fVar14 = pfVar1[2];
      fVar15 = pfVar1[3];
    }
  }
  else {
    lVar4 = (longlong)(int)((param_2 - fVar16) * *(float *)(param_1 + 0x30)) * 0x20;
    lVar5 = *(longlong *)(param_1 + 0x40 + (longlong)*(int *)((quadrantBytes.data() + 0) + lVar6) * 8);
    fVar15 = *(float *)(lVar4 + 0xc + lVar5);
    fVar12 = param_2 - fVar15;
    fVar13 = param_2 - fVar15;
    fVar14 = param_2 - fVar15;
    fVar15 = param_2 - fVar15;
    pfVar2 = (float *)(lVar4 + 0x10 + lVar5);
    pfVar1 = (float *)(lVar4 + lVar5);
    fVar16 = fVar12 * *pfVar2 + *pfVar1;
    fVar17 = fVar13 * pfVar2[1] + pfVar1[1];
    fVar18 = fVar14 * pfVar2[2] + pfVar1[2];
    fVar19 = fVar15 * pfVar2[3] + pfVar1[3];
    lVar5 = *(longlong *)(param_1 + 0x40 + (longlong)*(int *)((quadrantBytes.data() + 4) + lVar6) * 8);
    pfVar2 = (float *)(lVar4 + 0x10 + lVar5);
    pfVar1 = (float *)(lVar4 + lVar5);
    fVar20 = fVar12 * *pfVar2 + *pfVar1;
    fVar21 = fVar13 * pfVar2[1] + pfVar1[1];
    fVar22 = fVar14 * pfVar2[2] + pfVar1[2];
    fVar23 = fVar15 * pfVar2[3] + pfVar1[3];
    lVar5 = *(longlong *)(param_1 + 0x40 + (longlong)*(int *)((quadrantBytes.data() + 8) + lVar6) * 8);
    pfVar2 = (float *)(lVar4 + 0x10 + lVar5);
    pfVar1 = (float *)(lVar4 + lVar5);
    fVar24 = fVar12 * *pfVar2 + *pfVar1;
    fVar25 = fVar13 * pfVar2[1] + pfVar1[1];
    fVar26 = fVar14 * pfVar2[2] + pfVar1[2];
    fVar27 = fVar15 * pfVar2[3] + pfVar1[3];
    lVar6 = *(longlong *)(param_1 + 0x40 + (longlong)*(int *)((quadrantBytes.data() + 12) + lVar6) * 8);
    pfVar2 = (float *)(lVar4 + 0x10 + lVar6);
    pfVar1 = (float *)(lVar4 + lVar6);
    fVar12 = fVar12 * *pfVar2 + *pfVar1;
    fVar13 = fVar13 * pfVar2[1] + pfVar1[1];
    fVar14 = fVar14 * pfVar2[2] + pfVar1[2];
    fVar15 = fVar15 * pfVar2[3] + pfVar1[3];
  }
  fVar11 = (fVar8 - *(float *)(param_1 + 8 + (ulonglong)(uVar7 & 1) * 4)) *
           *(float *)(param_1 + 0x20 + (ulonglong)(uVar7 & 1) * 4);
  fVar9 = 1.f - fVar11;
  fVar10 = (fVar10 - *(float *)(param_1 + 0x14 + (ulonglong)(uVar7 >> 1) * 4)) *
           *(float *)(param_1 + 0x28 + (ulonglong)(uVar7 >> 1) * 4);
  fVar8 = 1.f - fVar10;
  *param_5 = (fVar11 * fVar20 + fVar9 * fVar16) * fVar8 +
             (fVar11 * fVar12 + fVar9 * fVar24) * fVar10;
  param_5[1] = (fVar11 * fVar21 + fVar9 * fVar17) * fVar8 +
               (fVar11 * fVar13 + fVar9 * fVar25) * fVar10;
  param_5[2] = (fVar11 * fVar22 + fVar9 * fVar18) * fVar8 +
               (fVar11 * fVar14 + fVar9 * fVar26) * fVar10;
  param_5[3] = (fVar11 * fVar23 + fVar9 * fVar19) * fVar8 +
               (fVar11 * fVar15 + fVar9 * fVar27) * fVar10;
  return;
}
}
