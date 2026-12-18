#include "SignalMap.h"
#include "BridgeValues.h"
#include "adapters/modules/ModuleLabels.h"
#include "usecases/session/SignalFlow.h"
#include <algorithm>
#include <map>

namespace tonecoil::web
{
namespace
{
const char* labelId(signal::RoutingLabel label)
{
    using signal::RoutingLabel;
    switch (label) {
        case RoutingLabel::module: return nullptr;
        case RoutingLabel::input: return "common.input";
        case RoutingLabel::output: return "common.output";
        case RoutingLabel::monoToStereo: return "routing.monoToStereo";
        case RoutingLabel::stereoToMono: return "routing.stereoToMono";
        case RoutingLabel::monoToBoth: return "routing.monoToBoth";
        case RoutingLabel::leftToBoth: return "routing.leftToBoth";
        case RoutingLabel::rightToBoth: return "routing.rightToBoth";
        case RoutingLabel::leftToMono: return "routing.leftToMono";
        case RoutingLabel::rightToMono: return "routing.rightToMono";
        case RoutingLabel::parallelLeft: return "routing.parallelLeft";
        case RoutingLabel::parallelRight: return "routing.parallelRight";
    }
    return nullptr;
}
}

juce::var signalMap(const signal::Map& map, std::span<const ChainSlot> chain, std::span<const InstalledEffect> library)
{
    juce::Array<var> nodes, edges;
    nodes.ensureStorageAllocated(static_cast<int>(map.nodes.size()));
    edges.ensureStorageAllocated(static_cast<int>(map.edges.size()));
    for (const auto& node : map.nodes) {
        auto row = object({{"row", node.row}, {"column", node.column}, {"lane", node.lane},
            {"off", node.off}, {"missing", node.missing}, {"stereoIn", node.stereoIn}, {"stereoOut", node.stereoOut}});
        auto* fields = row.getDynamicObject();
        if (const auto* id = labelId(node.routingLabel)) {
            fields->setProperty("nameId", id);
        } else if (juce::isPositiveAndBelow(node.row, static_cast<int>(chain.size()))) {
            const auto& module = chain[node.row].id;
            const auto found = std::ranges::find(library, module, &InstalledEffect::id);
            fields->setProperty("name", moduleLabels::name(module, found == library.end() ? nullptr : &*found));
        }
        nodes.add(std::move(row));
    }
    for (const auto& edge : map.edges)
        edges.add(object({{"from", edge.from.node}, {"to", edge.to.node}, {"outPin", edge.from.pin},
            {"inPin", edge.to.pin}, {"path", static_cast<int>(edge.path)}}));
    return object({{"nodes", nodes}, {"edges", edges}});
}

juce::var channelCables(const signal::Map& map, std::span<const ChainSlot> chain)
{
    const auto endpoint = [&](int index) -> juce::String {
        const auto& node = map.nodes[index];
        if (node.routingLabel == signal::RoutingLabel::input) return "in";
        if (node.routingLabel == signal::RoutingLabel::output) return "out";
        return juce::String(chain[node.row].instance);
    };
    juce::Array<var> links;
    links.ensureStorageAllocated(static_cast<int>(map.edges.size()));
    for (const auto& edge : map.edges)
        links.add(object({{"from", endpoint(edge.from.node)}, {"outlet", edge.from.pin},
            {"to", endpoint(edge.to.node)}, {"inlet", edge.to.pin}, {"lane", static_cast<int>(edge.path)}}));
    return links;
}

juce::var cables(std::span<const ChainSlot> chain, bool patched)
{
    const auto endpoint = [](const ChainSlot& slot) -> juce::String {
        return slot.id == patch::outId ? juce::String("out") : juce::String(slot.instance);
    };
    juce::Array<var> links;
    const auto add = [&](const juce::String& from, int outlet, const juce::String& to, int inlet) {
        links.add(object({{"from", from}, {"outlet", outlet}, {"to", to}, {"inlet", inlet}}));
    };

    if (patched) {
        std::map<int, juce::String> endpoints{{0, "in"}};
        for (const auto& slot : chain) endpoints.emplace(slot.wiring.key, endpoint(slot));
        for (const auto& slot : chain) {
            const auto to = endpoint(slot);
            for (size_t port = 0; port < slot.wiring.inputs.size(); ++port) {
                const auto source = slot.wiring.inputs[port];
                if (source.node >= 0) add(endpoints.at(source.node), source.port, to, static_cast<int>(port));
            }
        }
    } else {
        juce::String previous = "in";
        for (const auto& slot : chain) {
            const auto to = endpoint(slot);
            add(previous, 0, to, 0);
            previous = to;
        }
        add(previous, 0, "out", 0);
    }
    return links;
}
}
