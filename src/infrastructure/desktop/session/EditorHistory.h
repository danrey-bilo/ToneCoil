#pragma once

#include "infrastructure/desktop/PanelState.h"
#include <deque>

namespace tonecoil
{
class PluginProcessor;

// Only the editor owns these snapshots. A browser can request a step but never supply a chain.
class EditorHistory
{
public:
    bool canUndo() const { return !past.empty(); }
    bool canRedo() const { return !future.empty(); }
    void observe(PanelState& previous, const PanelState& next, const juce::String& control);
    bool step(PluginProcessor&, const PanelState&, bool redo);
    juce::String comparison() const { return alternate ? (sideB ? "B" : "A") : ""; }
    bool compare(PluginProcessor&, const PanelState&, const juce::String& target);
    void saved(const juce::File& destination) { savedFile = destination; }

private:
    struct Entry { SessionChain chain; bool explicitRouting; };
    std::deque<Entry> past, future;
    std::deque<Entry> otherPast, otherFuture;
    std::optional<Entry> alternate;
    bool sideB = false;
    juce::File savedFile;
    std::optional<PresetVersion> replay;
    juce::String lastControl;
    double lastEdit = 0;
};
}
