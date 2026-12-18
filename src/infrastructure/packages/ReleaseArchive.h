#pragma once
#include "adapters/modules/InstalledEffect.h"
#include <array>
#include <atomic>

namespace tonecoil::packages
{
struct ReleaseArchive
{
    juce::String id, name, version, entry, revision;
    std::array<int, 3> versionNumbers{};
    bool neural = false, program = false;
    ModuleMetadata metadata;
    std::shared_ptr<const juce::MemoryBlock> audio;
};

juce::var parsePackageJson(const juce::MemoryBlock&);
bool readRelease(const juce::MemoryBlock& archive, const juce::String& publicKey, const juce::String& effectId,
                 ReleaseArchive& release, const std::atomic<bool>* cancelled = nullptr);
}
