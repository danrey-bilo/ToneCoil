#pragma once
#include <juce_core/juce_core.h>

namespace tonecoil
{
// Apply only explicitly qualified predecessor manifests while opening a saved
// session. Never rewrite a preset on disk or weaken revision checks during playback.
void restoreStudioRevision(const juce::String& id, juce::String& version, juce::String& revision);
}
