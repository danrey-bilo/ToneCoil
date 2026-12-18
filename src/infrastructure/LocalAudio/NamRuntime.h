#pragma once
#include "infrastructure/audio/AudioEngine.h"
#include <span>

namespace tonecoil::localAudio
{
void validateNam(std::span<const unsigned char> bytes);
std::unique_ptr<LocalRender> prepareNam(std::span<const unsigned char> bytes, double rate, int block, int channels);
}
