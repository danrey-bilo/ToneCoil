#include "core/audio/ChannelConverter.h"
#include "core/audio/LocalAudioId.h"
#include "infrastructure/desktop/PluginProcessor.h"
#include "usecases/session/SignalFlow.h"
#include "usecases/presets/PresetFormat.h"
#include "PresetXml.h"
#include <algorithm>
#include "core/text/DecimalText.h"
#include <cmath>
#include <limits>

namespace tonecoil
{
bool PluginProcessor::presetChangedLocked() const
{
    return restoredEdits || !std::equal(state.chain.begin(),state.chain.end(),savedChain.begin(),savedChain.end(),
        [](const ChainSlot& a,const ChainSlot& b) {
            return a.id==b.id && a.version == b.version && a.revision == b.revision
                && a.bypassed==b.bypassed && a.feed==b.feed && a.values==b.values
                && a.channels==b.channels && a.wiring == b.wiring && a.boardPosition == b.boardPosition
                && std::equal(a.controls.begin(), a.controls.end(), b.controls.begin(), b.controls.end(),
                    [](const auto& lhs, const auto& rhs) {
                        // Slider step arithmetic and parsed decimal text may differ by a few ULPs.
                        const auto scale = std::max({1.0, std::abs(lhs.second), std::abs(rhs.second)});
                        return lhs.first == rhs.first && std::abs(lhs.second - rhs.second)
                            <= 16 * std::numeric_limits<double>::epsilon() * scale;
                    });
        });
}

juce::XmlElement PluginProcessor::encodeChain(const SessionChain& chain, bool explicitRouting, bool compatible)
{
    juce::XmlElement session("ToneCoil");
    int schema = explicitRouting ? 9 : 1;
    for (const auto& slot : chain) {
        auto* entry = session.createNewChildElement("Effect");
        entry->setAttribute("id", slot.id);
        if (slot.wiring.key) {
            schema = std::max(schema, 12);
            entry->setAttribute("node", slot.wiring.key);
            entry->setAttribute("inputs", patch::encodeInputs(slot.wiring.inputs));
            if (slot.wiring.width > 1) entry->setAttribute("ports", slot.wiring.width);
        }
        if (slot.boardPosition) {
            schema = std::max(schema, 12);
            entry->setAttribute("x", slot.boardPosition->x);
            entry->setAttribute("y", slot.boardPosition->y);
        }
        if (converter::isBuiltIn(slot.id.toStdString())) schema=std::max(schema,7);
        if (localAudio::isId(slot.id.toRawUTF8())) schema=std::max(schema,8);
        if (slot.channels != SlotChannels::both) {
            entry->setAttribute("channels", slot.channels == SlotChannels::left ? "left" : "right");
            schema = std::max(schema, signal::branchBoundary(slot) ? 11 : 10);
        }
        if (slot.bypassed) { entry->setAttribute("bypass", "1"); schema = std::max(schema,4); }
        if (slot.feed != ChannelFeed::module) {
            const char* source = "through";
            if (slot.feed == ChannelFeed::left) source = "left";
            if (slot.feed == ChannelFeed::right) source = "right";
            if (slot.feed == ChannelFeed::sum) source = "sum";
            entry->setAttribute("feed", source);
            schema = std::max(schema, slot.feed == ChannelFeed::sum ? 6 : 5);
        }
        for (const auto& [key, index] : slot.values) {
            schema = std::max(schema, 2);
            auto* value = entry->createNewChildElement("Choice");
            value->setAttribute("key", juce::String(key));
            value->setAttribute("index", static_cast<int>(index));
        }
        for (const auto& [key, number] : slot.controls) {
            schema = std::max(schema, 3);
            auto* control = entry->createNewChildElement("Control");
            control->setAttribute("key", juce::String(key));
            control->setAttribute("value", juce::String(decimal::write(number)));
        }
        if (!compatible && slot.revision.isNotEmpty()) {
            schema = 13;
            entry->setAttribute("version", slot.version);
            entry->setAttribute("revision", slot.revision);
        }
    }
    session.setAttribute("schema", schema);
    if (schema >= 9) session.setAttribute("routing", explicitRouting ? "explicit" : "legacy");
    return session;
}

bool PluginProcessor::presetAvailable(const juce::File& file, const juce::StringArray& available, bool allowMissing,
                                      const std::atomic<bool>* cancelled, juce::StringArray* dependencies,
                                      const juce::File& root)
{
    SessionChain chain;
    bool routing = false;
    if (presetDetail::readPresetFile(file, chain, routing, cancelled, nullptr, root).failed()) return false;
    for (const auto& slot : chain) {
        if (patch::internal(slot.id) || converter::isBuiltIn(slot.id.toStdString())) continue;
        if (!allowMissing && !available.contains(slot.id)) return false;
        if (dependencies) dependencies->addIfNotAlreadyThere(slot.id);
    }
    return true;
}

// Older DAW and Standalone sessions stored just the display name. Resolve it
// on the editor thread against the local catalog, outside the audio callback.
void PluginProcessor::resolvePresetSource(const juce::Array<juce::File>& catalog,
                                         std::function<juce::String(const juce::File&)> nameFor)
{
    std::uint64_t generation;
    juce::String name;
    juce::File file;
    {
        std::lock_guard lock(control);
        if (!state.needsPresetSource) return;
        state.needsPresetSource=false;
        generation=state.presetGeneration; name=state.presetName; file=state.presetFile;
        ++state.revision;
    }
    if (file==juce::File{}) {
        const auto root=presetDirectory();
        for (const auto& candidate:catalog) {
            if (!candidate.isAChildOf(root) || (nameFor ? nameFor(candidate) : candidate.getFileNameWithoutExtension()) != name) continue;
            if (file!=juce::File{}) return; // An ambiguous name cannot identify a file to replace.
            file=candidate;
        }
    }
    SessionChain baseline;
    bool explicitRouting = false;
    juce::String digest;
    if (file==juce::File{} || presetDetail::readPresetFile(file, baseline, explicitRouting, nullptr, &digest, presetDirectory()).failed()) return;
    std::lock_guard lock(control);
    if (state.presetGeneration!=generation) return;
    if (savedDigest.isNotEmpty() && savedDigest != digest) return;
    state.presetFile=file;
    savedChain=std::move(baseline); restoredEdits=state.explicitRouting!=explicitRouting; ++state.revision;
    if (savedDigest.isEmpty() && !presetChangedLocked()) savedDigest = std::move(digest);
}

juce::Result PluginProcessor::loadPreset(const juce::File& source, std::function<bool(const juce::String&)> accepts,
                                        const juce::String& displayName, std::optional<PresetVersion> expected)
{
    SessionChain chain;
    bool explicitRouting = false;
    juce::String digest;
    const auto result = presetDetail::readPresetFile(source, chain, explicitRouting, nullptr, &digest, presetDirectory());
    if (result.failed())
        return result;
    if (accepts && std::any_of(chain.begin(), chain.end(), [&](const auto& slot) { return !patch::internal(slot.id) && !accepts(slot.id); }))
        return juce::Result::fail("native.preset.missingModules");
    if (!restoreChain(std::move(chain), displayName.isNotEmpty() ? displayName : source.getFileNameWithoutExtension(),
                      source, explicitRouting, false, false, expected, std::move(digest)))
        return juce::Result::fail(presetFormat::changedWhileOpening);
    notifyHostOfStateChange();
    return juce::Result::ok();
}
}
