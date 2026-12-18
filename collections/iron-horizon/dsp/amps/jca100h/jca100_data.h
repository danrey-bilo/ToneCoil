#pragma once
#include "numeric_storage.h"
namespace reyfx {struct Jca100Layout {inline static constexpr unsigned rootWords=418,regionCount=40,stateWords=84371;
inline static constexpr std::array<unsigned,40>sizes{{418u,1201u,801u,801u,801u,1201u,801u,24u,8u,8u,4u,8u,24u,24u,24u,8u,8u,4u,72072u,12u,12u,4u,4u,4u,4u,4u,4u,12u,12u,4u,4u,4u,4u,4u,12u,12u,12u,6003u,4096u,1024u}};
inline static constexpr std::array<unsigned,40>scratch{{0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,1u,1u}};
inline static constexpr std::array<unsigned,0>zero{{}};
inline static constexpr std::array<unsigned,1>booleans{{0u}};
inline static constexpr std::array<NumericLink,48>links{{{0,72,1,0},{0,184,2,0},{0,384,3,0},{0,456,4,0},{0,560,5,0},{0,632,6,0},{0,640,7,0},{0,648,8,0},{0,656,9,0},{0,664,10,0},{0,672,11,0},{0,688,12,0},{0,696,13,0},{0,704,14,0},{0,712,15,0},{0,720,16,0},{0,728,17,0},{0,864,18,0},{0,872,18,32032},{0,880,18,64064},{0,888,18,96096},{0,896,18,128128},{0,904,18,160160},{0,912,18,192192},{0,920,18,224224},{0,928,18,256256},{0,936,18,0},{0,944,19,0},{0,952,20,0},{0,960,21,0},{0,968,22,0},{0,976,23,0},{0,984,24,0},{0,992,25,0},{0,1000,26,0},{0,1008,27,0},{0,1016,28,0},{0,1024,29,0},{0,1032,30,0},{0,1040,31,0},{0,1048,32,0},{0,1056,33,0},{0,1072,34,0},{0,1080,35,0},{0,1088,36,0},{0,1136,37,0},{0,1600,38,0},{0,1616,39,0}}};inline static constexpr std::array<NumericMask,0>masks{{}};};
struct Jca100Bank {unsigned rate;const uint32_t* words;};
extern "C" const uint32_t ampBank[];
inline const std::array<Jca100Bank,3>jca100Banks{{
{44100,ampBank+0},
{48000,ampBank+84371},
{96000,ampBank+168742},
}};
}
