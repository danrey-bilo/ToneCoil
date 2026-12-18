#include "SignalFlow.h"
#include "core/audio/ChannelConverter.h"
#include <algorithm>
#include <array>

namespace tonecoil::signal
{
namespace
{
constexpr std::array sides{Path::left, Path::right};

bool converterAccepts(const juce::String& id, bool stereo)
{
    return id == (stereo ? converter::sumId : converter::splitId);
}

struct Bus {
    std::array<Port, 2> pins;
    bool duplicated = false;

    bool stereo() const { return pins[0] != pins[1]; }
    bool independent() const { return stereo() && !duplicated; }
};

bool equalGains(const ChainSlot& slot)
{
    const auto gain = [&](const char* key) {
        const auto it = slot.controls.find(key);
        return it == slot.controls.end() ? 0. : it->second;
    };
    return gain(converter::leftGain) == gain(converter::rightGain);
}

// Width queries walk the same legacy connections without allocating a diagram.
class Flow
{
public:
    Flow(const RoutingView& state, Map* diagram = nullptr, int fault = 0)
        : view(state), map(diagram), faultedSlot(fault) {}

    Bus trace(int count, int skip = -1)
    {
        auto bus = add({.routingLabel = RoutingLabel::input, .stereoOut = view.inputChannels == 2});
        for (int row = 0; row < count; ++row)
            if (row != skip) bus = step(bus, row);
        return bus;
    }

    void finish(Bus bus)
    {
        if (!view.explicitRouting && view.outputChannels == 1 && bus.independent())
            bus = mix(bus, -1);
        const bool stereo = view.outputChannels == 2 && (!view.explicitRouting || bus.stereo());
        const auto output = add({.routingLabel = RoutingLabel::output, .stereoIn = stereo});
        connect(bus, output, stereo);
    }

private:
    const RoutingView& view;
    Map* map;
    int faultedSlot;
    int index = 0;
    std::array<int, 2> nextColumn{};
    std::vector<Port> dryLanes;

    Bus add(Node node)
    {
        if (map) {
            // Opposite lanes advance independently until a shared node joins them.
            if (node.lane) node.column = nextColumn[node.lane > 0]++;
            else {
                node.column = std::max(nextColumn[0], nextColumn[1]);
                nextColumn.fill(node.column + 1);
            }
            map->nodes.push_back(node);
        }
        const int number = index++;
        return {{Port{number}, Port{number, int(node.stereoOut)}}};
    }

    void wire(Port from, Port to, Path path)
    {
        if (map) map->edges.push_back({from, to, path});
    }

    void connect(Bus from, Bus to, bool stereo)
    {
        wire(from.pins[0], to.pins[0], stereo || from.stereo() ? Path::left : Path::common);
        if (stereo) wire(from.pins[1], {to.pins[0].node, 1}, Path::right);
    }

    Bus mix(Bus bus, int row)
    {
        const auto out = add({.row = row, .routingLabel = RoutingLabel::stereoToMono, .stereoIn = true});
        connect(bus, out, true);
        return out;
    }

    Bus route(Bus bus, int row, ChannelFeed feed)
    {
        if (feed == ChannelFeed::through) return bus;
        if (feed == ChannelFeed::sum) return bus.independent() ? mix(bus, row) : bus;
        if (bus.duplicated) return bus;

        // The physical destination can collapse the drawing only, never an insertion point.
        const bool monoOutput = map && view.outputChannels == 1 && row + 1 == static_cast<int>(view.chain.size());
        if (monoOutput && !bus.stereo()) return bus;
        const int side = bus.stereo() && feed == ChannelFeed::right ? 1 : 0;
        const auto label = !bus.stereo() ? RoutingLabel::monoToBoth
            : monoOutput ? (side ? RoutingLabel::rightToMono : RoutingLabel::leftToMono)
                         : (side ? RoutingLabel::rightToBoth : RoutingLabel::leftToBoth);
        auto out = add({.row = row, .routingLabel = label, .stereoOut = !monoOutput});
        wire(bus.pins[side], out.pins[0], bus.stereo() ? sides[side] : Path::common);
        out.duplicated = !monoOutput;
        return out;
    }

    Bus convert(Bus bus, const ChainSlot& slot, int row)
    {
        const bool branch = branchBoundary(slot);
        const int side = slot.channels == SlotChannels::right ? 1 : 0;
        if (slot.id == converter::splitId) {
            if (branch) dryLanes.push_back(bus.pins[1 - side]);
            const auto label = !branch ? RoutingLabel::monoToStereo
                                       : (side ? RoutingLabel::parallelRight : RoutingLabel::parallelLeft);
            auto out = add({.row = row, .routingLabel = label, .stereoOut = true});
            wire(bus.pins[side], out.pins[0], bus.stereo() ? sides[side] : Path::common);
            out.duplicated = equalGains(slot);
            return out;
        }
        auto out = mix(bus, row);
        if (branch && !dryLanes.empty()) {
            out.pins[1 - side] = dryLanes.back();
            dryLanes.pop_back();
        }
        return out;
    }

    Bus step(Bus bus, int row)
    {
        const auto& slot = view.chain[row];
        const bool builtIn = converter::isBuiltIn(slot.id.toRawUTF8());
        const auto option = std::ranges::lower_bound(view.options, row + 1, {}, &SlotOptions::number);
        const bool prepared = option != view.options.end() && option->number == row + 1
            && option->effectId == slot.id.toRawUTF8();
        const bool missing = !builtIn && view.libraryReady && !(view.isInstalled && view.isInstalled(slot.id));
        bool off = slot.bypassed || missing || row + 1 == faultedSlot || (!prepared && view.audioGraphReady);
        if (slot.feed != ChannelFeed::module)
            return off || view.explicitRouting ? bus : route(bus, row, slot.feed);
        if (prepared && option->bypassed) off = true;

        auto label = RoutingLabel::module;
        if (builtIn) {
            if (!off && (branchBoundary(slot) || !view.explicitRouting || converterAccepts(slot.id, bus.stereo())))
                return convert(bus, slot, row);
            label = slot.id == converter::splitId ? RoutingLabel::monoToStereo : RoutingLabel::stereoToMono;
            off = true;
        } else if (slot.channels != SlotChannels::both && (bus.stereo() || !view.explicitRouting)) {
            const int side = slot.channels == SlotChannels::right ? 1 : 0;
            const auto tile = add({.row = row, .lane = side ? 1 : -1, .off = off, .missing = missing});
            wire(bus.pins[side], tile.pins[0], sides[side]);
            bus.pins[side] = tile.pins[0];
            bus.duplicated = false;
            return bus;
        }

        const bool stereo = bus.stereo() || (!off && !view.explicitRouting);
        auto out = add({.row = row, .routingLabel = label, .stereoIn = stereo, .stereoOut = stereo,
                        .off = off, .missing = missing});
        connect(bus, out, stereo);
        out.duplicated = off && bus.duplicated;
        return out;
    }
};
}

Map build(const RoutingView& state, int faultedSlot)
{
    Map map;
    map.nodes.reserve(state.chain.size() + 3);
    map.edges.reserve(2 * (state.chain.size() + 2));
    Flow flow(state, &map, faultedSlot);
    flow.finish(flow.trace(static_cast<int>(state.chain.size())));
    return map;
}

bool isAddableModule(const juce::String& id)
{
    return id.isNotEmpty() && !patch::internal(id);
}

bool canPlaceOnLane(const juce::String& id)
{
    return isAddableModule(id) && !converter::isBuiltIn(id.toRawUTF8());
}

bool canReplaceWith(const ChainSlot& source, const juce::String& targetId)
{
    return source.id != targetId && canPlaceOnLane(source.id) && canPlaceOnLane(targetId);
}

bool branchBoundary(const ChainSlot& slot)
{
    return slot.channels != SlotChannels::both && converter::isBuiltIn(slot.id.toRawUTF8());
}

int parentBranch(std::span<const ChainSlot> chain, int boundary)
{
    int depth = 0;
    for (int i = boundary - 1; i >= 0; --i) {
        if (!branchBoundary(chain[i])) continue;
        if (chain[i].id == converter::sumId) ++depth;
        else if (depth == 0) return i;
        else --depth;
    }
    return -1;
}

int branchEnd(std::span<const ChainSlot> chain, int opening)
{
    int depth = 0;
    for (int i = opening + 1; i < static_cast<int>(chain.size()); ++i) {
        if (!branchBoundary(chain[i])) continue;
        if (chain[i].id == converter::splitId) ++depth;
        else if (depth == 0) return i;
        else --depth;
    }
    return static_cast<int>(chain.size());
}

void removeRedundantConverters(SessionChain& chain)
{
    if (std::ranges::any_of(chain, branchBoundary)) return;
    juce::String previous;
    std::erase_if(chain, [&](const ChainSlot& slot) {
        if (!converter::isBuiltIn(slot.id.toRawUTF8())) return false;
        const bool redundant = previous == slot.id && !slot.bypassed && slot.values.empty() && slot.controls.empty();
        previous = slot.bypassed ? juce::String{} : slot.id;
        return redundant;
    });
}

bool stereoAfter(bool stereo, const ChainSlot& slot)
{
    if (branchBoundary(slot)) return true;
    return !slot.bypassed && converterAccepts(slot.id, stereo) ? !stereo : stereo;
}

bool stereoBefore(const RoutingView& state, int row)
{
    row = std::clamp(row, 0, static_cast<int>(state.chain.size()));
    if (!state.explicitRouting) return Flow(state).trace(row).stereo();
    bool stereo = state.inputChannels == 2;
    for (int i = 0; i < row; ++i) stereo = stereoAfter(stereo, state.chain[i]);
    return stereo;
}

bool canInsertAt(const RoutingView& state, int row, const juce::String& id)
{
    if (row < 0 || row > static_cast<int>(state.chain.size()) || !isAddableModule(id)) return false;
    if (!converter::isBuiltIn(id.toRawUTF8())) return true;
    const bool stereo = stereoBefore(state, row);
    if (!converterAccepts(id, stereo)) return false;
    if (!state.explicitRouting) return true;
    // An insertion must preserve the input of the next working converter.
    bool next = !stereo;
    for (const auto& slot : state.chain.subspan(row)) {
        if (branchBoundary(slot)) return next;
        if (!slot.bypassed && converterAccepts(slot.id, stereo)) return false;
        next = stereoAfter(next, slot);
        if (next == stereo) break;
    }
    return true;
}

bool canMoveBefore(const RoutingView& state, std::uint64_t instance, std::uint64_t beforeInstance)
{
    const auto indexOf = [&](auto id) {
        return static_cast<int>(std::ranges::find(state.chain, id, &ChainSlot::instance) - state.chain.begin());
    };
    const int count = static_cast<int>(state.chain.size()), from = indexOf(instance);
    const int to = beforeInstance ? indexOf(beforeInstance) : count;
    if (!instance || from == count || (beforeInstance && to == count)) return false;
    const auto& moved = state.chain[from];
    if (branchBoundary(moved) || parentBranch(state.chain, from) != parentBranch(state.chain, to)) return false;
    if (from == to || from + 1 == to || canPlaceOnLane(moved.id)) return true;
    if (!converter::isBuiltIn(moved.id.toRawUTF8())) return false;
    if (!state.explicitRouting) return converterAccepts(moved.id, Flow(state).trace(to, from).stereo());

    // Trace both orders together to avoid rescanning the prefix at each converter.
    bool original = state.inputChannels == 2, reordered = original;
    for (int i = 0; i <= count; ++i) {
        if (i == to) {
            if (!moved.bypassed && !converterAccepts(moved.id, reordered)) return false;
            reordered = stereoAfter(reordered, moved);
        }
        if (i == count) break;
        const auto& slot = state.chain[i];
        if (i != from) {
            if (original != reordered && (branchBoundary(slot) ? original
                    : !slot.bypassed && converterAccepts(slot.id, original))) return false;
            reordered = stereoAfter(reordered, slot);
        }
        original = stereoAfter(original, slot);
    }
    return true;
}
}
