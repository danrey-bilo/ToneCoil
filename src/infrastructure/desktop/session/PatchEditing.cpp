#include "infrastructure/desktop/PluginProcessor.h"
#include "usecases/session/PatchEdit.h"
#include <algorithm>

namespace tonecoil
{
juce::Result PluginProcessor::editPatch(const patch::Edit& edit, std::uint64_t& selected,
                                        std::optional<PresetVersion> expected)
{
    juce::Result result = juce::Result::ok();
    {
        std::lock_guard lock(control);
        if (expected && *expected != state.presetVersion()) return juce::Result::fail("native.wiring.cableChanged");
        result = editPatchLocked(edit, selected);
    }
    if (result.wasOk()) notifyHostOfStateChange();
    return result;
}

juce::Result PluginProcessor::editPatchLocked(const patch::Edit& edit, std::uint64_t& selected)
{
    auto insertion = edit.action == patch::Action::insert ? newEffectSlot(edit.module) : std::nullopt;
    patch::EditCandidate candidate{state.chain, lastSlotInstance};
    const auto result = patch::applyEdit(candidate, edit, std::move(insertion));
    if (result.failed() || !candidate.changed) return result;

    ++state.presetEdits;
    state.chain = std::move(candidate.chain);
    lastSlotInstance = candidate.lastInstance;
    selected = candidate.selected;
    state.options.clear();
    state.operationStatus.clear();
    requestGraphLocked();
    return juce::Result::ok();
}

bool PluginProcessor::positionOnBoard(std::uint64_t instance, std::optional<BoardPosition> point)
{
    {
        std::lock_guard lock(control);
        if (point) {
            if (std::abs(static_cast<long long>(point->x)) > 100000 || std::abs(static_cast<long long>(point->y)) > 100000) return false;
            auto slot = std::ranges::find(state.chain, instance, &ChainSlot::instance);
            if (slot == state.chain.end() || slot->boardPosition == point) return false;
            ++state.presetEdits;
            slot->boardPosition = point;
        } else {
            if (std::ranges::none_of(state.chain, [](const auto& s){ return s.boardPosition.has_value(); })) return false;
            ++state.presetEdits;
            for (auto& slot : state.chain) slot.boardPosition.reset();
        }
        ++state.revision;
    }
    notifyHostOfStateChange();
    return true;
}
}
