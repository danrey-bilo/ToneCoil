#pragma once

#include "adapters/localization/Translation.h"
#include "adapters/modules/InstalledEffect.h"
#include "usecases/session/SessionState.h"
#include <memory>

namespace tonecoil
{
namespace signal { struct RoutingView; }

struct PresetVersion
{
    std::uint64_t generation = 0, edits = 0;
    bool operator==(const PresetVersion&) const = default;
};

struct RevisionIssue
{
    std::uint64_t instance = 0;
    juce::String expectedVersion, installedVersion, expectedRevision, installedRevision;
    bool legacy = false;
    bool retained = false;
    std::shared_ptr<const InstalledEffect> retainedRelease;
};

struct PanelState
{
    signal::RoutingView routing() const;

    std::vector<InstalledEffect> library;
    SessionChain chain;
    std::vector<SlotOptions> options;
    juce::String presetName;
    juce::File presetFile;
    bool presetDirty = false, needsPresetSource = false;
    std::uint64_t presetGeneration = 0, presetEdits = 0;
    PresetVersion presetVersion() const { return {presetGeneration, presetEdits}; }
    std::vector<i18n::Diagnostic> operationStatus;
    std::vector<i18n::Diagnostic> audioWarnings;
    std::vector<RevisionIssue> revisionIssues;
    int latencySamples = 0;
    std::uint64_t graphBytes = 0;
    juce::String playingPreset;
    std::vector<std::uint64_t> playingInstances;
    std::uint64_t revision = 0;
    bool libraryReady = false;
    int inputChannels = 2, outputChannels = 2;
    bool audioGraphReady = false;
    std::uint64_t completedOfflineInspection = 0;
    double sampleRate = 0.;
    bool explicitRouting = false;
};
}
