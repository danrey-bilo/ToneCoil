#include "adapters/web/BridgeValues.h"
#include "adapters/web/Command.h"
#include "adapters/web/WebAudioDevice.h"
#include "infrastructure/desktop/PluginProcessor.h"
#include "infrastructure/desktop/presets/PresetCatalog.h"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string_view>

void checkAudioReliability();
void checkChannelWorkspace();
void checkLiveMetering();
void checkModuleDefaults(void (*render)(tonecoil::PluginProcessor&, const juce::String&));
void checkLocalAudio(const juce::File&);
void checkNamContainer(const juce::File&);

namespace
{
using namespace tonecoil;

void require(bool ok, const juce::String& context)
{
    if (!ok) throw std::runtime_error(context.toStdString());
}

#if JUCE_WINDOWS
void checkAsioDriver()
{
    juce::AudioDeviceManager manager;
    const auto settings = deviceSettings(manager);
    const auto* types = settings["types"].getArray();
    require(types && types->contains(juce::var("ASIO")), "ASIO missing from the Settings driver list");
    juce::AudioIODeviceType* asio = nullptr;
    for (auto* type : manager.getAvailableDeviceTypes())
        if (type->getTypeName() == "ASIO") asio = type;
    require(asio != nullptr, "ASIO backend unavailable");
    require(!asio->hasSeparateInputsAndOutputs(), "ASIO must use a single duplex device");
    asio->scanForDevices();
    const auto devices = asio->getDeviceNames(false);
    require(devices == asio->getDeviceNames(true), "ASIO input and output lists differ");
    std::cout << "ASIO devices: " << devices.joinIntoString(", ") << std::endl;
    require(!manager.getCurrentAudioDevice(), "Listing ASIO drivers opened a device");
}
#endif

void checkProjectLinks()
{
    const auto check = [](const char* destination, std::string_view expected) {
        const auto command = web::parseCommand(web::object({
            {"action", "openProject"}, {"value", destination}, {"url", "https://example.org/"}
        }));
        require(command && command->action == web::Command::openProject
                && command->projectUrl && expected == command->projectUrl, "Wrong GitHub destination");
    };
    check("repository", "https://github.com/danrey-bilo/ToneCoil");
    check("release", "https://github.com/danrey-bilo/ToneCoil/releases/latest");
    for (const juce::var& value : {juce::var{}, juce::var{1}, juce::var{"release/preview"},
                                  juce::var{"https://example.org/"}, juce::var{"file:///local"}})
        require(!web::parseCommand(web::object({{"action", "openProject"}, {"value", value}})),
                "Accepted an unsupported project destination");
    require(!web::parseCommand(web::object({{"action", "openProject"}})), "Missing project destination");
}

void render(PluginProcessor& processor, const juce::String& name)
{
    juce::AudioBuffer<float> audio(2, 256);
    juce::MidiBuffer midi;
    float peak = 0.f;
    for (int i = 0; i < 80; ++i) {
        audio.clear();
        for (int j = 0; j < audio.getNumSamples(); ++j)
            audio.setSample(0, j, .07f * std::sin(.0576f * static_cast<float>(i * 256 + j)));
        processor.processBlock(audio, midi);
        for (int channel = 0; channel < 2; ++channel) {
            for (int j = 0; j < audio.getNumSamples(); ++j) {
                const float sample = audio.getSample(channel, j);
                require(std::isfinite(sample), name);
                peak = std::max(peak, std::abs(sample));
            }
        }
    }

    PanelState state;
    processor.readPanelState(state);
    require(!processor.getFaultedSlot(), name + " DSP fault");
    require(state.audioWarnings.empty(), name + " " + i18n::localizeDiagnostics(state.audioWarnings, "en"));
    require(state.revisionIssues.empty(), name + " revision mismatch");
    require(state.audioGraphReady && !state.chain.empty(), name + " graph unavailable");
    require(peak > 1.e-6f, name + " silence");
    std::cout << name << " peak " << peak << std::endl;
}

void checkFactory()
{
    const juce::TemporaryFile sandbox;
    PackageLibrary library(sandbox.getFile().getChildFile("Library"));
    const auto devices = library.list();
    juce::StringArray ids;
    for (const auto& device : devices) {
        std::cout << device.name << " " << device.version << std::endl;
        require(device.metadata.panel.isObject() && device.metadata.equipment, "Missing panel for " + device.name);
        require(device.revision.length() == 64 && !ids.contains(device.id), "Incorrect identity");
        ids.add(device.id);
    }
    require(devices.size() == 21, "Incomplete factory catalog");
    require(library.resolvePublishedAudio(ids[0], nullptr, juce::String::repeatedString("0", 64)).revision.isEmpty(),
            "Loaded a conflicting revision");
    const auto root = library.presetDirectory();
    const auto index = presetCatalog::available(root, ids, {});
    require(index.files.size() == 38, "Incomplete preset catalog");
    PluginProcessor processor(library);
    processor.setNonRealtime(true);
    processor.prepareToPlay(48000., 256);
    const auto starter = presetCatalog::firstSessionPreset(root);
    require(index.files.contains(starter), "First session sound missing from the library");
    processor.setTrimDb(1, -12.f);
    require(processor.loadPreset(starter).wasOk() && processor.trimDb(1) == -12.f, "First session setup failed");
    render(processor, "First standalone session");
    processor.setTrimDb(1, 0.f);
    for (const auto& file : index.files) {
        const auto result = processor.loadPreset(file);
        require(result.wasOk(), file.getFileName() + " " + result.getErrorMessage());
        render(processor, index.name(file));
    }
    juce::MemoryBlock state;
    processor.getStateInformation(state);
    require(state.getSize() > 0, "Empty host session");
    PluginProcessor reopened(library);
    reopened.setNonRealtime(true);
    reopened.prepareToPlay(48000., 256);
    reopened.setStateInformation(state.getData(), static_cast<int>(state.getSize()));
    render(reopened, "Recalled session");
    require(!presetCatalog::factoryRoot(root).exists(), "Factory presets written to disk");
}
}

int main(int argc, char** argv)
{
    try {
        juce::ScopedJuceInitialiser_GUI gui;
        if (argc < 2) return 2;
        const std::string_view command(argv[1]);
        if (command == "factory") checkFactory();
        else if (command == "module_defaults") checkModuleDefaults(render);
        else if (command == "project_links") checkProjectLinks();
#if JUCE_WINDOWS
        else if (command == "asio") checkAsioDriver();
#endif
        else if (command == "audio") checkAudioReliability();
        else if (command == "routing") checkChannelWorkspace();
        else if (command == "meters") checkLiveMetering();
        else if (command == "local" && argc == 3) checkLocalAudio(juce::File(argv[2]));
        else if (command == "nam" && argc == 3) checkNamContainer(juce::File(argv[2]));
        else return 2;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
