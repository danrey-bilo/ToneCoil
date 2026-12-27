#include "PackageLibrary.h"
#include "ReleaseArchive.h"
#include "adapters/localization/Translation.h"
#include "ReleaseFormat.h"
#include "StudioCompatibility.h"
#include "core/audio/ChannelConverter.h"
#include "infrastructure/audio/PortableCompiler.h"
#include "infrastructure/storage/ApplicationProfile.h"
#include "infrastructure/storage/CancellableInput.h"
#include "usecases/session/Patch.h"
#include <juce_cryptography/juce_cryptography.h>
#include <algorithm>
#include <array>
#include <list>
#include <map>
#include <mutex>
#include <span>

#if JUCE_WINDOWS
 #include <windows.h>
#else
extern "C" const char tonecoilFactory[];
#endif

namespace tonecoil
{
namespace
{
struct ModuleEntry
{
    size_t offset, size;
    const char *id, *revision, *digest, *publicKey;
    size_t programOffset;
    const char *descriptionEn, *descriptionRu;
};

struct StudioUpgrade
{
    const char *id, *previousVersion, *previousRevision, *version, *revision;
};

struct PresetEntry
{
    size_t offset, size;
    const char *name, *collection, *digest;
};

struct ArtworkEntry
{
    size_t offset, size;
    const char *path, *mime, *digest;
};

#include "FactoryData.inc"

const char* factoryData()
{
   #if JUCE_WINDOWS
    // A DAW is the main executable. The resource belongs to the plug-in module.
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&factorySize), &module)) return nullptr;
    const auto resource = FindResourceW(module, L"TONECOIL_FACTORY", MAKEINTRESOURCEW(10));
    if (!resource || SizeofResource(module, resource) != factorySize) return nullptr;
    const auto loaded = LoadResource(module, resource);
    return loaded ? static_cast<const char*>(LockResource(loaded)) : nullptr;
   #else
    return tonecoilFactory;
   #endif
}

std::span<const char> resourceBytes(const auto& item)
{
    static const char* data = factoryData();
    if (!data || item.offset > factorySize || item.size > factorySize - item.offset) return {};
    return {data + item.offset, item.size};
}

std::span<const char> verifiedBytes(const auto& item)
{
    const auto bytes = resourceBytes(item);
    if (bytes.empty() || juce::SHA256(bytes.data(), bytes.size()).toHexString() != item.digest) return {};
    return bytes;
}

const ModuleEntry* findModule(const juce::String& id, const juce::String& revision)
{
    const auto* entry = std::ranges::find_if(modules, [&](const auto& module) { return id == module.id; });
    if (entry == std::end(modules) || (revision.isNotEmpty() && revision != entry->revision)) return nullptr;
    return entry;
}

InstalledEffect describe(const packages::ReleaseArchive& release)
{
    auto metadata = release.metadata;
    metadata.panel = metadata.panel.clone();
    const auto type = release.program ? InstalledEffect::Type::program :
                      release.neural ? InstalledEffect::Type::neural : InstalledEffect::Type::impulse;
    return {release.id, release.name, release.version, type, std::move(metadata), release.revision};
}
}

void restoreStudioRevision(const juce::String& id, juce::String& version, juce::String& revision)
{
    for (const auto& tested : studioUpgrades) {
        if (id == tested.id && version == tested.previousVersion && revision == tested.previousRevision) {
            version = tested.version;
            revision = tested.revision;
            return;
        }
    }
}

FactoryArtwork PackageLibrary::artworkFor(const juce::String& path)
{
    // The browser receives exact resource matches only. No path reaches the file system.
    static const auto byPath = [] {
        std::map<juce::String, size_t> entries;
        for (size_t i = 0; i < factoryArt.size(); ++i)
            entries.emplace(juce::String::fromUTF8(factoryArt[i].path), i);
        return entries;
    }();
    const auto found = byPath.find(path);
    if (found == byPath.end()) return {};
    // The binary resource is immutable. Reopening a face must not hash it on the UI thread again.
    struct Cached { std::once_flag once; FactoryArtwork view; };
    static std::array<Cached, factoryArt.size()> verified;
    auto& cached = verified[found->second];
    std::call_once(cached.once, [&] {
        const auto& entry = factoryArt[found->second];
        const auto view = verifiedBytes(entry);
        if (!view.empty()) cached.view = {view.data(), static_cast<int>(view.size()), entry.mime};
    });
    return cached.view;
}

// All instances in one DAW share immutable payloads until the last processor closes.
struct PackageLibrary::Catalog
{
    struct Slot
    {
        std::mutex guard;
        std::shared_ptr<const packages::ReleaseArchive> release;
        bool programVerified = false;
    };
    std::array<Slot, std::size(modules)> slots;

    // Share immutable code across nearby preset switches. Never retain instances,
    // settings or history. The last library owner releases the entire cache.
    struct Cached {
        size_t index;
        std::shared_ptr<const portable::Program> program;
    };
    std::mutex recentGuard;
    std::list<Cached> recent;
    size_t imageBytes = 0;

    std::shared_ptr<const portable::Program> lookup(size_t index, bool touch)
    {
        const std::lock_guard lock(recentGuard);
        const auto existing = std::ranges::find(recent, index, &Cached::index);
        if (existing == recent.end()) return {};
        if (touch) recent.splice(recent.begin(), recent, existing);
        return existing->program;
    }

    void remember(size_t index, const std::shared_ptr<const portable::Program>& program)
    {
        constexpr size_t byteLimit = 64 * 1024 * 1024;
        constexpr size_t entryLimit = 8;
        const auto size = program->imageBytes();
        if (!size || size > byteLimit) return;
        // Releasing native code can be expensive. Destroy evicted entries outside the lock.
        decltype(recent) evicted;
        const std::lock_guard lock(recentGuard);
        const auto existing = std::ranges::find(recent, index, &Cached::index);
        if (existing != recent.end()) {
            recent.splice(recent.begin(), recent, existing);
            return;
        }
        recent.push_front({index, program});
        imageBytes += size;
        while (imageBytes > byteLimit || recent.size() > entryLimit) {
            imageBytes -= recent.back().program->imageBytes();
            evicted.splice(evicted.end(), recent, std::prev(recent.end()));
        }
    }

    std::shared_ptr<const packages::ReleaseArchive> load(size_t i, const std::atomic<bool>* cancelled)
    {
        auto& slot = slots[i];
        const std::lock_guard lock(slot.guard);
        if (store::stopRequested(cancelled)) return {};
        if (slot.release) return slot.release;

        const auto& item = modules[i];
        const auto data = item.programOffset ? resourceBytes(item) : verifiedBytes(item);
        if (data.empty()) return {};
        auto release = std::make_shared<packages::ReleaseArchive>();
        if (!packages::readRelease(data, item.programOffset, item.publicKey, item.id, *release, cancelled)
            || release->revision != item.revision) return {};
        i18n::addSectionLanguages(release->metadata.panel);
        // The catalog can update copy without changing the saved sound's revision.
        if (*item.descriptionEn) release->metadata.descriptionEn = juce::String::fromUTF8(item.descriptionEn);
        if (*item.descriptionRu) release->metadata.descriptionRu = juce::String::fromUTF8(item.descriptionRu);
        slot.release = std::move(release);
        return slot.release;
    }

    std::span<const std::uint8_t> verifiedProgram(size_t i, const packages::ReleaseArchive& release)
    {
        if (release.embeddedProgram.empty()) {
            if (!release.audio) return {};
            return {static_cast<const std::uint8_t*>(release.audio->getData()), release.audio->getSize()};
        }
        auto& slot = slots[i];
        const std::lock_guard lock(slot.guard);
        const auto program = release.embeddedProgram;
        if (!slot.programVerified) {
            if (verifiedBytes(modules[i]).empty()
                || juce::SHA256(program.data(), program.size()).toHexString() != release.programDigest) return {};
            slot.programVerified = true;
        }
        return program;
    }
};

PackageLibrary::PackageLibrary(juce::File libraryRoot) : root(std::move(libraryRoot))
{
    static std::mutex guard;
    static std::weak_ptr<Catalog> shared;
    const std::lock_guard lock(guard);
    catalog = shared.lock();
    if (!catalog) {
        catalog = std::make_shared<Catalog>();
        shared = catalog;
    }
}

juce::File PackageLibrary::defaultRoot()
{
    using juce::File;
   #if JUCE_WINDOWS
    const auto data = File::getSpecialLocation(File::windowsLocalAppData);
   #elif JUCE_MAC
    const auto data = File::getSpecialLocation(File::userApplicationDataDirectory).getChildFile("Application Support");
   #else
    const auto path = juce::SystemStats::getEnvironmentVariable("XDG_DATA_HOME", {});
    const auto data = File::isAbsolutePath(path) ? File(path)
        : File::getSpecialLocation(File::userHomeDirectory).getChildFile(".local/share");
   #endif
    return data.getChildFile(applicationProfile()).getChildFile("Library");
}

bool PackageLibrary::isValidEffectId(const juce::String& id)
{
    const auto* text = id.toRawUTF8();
    return releaseFormat::isUuid(text) && !converter::isBuiltIn(text) && !patch::internal(id);
}

const std::vector<FactoryPreset>& PackageLibrary::factoryPresets()
{
    static const auto factory = [] {
        std::vector<FactoryPreset> items;
        for (const auto& entry : presets) {
            const auto data = verifiedBytes(entry);
            if (!data.empty())
                items.push_back({juce::String::fromUTF8(entry.name), juce::String::fromUTF8(entry.collection),
                                 data.data(), data.size()});
        }
        return items;
    }();
    return factory;
}

const ModuleDefaults* PackageLibrary::defaultsFor(const juce::String& id, const juce::String& revision)
{
    const auto* entry = findModule(id, revision);
    if (!entry) return nullptr;
    // Both tables are emitted in the same pass over the catalog. Keep maps off the audio thread.
    static const ModuleDefaults settings[] = {
        #include "FactoryDefaults.inc"
    };
    static_assert(std::size(settings) == std::size(modules));
    return &settings[entry - modules];
}

std::vector<InstalledEffect> PackageLibrary::list(const std::atomic<bool>* cancelled) const
{
    std::vector<InstalledEffect> result;
    result.reserve(std::size(modules));
    for (size_t i = 0; i < std::size(modules); ++i) {
        if (store::stopRequested(cancelled)) return {};
        if (auto release = catalog->load(i, cancelled))
            result.push_back(describe(*release));
    }
    return result;
}

bool PackageLibrary::needsCompilation(const juce::String& id, const juce::String& revision) const
{
    const auto* item = findModule(id, revision);
    return item && item->programOffset && !catalog->lookup(static_cast<size_t>(item - modules), false);
}

PublishedAudio PackageLibrary::resolvePublishedAudio(const juce::String& id, const std::atomic<bool>* cancelled,
                                                     const juce::String& revision) const
{
    const auto* item = findModule(id, revision);
    if (!item) return {};
    const auto index = static_cast<size_t>(item - modules);
    auto release = catalog->load(index, cancelled);
    if (!release) return {};

    PublishedAudio result;
    result.revision = release->revision;
    result.version = release->version;
    result.neural = release->neural;
    if (release->program) {
        try {
            result.program = catalog->lookup(index, true);
            if (!result.program) {
                const auto bytes = catalog->verifiedProgram(index, *release);
                if (bytes.empty() || store::stopRequested(cancelled)) return {};
                result.program = portable::compile(bytes, id.toStdString(), release->revision.toStdString());
                catalog->remember(index, result.program);
            }
        } catch (const std::exception&) {
            // The graph builder reports a missing processor and preserves the previous graph.
            return {};
        }
    } else {
        result.bytes = release->audio;
    }
    if (store::stopRequested(cancelled)) return {};
    if (revision.isNotEmpty()) result.presentation = std::make_shared<const InstalledEffect>(describe(*release));
    return result;
}
}
