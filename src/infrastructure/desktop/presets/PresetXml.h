#pragma once

// Preset XML shape guard and session reader shared by the host state exchange
// and the preset file paths. Internal to src/infrastructure/desktop/presets.
#include "usecases/session/SessionState.h"
#include <juce_core/juce_core.h>
#include <atomic>
#include <string_view>

namespace tonecoil::presetDetail
{
bool hasPresetXmlShape(std::string_view xml);
juce::Result readSession(const juce::XmlElement* session, SessionChain& result, bool& explicitRouting);
juce::Result readPresetFile(const juce::File& source, SessionChain& chain, bool& explicitRouting,
                            const std::atomic<bool>* cancelled = nullptr, juce::String* digest = nullptr,
                            const juce::File& root = {});
}
