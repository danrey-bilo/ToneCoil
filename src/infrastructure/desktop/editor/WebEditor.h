#pragma once
#include "infrastructure/desktop/InterfaceLanguage.h"
#include "infrastructure/desktop/PluginProcessor.h"
#include "infrastructure/desktop/presets/PresetCatalog.h"
#include "infrastructure/desktop/session/EditorHistory.h"
#include <juce_gui_extra/juce_gui_extra.h>
#include <future>
#include <map>

namespace juce { class AudioDeviceManager; }

namespace tonecoil
{
namespace web { enum class Command; enum class SlotCommand; struct AudioFileFilter; }

class WebEditor final : public juce::AudioProcessorEditor, private juce::MultiTimer, private juce::ChangeListener
{
public:
    explicit WebEditor(PluginProcessor&);
    ~WebEditor() override;
    void resized() override;
    juce::AudioDeviceManager* deviceManager = nullptr;
    std::function<void(bool)> onInputMuteChange;
    bool startingDevices = false, settingsRequested = false;
    bool hasPaintedBoard() const { return boardPainted; }
    void devicesOpened(juce::AudioDeviceManager&);

private:
    class Browser final : public juce::WebBrowserComponent {
    public:
        using WebBrowserComponent::WebBrowserComponent;
        bool pageAboutToLoad(const juce::String& url) override { return url == getResourceProviderRoot(); }
        void newWindowAttemptingToLoad(const juce::String&) override {}
    };
    static constexpr int panelTimer = 1, tuningTimer = 2, startupTimer = 3, navigationTimer = 4;
    void finishStartup();
    void finishGestures();
#if JUCE_WINDOWS
    void showStartupHelp();
    juce::Label startupMessage;
    juce::TextButton retryStartup;
#endif
    void timerCallback(int timerId) override;
    void showTuner(bool);
    void updateTuningTimer();
    void publishTuning();
    void publishLevels(bool force);

    void command(const juce::var&);
    bool checkCommandVersion(web::Command, const juce::var&);
    void editWiring(const patch::Edit&);
    bool editSlot(web::SlotCommand, const juce::var&);
    void endControlPreview();
    void inspect(std::uint64_t);
    bool readState();

    void chooseFile(web::Command, web::AudioFileFilter);
    void loadPreset(const juce::File&, PresetVersion expected, bool allowMissing = false);
    void savePreset(const juce::var&);
    void reportPresetConflict(const juce::String& action, const juce::var& value, PresetVersion expected);
    void refreshCatalog();

    void changeListenerCallback(juce::ChangeBroadcaster*) override;
    void publish(bool force);
    [[nodiscard]] bool publishSlotParameters(std::uint64_t instance, PresetVersion previous);
    juce::var slotFields(const ChainSlot&, int row, const juce::var& panel) const;
    struct SnapshotAssets;
    juce::var model();
    juce::Array<juce::var> librarySnapshot(SnapshotAssets&, bool patched) const;
    void addBoardSnapshot(juce::DynamicObject&, SnapshotAssets&, bool patched) const;
    void addPresetSnapshot(juce::DynamicObject&) const;
    std::optional<juce::WebBrowserComponent::Resource> resource(const juce::String&);

    using ArtworkData = std::shared_ptr<const juce::MemoryBlock>;
    struct Artwork {
        ArtworkData image;
        juce::String url;
    };
    std::map<juce::String, Artwork> art;
    std::uint64_t artSerial = 0;

    PluginProcessor& processor;
    juce::SharedResourcePointer<InterfaceLanguage> language;
    PanelState state;
    EditorHistory history;
    juce::String editedControl;
    std::array<bool, 2> activeTrims{};
    struct ControlPreview {
        std::uint64_t instance, generation;
        std::array<PluginProcessor::ControlEdit, 2> edits;
    };
    std::optional<ControlPreview> controlPreview;

    presetCatalog::Index catalog;
    std::shared_ptr<std::atomic<bool>> cancelCatalogScan;
    std::future<presetCatalog::Index> catalogScan;
    static constexpr int stepWindowMs = 1000 / 60;
    struct PresetStep {
        std::int64_t delta = 0;
        PresetVersion version;
        double due = juce::Time::getMillisecondCounterHiRes() + stepWindowMs;
    };
    std::optional<PresetStep> pendingPresetStep;
    std::uint64_t selected = 0, lastModelRevision = 0;
    juce::StringArray catalogModules;
    juce::File catalogExternal;

    juce::String notice, noticeId, lastLanguage;
    juce::var devices, lastLibraryRows;
    struct LiveFrame {
        std::array<float, 4> amplitude;
        int inputs, outputs;
        std::array<bool, 2> clips;
        float dsp;
        double rate;
        int fault;
        float trimIn, trimOut, initialOutputDb;
        bool muted, silentTuning;
        double tempo;
        bool operator==(const LiveFrame&) const = default;
    };
    std::optional<LiveFrame> lastQuietFrame;
    bool ready = false, boardPainted = false, tuner = false, refreshModel = true;
    bool catalogDirty = true, catalogRequested = false, catalogFailed = false;
    bool pickerOpen = false;
    std::array<bool, 2> clipped{};
    double pitch = 0., lastFrame = 0., nextTuningFrame = 0.;
    double nextDeviceCheck = 0.;
    double editBurstStart = 0., editBurstLast = 0.;
    bool outputReady = false;
    std::unique_ptr<juce::FileChooser> chooser;
    Browser browser;
};
}
