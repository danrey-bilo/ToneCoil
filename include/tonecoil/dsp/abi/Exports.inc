// One effect per WASM instance.
#define TC_DSP_EXPORT(name) extern "C" __attribute__((export_name(#name)))
namespace {
tonecoil::dsp::Slot<Module>& slot() { static tonecoil::dsp::Slot<Module> state; return state; }
static_assert(sizeof(tonecoil_choice_spec_v1) == 20 && sizeof(tonecoil_control_spec_v1) == 48);
}
TC_DSP_EXPORT(tc_abi) int tc_abi() { return 1; }
TC_DSP_EXPORT(tc_id) const char* tc_id() { return Module::id(); }
TC_DSP_EXPORT(tc_choice_count) uint32_t tc_choice_count() { return slot().selection.size(); }
TC_DSP_EXPORT(tc_choices) const tonecoil_choice_spec_v1* tc_choices() { return slot().effect.choices().data(); }
TC_DSP_EXPORT(tc_choose) int tc_choose(uint32_t index, uint32_t value) {
    auto& state = slot();
    if (state.frames || index >= state.selection.size() || value >= state.effect.choices()[index].item_count) return 0;
    state.selection[index] = value;
    return 1;
}
TC_DSP_EXPORT(tc_control_count) uint32_t tc_control_count() { return slot().values.size(); }
TC_DSP_EXPORT(tc_controls) const tonecoil_control_spec_v1* tc_controls() { return slot().effect.controls().data(); }
TC_DSP_EXPORT(tc_set) int tc_set(uint32_t index, double value) {
    auto& state = slot();
    if (state.frames || index >= state.values.size() || !std::isfinite(value)) return 0;
    const auto& spec = state.effect.controls()[index];
    if (value < spec.minimum || value > spec.maximum) return 0;
    state.values[index] = value;
    return 1;
}
TC_DSP_EXPORT(tc_prepare) int tc_prepare(double rate, uint32_t frames, uint32_t channels) {
    try { return slot().prepare(rate, frames, channels); } catch (...) { return 0; }
}
TC_DSP_EXPORT(tc_current_choice) uint32_t tc_current_choice(uint32_t index) {
    const auto& choices = slot().selection;
    return index < choices.size() ? choices[index] : 0;
}
TC_DSP_EXPORT(tc_current_control) double tc_current_control(uint32_t index) {
    const auto& values = slot().values;
    return index < values.size() && slot().effect.controlVisible(index) ? values[index] : std::numeric_limits<double>::quiet_NaN();
}
TC_DSP_EXPORT(tc_can_apply) int tc_can_apply(uint32_t index) {
    return index < slot().values.size() && slot().effect.controlVisible(index);
}
TC_DSP_EXPORT(tc_apply) void tc_apply(uint32_t index, double value) {
    auto& state = slot();
    if (!state.frames || index >= state.values.size() || !std::isfinite(value)) return;
    const auto& spec = state.effect.controls()[index];
    if (value < spec.minimum || value > spec.maximum) return;
    state.effect.apply(index, value);
    state.values[index] = value;
}
TC_DSP_EXPORT(tc_plane) float* tc_plane(uint32_t ch) { return ch < 2 ? slot().audio[ch].data() : nullptr; }
TC_DSP_EXPORT(tc_bypassed) int tc_bypassed() { return slot().effect.bypassed(); }
TC_DSP_EXPORT(tc_latency) uint32_t tc_latency() { return slot().effect.latency(); }
TC_DSP_EXPORT(tc_tail) double tc_tail() { return slot().effect.tail(); }
TC_DSP_EXPORT(tc_process) int tc_process(uint32_t frames) {
    auto& state = slot();
    if (!state.frames || frames > state.frames) return 0;
    return state.effect.process(state.audio[0].data(), state.audio[state.format.channels - 1].data(), frames);
}
#undef TC_DSP_EXPORT
