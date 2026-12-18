#pragma once
#include "numeric_storage.h"
namespace reyfx {struct PowerballLayout {inline static constexpr unsigned rootWords=544,regionCount=52,stateWords=80102;
inline static constexpr std::array<unsigned,52>sizes{{544u,1201u,1001u,1201u,1001u,24u,8u,8u,4u,8u,24u,24u,24u,8u,8u,4u,60u,12u,12u,4u,12u,60u,60u,60u,12u,12u,4u,1001u,66672u,8u,8u,4u,4u,4u,4u,4u,4u,8u,8u,4u,4u,4u,4u,4u,8u,8u,8u,6003u,4096u,1024u,1024u,926u}};
inline static constexpr std::array<unsigned,52>scratch{{0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,1u,1u,1u,0u}};
inline static constexpr std::array<unsigned,0>zero{{}};
inline static constexpr std::array<unsigned,1>booleans{{0u}};
inline static constexpr std::array<NumericLink,60>links{{{0,88,1,0},{0,352,2,0},{0,544,3,0},{0,648,4,0},{0,872,5,0},{0,880,6,0},{0,888,7,0},{0,896,8,0},{0,904,9,0},{0,920,10,0},{0,928,11,0},{0,936,12,0},{0,944,13,0},{0,952,14,0},{0,960,15,0},{0,968,16,0},{0,976,17,0},{0,984,18,0},{0,992,19,0},{0,1000,20,0},{0,1016,21,0},{0,1024,22,0},{0,1032,23,0},{0,1040,24,0},{0,1048,25,0},{0,1056,26,0},{0,1136,27,0},{0,1288,28,0},{0,1296,28,29632},{0,1304,28,59264},{0,1312,28,88896},{0,1320,28,118528},{0,1328,28,148160},{0,1336,28,177792},{0,1344,28,207424},{0,1352,28,237056},{0,1360,28,0},{0,1368,29,0},{0,1376,30,0},{0,1384,31,0},{0,1392,32,0},{0,1400,33,0},{0,1408,34,0},{0,1416,35,0},{0,1424,36,0},{0,1432,37,0},{0,1440,38,0},{0,1448,39,0},{0,1456,40,0},{0,1464,41,0},{0,1472,42,0},{0,1480,43,0},{0,1496,44,0},{0,1504,45,0},{0,1512,46,0},{0,1560,47,0},{0,2000,48,0},{0,2016,49,0},{0,2032,50,0},{0,2168,51,0}}};inline static constexpr std::array<NumericMask,9>masks{{{0,0,255u},{0,3,65535u},{0,228,255u},{0,252,255u},{0,372,255u},{0,380,255u},{0,514,4294967295u},{0,515,16777215u},{0,532,255u}}};};
struct PowerballBank {unsigned rate;const uint32_t* words;};
extern "C" const uint32_t ampBank[];
inline const std::array<PowerballBank,3>powerballBanks{{
{44100,ampBank+0},
{48000,ampBank+80102},
{96000,ampBank+160204},
}};
}
