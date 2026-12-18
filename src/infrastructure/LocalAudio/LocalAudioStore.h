#pragma once

#include "infrastructure/audio/AudioEngine.h"
#include "adapters/modules/InstalledEffect.h"
#include <atomic>

namespace tonecoil::localAudio
{
juce::Result validate(const juce::MemoryBlock&, bool neural);
LocalRenderFactory factory(juce::MemoryBlock, bool neural);
LocalRenderFactory factory(std::shared_ptr<const juce::MemoryBlock>, bool neural);
class Store
{
public:
    struct ImportReport { int total = 0, imported = 0; juce::StringArray errors; };
    explicit Store(juce::File directory) : root(std::move(directory)) {}
    juce::Result import(const juce::File& source, const std::atomic<bool>* cancelled = nullptr);
    ImportReport importSelection(const juce::Array<juce::File>&, const std::atomic<bool>* cancelled = nullptr);
    std::vector<InstalledEffect> list(const std::atomic<bool>* cancelled = nullptr) const;
    // Returns a factory holding an immutable, hash-verified snapshot for this graph.
    LocalRenderFactory resolve(const juce::String& id, const std::atomic<bool>* cancelled = nullptr) const;
private:
    juce::File root;
};
}
