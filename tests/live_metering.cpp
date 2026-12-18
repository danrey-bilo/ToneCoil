#include "infrastructure/desktop/PluginProcessor.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
void expect(bool ok, const char* message)
{
    if (!ok) throw std::runtime_error(message);
}
}

void checkLiveMetering()
{
    constexpr int blockSize = 127;
    constexpr double sampleRate = 48000.0;
    juce::TemporaryFile temporary;
    tonecoil::PluginProcessor processor(tonecoil::PackageLibrary{temporary.getFile()}, tonecoil::PluginProcessor::InputMode::stereoSource);
    juce::AudioBuffer<float> audio(2, blockSize);
    juce::MidiBuffer midi;
    processor.prepareToPlay(sampleRate, blockSize);
    processor.enableMeters(true);

    audio.clear();
    audio.setSample(0, 17, -1.1f);
    audio.setSample(1, 12, 0.375f);
    processor.processBlock(audio, midi);
    audio.clear();
    processor.processBlock(audio, midi);
    const auto peaks = processor.takePeaks();
    expect(peaks.inputs == 2 && peaks.outputs == 2 && peaks.amplitude == std::array<float, 4>{1.1f, .375f, 1.1f, .375f},
           "Short input and output peaks must survive intervening silent blocks");
    expect(processor.takePeaks().amplitude == std::array<float, 4>{}, "Reading a peak must consume it");

    processor.enableTuner(true);
    int position = 0;
    const auto capture = [&](double frequency) {
        tonecoil::PluginProcessor::TunerFrame frame;
        for (int block = 0; block < 160; ++block) {
            audio.clear();
            // The input is right-only to exercise the tuner's channel selection.
            if (frequency > 0.0)
                for (int i = 0; i < blockSize; ++i)
                    audio.setSample(1, i, static_cast<float>(.4 * std::sin(
                        juce::MathConstants<double>::twoPi * frequency * (position + i) / sampleRate)));
            position += blockSize;
            processor.processBlock(audio, midi);
            if (processor.takeTunerFrame(frame)) return frame;
        }
        throw std::runtime_error("No input frame reached the tuner");
    };
    const auto tone = capture(440.0);
    expect(std::abs(tonecoil::detectTunerPitch(tone) - 440.0) < 2.0, "Right-channel A4 did not tune to 440 Hz");
    tonecoil::PluginProcessor::TunerFrame consumed;
    expect(!processor.takeTunerFrame(consumed), "Published tuner frame must be consumed once");
    for (int hop = 0; hop < 12; ++hop) {
        const auto before = position;
        const auto frame = capture(440.0);
        expect(position - before < sampleRate / tonecoil::PluginProcessor::tunerDisplayHz,
               "Tuner stopped collecting between overlapping windows");
        expect(std::abs(tonecoil::detectTunerPitch(frame) - 440.0) < .15, "Overlapping frames shifted a sustained note");
    }
    const auto silenceStart = position;
    double silentPitch = 440.;
    while (position - silenceStart < sampleRate * .24) silentPitch = tonecoil::detectTunerPitch(capture(0.));
    expect(silentPitch == 0., "Tuner held a note after the window filled with silence");

    const double lowB = 440. * std::exp2((23. - 69.) / 12.);
    const auto bassStart = position;
    double bassPitch = 0.;
    while (position - bassStart < sampleRate * .24) bassPitch = tonecoil::detectTunerPitch(capture(lowB));
    expect(std::abs(1200. * std::log2(bassPitch / lowB)) < 3., "Overlapping windows lost the low B of a five-string bass");
    processor.enableTuner(false);
    processor.enableTuner(true);

    const auto constantInput = [&](float right = .5f) {
        std::fill_n(audio.getWritePointer(0), blockSize, .5f);
        std::fill_n(audio.getWritePointer(1), blockSize, right);
        processor.processBlock(audio, midi);
    };
    expect(!processor.isTuningSilently(), "Opening the tuner must leave the monitor audible");
    processor.setSilentTuning(true);
    constantInput(0.f); // The next window starts with a left transient, then the guitarist plays on the right.
    expect(audio.getSample(0, 0) > audio.getSample(0, blockSize - 1) && audio.getSample(0, blockSize - 1) > 0.f,
           "Silent tuning must fade the monitor down");
    const auto quietPitch = tonecoil::detectTunerPitch(capture(440.0));
    const auto quietPeak = audio.getMagnitude(0, blockSize);
    expect(std::abs(quietPitch - 440.0) < 2.0, "Silent tuning did not detect the right-channel A4 after a left transient");
    expect(quietPeak == 0.f, "Silent tuning did not mute both monitor channels");
    expect(processor.trimDb(1) == 0.f, "Silent tuning changed the output trim");
    processor.setNonRealtime(true);
    constantInput();
    for (int c = 0; c < audio.getNumChannels(); ++c)
        for (int i = 0; i < blockSize; ++i)
            expect(audio.getSample(c, i) == .5f, "Silent tuning leaked into offline export");
    processor.setNonRealtime(false);
    processor.enableTuner(false);
    constantInput();
    expect(audio.getSample(0, 0) < audio.getSample(0, blockSize - 1) && audio.getSample(0, blockSize - 1) < .5f,
           "Leaving the tuner must fade the monitor up");
    for (int i = 0; i < 6; ++i) constantInput();
    expect(audio.getSample(1, blockSize - 1) == .5f, "Leaving the tuner did not restore the output");
    processor.setSilentTuning(true);
    processor.enableTuner(true);
    expect(!processor.isTuningSilently(), "Reopening the tuner restored a stale monitor mute");
    processor.takePeaks();
    processor.setInputMuted(true);
    for (int i = 0; i < 80; ++i) {
        constantInput();
        expect(audio.getMagnitude(0, blockSize) == 0.f, "Input mute leaked sound");
    }
    expect(processor.getDspLoadPercent() == 0.f && processor.takePeaks().amplitude == std::array<float, 4>{},
           "Muted blocks should skip the graph and meters");
    processor.setInputMuted(false);
    constantInput();
    expect(!processor.takeTunerFrame(consumed), "Tuner retained audio from before mute");
    expect(audio.getSample(0, 0) < audio.getSample(0, blockSize - 1), "Unmute needs a smooth attack");
    processor.enableTuner(false);
    processor.releaseResources();
    expect(!processor.audioPrepared() && processor.takePeaks().inputs == 0 && processor.takePeaks().outputs == 0,
           "Released input must clear the active meter channels");
    for (int inputs : {1,2}) for (int outputs : {1,2}) {
        auto layout = processor.getBusesLayout();
        layout.inputBuses.getReference(0) = juce::AudioChannelSet::canonicalChannelSet(inputs);
        layout.outputBuses.getReference(0) = juce::AudioChannelSet::canonicalChannelSet(outputs);
        expect(processor.setBusesLayout(layout),"Mono/stereo I/O combination rejected");
        processor.setTrimDb(0,0);processor.setTrimDb(1,0);
        processor.prepareToPlay(sampleRate,blockSize);
        processor.setTrimDb(0,-6);processor.setTrimDb(1,6);
        // Larger than prepareToPlay's hint to exercise input-only host memory with one output.
        juce::AudioBuffer<float> io(std::max(inputs,outputs),blockSize+8);
        for(int k=0;k<8;++k) {
            for(int c=0;c<io.getNumChannels();++c)
                juce::FloatVectorOperations::fill(io.getWritePointer(c),c==0?.4f:-.2f,io.getNumSamples());
            processor.takePeaks();
            processor.processBlock(io,midi);
        }
        const auto peak=processor.takePeaks();
        const auto near=[](float v,float target){return std::abs(v-target)<1.e-5f;};
        const float factor=juce::Decibels::decibelsToGain(-6.f);
        expect(peak.inputs==inputs && peak.outputs==outputs,"Meter channel counts are not independent");
        expect(near(peak.amplitude[0],.4f*factor) && near(peak.amplitude[1],inputs==2?.2f*factor:0.f),"Wrong input peaks after trim");
        const float left=.4f;
        expect(near(io.getSample(0,0),left) && near(peak.amplitude[2],left),"Incorrect output routing or gain");
        const float right=inputs==2?-.2f:.4f;
        expect(near(peak.amplitude[3],outputs==2?std::abs(right):0.f),"Wrong output meter channel");
        if (outputs==2) expect(near(io.getSample(1,0),right),"Wrong right output after trim");
        if (inputs>outputs) expect(io.getSample(1,0)==-.2f,"Host input-only memory was modified");
        processor.setInputMuted(true);
        processor.processBlock(io, midi);
        for (int c = 0; c < outputs; ++c)
            expect(io.getMagnitude(c, 0, io.getNumSamples()) == 0.f, "Muted output is not silent");
        if (inputs > outputs) expect(io.getSample(1, 0) == -.2f, "Mute wrote into a host input-only channel");
        processor.setInputMuted(false);
        processor.releaseResources();
    }
    juce::MemoryBlock session;
    processor.getStateInformation(session);
    processor.setTrimDb(0,0);processor.setTrimDb(1,0);
    processor.setStateInformation(session.getData(),(int)session.getSize());
    expect(processor.trimDb(0)==-6.f && processor.trimDb(1)==6.f,"Session failed to restore I/O trims");
    juce::TemporaryFile preset(".tonecoilpreset");
    expect(processor.savePreset(preset.getFile()).wasOk(),"Could not save preset for gain check");
    processor.setTrimDb(0,-9);
    expect(processor.loadPreset(preset.getFile()).wasOk() && processor.trimDb(0)==-9,"Preset changed the device trim");

}
