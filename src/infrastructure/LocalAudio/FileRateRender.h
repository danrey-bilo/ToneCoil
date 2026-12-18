#pragma once
#include "infrastructure/audio/AudioEngine.h"

namespace tonecoil::localAudio {
// Build the renderer at its file rate during graph preparation.
std::unique_ptr<LocalRender> atFileRate(double hostRate, double fileRate, int maxBlock, int channels,
    const std::function<std::unique_ptr<LocalRender>(int)>& prepare);
}
