#include "EditorHistory.h"
#include "infrastructure/desktop/PluginProcessor.h"

namespace tonecoil
{
void EditorHistory::observe(PanelState& previous, const PanelState& next, const juce::String& control)
{
    if (previous.presetGeneration != next.presetGeneration) {
        const auto saved = std::exchange(savedFile, juce::File{});
        lastControl.clear();
        replay.reset();
        if (saved != juce::File{} && saved == next.presetFile && !next.presetDirty
            && next.presetGeneration == previous.presetGeneration + 1) return;
        past.clear();
        future.clear();
        otherPast.clear();
        otherFuture.clear();
        alternate.reset();
        sideB = false;
        return;
    }
    if (previous.presetEdits == next.presetEdits) return;
    if (std::exchange(replay, {}) == next.presetVersion()) return;

    // Consecutive values from a single dial should undo as a gesture, not a series of pixels.
    const auto now = juce::Time::getMillisecondCounterHiRes();
    if (control.isEmpty() || control != lastControl || now - lastEdit > 500.) {
        if (past.size() >= 24) past.pop_front();
        past.push_back({std::move(previous.chain), previous.explicitRouting});
    }
    lastControl = control;
    lastEdit = now;
    future.clear();
}

bool EditorHistory::compare(PluginProcessor& processor, const PanelState& current, const juce::String& target)
{
    lastControl.clear();
    if (target == "keep") {
        alternate.reset();
        sideB = false;
        otherPast.clear();
        otherFuture.clear();
        return true;
    }
    const bool requested = target == "B";
    if (requested == sideB) return true;
    if (alternate) {
        if (!processor.restoreEditorState(alternate->chain, alternate->explicitRouting, current.presetVersion()))
            return false;
        replay = PresetVersion{current.presetGeneration, current.presetEdits + 1};
    }
    alternate = Entry{current.chain, current.explicitRouting};
    sideB = requested;
    past.swap(otherPast);
    future.swap(otherFuture);
    return true;
}

bool EditorHistory::step(PluginProcessor& processor, const PanelState& current, bool redo)
{
    auto& from = redo ? future : past;
    auto& to = redo ? past : future;
    if (from.empty()) return false;
    if (!processor.restoreEditorState(from.back().chain, from.back().explicitRouting, current.presetVersion()))
        return false;
    to.push_back({current.chain, current.explicitRouting});
    from.pop_back();
    replay = PresetVersion{current.presetGeneration, current.presetEdits + 1};
    lastControl.clear();
    return true;
}

bool PluginProcessor::restoreEditorState(const SessionChain& chain, bool explicitRouting, PresetVersion expected)
{
    {
        std::lock_guard lock(control);
        if (expected != state.presetVersion()) return false;
        state.chain = chain;
        state.explicitRouting = explicitRouting;
        explicitDeviceRouting.store(explicitRouting, std::memory_order_relaxed);
        ++format.generation;
        state.options.clear();
        ++state.presetEdits;
        requestGraphLocked();
    }
    notifyHostOfStateChange();
    return true;
}
}
