#include "core/audio/ChannelConverter.h"
#include "adapters/web/BridgeValues.h"
#include "adapters/web/Command.h"
#include "infrastructure/desktop/PluginProcessor.h"
#include "infrastructure/desktop/session/EditorHistory.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <stdexcept>
#include <thread>

namespace
{
using namespace tonecoil;

void require(bool ok, const juce::String& message)
{
    if (!ok) throw std::runtime_error(message.toStdString());
}

PanelState snapshot(PluginProcessor& processor)
{
    PanelState state;
    processor.readPanelState(state);
    return state;
}

std::vector<InstalledEffect> discover(PluginProcessor& processor)
{
    processor.refreshLibrary();
    PanelState state;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    while (std::chrono::steady_clock::now() < deadline) {
        processor.readPanelState(state);
        if (state.libraryReady) return state.library;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    throw std::runtime_error("Factory library discovery timed out");
}

// Each device receives a stereo feed, just as it does in the factory presets.
constexpr int deviceRow = 1;

ChainSlot deviceSlot(PluginProcessor& processor)
{
    const auto state = snapshot(processor);
    require(state.chain.size() == 2 && state.chain.front().id == converter::splitId,
            "The module edit changed the signal path");
    return state.chain[deviceRow];
}

bool sameSound(const ChainSlot& actual, const ChainSlot& expected)
{
    return actual.id == expected.id && actual.revision == expected.revision && actual.version == expected.version
        && actual.values == expected.values && actual.controls == expected.controls;
}

void checkPreparedValues(const ChainSlot& initial, const SlotOptions& options, const juce::String& name)
{
    for (const auto& [key, value] : initial.controls) {
        const auto spec = std::ranges::find(options.controls, key, &SlotOptions::Control::id);
        require(spec != options.controls.end() && std::abs(spec->value - value) < 1.e-5,
                name + " did not apply " + juce::String(key));
    }
    for (const auto& [key, value] : initial.values) {
        const auto spec = std::ranges::find(options.choices, key, &ChoiceSpec::id);
        require(spec != options.choices.end() && spec->defaultIndex == value,
                name + " did not select " + juce::String(key));
    }
}

void checkEdits(PluginProcessor& processor, const ChainSlot& initial, const SlotOptions& options,
                const juce::String& name)
{
    // Test only parameters exposed by the prepared processor. Some models hide inactive controls.
    const auto control = std::ranges::find_if(options.controls, [&](const auto& spec) {
        return spec.maximum > spec.minimum && initial.controls.contains(spec.id);
    });
    const auto choice = std::ranges::find_if(options.choices, [&](const auto& spec) {
        return spec.items && spec.items->size() > 1 && initial.values.contains(spec.id);
    });
    require(control != options.controls.end() || choice != options.choices.end(), name + " has no editable starting value");

    ChainSlot edited = initial;
    if (control != options.controls.end()) {
        const auto start = initial.controls.at(control->id);
        const double value = start == control->minimum ? control->maximum : control->minimum;
        const auto turn = [&](std::optional<double> amount) {
            processor.setSlotControl(deviceRow, initial.id, control->id, amount, initial.instance);
        };
        turn(value);
        edited.controls[control->id] = value;
        require(sameSound(deviceSlot(processor), edited), name + " control edit failed");
        turn(std::nullopt);
        require(sameSound(deviceSlot(processor), initial), name + " control reset changed the starting sound");
        turn(value);
    }
    if (choice != options.choices.end()) {
        const auto value = initial.values.at(choice->id) == 0 ? 1u : 0u;
        const auto select = [&](std::optional<uint32_t> index) {
            processor.setSlotChoice(deviceRow, initial.id, choice->id, index, initial.instance);
        };
        select(value);
        require(deviceSlot(processor).values.at(choice->id) == value, name + " selector edit failed");
        select(std::nullopt);
        require(sameSound(deviceSlot(processor), edited), name + " selector reset changed another parameter");
        select(value);
        edited.values[choice->id] = value;
    }
    require(sameSound(deviceSlot(processor), edited), name + " lost a manual edit");

    const juce::TemporaryFile preset(".tonecoilpreset");
    require(processor.savePreset(preset.getFile(), false).wasOk(), name + " could not save a user preset");
    juce::MemoryBlock session;
    processor.getStateInformation(session);
    require(session.getSize() > 0, name + " empty host session");

    processor.setSlotBypassed(deviceRow, initial.instance, true);
    auto beforeReset = snapshot(processor);
    require(processor.resetModule(initial.instance), name + " refused a module reset");
    require(!processor.resetModule(initial.instance), name + " marked a duplicate reset as an edit");
    const auto restored = deviceSlot(processor);
    require(restored.instance == initial.instance && restored.bypassed && sameSound(restored, initial),
            name + " module reset changed identity, bypass or starting sound");

    EditorHistory history;
    const auto afterReset = snapshot(processor);
    history.observe(beforeReset, afterReset, {});
    require(history.step(processor, afterReset, false) && sameSound(deviceSlot(processor), edited),
            name + " cannot undo a module reset");
    require(history.step(processor, snapshot(processor), true) && sameSound(deviceSlot(processor), initial),
            name + " cannot redo a module reset");

    require(processor.newPreset(), name + " failed to clear the chain");
    processor.setStateInformation(session.getData(), static_cast<int>(session.getSize()));
    const auto recalled = deviceSlot(processor);
    require(!recalled.bypassed && sameSound(recalled, edited), name + " session recall lost edits");
    require(processor.newPreset() && processor.loadPreset(preset.getFile()).wasOk(), name + " preset reload failed");
    require(sameSound(deviceSlot(processor), edited), name + " saved edits were replaced with defaults");
}
}

void checkModuleDefaults(void (*render)(tonecoil::PluginProcessor&, const juce::String&))
{
    using namespace tonecoil;
    const juce::TemporaryFile sandbox;
    PluginProcessor processor{PackageLibrary(sandbox.getFile().getChildFile("Library"))};
    processor.setNonRealtime(true);
    processor.prepareToPlay(48000., 256);
    const auto devices = discover(processor);
    require(devices.size() == 21, "Incomplete factory library");
    require(!PackageLibrary::defaultsFor(devices.front().id, "different-revision"), "Applied settings to another build");
    require(!processor.resetModule(0), "Reset with no selected device");
    require(!web::parseCommand(web::object({{"action", "resetModule"}, {"instance", "1"}})),
            "Accepted a reset without a preset generation");
    require(web::parseCommand(web::object({{"action", "resetModule"}, {"instance", "1"}, {"generation", "2"}})).has_value(),
            "Rejected a valid reset command");
    for (size_t i = 0; i < devices.size(); ++i) {
        const auto& device = devices[i];
        require(processor.newPreset() && processor.appendToChain(converter::splitId), "Could not create a stereo rig");
        const auto instance = processor.appendToChain(device.id);
        require(instance != 0, device.name + " failed to insert");
        render(processor, device.name);
        const auto state = snapshot(processor);
        const auto initial = deviceSlot(processor);
        require(initial.instance == instance && initial.id == device.id && initial.revision == device.revision
                && !initial.bypassed && (!initial.controls.empty() || !initial.values.empty()),
                device.name + " has no stored starting sound");
        require(std::ranges::find(state.playingInstances, instance) != state.playingInstances.end(),
                device.name + " is not in the active audio path");
        const auto options = std::ranges::find(state.options, deviceRow + 1, &SlotOptions::number);
        require(options != state.options.end(), device.name + " missing descriptors");
        checkPreparedValues(initial, *options, device.name);
        checkEdits(processor, initial, *options, device.name);

        const auto other = processor.replaceEffect(deviceSlot(processor).instance, devices[(i + 1) % devices.size()].id);
        require(other && processor.replaceEffect(other, device.id), device.name + " replacement failed");
        require(!processor.resetModule(other), device.name + " reset an outdated instance");
        require(sameSound(deviceSlot(processor), initial), device.name + " inserted and replaced sounds differ");
        render(processor, device.name + " replaced");
    }
}
