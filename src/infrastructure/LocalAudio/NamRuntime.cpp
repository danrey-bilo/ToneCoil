#include "NamRuntime.h"
#include "NamModel.h"
#include "LevelProbe.h"
#include "FileRateRender.h"
#include "core/audio/NamMode.h"
#include <NAM/dsp.h>
#include <algorithm>
#include <array>

namespace tonecoil::localAudio {
namespace {
class NamRender final : public LocalRender {
public:
    NamRender(const NamModel& model,int block,int channels) : rate(model.sampleRate), kind(model.kind)
    {
        chunk = std::min(512, block);
        bytes = model.weights.size() * channels * sizeof(float);
        instances.reserve(channels);
        for (int i=0; i<channels; ++i) {
            auto dsp=model.definition->create(model.weights, rate);
            dsp->Reset(rate,chunk);
            // WaveNet has finite history. An LSTM, including one in a
            // generic Full/Lite pair, can evolve indefinitely on silence.
            if (kind == NamKind::a2 || kind == NamKind::waveNet)
                history = dsp->GetPrewarmSamples();
            instances.push_back(std::move(dsp));
        }
    }
    void process(float* const* data,int count,int frames) override
    {
        for(int c=0;c<count;++c)
            for(int start=0;start<frames;start+=chunk) {
                const int n=std::min(chunk,frames-start);
                // WaveNet reads the entire input before writing. LSTM reads
                // each sample before replacing it. Both can run in place.
                float* samples = data[c] + start;
                auto& idle = silence[c];
                const bool quiet = history > 0 && std::all_of(samples, samples + n, [](float x) { return x == 0.f; });
                if (quiet && idle.frames > history) {
                    // Some captures have a DC offset even with no input.
                    std::fill_n(samples, n, idle.output);
                    continue;
                }
                instances[c]->process(&samples, &samples, n);
                idle.frames = quiet ? idle.frames + n : 0;
                if (idle.frames > history) idle.output = samples[n - 1];
            }
    }
    void describe(SlotOptions& options) const override
    {
        options.sourceSampleRate = rate;
        if (kind == NamKind::lstm || kind == NamKind::waveNet) return;
        const bool a2 = kind == NamKind::a2;
        auto labels = std::make_shared<std::vector<std::string>>();
        labels->emplace_back(a2 ? a2Label : "Full");
        labels->emplace_back(a2 ? a2LiteLabel : "Lite");
        options.choices.push_back({modeKey, "Mode", std::move(labels), fullMode});
    }
    std::uint64_t estimatedBytes() const noexcept override { return bytes; }
private:
    struct Silence { int frames = 0; float output = 0.f; };
    std::array<Silence, 2> silence{};
    int history = 0;
    std::uint64_t bytes = 0;
    double rate;
    NamKind kind;
    std::vector<std::unique_ptr<nam::DSP>> instances;
    int chunk=0;
};

const char* formatName(NamKind kind)
{
    switch (kind) {
        case NamKind::a2: return "A2";
        case NamKind::fullAndLite: return "Full/Lite";
        case NamKind::lstm: return "LSTM";
        case NamKind::waveNet: return "WaveNet";
    }
    return "";
}
std::unique_ptr<LocalRender> prepare(const NamModel& model, double rate, int block, int channels)
{
    return atFileRate(rate, model.sampleRate, block, channels, [&](int nativeBlock) {
        return std::make_unique<NamRender>(model, nativeBlock, channels);
    });
}
}

const char* validateNam(std::span<const unsigned char> bytes)
{
    return formatName(readNamModel(bytes).kind);
}

LocalLevels measureNam(std::span<const unsigned char> bytes, const char*& format, const std::atomic<bool>* cancelled)
{
    NamModel lite{};
    const auto full = readNamModel(bytes, false, &lite);
    format = formatName(full.kind);
    const auto measure = [&](const NamModel& model) {
        if (cancelled && cancelled->load(std::memory_order_relaxed)) return 0.;
        auto render = prepare(model, probe::rate, probe::block, 1);
        return probe::measure(*render, true, cancelled);
    };
    return {measure(full), lite.definition ? measure(lite) : 0., lite.definition != nullptr};
}

std::unique_ptr<LocalRender> prepareNam(std::span<const unsigned char> bytes,double rate,int block,int channels,bool lite)
{
    return prepare(readNamModel(bytes, lite), rate, block, channels);
}
}
