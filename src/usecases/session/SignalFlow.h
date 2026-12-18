#pragma once

#include "usecases/session/SessionState.h"
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace tonecoil::signal
{
// Borrows a session and its prepared slots for one routing calculation.
struct RoutingView
{
    std::span<const ChainSlot> chain;
    std::span<const SlotOptions> options{}; // Ordered by the one-based session slot number.
    int inputChannels = 2, outputChannels = 2;
    bool explicitRouting = false, libraryReady = false, audioGraphReady = false;
    std::function<bool(const juce::String&)> isInstalled;
};

bool isAddableModule(const juce::String& id);
// The caller verifies availability against the current library.
bool canReplaceWith(const ChainSlot& source, const juce::String& targetId);
bool canPlaceOnLane(const juce::String& id);
bool canInsertAt(const RoutingView&, int row, const juce::String& id);
bool canMoveBefore(const RoutingView&, std::uint64_t instance, std::uint64_t beforeInstance);

void removeRedundantConverters(SessionChain&);
bool branchBoundary(const ChainSlot&);
int parentBranch(std::span<const ChainSlot>, int boundary);
int branchEnd(std::span<const ChainSlot>, int opening);
// Explicit routes change width only at active converters and branch boundaries.
bool stereoAfter(bool stereo, const ChainSlot&);
bool stereoBefore(const RoutingView&, int row);

enum class Path { common, left, right };
enum class RoutingLabel {
    module, input, output, monoToStereo, stereoToMono, monoToBoth, leftToBoth, rightToBoth,
    leftToMono, rightToMono, parallelLeft, parallelRight
};

struct Node {
    int row = -1; // Device endpoints and implicit output mixing have no session slot.
    RoutingLabel routingLabel = RoutingLabel::module;
    int column = 0, lane = 0;
    bool stereoIn = false, stereoOut = false;
    bool off = false, missing = false;
};
struct Port {
    int node, pin = 0;
    bool operator==(const Port&) const = default;
};
struct Edge {
    Port from, to;
    Path path;
};
struct Map {
    std::vector<Node> nodes;
    std::vector<Edge> edges;
};

// Build the serial channel map. A fault uses the same one-based number as SlotOptions.
Map build(const RoutingView&, int faultedSlot = 0);
}
