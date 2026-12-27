#include "WebEditor.h"
#include "WindowSizing.h"
#include "infrastructure/storage/ApplicationProfile.h"
#include "infrastructure/packages/PackageLibrary.h"
#include "adapters/web/BridgeValues.h"
#include "adapters/web/WebAudioDevice.h"
#include "core/audio/TunerPitch.h"
#include "adapters/localization/Translation.h"
#include <ToneCoilWeb.h>
#if JUCE_WINDOWS
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <WebView2.h>
#endif
#if JUCE_ASIO
#include <ToneCoilAsioArtwork.h>
#endif

static_assert(JUCE_MAJOR_VERSION == 9, "ToneCoil requires JUCE 9. Use a fresh build directory after upgrading.");

namespace tonecoil
{
using namespace juce;
using web::object;
namespace
{
constexpr auto tuningFrameMs = 1000.0 / PluginProcessor::tunerDisplayHz;
#if JUCE_WINDOWS
WebBrowserComponent::Options webViewOptions()
{
    using Options = WebBrowserComponent::Options;
    const auto browserProfile = applicationProfile() + "/WebView2";
    return Options{}.withBackend(Options::Backend::webview2)
        .withWinWebView2Options(Options::WinWebView2{}
            .withUserDataFolder(File::getSpecialLocation(File::userApplicationDataDirectory).getChildFile(browserProfile)));
}
#endif

WebBrowserComponent::Resource bytes(const char* data, int size, const char* mime)
{
    const auto* begin = reinterpret_cast<const std::byte*>(data);
    return { {begin, begin + size}, mime };
}

std::optional<WebBrowserComponent::Resource> webAsset(const char* name, const char* mime)
{
    // Keep the length and pointer in the same generated library. Incremental
    // builds can relink new JS/CSS without recompiling this translation unit.
    int size = 0;
    const auto* data = ToneCoilWeb::getNamedResource(name, size);
    if (data == nullptr || size <= 0) return std::nullopt;
    return bytes(data, size, mime);
}
}

std::optional<WebBrowserComponent::Resource> WebEditor::resource(const String& path)
{
    if (path == "/" || path == "/index.html") return webAsset("index_html", "text/html");
    if (path == "/app.js") return webAsset("app_js", "text/javascript");
    if (path == "/app.css") return webAsset("app_css", "text/css");
    if (path.startsWith("/factory/")) {
        const auto asset = PackageLibrary::artworkFor(path);
        if (asset.data) return bytes(asset.data, asset.size, asset.mime);
        return std::nullopt;
    }
    if (path == "/stompbox.webp") return webAsset("stompbox_webp", "image/webp");
    if (path == "/toggle.webp") return webAsset("toggle_webp", "image/webp");
    if (path == "/vh4Dial.webp") return webAsset("vh4Dial_webp", "image/webp");
    if (path == "/powerballDial.webp") return webAsset("powerballDial_webp", "image/webp");
#if JUCE_ASIO
    if (path == "/asio.png") return bytes(ToneCoilAsioArtwork::AsioCompatible_png, ToneCoilAsioArtwork::AsioCompatible_pngSize, "image/png");
#endif
    if (path.startsWith("/art/")) {
        for (const auto& entry : art) {
            if (entry.second.url != path) continue;
            const auto& image = entry.second.image;
            return bytes(static_cast<const char*>(image->getData()), static_cast<int>(image->getSize()),
                         path.endsWith(".png") ? "image/png" : "image/webp");
        }
    }
    return std::nullopt;
}

WebEditor::WebEditor(PluginProcessor& owner)
    : AudioProcessorEditor(owner), processor(owner),
      browser(
#if JUCE_WINDOWS
        webViewOptions()
#else
        WebBrowserComponent::Options{}
#endif
        .withKeepPageLoadedWhenBrowserIsHidden()
        .withNativeIntegrationEnabled()
        .withResourceProvider([this](const String& path) { return resource(path); })
        .withEventListener("command", [this](const var& message) { command(message); }))
{
    processor.preparationUpdates().addChangeListener(this);
    // Other instances may have imported a local model or impulse response.
    processor.refreshCatalog();
    addAndMakeVisible(browser);
    setResizable(true, false);
    const auto& displays = Desktop::getInstance().getDisplays();
    if (const auto* display = displays.getDisplayForPoint(Desktop::getMousePosition()))
    {
        const auto [width, height] = WindowSizing::forDisplay(*display);
        setResizeLimits(width.minimum, height.minimum, width.maximum, height.maximum);
        setSize(width.initial, height.initial);
    }
    else
        setSize(1152, 648);
    browser.goToURL(WebBrowserComponent::getResourceProviderRoot());
    startTimer(panelTimer, 1000 / 12);
#if JUCE_WINDOWS
    startTimer(startupTimer, 12000);
#endif
}

WebEditor::~WebEditor()
{
    processor.preparationUpdates().removeChangeListener(this);
    if (cancelCatalogScan) cancelCatalogScan->store(true, std::memory_order_relaxed);
    stopTimer(panelTimer);
    stopTimer(navigationTimer);
    stopTimer(tuningTimer);
    stopTimer(startupTimer);
#if JUCE_WINDOWS
    // Release WebView2's process handle before a standalone editor loses its parent HWND.
    browser.setVisible(false);
#endif
    endControlPreview();
    finishGestures();
    processor.enableMeters(false);
    processor.enableTuner(false);
    processor.inspectSlot(0);
}

juce::AudioProcessorEditor* PluginProcessor::createEditor()
{
    return new WebEditor(*this);
}

void WebEditor::resized()
{
    browser.setBounds(getLocalBounds());
#if JUCE_WINDOWS
    auto content = getLocalBounds().withSizeKeepingCentre(jmin(560, getWidth() - 24), 170);
    startupMessage.setBounds(content.removeFromTop(106));
    retryStartup.setBounds(content.withSizeKeepingCentre(jmin(230, content.getWidth()), 36));
#endif
}

#if JUCE_WINDOWS
void WebEditor::showStartupHelp()
{
    // Keep recovery native. A missing runtime cannot draw an HTML error page.
    if (!isShowing()) return;
    stopTimer(startupTimer);
    if (ready) return;
    browser.setVisible(false);
    const auto code = language->code();
    LPWSTR version = nullptr;
    const bool supported = SUCCEEDED(GetAvailableCoreWebView2BrowserVersionString(nullptr, &version)) && version;
    CoTaskMemFree(version);
    startupMessage.setText(i18n::translate(supported ? "host.editorTimeout" : "host.runtimeMissing", code), dontSendNotification);
    startupMessage.setJustificationType(Justification::centred);
    retryStartup.setButtonText(i18n::translate("host.retryEditor", code));
    retryStartup.onClick = [this] {
        finishStartup();
        browser.goToURL(WebBrowserComponent::getResourceProviderRoot());
        startTimer(startupTimer, 12000);
    };
    addAndMakeVisible(startupMessage);
    addAndMakeVisible(retryStartup);
    resized();
}
#endif

void WebEditor::finishStartup()
{
#if JUCE_WINDOWS
    stopTimer(startupTimer);
    startupMessage.setVisible(false);
    retryStartup.setVisible(false);
    browser.setVisible(true);
#endif
}

void WebEditor::devicesOpened(juce::AudioDeviceManager& manager)
{
    deviceManager = &manager;
    startingDevices = false;
    if (settingsRequested) devices = deviceSettings(manager);
    nextDeviceCheck = 0;
    refreshModel = true;
    publish(true);
}

void WebEditor::changeListenerCallback(ChangeBroadcaster*)
{
    // Do not wait for the next meter tick when a graph or catalog becomes ready.
    publish(false);
}

void WebEditor::publish(bool force)
{
    if (!ready || !browser.isShowing()) return;
    const auto now = Time::getMillisecondCounterHiRes();
    if (deviceManager && (force || now >= nextDeviceCheck)) {
        nextDeviceCheck = now + 1000;
        const bool active = hasActiveOutput(*deviceManager);
        if (outputReady != active) {
            outputReady = active;
            if (devices.isObject()) devices = deviceSettings(*deviceManager);
            refreshModel = true;
        }
    }
    const bool changed = readState();
    if (changed || force || lastModelRevision != state.revision) {
        lastModelRevision = state.revision;
        StringArray modules;
        for (const auto& e : state.library) modules.add(e.id);
        const auto external = state.presetFile.isAChildOf(processor.presetDirectory()) ? File{} : state.presetFile;
        if (catalogModules != modules || catalogExternal != external) {
            catalogModules = std::move(modules);
            catalogExternal = external;
            catalogDirty = true;
        }
    }
    refreshCatalog();
    // Slot edits reach the active panel immediately. Coalesce only their
    // redundant board snapshots, never an external change or explicit refresh.
    const bool flushEdits = editBurstStart > 0. && (now - editBurstLast >= 35. || now - editBurstStart >= 300.);
    if (changed || force || refreshModel || flushEdits || lastLanguage != language->code()) {
        editBurstStart = 0.;
        auto snapshot = model();
        // Equality includes placement flags, localized labels and artwork URLs. Always seed a new WebView.
        if (!force && pickerOpen && lastLibraryRows == snapshot["library"])
            snapshot.getDynamicObject()->removeProperty("library");
        else
            lastLibraryRows = snapshot["library"];
        browser.emitEventIfBrowserIsVisible("model", snapshot);
        refreshModel = false;
        lastLanguage = language->code();
    }
    publishLevels(force);
}

void WebEditor::publishLevels(bool force)
{
    const auto levels = processor.takePeaks();
    bool quiet = true;
    for (size_t i = 0; i < levels.amplitude.size(); ++i) {
        const auto v = levels.amplitude[i];
        if (v >= 1.f) clipped[i/2] = true;
        if (v != 0.f) quiet = false;
    }
    const LiveFrame frame{levels.amplitude, levels.inputs, levels.outputs, clipped,
        processor.getDspLoadPercent(), state.sampleRate, processor.getFaultedSlot(),
        processor.trimDb(0), processor.trimDb(1), processor.initialOutputDb(),
        processor.isInputMuted(), processor.isTuningSilently(), processor.tempoBpm()};

    // Compare before allocating any JUCE objects. Active meters still get a
    // continuous feed, even for steady tones and newly opened rack displays.
    if (quiet || frame.muted) {
        if (!force && lastQuietFrame == frame) return;
        lastQuietFrame = frame;
    } else lastQuietFrame.reset();

    Array<var> peaks;
    peaks.ensureStorageAllocated(static_cast<int>(frame.amplitude.size()));
    for (auto v : frame.amplitude) peaks.add(Decibels::gainToDecibels(v, -72.f));
    browser.emitEventIfBrowserIsVisible("live", object({
        {"peaks", peaks}, {"inputs", frame.inputs}, {"outputs", frame.outputs},
        {"clipIn", frame.clips[0]}, {"clipOut", frame.clips[1]}, {"dsp", frame.dsp},
        {"rate", frame.rate}, {"fault", frame.fault}, {"trimIn", frame.trimIn}, {"trimOut", frame.trimOut},
        {"initialOutputDb", frame.initialOutputDb}, {"muted", frame.muted},
        {"silentTuning", frame.silentTuning}, {"tempo", frame.tempo}}));
}

void WebEditor::showTuner(bool active)
{
    if (tuner == active) return;
    tuner = active;
    processor.enableTuner(active && browser.isShowing());
    updateTuningTimer();
}

void WebEditor::updateTuningTimer()
{
    pitch = lastFrame = 0.;
    if (!tuner || processor.isInputMuted()) {
        stopTimer(tuningTimer);
        if (tuner) browser.emitEventIfBrowserIsVisible("tuning", 0.);
        return;
    }
    nextTuningFrame = Time::getMillisecondCounterHiRes();
    // Poll ahead of the deadline to absorb coarse Windows timers.
    startTimer(tuningTimer, static_cast<int>(tuningFrameMs / 2.0));
}

void WebEditor::publishTuning()
{
    const auto now = Time::getMillisecondCounterHiRes();
    if (now < nextTuningFrame) return;
    if (now - nextTuningFrame >= tuningFrameMs) nextTuningFrame = now;
    nextTuningFrame += tuningFrameMs;

    const bool visible = ready && browser.isShowing();
    processor.enableTuner(visible);
    if (!visible) {
        pitch = lastFrame = 0.;
        return;
    }

    PluginProcessor::TunerFrame frame;
    const bool updated = processor.takeTunerFrame(frame);
    if (processor.isInputMuted() || !processor.audioPrepared()) pitch = 0.;
    else if (updated) {
        pitch = detectTunerPitch(frame);
        lastFrame = now;
    } else if (now - lastFrame > 350.) pitch = 0.;

    browser.emitEventIfBrowserIsVisible("tuning", pitch);
}

void WebEditor::timerCallback(int id)
{
#if JUCE_WINDOWS
    if (id == startupTimer) { showStartupHelp(); return; }
#endif
    if (id == navigationTimer) {
        // The shared JUCE timer can wake immediately after a long idle tick.
        if (pendingPresetStep && Time::getMillisecondCounterHiRes() < pendingPresetStep->due) return;
        stopTimer(navigationTimer);
        if (!pendingPresetStep) return;
    }
    if (id == tuningTimer) publishTuning();
    else publish(false);
}
}
