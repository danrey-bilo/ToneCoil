#include "infrastructure/desktop/editor/WebEditor.h"
#include "infrastructure/desktop/editor/WindowSizing.h"
#include "infrastructure/desktop/presets/PresetCatalog.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_audio_plugin_client/Standalone/juce_StandaloneFilterWindow.h>

#if JUCE_WINDOWS
static_assert(JUCE_ASIO, "The Windows standalone app requires ASIO support.");
#endif

namespace tonecoil
{
namespace
{
juce::String applicationName()
{
    return juce::String::fromUTF8(JucePlugin_Name);
}

class StandaloneWindow final : public juce::DocumentWindow
{
public:
    StandaloneWindow(juce::StandalonePluginHolder& pluginHolder, juce::PropertiesFile& store)
        : DocumentWindow(applicationName(), juce::Colour(0xff181b20), minimiseButton | closeButton),
          holder(pluginHolder), settings(store)
    {
        setUsingNativeTitleBar(true);
        auto* editor = holder.processor->createEditorAndMakeActive();
        jassert(editor != nullptr);
        if (editor == nullptr) return;
        if (auto* web = dynamic_cast<WebEditor*>(editor))
        {
            web->deviceManager = &holder.deviceManager;
            web->onInputMuteChange = [this](bool mute) { holder.getMuteInputValue().setValue(mute); };
        }
        setResizable(editor->isResizable(), false);
        setContentOwned(editor, true);
        const auto saved = juce::Rectangle<int>::fromString(settings.getValue("desktopWindowBounds"));
        const auto& displays = juce::Desktop::getInstance().getDisplays();
        const auto* display = saved.isEmpty() ? displays.getDisplayForPoint(juce::Desktop::getMousePosition())
                                              : displays.getDisplayForRect(saved);
        if (display != nullptr)
        {
            const auto [width, height] = WindowSizing::forDisplay(*display);
            const auto work = display->userBounds.getLargestIntegerWithin();
            // The standalone size includes the OS frame. VST3 has a host-owned border.
            juce::BorderSize<int> frame;
            if (const auto* peer = getPeer())
                if (const auto nativeFrame = peer->getFrameSizeIfPresent()) frame = *nativeFrame;
            auto bounds = saved.isEmpty() ? work.withSizeKeepingCentre(width.initial, height.initial) : saved;
            bounds.setSize(juce::jlimit(width.minimum, width.maximum, bounds.getWidth()),
                           juce::jlimit(height.minimum, height.maximum, bounds.getHeight()));
            setResizeLimits(width.minimum, height.minimum, width.maximum, height.maximum);
            setBoundsConstrained(frame.subtractedFrom(bounds.constrainedWithin(work)));
        }
    }

    ~StandaloneWindow() override
    {
        if (!isMinimised() && !isFullScreen())
        {
            auto bounds = getBounds();
            if (const auto* peer = getPeer())
                if (const auto frame = peer->getFrameSizeIfPresent()) frame->addTo(bounds);
            settings.setValue("desktopWindowBounds", bounds.toString());
        }
        holder.stopPlaying();
        if (auto* editor = holder.processor->getActiveEditor())
            holder.processor->editorBeingDeleted(editor);
        clearContentComponent();
    }

    void closeButtonPressed() override { juce::JUCEApplication::getInstance()->systemRequestedQuit(); }

private:
    juce::StandalonePluginHolder& holder;
    juce::PropertiesFile& settings;
};
}

class StandaloneApp final : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override { return applicationName(); }
    const juce::String getApplicationVersion() override { return JucePlugin_VersionString; }
    bool moreThanOneInstanceAllowed() override { return true; }
    void anotherInstanceStarted(const juce::String&) override {}

    void initialise(const juce::String&) override
    {
        juce::PropertiesFile::Options options;
        options.applicationName = "ToneCoil Offline";
        options.filenameSuffix = ".settings";
        options.osxLibrarySubFolder = "Application Support";
       #if JUCE_LINUX || JUCE_BSD
        options.folderName = "~/.config";
       #endif
        properties.setStorageParameters(options);
        auto* store = properties.getUserSettings();
        holder = std::make_unique<juce::StandalonePluginHolder>(store, false);
        auto& processor = static_cast<PluginProcessor&>(*holder->processor);
        processor.setInputMuted(static_cast<bool>(holder->getMuteInputValue().getValue()));
        // A saved empty board is a deliberate choice. Seed only the first standalone session.
        if (!store->containsKey("filterState"))
            processor.loadPreset(presetCatalog::firstSessionPreset(processor.presetDirectory()));
        // Older standalone preferences could enable two physical input ports.
        auto setup = holder->deviceManager.getAudioDeviceSetup();
        if (setup.inputChannels.countNumberOfSetBits() > 1) {
            const int first = setup.inputChannels.findNextSetBit(0);
            setup.inputChannels.clear();
            setup.inputChannels.setBit(first);
            setup.useDefaultInputChannels = false;
            holder->deviceManager.setAudioDeviceSetup(setup, true);
        }
        if (!juce::Desktop::getInstance().getDisplays().displays.isEmpty())
        {
            window = std::make_unique<StandaloneWindow>(*holder, *store);
            window->setVisible(true);
        }
    }

    void systemRequestedQuit() override
    {
        if (juce::ModalComponentManager::getInstance()->cancelAllModalComponents())
        {
            juce::Timer::callAfterDelay(100, [] {
                if (auto* app = juce::JUCEApplicationBase::getInstance()) app->systemRequestedQuit();
            });
            return;
        }
        quit();
    }

    void shutdown() override
    {
        if (holder != nullptr) holder->savePluginState();
        window.reset();
        holder.reset();
        properties.saveIfNeeded();
        juce::LocalisedStrings::setCurrentMappings(nullptr);
    }

private:
    juce::ApplicationProperties properties;
    std::unique_ptr<juce::StandalonePluginHolder> holder;
    std::unique_ptr<StandaloneWindow> window;
};
}

JUCE_CREATE_APPLICATION_DEFINE(tonecoil::StandaloneApp)
