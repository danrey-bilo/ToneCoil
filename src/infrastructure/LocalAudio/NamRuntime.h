#pragma once
#include "infrastructure/audio/AudioEngine.h"
#include "core/audio/LocalLevels.h"
#include <atomic>
#include <span>

namespace tonecoil::localAudio
{
const char* validateNam(std::span<const unsigned char> bytes);
LocalLevels measureNam(std::span<const unsigned char> bytes, const char*& format, const std::atomic<bool>* cancelled);
std::unique_ptr<LocalRender> prepareNam(std::span<const unsigned char> bytes, double rate, int block, int channels, bool lite);
}
