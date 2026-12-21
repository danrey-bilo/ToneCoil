#include "infrastructure/desktop/PluginProcessor.h"
#include "core/audio/ChannelConverter.h"
#include <cmath>
#include <stdexcept>

void writeTestImpulse(const juce::File&, int rate);

void checkChannelWorkspace() {
    using namespace juce;
    using namespace tonecoil;
    ScopedJuceInitialiser_GUI init;
    const auto require = [](bool ok, const char* message) {
        if (!ok)
            throw std::runtime_error(message);
    };
    TemporaryFile sandbox;
    const auto root = sandbox.getFile();
    require(!root.exists() && root.createDirectory().wasOk(), "Cannot create isolated preset store");
    const ScopeGuard cleanup([root] { root.deleteRecursively(); });
    {
        PluginProcessor guitar{PackageLibrary(root.getChildFile("Modules"))};
        auto layout = guitar.getBusesLayout();
        require(layout.getMainInputChannelSet().size() == 1 && layout.getMainOutputChannelSet().size() == 2,
                "Guitar needs one input and stereo monitors by default");
        layout.inputBuses.getReference(0) = AudioChannelSet::stereo();
        require(!guitar.setBusesLayout(layout), "Guitar accepted a stereo input");
    }
    PluginProcessor processor{PackageLibrary(root.getChildFile("Modules")), PluginProcessor::InputMode::stereoSource};
    processor.setNonRealtime(true);
    processor.prepareToPlay(48000, 128);
    auto state = [&] {
        PanelState s;
        processor.readPanelState(s);
        return s;
    };
    MidiBuffer midi;
    auto listen = [&](int channels, float inputL, float inputR, float wantL, float wantR) {
        AudioBuffer<float> block(channels, 96);
        for (int pass = 0; pass < 12; ++pass) {
            for (int i = 0; i < 96; ++i) {
                block.setSample(0, i, inputL);
                if (channels == 2)
                    block.setSample(1, i, inputR);
            }
            processor.processBlock(block, midi);
        }
        require(std::abs(block.getSample(0, 95) - wantL) < .00002f &&
                    (channels == 1 || std::abs(block.getSample(1, 95) - wantR) < .00002f) &&
                    !processor.getFaultedSlot(),
                "Unexpected converter gain, routing or fault");
    };
    const float louder = Decibels::decibelsToGain(12.f), quieter = Decibels::decibelsToGain(-6.f);
    require(!processor.appendToChain(converter::splitId) && !state().presetDirty,
            "A stereo bus accepted a redundant Mono to Stereo module");
    listen(2, .1f, -.3f, .1f, -.3f);
    auto layout = processor.getBusesLayout();
    layout.inputBuses.getReference(0) = AudioChannelSet::mono();
    processor.releaseResources();
    require(processor.setBusesLayout(layout), "Cannot select a mono input with stereo monitors");
    processor.prepareToPlay(48000, 128);

    const auto split = processor.appendToChain(converter::splitId);
    require(split && state().presetDirty && !processor.appendToChain(converter::splitId) &&
                !processor.appendToChain(converter::splitId, split),
            "Split validation lost the active bus width");
    listen(2, .1f, -.3f, .1f, .1f);
    processor.setSlotControl(0, converter::splitId, converter::leftGain, 12., split);
    processor.setSlotControl(0, converter::splitId, converter::rightGain, -6., split);
    listen(2, .1f, -.3f, .1f * louder, .1f * quieter);
    processor.releaseResources();
    layout.outputBuses.getReference(0) = AudioChannelSet::mono();
    require(processor.setBusesLayout(layout), "Cannot monitor split on one output");
    processor.prepareToPlay(48000, 128);
    listen(1, .1f, 0, .05f * (louder + quieter), 0);
    processor.releaseResources();
    layout.outputBuses.getReference(0) = AudioChannelSet::stereo();
    require(processor.setBusesLayout(layout), "Cannot return to stereo monitors");
    processor.prepareToPlay(48000, 128);
    const auto sum = processor.appendToChain(converter::sumId);
    require(sum != 0, "Could not add stereo-to-mono");
    require(!processor.moveSlotBefore(sum, split) && !processor.moveSlotBefore(split, 0),
            "Moving a converter introduced an invalid channel route");
    listen(2, .1f, -.3f, .05f * (louder + quieter), .05f * (louder + quieter));
    processor.setSlotControl(1, converter::sumId, converter::leftGain, -6., sum);
    const auto mono = .05f * (louder * quieter + quieter);
    listen(2, .1f, -.3f, mono, mono);
    processor.setSlotBypassed(0, split, true);
    listen(2, .1f, -.3f, .1f, .1f);
    processor.setSlotBypassed(0, split, false);
    layout.outputBuses.getReference(0) = AudioChannelSet::mono();
    processor.releaseResources();
    require(processor.setBusesLayout(layout), "Cannot select mono device");
    processor.prepareToPlay(48000, 128);
    listen(1, .1f, 0, mono, 0);
    layout.outputBuses.getReference(0) = AudioChannelSet::stereo();
    processor.releaseResources();
    require(processor.setBusesLayout(layout), "Cannot restore stereo device");
    processor.prepareToPlay(48000, 128);

    const auto factory = processor.presetDirectory().getChildFile("Demo Bank");
    require(factory.createDirectory().wasOk(), "Cannot create fixture catalog");
    const auto original = factory.getChildFile("001 - Parallel.tonecoilpreset");
    const auto second = factory.getChildFile("002 - Direct.tonecoilpreset");
    require(processor.savePreset(original).wasOk() && state().presetFile == original && !state().presetDirty,
            "Save did not establish a clean baseline");
    require(second.replaceWithText("<ToneCoil schema=\"9\" routing=\"explicit\"/>"),
            "Cannot write second test preset");
    const auto bytes = original.loadFileAsString();
    require(processor.loadPreset(original).wasOk(), "Cannot reload converter preset");
    listen(2, .1f, -.3f, mono, mono);
    auto old = juce::parseXML(bytes);
    old->setAttribute("displayName", original.getFileNameWithoutExtension());
    const auto text = old->toString(XmlElement::TextFormat().withoutHeader());
    MemoryOutputStream legacy;
    legacy.writeInt(0x21324356);
    legacy.writeInt(static_cast<int>(text.getNumBytesAsUTF8()));
    legacy.write(text.toRawUTF8(), text.getNumBytesAsUTF8());
    legacy.writeByte(0);
    processor.setStateInformation(legacy.getData(), static_cast<int>(legacy.getDataSize()));
    require(state().needsPresetSource && state().presetFile == File{}, "Expected old named host state");
    processor.resolvePresetSource({original, second});
    require(state().presetFile == original && !state().presetDirty, "Named DAW state lost its source");
    listen(2, .1f, 0, mono, mono);
    const auto recalled = state().chain.front().instance;
    processor.setSlotControl(0, converter::splitId, converter::rightGain, 3., recalled);
    require(state().presetDirty, "Gain edit did not mark the preset dirty");
    processor.setSlotControl(0, converter::splitId, converter::rightGain, -6., recalled);
    require(!state().presetDirty, "Returning to the saved level left the preset dirty");

    const auto copy = processor.presetDirectory().getChildFile("User/My split.tcpr");
    require(copy.getParentDirectory().createDirectory().wasOk() && processor.savePreset(copy, false).wasOk(),
            "Save a copy");
    processor.setSlotControl(0, converter::splitId, converter::rightGain, 5., recalled);
    MemoryBlock saved;
    processor.getStateInformation(saved);
    processor.setStateInformation(saved.getData(), static_cast<int>(saved.getSize()));
    require(state().presetDirty && state().presetFile == copy && processor.savePreset(copy, false).failed(),
            "Dirty DAW state or protection against duplicate names was lost");
    const auto edited = .05f * (louder * quieter + Decibels::decibelsToGain(5.f));
    listen(2, .1f, 0, edited, edited);
    require(processor.savePreset(copy).wasOk() && original.loadFileAsString() == bytes,
            "Save overwrote factory source");
    require(processor.loadPreset(original).wasOk(), "Reopen source");
    processor.setInputMuted(true);
    listen(2, .1f, 0, 0, 0);
    processor.setInputMuted(false);
    listen(2, .1f, 0, mono, mono);
    require(!state().presetDirty && processor.newPreset() && state().chain.empty() && state().explicitRouting && !state().presetDirty,
            "New retained edits or routing");
    const auto instance = processor.appendToChain(converter::splitId);
    require(instance != 0, "Split a fresh chain");
    listen(2, .24f, -.4f, .24f, .24f);
    const auto revision = state().presetEdits;
    for (double value : {2., 4., 7.})
        processor.setSlotControl(0, converter::splitId, converter::leftGain, value, instance);
    require(state().presetEdits == revision + 3 && state().chain.front().controls.at(converter::leftGain) == 7.
                && state().presetDirty, "Gain edits did not advance the preset revision");
    processor.setSlotControl(0, converter::splitId, converter::leftGain, std::nullopt, instance);
    require(state().chain.front().controls.empty(), "Reset left stale gain overrides");
    processor.newPreset();
    layout.inputBuses.getReference(0) = AudioChannelSet::stereo();
    layout.outputBuses.getReference(0) = AudioChannelSet::mono();
    processor.releaseResources();
    require(processor.setBusesLayout(layout), "Cannot select stereo input and mono output");
    processor.prepareToPlay(48000, 128);
    listen(2, .4f, .2f, .4f, .2f);
    require(processor.appendToChain(converter::sumId) != 0, "Cannot sum before a single output");
    listen(2, .4f, .2f, .3f, .2f);
    processor.newPreset();
    layout.outputBuses.getReference(0) = AudioChannelSet::stereo();
    processor.releaseResources();
    require(processor.setBusesLayout(layout), "Cannot restore stereo output");
    processor.prepareToPlay(48000, 128);

    const auto wave = root.getChildFile("Studio IR.wav");
    writeTestImpulse(wave, 48000);
    processor.importLocalAudio(wave);
    listen(2, .4f, .2f, .4f, .2f);
    const auto localEffects = [&] {
        auto items = state().library;
        std::erase_if(items, [](const auto& item) { return item.type != InstalledEffect::Type::impulse; });
        return items;
    };
    const auto library = localEffects();
    require(library.size() == 1, "Expected one imported impulse");
    const auto ir = library.front().id;
    // At DC the two taps sum to .75, followed by the measured output correction.
    const auto wet = .75f * Decibels::decibelsToGain(static_cast<float>(library.front().levels.fullDb));
    require(wet > .99f && wet < 1.01f, "The imported IR did not receive its default level");
    const auto shared = processor.appendToChain(ir, 0, SlotChannels::right);
    require(shared != 0, "Cannot insert a single-side IR");
    listen(2, .4f, .2f, .4f, .2f * wet);
    require(processor.setSlotChannels(0, shared, SlotChannels::both) && processor.splitSlotChannels(shared),
            "Cannot split shared IR");
    require(state().chain.size() == 2 && state().chain.back().instance != shared, "L/R slot identity lost");
    listen(2, .4f, .2f, .4f * wet, .2f * wet);
    processor.removeFromChain(1, ir, state().chain.back().instance);
    require(processor.setSlotChannels(0, shared, SlotChannels::both) && state().chain.size() == 1
                && state().chain.front().instance == shared, "Rejoining channels lost the shared slot");
    const auto other = root.getChildFile("Other IR.wav");
    writeTestImpulse(other, 44100);
    processor.importLocalAudio(other);
    listen(2, .4f, .2f, .4f * wet, .2f * wet);
    const auto installed = localEffects();
    require(installed.size() == 2, "Second impulse unavailable");
    const auto otherId = installed.front().id == ir ? installed.back().id : installed.front().id;
    require(!processor.replaceEffect(shared, "absent") && !processor.replaceEffect(shared, ir),
            "An absent or unchanged replacement was accepted");
    require(processor.setSlotChannels(0, shared, SlotChannels::left), "Cannot place IR on left");
    processor.setSlotBypassed(0, shared, true);
    const auto replacement = processor.replaceEffect(shared, otherId);
    const auto replaced = state().chain.front();
    require(replacement && replacement != shared && replaced.instance == replacement && replaced.id == otherId &&
                replaced.bypassed && replaced.channels == SlotChannels::left && !processor.replaceEffect(shared, ir),
            "Replacement lost routing, bypass or stale-command protection");
    processor.removeFromChain(0, ir, shared);
    require(state().chain.front().instance == replacement, "A stale removal deleted the replacement");

    processor.newPreset();
    require(processor.appendToChain(converter::splitId, 0, SlotChannels::right) != 0, "Start outer branch");
    require(processor.appendToChain(converter::splitId, state().chain.back().instance, SlotChannels::left) != 0,
            "Nest branch");
    require(processor.appendToChain(ir, state().chain[2].instance, SlotChannels::right) != 0,
            "Insert into nested branch");
    const float nestedRight = .15f + .05f * wet;
    listen(2, .4f, .2f, .4f, nestedRight);
    const auto nested = root.getChildFile("Nested.tonecoilpreset");
    require(processor.savePreset(nested).wasOk() && processor.loadPreset(nested).wasOk(),
            "Nested routing could not be reopened");
    listen(2, .4f, .2f, .4f, nestedRight);
    require(processor.appendToChain(converter::splitId, 0, SlotChannels::left) &&
                processor.appendToChain(ir, state().chain.back().instance, SlotChannels::left),
            "Create another branch");
    const float parallelLeft = .2f * (1.f + wet);
    listen(2, .4f, .2f, parallelLeft, nestedRight);
    require(processor.appendToChain(converter::sumId) && processor.appendToChain(converter::splitId),
            "Convert after nested branches");
    const float merged = .5f * (parallelLeft + nestedRight);
    listen(2, .4f, .2f, merged, merged);
}
