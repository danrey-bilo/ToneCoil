#pragma once

#include "usecases/session/Patch.h"
#include "usecases/audio/SlotDescriptors.h"
#include <juce_core/juce_core.h>
#include <cstdint>
#include <optional>
#include <vector>

namespace tonecoil
{
enum class SlotChannels { both, left, right };

struct BoardPosition
{
    int x = 0, y = 0;
    bool operator==(const BoardPosition&) const = default;
};

struct ChainSlot
{
    juce::String id;
    ChoiceValues values;
    ControlValues controls;
    std::uint64_t instance = 0; // Editor identity for this occurrence, including repeated effects.
    bool bypassed = false;
    ChannelFeed feed = ChannelFeed::module;
    SlotChannels channels = SlotChannels::both;
    patch::Node wiring;
    std::optional<BoardPosition> boardPosition;
    juce::String version, revision;
};
using SessionChain = std::vector<ChainSlot>;
}
