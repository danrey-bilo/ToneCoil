#pragma once
#include "numeric_storage.h"
namespace reyfx {struct Hiwatt103Layout {inline static constexpr unsigned rootWords=282,regionCount=47,stateWords=157048;
inline static constexpr std::array<unsigned,47>sizes{{282u,72u,12u,12u,4u,12u,72u,72u,72u,12u,12u,4u,32u,8u,8u,4u,8u,32u,32u,32u,8u,8u,4u,2001u,2001u,2001u,144072u,16u,16u,4u,4u,4u,4u,4u,4u,16u,16u,4u,4u,4u,4u,4u,16u,16u,16u,6003u,4096u}};
inline static constexpr std::array<unsigned,47>scratch{{0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,1u}};
inline static constexpr std::array<unsigned,0>zero{{}};
inline static constexpr std::array<unsigned,1>booleans{{0u}};
inline static constexpr std::array<NumericLink,55>links{{{0,160,1,0},{0,168,2,0},{0,176,3,0},{0,184,4,0},{0,192,5,0},{0,208,6,0},{0,216,7,0},{0,224,8,0},{0,232,9,0},{0,240,10,0},{0,248,11,0},{0,256,12,0},{0,264,13,0},{0,272,14,0},{0,280,15,0},{0,288,16,0},{0,304,17,0},{0,312,18,0},{0,320,19,0},{0,328,20,0},{0,336,21,0},{0,344,22,0},{0,384,23,0},{0,424,24,0},{0,464,25,0},{0,536,26,0},{0,544,26,64032},{0,552,26,128064},{0,560,26,192096},{0,568,26,256128},{0,576,26,320160},{0,584,26,384192},{0,592,26,448224},{0,600,26,512256},{0,608,26,0},{0,616,27,0},{0,624,28,0},{0,632,29,0},{0,640,30,0},{0,648,31,0},{0,656,32,0},{0,664,33,0},{0,672,34,0},{0,680,35,0},{0,688,36,0},{0,696,37,0},{0,704,38,0},{0,712,39,0},{0,720,40,0},{0,728,41,0},{0,744,42,0},{0,752,43,0},{0,760,44,0},{0,808,45,0},{0,1088,46,0}}};inline static constexpr std::array<NumericMask,0>masks{{}};};
struct Hiwatt103Bank {unsigned rate;const uint32_t* words;};
extern "C" const uint32_t ampBank[];
inline const std::array<Hiwatt103Bank,3>hiwatt103Banks{{
{44100,ampBank+0},
{48000,ampBank+157048},
{96000,ampBank+314096},
}};
}
