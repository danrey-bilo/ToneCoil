#include "infrastructure/desktop/PluginProcessor.h"
#include "usecases/presets/PresetFormat.h"
#include "infrastructure/storage/StorePaths.h"
#include "PresetXml.h"
#include "core/text/DecimalText.h"
#include "infrastructure/packages/ReleaseFormat.h"
#include <juce_cryptography/juce_cryptography.h>
#include <string_view>

namespace tonecoil
{
namespace
{
juce::String textDigest(const juce::String& text)
{
    return juce::SHA256(text.toRawUTF8(), text.getNumBytesAsUTF8()).toHexString();
}

bool sourceMatches(const juce::File& file, const juce::String& expected)
{
    if (expected.isEmpty() || file.isSymbolicLink() || !file.existsAsFile()) return false;
    auto stream = file.createInputStream();
    if (!stream || stream->getTotalLength() > presetFormat::maxBytes) return false;
    const auto digest = juce::SHA256(*stream, presetFormat::maxBytes + 1).toHexString();
    return stream->getStatus().wasOk() && digest == expected;
}
}

void PluginProcessor::getStateInformation(juce::MemoryBlock& destination)
{
    SessionChain chain;
    juce::File file;
    juce::String name, sourceDigest;
    bool dirty, explicitRouting;
    {
        std::lock_guard lock(control);
        chain=state.chain; file=state.presetFile; name=state.presetName; dirty=presetChangedLocked();
        explicitRouting = state.explicitRouting;
        sourceDigest = savedDigest;
    }
    auto session=encodeChain(chain,explicitRouting);
    const auto root = presetDirectory();
    const bool trackSource = file.isAChildOf(root) && sourceDigest.isNotEmpty();
    const bool muted = wrapperType != wrapperType_Standalone && isInputMuted();
    const bool extended = muted || session.getIntAttribute("schema") >= 13 || (trackSource && (dirty
        || sourceDigest != textDigest(session.toString(juce::XmlElement::TextFormat().withoutHeader()))));
    if (muted) session.setAttribute("muted", 1);
    if (extended) {
        session.setAttribute("schema", 13);
        session.setAttribute("routing", explicitRouting ? "explicit" : "legacy");
        if (trackSource) session.setAttribute("sourceDigest", sourceDigest);
    }
    if (name.isNotEmpty()) session.setAttribute("displayName",name);
    session.setAttribute("presetEdited",dirty ? 1 : 0);
    if (file.isAChildOf(root)) session.setAttribute("presetRef",file.getRelativePathFrom(root).replaceCharacter('\\','/'));
    if (trimDb(0)!=0.f) session.setAttribute("inputTrimDb",double(trimDb(0)));
    if (trimDb(1)!=0.f) session.setAttribute("outputTrimDb",double(trimDb(1)));
    if (const auto bpm = tempoBpm(); bpm != EngineTempo::initial) session.setAttribute("tempoBpm",bpm);
    copyXmlToBinary(session,destination);
}

bool PluginProcessor::newPreset(std::optional<PresetVersion> expected)
{
    if (!restoreChain({}, {}, {}, true, false, false, expected)) return false;
    notifyHostOfStateChange();
    return true;
}

bool PluginProcessor::restoreChain(SessionChain chain, juce::String name, juce::File source, bool explicitRouting,
                                   bool edited, bool legacyName, std::optional<PresetVersion> expected, juce::String sourceDigest)
{
    std::lock_guard lock(control);
    if (expected && *expected != state.presetVersion()) return false;
    for (auto& slot : chain) slot.instance = ++lastSlotInstance;
    state.chain = std::move(chain);
    state.explicitRouting = explicitRouting;
    explicitDeviceRouting.store(explicitRouting, std::memory_order_relaxed);
    state.operationStatus.clear();
    state.presetName = std::move(name);
    state.presetFile=std::move(source); savedChain=state.chain; restoredEdits=edited || legacyName;
    savedDigest = std::move(sourceDigest);
    state.needsPresetSource=legacyName || (edited && state.presetFile!=juce::File{});
    ++state.presetGeneration;
    state.options.clear();
    ++format.generation;

    // Publish the selection immediately. If the next preset replaces one
    // still loading, give rapid clicks a short window to settle before
    // starting another cold compilation. Host recalls never wait for this.
    const auto now = std::chrono::steady_clock::now();
    const bool interactive = expected && state.presetFile != juce::File{} && format.rate > 0 && !isNonRealtime();
    const bool browsing = interactive && !state.audioGraphReady && now - lastSelection < std::chrono::milliseconds(90);
    lastSelection = interactive ? now : std::chrono::steady_clock::time_point{};
    requestGraphLocked();
    if (browsing) prepareAfter = now + std::chrono::milliseconds(55);
    return true;
}

void PluginProcessor::setStateInformation(const void* data, int size)
{
    if (data == nullptr || size <= 8 || size > presetFormat::maxBytes + 9)
        return;
    // JUCE stores a little-endian magic and byte length before its XML. Validate
    // the tree depth and element bound before its recursive parser sees the data.
    const auto* bytes = static_cast<const char*>(data);
    const auto length = juce::ByteOrder::littleEndianInt(bytes + 4);
    if (length == 0 || length > presetFormat::maxBytes || length > static_cast<unsigned>(size - 8))
        return;
    std::string_view xml(bytes + 8, length);
    if (xml.starts_with("<?xml ")) {
        const auto end = xml.substr(0, 160).find("?>");
        if (end == xml.npos) return;
        xml.remove_prefix(end + 2);
    }
    if (!presetDetail::hasPresetXmlShape(xml)) return;
    const auto session = getXmlFromBinary(data, size);
    if (!session) return;
    const auto name = session->getStringAttribute("displayName").substring(0,255);
    session->removeAttribute("displayName");
    const bool legacyName=name.isNotEmpty() && !session->hasAttribute("presetEdited") && !session->hasAttribute("presetRef");
    const bool edited=session->getBoolAttribute("presetEdited");
    session->removeAttribute("presetEdited");
    const auto ref=session->getStringAttribute("presetRef");
    session->removeAttribute("presetRef");
    auto sourceDigest = session->getStringAttribute("sourceDigest");
    if (session->hasAttribute("sourceDigest")) {
        if (session->getIntAttribute("schema") < 13 || !releaseFormat::isDigest(sourceDigest)) return;
        session->removeAttribute("sourceDigest");
    }
    juce::File file;
    if (ref.isNotEmpty()) {
        const auto parts=juce::StringArray::fromTokens(ref,"/","");
        if (!ref.containsAnyOf(":\\\\") && !ref.startsWithChar('/') && !parts.contains("..") && !parts.contains(".")
            && (ref.endsWithIgnoreCase(".tonecoilpreset") || ref.endsWithIgnoreCase(".tcpr")))
            file=presetDirectory().getChildFile(ref);
    }
    std::array<float,2> io{};
    double bpm = EngineTempo::initial;
    if (session->hasAttribute("tempoBpm")) {
        if (!decimal::read(session->getStringAttribute("tempoBpm").toStdString(),bpm)
            || !EngineTempo::valid(bpm)) return;
        session->removeAttribute("tempoBpm");
    }
    const bool muted = session->hasAttribute("muted");
    if (muted && (session->getIntAttribute("schema") < 13 || session->getStringAttribute("muted") != "1")) return;
    session->removeAttribute("muted");
    for (int side = 0; side < 2; ++side) {
        const auto key = side ? "outputTrimDb" : "inputTrimDb";
        if (!session->hasAttribute(key)) continue;
        const auto text = session->getStringAttribute(key).toStdString();
        float value{};
        if (!decimal::read(text, value) || value < minTrimDb || value > maxTrimDb) return;
        io[(size_t)side] = value;
        session->removeAttribute(key);
    }
    SessionChain chain;
    bool explicitRouting = false;
    if (presetDetail::readSession(session.get(), chain, explicitRouting).wasOk()) {
        { std::lock_guard lock(control); tempo.set(bpm); }
        for (int side = 0; side < 2; ++side) trims[side].recall(io[side]);
        recallTrims.store(true, std::memory_order_release);
        if (wrapperType != wrapperType_Standalone && inputMuted.exchange(muted) != muted)
            tunerRequest.fetch_add(2u, std::memory_order_release);
        // A clean legacy state can only replace the exact canonical file it represents.
        if (file != juce::File{} && !edited && sourceDigest.isEmpty())
            sourceDigest = textDigest(encodeChain(chain, explicitRouting).toString(juce::XmlElement::TextFormat().withoutHeader()));
        restoreChain(std::move(chain),name,file,explicitRouting,edited,legacyName,{},std::move(sourceDigest));
    }
}

juce::Result PluginProcessor::deleteUserPreset(const juce::File& file, const juce::String& stamp, PresetVersion expected)
{
    const auto root = presetDirectory();
    const auto stale = juce::Result::fail("native.preset.deleteStale");
    if (stamp.isEmpty() || !file.isAChildOf(root.getChildFile("User"))) return stale;
    juce::InterProcessLock writer("ToneCoil-preset-writer");
    if (!writer.enter(1500)) return juce::Result::fail("native.preset.writeBusy");
    const juce::ScopeGuard unlock([&] { writer.exit(); });
    store::PathPins pins;
    if (!pins.directory(root)) return stale;
    for (auto folder = file.getParentDirectory(); folder != root; folder = folder.getParentDirectory())
        if (!pins.directory(folder) || folder == folder.getParentDirectory()) return stale;
    if (presetCatalog::userStamp(file, root) != stamp) return stale;
    {
        std::lock_guard lock(control);
        if (state.presetVersion() != expected) return stale;
    }
    if (!file.moveToTrash()) return juce::Result::fail("native.preset.deleteFailed");
    {
        std::lock_guard lock(control);
        if (state.presetFile != file) return juce::Result::ok();
        // Keep the running graph and all edits. Save will create a fresh personal preset.
        state.presetFile = juce::File{};
        savedDigest.clear();
        state.needsPresetSource = false;
        restoredEdits = true;
        ++state.presetGeneration;
        ++state.revision;
    }
    notifyHostOfStateChange();
    return juce::Result::ok();
}

juce::Result PluginProcessor::savePreset(const juce::File& destination, bool replaceExisting,
                                       std::optional<std::uint64_t> expectedGeneration)
{
    return writePreset(destination, replaceExisting, expectedGeneration, {});
}

juce::Result PluginProcessor::exportCompatiblePreset(const juce::File& destination, PresetVersion expected)
{
    return writePreset(destination, false, {}, expected);
}

juce::Result PluginProcessor::writePreset(const juce::File& destination, bool replaceExisting,
                                         std::optional<std::uint64_t> expectedGeneration,
                                         std::optional<PresetVersion> exportVersion)
{
    if (destination.isAChildOf(presetCatalog::factoryRoot(presetDirectory())))
        return juce::Result::fail("native.preset.destinationFailed");
    if (!destination.hasFileExtension(presetFormat::extensions) || destination.isDirectory())
        return juce::Result::fail("native.preset.useExtension");
    juce::InterProcessLock writer("ToneCoil-preset-writer");
    if (!writer.enter(1500)) return juce::Result::fail("native.preset.writeBusy");
    const juce::ScopeGuard unlock([&]{writer.exit();});
    if (!replaceExisting && destination.exists()) {
        return juce::Result::fail("native.preset.nameTaken");
    }
    SessionChain snapshot;
    std::uint64_t generation;
    bool explicitRouting;
    std::optional<juce::String> original;
    {
        std::lock_guard lock(control);
        generation=state.presetGeneration;
        if ((expectedGeneration && generation!=*expectedGeneration) || (exportVersion && *exportVersion != state.presetVersion()))
            return juce::Result::fail("native.preset.activeChanged");
        if (replaceExisting && destination == state.presetFile) original = savedDigest;
        snapshot=state.chain;
        explicitRouting=state.explicitRouting;
    }
    const auto xml = encodeChain(snapshot,explicitRouting,exportVersion.has_value()).toString(juce::XmlElement::TextFormat().withoutHeader());
    const auto size = xml.getNumBytesAsUTF8();
    if (size > presetFormat::maxBytes) return juce::Result::fail("native.preset.tooLarge");
    const auto digest = textDigest(xml);
    juce::TemporaryFile stage(destination);
    {
        auto output = stage.getFile().createOutputStream();
        if (!output || !output->write(xml.toRawUTF8(), size))
            return juce::Result::fail("native.preset.writeTemporaryFailed");
        output->flush();
        if (output->getStatus().failed() || output->getPosition() != static_cast<juce::int64>(size))
            return juce::Result::fail("native.preset.commitFailed");
    }
    // Both the compare and the commit run under the cross-process preset writer lock.
    if (original && !sourceMatches(destination, *original))
        return juce::Result::fail(presetFormat::sourceChanged);
    if (!(replaceExisting ? stage.overwriteTargetFileWithTemporary() : store::publish(stage.getFile(),destination,false)))
        return juce::Result::fail("native.preset.destinationFailed");
    if (exportVersion) return juce::Result::ok();
    {
        std::lock_guard lock(control);
        if (state.presetGeneration==generation) {
            savedChain=std::move(snapshot); restoredEdits=false; state.needsPresetSource=false; state.presetFile=destination;
            savedDigest=digest;
            state.presetName=destination.getFileNameWithoutExtension(); ++state.revision; ++state.presetGeneration;
            if (currentGraph && state.audioGraphReady && !silentExport.load()) state.playingPreset = state.presetName;
        }
    }
    notifyHostOfStateChange();
    return juce::Result::ok();
}

}
