#include "infrastructure/desktop/PluginProcessor.h"
#include "core/audio/ChannelConverter.h"
#include "core/audio/LocalOutput.h"
#include "core/audio/NamMode.h"
#include "usecases/session/SignalFlow.h"
#include <algorithm>
#include <cmath>

namespace tonecoil
{
namespace
{
template<class Values>
std::optional<typename Values::mapped_type> initialValue(const ChainSlot& slot, const std::string& key,
                                                        Values ModuleDefaults::* group)
{
    const auto* defaults = PackageLibrary::defaultsFor(slot.id, slot.revision);
    if (!defaults) return {};
    const auto& values = defaults->*group;
    const auto it = values.find(key);
    if (it == values.end()) return {};
    return it->second;
}
}

bool PluginProcessor::resetModule(std::uint64_t instance)
{
    {
        std::lock_guard lock(control);
        const auto slot = std::ranges::find(state.chain, instance, &ChainSlot::instance);
        if (!instance || slot == state.chain.end()) return false;
        const auto* defaults = PackageLibrary::defaultsFor(slot->id, slot->revision);
        if (!defaults || (slot->values == defaults->choices && slot->controls == defaults->controls)) return false;
        slot->values = defaults->choices;
        slot->controls = defaults->controls;
        ++state.presetEdits;
        state.options.clear();
        requestGraphLocked();
    }
    notifyHostOfStateChange();
    return true;
}

std::uint64_t PluginProcessor::replaceEffect(std::uint64_t instance, const juce::String& id)
{
    std::uint64_t replacement;
    {
        std::lock_guard lock(control);
        const auto slot = std::ranges::find(state.chain, instance, &ChainSlot::instance);
        if (!instance || slot == state.chain.end() || !signal::canReplaceWith(*slot, id)) return 0;
        auto next = newEffectSlot(id);
        if (!next) return 0;
        ++state.presetEdits;
        replacement = ++lastSlotInstance;
        next->instance = replacement;
        next->bypassed = slot->bypassed;
        // A replacement of the same kind inherits the trim and keeps its own calibration.
        if (localAudio::canKeepTrim(slot->id.toRawUTF8(), id.toRawUTF8()))
            if (const auto output = slot->controls.find(localAudio::outputKey); output != slot->controls.end())
                next->controls[localAudio::outputKey] = output->second;
        next->channels = slot->channels;
        next->wiring = std::move(slot->wiring);
        next->boardPosition = slot->boardPosition;
        *slot = std::move(*next);
        state.options.clear();
        requestGraphLocked();
    }
    notifyHostOfStateChange();
    return replacement;
}

void PluginProcessor::setSlotChoice(int index, const juce::String& expectedId, const std::string& key, std::optional<uint32_t> item,
                                    std::uint64_t expectedInstance)
{
    {
        std::lock_guard lock(control);
        if (index < 0 || static_cast<size_t>(index) >= state.chain.size() || state.chain[index].id != expectedId
            || (expectedInstance && state.chain[index].instance != expectedInstance))
            return;
        const auto slot = std::find_if(state.options.begin(), state.options.end(), [&](const SlotOptions& s) {
            return s.number == index + 1 && s.effectId == expectedId.toStdString();
        });
        if (slot == state.options.end()) return;
        if (!item) item = initialValue(state.chain[index], key, &ModuleDefaults::choices);
        const auto opt = std::find_if(slot->choices.begin(), slot->choices.end(), [&](const ChoiceSpec& s) { return s.id == key; });
        if (opt == slot->choices.end() || (item && *item >= opt->items->size())) return;
        if (key == localAudio::modeKey && item == localAudio::fullMode && localAudio::isNam(expectedId.toRawUTF8()))
            item.reset();
        auto& values = state.chain[index].values;
        const auto previous = values.find(key);
        if (item ? previous != values.end() && previous->second == *item : previous == values.end()) return;
        ++state.presetEdits;
        if (item) values[key] = *item;
        else values.erase(key);
        requestGraphLocked();
    }
    notifyHostOfStateChange();
}

void PluginProcessor::setSlotControl(int index, const juce::String& expectedId, const std::string& key, std::optional<double> value,
                                     std::uint64_t expectedInstance)
{
    const std::array edits{ControlEdit{key, value}};
    setSlotControls(index, expectedId, edits, expectedInstance);
}

void PluginProcessor::previewSlotControls(std::uint64_t instance, std::uint64_t generation,
                                          const std::array<ControlEdit, 2>& edits)
{
    std::lock_guard lock(control);
    if (state.presetGeneration != generation || !currentGraph || currentGraph->epoch != format.epoch
        || publishedRequest != graphRequest.load() || getFaultedSlot()) return;
    const auto current = std::ranges::find(state.chain, instance, &ChainSlot::instance);
    if (current == state.chain.end()) return;
    const auto number = static_cast<int>(current - state.chain.begin()) + 1;
    const auto id = current->id.toStdString();
    const auto slot = std::ranges::find_if(state.options, [&](const auto& entry) {
        return entry.number == number && entry.effectId == id;
    });
    if (slot == state.options.end()) return;

    std::array<double, 2> values{};
    for (size_t i = 0; i < edits.size(); ++i) {
        const auto& edit = edits[i];
        const auto controlSpec = std::ranges::find_if(slot->controls, [&](const auto& spec) { return spec.id == edit.key; });
        if (controlSpec == slot->controls.end() || !controlSpec->live) return;
        const auto saved = current->controls.find(edit.key);
        const auto value = edit.value.value_or(saved != current->controls.end() ? saved->second : controlSpec->value);
        if (!std::isfinite(value) || value < controlSpec->minimum || value > controlSpec->maximum) return;
        values[i] = value;
    }

    bool restoreFailed = false;
    for (size_t i = 0; i < edits.size(); ++i)
        if (!currentGraph->queueControl(number, edits[i].key, values[i]) && !edits[i].value) restoreFailed = true;
    if (restoreFailed) requestGraphLocked();
}

void PluginProcessor::setSlotControls(int index, const juce::String& expectedId, std::span<const ControlEdit> edits,
                                      std::uint64_t expectedInstance)
{
    {
        std::lock_guard lock(control);
        if (index < 0 || static_cast<size_t>(index) >= state.chain.size() || state.chain[index].id != expectedId
            || (expectedInstance && state.chain[index].instance != expectedInstance)) return;
        const auto id = expectedId.toStdString();
        const auto slot = std::find_if(state.options.begin(), state.options.end(), [&](const auto& s) {
            return s.number == index + 1 && s.effectId == id;
        });
        if (slot == state.options.end()) return;

        struct Change { const std::string& key; std::optional<double> value; bool live; };
        std::vector<Change> changes;
        changes.reserve(edits.size());
        auto& current = state.chain[index];
        const bool builtIn = converter::isBuiltIn(id);
        const bool local = localAudio::isId(id);
        for (const auto& edit : edits) {
            const auto param = std::find_if(slot->controls.begin(), slot->controls.end(), [&](const auto& c) {
                return c.id == edit.key;
            });
            auto value = edit.value;
            if (!value) value = initialValue(current, edit.key, &ModuleDefaults::controls);
            if (param == slot->controls.end()
                || (value && (!std::isfinite(*value) || *value < param->minimum || *value > param->maximum)))
                return;
            if ((builtIn || local) && value && std::abs(*value) <= 1e-12) value.reset();
            const auto previous = current.controls.find(edit.key);
            if (value ? previous != current.controls.end() && previous->second == *value : previous == current.controls.end())
                continue;
            changes.push_back({edit.key, value, param->live});
        }
        if (changes.empty()) return;

        // Both axes of a position share one edit revision and one rebuild request.
        ++state.presetEdits;
        for (const auto& edit : changes) {
            if (edit.value) current.controls[edit.key] = *edit.value;
            else current.controls.erase(edit.key);
        }

        const bool waiting = publishedRequest != graphRequest.load();
        const bool canQueue = !waiting && currentGraph && currentGraph->epoch == format.epoch && !getFaultedSlot();
        bool rebuild = false;
        for (const auto& edit : changes) {
            // Keep the newest targets while a replacement graph is being prepared.
            // Reset the local output with the same ramp used when dragging its knob.
            const auto target = local && !edit.value ? std::optional<double>{0.} : edit.value;
            if (target && edit.live && format.rate > 0 && waiting)
                pendingLive[current.instance][edit.key] = *target;
            else if (!target || !canQueue || !currentGraph->queueControl(index + 1, edit.key, *target))
                rebuild = true;
        }
        if (rebuild) requestGraphLocked();
        else ++state.revision;
    }
    notifyHostOfStateChange();
}
}
