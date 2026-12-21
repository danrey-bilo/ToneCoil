#include "infrastructure/desktop/PluginProcessor.h"
#include "core/audio/ChannelConverter.h"
#include "usecases/audio/LocalSlot.h"
#include "usecases/session/SignalFlow.h"
#include "usecases/presets/PresetFormat.h"
#include <algorithm>

namespace tonecoil
{
std::optional<ChainSlot> PluginProcessor::newEffectSlot(const juce::String& id) const
{
    if (converter::isBuiltIn(id.toRawUTF8())) return ChainSlot{.id = id};
    const auto effect = std::ranges::find(state.library, id, &InstalledEffect::id);
    if (effect == state.library.end()) return {};
    ChainSlot slot{.id = id};
    if (localAudio::isId(id.toRawUTF8())) {
        // Snapshot the import measurement only on insertion. Existing presets keep their own levels.
        const auto& levels = effect->levels;
        slot.controls.emplace(localAudio::matchKey, levels.fullDb);
        if (levels.dual) slot.controls.emplace(localAudio::liteMatchKey, levels.liteDb);
        if (!localAudio::validSlot(localAudio::hasNamPrefix(id.toRawUTF8()), slot.values, slot.controls)) return {};
        return slot;
    }
    if (const auto* defaults = PackageLibrary::defaultsFor(id, effect->revision)) {
        slot.values = defaults->choices;
        slot.controls = defaults->controls;
    } else {
        slot.values = effect->metadata.newSlotChoices();
    }
    if (effect->revision.isNotEmpty()) {
        slot.version = effect->version;
        slot.revision = effect->revision;
    }
    return slot;
}

std::uint64_t PluginProcessor::appendToChain(const juce::String& id, std::uint64_t beforeInstance, SlotChannels channels,
                                             std::optional<PresetVersion> expected)
{
    std::uint64_t instance;
    {
        std::unique_lock lock(control);
        if (expected && *expected != state.presetVersion()) return 0;
        if (patch::active(state.chain)) {
            if (channels != SlotChannels::both) return 0;
            patch::Edit edit{patch::Action::insert};
            edit.to = beforeInstance;
            edit.module = id;
            const auto result = editPatchLocked(edit, instance);
            lock.unlock();
            if (result.failed()) return 0;
            notifyHostOfStateChange();
            return instance;
        }
        auto insertion = newEffectSlot(id);
        if (!insertion) return 0;
        if (state.chain.size() >= presetFormat::maxSlots)
        {
            state.operationStatus = {{"native.wiring.slotLimit"}};
            ++state.revision;
            return 0;
        }
        const auto at = std::find_if(state.chain.begin(), state.chain.end(),
                                     [beforeInstance](const auto& s) { return s.instance == beforeInstance; });
        if (beforeInstance && at == state.chain.end()) return 0;
        const int row = static_cast<int>(at - state.chain.begin());
        const bool nested=state.explicitRouting && id==converter::splitId && channels!=SlotChannels::both && signal::stereoBefore(state.routing(),row);
        if (nested && state.chain.size()+2>presetFormat::maxSlots) return 0;
        if (!nested && (!signal::canInsertAt(state.routing(), row, id) || (channels != SlotChannels::both
            && (!signal::canPlaceOnLane(id) || !signal::stereoBefore(state.routing(), row))))) return 0;
        ++state.presetEdits;
        instance = ++lastSlotInstance;
        if (nested) state.chain.insert(at, {.id = converter::sumId, .instance = ++lastSlotInstance, .channels = channels});
        insertion->instance = instance;
        insertion->channels = channels;
        state.chain.insert(state.chain.begin() + row, std::move(*insertion));
        if (beforeInstance) state.options.clear();
        requestGraphLocked();
    }
    notifyHostOfStateChange();
    return instance;
}

bool PluginProcessor::moveSlotBefore(std::uint64_t instance, std::uint64_t beforeInstance,
                                    std::optional<SlotChannels> channels)
{
    {
        std::unique_lock lock(control);
        if (patch::active(state.chain)) {
            if (channels) return false;
            patch::Edit edit{patch::Action::move};
            edit.moving = instance;
            edit.to = beforeInstance;
            std::uint64_t picked = 0;
            const auto result = editPatchLocked(edit, picked);
            lock.unlock();
            if (result.wasOk()) notifyHostOfStateChange();
            return result.wasOk();
        }
        if (!signal::canMoveBefore(state.routing(), instance, beforeInstance)) return false;
        auto& slots = state.chain;
        const auto find = [&](auto id) {
            return std::find_if(slots.begin(),slots.end(),[id](const auto& s){ return s.instance == id; });
        };
        const auto from = find(instance), to = beforeInstance ? find(beforeInstance) : slots.end();
        auto selected = channels.value_or(from->channels);
        if (selected != SlotChannels::both) {
            if (from->feed != ChannelFeed::module || !signal::canPlaceOnLane(from->id)) return false;
            if (!signal::stereoBefore(state.routing(), static_cast<int>(to - slots.begin()))) {
                if (channels.has_value()) return false;
                selected = SlotChannels::both;
            }
        }
        const bool reorder = from != to && std::next(from) != to;
        if (!reorder && from->channels == selected) return false;
        ++state.presetEdits;
        from->channels = selected;
        if (reorder) {
            if (from < to) std::rotate(from, std::next(from), to);
            else std::rotate(to, from, std::next(from));
        }
        state.options.clear();
        requestGraphLocked();
    }
    notifyHostOfStateChange();
    return true;
}

bool PluginProcessor::splitSlotChannels(std::uint64_t instance)
{
    {
        std::lock_guard lock(control);
        auto& slots = state.chain;
        if (patch::active(slots)) return false;
        const auto it = std::find_if(slots.begin(), slots.end(), [instance](const ChainSlot& s) { return s.instance == instance; });
        if (it == slots.end() || slots.size() >= presetFormat::maxSlots || it->channels != SlotChannels::both
            || it->feed != ChannelFeed::module || !signal::canPlaceOnLane(it->id) || !signal::stereoBefore(state.routing(), int(it - slots.begin()))) return false;
        auto right = *it;
        ++state.presetEdits;
        it->channels = SlotChannels::left;
        right.channels = SlotChannels::right;
        right.instance = ++lastSlotInstance;
        slots.insert(std::next(it), std::move(right));
        state.options.clear();
        requestGraphLocked();
    }
    notifyHostOfStateChange();
    return true;
}

void PluginProcessor::setChannelFeed(std::uint64_t instance, ChannelFeed feed)
{
    {
        std::lock_guard lock(control);
        const auto it = std::find_if(state.chain.begin(),state.chain.end(),[instance](const auto& s){ return s.instance == instance; });
        if (state.explicitRouting || it == state.chain.end() || it->feed == ChannelFeed::module
            || (it->feed == feed && !it->bypassed)) return;
        ++state.presetEdits;
        it->feed = feed;
        it->bypassed = false;
        requestGraphLocked();
    }
    notifyHostOfStateChange();
}

bool PluginProcessor::setSlotChannels(int row, std::uint64_t instance, SlotChannels channels)
{
    {
        std::lock_guard lock(control);
        if (patch::active(state.chain) || !juce::isPositiveAndBelow(row, static_cast<int>(state.chain.size()))) return false;
        auto& slot = state.chain[(size_t)row];
        if (slot.instance != instance || slot.feed != ChannelFeed::module || !signal::canPlaceOnLane(slot.id) || slot.channels == channels
            || (channels != SlotChannels::both && !signal::stereoBefore(state.routing(), row))) return false;
        ++state.presetEdits;
        slot.channels = channels;
        requestGraphLocked();
    }
    notifyHostOfStateChange();
    return true;
}

void PluginProcessor::removeFromChain(int index, const juce::String& expectedId, std::uint64_t expectedInstance)
{
    {
        std::unique_lock lock(control);
        if (index < 0 || static_cast<size_t>(index) >= state.chain.size() || state.chain[index].id != expectedId
            || (expectedInstance && state.chain[index].instance != expectedInstance)) return;
        if (patch::active(state.chain)) {
            patch::Edit edit{patch::Action::remove};
            edit.moving = state.chain[index].instance;
            std::uint64_t picked = 0;
            const auto result = editPatchLocked(edit, picked);
            lock.unlock();
            if (result.wasOk()) notifyHostOfStateChange();
            return;
        }
        ++state.presetEdits;
        if (signal::branchBoundary(state.chain[index])) {
            const int opening=expectedId==converter::splitId ? index : signal::parentBranch(state.chain,index);
            const int end=signal::branchEnd(state.chain,opening);
            state.chain.erase(state.chain.begin()+opening,state.chain.begin()+end+1);
        } else state.chain.erase(state.chain.begin() + index);
        if (state.explicitRouting && converter::isBuiltIn(expectedId.toStdString()))
            signal::removeRedundantConverters(state.chain);
        state.options.clear();
        requestGraphLocked();
    }
    notifyHostOfStateChange();
}

void PluginProcessor::setSlotBypassed(int row, std::uint64_t instance, bool bypassed)
{
    {
        std::lock_guard lock(control);
        if (!juce::isPositiveAndBelow(row,(int)state.chain.size()) || state.chain[row].instance != instance
            || signal::branchBoundary(state.chain[row]) || patch::internal(state.chain[row].id) || state.chain[row].bypassed == bypassed) return;
        ++state.presetEdits;
        state.chain[row].bypassed = bypassed;
        const bool routingChange = state.explicitRouting && converter::isBuiltIn(state.chain[row].id.toRawUTF8());
        if (!routingChange && currentGraph && publishedRequest == graphRequest.load() && currentGraph->epoch == format.epoch
            && currentGraph->bypass(row+1,bypassed)) {
            for (auto& module : currentGraph->modules)
                if (module.slotNumber == row+1) module.hostBypassed = bypassed;
            updateActiveEffects();
            ++state.revision;
        } else requestGraphLocked();
    }
    notifyHostOfStateChange();
}
}
