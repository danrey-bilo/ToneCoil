#pragma once

#include "core/audio/TunerPitch.h"
#include "infrastructure/desktop/presets/PresetCatalog.h"
#include "PanelState.h"
#include "infrastructure/audio/AudioEngine.h"
#include "infrastructure/packages/PackageLibrary.h"
#include "infrastructure/LocalAudio/LocalAudioStore.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <thread>
#include <vector>

namespace tonecoil
{
class PluginProcessor final : public juce::AudioProcessor
{
public:
    PluginProcessor();
    // Offline rendering tools may also open previously recorded stereo sources.
    enum class InputMode { guitar, stereoSource };
    explicit PluginProcessor(PackageLibrary, InputMode = InputMode::guitar);
    ~PluginProcessor() override;

    void prepareToPlay(double sampleRate, int maximumBlockSize) override;
    void releaseResources() override;
    void reset() override;
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processBlockBypassed(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void processProfiledBlock(juce::AudioBuffer<float>&, DspProfile&);
    using AudioProcessor::processBlock;
    using AudioProcessor::processBlockBypassed;
    bool hasEditor() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override;
    const juce::String getName() const override { return "ToneCoil"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return tailSeconds.load(); }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

// Editor snapshot. Copies state under the control lock.
    bool readPanelState(PanelState&) const;
    void inspectSlot(std::uint64_t instance);

// Live audio trims, meters and tuner state shared with the callback.
    static constexpr float minTrimDb = -60.f, maxTrimDb = 12.f;
    float initialOutputDb() const noexcept;
    double tempoBpm() const noexcept { return tempo.bpm(); }
    void setTempoBpm(double);
    void tapTempo(double milliseconds);
    float trimDb(int side) const noexcept;
    void setTrimDb(int side, float db);
    void beginTrimGesture(int side);
    void endTrimGesture(int side);
    bool isInputMuted() const noexcept { return inputMuted.load(std::memory_order_relaxed); }
    void setInputMuted(bool value) noexcept;
    bool audioPrepared() const noexcept { return meterChannels.load(std::memory_order_relaxed) > 0; }
    bool resetPending() const noexcept { return resetRequested.load() != resetApplied.load(); }
    float getDspLoadPercent() const noexcept { return dspLoadPercent.load(std::memory_order_relaxed); }
    int getFaultedSlot() const noexcept { return faultedSlot.load(std::memory_order_relaxed); }
    struct Peaks {
        std::array<float, 4> amplitude{}; // Input L/R followed by output L/R.
        int inputs = 0, outputs = 0;
        std::uint64_t epoch = 0;
    };
    void enableMeters(bool enabled) noexcept;
    Peaks takePeaks() noexcept;

    static constexpr int tunerDisplayHz = 30;
    using TunerFrame = tonecoil::TunerFrame;
    void enableTuner(bool enabled) noexcept;
    void setSilentTuning(bool enabled) noexcept;
    bool isTuningSilently() const noexcept { return silentTuning.load(std::memory_order_relaxed); }
    bool takeTunerFrame(TunerFrame& destination) noexcept;

    // Local audio imports run on the graph worker.
    void importLocalAudio(juce::File);
    void importLocalAudio(juce::Array<juce::File>);
    void refreshLibrary();
    // Low-priority editor discovery. Audio preparation may interrupt and reschedule it.
    void refreshCatalog();
    void retryGraph();
    bool useInstalledVersion(std::uint64_t instance, const juce::String& expectedRevision = {});

    std::uint64_t appendToChain(const juce::String& id, std::uint64_t beforeInstance = 0,
                                SlotChannels channels = SlotChannels::both, std::optional<PresetVersion> expected = {});
    void removeFromChain(int index, const juce::String& expectedId, std::uint64_t expectedInstance = 0);
    std::uint64_t replaceEffect(std::uint64_t instance, const juce::String& newId);
    bool resetModule(std::uint64_t instance);
    bool moveSlotBefore(std::uint64_t instance, std::uint64_t beforeInstance,
                        std::optional<SlotChannels> channels = {});
    juce::Result editPatch(const patch::Edit&, std::uint64_t& selected, std::optional<PresetVersion> expected = {});
    bool positionOnBoard(std::uint64_t instance, std::optional<BoardPosition> point);
    bool splitSlotChannels(std::uint64_t instance);
    void setChannelFeed(std::uint64_t instance, ChannelFeed feed);
    bool setSlotChannels(int row, std::uint64_t instance, SlotChannels channels);

    void setSlotBypassed(int row, std::uint64_t instance, bool bypassed);
    void setSlotChoice(int index, const juce::String& expectedId, const std::string& key, std::optional<uint32_t> item,
                       std::uint64_t expectedInstance = 0);
    struct ControlEdit { std::string key; std::optional<double> value; };
    void setSlotControl(int index, const juce::String& expectedId, const std::string& key, std::optional<double> value,
                        std::uint64_t expectedInstance = 0);
    void setSlotControls(int index, const juce::String& expectedId, std::span<const ControlEdit> edits,
                         std::uint64_t expectedInstance);
    // Audition on the current render graph. A missing value restores the saved control.
    void previewSlotControls(std::uint64_t instance, std::uint64_t generation, const std::array<ControlEdit, 2>& edits);

    juce::ChangeBroadcaster& preparationUpdates() { return panelUpdates; }
    presetCatalog::Scanner& presetScanner() { return catalogScanner; }
    juce::File presetDirectory() const { return packages.presetDirectory(); }
    bool newPreset(std::optional<PresetVersion> expected = {});
    static bool presetAvailable(const juce::File&, const juce::StringArray&, bool allowMissing = false,
                                const std::atomic<bool>* cancelled = nullptr, juce::StringArray* dependencies = nullptr,
                                const juce::File& root = {});
    // Filesystem work. Call on a control/UI thread.
    juce::Result loadPreset(const juce::File&, std::function<bool(const juce::String&)> accepts = {},
                            const juce::String& displayName = {},
                            std::optional<PresetVersion> expected = {});
    void resolvePresetSource(const juce::Array<juce::File>& catalog,
                             std::function<juce::String(const juce::File&)> nameFor = {});
    juce::Result savePreset(const juce::File&, bool replaceExisting = true,
                            std::optional<std::uint64_t> expectedGeneration = {});
    juce::Result exportCompatiblePreset(const juce::File&, PresetVersion expected);
    juce::Result deleteUserPreset(const juce::File&, const juce::String& stamp, PresetVersion expected);

private:
    friend class EditorHistory;
    bool restoreEditorState(const SessionChain&, bool explicitRouting, PresetVersion expected);
    using AudioImports = std::deque<juce::Array<juce::File>>;
    struct AudioFormat
    {
        double rate = 0.0;
        int block = 0, channels = 0;
        std::uint64_t epoch = 0;
        int inputs = 2;
        std::uint64_t generation = 0, reset = 0;
    };
    struct PatchRenderer;
    using PreparedPresentations = std::map<int, std::shared_ptr<const InstalledEffect>>;
    struct RenderGraph
    {
        AudioEngine engine;
        std::shared_ptr<PatchRenderer> patch;
        std::uint64_t generation = 0, reset = 0;
        bool permitTransition = false;
        juce::AudioBuffer<float> dryDelay;
        int dryHead = 0;
        void captureDry(const juce::AudioBuffer<float>& input, juce::AudioBuffer<float>& dry, int inputs, int outputs) noexcept;
        std::uint64_t epoch = 0;
        double rate = 0.0, tickScale = 0.0;
        std::vector<EffectModule> modules;
        ChainReport report;
        PreparedPresentations presentations;
        bool stereoOnMono = false, explicitRouting = false, omittedSlots = false;
        juce::AudioBuffer<float> stereoScratch;
        int render(juce::AudioBuffer<float>&, int channels, DspProfile*) noexcept;
        bool queueControl(int number,const std::string& key,double value);
        bool bypass(int number, bool bypassed);
        bool reachesOutput(int number) const;
        int renderPatch(juce::AudioBuffer<float>&, int, DspProfile*) noexcept;
        bool patchControl(int number, const std::string&, double);
    };
    struct GraphWork
    {
        AudioFormat target;
        SessionChain chain;
        AudioImports imports;
        std::uint64_t request, inspection;
        bool explicitRouting, scanLibrary, prepareAudio, refresh;
    };
    struct PreparedGraph
    {
        std::unique_ptr<RenderGraph> graph;
        std::vector<SlotOptions> offlineOptions;
        PreparedPresentations offlinePresentations;
        std::vector<i18n::Diagnostic> warnings;
        bool keepCurrent = false;
    };

    void requestGraphLocked(bool refresh = false);
    void updateRevisionIssues(const SessionChain&, const PreparedPresentations&);
    void notifyHostOfStateChange();
    static juce::XmlElement encodeChain(const SessionChain&, bool explicitRouting, bool compatible = false);
    juce::Result writePreset(const juce::File&, bool replace, std::optional<std::uint64_t> generation,
                             std::optional<PresetVersion> exportVersion);
    bool presetChangedLocked() const;
    bool restoreChain(SessionChain, juce::String name, juce::File source, bool explicitRouting,
                       bool edited = false, bool legacyName = false, std::optional<PresetVersion> expected = {},
                       juce::String sourceDigest = {});
    SessionChain savedChain;
    juce::String savedDigest;
    bool restoredEdits = false;
    EngineTempo tempo;
    std::atomic<bool> explicitDeviceRouting{true};
    std::atomic<bool> inputMuted{false};
    void runWorker();
    std::optional<GraphWork> takeGraphWork();
    void scanLibrary(const AudioImports&, bool discovery);
    PreparedGraph prepareGraph(const GraphWork&);
    bool canKeepPatch(const GraphWork&);
    void inspectWithoutAudio(const GraphWork&, PreparedGraph&);
    void applyPreparedGraph(const GraphWork&, PreparedGraph);
    std::unique_ptr<RenderGraph> buildGraph(GraphBudget&, const AudioFormat&, const SessionChain&, std::vector<i18n::Diagnostic>& warnings,
                                            bool& keepCurrent, bool explicitRouting, int firstSlotNumber = 1,
                                            const std::vector<int>* slotNumbers = nullptr);
    std::unique_ptr<RenderGraph> buildPatch(GraphBudget&, const AudioFormat&, const SessionChain&, bool explicitRouting,
                                            std::vector<i18n::Diagnostic>& warnings, bool& keepCurrent);
    juce::Result editPatchLocked(const patch::Edit&, std::uint64_t& selected);
    std::optional<ChainSlot> newEffectSlot(const juce::String&) const;
    void publish(std::unique_ptr<RenderGraph>);
    void capturePeaks(const juce::AudioBuffer<float>&, int channels, int offset) noexcept;
    void captureTuner(const juce::AudioBuffer<float>&, int channels) noexcept;
    void resetTunerWindow() noexcept;

    // Audio touches only these atomics and the published graph. One callback runs
    // per processor instance. The worker owns graph construction and destruction.
    std::atomic<RenderGraph*> published { nullptr };
    std::atomic<RenderGraph*> inCallback { nullptr };
    std::atomic<RenderGraph*> fadingTo { nullptr };
    std::atomic<RenderGraph*> playing { nullptr };
    void finishTransition(RenderGraph*) noexcept;
    std::atomic<bool> needsProcessing{false}, silentExport{false}, blockedPlayback{false};
    void updateActiveEffects();
    std::atomic<std::uint64_t> resetRequested{0}, resetApplied{0};
    std::atomic<std::uint64_t> audioEpoch { 0 };
    std::atomic<float> dspLoadPercent { -1.0f };
    std::atomic<int> faultedSlot { 0 };
    std::atomic<double> tailSeconds { 0.0 };
    std::atomic<bool> metersEnabled { false }, tunerReady { false };
    std::array<std::atomic<float>, 4> pendingPeaks{};
    // Two nibbles publish an entire I/O layout atomically.
    std::atomic<int> meterChannels { 0 };
    struct Parameter {
        juce::AudioParameterFloat* value = nullptr; // Owned by JUCE.
        bool editing = false;
        void gesture(bool);
        void change(float);
        void recall(float);
    };
    void registerParameters();
    std::array<Parameter, 2> trims{};
    std::atomic<bool> recallTrims{false};
    std::array<juce::SmoothedValue<float>, 2> trimRamps;
    juce::AudioBuffer<float> inputScratch, dryScratch, transitionScratch;
    juce::SmoothedValue<float> bypassMix;
    bool firstBlock = true;
    int transitionFrames = 0, transitionLeft = 0;
    void processAudio(juce::AudioBuffer<float>&, DspProfile*, bool bypassed = false);
    void processChannels(juce::AudioBuffer<float>&, int inputs, int outputs, DspProfile*, bool bypassed);
    int renderLive(RenderGraph&, juce::AudioBuffer<float>&, int channels, DspProfile*);
    bool waitForGraph();
    void applyTrim(juce::AudioBuffer<float>&, int channels, int side) noexcept;
    void applyTunerMonitorGain(juce::AudioBuffer<float>&, int channels) noexcept;
    std::atomic<bool> silentTuning { false };
    juce::SmoothedValue<float> tunerMonitorGain { 1.f };
    std::atomic<unsigned> tunerRequest { 0 }; // An odd generation enables input capture.
    // Single producer (audio), single consumer (editor). A published frame stays immutable
    // until the editor copies it and returns ownership by clearing tunerReady.
    TunerFrame tunerFrame;
    std::array<float, TunerFrame::windowSize> tunerHistory{};
    unsigned captureGeneration = 0;
    int tunerHead = 0, tunerCount = 0, tunerSinceFrame = 0, tunerHop = 1;
    int tunerStride = 1, tunerPhase = 0, tunerChannel = 0, tunerQuietSamples = 0;
    float tunerAccumulator = 0.0f;
    double tunerRate = 0.0;
    std::unique_ptr<RenderGraph> currentGraph;
    std::vector<std::unique_ptr<RenderGraph>> retiredGraphs;

    mutable std::mutex control;
    std::condition_variable wake;
    std::condition_variable graphReady;
    const InputMode inputMode;
    PanelState state;
    std::uint64_t lastSlotInstance = 0;
    std::uint64_t inspectedInstance = 0;
    std::map<std::uint64_t,ControlValues> pendingLive;
    std::uint64_t publishedRequest = 0; // protected by control, before host latency notification
    AudioFormat format;
    std::atomic<std::uint64_t> graphRequest { 0 }, appliedRequest { 0 };
    // Only repeated interactive selections can defer work on an unfinished preset.
    std::chrono::steady_clock::time_point lastSelection{}, prepareAfter{};
    AudioImports pendingImports;
    // Library worker only. Remember repeated imports across scans without touching files or presets.
    std::uint64_t importSequence = 0;
    std::map<juce::String, std::uint64_t> importBatches;
    bool needsScan = false, needsGraph = false, refreshOnly = false, discoverCatalog = false;
    bool exportTimedOut = false;
    std::atomic<bool> interruptDiscovery{false};
    // Written only with control held. A newer request cancels the setup
    // of the old chain, never rendering or the user's file import.
    std::atomic<bool> interruptBuild{false};
    std::atomic<bool> stopping{false};
    PackageLibrary packages;
    // The notifier outlives both workers. Only the editor subscribes, and
    // audio callbacks never post messages or hold a pointer to the editor.
    juce::ChangeBroadcaster panelUpdates;
    presetCatalog::Scanner catalogScanner{[this] { panelUpdates.sendChangeMessage(); }};
    localAudio::Store localAssets;
    std::thread worker;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginProcessor)
};
}
