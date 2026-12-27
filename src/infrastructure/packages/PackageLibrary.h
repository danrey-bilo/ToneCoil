#pragma once

#include "adapters/modules/InstalledEffect.h"
#include <atomic>
#include <memory>
#include <vector>

namespace tonecoil
{
namespace portable { class Program; }

struct FactoryPreset
{
    juce::String name, collection;
    const char* data;
    size_t size;
};

struct FactoryArtwork
{
    const char* data = nullptr;
    int size = 0;
    const char* mime = nullptr;
};

struct ModuleDefaults
{
    ChoiceValues choices;
    ControlValues controls;
};

struct PublishedAudio
{
    std::shared_ptr<const juce::MemoryBlock> bytes;
    juce::String revision;
    bool neural = false;
    std::shared_ptr<const portable::Program> program;
    juce::String version;
    std::shared_ptr<const InstalledEffect> presentation;
};

// Factory data lives in the executable. Only the user's own sounds need a writable directory.
class PackageLibrary
{
public:
    explicit PackageLibrary(juce::File libraryRoot = defaultRoot());

    // Decode and compile on the control worker, never in the audio callback.
    std::vector<InstalledEffect> list(const std::atomic<bool>* cancelled = nullptr) const;
    PublishedAudio resolvePublishedAudio(const juce::String& id, const std::atomic<bool>* cancelled = nullptr,
                                         const juce::String& revision = {}) const;
    bool needsCompilation(const juce::String& id, const juce::String& revision) const;
    static const std::vector<FactoryPreset>& factoryPresets();
    static FactoryArtwork artworkFor(const juce::String& path);
    static const ModuleDefaults* defaultsFor(const juce::String& id, const juce::String& revision);
    static bool isValidEffectId(const juce::String& id);
    static juce::File defaultRoot();
    juce::File presetDirectory() const { return root.getSiblingFile("Presets"); }

private:
    struct Catalog;
    std::shared_ptr<Catalog> catalog;
    juce::File root;
};
}
