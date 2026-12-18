#pragma once

#include <juce_core/juce_core.h>
#include <span>

namespace tonecoil { struct ChainSlot; struct InstalledEffect; }
namespace tonecoil::signal { struct Map; }

namespace tonecoil::web
{
juce::var signalMap(const signal::Map&, std::span<const ChainSlot>, std::span<const InstalledEffect>);
juce::var channelCables(const signal::Map&, std::span<const ChainSlot>);
juce::var cables(std::span<const ChainSlot>, bool patched);
}
