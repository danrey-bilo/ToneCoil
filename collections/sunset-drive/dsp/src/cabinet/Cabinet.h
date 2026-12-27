#pragma once

#include "Bank.h"
#include "MicrophonePosition.h"
#include <tonecoil/dsp/CabinetEffect.h>

namespace sunset::cabinet {
using Effect = tonecoil::cabinet::Effect<bank, MicrophonePosition>;
}

extern template class tonecoil::cabinet::Effect<sunset::cabinet::bank, sunset::MicrophonePosition>;
