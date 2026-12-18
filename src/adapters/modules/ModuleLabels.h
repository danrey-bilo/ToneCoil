#pragma once
#include "InstalledEffect.h"

namespace tonecoil::moduleLabels
{
// Prefer signed metadata and keep missing slots identifiable by their stored ID.
juce::String name(const juce::String& id, const InstalledEffect* installed);
juce::String family(const juce::String& id, const InstalledEffect* installed);
}
