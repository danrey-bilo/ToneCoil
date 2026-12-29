#include "adapters/web/BridgeValues.h"
#include "adapters/web/Command.h"
#include "adapters/web/WebAudioDevice.h"
#include "infrastructure/desktop/PluginProcessor.h"
#include "infrastructure/desktop/presets/PresetCatalog.h"
#include "infrastructure/desktop/presets/PresetXml.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string_view>

void profileAudioBackends();
void profileFactory(int passes, int rate, int block, std::string_view mode,
                    const juce::String& filter = {}, const juce::String& path = {});
void checkAudioReliability();
void checkChannelWorkspace();
void checkLiveMetering();
void checkInterfaceLanguages();
void checkFactoryAudio(bool);
void checkTweedControls();
void checkMetalPedals();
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

void checkProgramCache(const PackageLibrary& library, const std::vector<InstalledEffect>& devices)
{
    const auto& device = devices.front();
    const auto wrong = juce::String::repeatedString("0", 64);
    const auto load = [&](const InstalledEffect& item) {
        return library.resolvePublishedAudio(item.id, nullptr, item.revision).program;
    };
    const std::atomic<bool> cancelled{true};
    const auto rejected = [&] {
        require(!library.needsCompilation(device.id, wrong), "Scheduled a conflicting revision");
        require(library.resolvePublishedAudio(device.id, nullptr, wrong).revision.isEmpty(),
                "Loaded a conflicting revision");
        require(!library.resolvePublishedAudio(device.id, &cancelled, device.revision).program,
                "Loaded a cancelled processor");
    };

    // Test the same guards both before and after the cache can serve this request.
    const bool cold = library.needsCompilation(device.id, device.revision);
    rejected();
    const std::weak_ptr<const portable::Program> first = load(device);
    require(!first.expired() && load(device) == first.lock(), "Recent device lost its compiled code");
    require(!library.needsCompilation(device.id, device.revision), "Scheduled a warm processor");
    rejected();

    // A held instance can outlive eviction. The cache cannot keep all the
    // other processors around after their last external owner goes away.
    const auto held = load(devices[1]);
    require(held != nullptr, "Missing second factory processor");
    for (size_t i = 2; i < 10; ++i)
        require(load(devices[i]) != nullptr, "Could not cycle the program cache");
    require(first.expired(), "Unused processor stayed alive beyond the cache limit");
    require(library.needsCompilation(device.id, device.revision) == cold, "Eviction did not restore cold state");
    require(load(devices[1]) == held, "Recompiled a processor still used in another graph");
    require(load(device) != nullptr, "Evicted processor is no longer available");
}

void checkCabinetRecall(const std::vector<InstalledEffect>& devices)
{
    // Thunder Riff used this cabinet before the microphone faders were introduced.
    const juce::String id = "731c81dc-7cb5-5ce6-b218-34595969adc7";
    const auto cabinet = std::ranges::find(devices, id, &InstalledEffect::id);
    require(cabinet != devices.end(), "Missing Satch Green cabinet");

    const auto recall = [&](const juce::String& version, const juce::String& revision) {
        juce::XmlElement session("ToneCoil");
        session.setAttribute("schema", 13);
        session.setAttribute("routing", "explicit");
        auto* effect = session.createNewChildElement("Effect");
        effect->setAttribute("id", id);
        effect->setAttribute("version", version);
        effect->setAttribute("revision", revision);
        auto* profile = effect->createNewChildElement("Choice");
        profile->setAttribute("key", "cab.profile");
        profile->setAttribute("index", 1);

        SessionChain slots;
        bool routed = false;
        const auto result = presetDetail::readSession(&session, slots, routed);
        require(result.wasOk() && routed && slots.size() == 1, "Cannot read a saved cabinet");
        const auto& slot = slots.front();
        require(slot.id == id && slot.values.at("cab.profile") == 1 && slot.controls.empty(),
                "Changed a saved cabinet profile or overrode its microphone gains");
        return slot;
    };

    const juce::String original = "0d2298d5bc05bcefbec57bfd90790f434ae9673924afbce79cf1db83425a297f";
    const juce::String mixer = "6a78a89d93e8dbb39098fdffad888aa75708b0e83af107d0d42811a919548479";
    for (const auto& saved : {recall("1.0.0", original), recall("1.0.2", mixer)})
        require(saved.version == cabinet->version && saved.revision == cabinet->revision,
                "Known cabinet did not resolve to the shipping package");

    const auto wrongVersion = recall("1.0.2", original);
    const auto wrongDigest = recall("1.0.0", mixer);
    require(wrongVersion.version == "1.0.2" && wrongVersion.revision == original
            && wrongDigest.version == "1.0.0" && wrongDigest.revision == mixer,
            "An unrecognized version and revision pair was silently replaced");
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
    require(devices.size() == 46, "Incomplete factory catalog");
    require(PackageLibrary::artworkFor("/factory/tweed-custom/hardware/vintage.webp").size > 0,
            "Missing Tweed rotary artwork");
    require(PackageLibrary::artworkFor("/factory/hardware/parts/crown.webp").size > 0,
            "Missing shared rotary artwork");
    require(!PackageLibrary::artworkFor("/factory/../tweed-custom/hardware/vintage.webp").data,
            "Noncanonical artwork path");
    checkCabinetRecall(devices);
    checkProgramCache(library, devices);
    const auto root = library.presetDirectory();
    const auto index = presetCatalog::available(root, ids, {});
    require(index.files.size() == 104, "Incomplete preset catalog");
    {
        juce::WaitableEvent complete;
        presetCatalog::Scanner scanner([&] { complete.signal(); });
        auto files = scanner.scan(root, ids, {}, {});
        require(complete.wait(5000.), "No catalog readiness notification");
        require(files.wait_for(std::chrono::seconds(0)) == std::future_status::ready,
                "Catalog signaled before results were readable");
        require(files.get().files == index.files, "Background scan does not match the catalog");
        scanner.requestStop();
        auto cancelled = std::make_shared<std::atomic<bool>>(false);
        auto stopped = scanner.scan(root, ids, {}, cancelled);
        require(stopped.get().files.isEmpty() && cancelled->load(), "Stopped catalog worker accepted a job");
    }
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
        else if (command == "profile_devices") profileAudioBackends();
        else if (command == "tweed_audio") checkFactoryAudio(false);
        else if (command == "profile" && (argc == 5 || argc == 6))
            profileFactory(std::stoi(argv[2]), std::stoi(argv[3]), std::stoi(argv[4]), argc == 6 ? argv[5] : "dual");
        else if (command == "profile_candidate" && argc == 8)
            profileFactory(std::stoi(argv[2]), std::stoi(argv[3]), std::stoi(argv[4]), argv[5], argv[6], argv[7]);
        else if (command == "metal_pedals") checkMetalPedals();
        else if (command == "studio_audio") checkFactoryAudio(true);
        else if (command == "tweed_controls") checkTweedControls();
        else if (command == "module_defaults") checkModuleDefaults(render);
        else if (command == "project_links") checkProjectLinks();
#if JUCE_WINDOWS
        else if (command == "asio") checkAsioDriver();
#endif
        else if (command == "audio") checkAudioReliability();
        else if (command == "routing") checkChannelWorkspace();
        else if (command == "interface_languages") checkInterfaceLanguages();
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
