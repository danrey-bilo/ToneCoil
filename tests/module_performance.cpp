#include "infrastructure/audio/AudioEngine.h"
#include "infrastructure/audio/PortableCompiler.h"
#include <future>
#include "infrastructure/packages/PackageLibrary.h"
#include <juce_audio_devices/juce_audio_devices.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace
{
using namespace tonecoil;
using Clock = std::chrono::steady_clock;

double elapsedMs(Clock::time_point start)
{
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

struct Timing
{
    double percent;
    double p99us;
    float peak;
    double warmupMaxUs;
};

struct Input
{
    int channels;
    bool independent;
};

Timing render(AudioEngine& engine, int rate, int block, Input input)
{
    const int blocks = (rate + block - 1) / block;
    std::vector<double> timings(blocks);
    std::vector<float> left(block), right(block);
    float* samples[]{left.data(), right.data()};
    float peak = 0.f;
    double time = 0., warmupMaxUs = 0.;
    for (int i = -10; i < blocks; ++i) {
        for (int j = 0; j < block; ++j) {
            const double t = ((10 + i) * block + j) / double(rate);
            left[j] = static_cast<float>(.05 * std::sin(710. * t) + .025 * std::sin(6100. * t));
            right[j] = input.independent ? static_cast<float>(.041 * std::sin(1131. * t) + .015 * std::cos(3870. * t))
                                         : left[j];
        }
        const auto start = Clock::now();
        if (engine.process(samples, input.channels, block)) throw std::runtime_error("DSP fault");
        const auto elapsed = elapsedMs(start);
        if (i < 0) {
            warmupMaxUs = std::max(warmupMaxUs, elapsed * 1000.);
            continue;
        }
        timings[i] = elapsed;
        time += timings[i];
        for (int c = 0; c < input.channels; ++c)
            for (int j = 0; j < block; ++j) {
                if (!std::isfinite(samples[c][j])) throw std::runtime_error("Non-finite audio");
                peak = std::max(peak, std::abs(samples[c][j]));
            }
    }
    std::sort(timings.begin(), timings.end());
    return {time * rate / (10. * block * blocks), timings[blocks * 99 / 100] * 1000., peak, warmupMaxUs};
}

void measure(const PackageLibrary& library, const InstalledEffect& device, int pass, int rate, int block, Input input,
             std::span<const uint8_t> candidate)
{
    const auto* defaults = library.defaultsFor(device.id, device.revision);
    if (!defaults) throw std::runtime_error("Missing factory settings");
    // The test executable can compare a local rebuild before repackaging.
    // Use a private cache key and never pass the candidate into the catalog.
    const auto resolve = [&] {
        if (candidate.empty()) return library.resolvePublishedAudio(device.id, nullptr, device.revision).program;
        return portable::compile(candidate, device.id.toStdString(), "offline-benchmark");
    };
    const auto start = Clock::now();
    auto program = resolve();
    const auto resolveMs = elapsedMs(start);
    if (!program) throw std::runtime_error("Expected a factory processor");
    auto engine = std::make_unique<AudioEngine>();
    std::string error;
    if (!engine->prepare(rate, block, input.channels, error)) throw std::runtime_error(error);
    EngineTempo tempo;
    EffectModule module{.effectId = device.id.toStdString(), .slotNumber = 1, .values = defaults->choices,
                        .controls = defaults->controls, .assetRevision = device.revision.toStdString(),
                        .program = program, .clock = &tempo};
    const auto beforeLoad = Clock::now();
    const auto report = engine->loadAvailableSlots({module}, error);
    const auto prepareMs = elapsedMs(beforeLoad);
    if (!error.empty() || report.options.size() != 1) throw std::runtime_error("Slot selection failed " + error);
    const auto wet = render(*engine, rate, block, input);
    if (wet.peak < 1.e-7f || !engine->setSlotBypassed(1, true)) throw std::runtime_error("Invalid render or bypass");
    const auto dry = render(*engine, rate, block, input);
    // Drop the graph and its handles before reopening. The library may cache
    // immutable code but must allocate fresh processor state for every load.
    engine.reset();
    module.program.reset();
    program.reset();
    const auto again = Clock::now();
    const auto reopened = resolve();
    const auto revisitMs = elapsedMs(again);
    if (!reopened) throw std::runtime_error("Cannot reopen device");
    std::cout << pass << '\t' << device.id << '\t' << device.name << '\t' << rate << '\t' << block << '\t'
              << resolveMs << '\t' << prepareMs << '\t' << report.estimatedBytes << '\t' << wet.percent << '\t'
              << wet.p99us << '\t' << dry.percent << '\t' << wet.peak << '\t' << revisitMs
              << '\t' << wet.warmupMaxUs << '\t' << dry.warmupMaxUs << std::endl;
}
}

// Manual benchmark. Never set wall-clock performance thresholds in CTest.
void profileAudioBackends()
{
    auto start = Clock::now();
    juce::AudioDeviceManager manager;
    juce::OwnedArray<juce::AudioIODeviceType> types;
    manager.createAudioDeviceTypes(types);
    std::cout << "create " << elapsedMs(start) << " ms\n";
    for (auto* type : types) {
        start = Clock::now();
        type->scanForDevices();
        const auto first = elapsedMs(start);
        start = Clock::now();
        type->scanForDevices();
        std::cout << type->getTypeName() << ' ' << first << ' ' << elapsedMs(start) << " ms\n";
    }
}

void profileFactory(int passes, int rate, int block, std::string_view mode,
                    const juce::String& filter, const juce::String& path)
{
    if (mode != "mono" && mode != "dual" && mode != "stereo")
        throw std::invalid_argument("Choose mono, dual or stereo");
    const Input input{mode == "mono" ? 1 : 2, mode == "stereo"};
    if (passes < 1 || passes > 20 || block < 16 || block > 4096 ||
        (rate != 44100 && rate != 48000 && rate != 96000)) throw std::invalid_argument("Invalid benchmark settings");
    const juce::TemporaryFile sandbox;
    PackageLibrary library(sandbox.getFile().getChildFile("Library"));
    const auto start = Clock::now();
    // Match the desktop library worker. JUCE chooses a different image loader on the UI thread.
    auto devices = std::async(std::launch::async, [&] { return library.list(); }).get();
    std::cerr << "Discovery " << devices.size() << " modules in " << elapsedMs(start) << " ms" << std::endl;
    if (filter.isNotEmpty())
        std::erase_if(devices, [&](const InstalledEffect& item) { return item.id != filter; });
    if (devices.empty()) throw std::runtime_error("No matching factory device");
    juce::MemoryBlock bytes;
    if (path.isNotEmpty()) {
        auto file = juce::File::getCurrentWorkingDirectory().getChildFile(path);
        if (devices.size() != 1 || file.getSize() > 268435456 || !file.loadFileAsData(bytes) || !bytes.getSize())
            throw std::runtime_error("Unable to read a local processor for benchmarking");
    }
    const std::span candidate(static_cast<const uint8_t*>(bytes.getData()), bytes.getSize());
    std::cout << "pass\tid\tdevice\trate\tblock\tresolveMs\tprepareMs\tgraphBytes\tactivePct\tp99us\tbypassedPct\tpeak\trevisitMs\tstartupMaxUs\tfadeOutMaxUs\n";
    for (int pass = 1; pass <= passes; ++pass)
        for (const auto& device : devices) measure(library, device, pass, rate, block, input, candidate);
}
