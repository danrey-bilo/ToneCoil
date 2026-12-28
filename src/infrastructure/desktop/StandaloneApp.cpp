#include "infrastructure/desktop/editor/WebEditor.h"
#include "infrastructure/desktop/editor/WindowSizing.h"
#include "infrastructure/desktop/presets/PresetCatalog.h"
#include "infrastructure/storage/ApplicationProfile.h"
#include <juce_audio_utils/juce_audio_utils.h>
#if JUCE_WINDOWS
#include "WindowsStandalone.h"
#else
#include <juce_audio_plugin_client/Standalone/juce_StandaloneFilterWindow.h>
#endif

#if JUCE_WINDOWS
static_assert(JUCE_ASIO, "The Windows standalone app requires ASIO support.");
#endif

namespace tonecoil
{
namespace
{
#if JUCE_WINDOWS
using StandaloneHost = WindowsStandalone;
#else
using StandaloneHost = juce::StandalonePluginHolder;
#endif

juce::String applicationName()
{
   #if defined(TONECOIL_2027_PREVIEW)
    return "ToneCoil 2027 - California Drive";
   #elif defined(TONECOIL_STUDIO_MIC_LEVELS)
    return "ToneCoil - Studio Optimized (Test)";
   #elif defined(TONECOIL_STUDIO_PREVIEW)
    return "ToneCoil - Studio Test";
   #else
    return juce::String::fromUTF8(JucePlugin_Name);
   #endif
}

class StandaloneWindow final : public juce::DocumentWindow
{
public:
    StandaloneWindow(StandaloneHost& pluginHolder, juce::PropertiesFile& store)
        : DocumentWindow(applicationName(), juce::Colour(0xff181b20), minimiseButton | closeButton),
          holder(pluginHolder), settings(store)
    {
        setUsingNativeTitleBar(true);
        auto* editor = holder.processor->createEditorAndMakeActive();
        jassert(editor != nullptr);
        if (editor == nullptr) return;
        if (auto* web = dynamic_cast<WebEditor*>(editor))
        {
           #if !JUCE_WINDOWS
            web->deviceManager = &holder.deviceManager;
           #endif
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
    StandaloneHost& holder;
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
        options.applicationName = applicationProfile();
        options.filenameSuffix = ".settings";
        options.osxLibrarySubFolder = "Application Support";
       #if JUCE_LINUX || JUCE_BSD
        options.folderName = "~/.config";
       #endif
        properties.setStorageParameters(options);
        auto* store = properties.getUserSettings();
       #if JUCE_WINDOWS
        holder = std::make_unique<StandaloneHost>(*store);
       #else
        holder = std::make_unique<StandaloneHost>(store, false);
       #endif
        auto& processor = static_cast<PluginProcessor&>(*holder->processor);
        processor.setInputMuted(static_cast<bool>(holder->getMuteInputValue().getValue()));
        // A saved empty board is a deliberate choice. Seed only the first standalone session.
        if (!store->containsKey("filterState"))
        {
           #if defined(TONECOIL_2027_PREVIEW)
            processor.loadPreset(presetCatalog::factoryRoot(processor.presetDirectory())
                .getChildFile("California Drive/VXV.tonecoilpreset"));
           #elif defined(TONECOIL_STUDIO_PREVIEW)
            processor.loadPreset(presetCatalog::factoryRoot(processor.presetDirectory())
                .getChildFile("Velvet Room/Stereo Jazz Clean 1.tonecoilpreset"));
           #else
            processor.loadPreset(presetCatalog::firstSessionPreset(processor.presetDirectory()));
           #endif
        }
       #if !JUCE_WINDOWS
        // Older standalone preferences could enable two physical input ports.
        auto setup = holder->deviceManager.getAudioDeviceSetup();
        if (setup.inputChannels.countNumberOfSetBits() > 1) {
            const int first = setup.inputChannels.findNextSetBit(0);
            setup.inputChannels.clear();
            setup.inputChannels.setBit(first);
            setup.useDefaultInputChannels = false;
            holder->deviceManager.setAudioDeviceSetup(setup, true);
        }
       #endif
        if (!juce::Desktop::getInstance().getDisplays().displays.isEmpty())
        {
            window = std::make_unique<StandaloneWindow>(*holder, *store);
            window->setVisible(true);
        }
       #if JUCE_WINDOWS
        holder->start();
       #endif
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
    std::unique_ptr<StandaloneHost> holder;
    std::unique_ptr<StandaloneWindow> window;
};
}

JUCE_CREATE_APPLICATION_DEFINE(tonecoil::StandaloneApp)
