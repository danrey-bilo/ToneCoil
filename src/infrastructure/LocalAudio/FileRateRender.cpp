#include "FileRateRender.h"
#include <speex_resampler.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace tonecoil::localAudio {
namespace {
using Converter = std::unique_ptr<SpeexResamplerState, decltype(&speex_resampler_destroy)>;

Converter converter(double from, double to, int channels)
{
    const auto input = static_cast<unsigned>(std::llround(from * 1000.0));
    const auto output = static_cast<unsigned>(std::llround(to * 1000.0));
    const auto gcd = std::gcd(input, output);
    int error = 0;
    Converter state(speex_resampler_init_frac(channels, input / gcd, output / gcd,
        static_cast<unsigned>(std::lround(from)), static_cast<unsigned>(std::lround(to)),
        SPEEX_RESAMPLER_QUALITY_DESKTOP, &error), speex_resampler_destroy);
    if (!state || error) throw std::runtime_error("Could not prepare audio sample rate conversion");
    return state;
}

int convert(Converter& state, int channel, const float* in, int frames, float* out, int capacity)
{
    unsigned used = static_cast<unsigned>(frames), made = static_cast<unsigned>(capacity);
    const auto error = speex_resampler_process_float(state.get(), channel, in, &used, out, &made);
    if (error || used != static_cast<unsigned>(frames)) throw std::runtime_error("Audio sample rate conversion failed");
    return static_cast<int>(made);
}

class ConvertedRender final : public LocalRender {
public:
    ConvertedRender(double host, double file, int frames, int channels,
                    const std::function<std::unique_ptr<LocalRender>(int)>& prepare)
        : ingress(converter(host, file, channels)), egress(converter(file, host, channels)),
          chunk(std::min(frames, 512)), nativeCapacity(static_cast<int>(std::ceil(chunk * file / host)) + 2),
          outputCapacity(static_cast<int>(std::ceil(nativeCapacity * host / file)) + 2),
          inner(prepare(nativeCapacity))
    {
        delay = speex_resampler_get_input_latency(ingress.get()) + speex_resampler_get_output_latency(egress.get())
            + static_cast<int>(std::lround(inner->latency() * host / file));
        tailSeconds = inner->tail() + 2.0 * delay / host;
        const auto carryCapacity = static_cast<int>(std::ceil(host / file)) + 2;
        for (int c = 0; c < channels; ++c) {
            native[c].resize(nativeCapacity);
            output[c].resize(outputCapacity + carryCapacity);
        }
    }

    void process(float* const* audio, int channels, int frames) override
    {
        for (int start = 0; start < frames; start += chunk) {
            const auto count = std::min(frames - start, chunk);
            int converted = 0;
            float* pointers[2]{};
            for (int c = 0; c < channels; ++c) {
                pointers[c] = native[c].data();
                converted = convert(ingress, c, audio[c] + start, count, pointers[c], nativeCapacity);
            }
            if (converted) inner->process(pointers, channels, converted);
            int available = carry;
            for (int c = 0; c < channels; ++c) {
                auto* samples = output[c].data();
                available = carry + (converted ? convert(egress, c, pointers[c], converted, samples + carry, outputCapacity) : 0);
                // Both streams start on the same frame. A round trip produces at least the
                // requested cumulative length. Keep excess frames for the next callback.
                if (available < count) throw std::runtime_error("Incomplete audio sample rate conversion");
                std::copy_n(samples, count, audio[c] + start);
                std::move(samples + count, samples + available, samples);
            }
            carry = available - count;
        }
    }
    int latency() const noexcept override { return delay; }
    double tail() const noexcept override { return tailSeconds; }
    void describe(SlotOptions& result) const override { inner->describe(result); }
    std::uint64_t estimatedBytes() const noexcept override
    {
        return inner->estimatedBytes() + sizeof(float) * (native[0].size() + native[1].size()
            + output[0].size() + output[1].size());
    }
private:
    Converter ingress, egress;
    int chunk, nativeCapacity, outputCapacity, carry = 0, delay = 0;
    double tailSeconds = 0;
    std::array<std::vector<float>, 2> native, output;
    std::unique_ptr<LocalRender> inner;
};
}

std::unique_ptr<LocalRender> atFileRate(double host, double file, int block, int channels,
    const std::function<std::unique_ptr<LocalRender>(int)>& prepare)
{
    if (std::abs(host - file) < .0005) return prepare(block);
    return std::make_unique<ConvertedRender>(host, file, block, channels, prepare);
}
}
