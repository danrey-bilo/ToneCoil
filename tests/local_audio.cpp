#include "infrastructure/desktop/PluginProcessor.h"
#include <juce_cryptography/juce_cryptography.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <numeric>
#include <stdexcept>

namespace {
void check(bool condition,const char* text) { if (!condition) throw std::runtime_error(text); }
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
    auto render = make(48000, 32, 1);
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
    auto stereo = make(48000, 32, 2);
    float left[64]{}, right[64]{};
    float* pair[]{left, right};
    left[0] = right[1] = 1.f;
    stereo->process(pair, 2, 64);
    check(std::abs(left[0]-.5f)<1e-5f && std::abs(right[0]+.25f)<1e-5f &&
          std::abs(left[1]-.125f)<1e-5f && std::abs(right[1]-.75f)<1e-5f, "True stereo matrix order");
    auto mono = make(48000, 64, 1);
    float input[64]{1.f};
    float* single[]{input};
    mono->process(single,1,64);
    check(std::abs(input[0]-.5625f)<1e-5f, "True stereo mono fold-down");

    // Impulse peak and gain must agree with the reported dry alignment. Check
    // the four signal paths with unequal, including single-frame, delivery blocks.
    for (double rate : {8000., 44100., 88200., 96000., 192000., 384000.}) {
        auto render = make(rate, 127, 2);
        const auto delay = render->latency();
        check(delay > 0 && delay < 1500,"Converted IR latency");
        constexpr int separation = 1800;
        std::vector<float> l(2*separation), r(2*separation);
        l[0] = 1.f; r[separation] = 1.f;
        for (int i=0, step=0; i<(int)l.size(); ++step) {
            const int n=std::min((int)l.size()-i, std::array{1, 13, 127, 3, 64}[step%5]);
            float* block[]{ l.data()+i, r.data()+i };
            render->process(block,2,n); i+=n;
        }
        const int peak=static_cast<int>(std::max_element(l.begin(),l.begin()+separation) - l.begin());
        check(std::abs(peak-delay)<=1, "Converted IR peak disagrees with reported latency");
        auto sum=[](auto first,auto last){ return std::accumulate(first,last,0.0); };
        check(std::abs(sum(l.begin(),l.begin()+separation)-.5)<.004 && std::abs(sum(r.begin(),r.begin()+separation)+.25)<.004 &&
              std::abs(sum(l.begin()+separation,l.end())-.125)<.004 && std::abs(sum(r.begin()+separation,r.end())-.75)<.004,
              "Cross-rate stereo IR routing or DC gain");
    }
}

void renderImpulse(tonecoil::PluginProcessor& p)
{
    p.setNonRealtime(true);
    p.prepareToPlay(48000,64);
    juce::AudioBuffer<float> audio(2,64);
    audio.clear(); audio.setSample(0,0,1.f); audio.setSample(1,0,-.5f);
    juce::MidiBuffer midi;
    p.processBlock(audio,midi);
    check(std::abs(audio.getSample(0,0)-.5f)<1e-5 && std::abs(audio.getSample(0,1)-.25f)<1e-5
        && std::abs(audio.getSample(1,0)+.25f)<1e-5,"IR convolution or stereo independence");
}
}

void checkLocalAudio(const juce::File& reference)
{
    checkTrueStereo();
    checkUnpaddedPcm24();
    struct Workspace {
        juce::File path=juce::File::getSpecialLocation(juce::File::tempDirectory).getChildFile("tonecoil-local-test-"+juce::Uuid().toString());
        ~Workspace() { path.deleteRecursively(); }
    } work;
    check(work.path.createDirectory().wasOk(),"Temporary directory");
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
    check(assets.import(nam).wasOk() && assets.import(reference).wasOk(),"NAM import");
    const auto items=assets.list();
    check(items.size()==3,"Import duplicate");
    check(nam.deleteFile() && wave.deleteFile(),"Original removal");
    juce::String irId, constantNamId;
    for (const auto& asset:items) {
        auto factory=assets.resolve(asset.id);
        check(static_cast<bool>(factory),"Resolve snapshot");
        if(asset.id.startsWith("local-ir-")) { irId=asset.id; continue; }
        auto render=factory(48000,64,2);
        for (double rate : {44100., 96000.}) {
            auto converted=factory(rate,17,2);
            tonecoil::SlotOptions options;
            converted->describe(options);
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
            check(std::abs(a[0]-.125f)<1.e-5 && std::abs(b[63]-.125f)<1.e-5,"LSTM reference amplitude");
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
        renderImpulse(p);
        check(p.savePreset(saved).wasOk(),"Preset write");
        p.getStateInformation(state);
    }
    {
        tonecoil::PluginProcessor p(tonecoil::PackageLibrary{root}, tonecoil::PluginProcessor::InputMode::stereoSource);
        check(p.loadPreset(saved).wasOk(),"Preset with local identifier");
        renderImpulse(p);
    }
    {
        tonecoil::PluginProcessor p(tonecoil::PackageLibrary{root}, tonecoil::PluginProcessor::InputMode::stereoSource);
        p.setStateInformation(state.getData(),static_cast<int>(state.getSize()));
        p.refreshLibrary();  // The editor scans the catalog before offering new modules.
        renderImpulse(p);
        tonecoil::PanelState panel;
        p.readPanelState(panel);
        check(p.setSlotChannels(0,panel.chain.front().instance,tonecoil::SlotChannels::right),"Select right IR lane");
        juce::AudioBuffer<float> audio(2,64);
        juce::MidiBuffer midi;
        audio.clear(); audio.setSample(0,0,.75f); audio.setSample(1,0,-.5f);
        p.processBlock(audio,midi);
        check(audio.getSample(0,0)==.75f && audio.getSample(0,1)==0
              && std::abs(audio.getSample(1,0)+.25f)<1.e-5,"Local IR leaked into the other channel");
        p.newPreset();
        check(p.appendToChain(constantNamId,0,tonecoil::SlotChannels::left)!=0,"Add local NAM to the left lane");
        audio.clear(); audio.setSample(1,0,-.5f);
        p.processBlock(audio,midi);
        check(std::abs(audio.getSample(0,0)-.125f)<1.e-5 && audio.getSample(1,0)==-.5f
              && audio.getSample(1,1)==0,"Local model leaked into the other channel");
    }
    auto stored=work.path.getChildFile("LocalAudio").getChildFile(irId).getChildFile("impulse.wav");
    check(stored.replaceWithText("changed") && !assets.resolve(irId),"Hash mismatch");
    writeTestImpulse(wave);
    check(assets.import(wave).wasOk() && assets.resolve(irId),"Restore original IR by re-import");
}

void checkNamContainer(const juce::File& file)
{
    juce::MemoryBlock original;
    check(file.loadFileAsData(original), "Read reference NAM container");
    auto doc = juce::JSON::parse(file.loadFileAsString());
    auto variants = doc["config"]["submodels"].getArray();
    check(variants && variants->size() >= 2, "Reference container needs multiple networks");
    const auto full = juce::JSON::toString(variants->getLast()["model"], true, 20);
    auto expected = tonecoil::localAudio::factory(juce::MemoryBlock(full.toRawUTF8(), full.getNumBytesAsUTF8()), true)(48000, 64, 1);
    auto actual = tonecoil::localAudio::factory(original, true)(48000, 64, 1);
    for (int block = 0; block < 64; ++block) {
        float a[64], b[64];
        for (int i = 0; i < 64; ++i) a[i] = b[i] = .12f * std::sin((block * 64 + i) * .047f);
        float* ap[]{a}; float* bp[]{b};
        expected->process(ap, 1, 64);
        actual->process(bp, 1, 64);
        for (int i = 0; i < 64; ++i)
            check(std::isfinite(a[i]) && a[i] == b[i], "NAM container did not render its full-quality model");
    }
    variants->getFirst()["model"].getDynamicObject()->setProperty("weights", juce::var(juce::Array<juce::var>{}));
    const auto damaged = juce::JSON::toString(doc, true, 20);
    check(tonecoil::localAudio::validate(juce::MemoryBlock(damaged.toRawUTF8(), damaged.getNumBytesAsUTF8()), true).failed(),
          "Accepted a container with a damaged submodel");
}
