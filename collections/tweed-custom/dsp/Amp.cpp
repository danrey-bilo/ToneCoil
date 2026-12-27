// A single portable instance owns the complete '57 combo and one shared bypass.
#include "abi/Slot.h"
#include "audio/Blocks.h"
#include "audio_scratch.h"
#include "Circuit.inc"
#include "Combo.h"

namespace {
constexpr auto ampCount = std::size(controlSpecs);

class Module {
public:
    static const char* id() { return effectId; }
    static auto choices() { return sunset::cabinet::Effect::choices(); }
    static std::span<const tonecoil_control_spec_v1> controls() {
        static const auto specs = []{
            const auto back = sunset::cabinet::Effect::controls();
            std::vector<tonecoil_control_spec_v1> list(std::begin(controlSpecs),std::end(controlSpecs));
            list.insert(list.end(), back.begin(), back.end());
            return list;
        }();
        return specs;
    }
    static uint32_t latency() { return sunset::cabinet::Effect::latency(); }
    static bool bypassed() { return false; }
    double tail() const { return .1 + combo.speaker.tail() + (combo.loadActive() ? 2.0 : 0.0); }
    bool controlVisible(uint32_t index) const {
        return index < ampCount || combo.speaker.controlVisible(index-ampCount);
    }

    void prepare(sunset::Format format, std::span<const uint32_t> selection, std::span<const double> values) {
        stereo = format.channels == 2;
        for (size_t i = 0; i < ampCount; ++i) apply(i, values[i]);
        circuit.prepare(static_cast<float>(format.rate));
        for (const auto& bank : rateBanks)
            if (bank.rate == static_cast<float>(format.rate)) initial = bank.words.data();
        combo.prepare(format.rate, selection, values.subspan(ampCount));
        slew = static_cast<float>(1.0 / (format.rate * 0.004));
        pad = sensitivity;
    }

    void apply(uint32_t index, double value) {
        if (index >= ampCount) {
            combo.speaker.apply(index-ampCount, value);
        } else if (index == padIndex) {
            sensitivity = value >= 1.5 ? 0.501187234f : 1.f;
        } else {
            if (controlSpecs[index].step == 1) value = std::round(value);
            circuit.set(index, static_cast<float>(value));
        }
    }

    void suspend() {
        // The native reset leaves analogue filter history in the network.
        // Re-seed in-place from the read-only sample-rate bank, retaining all
        // current knobs and avoiding any allocation in the audio callback.
        if (!initial) return;
        for (auto& channel : circuit.raw.channels) {
            channel.loadCanonical(initial);
            for (unsigned j=0; j<Layout::regionCount; ++j)
                if (Layout::scratch[j]) std::fill_n(channel.words(j),Layout::sizes[j],0u);
        }
        circuit.update();
        circuit.reset();
        combo.clearHistory();
        pad = sensitivity;
        linked = true;
    }

    bool process(float* left, float* right, uint32_t frames) {
        return sunset::processBlocks(left, right, frames, stereo, [this](float* signal, uint32_t count) {
            if (pad != sensitivity || pad != 1.f) {
                for (uint32_t i=0; i<count; ++i) {
                    pad += std::clamp(sensitivity-pad,-slew,slew);
                    signal[2*i] *= pad;
                    signal[2*i+1] *= pad;
                }
            }
            amplify(signal,count);
            combo.processLoad(signal,count);
            if (!stereo && combo.loadActive()) {
                for (uint32_t i=0; i<count; ++i)
                    signal[2*i] = signal[2*i+1] = sunset::monoSample(signal[2*i],signal[2*i+1]);
            }
            return combo.speaker.process(signal,count);
        });
    }

private:
    // The usual guitar input is duplicated to both lanes. Run one circuit while
    // both histories are identical. The cabinet always processes both microphones.
    void amplify(float* signal, uint32_t count) {
        if (linked && stereo) {
            for (uint32_t i=0; i<count; ++i) {
                if (std::memcmp(signal+2*i,signal+2*i+1,sizeof(float)) == 0) continue;
                // First true stereo sample. All backing regions were allocated in prepare().
                // Preserve IIR history across the transition, including in-flight knob slews.
                auto& l = circuit.raw.channels[0];
                auto& r = circuit.raw.channels[1];
                for (unsigned j=0; j<l.regionSizes.size(); ++j)
                    if (l.regionSizes[j]) std::copy_n(l.words(j),l.regionSizes[j],r.words(j));
                r.relink();
                linked = false;
                break;
            }
        }
        if (!linked) {
            circuit.process(signal,count);
            return;
        }
        std::array<float,sunset::blockFrames> in, out;
        for (uint32_t i=0; i<count; ++i) in[i]=signal[2*i];
        // Preserve the original circuit's 64-sample packet boundaries for odd host blocks.
        for (uint32_t start=0; start<count;) {
            const auto n=std::min(count-start,64u-circuit.phase);
            circuit.raw.mono(0,in.data()+start,out.data()+start,n);
            circuit.phase=(circuit.phase+n)%64;
            start+=n;
        }
        for (uint32_t i=0; i<count; ++i) signal[2*i]=signal[2*i+1]=out[i];
    }

    Circuit circuit;
    const uint32_t* initial{};
    sunset::Combo combo;
    float sensitivity{1}, pad{1}, slew{};
    bool linked{true}, stereo{};
};
}
#include "abi/Exports.inc"

extern "C" __attribute__((export_name("tc_suspend"))) void tc_suspend() {
    slot().effect.suspend();
}
