#pragma once
namespace sunset {
inline constexpr int cabinetSpeakerCircles[2][4] {
#if defined(TONECOIL_COMBO_FOOTPRINT)
    {0, 0, 1000, 1000}, {0, 0, 1000, 1000}
#elif defined(TONECOIL_CALIFORNIA_112)
    {235, 34, 530, 932}, {235, 34, 530, 932}
#elif defined(CRIMSON_HORIZONTAL)
    {50, 300, 400, 400}, {550, 300, 400, 400}
#else
    {50, 50, 400, 400}, {550, 550, 400, 400}
#endif
};
}
