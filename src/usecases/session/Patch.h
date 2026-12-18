#pragma once
#include <juce_core/juce_core.h>
#include <optional>
#include <vector>
#include <cstdint>

namespace tonecoil { struct ChainSlot; struct SlotOptions; }

namespace tonecoil::patch
{
inline constexpr char splitId[] = "f31f976c-1bb7-4e31-b845-e735b142e6cc";
inline constexpr char mixId[]   = "790d42d7-1163-4996-ae04-bf8218034b61";
inline constexpr char outId[]   = "528cbe40-07e4-4c54-8d55-955fa4674cd8";
inline constexpr int maxPorts = 4;
inline constexpr const char* gainKeys[] = {"mixA", "mixB", "mixC", "mixD"};

inline bool internal(const juce::String& id) { return id == splitId || id == mixId || id == outId; }
struct Source {
    int node = -1; // -1 is an open jack, 0 is the physical input.
    int port = 0;
    bool operator==(const Source&) const = default;
};
struct Node {
    int key = 0, width = 1;
    std::vector<Source> inputs;
    bool operator==(const Node&) const = default;
};
using Chain = std::vector<ChainSlot>;
bool active(const Chain&);
int outputs(const ChainSlot&);
SlotOptions mixerOptions(const ChainSlot&, int number);
int freeKey(const Chain&);
struct MixerLink { int row = -1, minimumWidth = 2; };
MixerLink pairedMixer(const Chain&, const ChainSlot& splitter);
// Returns an error or fills the optional dependency order.
juce::String validate(const Chain&, std::vector<int>* order = nullptr);
juce::String encodeInputs(const std::vector<Source>&);
bool decodeInputs(const juce::String&, std::vector<Source>&);
bool readInteger(const juce::String&, int minimum, int maximum, int& result);
juce::String sourceName(int port);

enum class Action { connect, disconnect, insert, split, resize, move, remove };
struct ExpectedCable {
    std::optional<std::uint64_t> from; // Empty means open. Zero is the physical input.
    int outlet = 0;
};
struct Edit {
    Action action = Action::connect;
    std::uint64_t from = 0, to = 0, moving = 0;
    int outlet = 0, inlet = 0, width = 2;
    juce::String module;
    std::optional<ExpectedCable> expected;
};
}
