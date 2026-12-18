#include "PatchEdit.h"
#include "usecases/presets/PresetFormat.h"
#include "usecases/session/SignalFlow.h"
#include <algorithm>

namespace tonecoil::patch
{
namespace
{
void addExplicitWiring(EditCandidate& candidate)
{
    int previous = 0;
    for (auto& slot : candidate.chain) {
        slot.wiring = {previous + 1, 1, {{previous, 0}}};
        ++previous;
    }
    ChainSlot output{outId};
    output.instance = ++candidate.lastInstance;
    output.wiring = {previous + 1, 1, {{previous, 0}}};
    candidate.chain.push_back(std::move(output));
}

juce::Result checkPreviousCable(const Chain& chain, Source source, const Edit& edit)
{
    if (!edit.expected) return juce::Result::ok();
    std::optional<std::uint64_t> previous;
    if (source.node >= 0) previous = 0;
    if (source.node > 0) {
        const auto origin = std::ranges::find_if(chain, [&](const auto& slot) { return slot.wiring.key == source.node; });
        if (origin == chain.end()) return juce::Result::fail("native.wiring.invalidPorts");
        previous = origin->instance;
    }
    if (edit.expected->from != previous || edit.expected->outlet != source.port)
        return juce::Result::fail("native.wiring.cableChanged");
    return juce::Result::ok();
}

int addBeforeOutput(EditCandidate& candidate, ChainSlot slot)
{
    slot.instance = ++candidate.lastInstance;
    slot.wiring.key = freeKey(candidate.chain);
    candidate.selected = slot.instance;
    return candidate.chain.insert(candidate.chain.end() - 1, std::move(slot))->wiring.key;
}

void resizeMixer(ChainSlot& mixer, int width, int previousWidth, int splitterKey)
{
    if (!mixer.controls.empty()) {
        // Keep the existing balance and start new paths muted.
        for (int port = 0; port < maxPorts; ++port) {
            if (port >= width) mixer.controls.erase(gainKeys[port]);
            else mixer.controls.try_emplace(gainKeys[port], port < previousWidth ? 1. / previousWidth : 0.);
        }
    }
    mixer.wiring.inputs.resize(static_cast<size_t>(width));
    for (int port = previousWidth; port < width; ++port) mixer.wiring.inputs[port] = {splitterKey, port};
    mixer.wiring.width = width;
}
}

juce::Result applyEdit(EditCandidate& candidate, const Edit& edit, std::optional<ChainSlot> insertion)
{
    const auto invalid = juce::Result::fail("native.wiring.invalidPorts");
    const auto full = juce::Result::fail("native.wiring.slotLimit");
    auto& chain = candidate.chain;
    if (!active(chain)) {
        if (chain.size() >= presetFormat::maxSlots) return full;
        addExplicitWiring(candidate);
    }
    const auto byInstance = [&](std::uint64_t instance) -> ChainSlot* {
        const auto it = std::ranges::find(chain, instance, &ChainSlot::instance);
        return it == chain.end() ? nullptr : &*it;
    };
    auto* target = edit.to ? byInstance(edit.to) : &chain.back();
    if (!target || !juce::isPositiveAndBelow(edit.inlet, static_cast<int>(target->wiring.inputs.size()))) return invalid;
    const int targetKey = target->wiring.key;
    // Inserting a slot can invalidate the target pointer.
    const auto jack = [&]() -> Source& {
        const auto slot = std::ranges::find_if(chain, [&](const auto& item) { return item.wiring.key == targetKey; });
        return slot->wiring.inputs[edit.inlet];
    };
    const Source old = jack();
    if (auto result = checkPreviousCable(chain, old, edit); result.failed()) return result;

    switch (edit.action) {
        case Action::connect: {
            Source source{0, edit.outlet};
            if (edit.from) {
                const auto* from = byInstance(edit.from);
                if (!from || !juce::isPositiveAndBelow(edit.outlet, outputs(*from))) return invalid;
                source.node = from->wiring.key;
            } else if (edit.outlet) {
                return invalid;
            }
            if (source == old) return juce::Result::ok();
            jack() = source;
            break;
        }
        case Action::disconnect:
            if (old.node < 0) return juce::Result::ok();
            jack() = {};
            break;
        case Action::split: {
            if (edit.width < 2 || edit.width > maxPorts || old.node < 0) return invalid;
            if (chain.size() + 2 > presetFormat::maxSlots) return full;
            ChainSlot split{splitId};
            split.wiring = {0, edit.width, {old}};
            const int splitKey = addBeforeOutput(candidate, std::move(split));
            ChainSlot mixer{mixId};
            mixer.wiring.width = edit.width;
            for (int port = 0; port < edit.width; ++port) mixer.wiring.inputs.push_back({splitKey, port});
            const int mixerKey = addBeforeOutput(candidate, std::move(mixer));
            jack() = {mixerKey, 0};
            break;
        }
        case Action::resize: {
            const auto paired = pairedMixer(chain, *target);
            if (paired.row < 0 || edit.width < paired.minimumWidth || edit.width > maxPorts) return invalid;
            const int previousWidth = target->wiring.width;
            if (edit.width == previousWidth) return juce::Result::ok();
            resizeMixer(chain[paired.row], edit.width, previousWidth, targetKey);
            target->wiring.width = edit.width;
            candidate.selected = target->instance;
            break;
        }
        case Action::insert: {
            if (chain.size() == presetFormat::maxSlots) return full;
            if (!insertion || insertion->id != edit.module || !signal::isAddableModule(edit.module)) return invalid;
            insertion->wiring.inputs = {old};
            const int key = addBeforeOutput(candidate, std::move(*insertion));
            jack() = {key, 0};
            break;
        }
        case Action::move:
        case Action::remove: {
            auto* slot = byInstance(edit.moving);
            if (!slot || slot->id == outId || signal::branchBoundary(*slot)) return invalid;
            const int key = slot->wiring.key;
            const bool moving = edit.action == Action::move;
            if (moving && (internal(slot->id) || targetKey == key || old.node == key)) return invalid;
            const Source upstream = slot->wiring.inputs.front();
            for (auto& destination : chain)
                for (auto& input : destination.wiring.inputs)
                    if (input.node == key) input = upstream;
            if (moving) {
                slot->wiring.inputs.front() = old;
                jack() = {key, 0};
                candidate.selected = slot->instance;
            } else {
                std::erase_if(chain, [key](const auto& item) { return item.wiring.key == key; });
            }
            break;
        }
    }
    if (auto error = validate(chain); error.isNotEmpty()) return juce::Result::fail(error);
    candidate.changed = true;
    return juce::Result::ok();
}
}
