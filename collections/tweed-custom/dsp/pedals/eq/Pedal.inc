#include "eq7.h"
#define EQ 1
using Circuit = reyfx::GraphicEQ7;
constexpr auto effectId = "8d7ff76e-9273-46b6-95d5-3d7bd667fff2";
constexpr double tailTime = 0.05;
constexpr tonecoil_control_spec_v1 controlSpecs[]{
    {"Band100", "Band100", "dB", -15, 15, 0.001, 0},   {"Band200", "Band200", "dB", -15, 15, 0.001, 0},
    {"Band400", "Band400", "dB", -15, 15, 0.001, 0},   {"Band800", "Band800", "dB", -15, 15, 0.001, 0},
    {"Band1600", "Band1600", "dB", -15, 15, 0.001, 0}, {"Band3200", "Band3200", "dB", -15, 15, 0.001, 0},
    {"Band6400", "Band6400", "dB", -15, 15, 0.001, 0}, {"Level", "Level", "dB", -12, 12, 0.001, 0},
    {"HighQuality", "High quality", "", 0, 1, 1, 1}};
