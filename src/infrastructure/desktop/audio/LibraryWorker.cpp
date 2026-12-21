#include "infrastructure/desktop/PluginProcessor.h"
#include <algorithm>

namespace tonecoil
{
void PluginProcessor::scanLibrary(const AudioImports& imports, bool discovery)
{
    std::vector<i18n::Diagnostic> results;
    for (const auto& files : imports) {
        if (stopping) return;
        const auto report = localAssets.importSelection(files, &stopping);
        if (stopping) return;
        if (!report.importedIds.isEmpty()) {
            ++importSequence;
            for (const auto& id : report.importedIds) importBatches[id] = importSequence;
        }
        results.push_back({"status.audioFilesImported", {}, {{"count", report.importedIds.size()}, {"total", report.total}}});
        for (const auto& error : report.errors) results.push_back({error});
    }
    const auto* cancel = discovery ? &interruptDiscovery : &stopping;
    auto installed = packages.list(cancel);
    if (stopping) return;
    auto assets = localAssets.list(cancel);
    for (auto& asset : assets)
        if (const auto batch = importBatches.find(asset.id); batch != importBatches.end())
            asset.importedAt = batch->second;
    installed.insert(installed.end(), assets.begin(), assets.end());
    std::lock_guard lock(control);
    if (discovery && interruptDiscovery.load()) {
        discoverCatalog = true;
        return;
    }
    if (discovery && state.audioGraphReady && std::ranges::any_of(state.chain, [&](const auto& slot) {
            if (patch::internal(slot.id) || converter::isBuiltIn(slot.id.toRawUTF8())) return false;
            const auto prior = std::ranges::find(state.library, slot.id, &InstalledEffect::id);
            const auto now = std::ranges::find(installed, slot.id, &InstalledEffect::id);
            if (prior == state.library.end()) return now != installed.end() || !state.libraryReady;
            return now == installed.end() || prior->revision != now->revision;
        })) requestGraphLocked(true);
    state.library = std::move(installed);
    state.libraryReady = true;
    if (!results.empty()) state.operationStatus = std::move(results);
    ++state.revision;
}
}
