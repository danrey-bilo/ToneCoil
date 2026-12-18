#include "WebEditor.h"
#include "WindowSizing.h"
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
    constexpr auto browserProfile = "ToneCoil Offline/WebView2";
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
    if (path == "/vh4Dial.webp") return webAsset("vh4Dial_webp", "image/webp");
    if (path == "/powerballDial.webp") return webAsset("powerballDial_webp", "image/webp");
#if JUCE_ASIO
    if (path == "/asio.png") return bytes(ToneCoilAsioArtwork::AsioCompatible_png, ToneCoilAsioArtwork::AsioCompatible_pngSize, "image/png");
#endif
    if (path.startsWith("/art/")) {
        for (const auto& entry : art) {
            if (entry.second.url != path) continue;
            if (const auto* webp = std::get_if<std::shared_ptr<const MemoryBlock>>(&entry.second.image))
                return bytes(static_cast<const char*>((*webp)->getData()), static_cast<int>((*webp)->getSize()), "image/webp");
            MemoryOutputStream stream;
            if (PNGImageFormat().writeImageToStream(std::get<Image>(entry.second.image), stream))
                return bytes(static_cast<const char*>(stream.getData()), static_cast<int>(stream.getDataSize()), "image/png");
            break;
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
    if (cancelCatalogScan) cancelCatalogScan->store(true, std::memory_order_relaxed);
    stopTimer(panelTimer);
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
    if (changed || force || refreshModel || lastLanguage != language->code()) {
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
    Array<var> peaks;
    const auto levels = processor.takePeaks();
    for (size_t i = 0; i < levels.amplitude.size(); ++i) {
        const auto v = levels.amplitude[i];
        if (v >= 1.f) clipped[i/2] = true;
        peaks.add(Decibels::gainToDecibels(v, -72.f));
    }
    const bool muted = processor.isInputMuted();
    const auto live = object({{"peaks", peaks}, {"inputs", levels.inputs}, {"outputs", levels.outputs},
        {"clipIn", clipped[0]}, {"clipOut", clipped[1]}, {"dsp", processor.getDspLoadPercent()},
        {"rate", state.sampleRate}, {"fault", processor.getFaultedSlot()}, {"trimIn", processor.trimDb(0)}, {"trimOut", processor.trimDb(1)},
        {"initialOutputDb", processor.initialOutputDb()},
        {"muted", muted}, {"silentTuning", processor.isTuningSilently()}});
    if (!force && muted && live == lastMutedLive) return;
    browser.emitEventIfBrowserIsVisible("live", live);
    lastMutedLive = muted ? live : var{};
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
    if (id == tuningTimer) publishTuning();
    else publish(false);
}
}
