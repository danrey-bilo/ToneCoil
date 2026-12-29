#include "infrastructure/audio/AudioEngine.h"
#include "infrastructure/packages/PackageLibrary.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <numbers>
#include <stdexcept>
#include <vector>

namespace {
using namespace tonecoil;
constexpr double tau = 2 * std::numbers::pi;
using Signal = std::vector<float>;

void require(bool ok, const std::string& context) {
    if (!ok) throw std::runtime_error(context);
}

Signal tone(int rate, double hz, double amplitude = .1) {
    Signal signal(rate / 2);
    for (size_t i = 0; i < signal.size(); ++i)
        signal[i] = static_cast<float>(amplitude * std::sin(tau * hz * i / rate));
    return signal;
}

double rms(const Signal& signal) {
    const auto mid = signal.size() / 2;
    double sum = 0;
    for (size_t i = mid; i < signal.size(); ++i) sum += double(signal[i]) * signal[i];
    return std::sqrt(sum / (signal.size() - mid));
}

// Measure the expected partial after the pitch analysis window has filled.
double partial(const Signal& signal, int rate, double hz) {
    const auto mid = signal.size() / 2;
    double re = 0, im = 0;
    for (size_t i = mid; i < signal.size(); ++i) {
        const double a = tau * hz * i / rate;
        re += std::cos(a) * signal[i];
        im += std::sin(a) * signal[i];
    }
    return 2 * std::hypot(re, im) / (signal.size() - mid);
}

struct Pedal {
    EngineTempo tempo;
    AudioEngine engine;
    std::string label;
    int latency = 0;

    Pedal(const PackageLibrary& library, const std::vector<InstalledEffect>& devices, int rate,
          const char* id, const ControlValues& edits = {}, const ChoiceValues& choices = {}) {
        const auto device = std::ranges::find(devices, juce::String(id), &InstalledEffect::id);
        require(device != devices.end(), std::string("Missing pedal ") + id);
        label = device->name.toStdString() + " at " + std::to_string(rate);
        const auto* defaults = library.defaultsFor(device->id, device->revision);
        require(defaults != nullptr, label + " missing defaults");
        EffectModule module{.effectId = id, .slotNumber = 1, .values = defaults->choices,
                            .controls = defaults->controls, .assetRevision = device->revision.toStdString(),
                            .program = library.resolvePublishedAudio(device->id, nullptr, device->revision).program,
                            .clock = &tempo};
        for (const auto& [key, value] : edits) module.controls.at(key) = value;
        for (const auto& [key, value] : choices) module.values.at(key) = value;
        std::string error;
        require(module.program && engine.prepare(rate, 512, 2, error), label + " prepare");
        const auto result = engine.loadAvailableSlots({module}, error);
        require(error.empty() && result.options.size() == 1, label + " slot " + error);
        latency = result.latencySamples;
        for (const auto& c : result.options.front().controls)
            require(c.live && c.value == module.controls.at(c.id), label + " inactive control " + c.id);
    }

    void set(const std::string& key, double value) {
        require(engine.setLiveControl(1, key, value), label + " cannot edit " + key);
    }

    Signal render(Signal input, int block = 257) {
        Signal silent(input.size());
        for (int i = 0; i < int(input.size()); i += block) {
            float* planes[]{input.data() + i, silent.data() + i};
            require(!engine.process(planes, 2, std::min(int(input.size()) - i, block)), label + " fault");
        }
        for (const auto v : input) require(std::isfinite(v) && std::abs(v) < 20, label + " invalid output");
        require(rms(silent) < .0001, label + " leaked into the other channel");
        return input;
    }

    void checkBypass(const Signal& input) {
        require(engine.setSlotBypassed(1, true), label + " bypass");
        const auto result = render(input);
        for (size_t i = result.size() / 2; i < result.size(); ++i)
            require(result[i] == input[i - latency], label + " bypass timing");
    }
};

void checkRate(const PackageLibrary& library, const std::vector<InstalledEffect>& devices, int rate) {
    const auto a = tone(rate, 440);
    {
        Pedal gate(library, devices, rate, "0455f997-43ca-4c9b-9269-286a19d10d48");
        gate.set("Release", 20);
        gate.set("ThresholdDB", -30);
        gate.set("Depth", -40);
        const auto quiet = tone(rate, 440, .001);
        require(std::abs(rms(gate.render(quiet)) / rms(quiet) - .01) < .001, gate.label + " reduction");
        require(rms(gate.render(a)) > .069, gate.label + " opening");
        gate.set("Release", 1500);
        require(rms(gate.render(quiet)) > .0002, gate.label + " release");
        gate.set("ThresholdDB", -90);
        require(rms(gate.render(quiet)) > .00069, gate.label + " threshold");
        gate.checkBypass(a);
    }
    {
        Pedal eq(library, devices, rate, "babadeaf-9c28-4641-8fa9-d7366a3238a2");
        for (const auto hz : {31, 62, 125, 250, 500, 1000, 2000, 4000, 8000, 16000}) {
            const auto key = "Band" + std::to_string(hz);
            const auto note = tone(rate, hz);
            eq.set(key, 6);
            const auto ratio = rms(eq.render(note)) / rms(note);
            require(std::abs(ratio - 1.995) < .055, eq.label + " wrong centre for " + key);
            eq.set(key, 0);
        }
        eq.set("Level", -6);
        require(std::abs(rms(eq.render(a)) / rms(a) - .501) < .002, eq.label + " volume");
        eq.checkBypass(a);
    }
    {
        Pedal boost(library, devices, rate, "77f0f320-cc4e-44be-9ffe-2f0b679434ae");
        boost.set("Gain", 20);
        require(std::abs(rms(boost.render(a)) / rms(a) - 10) < .005, boost.label + " full gain");
        boost.set("Gain", 0);
        require(std::abs(rms(boost.render(a)) / rms(a) - 1) < .001, boost.label + " unity");
        boost.checkBypass(a);
    }
    {
        constexpr auto id = "6482748e-9382-4ad6-b284-5c29ee50f2d7";
        Pedal manual(library, devices, rate, id, {{"Wah", 0}});
        Pedal automatic(library, devices, rate, id, {{"Wah", 0}}, {{"Mode", 1}});
        const auto note = tone(rate, 300);
        const auto heel = rms(manual.render(note));
        manual.set("Wah", 100);
        require(heel > rms(manual.render(note)) * 5, manual.label + " treadle");
        require(heel > rms(automatic.render(note)) * 5, automatic.label + " envelope");
        automatic.checkBypass(a);
    }
    {
        Pedal hm(library, devices, rate, "e5c8acd3-3771-4df9-8d2e-ee33c8dd3d21",
                 {{"Level", 5}, {"Dist", 8}, {"ColorL", 2}, {"ColorH", 2}});
        const double initial = rms(hm.render(a));
        hm.set("Dist", 0);
        require(rms(hm.render(a)) < initial * .98, hm.label + " distortion");
        hm.set("Dist", 8);
        hm.set("ColorL", 10);
        require(rms(hm.render(a)) > initial * 1.15, hm.label + " low color");
        hm.set("ColorL", 2);
        hm.set("ColorH", 10);
        require(rms(hm.render(a)) > initial * 4, hm.label + " high color");
        hm.set("Level", 0);
        require(rms(hm.render(a)) == 0, hm.label + " level");
        hm.checkBypass(a);
    }
    {
        constexpr auto id = "e2b29e5c-33a0-41f0-9d54-dc749d371fe0";
        const ControlValues up{{"Coarse", 12}, {"Fine", 0}, {"Level", 10}};
        Pedal pitch(library, devices, rate, id, up);
        Pedal reference(library, devices, rate, id, up);
        require(pitch.latency == 1, pitch.label + " pair alignment");
        const auto shifted = pitch.render(a);
        const auto even = reference.render(a, 64);
        require(partial(shifted, rate, 880) > .085 && partial(shifted, rate, 440) < .01,
                pitch.label + " octave up");
        for (size_t i = 0; i < shifted.size(); ++i)
            require(std::abs(shifted[i] - even[i]) < 1.e-5, pitch.label + " odd block boundary");
        pitch.set("Coarse", -12);
        require(partial(pitch.render(a), rate, 220) > .085, pitch.label + " octave down");
        pitch.set("Coarse", 0);
        pitch.set("Fine", 50);
        require(partial(pitch.render(a), rate, 440 * std::exp2(1. / 24)) > .085, pitch.label + " cents");
        pitch.set("Level", 0);
        require(partial(pitch.render(a), rate, 440) > .095, pitch.label + " dry level");
        pitch.checkBypass(a);
    }
    std::cout << "Metal Pedals: six effects, 23 controls, both wah modes and bypass at " << rate << '\n';
}
}

void checkMetalPedals() {
    const juce::TemporaryFile sandbox;
    tonecoil::PackageLibrary library(sandbox.getFile().getChildFile("Library"));
    const auto devices = library.list();
    for (const int rate : {44100, 48000, 96000}) checkRate(library, devices, rate);
}
