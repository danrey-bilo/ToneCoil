#pragma once

#include <juce_dsp/juce_dsp.h>
#include <algorithm>
#include <array>
#include <memory>
#include <vector>

namespace tonecoil::localAudio
{
struct ImpulseTail {
    virtual ~ImpulseTail() = default;
    virtual void process(juce::dsp::AudioBlock<float>, juce::AudioBuffer<float>&) noexcept = 0;
};

// Each range starts two hops into the impulse. One hop collects samples,
// the other spreads the products over successive callbacks.
template<int order>
class PartitionedTail final : public ImpulseTail
{
    static constexpr int fftSize = 1 << order;
    static constexpr int hop = fftSize / 2;
    static constexpr int bins = hop + 1;
    struct Spectrum {
        alignas(32) std::array<float, bins> real{};
        alignas(32) std::array<float, bins> imag{};

        void accumulate(const Spectrum& a, const Spectrum& b) noexcept
        {
            // Read each input and filter bin once. The last (Nyquist) bin
            // sits outside the vector groups because the FFT is real.
            size_t i = 0;
           #if JUCE_USE_SIMD
            using V = juce::dsp::SIMDRegister<float>;
            for (; i + V::size() <= bins; i += V::size()) {
                const auto ar = V::fromRawArray(a.real.data() + i);
                const auto ai = V::fromRawArray(a.imag.data() + i);
                const auto br = V::fromRawArray(b.real.data() + i);
                const auto bi = V::fromRawArray(b.imag.data() + i);
                auto* re = real.data() + i;
                auto* im = imag.data() + i;
                (V::fromRawArray(re) + ar * br - ai * bi).copyToRawArray(re);
                (V::fromRawArray(im) + ar * bi + ai * br).copyToRawArray(im);
            }
           #endif
            for (; i < bins; ++i) {
                real[i] = real[i] + a.real[i] * b.real[i] - a.imag[i] * b.imag[i];
                imag[i] = imag[i] + a.real[i] * b.imag[i] + a.imag[i] * b.real[i];
            }
        }
    };
    struct Lane {
        // While one buffer is played and refilled, the other holds the
        // previous input, then the output due on the next hop.
        std::array<std::array<float, hop>, 2> samples{};
        std::array<float, hop> overlap{};
        Spectrum sum;
        std::vector<Spectrum> history;
        std::vector<unsigned char> active;
        bool haveProducts = false;
    };

public:
    static constexpr int head = 2 * hop;

    static std::uint64_t storage(std::uint64_t frames, unsigned kernels, unsigned channels)
    {
        if (frames <= head) return 0;
        const auto parts = (frames - head + hop - 1) / hop;
        return sizeof(PartitionedTail) + (kernels + channels) * parts * sizeof(Spectrum) + channels * parts;
    }

    PartitionedTail(const juce::AudioBuffer<float>& ir, int outputs, int end)
        : channels(outputs), parts((end - head + hop - 1) / hop),
          kernels(outputs == 1 ? 1 : ir.getNumChannels())
    {
        for (int c = 0; c < channels; ++c) {
            lanes[c].history.resize(parts);
            lanes[c].active.resize(parts);
        }
        for (int c = 0; c < kernels; ++c) {
            filters[c].resize(parts);
            for (int i = 0; i < parts; ++i) {
                const int start = head + i * hop;
                transform(ir.getReadPointer(c, start), std::min(hop, end - start), filters[c][i]);
            }
        }
    }

    void process(juce::dsp::AudioBlock<float> input, juce::AudioBuffer<float>& wet) noexcept override
    {
        const int frames = static_cast<int>(input.getNumSamples());
        for (int start = 0; start < frames;) {
            const int count = std::min(hop - position, frames - start);
            for (int c = 0; c < channels; ++c) {
                auto* data = lanes[c].samples[playing].data() + position;
                auto* out = wet.getWritePointer(c, start);
                const auto* in = input.getChannelPointer(c) + start;
                for (int j = 0; j < count; ++j) {
                    out[j] += data[j];
                    data[j] = in[j];
                }
            }
            // Stagger the four stereo transforms. A large host block may
            // cross several boundaries, so always run them in signal order.
            const int end = position + count;
            const auto due = [&](int offset) { return position <= offset && offset < end; };
            if (due(0)) analyse(lanes[0]);
            if (channels == 2 && due(hop / 16)) analyse(lanes[1]);
            const int first = completedParts(position);
            const int stop = completedParts(end);
            for (int part = first; part < stop; ++part) {
                int source = newest + part;
                if (source >= parts) source -= parts;
                for (int c = 0; c < channels; ++c) {
                    const int direct = kernels == 4 ? 3 * c : kernels == 1 ? 0 : c;
                    if (lanes[c].active[source]) {
                        lanes[c].sum.accumulate(lanes[c].history[source], filters[direct][part]);
                        lanes[c].haveProducts = true;
                    }
                    if (kernels == 4 && lanes[1 - c].active[source]) {
                        lanes[c].sum.accumulate(lanes[1 - c].history[source], filters[2 - c][part]);
                        lanes[c].haveProducts = true;
                    }
                }
            }
            if (due(14 * hop / 16)) synthesise(lanes[0]);
            if (channels == 2 && due(15 * hop / 16)) synthesise(lanes[1]);
            position = end;
            if (position == hop) {
                playing = 1 - playing;
                newest = newest == 0 ? parts - 1 : newest - 1;
                position = 0;
            }
            start += count;
        }
    }

private:
    int completedParts(int offset) const noexcept
    {
        constexpr int margin = hop / 8;
        constexpr int span = hop - 2 * margin;
        return std::clamp(offset - margin, 0, span) * parts / span;
    }

    void transform(const float* data, int length, Spectrum& destination) noexcept
    {
        std::copy_n(data, length, scratch.data());
        std::fill(scratch.begin() + length, scratch.begin() + fftSize, 0.f);
        fft.performRealOnlyForwardTransform(scratch.data(), true);
        for (int i = 0; i < bins; ++i) {
            destination.real[i] = scratch[2 * i];
            destination.imag[i] = scratch[2 * i + 1];
        }
    }

    void analyse(Lane& lane) noexcept
    {
        const auto& input = lane.samples[1 - playing];
        lane.active[newest] = std::any_of(input.begin(), input.end(), [](float x) { return x != 0.f; });
        if (lane.active[newest]) transform(input.data(), hop, lane.history[newest]);
    }

    void synthesise(Lane& lane) noexcept
    {
        auto& output = lane.samples[1 - playing];
        if (!lane.haveProducts) {
            // The previous hop may still ring even when all inputs to
            // this one were silent. Drain it before skipping the FFT.
            output = lane.overlap;
            lane.overlap.fill(0.f);
            return;
        }
        lane.haveProducts = false;
        for (int i = 0; i < bins; ++i) {
            scratch[2 * i]     = lane.sum.real[i];
            scratch[2 * i + 1] = lane.sum.imag[i];
        }
        fft.performRealOnlyInverseTransform(scratch.data());
        for (int i = 0; i < hop; ++i) {
            output[i] = scratch[i] + lane.overlap[i];
            lane.overlap[i] = scratch[hop + i];
        }
        lane.sum.real.fill(0.f);
        lane.sum.imag.fill(0.f);
    }

    const int channels, parts, kernels;
    int position = 0, newest = 0, playing = 0;
    juce::dsp::FFT fft{order};
    std::array<float, 2 * fftSize> scratch{};
    std::array<Lane, 2> lanes;
    std::array<std::vector<Spectrum>, 4> filters;
};

// A direct 64-tap filter covers the attack. Short impulses need no large FFT.
using Early = PartitionedTail<6>;
using Middle = PartitionedTail<9>;
using Late = PartitionedTail<12>;
using Wide = PartitionedTail<13>;
constexpr int lateThreshold = 65536;

// Keep the longest FFT out of short callbacks. Larger blocks can absorb
// the transform in exchange for fewer products per sample.
template<typename Add>
void impulseRanges(std::uint64_t frames, int block, Add add)
{
    const bool wide = block >= 128;
    const int split = wide ? Wide::head : Late::head;
    if (frames > Early::head)
        add.template operator()<Early>(std::min<std::uint64_t>(frames, Middle::head));
    if (frames > Middle::head)
        add.template operator()<Middle>(frames > lateThreshold ? split : frames);
    if (frames > lateThreshold) {
        if (wide) add.template operator()<Wide>(frames);
        else add.template operator()<Late>(frames);
    }
}
}
