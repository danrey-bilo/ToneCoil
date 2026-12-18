#include "PackageLibrary.h"
#include "ReleaseArchive.h"
#include "ReleaseFormat.h"
#include "core/audio/ChannelConverter.h"
#include "infrastructure/audio/PortableCompiler.h"
#include "infrastructure/storage/CancellableInput.h"
#include "usecases/session/Patch.h"
#include <juce_cryptography/juce_cryptography.h>
#include <algorithm>
#include <array>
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
    const char *id, *revision, *digest, *publicKey, *descriptionEn, *descriptionRu;
};

struct PresetEntry
{
    size_t offset, size;
    const char *name, *collection, *digest;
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

std::span<const char> verifiedBytes(const auto& item)
{
    static const char* data = factoryData();
    if (!data || item.offset > factorySize || item.size > factorySize - item.offset) return {};
    const auto* start = data + item.offset;
    if (juce::SHA256(start, item.size).toHexString() != item.digest) return {};
    return {start, item.size};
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

// All instances in one DAW share immutable payloads until the last processor closes.
struct PackageLibrary::Catalog
{
    struct Slot
    {
        std::mutex guard;
        std::shared_ptr<const packages::ReleaseArchive> release;
    };
    std::array<Slot, std::size(modules)> slots;

    std::shared_ptr<const packages::ReleaseArchive> load(size_t i, const std::atomic<bool>* cancelled)
    {
        auto& slot = slots[i];
        const std::lock_guard lock(slot.guard);
        if (store::stopRequested(cancelled)) return {};
        if (slot.release) return slot.release;

        const auto& item = modules[i];
        const auto data = verifiedBytes(item);
        if (data.empty()) return {};
        auto release = std::make_shared<packages::ReleaseArchive>();
        const juce::MemoryBlock archive(data.data(), data.size());
        if (!packages::readRelease(archive, item.publicKey, item.id, *release, cancelled)
            || release->revision != item.revision) return {};
        // The catalog can update copy without changing the saved sound's revision.
        if (*item.descriptionEn) release->metadata.descriptionEn = juce::String::fromUTF8(item.descriptionEn);
        if (*item.descriptionRu) release->metadata.descriptionRu = juce::String::fromUTF8(item.descriptionRu);
        slot.release = std::move(release);
        return slot.release;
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
    return data.getChildFile("ToneCoil Offline").getChildFile("Library");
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

PublishedAudio PackageLibrary::resolvePublishedAudio(const juce::String& id, const std::atomic<bool>* cancelled,
                                                     const juce::String& revision) const
{
    const auto* item = findModule(id, revision);
    if (!item) return {};
    auto release = catalog->load(static_cast<size_t>(item - modules), cancelled);
    if (!release) return {};

    PublishedAudio result;
    result.revision = release->revision;
    result.version = release->version;
    result.neural = release->neural;
    if (release->program) {
        try {
            const auto* data = static_cast<const uint8_t*>(release->audio->getData());
            result.program = portable::compile({data, release->audio->getSize()}, id.toStdString(),
                                               release->revision.toStdString());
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
