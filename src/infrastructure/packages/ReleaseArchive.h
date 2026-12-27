#pragma once
#include "adapters/modules/InstalledEffect.h"
#include <array>
#include <atomic>
#include <span>

namespace tonecoil::packages
{
struct ReleaseArchive
{
    juce::String id, name, version, entry, revision;
    std::array<int, 3> versionNumbers{};
    bool neural = false, program = false;
    ModuleMetadata metadata;
    std::shared_ptr<const juce::MemoryBlock> audio;
    // A non-owning view is valid only for the immutable embedded factory resource.
    std::span<const uint8_t> embeddedProgram;
    juce::String programDigest;
};

juce::var parsePackageJson(const juce::MemoryBlock&);
bool readRelease(std::span<const char> archive, size_t programOffset, const juce::String& publicKey, const juce::String& effectId,
                 ReleaseArchive& release, const std::atomic<bool>* cancelled = nullptr);
}
