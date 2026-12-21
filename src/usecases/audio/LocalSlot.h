#pragma once
#include "SlotDescriptors.h"
#include "core/audio/LocalLevels.h"
#include "core/audio/NamMode.h"
#include "core/audio/LocalOutput.h"

namespace tonecoil::localAudio
{
inline bool validSlot(bool nam, const ChoiceValues& choices, const ControlValues& controls)
{
    for (const auto& [key, index] : choices)
        if (!nam || !validMode(key, index)) return false;
    for (const auto& [key, value] : controls) {
        if (validOutput(key, value)) continue;
        if (!validMatch(key, value) || (!nam && key == liteMatchKey)) return false;
    }
    return true;
}
}
