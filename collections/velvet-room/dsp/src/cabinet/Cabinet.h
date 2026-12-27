#pragma once

#include "Bank.h"
#include "MicrophonePosition.h"
#include <tonecoil/dsp/CabinetEffect.h>

namespace velvet::cabinet {
using Effect = tonecoil::cabinet::Effect<bank, MicrophonePosition>;
}

extern template class tonecoil::cabinet::Effect<velvet::cabinet::bank, velvet::MicrophonePosition>;
