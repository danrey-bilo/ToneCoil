#pragma once
#include "usecases/session/SessionState.h"

namespace tonecoil::web
{
juce::var slotParameters(const ChainSlot&, const SlotOptions&, const juce::var& panel, const juce::String& locale);
}
