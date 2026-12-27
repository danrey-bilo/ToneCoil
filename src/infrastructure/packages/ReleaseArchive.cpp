#include "ReleaseArchive.h"
#include "infrastructure/storage/CancellableInput.h"
#include "ReleaseFormat.h"
#include "PublisherSignature.h"
#include "PackageLibrary.h"
#include "core/audio/ParameterLimits.h"
#include <juce_cryptography/juce_cryptography.h>
#include <algorithm>
#include <cstring>
#include <limits>
#include <map>
#include <set>

namespace tonecoil::packages
{
using juce::String;
using releaseFormat::isDigest;
using releaseFormat::parseVersion;

juce::var parsePackageJson(const juce::MemoryBlock& data)
{
    if (data.getSize() == 0 || data.getSize() > static_cast<size_t>(std::numeric_limits<int>::max())) return {};
    const auto* bytes = static_cast<const char*>(data.getData());
    const auto size = static_cast<int>(data.getSize());
    if (std::memchr(bytes, 0, data.getSize()) || !juce::CharPointer_UTF8::isValidString(bytes, size)) return {};
    return juce::JSON::parse(String::fromUTF8(bytes, size));
}

namespace
{
constexpr juce::int64 maximumReleaseBytes = 256 * 1024 * 1024;
constexpr juce::int64 maximumIconBytes = 64 * 1024;
constexpr juce::int64 maximumPanelBytes = 64 * 1024;
constexpr juce::int64 maximumPhotoBytes = 1024 * 1024;
constexpr juce::int64 maximumEquipmentBytes = 2 * 1024 * 1024;
constexpr int equipmentScale = 1000;

struct PresentationFiles { String icon, panel, photo, equipment, equipmentSprites, cabinetArt, cabinetSprites; };

bool readText(const juce::var& value, String& text, size_t maxBytes, bool multiline = false)
{
    if (!value.isString()) return false;
    const auto raw = value.toString();
    if (raw.getNumBytesAsUTF8() > maxBytes) return false;
    for (auto next = raw.getCharPointer(); !next.isEmpty();) {
        const auto ch = next.getAndAdvance();
        if ((ch < 32 || ch == 127) && !(multiline && (ch == '\n' || ch == '\r' || ch == '\t')))
            return false;
    }
    text = raw.trim();
    return text.isNotEmpty();
}

bool isPanelKey(const String& key)
{
    return limits::validKey(key.toRawUTF8());
}

bool isPanelLabel(const juce::var& value)
{
    const auto* label = value.getDynamicObject();
    if (!label || label->getProperties().isEmpty()) return false;
    for (const auto& language : label->getProperties()) {
        String text;
        if ((language.name != juce::Identifier("ru") && language.name != juce::Identifier("en"))
            || !readText(language.value, text, 160)) return false;
    }
    return true;
}

bool boundedIntegers(const juce::var& value, int count, int minimum, int maximum)
{
    const auto* items = value.getArray();
    return items && items->size() == count && std::ranges::all_of(*items, [&](const juce::var& item) {
        return item.isInt() && (int)item >= minimum && (int)item <= maximum;
    });
}

bool isEquipmentRect(const juce::var& area)
{
    return boundedIntegers(area, 4, 0, equipmentScale) && (int)area[2] > 0 && (int)area[3] > 0
        && (int)area[0] + (int)area[2] <= equipmentScale && (int)area[1] + (int)area[3] <= equipmentScale;
}

bool isEquipmentPart(const juce::var& value, const std::set<String>& keys)
{
    const auto* equipment = value.getDynamicObject();
    if (!equipment || !value["kind"].isString()) return false;
    const auto kind = value["kind"].toString();
    const bool hasSprites = equipment->hasProperty("sprites");
    if (hasSprites) {
        const auto* sprites = value["sprites"].getDynamicObject();
        if (!sprites || sprites->getProperties().isEmpty() || sprites->getProperties().size() > 128) return false;
        for (const auto& frame : sprites->getProperties())
            if (!isPanelKey(frame.name.toString()) || !isEquipmentRect(frame.value)) return false;
    }
    if (kind == "amp") {
        // The front and rear occupy equal halves of one signed image. Hotspots stay on their own side.
        const bool hasFlip = equipment->hasProperty("flip");
        if (hasFlip) {
            const auto flip = value["flip"];
            const auto* buttons = flip.getDynamicObject();
            const auto back = flip["back"];
            const auto front = flip["front"];
            if (!buttons || buttons->getProperties().size() != 2 || !isEquipmentRect(back) || !isEquipmentRect(front)
                || (int)back[1] + (int)back[3] > equipmentScale / 2 || (int)front[1] < equipmentScale / 2)
                return false;
        }
        const bool hasIndicators = equipment->hasProperty("indicators");
        if (hasIndicators) {
            const auto* points = value["indicators"].getArray();
            if (!hasSprites || !points || points->size() != 3 || !std::ranges::all_of(*points, [](const juce::var& p) {
                return boundedIntegers(p, 2, 0, equipmentScale);
            })) return false;
        }
        const auto* anchors = value["anchors"].getDynamicObject();
        if (equipment->getProperties().size() != 3 + hasSprites + hasIndicators + hasFlip || !anchors || anchors->getProperties().isEmpty()
            || !boundedIntegers(value["power"], 2, 0, equipmentScale)) return false;
        for (const auto& anchor : anchors->getProperties())
            if (!keys.contains(anchor.name.toString()) || !boundedIntegers(anchor.value, 2, 0, equipmentScale))
                return false;
        return true;
    }
    const auto validKey = [&](const juce::var& item) { return item.isString() && keys.contains(item.toString()); };
    const auto* mics = value["micKeys"].getArray();
    const auto* profiles = value["profileMics"].getArray();
    const bool hasLevels = equipment->hasProperty("profileMicDb10");
    if (hasLevels) {
        const auto* levels = value["profileMicDb10"].getArray();
        if (!profiles || !levels || levels->size() != profiles->size()
            || !std::ranges::all_of(*levels, [](const juce::var& row) {
                return boundedIntegers(row, 2, -2010, 60);
            })) return false;
    }
    const bool hasCircles = equipment->hasProperty("speakerCircles");
    const auto* circles = value["speakerCircles"].getArray();
    return kind == "cabinet" && equipment->getProperties().size() == 5 + hasSprites + hasCircles + hasLevels
        && isEquipmentRect(value["area"])
        && (!hasCircles || (circles && circles->size() == 2 && std::ranges::all_of(*circles, isEquipmentRect)))
        && validKey(value["profileKey"]) && mics && mics->size() == 2
        && validKey((*mics)[0]) && validKey((*mics)[1])
        && (*mics)[0] != (*mics)[1] && (*mics)[0] != value["profileKey"] && (*mics)[1] != value["profileKey"]
        && profiles && !profiles->isEmpty() && profiles->size() <= static_cast<int>(limits::choiceItems)
        && std::ranges::all_of(*profiles, [](const juce::var& item) {
            return boundedIntegers(item, 2, 1, static_cast<int>(limits::choiceItems) - 1);
        });
}

bool isEquipmentPanel(const juce::var& value, const std::set<String>& keys)
{
    if (value["kind"] != juce::var("combo")) return isEquipmentPart(value, keys);
    const auto& amp = value["amp"];
    const auto& cabinet = value["cabinet"];
    const auto& crop = value["cabinetCropTop"];
    return value.getDynamicObject()->getProperties().size() == 4
        && amp["kind"] == juce::var("amp") && isEquipmentPart(amp, keys)
        && cabinet["kind"] == juce::var("cabinet") && isEquipmentPart(cabinet, keys)
        && crop.isInt() && (int)crop >= 0 && (int)crop <= (int)cabinet["area"][1];
}

bool readPanel(const juce::MemoryBlock& data, juce::var& panel)
{
    const auto value = parsePackageJson(data);
    const auto* object = value.getDynamicObject();
    if (!object || !value["schema"].isInt() || (int)value["schema"] != 1) return false;
    const bool hasAccent = object->hasProperty("accent");
    const bool hasDefaults = object->hasProperty("newSlotChoices");
    const bool hasLabels = object->hasProperty("labels");
    const bool hasChoiceLabels = object->hasProperty("choiceLabels");
    const bool hasEquipment = object->hasProperty("equipment");
    const bool hasTile = object->hasProperty("tile");
    if (object->getProperties().size() != 2 + hasAccent + hasDefaults + hasLabels + hasChoiceLabels + hasEquipment + hasTile)
        return false;
    if (hasTile) {
        const auto tile = value["tile"];
        const auto* dimensions = tile.getDynamicObject();
        if (!dimensions || dimensions->getProperties().size() != 2) return false;
        for (auto key : {"width", "height"})
            if (!tile[key].isInt() || (int)tile[key] < 48 || (int)tile[key] > 384) return false;
    }
    if (hasAccent) {
        const auto color = value["accent"].toString();
        if (!value["accent"].isString() || color.length() != 7 || !color.startsWithChar('#')
            || !color.substring(1).containsOnly("0123456789abcdefABCDEF")) return false;
    }
    if (hasDefaults) {
        const auto* defaults = value["newSlotChoices"].getDynamicObject();
        if (!defaults || defaults->getProperties().size() > static_cast<int>(limits::choices)) return false;
        for (const auto& choice : defaults->getProperties())
            if (!isPanelKey(choice.name.toString()) || !choice.value.isInt() || (int)choice.value < 0
                || (int)choice.value >= static_cast<int>(limits::choiceItems)) return false;
    }
    if (hasLabels) {
        const auto* labels = value["labels"].getDynamicObject();
        if (!labels || labels->getProperties().size() > static_cast<int>(limits::choices + limits::controls)) return false;
        for (const auto& item : labels->getProperties())
            if (!isPanelKey(item.name.toString()) || !isPanelLabel(item.value)) return false;
    }
    if (hasChoiceLabels) {
        const auto* labels = value["choiceLabels"].getDynamicObject();
        if (!labels || labels->getProperties().size() > static_cast<int>(limits::choices + limits::controls)) return false;
        for (const auto& entry : labels->getProperties()) {
            const auto* items = entry.value.getArray();
            if (!isPanelKey(entry.name.toString()) || !items || items->isEmpty()
                || items->size() > static_cast<int>(limits::choiceItems)
                || !std::ranges::all_of(*items, isPanelLabel)) return false;
        }
    }
    const auto* sections = value["sections"].getArray();
    if (!sections || sections->size() > 32) return false;
    std::set<String> keys;
    for (const auto& section : *sections) {
        const auto* group = section.getDynamicObject();
        const auto* controls = section["controls"].getArray();
        if (!group) return false;
        const bool hasLayout = group->hasProperty("layout");
        if (group->getProperties().size() != 2 + hasLayout || !isPanelLabel(section["title"])
            || !controls || controls->isEmpty()) return false;
        if (hasLayout && (!section["layout"].isString()
            || (section["layout"] != juce::var("faders") && section["layout"] != juce::var("controls")))) return false;
        for (const auto& control : *controls) {
            const auto key = control.toString();
            if (!control.isString() || !isPanelKey(key) || keys.size() >= limits::choices + limits::controls
                || !keys.insert(key).second) return false;
        }
    }
    if (hasEquipment && !isEquipmentPanel(value["equipment"], keys)) return false;
    panel = value;
    return true;
}

bool readAssetPath(const juce::var& value, const char* field, const char* extension, String& path)
{
    if (!value.hasProperty(field)) return true;
    if (!value[field].isString()) return false;
    path = value[field].toString();
    if (!path.startsWith("payload/") || !path.endsWith(extension) || path.length() > 190) return false;
    const auto parts = juce::StringArray::fromTokens(path, "/", "");
    for (const auto& part : parts) {
        if (part.isEmpty() || part.length() > 80 || part.endsWithChar('.') ||
            !part.substring(0, 1).containsOnly("abcdefghijklmnopqrstuvwxyz0123456789") ||
            !part.containsOnly("abcdefghijklmnopqrstuvwxyz0123456789._-")) return false;
    }
    return true;
}

bool readReleaseMetadata(const juce::var& json, ReleaseArchive& release, PresentationFiles& files)
{
    if (!json.getDynamicObject()->hasProperty("metadata")) return true;
    const auto value = json["metadata"];
    const auto* metadata = value.getDynamicObject();
    if (!metadata || !readText(value["name"], release.name, 640) || release.name.length() > 160)
        return false;
    const bool hasCollection = metadata->hasProperty("collection");
    if (metadata->getProperties().size() != 3 + hasCollection + metadata->hasProperty("icon")
        + metadata->hasProperty("panel") + metadata->hasProperty("photo") + metadata->hasProperty("equipment")
        + metadata->hasProperty("equipmentSprites") + metadata->hasProperty("cabinetArt")
        + metadata->hasProperty("cabinetSprites")) return false;

    const auto category = value["category"].toString();
    if (release.program && !release.neural) {
        static const std::map<String,String> families{
            {"effect","Effect"},{"amp","Amp"},{"cabinet","Cab"},{"overdrive","Overdrive"},{"distortion","Distortion"},
            {"fuzz","Fuzz"},{"delay","Delay"},{"reverb","Reverb"},{"room","Room"},{"chorus","Chorus"},
            {"phaser","Phaser"},{"modulation","Modulation"},{"eq","EQ"},{"filter","Filter"},{"dynamics","Dynamics"},
            {"gate","Gate"},{"pitch","Pitch"},{"routing","Routing"}};
        const auto it = families.find(category);
        // Category is presentation metadata. The manifest kind selects the renderer.
        if (!value["category"].isString() || !limits::validKey(category.toRawUTF8())) return false;
        release.metadata.family = it == families.end() ? category : it->second;
    }
    else if (release.neural && category == "neural") release.metadata.family = "Neural";
    else if (!release.neural && category == "cabinet") release.metadata.family = "Cab";
    else if (!release.neural && category == "impulse") release.metadata.family = "Impulse";
    else if (!release.neural && category == "reverb") release.metadata.family = "Reverb";
    else if (!release.neural && category == "room") release.metadata.family = "Room";
    else return false;

    const auto description = value["description"];
    const auto* translations = description.getDynamicObject();
    if (!translations || translations->getProperties().size() == 0) return false;
    for (const auto& translation : translations->getProperties()) {
        const auto language = translation.name.toString();
        auto* text = language == "en" ? &release.metadata.descriptionEn :
                     language == "ru" ? &release.metadata.descriptionRu : nullptr;
        if (!text || !readText(translation.value, *text, 1600, true)) return false;
    }
    if (hasCollection
        && (!readText(value["collection"], release.metadata.collection, 640) || release.metadata.collection.length() > 160))
        return false;
    if (!readAssetPath(value, "icon", ".png", files.icon)
        || !readAssetPath(value, "photo", ".png", files.photo)
        || !readAssetPath(value, "panel", ".json", files.panel)
        || !readAssetPath(value, "equipment", ".webp", files.equipment)
        || !readAssetPath(value, "equipmentSprites", ".webp", files.equipmentSprites)
        || !readAssetPath(value, "cabinetArt", ".webp", files.cabinetArt)
        || !readAssetPath(value, "cabinetSprites", ".webp", files.cabinetSprites)) return false;
    std::set<String> paths;
    for (const auto& path : { files.icon, files.photo, files.panel, files.equipment, files.equipmentSprites,
                              files.cabinetArt, files.cabinetSprites })
        if (path.isNotEmpty() && !paths.insert(path).second) return false;
    return (files.equipment.isEmpty() || files.panel.isNotEmpty())
        && (files.equipmentSprites.isEmpty() || files.equipment.isNotEmpty())
        && (files.cabinetArt.isEmpty() || files.equipment.isNotEmpty())
        && (files.cabinetSprites.isEmpty() || files.cabinetArt.isNotEmpty());
}

bool isEquipmentImage(const juce::MemoryBlock& data)
{
    const auto* bytes = static_cast<const juce::uint8*>(data.getData());
    const auto size = data.getSize();
    if (size < 20 || std::memcmp(bytes, "RIFF", 4) != 0 || std::memcmp(bytes + 8, "WEBP", 4) != 0
        || juce::ByteOrder::littleEndianInt(bytes + 4) != size - 8) return false;

    const auto read24 = [](const juce::uint8* p) { return unsigned(p[0]) | unsigned(p[1]) << 8 | unsigned(p[2]) << 16; };
    const auto dimensions = [](unsigned w, unsigned h) { return w > 0 && h > 0 && w <= 1600 && h <= 1600; };
    unsigned canvasWidth = 0, canvasHeight = 0;
    bool image = false;
    for (size_t offset = 12; offset < size;) {
        if (size - offset < 8) return false;
        const auto* chunk = bytes + offset;
        const auto length = juce::ByteOrder::littleEndianInt(chunk + 4);
        const auto* payload = chunk + 8;
        if (length > size - offset - 8 || (length & 1u) > size - offset - 8 - length) return false;
        if (std::memcmp(chunk, "VP8X", 4) == 0) {
            if (offset != 12 || length != 10 || (payload[0] & 0x02) != 0) return false;
            canvasWidth = 1 + read24(payload + 4);
            canvasHeight = 1 + read24(payload + 7);
            if (!dimensions(canvasWidth, canvasHeight)) return false;
        } else {
            unsigned w = 0, h = 0;
            if (std::memcmp(chunk, "VP8 ", 4) == 0) {
                if (length < 10 || (payload[0] & 1) != 0 || std::memcmp(payload + 3, "\x9d\x01\x2a", 3) != 0) return false;
                w = juce::ByteOrder::littleEndianShort(payload + 6) & 0x3fff;
                h = juce::ByteOrder::littleEndianShort(payload + 8) & 0x3fff;
            } else if (std::memcmp(chunk, "VP8L", 4) == 0) {
                if (length < 5 || payload[0] != 0x2f) return false;
                const auto shape = juce::ByteOrder::littleEndianInt(payload + 1);
                w = 1 + (shape & 0x3fff);
                h = 1 + (shape >> 14 & 0x3fff);
            } else {
                if (std::memcmp(chunk, "ANIM", 4) == 0 || std::memcmp(chunk, "ANMF", 4) == 0) return false;
                offset += 8 + length + (length & 1u);
                continue;
            }
            if (image || !dimensions(w, h) || (canvasWidth && (w != canvasWidth || h != canvasHeight))) return false;
            image = true;
        }
        offset += 8 + length + (length & 1u);
    }
    return image;
}

// Only embedded thumbnails reach this path. The packing step checks the complete
// PNG stream. The manifest digest, member digest and dimensions bind the bytes
// to that exact resource. Leave bitmap creation to the browser on first use.
bool validThumbnail(const juce::MemoryBlock& data, juce::uint32 maxDimension)
{
    const auto* bytes = static_cast<const char*>(data.getData());
    if (data.getSize() < 33 || std::memcmp(bytes, "\x89PNG\r\n\x1a\n\0\0\0\rIHDR", 16) != 0)
        return false;
    const auto width = juce::ByteOrder::bigEndianInt(bytes + 16);
    const auto height = juce::ByteOrder::bigEndianInt(bytes + 20);
    return width >= 1 && width <= maxDimension && height >= 1 && height <= maxDimension;
}
}

bool readRelease(std::span<const char> archive, size_t programOffset, const String& publicKey, const String& effectId, ReleaseArchive& release,
                 const std::atomic<bool>* cancelled)
{
    release = {};
    if (store::stopRequested(cancelled)) return false;
    juce::MemoryInputStream input(archive.data(), archive.size(), false);
    const auto size = input.getTotalLength();
    std::array<char, 22> end{};
    if (size < 22 || size > maximumReleaseBytes || !input.setPosition(size - 22)
        || input.read(end.data(), static_cast<int>(end.size())) != static_cast<int>(end.size())) return false;
    const int entries = juce::ByteOrder::littleEndianShort(end.data() + 10);
    const auto directorySize = juce::ByteOrder::littleEndianInt(end.data() + 12);
    const auto directoryOffset = juce::ByteOrder::littleEndianInt(end.data() + 16);
    if (std::memcmp(end.data(), "PK\x05\x06", 4) != 0
        || juce::ByteOrder::littleEndianInt(end.data() + 4) != 0
        || juce::ByteOrder::littleEndianShort(end.data() + 20) != 0
        || entries < 3 || entries > 130 || entries != juce::ByteOrder::littleEndianShort(end.data() + 8)
        || directorySize > 256 * 1024 || static_cast<juce::int64>(directoryOffset) + directorySize != size - 22)
        return false;
    if (!input.setPosition(0)) return false;
    juce::ZipFile zip(input);
    if (zip.getNumEntries() != entries) return false;
    std::map<String, int> names;
    for (int i = 0; i < entries; ++i) {
        const auto* member = zip.getEntry(i);
        if (member == nullptr || member->isSymbolicLink || !names.emplace(member->filename, i).second) return false;
    }
    const auto read = [&](const String& name, juce::MemoryBlock& data, juce::int64 cap) {
        const auto at = names.find(name);
        if (at == names.end() || store::stopRequested(cancelled)) return false;
        const auto length = zip.getEntry(at->second)->uncompressedSize;
        if (length < 1 || length > cap) return false;
        std::unique_ptr<juce::InputStream> stream(zip.createStreamForEntry(at->second));
        if (!stream) return false;
        store::CancellableInput readable(*stream, cancelled);
        return readable.readIntoMemoryBlock(data, length + 1) == static_cast<size_t>(length) && !store::stopRequested(cancelled);
    };
    juce::MemoryBlock manifest;
    if (!read("manifest.json", manifest, 65536)) return false;
    if (publicKey.isNotEmpty()) {
        juce::MemoryBlock signature;
        if (!read("manifest.sig", signature, 64) || !publisher::verifies(publicKey, manifest, signature)) return false;
    } else if (names.contains("manifest.sig")) {
        return false;
    }
    const auto json = parsePackageJson(manifest);
    release.id = json["effectId"].toString();
    const auto kind = json["kind"].toString();
    release.program = kind == "portable-dsp" || kind == "portable-neural";
    release.neural = kind == "neural-model" || kind == "portable-neural";
    release.version = json["version"].toString();
    release.entry = json["entry"].toString();
    release.revision = juce::SHA256(manifest).toHexString();
    const auto* files = json["files"].getArray();
    if (!json.isObject() || !json["schema"].isInt() || static_cast<int>(json["schema"]) != 1 || json["publisher"].toString() != "ToneCoil"
        || !PackageLibrary::isValidEffectId(release.id) || (effectId.isNotEmpty() && release.id != effectId)
        || !parseVersion(release.version, release.versionNumbers)
        || !files || files->size() != entries - (publicKey.isEmpty() ? 1 : 2)) return false;
    if ((!release.program && !release.neural && kind != "impulse-response") || json["target"].toString() != "portable") return false;
    if (release.program && (release.entry != "payload/module.wasm" || !json["metadata"].isObject())) return false;
    PresentationFiles presentation;
    if (!readReleaseMetadata(json, release, presentation)) return false;

    std::set<String> verified;
    for (const auto& member : *files) {
        const auto name = member["path"].toString();
        const auto length = static_cast<juce::int64>(member["bytes"]);
        const auto digest = member["sha256"].toString();
        if (!name.startsWith("payload/") || name.length() > 190 || !verified.insert(name).second || !isDigest(digest)
            || (!member["bytes"].isInt() && !member["bytes"].isInt64())) return false;
        const bool isIcon = name == presentation.icon, isPhoto = name == presentation.photo, isPanel = name == presentation.panel;
        std::shared_ptr<const juce::MemoryBlock>* artwork = nullptr;
        if (name == presentation.equipment) artwork = &release.metadata.equipment;
        else if (name == presentation.equipmentSprites) artwork = &release.metadata.equipmentSprites;
        else if (name == presentation.cabinetArt) artwork = &release.metadata.cabinetArt;
        else if (name == presentation.cabinetSprites) artwork = &release.metadata.cabinetSprites;
        const bool isPresentation = isIcon || isPhoto || isPanel || artwork;
        if (isPresentation && name == release.entry) return false;
        if (!isPresentation && (release.program ? name != release.entry : !name.endsWith(release.neural ? ".nam" : ".wav"))) return false;
        const auto limit = isIcon ? maximumIconBytes : isPhoto ? maximumPhotoBytes : isPanel ? maximumPanelBytes
                         : artwork ? maximumEquipmentBytes : (release.program ? 64 : 16) * 1024 * 1024;
        if (release.program && programOffset && name == release.entry) {
            // Validate the signed declaration during discovery. The library verifies the
            // archive and this exact byte range before allowing it to be compiled.
            const auto found = names.find(name);
            if (found == names.end() || length < 1 || length > limit
                || zip.getEntry(found->second)->uncompressedSize != length
                || programOffset > archive.size() || size_t(length) > archive.size() - programOffset)
                return false;
            release.embeddedProgram = {reinterpret_cast<const uint8_t*>(archive.data() + programOffset), size_t(length)};
            release.programDigest = digest;
            continue;
        }
        juce::MemoryBlock data;
        if (!read(name, data, limit)
            || static_cast<juce::int64>(data.getSize()) != length || juce::SHA256(data).toHexString() != digest)
            return false;
        if (isIcon || isPhoto || artwork) {
            if (isIcon || isPhoto) {
                if (!validThumbnail(data, isIcon ? 256 : 1600)) return false;
                artwork = isIcon ? &release.metadata.icon : &release.metadata.photo;
            } else if (!isEquipmentImage(data)) return false;
            *artwork = std::make_shared<const juce::MemoryBlock>(std::move(data));
        } else if (isPanel) {
            if (!readPanel(data, release.metadata.panel)) return false;
            if (const auto* defaults = release.metadata.panel["newSlotChoices"].getDynamicObject();
                !release.program && defaults && !defaults->getProperties().isEmpty()) return false;
        } else if (name == release.entry) {
            release.audio = std::make_shared<juce::MemoryBlock>(std::move(data));
        }
    }
    const auto& equipment = release.metadata.panel["equipment"];
    const bool combo = equipment["kind"] == juce::var("combo");
    const auto& front = combo ? equipment["amp"] : equipment;
    return !store::stopRequested(cancelled) && (release.audio || !release.embeddedProgram.empty())
        && (presentation.icon.isEmpty() || release.metadata.icon != nullptr)
        && (presentation.photo.isEmpty() || release.metadata.photo != nullptr)
        && (presentation.panel.isEmpty() || release.metadata.panel.isObject())
        && (presentation.equipment.isNotEmpty() == (release.metadata.equipment != nullptr))
        && (release.metadata.panel.hasProperty("equipment") == (release.metadata.equipment != nullptr))
        && (presentation.equipmentSprites.isNotEmpty() == (release.metadata.equipmentSprites != nullptr))
        && (front.hasProperty("sprites") == (release.metadata.equipmentSprites != nullptr))
        && (presentation.cabinetArt.isNotEmpty() == (release.metadata.cabinetArt != nullptr))
        && (combo == (release.metadata.cabinetArt != nullptr))
        && (presentation.cabinetSprites.isNotEmpty() == (release.metadata.cabinetSprites != nullptr))
        && (equipment["cabinet"].hasProperty("sprites") == (release.metadata.cabinetSprites != nullptr));
}
}
