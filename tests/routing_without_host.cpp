#include "core/audio/ChannelConverter.h"
#include "core/audio/LocalAudioId.h"
#include "core/audio/SlotBypass.h"
#include "core/audio/TunerPitch.h"
#include "core/text/DecimalText.h"
#include "usecases/presets/PresetFormat.h"
#include "usecases/session/PatchEdit.h"
#include "usecases/session/SignalFlow.h"
#include <algorithm>
#include <array>
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
using namespace tonecoil;
using signal::Path;
using signal::Port;
using signal::RoutingLabel;

void check(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}

signal::Map checkedMap(const signal::RoutingView& routing, int fault = 0)
{
    auto map = signal::build(routing, fault);
    check(map.nodes.front().row == -1 && map.nodes.back().row == -1, "A session slot replaced a device terminal");
    for (const auto& edge : map.edges) {
        const auto& from = map.nodes.at(edge.from.node);
        const auto& to = map.nodes.at(edge.to.node);
        check(from.column < to.column && edge.from.pin <= int(from.stereoOut) && edge.to.pin <= int(to.stereoIn),
            "Invalid edge direction or pin");
    }
    return map;
}

bool connected(const signal::Map& map, Port from, Port to, Path path)
{
    return std::ranges::any_of(map.edges, [&](const auto& edge) {
        return edge.from == from && edge.to == to && edge.path == path;
    });
}

void checkModuleRouting()
{
    const auto installed = [](const juce::String& id) { return id == "test-effect" || id == "replacement"; };
    SessionChain chain{{.id = "test-effect", .instance = 1}, {.id = "test-effect", .instance = 2},
                       {.id = "missing", .instance = 3}};
    chain[0].values["mode"] = 42;
    chain[1].controls["enabled"] = 0.;
    const std::vector<SlotOptions> options{{.number = 1, .effectId = "test-effect", .bypassed = true},
                                            {.number = 2, .effectId = "test-effect"}};
    const signal::RoutingView view{.chain = chain, .options = options, .inputChannels = 1, .explicitRouting = true,
        .libraryReady = true, .audioGraphReady = true, .isInstalled = installed};
    const auto mono = checkedMap(view);
    check(mono.nodes.size() == 5 && mono.nodes[1].off && !mono.nodes[2].off && mono.nodes[3].missing,
        "Repeated instances, ABI bypass or a missing module changed the wrong slot");
    check(!mono.nodes.back().stereoIn && !mono.nodes[2].stereoOut, "A module silently widened an explicit mono bus");
    check(checkedMap(view, 2).nodes[2].off, "The faulted instance is still shown as active");
    check(signal::canReplaceWith(chain[1], "replacement") && !signal::canReplaceWith(chain[1], chain[1].id)
        && !signal::canReplaceWith(chain[1], converter::sumId), "Invalid module replacement eligibility");
    check(!signal::isAddableModule({}) && !signal::isAddableModule(patch::outId)
        && signal::isAddableModule(converter::splitId) && signal::isAddableModule(converter::sumId),
        "The module picker exposed an internal endpoint or hid a converter");

    patch::EditCandidate candidate{};
    const patch::Edit insert{.action = patch::Action::insert, .module = "test-effect"};
    check(patch::applyEdit(candidate, insert, ChainSlot{"different-effect"}).failed(),
        "A prepared slot with the wrong identity was inserted");
}

void checkLanes()
{
    SessionChain chain{{.id = converter::splitId, .instance = 1}, {.id = "test-effect", .instance = 2},
                       {.id = converter::sumId, .instance = 3}};
    const signal::RoutingView view{.chain = chain, .inputChannels = 1, .explicitRouting = true};
    for (auto side : {SlotChannels::both, SlotChannels::left, SlotChannels::right}) {
        chain[1].channels = side;
        const auto map = checkedMap(view);
        check(map.nodes.size() == 5 && !map.nodes[1].stereoIn && map.nodes[1].stereoOut
            && map.nodes[3].stereoIn && !map.nodes[3].stereoOut, "Converter or slot count mismatch");
        const auto& effect = map.nodes[2];
        check(effect.stereoIn == (side == SlotChannels::both) && effect.stereoOut == effect.stereoIn,
            "Incorrect lane width");
        if (side == SlotChannels::left)
            check(effect.lane == -1 && connected(map, {1, 1}, {3, 1}, Path::right), "Lost the right dry path");
        else if (side == SlotChannels::right)
            check(effect.lane == 1 && connected(map, {1, 0}, {3, 0}, Path::left), "Lost the left dry path");
    }
    check(!signal::canMoveBefore(view, 3, 1) && !signal::canMoveBefore(view, 1, 0)
        && !signal::canInsertAt(view, 1, converter::sumId), "A converter invalidated its neighbour");
    check(signal::canMoveBefore(view, 1, 3) && signal::canMoveBefore(view, 3, 2),
        "A converter could not move past an ordinary module");
    chain[0].bypassed = true;
    check(!signal::stereoBefore(view, 2) && checkedMap(view).nodes[3].off, "Bypassed split still changed bus width");
    chain[0].bypassed = false;
    auto unmonitored = view;
    unmonitored.chain = view.chain.first(2);
    unmonitored.outputChannels = 1;
    check(checkedMap(unmonitored).nodes[2].row == 1, "An unmonitored lane lost its editable slot");
    auto duplicate = chain;
    duplicate.insert(duplicate.begin() + 2, ChainSlot{converter::splitId});
    auto customized = duplicate;
    customized[2].controls[converter::rightGain] = -5.;
    signal::removeRedundantConverters(duplicate);
    signal::removeRedundantConverters(customized);
    check(duplicate.size() == 3 && duplicate.back().id == converter::sumId && customized.size() == 4,
        "A duplicate split survived or customized gains were lost");
}

void checkNestedBranches()
{
    SessionChain chain{{.id = converter::splitId, .instance = 1, .channels = SlotChannels::right},
        {.id = converter::splitId, .instance = 2, .channels = SlotChannels::left},
        {.id = "effect", .instance = 3},
        {.id = converter::sumId, .instance = 4, .channels = SlotChannels::left},
        {.id = converter::sumId, .instance = 5, .channels = SlotChannels::right}};
    const signal::RoutingView view{.chain = chain, .explicitRouting = true};
    check(signal::parentBranch(chain, 2) == 1 && signal::branchEnd(chain, 0) == 4
        && !signal::canMoveBefore(view, 3, 0), "Nested lane bounds were not preserved");
    const auto map = checkedMap(view);
    check(connected(map, {0, 0}, {6, 0}, Path::left) && connected(map, {1, 1}, {5, 1}, Path::right)
        && map.nodes.back().stereoIn && signal::stereoBefore(view, 5), "Nested routing lost the dry lanes");
}

void checkSavedFeeds()
{
    SessionChain chain{{.id = "a", .feed = ChannelFeed::through}, {.id = "b", .feed = ChannelFeed::through}};
    signal::RoutingView view{.chain = chain};
    auto map = checkedMap(view);
    check(map.nodes.size() == 2 && map.edges.size() == 2 && connected(map, {0, 0}, {1, 0}, Path::left)
        && connected(map, {0, 1}, {1, 1}, Path::right), "Pass-through slots crossed channels or occupied map space");
    chain[1].feed = ChannelFeed::right;
    map = checkedMap(view);
    check(map.nodes.size() == 3 && map.nodes[1].routingLabel == RoutingLabel::rightToBoth
        && !map.nodes[1].stereoIn && map.nodes[1].stereoOut && connected(map, {0, 1}, {1, 0}, Path::right),
        "Right feed read the wrong input");
    view.outputChannels = 1;
    map = checkedMap(view);
    check(map.nodes.size() == 3 && map.nodes[1].routingLabel == RoutingLabel::rightToMono
        && !map.nodes[1].stereoOut, "Copied channels produced a spurious fold-down");
    check(signal::stereoBefore(view, 2), "The physical output narrowed the final insertion point");
    chain[1].feed = ChannelFeed::through;
    check(checkedMap(view).nodes[1].routingLabel == RoutingLabel::stereoToMono, "Independent stereo lost its fold-down");
    chain[1].feed = ChannelFeed::sum;
    map = checkedMap(view);
    check(map.nodes.size() == 3 && map.nodes[1].row == 1, "Mixed an already-mono signal twice");
    view.outputChannels = 2;
    map = checkedMap(view);
    check(map.edges.size() == 4 && map.nodes[1].stereoIn && !map.nodes[1].stereoOut
        && connected(map, {1, 0}, {2, 1}, Path::right), "Incorrect mixer port topology");
    view.inputChannels = 1;
    check(checkedMap(view).nodes.size() == 2, "Mono sum added a redundant converter");
    chain[1].feed = ChannelFeed::left;
    check(checkedMap(view).nodes[1].routingLabel == RoutingLabel::monoToBoth, "Mono split disappeared");
    view.outputChannels = 1;
    check(checkedMap(view).nodes.size() == 2, "A single receiver cannot use a split");
    view.inputChannels = view.outputChannels = 2;
    view.libraryReady = true;
    check(checkedMap(view).nodes.size() == 2, "An unavailable route rewired audio");
    view.isInstalled = [](const juce::String&) { return true; };
    const std::array options{SlotOptions{.number = 2, .effectId = "b", .bypassed = true}};
    view.options = options;
    check(checkedMap(view).nodes[1].routingLabel == RoutingLabel::leftToBoth,
        "An internal DSP bypass disabled a saved channel source");
}

void checkPatchLimits()
{
    constexpr int limit = presetFormat::maxSlots;
    SessionChain chain;
    for (int i = 0; i < limit; ++i) {
        const int key = limit - i;
        chain.push_back({.id = i + 1 == limit ? patch::outId : "effect",
            .wiring = {.key = key, .inputs = {{i ? key + 1 : 0, 0}}}});
    }
    std::vector<int> order;
    check(patch::validate(chain, &order).isEmpty() && order.size() == limit
        && order.front() == 0 && order.back() == limit - 1 && patch::freeKey(chain) == 0,
        "A full chain with descending keys was rejected");
    const auto output = chain.back();
    chain.resize(1);
    chain.push_back(output);
    for (const auto invalid : {patch::Source{2, 0}, patch::Source{limit + 1, 0},
            patch::Source{limit, -1}, patch::Source{limit, patch::maxPorts}, patch::Source{-2, 0}}) {
        chain.back().wiring.inputs.front() = invalid;
        check(patch::validate(chain) == "native.wiring.invalidPreset", "Invalid port or key was accepted");
    }
    chain.back().wiring.inputs.front() = {limit, 0};
    check(patch::validate(chain).isEmpty(), "A sparse patch failed validation");
    chain.back().wiring.key = limit;
    check(patch::validate(chain).isNotEmpty(), "A duplicate node key was accepted");
    chain.back().wiring.key = 1;
    for (int key = 2; key <= patch::maxPorts + 1; ++key)
        chain.insert(chain.end() - 1, ChainSlot{.id = "effect", .wiring = {.key = key, .inputs = {{limit, 0}}}});
    check(patch::validate(chain) == "native.wiring.outputFull", "An over-subscribed outlet was accepted");
}
}

int main()
{
    using namespace tonecoil;

    try {
        checkModuleRouting();
        checkLanes();
        checkNestedBranches();
        checkSavedFeeds();
        checkPatchLimits();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    const std::string hash(64, '0');
    if (!localAudio::isId(localAudio::namPrefix + hash) || !localAudio::isId(localAudio::irPrefix + hash)
        || localAudio::isId(localAudio::namPrefix + hash + "0") || detectTunerPitch({}) != 0.0) {
        std::cerr << "Core ID or tuner validation failed\n";
        return 1;
    }

    const ChainSlot mixer{.id = patch::mixId, .wiring = {.width = 4}};
    const auto mixerOptions = patch::mixerOptions(mixer, 1);
    if (mixerOptions.number != 1 || mixerOptions.controls.size() != 4
        || mixerOptions.controls.back().value != .25 || mixerOptions.controls.back().id != "mixD") {
        std::cerr << "Four-way mixer controls are invalid\n";
        return 1;
    }

    for (int width = 2; width <= patch::maxPorts; ++width) {
        const ChainSlot splitter{.id = patch::splitId, .wiring = {.key = 1, .width = width, .inputs = {{0, 0}}}};
        auto sum = mixer;
        sum.wiring.key = 2;
        sum.wiring.width = width;
        for (int lane = 0; lane < width; ++lane) sum.wiring.inputs.push_back({1, lane});
        const ChainSlot output{.id = patch::outId, .wiring = {.key = 3, .inputs = {{2, 0}}}};
        SessionChain patchChain{splitter, sum, output};
        std::vector<int> order;
        std::vector<patch::Source> inputs;
        if (patch::validate(patchChain, &order).isNotEmpty() || order != std::vector{0, 1, 2}
            || !patch::decodeInputs(patch::encodeInputs(sum.wiring.inputs), inputs) || inputs != sum.wiring.inputs
            || patch::freeKey(patchChain) != 4 || patch::pairedMixer(patchChain, splitter).row != 1) {
            std::cerr << "A valid parallel patch did not round-trip\n";
            return 1;
        }
        patchChain[0].wiring.inputs.front() = {2, 0};
        if (patch::validate(patchChain) != "native.wiring.feedbackLoop") {
            std::cerr << "A cyclic patch was accepted\n";
            return 1;
        }
        patchChain[0] = splitter;
        patchChain[1].wiring.inputs.back().port = width;
        if (patch::validate(patchChain).isEmpty()) {
            std::cerr << "An out-of-range splitter port was accepted\n";
            return 1;
        }
    }

    for (const double value : {0., -0.5, 0.00012345678901234567, 1.2345678901234567, 192000.}) {
        double decoded{};
        if (!decimal::read(decimal::write(value), decoded) || decoded != value) {
            std::cerr << "Preset number changed on round-trip\n";
            return 1;
        }
    }
    double unused{};
    if (decimal::read("+0.5", unused) || decimal::read("0.5junk", unused)
        || decimal::read("NaN", unused) || presetFormat::safeLabel("../outside", 128)) {
        std::cerr << "Invalid preset data was accepted\n";
        return 1;
    }

    engineDetail::SlotBypass bypass;
    float sample = 1.f, scratch = 0.f;
    float* channel = &sample;
    bypass.prepare(1, 3);
    bypass.process(&channel, 1, 1, &scratch, [] { return false; });
    bypass.prepare(1, 1);
    if (!bypass.process(&channel, 1, 1, &scratch, [] { return true; }) || scratch != 0.f) {
        std::cerr << "Preparing a slot must clear its dry delay and previous fault\n";
        return 1;
    }

    // The dry path must stay sample-aligned during sleep and when the wet path resumes.
    bypass.prepare(2, 3);
    float dryLeft[]{1.f, 2.f, 3.f, 4.f, 5.f}, dryRight[]{6.f, 7.f, 8.f, 9.f, 10.f};
    float* pair[]{dryLeft, dryRight};
    float dryScratch[10]{};
    if (!bypass.process(pair, 2, 2, dryScratch, [] { return true; })) return 1;
    pair[0] += 2;
    pair[1] += 2;
    if (!bypass.passDry(pair, 2, 3) || dryLeft[2] != 0.f || dryLeft[3] != 1.f || dryLeft[4] != 2.f
        || dryRight[2] != 0.f || dryRight[3] != 6.f || dryRight[4] != 7.f
        || !bypass.process(pair, 2, 3, dryScratch, [] { return true; })
        || dryScratch[0] != 3.f || dryScratch[2] != 5.f || dryScratch[3] != 8.f || dryScratch[5] != 10.f) {
        std::cerr << "Sleeping slot lost its dry delay history\n";
        return 1;
    }

    const SessionChain chain{{.id = converter::splitId}, {.id = "test-effect", .instance = 1}};
    const signal::RoutingView routing{
        .chain = chain,
        .inputChannels = 1,
        .outputChannels = 2,
        .explicitRouting = true,
        .libraryReady = true,
        .isInstalled = [](const juce::String& id) { return id == "test-effect"; },
    };

    if (signal::stereoBefore(routing, 0) || !signal::stereoBefore(routing, 1)
        || !signal::canInsertAt(routing, 2, converter::sumId)) {
        std::cerr << "Mono to stereo routing failed\n";
        return 1;
    }

    const auto map = signal::build(routing);
    const auto effect = std::ranges::find(map.nodes, 1, &signal::Node::row);
    if (effect == map.nodes.end() || effect->missing || effect->routingLabel != signal::RoutingLabel::module) {
        std::cerr << "Routing did not recognize the installed effect\n";
        return 1;
    }
    if (map.nodes.front().routingLabel != signal::RoutingLabel::input
        || map.nodes.back().routingLabel != signal::RoutingLabel::output
        || std::ranges::find(map.nodes, signal::RoutingLabel::monoToStereo, &signal::Node::routingLabel) == map.nodes.end()) {
        std::cerr << "Routing lost built-in connection roles\n";
        return 1;
    }
}
