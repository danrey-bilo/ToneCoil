#include "PresetXml.h"
#include "PresetCatalog.h"
#include "infrastructure/packages/ReleaseFormat.h"
#include "infrastructure/packages/StudioCompatibility.h"
#include "core/audio/ChannelConverter.h"
#include "usecases/audio/LocalSlot.h"
#include "core/audio/ParameterLimits.h"
#include "core/text/DecimalText.h"
#include "usecases/session/SignalFlow.h"
#include "usecases/presets/PresetFormat.h"
#include <juce_cryptography/juce_cryptography.h>
#include <algorithm>

namespace tonecoil::presetDetail
{
// Only a single root and its slot tags are allowed. Check the shape before
// passing user-controlled text to the general-purpose XML parser.
bool hasPresetXmlShape(std::string_view xml)
{
    int depth = 0, roots = 0, elements = 0;
    while (!xml.empty())
    {
        const auto start = xml.find('<');
        if (xml.substr(0, start).find_first_not_of(" \t\r\n") != std::string_view::npos)
            return false;
        if (start == std::string_view::npos)
            break;
        const auto end = xml.find('>', start + 1);
        if (end == std::string_view::npos)
            return false;
        const auto tag = xml.substr(start, end - start + 1);
        xml.remove_prefix(end + 1);
        if (tag.starts_with("<!") || tag.starts_with("<?"))
            return false;
        if (tag.starts_with("</"))
        {
            --depth;
            if (depth < 0)
                return false;
        }
        else
        {
            ++elements;
            ++depth;
            if (depth == 1)
                ++roots;
            if (elements > presetFormat::maxSlots * (limits::choices + limits::controls + 1) + 1 || depth > 3 || roots > 1)
                return false;
            if (tag.ends_with("/>"))
                --depth;
        }
    }
    return roots == 1 && depth == 0;
}

juce::Result readSession(const juce::XmlElement* session, SessionChain& result, bool& explicitRouting)
{
    const auto schema = session ? session->getStringAttribute("schema") : juce::String{};
    const int version = schema.getIntValue();
    const auto routing = session ? session->getStringAttribute("routing") : juce::String{};
    if (session == nullptr || !session->hasTagName("ToneCoil")
        || session->getNumAttributes() != (version >= 9 ? 2 : 1) || version < 1 || version > 13
        || schema != juce::String(version) || (version >= 9 && routing != "explicit" && routing != "legacy"))
        return juce::Result::fail("native.preset.unknownSchema");

    for (auto* entry : session->getChildIterator())
    {
        const auto id = entry->getStringAttribute("id");
        const bool bypass = version >= 4 && entry->getStringAttribute("bypass") == "1";
        const bool builtIn = converter::isBuiltIn(id.toRawUTF8());
        const bool local = localAudio::isId(id.toRawUTF8());
        const bool hasFeed = version >= 5 && entry->hasAttribute("feed") && !builtIn && !local && !patch::internal(id);
        const bool hasChannels = !hasFeed && version >= 9 && entry->hasAttribute("channels")
            && (signal::canPlaceOnLane(id) || (version >= 11 && builtIn));
        const bool wired = version >= 12 && entry->hasAttribute("node");
        const bool positioned = version >= 12 && entry->hasAttribute("x");
        const bool pinned = version >= 13 && !builtIn && !local && !patch::internal(id) && entry->hasAttribute("revision");
        const bool ports = wired && (id == patch::splitId || id == patch::mixId);
        if (!entry->hasTagName("Effect")
            || entry->getNumAttributes() != 1 + int(bypass) + int(hasFeed) + int(hasChannels) + 2 * int(wired)
                + int(ports) + 2 * int(positioned) + 2 * int(pinned)
            || (!local && !releaseFormat::isUuid(id.toRawUTF8())))
            return juce::Result::fail("native.preset.invalidEffect");
        if (result.size() >= presetFormat::maxSlots)
            return juce::Result::fail("native.wiring.slotLimit");
        ChainSlot slot {id, {}};
        if (pinned) {
            slot.version = entry->getStringAttribute("version");
            slot.revision = entry->getStringAttribute("revision");
            if (!releaseFormat::parseVersion(slot.version) || !releaseFormat::isDigest(slot.revision))
                return juce::Result::fail("native.preset.invalidEffect");
            restoreStudioRevision(id, slot.version, slot.revision);
        }
        slot.bypassed = bypass;
        if (wired && (!patch::readInteger(entry->getStringAttribute("node"), 1, presetFormat::maxSlots, slot.wiring.key)
            || !patch::decodeInputs(entry->getStringAttribute("inputs"), slot.wiring.inputs)
            || (ports && !patch::readInteger(entry->getStringAttribute("ports"), 2, patch::maxPorts, slot.wiring.width))))
            return juce::Result::fail("preset.invalidPatchPort");
        if (positioned) {
            BoardPosition point;
            if (!patch::readInteger(entry->getStringAttribute("x"), -100000, 100000, point.x)
                || !patch::readInteger(entry->getStringAttribute("y"), -100000, 100000, point.y))
                return juce::Result::fail("preset.invalidPosition");
            slot.boardPosition = point;
        }
        if (patch::internal(id) && !wired) return juce::Result::fail("preset.missingPatchRouting");
        if (hasChannels) {
            const auto value = entry->getStringAttribute("channels");
            if (value == "left") slot.channels = SlotChannels::left;
            else if (value == "right") slot.channels = SlotChannels::right;
            else return juce::Result::fail("native.preset.invalidChannel");
        }
        if (hasFeed) {
            const auto value = entry->getStringAttribute("feed");
            if (value == "through") slot.feed = ChannelFeed::through;
            else if (value == "left") slot.feed = ChannelFeed::left;
            else if (value == "right") slot.feed = ChannelFeed::right;
            else if (version >= 6 && value == "sum") slot.feed = ChannelFeed::sum;
            else return juce::Result::fail("native.preset.unknownChannelSource");
        }
        for (auto* choice : entry->getChildIterator()) {
            const auto key = choice->getStringAttribute("key");
            if (choice->getFirstChildElement() || !limits::validKey(key.toRawUTF8()))
                return juce::Result::fail("native.preset.invalidSlotParameter");
            if (choice->getNumAttributes() != 2) return juce::Result::fail("native.preset.invalidSlotParameter");
            if (version >= 3 && choice->hasTagName("Control")) {
                const auto number = choice->getStringAttribute("value").toStdString();
                double value = 0;
                if (number.size() > 32 || !decimal::read(number, value) || slot.controls.size() >= limits::controls ||
                    !slot.controls.emplace(key.toStdString(), value).second)
                    return juce::Result::fail("native.preset.invalidNumericValue");
                continue;
            }
            const auto value = choice->getStringAttribute("index");
            if (version == 1 || !choice->hasTagName("Choice") ||
                value.isEmpty() || value.length() > 4 || !value.containsOnly("0123456789") || value.getIntValue() >= limits::choiceItems ||
                slot.values.size() >= limits::choices || !slot.values.emplace(key.toStdString(), value.getIntValue()).second)
                return juce::Result::fail("native.preset.invalidChoice");
        }
        if (local) {
            const bool nam = localAudio::hasNamPrefix(id.toRawUTF8());
            if (version < 8 || !localAudio::validSlot(nam, slot.values, slot.controls))
                return juce::Result::fail("preset.invalidLocalSlot");
            std::erase_if(slot.values, [](const auto& entry) { return entry.second == localAudio::fullMode; });
            std::erase_if(slot.controls, [](const auto& entry) {
                return entry.first == localAudio::outputKey && entry.second == 0.;
            });
        }
        if (builtIn) {
            if (version < 7 || !validConverterChoices(id.toRawUTF8(), slot.values))
                return juce::Result::fail("native.preset.invalidConverter");
            for (const auto& [key, value] : slot.controls)
                if (!converter::validGain(key, value))
                    return juce::Result::fail("native.preset.invalidChannelGain");
            std::erase_if(slot.controls, [](const auto& entry) { return entry.second == 0.; });
        }
        result.push_back(std::move(slot));
    }
    std::vector<SlotChannels> branchStack;
    for (const auto& slot:result) if(signal::branchBoundary(slot)) {
        if (routing!="explicit" || slot.bypassed || !slot.values.empty()) return juce::Result::fail("preset.invalidBranch");
        if (slot.id==converter::splitId) branchStack.push_back(slot.channels);
        else if (branchStack.empty() || branchStack.back()!=slot.channels) return juce::Result::fail("preset.invalidBranchReturn");
        else branchStack.pop_back();
    }
    if (!branchStack.empty()) return juce::Result::fail("preset.missingBranchReturn");
    if (std::ranges::any_of(result, [](const ChainSlot& s){ return s.wiring.key != 0; })) {
        if (auto error = patch::validate(result); error.isNotEmpty()) return juce::Result::fail(error);
    }
    explicitRouting = routing == "explicit";
    if (version == 9 && explicitRouting) signal::removeRedundantConverters(result);
    return juce::Result::ok();
}

namespace
{
juce::Result parsePreset(std::string_view xml, SessionChain& chain, bool& explicitRouting, juce::String* digest)
{
    if (xml.empty()) return juce::Result::fail("native.preset.emptyOrMissing");
    if (xml.size() > presetFormat::maxBytes) return juce::Result::fail("native.preset.tooLarge");
    const auto size = static_cast<int>(xml.size());
    if (xml.find('\0') != xml.npos || !juce::CharPointer_UTF8::isValidString(xml.data(), size)
        || !hasPresetXmlShape(xml))
        return juce::Result::fail("native.preset.invalidFile");
    const auto document = juce::parseXML(juce::String::fromUTF8(xml.data(), size));
    const auto parsed = readSession(document.get(), chain, explicitRouting);
    if (parsed.wasOk() && digest) *digest = juce::SHA256(xml.data(), xml.size()).toHexString();
    return parsed;
}
}

juce::Result readPresetFile(const juce::File& source, SessionChain& chain, bool& explicitRouting,
                            const std::atomic<bool>* cancelled, juce::String* digest, const juce::File& root)
{
    if (cancelled && cancelled->load(std::memory_order_relaxed)) return juce::Result::fail("preset.catalogUnavailable");
    if (root != juce::File{} && source.isAChildOf(presetCatalog::factoryRoot(root)))
        return parsePreset(presetCatalog::factoryData(source, root), chain, explicitRouting, digest);
    if (!source.hasFileExtension(presetFormat::extensions) || !source.existsAsFile())
        return juce::Result::fail("native.preset.chooseFile");
    auto input = source.createInputStream();
    if (!input)
        return juce::Result::fail("native.preset.openFailed");
    if (input->getTotalLength() > presetFormat::maxBytes)
        return juce::Result::fail("native.preset.tooLarge");
    juce::MemoryBlock content;
    if (cancelled) {
        while (!input->isExhausted() && content.getSize() <= presetFormat::maxBytes) {
            if (cancelled->load(std::memory_order_relaxed)) return juce::Result::fail("preset.catalogUnavailable");
            const auto remaining = presetFormat::maxBytes + 1 - content.getSize();
            if (input->readIntoMemoryBlock(content, std::min<size_t>(64 * 1024, remaining)) == 0) break;
        }
        if (cancelled->load(std::memory_order_relaxed)) return juce::Result::fail("preset.catalogUnavailable");
    } else {
        input->readIntoMemoryBlock(content, presetFormat::maxBytes + 1);
    }
    if (content.getSize() == 0 || input->getStatus().failed())
        return juce::Result::fail("native.preset.emptyOrMissing");
    const auto* bytes = static_cast<const char*>(content.getData());
    return parsePreset({bytes, content.getSize()}, chain, explicitRouting, digest);
}
}
