#pragma once

#include "infrastructure/desktop/editor/WebEditor.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_audio_plugin_client/detail/juce_CreatePluginFilter.h>
#include <thread>

namespace tonecoil
{
// Open the editor before the driver. Audio setup stays on the Windows message
// thread, which some ASIO panels require. The player starts only after recall
// and the input selection have both finished.
class WindowsStandalone final : private juce::Timer
{
public:
    explicit WindowsStandalone(juce::PropertiesFile& store)
        : processor(juce::createPluginFilterOfType(juce::AudioProcessor::wrapperType_Standalone)),
          settings(store)
    {
        processor->disableNonMainBuses();
        processor->setRateAndBufferSizeDetails(44100, 512);
        mute.setValue(store.getBoolValue("shouldMuteInput", true));
        juce::MemoryBlock data;
        if (data.fromBase64Encoding(store.getValue("filterState")) && data.getSize() > 0)
            processor->setStateInformation(data.getData(), static_cast<int>(data.getSize()));
    }

    ~WindowsStandalone() override
    {
        stopTimer();
        stopPlaying();
        if (devicesOpened) {
            deviceManager.removeMidiInputDeviceCallback({}, &player);
            deviceManager.removeAudioCallback(&player);
            const auto xml = deviceManager.createStateXml();
            settings.setValue("audioSetup", xml.get());
        }
        settings.setValue("shouldMuteInput", static_cast<bool>(mute.getValue()));
    }

    void start()
    {
        // Only compile the recall chain. A new Render for the actual device
        // format is created on the regular graph worker once the driver opens.
        PanelState state;
        static_cast<PluginProcessor&>(*processor).readPanelState(state);
        if (!state.chain.empty()) {
            warmer = std::jthread([chain = std::move(state.chain)](std::stop_token stop) {
                try {
                    const PackageLibrary library;
                    for (const auto& slot : chain) {
                        if (stop.stop_requested()) break;
                        library.resolvePublishedAudio(slot.id, nullptr, slot.revision);
                    }
                } catch (...) {
                    // Optional preparation only. The graph worker reports actual errors.
                }
            });
        }
        auto* editor = dynamic_cast<WebEditor*>(processor->getActiveEditor());
        if (!editor) return openDevices();
        editor->startingDevices = true;
        startTimer(15);
    }

    void savePluginState()
    {
        stopTimer();
        warmer.request_stop();
        juce::MemoryBlock data;
        processor->getStateInformation(data);
        settings.setValue("filterState", data.toBase64Encoding());
    }

    void stopPlaying() { player.setProcessor(nullptr); }
    juce::Value& getMuteInputValue() { return mute; }

    std::unique_ptr<juce::AudioProcessor> processor;
    juce::AudioDeviceManager deviceManager;

private:
    void timerCallback() override
    {
        auto* editor = dynamic_cast<WebEditor*>(processor->getActiveEditor());
        // Let WebView2 fetch the first set of faceplates before a synchronous
        // driver open. Neither a missing runtime nor failed artwork may stall audio.
        if (editor && ++attempts < 48 && !editor->hasPaintedBoard()) return;
        stopTimer();
        openDevices();
    }

    void openDevices()
    {
        const auto saved = settings.getXmlValue("audioSetup");
        // Register each JUCE backend before scanning. This avoids scanning all
        // five types twice on the first getAvailableDeviceTypes() call.
        juce::OwnedArray<juce::AudioIODeviceType> types;
        deviceManager.createAudioDeviceTypes(types);
        while (!types.isEmpty())
            deviceManager.addAudioDeviceType(std::unique_ptr<juce::AudioIODeviceType>(types.removeAndReturn(0)));
        const auto& available = deviceManager.getAvailableDeviceTypes();
        juce::AudioDeviceManager::AudioDeviceSetup preferred;
        const auto inputs = processor->getMainBusNumInputChannels();
        const auto outputs = processor->getMainBusNumOutputChannels();
        if (!saved && inputs > 0 && outputs > 0) {
            // In shared mode the same default endpoint can be opened as a
            // pair. Giving JUCE both names skips two throwaway format probes.
            // Keep normal device negotiation for mixed endpoints and ASIO.
            if (const auto* type = available.getFirst(); type && type->getTypeName() == "Windows Audio") {
                preferred.inputDeviceName = type->getDeviceNames(true)[type->getDefaultDeviceIndex(true)];
                preferred.outputDeviceName = type->getDeviceNames(false)[type->getDefaultDeviceIndex(false)];
            }
        }
        const bool direct = preferred.inputDeviceName.isNotEmpty() && preferred.inputDeviceName == preferred.outputDeviceName;
        const auto error = deviceManager.initialise(inputs, outputs, saved.get(), true, {}, direct ? &preferred : nullptr);
        if (direct && error.isNotEmpty()) deviceManager.initialise(inputs, outputs, nullptr, true);
        auto setup = deviceManager.getAudioDeviceSetup();
        if (setup.inputChannels.countNumberOfSetBits() > 1) {
            const int first = setup.inputChannels.findNextSetBit(0);
            setup.inputChannels.clear();
            setup.inputChannels.setBit(first);
            setup.useDefaultInputChannels = false;
            deviceManager.setAudioDeviceSetup(setup, true);
        }
        player.setProcessor(processor.get());
        deviceManager.addMidiInputDeviceCallback({}, &player);
        deviceManager.addAudioCallback(&player);
        devicesOpened = true;
        if (auto* editor = dynamic_cast<WebEditor*>(processor->getActiveEditor()))
            editor->devicesOpened(deviceManager);
        warmer.request_stop();
    }

    juce::PropertiesFile& settings;
    juce::Value mute;
    juce::AudioProcessorPlayer player;
    std::jthread warmer;
    int attempts = 0;
    bool devicesOpened = false;
};
}
