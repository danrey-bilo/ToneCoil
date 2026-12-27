#include "WebEditor.h"
#include "core/audio/ChannelConverter.h"
#include "adapters/web/BridgeValues.h"
#include "adapters/web/Command.h"
#include "adapters/localization/Translation.h"
#include "usecases/presets/PresetFormat.h"
#include "adapters/web/WebAudioDevice.h"
#include <algorithm>

namespace tonecoil
{
using namespace juce;
using web::object;
using web::Command;
using web::SlotCommand;
using web::slotId;

void WebEditor::reportPresetConflict(const String& action, const var& value, PresetVersion expected)
{
    readState();
    refreshModel = true;
    if (expected.generation != state.presetGeneration || !state.presetDirty) {
        noticeId = presetFormat::changedWhileOpening;
        return;
    }
    notice.clear();
    noticeId.clear();
    browser.emitEventIfBrowserIsVisible("confirmPresetNavigation", object({{"action", action}, {"value", value.toString()},
        {"generation", String(state.presetGeneration)}, {"presetEdits", String(state.presetEdits)}}));
}

void WebEditor::loadPreset(const File& file, PresetVersion expected, bool allowMissing)
{
    const bool external = allowMissing;
    allowMissing = allowMissing || file.isAChildOf(processor.presetDirectory().getChildFile("User"));
    const auto result = processor.loadPreset(file, [this, allowMissing](const String& id) {
        return allowMissing || converter::isBuiltIn(id.toStdString()) || std::ranges::find(state.library, id, &InstalledEffect::id) != state.library.end();
    }, catalog.name(file), expected);
    noticeId.clear();
    notice = result.getErrorMessage();
    if (notice == presetFormat::changedWhileOpening) {
        if (!external) {
            reportPresetConflict("load", file.getFullPathName(), expected);
            return;
        }
        noticeId = notice;
        notice.clear();
    }
    if (result.wasOk()) {
        readState();
        // A successful open returns to the chain. Do not send all rows of
        // the picker again together with the new board.
        catalogRequested = false;
        browser.emitEventIfBrowserIsVisible("opened", file.getFileName());
    }
    refreshModel = true;
}

void WebEditor::chooseFile(Command action, web::AudioFileFilter audio)
{
    if (action == Command::exportPreset) {
        const auto label = i18n::translate("preset.exportCompatible", language->code());
        chooser = std::make_unique<FileChooser>(label, processor.presetDirectory(), "*.tcpr", true, false, this);
        const auto expected = state.presetVersion();
        chooser->launchAsync(FileBrowserComponent::saveMode | FileBrowserComponent::canSelectFiles,
            [safe = Component::SafePointer<WebEditor>(this), expected](const FileChooser& dialog) {
                if (!safe || dialog.getResult() == File{}) return;
                const auto result = safe->processor.exportCompatiblePreset(dialog.getResult().withFileExtension(".tcpr"), expected);
                safe->notice.clear();
                safe->noticeId = result.wasOk() ? "preset.exported" : result.getErrorMessage();
                safe->refreshModel = true;
                safe->catalogDirty = true;
            });
        return;
    }
    const bool preset = action == Command::openFile;
    const bool folder = action == Command::audioFolder;
    const auto filter = preset ? presetFormat::wildcard : folder ? "*" : audio.wildcard;
    chooser = std::make_unique<FileChooser>(i18n::translate(preset ? "host.choosePreset" : audio.title, language->code()),
        preset ? processor.presetDirectory() : File{}, filter, true, false, this);
    const auto expected = state.presetVersion();
    chooser->launchAsync(FileBrowserComponent::openMode | (folder ? FileBrowserComponent::canSelectDirectories :
        preset ? FileBrowserComponent::canSelectFiles : FileBrowserComponent::canSelectFiles | FileBrowserComponent::canSelectMultipleItems),
        [safe = Component::SafePointer<WebEditor>(this), expected, preset, folder, audio](const FileChooser& dialog) {
            if (!safe || dialog.getResult() == File{}) return;
            if (preset) {
                safe->readState();
                safe->loadPreset(dialog.getResult(), expected, true);
                safe->publish(false);
                return;
            }
            auto files = dialog.getResults();
            if (!folder) {
                // Native dialogs may let a typed file name bypass the visible filter.
                const WildcardFileFilter allowed(audio.wildcard, {}, {});
                files.removeIf([&](const File& file) { return !allowed.isFileSuitable(file); });
            }
            safe->processor.importLocalAudio(std::move(files));
        });
}

void WebEditor::endControlPreview()
{
    if (!controlPreview) return;
    for (auto& edit : controlPreview->edits) edit.value.reset();
    processor.previewSlotControls(controlPreview->instance, controlPreview->generation, controlPreview->edits);
    controlPreview.reset();
}

void WebEditor::editWiring(const patch::Edit& edit)
{
    if (state.explicitRouting && !patch::active(state.chain)) return;
    std::uint64_t picked = 0;
    const auto result = processor.editPatch(edit, picked, state.presetVersion());
    noticeId.clear();
    notice = result.getErrorMessage();
    if (result.wasOk() && picked) inspect(picked);
}

void WebEditor::savePreset(const var& msg)
{
    const auto name = msg["value"].toString().trim();
    if (presetFormat::safeLabel(name, 128)) {
        const auto root = processor.presetDirectory();
        const auto folder = root.getChildFile("User");
        auto result = folder.createDirectory();
        const bool copy = (bool)msg["copy"];
        const bool current = !copy && state.presetFile != File{} && name == state.presetName
            && !presetCatalog::isFactory(state.presetFile, root);
        const auto file = current ? state.presetFile : folder.getChildFile(name + ".tcpr");
        const auto generation = state.presetGeneration;
        if (result.wasOk()) result = processor.savePreset(file, !copy && file == state.presetFile, generation);
        if (result.wasOk()) history.saved(file);
        noticeId.clear();
        notice = result.getErrorMessage();
        catalogDirty = true;
        if (result.wasOk() && msg["after"].isObject()) {
            readState();
            if (state.presetGeneration != generation + 1 || state.presetDirty) {
                noticeId = presetFormat::changedWhileOpening;
                return;
            }
            const auto next = web::readCommandName(msg["after"]["action"]);
            if (next && web::isPresetNavigation(*next))
                command(object({{"action", web::commandName(*next)}, {"value", msg["after"]["value"]},
                    {"generation", String(state.presetGeneration)}, {"presetEdits", String(state.presetEdits)}}));
        }
    } else noticeId = "host.invalidFileName";
}

bool WebEditor::editSlot(SlotCommand action, const var& msg)
{
    const auto instance = slotId(msg["instance"]);
    const auto it = std::ranges::find(state.chain, instance, &ChainSlot::instance);
    if (it == state.chain.end()) return false;
    const int row = static_cast<int>(it - state.chain.begin());
    const auto key = msg["key"].toString().toStdString();
    const auto value = msg["value"];
    const auto version = state.presetVersion();
    // Returning true requests the regular full refresh. A successful control
    // echo already carries the committed fields and the new undo version.
    switch (action) {
        case SlotCommand::inspect:
            inspect(instance);
            break;
        case SlotCommand::remove:
            processor.removeFromChain(row, it->id, instance);
            break;
        case SlotCommand::replace:
            if (const auto id = processor.replaceEffect(instance, value.toString()))
                inspect(id);
            break;
        case SlotCommand::move:
            processor.moveSlotBefore(instance, slotId(msg["before"]), msg.hasProperty("lane")
                ? std::optional{static_cast<SlotChannels>(static_cast<int>(msg["lane"]))} : std::nullopt);
            break;
        case SlotCommand::lane:
            processor.setSlotChannels(row, instance, static_cast<SlotChannels>(static_cast<int>(value)));
            break;
        case SlotCommand::feed:
            processor.setChannelFeed(instance, static_cast<ChannelFeed>(static_cast<int>(value)));
            break;
        case SlotCommand::split:
            processor.splitSlotChannels(instance);
            break;
        case SlotCommand::resetModule:
            endControlPreview();
            processor.resetModule(instance);
            break;
        case SlotCommand::bypass:
            processor.setSlotBypassed(row, instance, static_cast<bool>(value));
            break;
        case SlotCommand::control:
            processor.setSlotControl(row, it->id, key, value.isVoid() ? std::nullopt : std::optional<double>(static_cast<double>(value)), instance);
            return !publishSlotParameters(instance, version);
        case SlotCommand::choice:
            processor.setSlotChoice(row, it->id, key, value.isVoid() ? std::nullopt : std::optional<uint32_t>(static_cast<int>(value)), instance);
            return !publishSlotParameters(instance, version);
        case SlotCommand::controlPair:
        case SlotCommand::previewControlPair: {
            const auto secondKey = msg["secondKey"].toString().toStdString();
            const std::array edits{PluginProcessor::ControlEdit{key, static_cast<double>(value[0])},
                                   PluginProcessor::ControlEdit{secondKey, static_cast<double>(value[1])}};
            const bool sameTarget = controlPreview && controlPreview->instance == instance
                && controlPreview->edits[0].key == key && controlPreview->edits[1].key == secondKey;
            if (action == SlotCommand::previewControlPair) {
                if (controlPreview && (!sameTarget || controlPreview->generation != state.presetGeneration))
                    endControlPreview();
                if (!controlPreview)
                    controlPreview.emplace(ControlPreview{instance, state.presetGeneration, edits});
                processor.previewSlotControls(instance, state.presetGeneration, edits);
                return false;
            }
            processor.setSlotControls(row, it->id, edits, instance);
            if (sameTarget) endControlPreview();
            return !publishSlotParameters(instance, version);
        }
    }
    return true;
}

bool WebEditor::checkCommandVersion(Command action, const var& msg)
{
    if (readState()) refreshModel = true;
    if (msg.hasProperty("generation") && msg["generation"].toString() != String(state.presetGeneration)) {
        publish(true);
        return false;
    }
    const auto expected = state.presetVersion();
    if (!msg.hasProperty("presetEdits") || msg["presetEdits"].toString() == String(expected.edits))
        return true;
    if (web::isPresetNavigation(action)) {
        pendingPresetStep.reset();
        reportPresetConflict(web::commandName(action), msg["value"], expected);
    } else {
        noticeId = presetFormat::changedWhileOpening;
        publish(true);
    }
    return false;
}

void WebEditor::finishGestures()
{
    for (int i = 0; i < 2; ++i)
        if (std::exchange(activeTrims[static_cast<std::size_t>(i)], false)) processor.endTrimGesture(i);
}

void WebEditor::command(const var& msg)
{
    const auto decoded = web::parseCommand(msg);
    if (!decoded) return;
    const auto action = decoded->action;
    if (action != Command::ready && (!ready || !checkCommandVersion(action, msg))) return;
    const auto expected = state.presetVersion();
    const auto value = msg["value"];
    editedControl.clear();
    if ((action == Command::control && !value.isVoid()) || action == Command::controlPair)
        editedControl = msg["instance"].toString() + "/" + msg["key"].toString();
    switch (action) {
        case Command::ready:
            finishGestures();
            ready = true;
            finishStartup();
            catalogRequested = pickerOpen = false;
            devices = var{};
            showTuner(false);
            processor.enableMeters(true);
            publish(true);
            return;
        case Command::boardPainted:
            boardPainted = true;
            return;
        case Command::openProject:
            URL(String(decoded->projectUrl)).launchInDefaultBrowser();
            return;
        case Command::page: {
            const auto page = value.toString();
            showTuner(page == "tuner");
            catalogRequested = page == "presets";
            if (!catalogRequested && noticeId == "preset.deleted") noticeId.clear();
            if (catalogRequested && !catalogScan.valid()) catalogDirty = true;
            settingsRequested = page == "settings";
            devices = settingsRequested && deviceManager ? deviceSettings(*deviceManager) : var{};
            break;
        }
        case Command::picker:
            pickerOpen = static_cast<bool>(value);
            break;
        case Command::wiring:
            editWiring(*decoded->wiring);
            break;
        case Command::silentTuning:
            if (!tuner) return;
            processor.setSilentTuning(static_cast<bool>(value));
            break;
        case Command::language:
            language->select(value.toString());
            break;
        case Command::newPreset:
            if (!processor.newPreset(expected)) reportPresetConflict(web::commandName(action), value, expected);
            break;
        case Command::load:
            for (const auto& file : catalog.files)
                if (file.getFullPathName() == value.toString()) { loadPreset(file, expected); break; }
            break;
        case Command::step:
            if (!pendingPresetStep || pendingPresetStep->version != expected)
                pendingPresetStep = PresetStep{0, expected};
            pendingPresetStep->delta += value.toString() == "-1" ? -1 : 1;
            if (catalogFailed) catalogDirty = true;
            // Keep rapid steps in one transaction without waiting for the meter timer.
            if (!isTimerRunning(navigationTimer)) startTimer(navigationTimer, stepWindowMs);
            return;
        case Command::retryCatalog:
            catalogDirty = true;
            break;
        case Command::compare:
            endControlPreview();
            if (history.compare(processor, state, value.toString()))
                readState();
            break;
        case Command::undo:
        case Command::redo:
            endControlPreview();
            if (history.step(processor, state, action == Command::redo)) {
                notice.clear();
                noticeId.clear();
                readState();
            }
            break;
        case Command::reloadPreset: {
            const auto file = state.presetFile;
            if (file != File{} && notice == presetFormat::sourceChanged)
                loadPreset(file, expected, true);
            break;
        }
        case Command::retryGraph:
            processor.retryGraph();
            break;
        case Command::useInstalled:
            notice.clear();
            noticeId = processor.useInstalledVersion(slotId(msg["instance"]), msg["revision"].toString()) ? "" : "status.releaseMissing";
            break;
        case Command::trimGesture: {
            const auto side = static_cast<int>(msg["side"]);
            if (std::exchange(activeTrims[static_cast<std::size_t>(side)], static_cast<bool>(value)) != static_cast<bool>(value)) {
                if (static_cast<bool>(value)) processor.beginTrimGesture(side);
                else processor.endTrimGesture(side);
            }
            return;
        }
        case Command::deletePreset: {
            if (!catalogRequested || catalogFailed || catalogDirty || catalogScan.valid()) return;
            auto result = Result::fail("native.preset.deleteStale");
            for (const auto& [file, stamp] : catalog.userStamps) {
                if (file.getFullPathName() != value.toString() || stamp != msg["stamp"].toString()) continue;
                result = processor.deleteUserPreset(file, stamp, expected);
                break;
            }
            notice.clear();
            noticeId = result.wasOk() ? "preset.deleted" : result.getErrorMessage();
            catalogDirty = true;
            break;
        }
        case Command::save:
            savePreset(msg);
            break;
        case Command::exportPreset:
        case Command::openFile:
        case Command::audio:
        case Command::audioFolder:
            chooseFile(action, decoded->audio);
            break;
        case Command::refresh:
            processor.refreshLibrary();
            catalogDirty = true;
            break;
        case Command::add: {
            const auto before = slotId(msg["before"]);
            const auto id = processor.appendToChain(value.toString(), before,
                static_cast<SlotChannels>(static_cast<int>(msg["lane"])), expected);
            if (id) { inspect(id); notice.clear(); noticeId.clear(); }
            else noticeId = "host.cannotAddModule";
            break;
        }
        case Command::clearClip:
            clipped[static_cast<size_t>(static_cast<int>(msg["side"]))] = false;
            break;
        case Command::trim:
            processor.setTrimDb(static_cast<int>(msg["side"]), static_cast<float>(value));
            break;
        case Command::tempo:
            processor.setTempoBpm(static_cast<double>(value));
            break;
        case Command::tapTempo:
            processor.tapTempo(juce::Time::getMillisecondCounterHiRes());
            break;
        case Command::mute:
            processor.setInputMuted(static_cast<bool>(value));
            if (onInputMuteChange) onInputMuteChange(processor.isInputMuted());
            if (tuner) updateTuningTimer();
            break;
        case Command::device:
            if (!deviceManager) return;
            noticeId.clear();
            notice = editDevice(*deviceManager, msg["key"].toString(), value);
            devices = deviceSettings(*deviceManager);
            outputReady = devices["outputReady"];
            break;
        case Command::endControlPreview:
            if (controlPreview && slotId(msg["instance"]) == controlPreview->instance
                && msg["key"].toString().toStdString() == controlPreview->edits[0].key
                && msg["secondKey"].toString().toStdString() == controlPreview->edits[1].key)
                endControlPreview();
            return;
        #define TONECOIL_WEB_COMMAND(name, wireName)
        #define TONECOIL_WEB_SLOT_COMMAND(name, wireName) case Command::name:
        #include "adapters/web/CommandNames.def"
        #undef TONECOIL_WEB_SLOT_COMMAND
        #undef TONECOIL_WEB_COMMAND
            if (!editSlot(static_cast<SlotCommand>(action), msg)) return;
            break;
    }
    refreshModel = true;
    // Let the next gesture see the committed revision without waiting for a meter tick.
    // Continuous controls already send a compact slotParameters event.
    // A choice from an open library is followed by picker=false. Publish
    // once on close instead of sending the whole open shelf twice.
    const bool changedBoard = action == Command::add || action == Command::replace || action == Command::move;
    if (action == Command::picker || action == Command::inspect || (changedBoard && !pickerOpen)
        || action == Command::load || action == Command::newPreset || action == Command::reloadPreset
        || action == Command::language || (action == Command::page && (catalogRequested || settingsRequested))
        || action == Command::undo || action == Command::redo || action == Command::compare
        || action == Command::useInstalled || action == Command::resetModule
        || action == Command::remove || action == Command::wiring || action == Command::bypass)
        publish(false);
}
}
