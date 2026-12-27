#include "Amplifier.h"
#include "Modulation.h"
#include "SpeakerLoad.h"
#include "jc120_module.h"

namespace velvet::amp {
namespace {

constexpr const char* offOn[]{"Off", "On"};
constexpr const char* modulation[]{"Chorus", "Off", "Vibrato"};
constexpr const char* loadModels[]{"Matched", "Manual", "Off"};
constexpr tonecoil_choice_spec_v1 choiceSpecs[]{
    {"Bright_Roland120", "Bright", 2, 1, offOn},
    {"VibChr_Roland120", "Vibrato / Chorus", 3, 1, modulation},
    {"Bypass", "Bypass", 2, 0, offOn},
    {"load.model", "Speaker Load", 3, 2, loadModels},
};
constexpr tonecoil_control_spec_v1 controlSpecs[]{
    {"Volume_Roland120", "Volume", "", 0, 10, 0.001, 2.0},
    {"Distortion_Roland120", "Distortion", "", 0, 10, 0.001, 0.0},
    {"Reverb_Roland120", "Reverb", "", 0, 10, 0.001, 2.890625},
    {"Treble_Roland120", "Treble", "", 0, 10, 0.001, 5.078125},
    {"Mid_Roland120", "Mid", "", 0, 10, 0.001, 5.0},
    {"Bass_Roland120", "Bass", "", 0, 10, 0.001, 5.0},
    {"Speed_Roland120", "Speed", "", 0, 10, 0.001, 5.0},
    {"Depth_Roland120", "Depth", "", 0, 10, 0.001, 5.0},
    {"load.frequency", "Frequency", "Hz", 40, 250, 1, 90},
    {"load.peak", "Peak", "dB", 0, 15, 0.1, 6},
    {"load.q", "Resonance Q", "", 0.4, 4, 0.01, 1},
    {"load.output", "Output", "dB", -18, 12, 0.1, 0},
};
constexpr size_t ampControlCount = 8;

}

struct Effect::State {
    reyfx::Jc120Module circuit;
    Modulation modulation;
    SpeakerLoad load;
};

Effect::Effect() : state(std::make_unique<State>()) {}
Effect::~Effect() = default;

std::span<const tonecoil_choice_spec_v1> Effect::choices() { return choiceSpecs; }
std::span<const tonecoil_control_spec_v1> Effect::controls() { return controlSpecs; }
bool Effect::bypassed() const { return state->circuit.controls[10] > 0.0f; }

double Effect::tail() const {
    if (bypassed()) return 0.0;
    const double spring = state->circuit.controls[3] == 0 ? 0.0 : 4.0;
    return spring + state->modulation.tail() + state->load.tail();
}

bool Effect::controlVisible(uint32_t index) const {
    return index < ampControlCount || state->load.adjustable();
}

void Effect::prepare(double rate, std::span<const uint32_t> selection, std::span<const double> values) {
    auto& circuit = state->circuit;
    circuit.set(0, float(selection[0]));
    circuit.set(9, 1.0f); // Use the separate stereo modulation.
    circuit.set(10, float(selection[2]));
    for (unsigned index = 0; index < 6; ++index)
        circuit.set(index + 1, float(values[index]));
    circuit.prepare(float(rate));
    state->modulation.prepare(static_cast<Modulation::Mode>(selection[1]), rate, values[6], values[7]);
    state->load.prepare(static_cast<SpeakerLoad::Mode>(selection[3]), rate, values.subspan(ampControlCount));
}

void Effect::clearHistory() {
    state->circuit.reset();
    state->modulation.clearHistory();
    state->load.clearHistory();
}

void Effect::apply(uint32_t index, double value) {
    if (index == 6) state->modulation.setSpeed(value);
    else if (index == 7) state->modulation.setDepth(value);
    else if (index < ampControlCount) state->circuit.set(index + 1, float(value));
    else state->load.set(index - ampControlCount, value);
}

void Effect::process(float* interleaved, uint32_t frames) {
    state->circuit.process(interleaved, frames);
    if (!bypassed()) {
        state->modulation.process(interleaved, frames);
        state->load.process(interleaved, frames);
    }
}

} // namespace velvet::amp
