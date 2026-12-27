#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>

namespace tonecoil::dsp {

// Two identical, independent mono circuits. The module explicitly opts in
// after preparing both lanes at the same rate with the same control values.
// Once inputs differ, never infer equality from a later block (even silence).
template<class Mono>
class StereoCircuit {
public:
    std::array<Mono, 2> channels;

    void prepare(float rate) {
        shared = false;
        for (auto& channel : channels) channel.prepare(rate);
    }

    void shareIdenticalInput() {
        for (size_t i = 0; i < channels[0].regions.size(); ++i)
            if (channels[0].regions[i].size() != channels[1].regions[i].size()) return;
        shared = true;
    }

    void reset() {
        for (auto& channel : channels) channel.reset();
    }

    // While both lanes share a history, the right buffer is only spare capacity.
    // State capture must reflect what a non-shared circuit would have saved.
    const Mono& stateChannel(unsigned lane) const {
        return channels.at(shared ? 0u : lane);
    }

    void rawSet(unsigned lane, unsigned index, float value) {
        channels.at(lane).set(index, value);
    }

    void mono(unsigned lane, const float* input, float* output, unsigned count) {
        if (shared) split();
        channels.at(lane).mono(input, output, count);
    }

    void process(float* audio, unsigned frames) {
        // MappedModule advances its control clock in packets of up to 64.
        // Keep the longer raw API valid without a heap allocation.
        for (unsigned offset = 0; offset < frames; offset += 1024) {
            const auto count = std::min(frames - offset, 1024u);
            auto* block = audio + offset * 2;
            if (shared && !identical(block, count)) split();
            if (count <= 64) render<64>(block, count);
            else render<1024>(block, count);
        }
    }

private:
    bool shared = false;

    static bool identical(const float* block, unsigned count) {
        for (unsigned i = 0; i < count; ++i)
            if (std::bit_cast<uint32_t>(block[i * 2]) != std::bit_cast<uint32_t>(block[i * 2 + 1])) return false;
        return true;
    }

    template<unsigned Capacity>
    void render(float* block, unsigned count) {
        std::array<float, Capacity> input, output;
        const unsigned lanes = shared ? 1u : 2u;
        for (unsigned lane = 0; lane < lanes; ++lane) {
            for (unsigned i = 0; i < count; ++i) input[i] = block[2 * i + lane];
            channels[lane].mono(input.data(), output.data(), count);
            for (unsigned i = 0; i < count; ++i) block[2 * i + lane] = output[i];
        }
        if (shared)
            for (unsigned i = 0; i < count; ++i) block[2 * i + 1] = output[i];
    }

    // One bounded copy at the first stereo sample. All destinations already
    // exist. Restore pointers into the right lane before calling its kernel.
    void split() {
        const auto& left = channels[0];
        auto& right = channels[1];
        right.w = left.w;
        for (size_t i = 1; i < left.regions.size(); ++i) {
            const auto& region = left.regions[i];
            std::copy(region.begin(), region.end(), right.regions[i].begin());
        }
        if constexpr (requires { right.previousRootAddress; }) {
            right.previousRootAddress = left.previousRootAddress;
            right.mutableRootSelections = left.mutableRootSelections;
        }
        if constexpr (requires { right.spring; }) copySpring(left.spring, right.spring);
        right.relink();
        shared = false;
    }

    template<class Spring>
    static void copySpring(const Spring& from, Spring& to) {
        // Rates, FFT plans, IR coefficients and ring sizes are fixed by prepare.
        const auto copy = [](const auto& source, auto& destination) {
            std::copy(source.begin(), source.end(), destination.begin());
        };
        if constexpr (requires { to.phase; }) to.phase = from.phase;
        for (size_t i = 0; i < from.rings.size(); ++i) copy(from.rings[i], to.rings[i]);
        to.ir.algo = from.ir.algo;
        copy(from.ir.aggregate, to.ir.aggregate);
        copy(from.ir.input, to.ir.input);
        copy(from.ir.output, to.ir.output);
        for (size_t i = 0; i < from.ir.levels.size(); ++i) {
            const auto& in = from.ir.levels[i];
            auto& out = to.ir.levels[i];
            copy(in.w, out.w);
            copy(in.order, out.order);
            copy(in.input, out.input);
            copy(in.work, out.work);
            for (size_t j = 0; j < in.future.size(); ++j) copy(in.future[j], out.future[j]);
        }
    }
};

} // namespace tonecoil::dsp
