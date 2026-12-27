#pragma once

#include "CabinetGeometry.h"
#include <tonecoil/dsp/MicrophonePosition.h>

namespace sunset {
using tonecoil::cabinet::Position;
using tonecoil::cabinet::useCapture;
using tonecoil::cabinet::measuredPosition;
using MicrophonePosition = tonecoil::cabinet::MicrophonePosition<cabinetSpeakerCircles>;
}
