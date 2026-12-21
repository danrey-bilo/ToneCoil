#pragma once

#include "infrastructure/audio/AudioEngine.h"
#include "adapters/modules/InstalledEffect.h"
#include <atomic>

namespace tonecoil::localAudio
{
juce::Result validate(const juce::MemoryBlock&, bool neural, juce::String* namFormat = nullptr);
LocalRenderFactory factory(juce::MemoryBlock, bool neural);
LocalRenderFactory factory(std::shared_ptr<const juce::MemoryBlock>, bool neural,
                           ChannelProcessing placement = ChannelProcessing::full);
class Store
{
public:
    struct ImportReport {
        int total = 0;
        juce::StringArray importedIds, errors;
    };
    explicit Store(juce::File directory) : root(std::move(directory)) {}
    juce::Result import(const juce::File& source, const std::atomic<bool>* cancelled = nullptr,
                        juce::String* importedId = nullptr);
    ImportReport importSelection(const juce::Array<juce::File>&, const std::atomic<bool>* cancelled = nullptr);
    std::vector<InstalledEffect> list(const std::atomic<bool>* cancelled = nullptr) const;
    // A graph can share the verified bytes across slots with different signal paths.
    std::shared_ptr<const juce::MemoryBlock> resolveBytes(const juce::String& id, const std::atomic<bool>* cancelled = nullptr) const;
    LocalRenderFactory resolve(const juce::String& id, const std::atomic<bool>* cancelled = nullptr) const;
private:
    juce::File root;
};
}
