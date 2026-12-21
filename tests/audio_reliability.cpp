#include "infrastructure/desktop/PluginProcessor.h"
#include "usecases/presets/PresetFormat.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <stdexcept>
#include <thread>

namespace {
using namespace tonecoil;

void check(bool success, const char* message)
{
    if (!success) throw std::runtime_error(message);
}

PanelState inspect(PluginProcessor& processor)
{
    PanelState state;
    processor.readPanelState(state);
    return state;
}

juce::MemoryBlock save(PluginProcessor& processor)
{
    juce::MemoryBlock bytes;
    processor.getStateInformation(bytes);
    return bytes;
}

void recall(PluginProcessor& processor, const juce::MemoryBlock& bytes)
{
    processor.setStateInformation(bytes.getData(), static_cast<int>(bytes.getSize()));
}

juce::AudioBuffer<float> block(PluginProcessor& processor, int frames, float input = 0.f,
                               bool impulse = false, bool bypass = false)
{
    juce::AudioBuffer<float> audio(2, frames);
    juce::MidiBuffer midi;
    audio.clear();
    juce::FloatVectorOperations::fill(audio.getWritePointer(0), input, impulse ? 1 : frames);
    if (bypass) processor.processBlockBypassed(audio, midi);
    else processor.processBlock(audio, midi);
    check(!processor.getFaultedSlot(), "Unexpected DSP fault");
    return audio;
}

juce::String importFixture(PluginProcessor& processor, const juce::File& file)
{
    processor.importLocalAudio(file);
    block(processor, 32);
    for (const auto& effect : inspect(processor).library)
        if (effect.name.contains(file.getFileNameWithoutExtension())) return effect.id;
    throw std::runtime_error("Cannot import test audio");
}

juce::String install(PluginProcessor& processor, const juce::File& file, int rate, int offset)
{
    {
        auto out = file.createOutputStream();
        check(out != nullptr, "Cannot write impulse");
        const auto size = (offset+2)*2;
        out->write("RIFF",4); out->writeInt(36+size); out->write("WAVEfmt ",8);
        out->writeInt(16); out->writeShort(1); out->writeShort(1); out->writeInt(rate);
        out->writeInt(rate*2); out->writeShort(2); out->writeShort(16);
        out->write("data",4); out->writeInt(size);
        for (int i = 0; i < offset; ++i) out->writeShort(0);
        out->writeShort(16384); out->writeShort(0);
        out->flush();
    }
    return importFixture(processor, file);
}

int peakAt(const juce::AudioBuffer<float>& audio, int side)
{
    const auto* start = audio.getReadPointer(side);
    return int(std::max_element(start, start + audio.getNumSamples(),
        [](float a, float b) { return std::abs(a) < std::abs(b); }) - start);
}

void checkDelays(PluginProcessor& processor, const juce::String& ir, const juce::String& nam)
{
    check(processor.appendToChain(ir) != 0, "Missing converted IR");
    const auto direct = block(processor, 1024, 1.f, true);
    check(processor.getLatencySamples() == 0 && inspect(processor).latencySamples == 0
        && peakAt(direct, 0) == 0 && peakAt(direct, 1) == 0 && direct.getSample(0, 0) > .5f,
        "Foreign-rate IR delayed the host");

    // A foreign-rate NAM still runs at its native rate. Exercise host and
    // branch delay compensation with this genuine source of render latency.
    processor.newPreset();
    check(processor.appendToChain(nam) != 0, "Missing converted NAM");
    const auto wet = block(processor, 1024, 1.f, true);
    const auto latency = processor.getLatencySamples();
    check(latency > 23 && peakAt(wet, 0) == latency && peakAt(wet, 1) == latency, "Missing host delay");
    block(processor, 23, 1.f, true);
    const auto dry = block(processor, 1024, 0.f, false, true);
    for (int c = 0; c < 2; ++c)
        check(dry.getSample(c, latency-23) == 1.f && peakAt(dry,c) == latency-23, "Host bypass lost dry history");
    for (const auto side : {SlotChannels::left, SlotChannels::right}) {
        for (int depth = 1; depth <= 3; ++depth) {
            processor.newPreset();
            check(processor.appendToChain(converter::splitId) != 0, "Cannot split guitar input");
            std::uint64_t before = 0;
            for (int i = 0; i < depth; ++i) {
                check(processor.appendToChain(converter::splitId, before, side) != 0, "Cannot nest split");
                before = inspect(processor).chain[i+2].instance;
            }
            check(processor.appendToChain(nam, before) != 0, "Cannot add NAM to branch");
            recall(processor, save(processor));
            const auto response = block(processor, 1024, 1.f, true);
            const int unaffected = side == SlotChannels::left ? 1 : 0;
            check(peakAt(response, 0) == latency && peakAt(response, 1) == latency
                && response.getSample(unaffected, latency) == 1.f, "Nested branch skipped latency");
            check(inspect(processor).graphBytes > 0 && inspect(processor).latencySamples == latency,
                "Panel delivery omitted graph diagnostics");
        }
    }
}

void checkHistory(PluginProcessor& processor, const juce::String& ir)
{
    processor.newPreset();
    check(processor.appendToChain(ir) != 0, "Missing long impulse");
    std::uint64_t selected = 0;
    check(processor.editPatch({.action=patch::Action::split, .width=2}, selected).wasOk(), "Patch unavailable");
    block(processor, 64, 1.f, true);
    processor.refreshLibrary();
    const auto tail = block(processor, 8192);
    check(peakAt(tail, 0) == 4032 && tail.getMagnitude(0, 8192) > .49f, "Rescan reset a patch");
    for (bool muted : {false,true}) {
        block(processor, 64, 1.f, true);
        if (muted) {
            processor.setInputMuted(true);
            const auto state = save(processor);
            processor.setInputMuted(false);
            recall(processor, state);
            check(processor.isInputMuted() && !block(processor, 128, .5f).getMagnitude(0,128),
                "Mute did not survive host restoration");
            processor.setInputMuted(false);
        } else processor.reset();
        check(!block(processor,8192).getMagnitude(0,8192), "Old impulse returned after reset or mute");
    }
}

// A matched half-gain impulse would be indistinguishable from a wire. Recall
// pre-matching projects here to keep distinct levels on each side of the fade.
juce::MemoryBlock legacyImpulseState(PluginProcessor& processor)
{
    auto bytes = save(processor);
    auto session = juce::AudioProcessor::getXmlFromBinary(bytes.getData(), static_cast<int>(bytes.getSize()));
    check(session != nullptr, "Missing session");
    int removed = 0;
    for (auto* slot : session->getChildIterator()) {
        auto* level = slot->getChildByAttribute("key", "match_db");
        if (level && level->hasTagName("Control")) {
            slot->removeChildElement(level, true);
            ++removed;
        }
    }
    check(removed == static_cast<int>(inspect(processor).chain.size()), "Missing impulse measurements");
    juce::AudioProcessor::copyXmlToBinary(*session, bytes);
    return bytes;
}

void checkSwitches(PluginProcessor& processor, const juce::String& ir)
{
    processor.newPreset();
    check(processor.appendToChain(ir) != 0, "Cannot open first scene");
    const auto single = legacyImpulseState(processor);
    check(processor.appendToChain(ir) != 0, "Cannot open second scene");
    const auto pair = legacyImpulseState(processor);
    recall(processor, pair);
    block(processor, 64, .25f);
    processor.setNonRealtime(false);
    for (int i = 0; i < 100; ++i) {
        recall(processor, i % 2 ? pair : single);
        const auto output = block(processor, 64, .25f);
        for (int channel = 0; channel < 2; ++channel)
            for (int j = 0; j < 64; ++j) {
                const auto level = output.getSample(channel, j);
                check(level > .0624f && level < .1251f, "Live recall produced silence or direct guitar");
            }
    }
    processor.setNonRealtime(true);
    check(std::abs(block(processor, 1, .25f).getSample(0, 0) - .0625f) < 1.e-5f, "Last requested graph lost");
}

void checkInterruptedFades(PluginProcessor& processor, const juce::String& ir)
{
    processor.newPreset();
    check(processor.appendToChain(ir) != 0, "Cannot prepare first fade target");
    const auto single = legacyImpulseState(processor);
    check(processor.appendToChain(ir) != 0, "Cannot prepare second fade target");
    const auto pair = legacyImpulseState(processor);
    recall(processor, single);
    block(processor, 256, .25f);
    processor.setNonRealtime(false);
    auto last = block(processor, 64, .25f).getSample(0,63);
    const auto checkContinuity = [&](int frames) {
        const auto output = block(processor, frames, .25f);
        for (int i = 0; i < frames; ++i) {
            const auto next = output.getSample(0,i);
            check(std::abs(next - last) < .0003f && next == output.getSample(1,i),
                  "A new publication replaced the target of an unfinished fade");
            last = next;
        }
    };
    for (int i = 0; i < 60; ++i) {
        recall(processor, i % 2 ? single : pair);
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
        while (!inspect(processor).audioGraphReady) {
            check(std::chrono::steady_clock::now() < deadline, "Fade target was never published");
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        // The 48 kHz transition lasts 240 samples, spanning several host callbacks.
        checkContinuity(i < 6 ? 192 : std::array{1, 17, 64, 192, 257, 513}[i % 6]);
    }
    checkContinuity(1024);
    check(std::abs(last - .125f) < 1.e-6f, "Last requested graph did not settle");
    processor.setNonRealtime(true);
}

void checkReopenedSource(const juce::File& root)
{
    const auto library = root.getChildFile("Library");
    PluginProcessor editor{PackageLibrary{library}};
    editor.setNonRealtime(true);
    editor.prepareToPlay(48000,64);
    const auto folder = editor.presetDirectory().getChildFile("User");
    const auto shared = folder.getChildFile("Shared.tcpr");
    check(folder.createDirectory().wasOk() && editor.newPreset()
          && editor.appendToChain(converter::splitId), "Cannot create shared preset");
    block(editor,64);
    editor.setSlotControl(0, converter::splitId, converter::leftGain, -6.);
    check(editor.savePreset(shared, false).wasOk(), "Cannot write original preset");
    const auto clean = save(editor);
    editor.setSlotControl(0, converter::splitId, converter::leftGain, -9.);
    const auto edited = save(editor);
    editor.setSlotControl(0, converter::splitId, converter::leftGain, -12.);
    check(editor.savePreset(shared).wasOk(), "Cannot save external edit");
    const auto expected = shared.loadFileAsString();
    for (bool dirty : {false,true}) {
        PluginProcessor reopened{PackageLibrary{library}};
        reopened.setNonRealtime(true);
        reopened.prepareToPlay(48000,64);
        recall(reopened, dirty ? edited : clean);
        const auto level = block(reopened,512,1.f).getSample(0,511);
        check(std::abs(level - juce::Decibels::decibelsToGain(dirty ? -9.f : -6.f)) < 1.e-5f
              && inspect(reopened).presetDirty == dirty, "Reopen substituted the external preset");
        reopened.resolvePresetSource({shared});
        reopened.setSlotControl(0, converter::splitId, converter::rightGain, -3.);
        const auto copy = folder.getChildFile(dirty ? "Edited.tcpr" : "Clean.tcpr");
        check(reopened.savePreset(shared).getErrorMessage() == presetFormat::sourceChanged
              && shared.loadFileAsString() == expected && inspect(reopened).presetDirty
              && reopened.savePreset(copy, false).wasOk(), "A reopened session overwrote another track's edit");
    }
}

void checkInitialLevels(const juce::File& root)
{
    using Host = juce::AudioProcessor;
    for (auto type : {Host::wrapperType_VST3, Host::wrapperType_Standalone, Host::wrapperType_AudioUnit}) {
        Host::setTypeOfNextNewPlugin(type);
        PluginProcessor player{PackageLibrary{root.getChildFile("Library")}};
        Host::setTypeOfNextNewPlugin(Host::wrapperType_Undefined);
        player.setNonRealtime(true);
        player.prepareToPlay(48000, 256);
        check(player.trimDb(0) == 0.f && player.trimDb(1) == -12.f, "Unexpected startup gain");
        const auto expected = .5f * juce::Decibels::decibelsToGain(-12.f);
        check(std::abs(block(player, 256, .5f).getSample(0, 0) - expected) < 1.e-5f,
              "Missing output headroom on first block");
        check(block(player, 256, .5f, false, true).getSample(0, 255) == .5f, "Host bypass changed the dry level");

        // Sessions saved at unity omit the trim attribute.
        player.setTrimDb(1, 0.f);
        const auto unity = save(player);
        player.setTrimDb(1, -12.f);
        recall(player, unity);
        check(player.trimDb(1) == 0.f, "Recalled session inherited the new output gain");
    }
}

void checkHostTrimsAndControls(const juce::File& root)
{
    PluginProcessor editor{PackageLibrary{root.getChildFile("Library")}};
    editor.setNonRealtime(true);
    editor.prepareToPlay(48000,64);
    const auto& parameters = editor.getParameters();
    check(parameters.size() == 2, "Only the input and output trims should be exposed to the host");
    const std::array ids{"inputTrim", "outputTrim"};
    for (int i = 0; i < parameters.size(); ++i) {
        const auto* parameter = dynamic_cast<juce::AudioParameterFloat*>(parameters[i]);
        check(parameter && parameter->paramID == ids[i] && parameter->getVersionHint() == 1
            && parameters[i]->isAutomatable(), "Unstable trim automation contract");
        for (int step = -600; step <= 120; ++step) {
            const float db = static_cast<float>(step) / 10.f;
            parameters[i]->setValue(parameter->convertTo0to1(db));
            check(editor.trimDb(i) == db, "A panel trim did not survive host conversion");
        }
        constexpr float betweenTicks = -3.125f;
        parameters[i]->setValue(parameter->convertTo0to1(betweenTicks));
        check(std::abs(editor.trimDb(i) - betweenTicks) < 1.e-5f, "Host trim automation was quantised");
        parameters[i]->setValue(parameter->convertTo0to1(-6.f));
        const auto audio = block(editor, 4096, .25f);
        check(std::abs(editor.trimDb(i)+6.f) < 1.e-5f && std::abs(editor.trimDb(1-i)) < 1.e-5f
            && std::abs(audio.getSample(0,4095)-.25f*juce::Decibels::decibelsToGain(-6.f)) < 1.e-5f,
            "Host automation did not adjust the expected trim");
        editor.beginTrimGesture(i);
        editor.setTrimDb(i, 0.f);
        editor.endTrimGesture(i);
        block(editor, 4096);
    }
    const auto split = editor.appendToChain(converter::splitId);
    block(editor,64);
    check(split != 0, "Missing split control fixture");
    const auto before = inspect(editor).presetVersion();
    editor.setSlotControl(0, converter::splitId, "unknown", -6.);
    editor.setSlotControl(0, converter::splitId, converter::leftGain, -1000.);
    check(inspect(editor).presetVersion() == before, "Invalid control changed the project");
    editor.setSlotControl(0, converter::splitId, converter::leftGain, -6.);
    const auto rendered = block(editor, 512, .25f);
    check(std::abs(rendered.getSample(0,511)-.25f*juce::Decibels::decibelsToGain(-6.f))<1.e-5f
        && rendered.getSample(1,511)==.25f, "Direct edit did not adjust only the chosen output");
    const auto folder = editor.presetDirectory().getChildFile("User");
    check(folder.createDirectory().wasOk(), "Cannot prepare the user preset folder");
    const auto source = folder.getChildFile("Modern.tcpr");
    const auto compatible = root.getChildFile("Compatible.tcpr");
    check(editor.savePreset(source, false).wasOk() && source.loadFileAsString().contains(converter::leftGain),
        "Direct gain missing from preset");
    check(editor.exportCompatiblePreset(compatible, inspect(editor).presetVersion()).wasOk()
        && compatible.loadFileAsString().contains(converter::leftGain) && !compatible.loadFileAsString().contains("schema=\"13\"")
        && inspect(editor).presetFile == source, "Legacy export changed the active project");
    const auto state = save(editor);
    editor.newPreset();
    recall(editor, state);
    const auto restored = block(editor, 512, .25f);
    check(std::abs(restored.getSample(0,511)-rendered.getSample(0,511)) < 1.e-5f
        && restored.getSample(1,511)==.25f && inspect(editor).presetFile == source, "Direct gain or source lost on DAW recall");
    editor.setSlotControl(0, converter::splitId, converter::leftGain, 0.);
    check(block(editor, 512, .25f).getSample(0,511)==.25f && inspect(editor).presetDirty,
        "Reset left stale gain or did not mark the project as changed");

    PluginProcessor peer{PackageLibrary{root.getChildFile("Library")}};
    peer.setNonRealtime(true);
    peer.prepareToPlay(48000, 64);
    check(peer.loadPreset(source).wasOk(), "Cannot open shared preset");
    block(peer,64);
    peer.setSlotControl(0, converter::splitId, converter::rightGain, -6.);
    check(editor.savePreset(source).wasOk(), "Cannot save first edit");
    const auto firstEdit = source.loadFileAsString();
    check(peer.savePreset(source).getErrorMessage() == presetFormat::sourceChanged && inspect(peer).presetDirty
        && source.loadFileAsString() == firstEdit && peer.savePreset(root.getChildFile("Copy.tcpr"), false).wasOk(),
        "Concurrent save erased prior edit or blocked copy");

    editor.newPreset();
    for (int side : {0, 1}) {
        editor.setTrimDb(1-side, 0.f);
        editor.setTrimDb(side, -20.f);
        const auto trimmed = save(editor);
        for (double rate : {44100.,48000.,96000.,192000.}) {
            for (bool late : {false,true}) {
                peer.releaseResources();
                peer.setTrimDb(0,0.f);
                peer.setTrimDb(1,0.f);
                if (!late) recall(peer, trimmed);
                peer.prepareToPlay(rate, 64);
                if (late) recall(peer, trimmed);
                const auto first = block(peer, 4096, 1.f);
                for (int i = 0; i < 4096; ++i)
                    check(std::abs(first.getSample(0,i)-.1f) < 1.e-5f, "Restored trim ramped during export");
            }
        }
    }
}
}

void checkAudioReliability()
{
    const auto root = juce::File::getSpecialLocation(juce::File::tempDirectory)
        .getChildFile("tonecoil-reliability-" + juce::Uuid().toString());
    check(root.createDirectory().wasOk(), "Temporary audio workspace unavailable");
    const juce::ScopeGuard remove([&] { root.deleteRecursively(); });
    PluginProcessor processor{PackageLibrary{root.getChildFile("Library")}};
    processor.setNonRealtime(true);
    processor.prepareToPlay(48000,64);
    const auto converted = install(processor, root.getChildFile("Converted.wav"), 44100, 0);
    const auto direct = install(processor, root.getChildFile("Direct.wav"), 48000, 0);
    const auto echo = install(processor, root.getChildFile("Echo.wav"), 48000, 4096);
    const auto model = root.getChildFile("Latency.nam");
    check(model.replaceWithText(R"({"version":"0.5.4","architecture":"LSTM","sample_rate":44100,
        "config":{"input_size":1,"hidden_size":1,"num_layers":1},
        "weights":[0,0,0.5,0,0.5,0,0,0,10,-10,0,10,0,0,1,0]})"), "Cannot write latency fixture");
    checkDelays(processor, converted, importFixture(processor, model));
    checkHistory(processor, echo);
    checkSwitches(processor, direct);
    checkInterruptedFades(processor, direct);
    checkReopenedSource(root);
    checkInitialLevels(root);
    checkHostTrimsAndControls(root);
}
