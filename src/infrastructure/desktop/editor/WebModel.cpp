#include "WebEditor.h"
#include "core/audio/ChannelConverter.h"
#include "core/audio/LocalAudioId.h"
#include "core/audio/LocalOutput.h"
#include "core/audio/NamMode.h"
#include "adapters/modules/ModuleLabels.h"
#include "adapters/web/BridgeValues.h"
#include "adapters/web/SignalMap.h"
#include "usecases/session/SignalFlow.h"
#include "adapters/localization/Translation.h"
#include "usecases/presets/PresetFormat.h"
#include "adapters/web/SlotParameters.h"
#include <algorithm>
#include <chrono>
#include <iterator>

namespace tonecoil
{
using namespace juce;
using web::object;
void WebEditor::inspect(std::uint64_t instance)
{
    selected = instance;
    processor.inspectSlot(instance);
    refreshModel = true;
}

namespace
{
// The editor sends full field descriptions only for its selected slot.
// A board image needs just the numeric state of this occurrence, including
// the factory fallbacks used by untouched and sparse presets. Keep the
// projection on the editor thread, out of the audio graph and live meters.
void setBoardValues(DynamicObject& row, const ChainSlot& slot, const ModuleDefaults* defaults)
{
    if (!defaults) return;
    const bool jazzCombo = slot.id == "0e5b27bd-927f-42ba-976a-7ac7a368c20b";
    const bool usesBoardValues = jazzCombo
                           || slot.id == "0455f997-43ca-4c9b-9269-286a19d10d48" // Electro-Harmonix The Silencer
                           || slot.id == "babadeaf-9c28-4641-8fa9-d7366a3238a2" // MXR M108 Ten Band EQ
                           || slot.id == "77f0f320-cc4e-44be-9ffe-2f0b679434ae" // MXR Micro Amp
                           || slot.id == "6482748e-9382-4ad6-b284-5c29ee50f2d7" // Dunlop Cry Baby GCB95
                           || slot.id == "e5c8acd3-3771-4df9-8d2e-ee33c8dd3d21" // BOSS HM-2 Heavy Metal
                           || slot.id == "e2b29e5c-33a0-41f0-9d54-dc749d371fe0" // ToneCoil Pitch Shifter
                           || slot.id == "84de10c4-22cf-4e69-9c2d-b7fbc7a8cea2" // Ultimate Octave
                           || slot.id == "1520c0ae-a27f-4b36-a73f-942f9cd3e262" // Shimmer Reverb
                           || slot.id == "57c43635-a976-46e0-a5c1-ef843bbba616" // JVM410HJS
                           || slot.id == "913db945-c3a9-4e96-ad17-9c8d1053d913" // Jet City JCA100H
                           || slot.id == "88d927a0-e399-4a1d-ac68-0699eee85f02" // ENGL Powerball E645
                           || slot.id == "185e9cde-535b-42ab-abd1-4fbdb52d4808" // Diezel VH4
                           || slot.id == "26fbbf20-f88e-46de-a76f-5aabd2c8fd8d" // Hiwatt DR103
                           || slot.id == "5558e374-6d37-4674-a05e-2e005830d24e" // Carvin V3M
                           || slot.id == "1e170e52-9ff7-40ff-995f-fab2cdef7cf5"; // 5150
    if (!usesBoardValues) return;
    DynamicObject::Ptr state = new DynamicObject();
    // The combo shares one slot with its cabinet. Only the ten front
    // panel fields affect the card. Power follows the slot bypass.
    for (const auto& [key, fallback] : defaults->controls) {
        if (jazzCombo && !key.ends_with("_Roland120")) continue;
        const auto it = slot.controls.find(key);
        state->setProperty(Identifier(key.c_str()), it == slot.controls.end() ? fallback : it->second);
    }
    for (const auto& [key, fallback] : defaults->choices) {
        if (jazzCombo && !key.ends_with("_Roland120")) continue;
        const auto it = slot.values.find(key);
        state->setProperty(Identifier(key.c_str()), static_cast<int>(it == slot.values.end() ? fallback : it->second));
    }
    row.setProperty("boardValues", var(state.get()));
}

void setImpulsePreview(juce::DynamicObject& row, const InstalledEffect* effect)
{
    if (!effect || !effect->impulse) return;
    const auto& ir = *effect->impulse;
    juce::Array<juce::var> peaks;
    peaks.ensureStorageAllocated(static_cast<int>(ir.peaks.size()));
    for (const auto value : ir.peaks) peaks.add(value / 255.);
    row.setProperty("irPreview", peaks);
    row.setProperty("irChannels", ir.channels);
    row.setProperty("irSeconds", ir.seconds);
}

struct SlotRelease
{
    const RevisionIssue* issue;
    const InstalledEffect* catalog;
    const InstalledEffect* display;
};

SlotRelease slotRelease(const PanelState& state, const ChainSlot& slot, int row)
{
    const auto found = std::ranges::find(state.library, slot.id, &InstalledEffect::id);
    const auto notice = std::ranges::find(state.revisionIssues, slot.instance, &RevisionIssue::instance);
    const auto* catalog = found == state.library.end() ? nullptr : &*found;
    const auto* issue = notice == state.revisionIssues.end() ? nullptr : &*notice;
    // Unpinned presets use the installed release. A retained release must supply its own verified artwork.
    const auto* display = !issue || issue->legacy ? catalog : issue->retained ? issue->retainedRelease.get() : nullptr;
    if (display && (display->id != slot.id || (slot.revision.isNotEmpty() && display->revision != slot.revision)
        || (slot.version.isNotEmpty() && display->version != slot.version))) display = nullptr;
    const auto prepared = std::ranges::find(state.options, row + 1, &SlotOptions::number);
    if (display && prepared != state.options.end() && (prepared->effectId != slot.id.toStdString()
        || (!prepared->assetRevision.empty() && prepared->assetRevision != display->revision.toStdString()))) display = nullptr;
    return {issue, catalog, display};
}

std::uint64_t nextSelection(const PanelState& previous, const PanelState& next, std::uint64_t selected)
{
    const auto contains = [&](std::uint64_t instance) {
        const auto it = std::ranges::find(next.chain, instance, &ChainSlot::instance);
        return it != next.chain.end() && it->id != patch::outId;
    };
    if (next.chain.empty()) return 0;
    if (selected && contains(selected)) return selected;

    // Select the next surviving slot, or the previous one.
    if (selected && previous.presetGeneration == next.presetGeneration) {
        const auto old = std::ranges::find(previous.chain, selected, &ChainSlot::instance);
        if (old != previous.chain.end()) {
            for (auto it = std::next(old); it != previous.chain.end(); ++it)
                if (contains(it->instance)) return it->instance;
            for (auto it = std::make_reverse_iterator(old); it != previous.chain.rend(); ++it)
                if (contains(it->instance)) return it->instance;
        }
    }

    // Wait for the library before selecting an installed effect.
    if (!next.libraryReady) return 0;
    std::uint64_t choice = next.chain.front().id == patch::outId ? 0 : next.chain.front().instance;
    int bestRank = 4;
    for (const auto& slot : next.chain) {
        if (slot.id == patch::outId) continue;
        const bool builtIn = converter::isBuiltIn(slot.id.toStdString()) || patch::internal(slot.id);
        const bool installed = builtIn || std::ranges::find(next.library, slot.id, &InstalledEffect::id) != next.library.end();
        if (!installed) continue;
        const bool effect = !builtIn && signal::isAddableModule(slot.id);
        const int rank = (effect ? 0 : 2) + (slot.bypassed ? 1 : 0);
        if (rank < bestRank) {
            choice = slot.instance;
            bestRank = rank;
            if (rank == 0) break;
        }
    }
    return choice;
}
}

bool WebEditor::readState()
{
    PanelState next;
    next.revision = state.revision;
    if (!processor.readPanelState(next)) return false;
    if (notice == presetFormat::sourceChanged && state.presetGeneration != next.presetGeneration)
        notice.clear();
    const auto instance = nextSelection(state, next, selected);
    history.observe(state, next, editedControl);
    state = std::move(next);
    if (instance != selected) inspect(instance);
    return true;
}

void WebEditor::refreshCatalog()
{
    if (pendingPresetStep && pendingPresetStep->version.generation != state.presetGeneration) {
        pendingPresetStep.reset();
        noticeId = presetFormat::changedWhileOpening;
        refreshModel = true;
    }

    const auto scanFailed = [&] {
        catalogFailed = true;
        pendingPresetStep.reset();
        noticeId = "preset.catalogUnavailable";
    };
    if (catalogScan.valid()) {
        if (catalogDirty && cancelCatalogScan) cancelCatalogScan->store(true, std::memory_order_relaxed);
        if (catalogScan.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return;
        try {
            auto result = catalogScan.get();
            if (!catalogDirty) {
                catalog = std::move(result);
                if (noticeId == "preset.catalogUnavailable") noticeId.clear();
                if (state.needsPresetSource) {
                    processor.resolvePresetSource(catalog.files, [this](const File& f) { return catalog.name(f); });
                    readState();
                }
            }
        } catch (const std::exception&) {
            if (!catalogDirty) scanFailed();
        }
        cancelCatalogScan.reset();
        refreshModel = true;
    }

    if (catalogDirty) {
        if (!catalogRequested && !pendingPresetStep && !(state.needsPresetSource && state.libraryReady)) return;
        catalogDirty = false;
        catalogFailed = false;
        refreshModel = true;
        try {
            cancelCatalogScan = std::make_shared<std::atomic<bool>>(false);
            catalogScan = processor.presetScanner().scan(processor.presetDirectory(), catalogModules,
                                                            catalogExternal, cancelCatalogScan);
        } catch (const std::exception&) {
            cancelCatalogScan.reset();
            scanFailed();
        }
        return;
    }

    // A worker notification or a meter tick can arrive between clicks in
    // the same frame. Consume this burst only when the navigation timer fires.
    if (isTimerRunning(navigationTimer)) return;
    const auto step = std::exchange(pendingPresetStep, {});
    if (!step || !step->delta) return;
    if (catalog.files.isEmpty()) {
        noticeId = "preset.noPresetsToSwitch";
        refreshModel = true;
        return;
    }
    const auto count = catalog.files.size();
    const auto current = catalog.files.indexOf(state.presetFile);
    const auto start = current < 0 && step->delta < 0 ? 0 : current;
    const auto target = static_cast<int>((start + step->delta % count + count) % count);
    if (step->version != state.presetVersion()) {
        reportPresetConflict("load", catalog.files[target].getFullPathName(), step->version);
        return;
    }
    loadPreset(catalog.files[target], step->version);
}

struct WebEditor::SnapshotAssets
{
    struct Module {
        String key;
        var properties;
    };
    const String& locale;
    const std::map<String, Artwork>& previousArtwork;
    std::uint64_t& serial;
    std::map<String, Artwork> artwork;
    std::map<String, Module> modules;

    String imageUrl(const String& key, const ArtworkData& image)
    {
        if (const auto current = artwork.find(key); current != artwork.end()) return current->second.url;
        const auto old = previousArtwork.find(key);
        const auto suffix = key.endsWith("/icon") || key.endsWith("/photo") ? ".png" : ".webp";
        const auto url = old != previousArtwork.end() && old->second.image == image
            ? old->second.url : String("/art/") + String(++serial) + suffix;
        artwork.emplace(key, Artwork{image, url});
        return url;
    }

    Module describeModule(const String& id, const InstalledEffect* effect, const String& key)
    {
        auto module = object({{"id", id}, {"name", moduleLabels::name(id, effect)}, {"family", moduleLabels::family(id, effect)}});
        auto& data = *module.getDynamicObject();
        if (converter::isBuiltIn(id.toRawUTF8())) {
            data.setProperty("name", i18n::translate(id == converter::splitId ? "board.splitName" : "board.sumName",
                                                     locale));
            data.setProperty("converter", true);
            data.setProperty("conversion", id == converter::splitId ? "split" : "sum");
            data.setProperty("family", "Routing");
        }
        if (effect) {
            const auto& meta = effect->metadata;
            data.setProperty("collection", meta.collection);
            data.setProperty("description", i18n::deviceDescription(id, locale, meta.description(locale)));
            if (meta.icon) {
                data.setProperty("iconUrl", imageUrl(key + "/icon", meta.icon));
                if (meta.panel["tile"].isObject()) data.setProperty("tile", meta.panel["tile"]);
            }
            if (meta.photo) data.setProperty("photoUrl", imageUrl(key + "/photo", meta.photo));
            else if (meta.equipment) data.setProperty("photoUrl", imageUrl(key + "/equipment", meta.equipment));
            // Older equipment packs have complete panel art but no separate board icon.
            if (!meta.icon && data.hasProperty("photoUrl")) {
                const auto design = meta.panel["equipment"];
                const bool combo = design["kind"].toString() == "combo" && meta.cabinetArt && meta.equipment;
                data.setProperty("iconUrl", combo ? var(imageUrl(key + "/cabinet", meta.cabinetArt)) : data.getProperty("photoUrl"));
                data.setProperty("tile", meta.panel["tile"].isObject() ? meta.panel["tile"]
                    : object({{"width", 192}, {"height", combo ? 144 : 132}}));
                if (combo) {
                    auto overlay = object({{"front", imageUrl(key + "/equipment", meta.equipment)},
                                           {"crop", design["cabinetCropTop"]}, {"amp", design["amp"]}});
                    if (meta.equipmentSprites)
                        overlay.getDynamicObject()->setProperty("sprites", imageUrl(key + "/sprites", meta.equipmentSprites));
                    data.setProperty("thumbnail", overlay);
                }
            }
        }
        return {key, std::move(module)};
    }

    const Module& moduleFor(const String& id, const InstalledEffect* effect)
    {
        const auto key = effect ? id + "/" + effect->revision : id;
        if (const auto cached = modules.find(key); cached != modules.end()) return cached->second;
        return modules.emplace(key, describeModule(id, effect, key)).first->second;
    }
};

Array<var> WebEditor::librarySnapshot(SnapshotAssets& assets, bool patched) const
{
    Array<var> rows;
    if (!pickerOpen) return rows;
    rows.ensureStorageAllocated(static_cast<int>(state.library.size()) + 2);
    const auto routing = state.routing();
    const auto chosen = std::ranges::find(state.chain, selected, &ChainSlot::instance);
    const bool hasSelection = chosen != state.chain.end();
    const int selectedRow = static_cast<int>(chosen - state.chain.begin());
    const int count = static_cast<int>(state.chain.size());
    const bool appendStereo = !patched && signal::stereoBefore(routing, count);
    const bool insertStereo = !patched && hasSelection && signal::stereoBefore(routing, selectedRow);
    const bool hasSpace = count < presetFormat::maxSlots;
    const auto sideAllowed = [](const String& id, bool stereo, bool mainLane) {
        return stereo && mainLane && signal::canPlaceOnLane(id);
    };
    const auto add = [&](const String& id, const InstalledEffect* effect) {
        if (!signal::isAddableModule(id)) return;
        const auto& module = assets.moduleFor(id, effect).properties;
        const bool append = hasSpace && (patched || signal::canInsertAt(routing, count, id));
        const bool insert = hasSelection && hasSpace && (patched || signal::canInsertAt(routing, selectedRow, id));
        auto& row = *module.getDynamicObject();
        if (effect && effect->importedAt)
            row.setProperty("importedAt", static_cast<int64>(effect->importedAt));
        if (effect && effect->namFormat.isNotEmpty())
            row.setProperty("namFormat", effect->namFormat);
        setImpulsePreview(row, effect);
        row.setProperty("canAppend", append);
        row.setProperty("canInsert", insert);
        row.setProperty("canAppendSide", sideAllowed(id, appendStereo, append));
        row.setProperty("canInsertSide", sideAllowed(id, insertStereo, insert));
        row.setProperty("canReplace", hasSelection && effect && signal::canReplaceWith(*chosen, id));
        rows.add(module);
    };
    for (const auto& effect : state.library) add(effect.id, &effect);
    for (const auto* id : {converter::splitId, converter::sumId}) add(id, nullptr);
    return rows;
}

var WebEditor::slotFields(const ChainSlot& slot, int row, const var& panel) const
{
    const auto options = std::ranges::find(state.options, row + 1, &SlotOptions::number);
    if (options == state.options.end() || options->effectId != slot.id.toStdString()) return {};
    return web::slotParameters(slot, *options, panel, language->code());
}

bool WebEditor::publishSlotParameters(std::uint64_t instance, PresetVersion previous)
{
    if (instance != selected || !browser.isShowing() || !readState()) return false;
    if (instance != selected || state.presetGeneration != previous.generation || state.presetEdits <= previous.edits) return false;
    const auto slot = std::ranges::find(state.chain, instance, &ChainSlot::instance);
    if (slot == state.chain.end()) return false;
    const int row = static_cast<int>(slot - state.chain.begin());
    const auto* display = slotRelease(state, *slot, row).display;
    const auto fields = slotFields(*slot, row, display ? display->metadata.panel : var{});
    if (fields.isVoid()) return false;
    browser.emitEventIfBrowserIsVisible("slotParameters", object({
        {"instance", String(instance)}, {"generation", String(state.presetGeneration)},
        {"dirty", state.presetDirty}, {"canUndo", history.canUndo()}, {"canRedo", history.canRedo()},
        {"presetEdits", String(state.presetEdits)}, {"fields", fields}}));
    editBurstLast = Time::getMillisecondCounterHiRes();
    if (editBurstStart == 0.) editBurstStart = editBurstLast;
    return true;
}

void WebEditor::addBoardSnapshot(DynamicObject& snapshot, SnapshotAssets& assets, bool patched) const
{
    Array<var> chain;
    const auto routing = state.routing();
    const int count = static_cast<int>(state.chain.size());
    chain.ensureStorageAllocated(count);
    for (int i = 0; i < count; ++i) {
        const auto& slot = state.chain[static_cast<std::size_t>(i)];
        if (slot.id == patch::outId) continue;
        const bool router = patch::internal(slot.id);
        const auto [issue, catalogEntry, display] = slotRelease(state, slot, i);
        const auto& presentation = assets.moduleFor(slot.id, display ? display : catalogEntry);
        const bool active = slot.instance == selected;
        auto fields = active ? slotFields(slot, i, display ? display->metadata.panel : var{}) : var{};
        const bool parametersReady = !fields.isVoid();
        if (!parametersReady) fields = Array<var>{};
        const bool preparationFinished = state.audioGraphReady || state.completedOfflineInspection == slot.instance;
        const bool missing = state.libraryReady && !catalogEntry && (!issue || !issue->retained)
            && !router && !converter::isBuiltIn(slot.id.toStdString());
        const bool stereoHere = !patched && active && signal::stereoBefore(routing, i);
        const bool canRoute = !patched && active && slot.feed == ChannelFeed::module && signal::canPlaceOnLane(slot.id)
            && (slot.channels != SlotChannels::both || stereoHere);
        const auto* defaults = missing ? nullptr : PackageLibrary::defaultsFor(slot.id, slot.revision);
        auto row = object({{"instance", String(slot.instance)}, {"id", slot.id}, {"name", presentation.properties["name"]},
            {"family", presentation.properties["family"]}, {"bypassed", slot.bypassed},
            {"localAudio", localAudio::isId(slot.id.toRawUTF8())},
            {"hasFactoryDefaults", defaults != nullptr},
            {"lane", (int)slot.channels}, {"feed", (int)slot.feed}, {"fields", fields},
            {"parametersReady", parametersReady}, {"parametersFailed", active && state.libraryReady && !missing && !parametersReady && preparationFinished},
            {"missing", missing},
            {"canBypass", !router && !signal::branchBoundary(slot)}, {"canRoute", canRoute}, {"canRouteToSide", stereoHere},
            {"canSplit", canRoute && slot.channels == SlotChannels::both && count < presetFormat::maxSlots},
            {"canReplace", !router && signal::isAddableModule(slot.id) && !converter::isBuiltIn(slot.id.toStdString())},
            {"canFeed", !state.explicitRouting && slot.feed != ChannelFeed::module},
            {"canMoveLeft", !patched && active && i > 0 && signal::canMoveBefore(routing, selected, state.chain[i - 1].instance)},
            {"canMoveRight", !patched && active && i + 1 < count && signal::canMoveBefore(routing, selected, i + 2 < count ? state.chain[i + 2].instance : 0)}});
        if (router) {
            const bool mixer = slot.id == patch::mixId;
            auto& data = *row.getDynamicObject();
            data.setProperty("kind", mixer ? "mix" : "split");
            data.setProperty("width", slot.wiring.width);
            if (active && !mixer) {
                const auto paired = patch::pairedMixer(state.chain, slot);
                if (paired.row >= 0) data.setProperty("minimumWidth", paired.minimumWidth);
            }
            data.setProperty("family", "Routing");
            data.setProperty("name", i18n::translate(mixer ? "board.mixer" : "board.splitter", language->code()));
        }
        auto& rowData = *row.getDynamicObject();
        rowData.setProperty("version", slot.version);
        setBoardValues(rowData, slot, defaults);
        setImpulsePreview(rowData, catalogEntry);
        if (!missing && localAudio::isId(slot.id.toRawUTF8())) {
            if (const auto output = slot.controls.find(localAudio::outputKey); output != slot.controls.end())
                rowData.setProperty("pedalOutputDb", output->second);
        }
        if (!missing && localAudio::hasNamPrefix(slot.id.toRawUTF8())) {
            const auto options = std::ranges::find(state.options, i + 1, &SlotOptions::number);
            if (options != state.options.end() && options->effectId == slot.id.toStdString()) {
                const auto mode = std::ranges::find(options->choices, localAudio::modeKey, &ChoiceSpec::id);
                if (mode != options->choices.end() && mode->items && mode->items->size() == 2
                    && mode->items->front() == localAudio::a2Label) {
                    const auto value = slot.values.find(localAudio::modeKey);
                    const bool lite = value != slot.values.end() && value->second == localAudio::liteMode;
                    rowData.setProperty("namMode", lite ? "lite" : "a2");
                }
            }
        }
        rowData.setProperty("playing", std::ranges::find(state.playingInstances, slot.instance) != state.playingInstances.end());
        if (issue) {
            rowData.setProperty("revisionIssue", object({{"legacy", issue->legacy}, {"retained", issue->retained},
                {"expectedVersion", issue->expectedVersion}, {"installedVersion", issue->installedVersion},
                {"expectedRevision", issue->expectedRevision}, {"installedRevision", issue->installedRevision}}));
        }
        if (display || converter::isBuiltIn(slot.id.toRawUTF8())) {
            for (const auto* key : {"iconUrl", "thumbnail", "collection", "tile", "converter", "conversion"})
                if (presentation.properties.hasProperty(key)) rowData.setProperty(key, presentation.properties[key]);
        }
        if (display && active) {
            for (const auto* key : {"photoUrl", "description"})
                if (presentation.properties.hasProperty(key)) rowData.setProperty(key, presentation.properties[key]);
        }
        if (display) {
            const auto& meta = display->metadata;
            const auto accent = meta.panel["accent"];
            if (accent.isString()) rowData.setProperty("accent", accent);
            if (active) {
                if (meta.panel.isObject()) rowData.setProperty("panel", meta.panel);
                if (meta.equipment) rowData.setProperty("equipmentUrl", assets.imageUrl(presentation.key + "/equipment", meta.equipment));
                if (meta.equipmentSprites) rowData.setProperty("equipmentSpritesUrl", assets.imageUrl(presentation.key + "/sprites", meta.equipmentSprites));
                if (meta.cabinetArt) rowData.setProperty("cabinetUrl", assets.imageUrl(presentation.key + "/cabinet", meta.cabinetArt));
                if (meta.cabinetSprites) rowData.setProperty("cabinetSpritesUrl", assets.imageUrl(presentation.key + "/cabinet-sprites", meta.cabinetSprites));
            }
        }
        chain.add(std::move(row));
    }
    snapshot.setProperty("patched", patched);
    snapshot.setProperty("chain", std::move(chain));
    auto diagram = routing;
    const bool channels = !patched && state.explicitRouting;
    if (channels) {
        // Draw logical L/R before any physical mono fold, also while the audio worker is rebuilding.
        diagram.outputChannels = 2;
        diagram.audioGraphReady = false;
    }
    const auto map = patched ? signal::Map{} : signal::build(diagram, processor.getFaultedSlot());
    snapshot.setProperty("monoMonitor", channels && routing.outputChannels == 1);
    snapshot.setProperty("cables", channels ? web::channelCables(map, state.chain) : web::cables(state.chain, patched));
    snapshot.setProperty("map", patched ? var{} : web::signalMap(map, state.chain, state.library));
}

void WebEditor::addPresetSnapshot(DynamicObject& snapshot) const
{
    Array<var> presets, unreadableFolders;
    const auto root = processor.presetDirectory();
    if (catalogRequested) {
        const auto user = root.getChildFile("User");
        std::map<String, String> labels;
        for (const auto& module : state.library)
            labels.emplace(module.id, moduleLabels::name(module.id, &module));
        labels.emplace(converter::splitId, i18n::translate("board.splitName", language->code()));
        labels.emplace(converter::sumId, i18n::translate("board.sumName", language->code()));
        for (const auto& file : catalog.files) {
            auto row = object({{"id", file.getFullPathName()}, {"name", catalog.name(file)},
                {"bank", catalog.bank(file, root)}, {"user", file.isAChildOf(user)}});
            row.getDynamicObject()->setProperty("preference", String::toHexString(file.getFullPathName().hashCode64()));
            if (const auto found = catalog.dependencies.find(file); found != catalog.dependencies.end()) {
                StringArray names;
                for (const auto& id : found->second) {
                    const auto label = labels.find(id);
                    names.add(label != labels.end() ? label->second : moduleLabels::name(id, nullptr));
                }
                row.getDynamicObject()->setProperty("modules", names);
            }
            if (const auto stamp = catalog.userStamps.find(file); stamp != catalog.userStamps.end())
                row.getDynamicObject()->setProperty("stamp", stamp->second);
            presets.add(std::move(row));
        }
        for (const auto& folder : catalog.unreadableFolders)
            unreadableFolders.add(folder.getRelativePathFrom(root).replaceCharacter('\\', '/'));
    }
    snapshot.setProperty("presets", std::move(presets));
    snapshot.setProperty("presetsLoading", catalogScan.valid());
    snapshot.setProperty("presetsError", catalogFailed);
    snapshot.setProperty("presetUnreadableFolders", std::move(unreadableFolders));
    snapshot.setProperty("preset", state.presetName);
    snapshot.setProperty("presetFile", state.presetFile.getFullPathName());
    snapshot.setProperty("factoryPreset", presetCatalog::isFactory(state.presetFile, root));
    snapshot.setProperty("generation", String(state.presetGeneration));
    snapshot.setProperty("presetEdits", String(state.presetEdits));
    snapshot.setProperty("dirty", state.presetDirty);
}

var WebEditor::model()
{
    const auto locale = language->code();
    Array<var> status, warnings;
    for (const auto& message : state.operationStatus) status.add(i18n::diagnosticForWeb(message, locale));
    for (const auto& warning : state.audioWarnings) {
        warnings.add(i18n::diagnosticForWeb(warning, locale));
        status.add(warnings.getLast());
    }
    auto snapshot = object({{"apiVersion", 1}, {"selected", String(selected)}, {"language", locale}, {"languageSaveFailed", !language->saved},
        {"libraryReady", state.libraryReady}, {"hasModules", !state.library.empty()}, {"pickerOpen", pickerOpen}, {"device", devices}, {"status", status},
        {"notice", i18n::diagnosticForWeb(noticeId.isNotEmpty() ? noticeId : notice, locale)}});
    auto& data = *snapshot.getDynamicObject();
    data.setProperty("boardFull", state.chain.size() >= presetFormat::maxSlots);
    data.setProperty("canUndo", history.canUndo());
    data.setProperty("canRedo", history.canRedo());
    data.setProperty("comparison", history.comparison());
    data.setProperty("clientVersion", String::fromUTF8(JucePlugin_VersionString));
    data.setProperty("standalone", startingDevices || deviceManager != nullptr);
    if (startingDevices) data.setProperty("startingDevices", true);
    if (deviceManager) data.setProperty("outputReady", outputReady);
    data.setProperty("audioWarnings", std::move(warnings));
    data.setProperty("audioReady", !startingDevices && state.audioGraphReady);
    data.setProperty("latencySamples", state.latencySamples);
    data.setProperty("graphBytes", static_cast<int64>(state.graphBytes));
    data.setProperty("playingPreset", state.playingPreset);
    SnapshotAssets assets{locale, art, artSerial, {}, {}};
    const bool patched = patch::active(state.chain);
    data.setProperty("library", librarySnapshot(assets, patched));
    addBoardSnapshot(data, assets, patched);
    addPresetSnapshot(data);
    // The view can still request the previous board's thumbnails while rendering
    // the next snapshot. Retain the immutable factory assets only.
    for (const auto& [key, image] : art) {
        if (assets.artwork.contains(key)) continue;
        const auto id = key.upToFirstOccurrenceOf("/", false, false);
        const auto revision = key.fromFirstOccurrenceOf("/", false, false).upToFirstOccurrenceOf("/", false, false);
        if (revision.length() == 64 && PackageLibrary::defaultsFor(id,revision))
            assets.artwork.emplace(key,image);
    }
    art.swap(assets.artwork);
    return snapshot;
}
}
