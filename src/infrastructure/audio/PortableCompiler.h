#pragma once
#include "infrastructure/audio/PortableProgram.h"

namespace tonecoil::portable
{
// Control thread. Compiles verified WebAssembly supplied by the package library, in RAM.
std::shared_ptr<const Program> compile(std::span<const uint8_t> bytes, const std::string& effectId,
                                       const std::string& revision);
}
