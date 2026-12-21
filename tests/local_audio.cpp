#include "adapters/web/BridgeValues.h"
#include "adapters/web/Command.h"
#include "infrastructure/desktop/PluginProcessor.h"
#include "infrastructure/desktop/presets/PresetXml.h"
#include <juce_cryptography/juce_cryptography.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <numeric>
#include <stdexcept>

namespace {
void check(bool condition,const char* text) { if (!condition) throw std::runtime_error(text); }

struct Workspace {
    juce::File path=juce::File::getSpecialLocation(juce::File::tempDirectory).getChildFile("tonecoil-local-test-"+juce::Uuid().toString());
    ~Workspace() { path.deleteRecursively(); }
};
}

void writeTestImpulse(const juce::File& file, int rate=48000)
{
    auto out=file.createOutputStream();
    check(out!=nullptr,"WAV output");
    out->write("RIFF",4); out->writeInt(40); out->write("WAVEfmt ",8);
    out->writeInt(16); out->writeShort(1); out->writeShort(1); out->writeInt(rate);
    out->writeInt(rate*2); out->writeShort(2); out->writeShort(16);
    out->write("data",4); out->writeInt(4); out->writeShort(16384); out->writeShort(8192);
    out->flush();
}
namespace {
void checkUnpaddedPcm24()
{
    juce::MemoryOutputStream wav;
    wav.write("RIFF",4); wav.writeInt(49); wav.write("WAVEfmt ",8);
    wav.writeInt(16); wav.writeShort(1); wav.writeShort(1); wav.writeInt(48000);
    wav.writeInt(144000); wav.writeShort(3); wav.writeShort(24);
    wav.write("data",4); wav.writeInt(3); wav.writeByte(0); wav.writeByte(0); wav.writeByte(64);
    wav.write("LGWV",4); wav.writeInt(2); wav.writeShort(0);
    auto make = tonecoil::localAudio::factory(wav.getMemoryBlock(), false);
    auto render = make(48000, 32, 1, {});
    float data[32]{1.f}; float* mono[]{data};
    render->process(mono, 1, 32);
    check(std::abs(data[0]-.5f) < 1e-5f, "Unpadded PCM24 metadata changed the impulse");
}

void checkTrueStereo()
{
    juce::MemoryOutputStream wav;
    wav.write("RIFF",4); wav.writeInt(44); wav.write("WAVEfmt ",8);
    wav.writeInt(16); wav.writeShort(1); wav.writeShort(4); wav.writeInt(48000);
    wav.writeInt(384000); wav.writeShort(8); wav.writeShort(16);
    wav.write("data",4); wav.writeInt(8);
    for (short tap : {16384, -8192, 4096, 24576}) wav.writeShort(tap);
    auto make = tonecoil::localAudio::factory(wav.getMemoryBlock(), false);
    auto stereo = make(48000, 32, 2, {});
    float left[64]{}, right[64]{};
    float* pair[]{left, right};
    left[0] = right[1] = 1.f;
    stereo->process(pair, 2, 64);
    check(std::abs(left[0]-.5f)<1e-5f && std::abs(right[0]+.25f)<1e-5f &&
          std::abs(left[1]-.125f)<1e-5f && std::abs(right[1]-.75f)<1e-5f, "True stereo matrix order");
    auto mono = make(48000, 64, 1, {});
    float input[64]{1.f};
    float* single[]{input};
    mono->process(single,1,64);
    check(std::abs(input[0]-.5625f)<1e-5f, "True stereo mono fold-down");

    // Impulse peak and gain must agree with the reported dry alignment. Check
    // the four signal paths with unequal, including single-frame, delivery blocks.
    for (double rate : {8000., 44100., 88200., 96000., 192000., 384000.}) {
        auto render = make(rate, 127, 2, {});
        tonecoil::SlotOptions options;
        render->describe(options);
        check(render->latency() == 0 && options.sourceSampleRate == 48000, "Converted IR latency or source rate");
        constexpr int separation = 1800;
        std::vector<float> l(2*separation), r(2*separation);
        l[0] = 1.f; r[separation] = 1.f;
        for (int i=0, step=0; i<(int)l.size(); ++step) {
            const int n=std::min((int)l.size()-i, std::array{1, 13, 127, 3, 64}[step%5]);
            float* block[]{ l.data()+i, r.data()+i };
            render->process(block,2,n); i+=n;
        }
        const int peak=static_cast<int>(std::max_element(l.begin(),l.begin()+separation) - l.begin());
        check(peak == 0 && std::abs(l[0] - .5f) < 1.e-5f && std::abs(r[0] + .25f) < 1.e-5f
              && std::abs(l[separation] - .125f) < 1.e-5f && std::abs(r[separation] - .75f) < 1.e-5f,
              "Cross-rate stereo IR added a delay or changed its first tap");
        auto sum=[](auto first,auto last){ return std::accumulate(first,last,0.0); };
        check(std::abs(sum(l.begin(),l.begin()+separation)-.5)<.004 && std::abs(sum(r.begin(),r.begin()+separation)+.25)<.004 &&
              std::abs(sum(l.begin()+separation,l.end())-.125)<.004 && std::abs(sum(r.begin()+separation,r.end())-.75)<.004,
              "Cross-rate stereo IR routing or DC gain");
    }
}

void checkImpulseLanes()
{
    using Route = tonecoil::ChannelProcessing;
    constexpr int frames = 510;
    // The final tap follows the first partition and lies in the overlap
    // from a nonzero hop. All later input is silence.
    for (const int paths : {1, 2, 4}) {
        juce::MemoryOutputStream wav;
        const int bytes = frames * paths * 2;
        wav.write("RIFF",4); wav.writeInt(36 + bytes); wav.write("WAVEfmt ",8);
        wav.writeInt(16); wav.writeShort(1); wav.writeShort(static_cast<short>(paths)); wav.writeInt(48000);
        wav.writeInt(96000 * paths); wav.writeShort(static_cast<short>(2 * paths)); wav.writeShort(16);
        wav.write("data",4); wav.writeInt(bytes);
        constexpr std::array<short,4> taps{8192, -4096, 2048, 16384};
        for (int i = 0; i < frames; ++i)
            for (int c = 0; c < paths; ++c)
                wav.writeShort(i == 0 || i == frames - 1 ? taps[c] : 0);
        const auto bytesView = std::make_shared<const juce::MemoryBlock>(wav.getMemoryBlock());
        const float left = paths == 4 ? .3125f : .25f;
        const float right = paths == 4 ? .375f : paths == 2 ? -.125f : .25f;
        for (const int channels : {1, 2}) {
            for (const auto lane : {Route::mono, Route::left, Route::right}) {
                tonecoil::AudioEngine engine;
                std::string error;
                tonecoil::EffectModule ir{.effectId = "local-ir-" + std::string(64, 'c'), .slotNumber = 1,
                    .localFactory = tonecoil::localAudio::factory(bytesView, false, lane), .channelProcessing = lane};
                check(engine.prepare(48000, 64, channels, error) && engine.setChain({ir}, error), "IR lane preparation");
                juce::AudioBuffer<float> data(channels, 64);
                for (int start = 0; start < frames + 384; start += 64) {
                    data.clear();
                    if (start == 0) {
                        data.setSample(0, 3, 1.f);
                        if (channels == 2) data.setSample(1, 3, -.5f);
                    }
                    check(engine.process(data.getArrayOfWritePointers(), channels, 64) == 0, "IR lane processing");
                    for (int i = 0; i < 64; ++i) {
                        const float pulse = start + i == 3 ? 1.f : 0.f;
                        const float wet = start + i == frames + 2 ? 1.f : pulse;
                        const float mono = paths == 4 ? .5f * (left + right) : left;
                        const float l = channels == 1 ? mono * wet : lane == Route::right ? pulse : left * wet;
                        const float r = lane == Route::mono ? l : -.5f * (lane == Route::left ? pulse : right * wet);
                        check(std::abs(data.getSample(0, i) - l) < 1.e-5f &&
                              (channels == 1 || std::abs(data.getSample(1, i) - r) < 1.e-5f),
                              "An IR lane used the wrong kernel, changed its dry neighbour or lost its tail");
                    }
                }
            }
        }
    }
}

void checkConvertedReflections()
{
    // Four different arrivals isolate kernel order, rate conversion, and
    // signed gain. The two paths on the left sum to zero at DC.
    constexpr int rate = 44100, frames = 1764;
    constexpr std::array<short, 4> taps{16384, -8192, -16384, 4096};
    juce::MemoryOutputStream wav;
    wav.write("RIFF",4); wav.writeInt(36 + frames * 8); wav.write("WAVEfmt ",8);
    wav.writeInt(16); wav.writeShort(1); wav.writeShort(4); wav.writeInt(rate);
    wav.writeInt(rate * 8); wav.writeShort(8); wav.writeShort(16);
    wav.write("data",4); wav.writeInt(frames * 8);
    for (int i = 0; i < frames; ++i)
        for (int c = 0; c < 4; ++c) wav.writeShort(i == c * 441 ? taps[c] : 0);
    const auto make = tonecoil::localAudio::factory(wav.getMemoryBlock(), false);
    for (const double host : {8000., 44100.5, 48000., 96000., 384000.}) {
        auto render = make(host, 127, 2, {});
        const int length = static_cast<int>(std::ceil(host * frames / rate));
        check(render->latency() == 0 && std::abs(render->tail() * host - length) < 1.e-6,
              "Incorrect duration for converted reflections");
        juce::AudioBuffer<float> audio(2, length);
        audio.clear();
        audio.setSample(0, 0, 1.f);
        audio.setSample(1, 0, 1.f);
        render->process(audio.getArrayOfWritePointers(), 2, length);
        for (int c = 0; c < 4; ++c) {
            const auto* samples = audio.getReadPointer(c % 2);
            const auto expected = static_cast<int>(std::lround(host * c / 100.));
            const int radius = static_cast<int>(host * .005);
            const auto* first = samples + std::max(0, expected - radius);
            const auto* last = samples + expected + radius;
            const auto* peak = std::max_element(first, last, [](float a, float b){ return std::abs(a) < std::abs(b); });
            check(peak - samples == expected && std::abs(std::accumulate(first, last, 0.) - taps[c] / 32768.) < 1.e-4,
                  "Resampling changed a reflection's arrival, gain or stereo path");
        }
    }

    // A small 8 kHz source can exceed the processing budget after upsampling.
    constexpr int large = 60 * 8000;
    juce::MemoryOutputStream low;
    low.write("RIFF",4); low.writeInt(36 + large * 2); low.write("WAVEfmt ",8);
    low.writeInt(16); low.writeShort(1); low.writeShort(1); low.writeInt(8000);
    low.writeInt(16000); low.writeShort(2); low.writeShort(16);
    low.write("data",4); low.writeInt(large * 2);
    low.writeShort(16384);
    low.writeRepeatedByte(0, (large - 1) * 2);
    const auto longIr = tonecoil::localAudio::factory(low.getMemoryBlock(), false);
    bool rejected = false;
    try { (void)longIr(384000, 256, 2, {}); }
    catch (const std::runtime_error& e) { rejected = juce::String(e.what()).contains("memory"); }
    check(rejected, "Upsampled IR exceeded the graph budget");
}

void renderImpulse(tonecoil::PluginProcessor& p, float scale)
{
    p.setNonRealtime(true);
    p.prepareToPlay(48000,64);
    juce::AudioBuffer<float> audio(2,64);
    audio.clear(); audio.setSample(0,0,1.f); audio.setSample(1,0,-.5f);
    juce::MidiBuffer midi;
    p.processBlock(audio,midi);
    check(std::abs(audio.getSample(0,0)-.5f*scale)<1e-5 && std::abs(audio.getSample(0,1)-.25f*scale)<1e-5
        && std::abs(audio.getSample(1,0)+.25f*scale)<1e-5,"IR convolution or stereo independence");
}

void checkSmallImpulseBlocks()
{
    // Put signed reflections on either side of the partition boundaries
    // and at the final tap. Stagger the inputs to catch swapped stereo paths.
    for (const int frames : {9600, 65536, 65537}) {
        juce::MemoryOutputStream wav;
        wav.write("RIFF",4); wav.writeInt(36 + frames * 8); wav.write("WAVEfmt ",8);
        wav.writeInt(16); wav.writeShort(1); wav.writeShort(4); wav.writeInt(48000);
        wav.writeInt(384000); wav.writeShort(8); wav.writeShort(16);
        wav.write("data",4); wav.writeInt(frames * 8);
        const auto tap = [frames](int i) {
            if (i == frames - 1 || i == 0) return 4096;
            if (i == 63 || i == 511 || i == 4095) return -2048;
            if (i == 64 || i == 512 || i == 4096) return 3072;
            return 0;
        };
        for (int i = 0; i < frames; ++i)
            for (int c = 1; c <= 4; ++c) wav.writeShort(static_cast<short>(tap(i) * c));
        auto render = tonecoil::localAudio::factory(wav.getMemoryBlock(), false)(48000, 8, 2, {});
        check(render->latency() == 0, "Small blocks delayed the direct path");
        juce::AudioBuffer<float> audio(2, 8);
        for (int start = 0; start < frames + 32;) {
            const int n = start % 3 == 0 ? 8 : 7;
            audio.clear();
            if (start == 0) {
                audio.setSample(0, 0, 1.f);
                audio.setSample(1, 3, 1.f);
            }
            render->process(audio.getArrayOfWritePointers(), 2, n);
            for (int i = 0; i < n; ++i) {
                for (int c = 0; c < 2; ++c) {
                    const auto expected = ((c + 1) * tap(start + i) + (c + 3) * tap(start + i - 3)) / 32768.f;
                    check(std::abs(audio.getSample(c, i) - expected) < 1.e-5f, "Lost or shifted a small-block IR tap");
                }
            }
            start += n;
        }
        for (int i = 0; i < 600; ++i) {
            audio.clear();
            render->process(audio.getArrayOfWritePointers(), 2, 8);
        }
        check(audio.getMagnitude(0, 8) < 1.e-6f, "IR did not settle");
        audio.clear();
        audio.setSample(0, 2, .0001f);
        render->process(audio.getArrayOfWritePointers(), 2, 8);
        check(std::abs(audio.getSample(0, 2) - .0000125f) < 1.e-9f, "IR missed the first quiet note after silence");
    }
}

void checkLongImpulse(const juce::File& root)
{
    const auto file = root.getChildFile("Delayed.wav");
    constexpr int rate = 48000, frames = 12 * rate;
    {
        auto out = file.createOutputStream();
        check(out != nullptr, "Cannot write long impulse");
        out->write("RIFF",4); out->writeInt(36 + frames * 2); out->write("WAVEfmt ",8);
        out->writeInt(16); out->writeShort(1); out->writeShort(1); out->writeInt(rate);
        out->writeInt(rate * 2); out->writeShort(2); out->writeShort(16);
        out->write("data",4); out->writeInt(frames * 2);
        out->writeRepeatedByte(0, (frames - 1) * 2);
        out->writeShort(16384);
    }
    tonecoil::localAudio::Store store(root.getChildFile("Long"));
    juce::String id;
    check(store.import(file, nullptr, &id).wasOk(), "Long impulse was rejected");
    const auto items = store.list();
    check(items.size() == 1 && items.front().impulse && items.front().impulse->seconds == 12.
          && items.front().impulse->peaks.back() == 255, "Truncated IR display");
    check(std::abs(items.front().levels.fullDb - 6.02) < .15, "Calibration missed the delayed signal");
    auto render = store.resolve(id)(rate, 256, 1, {});
    check(render && render->tail() == 12., "Incorrect long impulse duration");
    std::array<float, 256> audio{};
    float* channel[]{audio.data()};
    for (int i = 0; i < frames; i += 256) {
        audio.fill(0.f);
        if (i == 0) audio[0] = 1.f;
        render->process(channel, 1, 256);
    }
    check(std::abs(audio.back() - .5f) < 1.e-5, "Last IR tap was truncated");
    for (const int host : {44100, 96000}) {
        auto converted = store.resolve(id)(host, 256, 1, {});
        check(converted->latency() == 0 && converted->tail() == 12., "Converted long IR changed length");
        double sum = 0.;
        int peak = 0;
        float magnitude = 0.f;
        for (int start = 0; start < 12 * host; start += 256) {
            audio.fill(0.f);
            if (start == 0) audio[0] = 1.f;
            const int n = std::min(256, 12 * host - start);
            converted->process(channel, 1, n);
            for (int i = 0; i < n; ++i) {
                sum += audio[i];
                if (std::abs(audio[i]) > magnitude) {
                    magnitude = std::abs(audio[i]);
                    peak = start + i;
                }
            }
        }
        check(peak == std::lround((frames - 1.) * host / rate) && std::abs(sum - .5) < 1.e-4,
              "Resampling moved or attenuated the last long IR tap");
    }
}

void checkNamControls(const juce::String& nam, const juce::String& ir)
{
    const auto accepts = [](const juce::String& id, const char* key, double value, bool choice = false) {
        juce::XmlElement session("ToneCoil");
        session.setAttribute("schema", 8);
        auto* slot = session.createNewChildElement("Effect");
        slot->setAttribute("id", id);
        if (key) {
            auto* control = slot->createNewChildElement(choice ? "Choice" : "Control");
            control->setAttribute("key", key);
            if (choice) control->setAttribute("index", static_cast<int>(value));
            else control->setAttribute("value", value);
        }
        bool routing = false;
        tonecoil::SessionChain result;
        return tonecoil::presetDetail::readSession(&session, result, routing).wasOk();
    };
    check(accepts(nam, nullptr, 0.) && accepts(nam, "output_db", -60.) && accepts(nam, "output_db", 12.),
          "Old NAM preset or output limits rejected");
    check(accepts(nam, "match_db", -6.) && accepts(ir, "match_db", 6.) && accepts(ir, nullptr, 0.)
          && !accepts(ir, "lite_match_db", 0.) && !accepts(nam, "match_db", 37.)
          && !accepts(ir, "match_db", -91.), "Invalid level match limits");
    check(!accepts(nam, "output_db", -60.1) && !accepts(nam, "output_db", 12.1)
          && !accepts(nam, "unknown", 0.) && accepts(ir, "output_db", -6.) && !accepts(ir, "output_db", 12.1),
          "Invalid local audio parameter accepted");
    check(!accepts(nam, "nam_mode", 2, true) && !accepts(nam, "unknown", 1, true)
          && !accepts(ir, "nam_mode", 1, true), "Invalid local audio choice accepted");
}

void checkAudioFilters()
{
    using namespace tonecoil::web;
    const auto picker = [](const juce::var& message, std::string_view title, std::string_view wildcard) {
        const auto cmd = parseCommand(message);
        check(cmd && cmd->action == Command::audio && cmd->audio.title == title && cmd->audio.wildcard == wildcard,
              "Incorrect local audio chooser");
    };
    picker(object({{"action", "audio"}}), "host.chooseAudio", "*.nam;*.wav");
    picker(object({{"action", "audio"}, {"format", "nam"}}), "host.chooseNam", "*.nam");
    picker(object({{"action", "audio"}, {"format", "wav"}}), "host.chooseIr", "*.wav");
    for (const auto& format : {juce::var{}, juce::var{42}, juce::var{"*"}, juce::var{"mp3"}})
        check(!parseCommand(object({{"action", "audio"}, {"format", format}})), "Invalid audio format accepted");
}

void checkImportBatches(const juce::File& library, const juce::File& nam, const juce::File& wave, const juce::File& invalid)
{
    tonecoil::PluginProcessor processor(tonecoil::PackageLibrary{library});
    processor.setNonRealtime(true);
    processor.prepareToPlay(48000, 64);
    const auto expect = [&](std::uint64_t namBatch, std::uint64_t irBatch) {
        juce::MidiBuffer midi;
        juce::AudioBuffer<float> audio(2, 64);
        audio.clear();
        processor.processBlock(audio, midi);
        tonecoil::PanelState state;
        processor.readPanelState(state);
        int local = 0;
        for (const auto& entry : state.library) {
            const bool model = entry.id.startsWith("local-nam-");
            const bool impulse = entry.id.startsWith("local-ir-");
            if (model || impulse) ++local;
            check(entry.importedAt == (model ? namBatch : impulse ? irBatch : 0), "Incorrect import batch");
        }
        check(local == 2 && state.chain.empty(), "Import duplicated a module or changed the chain");
    };
    processor.importLocalAudio(juce::Array<juce::File>{nam, wave, invalid});
    expect(1, 1);
    processor.importLocalAudio(nam);
    expect(2, 1);
    processor.importLocalAudio(invalid);
    expect(2, 1);
    processor.importLocalAudio(juce::Array<juce::File>{});
    processor.refreshLibrary();
    expect(2, 1);
}

void checkNamOutput(tonecoil::PluginProcessor& p, const juce::String& id, const juce::File& preset)
{
    tonecoil::PanelState panel;
    p.readPanelState(panel);
    check(panel.options.size() == 1 && panel.options.front().controls.size() == 1, "Missing local NAM control");
    const auto& spec = panel.options.front().controls.front();
    check(spec.id == "output_db" && spec.live && spec.minimum == -60. && spec.maximum == 12.
          && spec.unit == "dB" && spec.value == 0. && spec.step == .1, "Wrong NAM output range");
    const auto instance = panel.chain.front().instance;
    juce::MidiBuffer midi;
    juce::AudioBuffer<float> audio(2, 64);
    const auto play = [&] {
        audio.clear();
        audio.setSample(1, 0, -.5f);
        p.processBlock(audio, midi);
        check(audio.getSample(1, 0) == -.5f, "NAM level changed the dry lane");
    };

    p.setSlotControl(0, id, "output_db", -12., instance);
    const float matched = juce::Decibels::decibelsToGain(-24.f);
    const float quiet = matched * juce::Decibels::decibelsToGain(-12.f);
    float previous = matched;
    for (int block = 0; block < 4; ++block) {
        play();
        for (int i = 0; i < 64; ++i) {
            const auto sample = audio.getSample(0, i);
            check(sample <= previous + 1.e-5f && previous - sample < .001f, "NAM output jumped or reversed");
            previous = sample;
        }
    }
    check(std::abs(previous - quiet) < 1.e-5f, "NAM output did not reach the requested level");
    check(p.savePreset(preset).wasOk(), "Save NAM output");
    juce::MemoryBlock state;
    p.getStateInformation(state);
    p.setSlotControl(0, id, "output_db", std::nullopt, instance);
    play();
    check(audio.getSample(0, 0) < quiet + .001f && audio.getSample(0, 63) > quiet, "NAM reset did not ramp");
    for (int i = 0; i < 3; ++i) play();
    p.readPanelState(panel);
    check(!panel.chain.front().controls.contains("output_db") && panel.chain.front().controls.contains("match_db")
          && std::abs(audio.getSample(0, 63) - matched) < 1.e-5f, "NAM reset did not restore the measured level");
    check(p.loadPreset(preset).wasOk(), "Reopen NAM preset");
    play();
    check(std::abs(audio.getSample(0, 0) - quiet) < 1.e-5f, "NAM preset started at the wrong level");
    p.newPreset();
    p.setStateInformation(state.getData(), static_cast<int>(state.getSize()));
    play();
    check(std::abs(audio.getSample(0, 0) - quiet) < 1.e-5f, "DAW state lost the NAM output");
}
}

void checkLocalAudio(const juce::File& reference)
{
    checkAudioFilters();
    checkTrueStereo();
    checkImpulseLanes();
    checkConvertedReflections();
    checkSmallImpulseBlocks();
    checkUnpaddedPcm24();
    Workspace work;
    check(work.path.createDirectory().wasOk(),"Temporary directory");
    checkLongImpulse(work.path);
    const auto wave=work.path.getChildFile("My cabinet.wav");
    const auto nam=work.path.getChildFile("My capture.nam");
    const auto invalid=work.path.getChildFile("Invalid.nam");
    writeTestImpulse(wave);
    auto truncated=work.path.getChildFile("truncated.wav");
    check(truncated.replaceWithData("RIFF\xff\xff\xff\x7fWAVE",12),"Truncated WAV write");
    check(nam.replaceWithText(R"({"version":"0.5.4","architecture":"LSTM","config":{"input_size":1,"hidden_size":1,"num_layers":1},"weights":[0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0.125],"sample_rate":48000})"),"NAM write");
    check(invalid.replaceWithText(R"({"version":"0.5.4","architecture":"LSTM","config":{"input_size":1,"hidden_size":64,"num_layers":4},"weights":[]})"),"Invalid NAM write");
    tonecoil::localAudio::Store assets(work.path.getChildFile("LocalAudio"));
    check(assets.import(truncated).failed(),"Accepted truncated WAV");
    check(assets.import(invalid).failed(),"Accepted invalid NAM");
    auto other=juce::Result::fail("Concurrent import did not run");
    std::thread parallel([&]{other=assets.import(wave);});
    auto first=assets.import(wave);
    parallel.join();
    check(first.wasOk() && other.wasOk() && assets.import(wave).wasOk(),"Concurrent IR import");
    checkImportBatches(work.path.getChildFile("Library"), nam, wave, invalid);
    check(assets.import(nam).wasOk() && assets.import(reference).wasOk(),"NAM import");
    const auto items=assets.list();
    check(items.size()==3,"Import duplicate");
    check(nam.deleteFile() && wave.deleteFile(),"Original removal");
    juce::String irId, constantNamId, otherNamId;
    float irScale = 0.f;
    for (const auto& asset:items) {
        auto factory=assets.resolve(asset.id);
        check(static_cast<bool>(factory),"Resolve snapshot");
        if(asset.id.startsWith("local-ir-")) {
            irId=asset.id;
            irScale = juce::Decibels::decibelsToGain(static_cast<float>(asset.levels.fullDb));
            check(!asset.levels.dual && irScale > 1.33f && irScale < 1.35f, "IR level not measured on import");
            check(asset.impulse && asset.impulse->channels == 1 && asset.impulse->seconds == 2. / 48000.
                  && std::ranges::max(asset.impulse->peaks) == 255, "Missing IR thumbnail");
            continue;
        }
        auto render=factory(48000,64,2,{});
        for (double rate : {44100., 96000.}) {
            auto converted=factory(rate,17,2,{});
            tonecoil::SlotOptions options;
            converted->describe(options);
            check(options.choices.empty(), "A plain NAM advertised a model switch");
            check(options.sourceSampleRate==48000 && converted->latency()>0,"Native NAM rate or latency missing");
            float a[1024]{},b[1024]{};
            float* audio[]{a,b};
            converted->process(audio,2,1024);
            check(std::isfinite(a[1023]) && std::isfinite(b[1023]),"Invalid resampled NAM output");
            if (asset.name.contains("My capture"))
                check(std::abs(a[1023]-.125f)<.0001 && std::abs(b[1023]-.125f)<.0001,"NAM level changed at project rate");
        }
        float a[64]{},b[64]{};
        a[0]=.7f; b[0]=-.7f;
        float* channels[]{a,b};
        render->process(channels,2,64);
        check(std::isfinite(a[0]) && std::abs(a[0]-.7f)>.001,"No NAM inference");
        if(asset.name.contains("My capture")) {
            constantNamId=asset.id;
            check(!asset.levels.dual && std::abs(asset.levels.fullDb + 24. + 20. * std::log10(.125)) < 1.e-4,
                  "The measured NAM output does not match the constant reference");
            check(std::abs(a[0]-.125f)<1.e-5 && std::abs(b[63]-.125f)<1.e-5,"LSTM reference amplitude");
        } else {
            otherNamId = asset.id;
            juce::AudioBuffer<float> pause(2, 64);
            for (int i = 0; i < 320; ++i) {
                pause.clear();
                pause.setSample(1, 0, -.7f);
                render->process(pause.getArrayOfWritePointers(), 2, 64);
            }
            const float idle = pause.getSample(0, 63);
            pause.clear();
            pause.setSample(0, 0, .7f);
            render->process(pause.getArrayOfWritePointers(), 2, 64);
            for (int i = 0; i < 64; ++i)
                check(std::abs(pause.getSample(0, i) - a[i]) < 1.e-5f, "WaveNet changed after a silent input");
            check(std::isfinite(idle), "WaveNet returned a non-finite idle level");
        }
    }
    const auto root=work.path.getChildFile("Library");
    const auto saved=work.path.getChildFile("Local.tonecoilpreset");
    juce::MemoryBlock state;
    {
        tonecoil::PluginProcessor p(tonecoil::PackageLibrary{root}, tonecoil::PluginProcessor::InputMode::stereoSource);
        p.refreshLibrary();
        p.setNonRealtime(true); p.prepareToPlay(48000,64);
        juce::AudioBuffer<float> blank(2,64); blank.clear(); juce::MidiBuffer midi; p.processBlock(blank,midi);
        check(p.appendToChain(irId)!=0,"Add private IR to normal chain");
        renderImpulse(p, irScale);
        check(p.savePreset(saved).wasOk(),"Preset write");
        p.getStateInformation(state);
    }
    {
        tonecoil::PluginProcessor p(tonecoil::PackageLibrary{root}, tonecoil::PluginProcessor::InputMode::stereoSource);
        check(p.loadPreset(saved).wasOk(),"Preset with local identifier");
        renderImpulse(p, irScale);
        tonecoil::PanelState current;
        p.readPanelState(current);
        check(current.options.front().controls.size() == 1 && current.options.front().controls.front().live
              && current.options.front().controls.front().id == "output_db", "IR volume is unavailable");
        const auto instance = current.chain.front().instance;
        p.setSlotControl(0, irId, "output_db", -6., instance);
        const auto quieter = work.path.getChildFile("Quiet.tcpr");
        check(p.savePreset(quieter).wasOk() && p.loadPreset(quieter).wasOk(), "Cannot recall IR volume");
        renderImpulse(p, irScale * juce::Decibels::decibelsToGain(-6.f));
        p.readPanelState(current);
        p.setSlotControl(0, irId, "output_db", std::nullopt, current.chain.front().instance);
        p.readPanelState(current);
        check(!current.chain.front().controls.contains("output_db") && current.chain.front().controls.contains("match_db"),
              "Resetting IR volume erased its measured level");
    }
    {
        tonecoil::PluginProcessor p(tonecoil::PackageLibrary{root}, tonecoil::PluginProcessor::InputMode::stereoSource);
        p.setStateInformation(state.getData(),static_cast<int>(state.getSize()));
        p.refreshLibrary();  // The editor scans the catalog before offering new modules.
        renderImpulse(p, irScale);
        tonecoil::PanelState panel;
        p.readPanelState(panel);
        check(p.setSlotChannels(0,panel.chain.front().instance,tonecoil::SlotChannels::right),"Select right IR lane");
        juce::AudioBuffer<float> audio(2,64);
        juce::MidiBuffer midi;
        audio.clear(); audio.setSample(0,0,.75f); audio.setSample(1,0,-.5f);
        p.processBlock(audio,midi);
        check(audio.getSample(0,0)==.75f && audio.getSample(0,1)==0
              && std::abs(audio.getSample(1,0)+.25f*irScale)<1.e-5,"Local IR leaked into the other channel");
        p.newPreset();
        check(p.appendToChain(constantNamId,0,tonecoil::SlotChannels::left)!=0,"Add local NAM to the left lane");
        audio.clear(); audio.setSample(1,0,-.5f);
        p.processBlock(audio,midi);
        check(std::abs(audio.getSample(0,0)-juce::Decibels::decibelsToGain(-24.f))<1.e-5 && audio.getSample(1,0)==-.5f
              && audio.getSample(1,1)==0,"Local model leaked into the other channel");
        checkNamControls(constantNamId, irId);
        checkNamOutput(p, constantNamId, work.path.getChildFile("Capture.tonecoilpreset"));
        tonecoil::PanelState current;
        p.readPanelState(current);
        const auto swapped = p.replaceEffect(current.chain.front().instance, otherNamId);
        p.readPanelState(current);
        check(swapped && current.chain.front().controls.at("output_db") == -12., "NAM swap lost the output level");
        check(p.replaceEffect(swapped, irId) != 0, "Replace NAM with IR");
        p.readPanelState(current);
        const auto& cabinet = current.chain.front().controls;
        check(cabinet.size() == 1 && std::abs(juce::Decibels::decibelsToGain(cabinet.at("match_db")) - irScale) < 1.e-5,
              "Replacing the NAM did not use the cabinet measurement");
    }
    auto stored=work.path.getChildFile("LocalAudio").getChildFile(irId).getChildFile("impulse.wav");
    check(stored.replaceWithText("changed") && !assets.resolve(irId),"Hash mismatch");
    writeTestImpulse(wave);
    check(assets.import(wave).wasOk() && assets.resolve(irId),"Restore original IR by re-import");
}

void checkNamContainer(const juce::File& file)
{
    auto doc = juce::JSON::parse(file.loadFileAsString());
    auto variants = doc["config"]["submodels"].getArray();
    check(variants && variants->size() >= 2, "Reference container needs multiple networks");
    const auto full = juce::JSON::toString(variants->getLast()["model"], true, 20);
    const auto lite = juce::JSON::toString(variants->getFirst()["model"], true, 20);
    std::vector<float> input(4096);
    for (size_t i = 0; i < input.size(); ++i) input[i] = .12f * std::sin(static_cast<float>(i) * .047f);
    const auto reference = [&](const juce::String& network) {
        auto make = tonecoil::localAudio::factory(juce::MemoryBlock(network.toRawUTF8(), network.getNumBytesAsUTF8()), true);
        auto render = make(48000, 64, 1, {});
        auto samples = input;
        for (size_t i = 0; i < samples.size(); i += 64) {
            float* mono[]{samples.data() + i};
            render->process(mono, 1, 64);
        }
        return samples;
    };
    const auto standard = reference(full);
    const auto reduced = reference(lite);
    check(standard != reduced, "Test networks need distinct outputs");

    Workspace work;
    check(work.path.createDirectory().wasOk(), "Missing NAM test folder");
    const auto single = work.path.getChildFile("Solo.nam");
    check(single.replaceWithText(full), "Save a single network");
    tonecoil::localAudio::Store assets(work.path.getChildFile("LocalAudio"));
    juce::String id, singleId;
    check(assets.import(file, nullptr, &id).wasOk() && assets.import(single, nullptr, &singleId).wasOk(),
          "Import NAM container and single network");
    tonecoil::PluginProcessor processor(tonecoil::PackageLibrary{work.path.getChildFile("Library")});
    processor.setNonRealtime(true);
    processor.prepareToPlay(48000, 64);
    processor.refreshLibrary();
    tonecoil::PanelState state;
    juce::AudioBuffer<float> audio(2, 64);
    juce::MidiBuffer midi;
    audio.clear();
    processor.processBlock(audio, midi);
    const auto slot = processor.appendToChain(id);
    check(slot != 0, "Add NAM container");
    const auto compare = [&](const std::vector<float>& expected, float gain, const char* message) {
        for (size_t i = 0; i < input.size(); i += 64) {
            audio.copyFrom(0, 0, input.data() + i, 64);
            processor.processBlock(audio, midi);
            for (int frame = 0; frame < 64; ++frame)
                check(std::abs(audio.getSample(0, frame) - expected[i + frame] * gain) < 1.e-6f, message);
        }
        processor.readPanelState(state);
        check(state.audioWarnings.empty() && state.options.size() == 1 && state.chain.size() == 1, "NAM graph unavailable");
    };
    const auto listed = assets.list();
    const auto item = std::ranges::find(listed, id, &tonecoil::InstalledEffect::id);
    check(item != listed.end() && item->levels.dual, "Missing container levels");
    const float fullMatch = juce::Decibels::decibelsToGain(static_cast<float>(item->levels.fullDb));
    const float liteMatch = juce::Decibels::decibelsToGain(static_cast<float>(item->levels.liteDb));
    compare(standard, fullMatch, "Container did not default to the full model");
    check(state.options.front().choices.size() == 1, "Missing NAM mode");
    const auto& choice = state.options.front().choices.front();
    const bool a2 = file.getFileNameWithoutExtension() == "A2";
    check(item->namFormat == (a2 ? "A2" : "Full/Lite"), "Wrong NAM library badge");
    check(choice.id == "nam_mode" && choice.defaultIndex == 0 && choice.items && choice.items->size() == 2
          && choice.items->front() == (a2 ? "A2" : "Full") && choice.items->back() == (a2 ? "A2 Lite" : "Lite"),
          "Incorrect NAM modes");

    const float gain = juce::Decibels::decibelsToGain(-6.f);
    processor.setSlotControl(0, id, "output_db", -6., slot);
    processor.setSlotChoice(0, id, "nam_mode", 1, slot);
    compare(reduced, gain * liteMatch, "Lite did not render the first model with the saved output");
    const auto preset = work.path.getChildFile("Lite.tcpr");
    check(processor.savePreset(preset).wasOk(), "Save Lite preset");
    juce::MemoryBlock project;
    processor.getStateInformation(project);
    processor.setSlotBypassed(0, slot, true);
    processor.setSlotChoice(0, id, "nam_mode", 0, slot);
    compare(input, 1.f, "Switching back to full changed bypass");
    check(state.chain.front().values.empty() && state.chain.front().controls.at("output_db") == -6.,
          "Full mode left a choice behind or reset the output");
    check(processor.loadPreset(preset).wasOk(), "Load Lite preset");
    compare(reduced, gain * liteMatch, "Lite preset lost its sound");
    const auto swapped = processor.replaceEffect(state.chain.front().instance, singleId);
    check(swapped != 0, "Replace Lite model");
    compare(standard, gain * fullMatch, "Replacing a container changed output or kept Lite mode");
    check(state.options.front().choices.empty() && state.chain.front().values.empty(), "Plain model exposed Lite");
    processor.setSlotChoice(0, singleId, "nam_mode", 1, swapped);
    processor.readPanelState(state);
    check(state.chain.front().values.empty(), "Plain model accepted Lite");
    check(processor.replaceEffect(swapped, id) != 0, "Replace plain model with a container");
    compare(standard, gain * fullMatch, "New container inherited Lite");
    processor.setStateInformation(project.getData(), static_cast<int>(project.getSize()));
    compare(reduced, gain * liteMatch, "DAW state lost Lite mode or level");

    variants->getFirst()["model"].getDynamicObject()->setProperty("weights", juce::var(juce::Array<juce::var>{}));
    const auto damaged = juce::JSON::toString(doc, true, 20);
    check(tonecoil::localAudio::validate(juce::MemoryBlock(damaged.toRawUTF8(), damaged.getNumBytesAsUTF8()), true).failed(),
          "Accepted a container with a damaged submodel");
}
