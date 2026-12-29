#include "infrastructure/desktop/PluginProcessor.h"
#include "infrastructure/desktop/presets/PresetCatalog.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
using namespace tonecoil;
void require(bool ok, const juce::String& message)
{
    if (!ok) throw std::runtime_error(message.toStdString());
}

void exercisePreset(PluginProcessor& processor, const juce::String& name, int rate, int block)
{
    juce::AudioBuffer<float> buffer(2, block);
    juce::MidiBuffer midi;
    double processingSeconds = 0., graphSeconds = 0.;
    std::array<double,64> slotSeconds{};
    DspProfile profile{slotSeconds};
    std::array<double,2> power{};
    std::ofstream capture;
    if (const auto* folder = std::getenv("TONECOIL_TEST_CAPTURE")) {
        const auto file = std::string(folder) + "/" + name.toStdString() + "-" + std::to_string(rate) + ".f32";
        capture.open(file, std::ios::binary);
        require(capture.is_open(), "Cannot write test capture");
    }
    float peak = 0.f;
    int position = 0;
    for (int i = 0; position < rate; ++i) {
        const int run = std::min(rate - position, i % 23 == 22 ? std::min(37,block) : block);
        buffer.setSize(2, run, false, false, true);
        buffer.clear();
        for (int j = 0; j < run; ++j) {
            const double t = (position + j) / double(rate);
            const auto test = .05 * std::sin(2 * juce::MathConstants<double>::pi * 113.0 * t)
                            + .02 * std::sin(2 * juce::MathConstants<double>::pi * 975.0 * t)
                            + .01 * std::sin(2 * juce::MathConstants<double>::pi * 3176.0 * t);
            if (t < .83) buffer.setSample(0, j, static_cast<float>(test));
        }
        const auto start = std::chrono::steady_clock::now();
        if (i == 0) {
            // Offline processing waits for the preparation worker on the first block only.
            processor.processBlock(buffer, midi);
            graphSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        } else {
            processor.processProfiledBlock(buffer,profile);
            processingSeconds += std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        }
        position += run;
        if (capture.is_open()) {
            for (int j=0; j<run; ++j) {
                const std::array<float,2> stereo{buffer.getSample(0,j), buffer.getSample(1,j)};
                capture.write(reinterpret_cast<const char*>(stereo.data()), sizeof(stereo));
            }
            require(capture.good(), "Cannot save test capture");
        }
        for (int ch = 0; ch < 2; ++ch) {
            auto* audio = buffer.getReadPointer(ch);
            for (int j = 0; j < run; ++j) {
                const auto sample = audio[j];
                if (!std::isfinite(sample)) throw std::runtime_error("Nonfinite sample in "+name.toStdString());
                peak = std::max(peak,std::abs(sample));
                power[static_cast<size_t>(ch)] += sample*sample;
            }
        }
    }
    PanelState state;
    processor.readPanelState(state);
    require(!processor.getFaultedSlot() && state.audioGraphReady && state.revisionIssues.empty()
            && state.audioWarnings.empty(), name + " DSP fault or missing graph");
    require(peak > 1.e-6f && power[0] > 1.e-9 && power[1] > 1.e-9, name + " silent channel");
    require(peak < 1.f, name + " overloaded test signal");
    std::cout << name << '\t' << rate << '\t' << block << '\t' << peak << '\t'
              << std::sqrt(power[0]/rate) << '\t' << std::sqrt(power[1]/rate) << '\t'
              << processingSeconds * rate/(rate-block) << '\t' << state.graphBytes << '\t'
              << graphSeconds << '\t';
    for (auto v : slotSeconds) if (v>0.) std::cout << v << ' ';
    std::cout << std::endl;
}
}

void checkFactoryAudio(bool everyCollection)
{
    using namespace tonecoil;
    const juce::TemporaryFile sandbox;
    PackageLibrary library(sandbox.getFile().getChildFile("Library"));
    const auto devices = library.list();
    require(devices.size() == 46, "Incomplete library");
    auto folder = presetCatalog::factoryRoot(library.presetDirectory());
    // Render a previous release with the same graph setup, input and capture order.
    if (const auto* saved = std::getenv("TONECOIL_TEST_PRESET_ROOT")) {
        folder = juce::File::getCurrentWorkingDirectory().getChildFile(juce::String::fromUTF8(saved));
        require(folder.isDirectory(), "Missing preset comparison directory");
    }
    std::cout << "Preset\tHz\tblock\tpeak\trmsL\trmsR\tseconds\tgraphBytes\tfirstBlock\tslots\n";
    auto formats=std::array{std::pair{44100,128},std::pair{48000,256},std::pair{96000,512}};
    if (const auto* overrideBlock=std::getenv("TONECOIL_TEST_BLOCK")) {
        const int size=juce::String(overrideBlock).getIntValue();
        require(size>=16 && size<=2048,"Invalid test block size");
        for (auto& format : formats) format.second=size;
    }
    for (const auto& format : formats) {
        PluginProcessor processor(library);
        processor.setNonRealtime(true);
        processor.prepareToPlay(format.first,format.second);
        processor.setTrimDb(1,-12.f);
        int count=0;
        for (const auto& item : PackageLibrary::factoryPresets()) {
            if (!everyCollection && item.collection != "Tweed Custom") continue;
            const auto loaded=processor.loadPreset(folder.getChildFile(item.collection).getChildFile(item.name + ".tonecoilpreset"));
            require(loaded.wasOk(),item.name+" "+loaded.getErrorMessage());
            exercisePreset(processor,item.name,format.first,format.second);
            ++count;
        }
        require(count==(everyCollection ? 104 : 15),"Incomplete preset catalog");
        processor.releaseResources();
    }
}
