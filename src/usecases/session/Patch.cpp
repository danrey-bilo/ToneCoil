#include "Patch.h"
#include "usecases/session/SignalFlow.h"
#include "usecases/presets/PresetFormat.h"
#include "usecases/session/SessionState.h"
#include "core/audio/ChannelConverter.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace tonecoil::patch
{
bool active(const Chain& chain) { return !chain.empty() && chain.back().id == outId; }
int outputs(const ChainSlot& slot) { return slot.id == splitId ? slot.wiring.width : slot.id == outId ? 0 : 1; }
juce::String sourceName(int port) { return juce::String::charToString(static_cast<juce::juce_wchar>('A' + port)); }

SlotOptions mixerOptions(const ChainSlot& slot, int number)
{
    SlotOptions result{number, slot.id.toStdString()};
    for (int p = 0; p < slot.wiring.width; ++p)
        result.controls.push_back({gainKeys[p], sourceName(p).toStdString(), "", 0., 1., .001, 1. / slot.wiring.width, true});
    return result;
}

int freeKey(const Chain& chain)
{
    std::array<bool, presetFormat::maxSlots + 1> used{};
    for (const auto& slot : chain)
        if (juce::isPositiveAndBelow(slot.wiring.key, static_cast<int>(used.size()))) used[slot.wiring.key] = true;
    const auto it = std::find(used.begin() + 1, used.end(), false);
    return it == used.end() ? 0 : static_cast<int>(it - used.begin());
}

MixerLink pairedMixer(const Chain& chain, const ChainSlot& splitter)
{
    std::vector<int> order;
    if (splitter.id != splitId || validate(chain, &order).isNotEmpty()) return {};
    std::array<unsigned, presetFormat::maxSlots + 1> origins{};
    std::array<int, maxPorts> uses{};
    MixerLink answer;
    for (int row : order) {
        const auto& slot = chain[row];
        bool matches = slot.id == mixId && splitter.wiring.width == slot.wiring.width;
        for (size_t p = 0; p < slot.wiring.inputs.size(); ++p) {
            const auto source = slot.wiring.inputs[p];
            unsigned mask = source.node < 0 ? 0u : origins[source.node];
            if (source.node == splitter.wiring.key) {
                mask = 1u << source.port;
                ++uses[source.port];
            }
            origins[slot.wiring.key] |= mask;
            matches &= mask == (1u << p);
        }
        if (matches) {
            if (answer.row >= 0) return {}; // Free patching can lead to more than one matching mixer.
            answer.row = row;
        }
    }
    if (answer.row >= 0) {
        const auto& mixer = chain[answer.row];
        for (int p = 0; p < splitter.wiring.width; ++p)
            if (uses[p] != 1 || mixer.wiring.inputs[p] != Source{splitter.wiring.key, p})
                answer.minimumWidth = std::max(answer.minimumWidth, p + 1);
    }
    return answer;
}

bool readInteger(const juce::String& text, int minimum, int maximum, int& result)
{
    if (text.isEmpty() || text.length() > 7) return false;
    const int value = text.getIntValue();
    if (value < minimum || value > maximum || juce::String(value) != text) return false;
    result = value;
    return true;
}

juce::String encodeInputs(const std::vector<Source>& sources)
{
    juce::StringArray result;
    for (auto source : sources)
        result.add(source.node < 0 ? "-" : juce::String(source.node) + "." + juce::String(source.port));
    return result.joinIntoString(",");
}

bool decodeInputs(const juce::String& text, std::vector<Source>& sources)
{
    if (text.isEmpty() || text.length() > 32) return false;
    const auto items = juce::StringArray::fromTokens(text, ",", "");
    if (items.isEmpty() || items.size() > maxPorts) return false;
    for (const auto& item : items) {
        Source src;
        if (item != "-") {
            if (!item.containsChar('.')
                || !readInteger(item.upToFirstOccurrenceOf(".", false, false), 0, presetFormat::maxSlots, src.node)
                || !readInteger(item.fromFirstOccurrenceOf(".", false, false), 0, maxPorts - 1, src.port)) return false;
        }
        sources.push_back(src);
    }
    return encodeInputs(sources) == text;
}

juce::String validate(const Chain& chain, std::vector<int>* order)
{
    const auto invalid = "native.wiring.invalidPreset";
    if (!active(chain) || chain.size() > presetFormat::maxSlots) return invalid;
    const int size = static_cast<int>(chain.size());
    std::array<int, presetFormat::maxSlots + 1> rows;
    rows.fill(-1);
    for (int i = 0; i < size; ++i) {
        const auto& slot = chain[i];
        const auto& node = slot.wiring;
        if (node.key <= 0 || node.key > presetFormat::maxSlots || rows[node.key] >= 0) return invalid;
        rows[node.key] = i;
        const bool multiple = slot.id == splitId || slot.id == mixId;
        if ((multiple && (node.width < 2 || node.width > maxPorts)) || (!multiple && node.width != 1)
            || node.inputs.size() != static_cast<size_t>(slot.id == mixId ? node.width : 1)) return invalid;
        if (!internal(slot.id)) continue;
        if (slot.bypassed || slot.channels != SlotChannels::both || slot.feed != ChannelFeed::module
            || !slot.values.empty() || (slot.id == outId && i != size - 1)) return invalid;
        for (const auto& [key, value] : slot.controls)
            if (slot.id != mixId || std::find(gainKeys, gainKeys + node.width, key) == gainKeys + node.width
                || !std::isfinite(value) || value < 0. || value > 1.) return invalid;
    }
    std::vector<int> dependencies(size);
    std::vector<std::vector<int>> users(size);
    std::array<std::array<std::uint8_t, maxPorts>, presetFormat::maxSlots + 1> fanout{};
    for (int i = 0; i < size; ++i) {
        for (auto src : chain[i].wiring.inputs) {
            if (src.node < 0) { if (src != Source{}) return invalid; continue; }
            if (src.node > presetFormat::maxSlots || !juce::isPositiveAndBelow(src.port, maxPorts)) return invalid;
            if (++fanout[src.node][src.port] > maxPorts) return "native.wiring.outputFull";
            if (!src.node) { if (src.port != 0) return invalid; continue; }
            const int source = rows[src.node];
            if (source < 0 || src.port >= outputs(chain[source])) return invalid;
            users[source].push_back(i);
            ++dependencies[i];
        }
    }

    // Legacy nested L/R converters share scratch across a balanced region. Keep
    // those internal links serial while allowing a patch cable at either end.
    int depth = 0;
    for (int i = 0; i < size; ++i) {
        if (depth && (chain[i].wiring.inputs.size() != 1
            || chain[i].wiring.inputs.front() != Source{chain[i-1].wiring.key, 0} || users[i-1].size() != 1))
            return "native.wiring.legacyPairMustBeSerial";
        if (signal::branchBoundary(chain[i])) depth += chain[i].id == converter::splitId ? 1 : -1;
        if (depth < 0) return invalid;
    }
    if (depth) return invalid;
    // Appending newly ready rows preserves FIFO order without a separate queue.
    std::vector<int> sorted;
    sorted.reserve(size);
    for (int i = 0; i < size; ++i) if (!dependencies[i]) sorted.push_back(i);
    for (size_t i = 0; i < sorted.size(); ++i)
        for (int target : users[sorted[i]]) if (--dependencies[target] == 0) sorted.push_back(target);
    if (sorted.size() != chain.size()) return "native.wiring.feedbackLoop";
    if (order) *order = std::move(sorted);
    return {};
}
}
