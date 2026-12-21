#include "core/audio/ChannelConverter.h"
#include "core/audio/LocalLevels.h"
#include "core/audio/NamMode.h"
#include "core/audio/LocalOutput.h"
#include "infrastructure/audio/PortableCompiler.h"
#define WASM_API_EXTERN
#include <wasmtime.h>
#include <array>
#include <cmath>
#include <fstream>
#include <future>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {
using namespace tonecoil;

// Each bridge reports five samples of latency. Each member halves the first
// sample on both planes. The host must keep the bridge and member buffers apart.
constexpr std::string_view guest = R"wat(
(module
  (import "tonecoil" "render_block" (func $render (param i32 i32 i32 i32)))
  (memory (export "memory") 1)
  (data (i32.const 4096) "probe\00")
  (data (i32.const 32) "test.shared.v1\00")
  (data (i32.const 64) "mode\00")
  (data (i32.const 72) "Mode\00")
  (data (i32.const 80) "Normal\00")
  (data (i32.const 88) "Wide\00")
  (data (i32.const 96) "\50\00\00\00\58\00\00\00")
  (data (i32.const 128) "\40\00\00\00\48\00\00\00\02\00\00\00\00\00\00\00\60\00\00\00")
  (data (i32.const 176) "trim\00")
  (data (i32.const 184) "Trim\00")
  (global $selected (mut i32) (i32.const 0))
  (global $choices i32 (i32.const 1))
  (global $ready i32 (i32.const 1))
  (func (export "_initialize")
    (memory.copy (i32.const 148) (i32.const 128) (i32.const 20))
    (i32.store (i32.const 256) (i32.const 176))
    (i32.store (i32.const 260) (i32.const 184))
    (f64.store (i32.const 280) (f64.const 2))
    (f64.store (i32.const 288) (f64.const 0.125)))
  (func (export "tc_abi") (result i32) i32.const 1)
  (func (export "tc_id") (result i32) i32.const 4096)
  (func (export "tc_choice_count") (result i32) global.get $choices)
  (func (export "tc_choices") (result i32) i32.const 128)
  (func (export "tc_choose") (param i32 i32) (result i32)
    (global.set $selected (local.get 1)) i32.const 1)
  (func (export "tc_current_choice") (param i32) (result i32) global.get $selected)
  (func (export "tc_control_count") (result i32) i32.const 1)
  (func (export "tc_controls") (result i32) i32.const 256)
  (func (export "tc_bypassed") (export "tc_latency") (result i32) i32.const 0)
  (func (export "tc_set") (param i32 f64) (result i32) i32.const 1)
  (func (export "tc_current_control") (param i32) (result f64) f64.const 0)
  (func (export "tc_can_apply") (param i32) (result i32) i32.const 0)
  (func (export "tc_apply") (param i32 f64))
  (func (export "tc_tail") (result f64) f64.const 0)
  (func (export "tc_prepare") (param f64 i32 i32) (result i32) i32.const 1)
  (func (export "tc_plane") (param i32) (result i32)
    (i32.add (i32.const 512) (i32.mul (local.get 0) (i32.const 128))))
  (func (export "tc_process") (param i32) (result i32) i32.const 0)
  (func (export "tc_domain") (result i32) i32.const 32)
  (func (export "tc_block_size") (result i32) i32.const 8)
  (func (export "tc_native")
    (f32.store (i32.const 512) (f32.mul (f32.const 0.5) (f32.load (i32.const 512))))
    (f32.store (i32.const 640) (f32.mul (f32.const 0.5) (f32.load (i32.const 640)))))
  (func (export "tc_bridge_setup") (param f64 i32 i32) (result i32) i32.const 5)
  (func (export "tc_bridge_plane") (param i32) (result i32)
    (i32.add (i32.const 1024) (i32.mul (local.get 0) (i32.const 128))))
  (func (export "tc_bridge_process") (param i32)
    (call $render (i32.const -1) (i32.const 1024) (i32.const 1152) (local.get 0)))
  (func (export "tc_group_members") (param i32) (result i32) i32.const 1)
  (func (export "tc_member_id") (param i32) (result i32)
    (i32.add (i32.const 2048) (i32.mul (local.get 0) (i32.const 65))))
  (func (export "tc_prime_group") (result i32) global.get $ready))
)wat";

std::vector<uint8_t> assemble(std::string_view original, std::string_view replacement) {
    std::string source(guest);
    if (!original.empty()) source.replace(source.find(original), original.size(), replacement);
    wasm_byte_vec_t bytes{};
    if (auto* error = wasmtime_wat2wasm(source.data(), source.size(), &bytes)) {
        wasm_byte_vec_t message{};
        wasmtime_error_message(error, &message);
        std::cerr.write(message.data, message.size);
        wasm_byte_vec_delete(&message);
        wasmtime_error_delete(error);
        throw std::runtime_error("Invalid WebAssembly fixture");
    }
    const std::unique_ptr<wasm_byte_vec_t, decltype(&wasm_byte_vec_delete)> release(&bytes, wasm_byte_vec_delete);
    const auto* begin = reinterpret_cast<const uint8_t*>(bytes.data);
    return {begin, begin + bytes.size};
}

EffectModule probe(std::string_view original = {}, std::string_view replacement = {}) {
    EffectModule module{.effectId = "probe"};
    const auto bytes = assemble(original, replacement);
    module.program = portable::compile(bytes, module.effectId, std::string(original) + "=" + std::string(replacement));
    return module;
}

void checkDomain() {
    auto first = probe();
    first.values = {{"mode", 0}};
    first.controls = {{"trim", 1.5}};
    const EffectModule split{.effectId = converter::splitId};
    AudioEngine engine;
    std::string error;
    if (!engine.prepare(44100, 8, 2, error)) throw std::runtime_error(error);
    const auto shared = engine.loadAvailableSlots({first, split, first}, error);
    if (!error.empty()) throw std::runtime_error(error);
    if (shared.options.size() != 3 || shared.latencySamples != 5 || shared.estimatedBytes < 2 * 65536)
        throw std::runtime_error("Compatible slots failed to share one bridge");

    std::array<float, 8> left{1.f, .75f}, right{-.5f, .25f};
    float* planes[]{left.data(), right.data()};
    if (engine.process(planes, 2, 8) || left[0] != .25f || left[1] != .75f || left != right)
        throw std::runtime_error("Wrong audio from shared portable domain");

    const auto independent = probe("test.shared.v1", "test.separate.v1");
    for (const auto& other : {independent, probe("i32.const 8)", "i32.const 16)")}) {
        const auto separate = engine.loadAvailableSlots({first, other}, error);
        if (!error.empty() || separate.latencySamples != 10)
            throw std::runtime_error("Incompatible slots shared a bridge");
    }
    const auto failed = probe("$ready i32 (i32.const 1)", "$ready i32 (i32.const 0)");
    const auto partial = engine.loadAvailableSlots({failed, split, independent}, error);
    if (error.empty() || partial.options.size() != 1 || partial.options.front().number != 3 ||
        partial.latencySamples != 5 || engine.setSlotBypassed(1, true) || engine.setSlotBypassed(2, true) ||
        !engine.setSlotBypassed(3, true))
        throw std::runtime_error("Rejected group left stale slots in the active chain");
}

void checkResourceLimits() {
    struct CostlyRender : LocalRender {
        std::uint64_t estimatedBytes() const noexcept override { return GraphBudget::limit / 2; }
        void process(float* const* audio, int channels, int count) override {
            for (int c = 0; c < channels; ++c)
                for (int i = 0; i < count; ++i) audio[c][i] *= .5f;
        }
    };
    const EffectModule costly{.effectId = "fixture",
        .localFactory = [](double, int, int, const ChoiceValues&) { return std::make_unique<CostlyRender>(); }};
    AudioEngine engine;
    std::string error;
    if (!engine.prepare(48000, 8, 2, error) || !engine.setChain({costly}, error)) throw std::runtime_error(error);
    if (engine.setChain({costly, costly}, error) || error.empty())
        throw std::runtime_error("Combined graph cost exceeded the budget");
    std::array<float, 8> left{1.f}, right{-.5f};
    float* planes[]{left.data(), right.data()};
    if (engine.process(planes, 2, 8) || left[0] != .5f || right[0] != -.25f)
        throw std::runtime_error("Over-budget replacement destroyed the active chain");

    // The guest's normal, non-grouped process function returns zero to report failure.
    auto failure = probe("tc_domain", "no_domain");
    failure.slotNumber = 7;
    if (!engine.setChain({failure}, error)) throw std::runtime_error(error);
    if (engine.process(planes, 2, 8) != 7 || engine.process(planes, 2, 8) != 7
        || left[0] != .5f || right[0] != -.25f)
        throw std::runtime_error("Portable render failure lost the dry signal or slot number");

    auto a = std::async(std::launch::async, [] { return probe().program; });
    auto b = std::async(std::launch::async, [] { return probe().program; });
    auto c = std::async(std::launch::async, [] { return probe("test.shared.v1", "other.group").program; });
    auto first = a.get();
    if (!first || b.get() != first || c.get() == first)
        throw std::runtime_error("Concurrent portable releases did not share by revision");
}

void checkLocalLevels() {
    using namespace localAudio;
    struct Square : LocalRender {
        void process(float* const* audio, int channels, int count) override {
            for (int c = 0; c < channels; ++c)
                for (int i = 0; i < count; ++i) audio[c][i] *= audio[c][i];
        }
    };
    const auto factory = [](double, int, int, const ChoiceValues&) { return std::make_unique<Square>(); };
    const std::string hash(64, 'a');
    EffectModule nam{.effectId = namPrefix + hash, .localFactory = factory};
    EffectModule ir{.effectId = irPrefix + hash, .localFactory = factory};
    const std::string nextHash(64, 'b');
    if (!canKeepTrim(ir.effectId, irPrefix + nextHash) || !canKeepTrim(nam.effectId, namPrefix + nextHash)
        || canKeepTrim(ir.effectId, nam.effectId) || canKeepTrim(nam.effectId, ir.effectId)
        || canKeepTrim(ir.effectId, "factory"))
        throw std::runtime_error("Incorrect local trim transfer");
    AudioEngine engine;
    std::string error;
    const auto reject = [&](EffectModule module, const char* key, double db) {
        module.controls[key] = db;
        if (engine.setChain({module}, error) || error.empty())
            throw std::runtime_error("Invalid local level accepted");
    };
    reject(ir, liteMatchKey, 0.);
    reject(ir, outputKey, minOutputDb - .01);
    reject(ir, outputKey, maxOutputDb + .01);
    reject(ir, outputKey, std::numeric_limits<double>::quiet_NaN());
    reject(nam, matchKey, std::numeric_limits<double>::quiet_NaN());
    reject(nam, liteMatchKey, std::numeric_limits<double>::infinity());
    if (!engine.prepare(48000, 256, 2, error)) throw std::runtime_error(error);
    reject(nam, liteMatchKey, minMatchDb - .01);
    reject(ir, matchKey, maxMatchDb + .01);
    const auto load = [&](const EffectModule& module, bool trim) {
        const auto report = engine.loadAvailableSlots({module}, error);
        if (!error.empty() || report.options.size() != 1) throw std::runtime_error(error);
        const auto& controls = report.options.front().controls;
        if (controls.size() != (trim ? 1u : 0u)
            || (trim && (controls.front().id != outputKey || !controls.front().live
                || controls.front().minimum != -60. || controls.front().maximum != 12.
                || controls.front().value != 0. || controls.front().step != .1))
            || engine.setLiveControl(1, matchKey, 1.) || engine.setLiveControl(1, liteMatchKey, 1.))
            throw std::runtime_error("Unexpected local level control");
    };
    const auto play = [&](float gain, float start = -1.f) {
        std::array<float, 256> left, right;
        left.fill(.5f);
        right.fill(-.25f);
        float* planes[]{left.data(), right.data()};
        if (engine.process(planes, 2, 256) || std::abs(left.back() - .25f * gain) > 1.e-6f
            || std::abs(right.back() - .0625f * gain) > 1.e-6f)
            throw std::runtime_error("Wrong local post-render gain");
        // At 48 kHz, the 5 ms ramp is halfway through on the 120th sample.
        if (start >= 0.f && std::abs(left[119] - .125f * (start + gain)) > 1.e-5f)
            throw std::runtime_error("Local output did not ramp");
    };
    load(nam, true);
    play(1.f);
    load(ir, true);
    play(1.f);
    const double twice = 20. * std::log10(2.);
    nam.controls = {{matchKey, -twice}, {liteMatchKey, twice}, {outputKey, -twice}};
    load(nam, true);
    play(.25f);
    if (!engine.setLiveControl(1, outputKey, 0.)) throw std::runtime_error("NAM trim unavailable");
    play(.5f, .25f);
    nam.values[modeKey] = liteMode;
    load(nam, true);
    play(1.f);
    ir.controls = {{matchKey, twice}, {outputKey, -twice}};
    load(ir, true);
    play(1.f);
    if (!engine.setLiveControl(1, outputKey, -2. * twice)) throw std::runtime_error("IR trim unavailable");
    play(.5f, 1.f);
    if (!engine.setLiveControl(1, outputKey, 0.)) throw std::runtime_error("IR reset unavailable");
    play(2.f, .5f);
    ir.effectId = "factory";
    load(ir, false);
    play(1.f);

    // A prepared graph can keep playing after releasing the imported file.
    auto file = std::make_shared<int>();
    std::weak_ptr<int> snapshot = file;
    EffectModule fixed{.effectId = irPrefix + hash, .localFactory =
        [file](double, int, int, const ChoiceValues&) { return std::make_unique<Square>(); }};
    file.reset();
    engine.loadAvailableSlots({fixed}, error, nullptr, AudioEngine::Selection::discard);
    fixed.localFactory = {};
    if (!error.empty() || !snapshot.expired()) throw std::runtime_error("Graph retained the source file");
    play(1.f);
}

void checkNamRouting() {
    struct Invert final : LocalRender {
        int preparedChannels = 0;
        int renderedChannels = 0;
        void process(float* const* audio, int channels, int count) override {
            renderedChannels = channels;
            for (int c = 0; c < channels; ++c)
                for (int i = 0; i < count; ++i) audio[c][i] = -audio[c][i];
        }
    };
    using Route = ChannelProcessing;
    for (auto route : {Route::mono, Route::left, Route::right, Route::full}) {
        AudioEngine engine;
        std::string error;
        Invert* render = nullptr;
        const EffectModule module{.effectId = localAudio::namPrefix + std::string(64, 'c'),
            .localFactory = [&](double, int, int channels, const ChoiceValues&) {
                auto result = std::make_unique<Invert>();
                render = result.get();
                render->preparedChannels = channels;
                return result;
            }, .channelProcessing = route};
        if (!engine.prepare(48000, 64, 2, error) || !engine.setChain({module}, error))
            throw std::runtime_error(error);
        std::array<float, 64> left, right;
        left.fill(.25f);
        right.fill(.5f);
        float* audio[]{left.data(), right.data()};
        const int expected = route == Route::full ? 2 : 1;
        if (engine.process(audio, 2, 64) || !render || render->preparedChannels != expected
            || render->renderedChannels != expected)
            throw std::runtime_error("Incorrect number of NAM channels");
        for (size_t i = 0; i < left.size(); ++i)
            if (left[i] != (route == Route::right ? .25f : -.25f)
                || right[i] != (route == Route::mono ? -.25f : route == Route::left ? .5f : -.5f))
                throw std::runtime_error("NAM changed the wrong channel on route " + std::to_string(int(route))
                    + " L=" + std::to_string(left[i]) + " R=" + std::to_string(right[i]));
    }
}

void checkInvalidSettings() {
    AudioEngine engine;
    std::string error;
    if (!engine.prepare(44100, 8, 2, error)) throw std::runtime_error(error);
    auto continuous = probe("f64.const 0.125", "f64.const 0");
    continuous.controls = {{"trim", 1.234}};
    if (!engine.setChain({continuous}, error))
        throw std::runtime_error("Continuous control rejected: " + error);
    auto invalidControl = probe();
    invalidControl.controls = {{"trim", 2.5}};
    for (const auto& invalid : {probe("test.shared.v1", ""), probe("i32.const 8)", "i32.const 0)"),
                                probe("i32.const 8)", "i32.const 4097)"), probe("mode", "bad key"),
                                probe("$choices i32 (i32.const 1)", "$choices i32 (i32.const 2)"),
                                probe("f64.const 0.125", "f64.const -1"),
                                probe("f64.const 0.125", "f64.const inf"), invalidControl}) {
        if (engine.setChain({invalid}, error) || error.empty())
            throw std::runtime_error("Invalid portable domain or parameter accepted");
    }
}
}

int main(int argc, char** argv) {
    try {
        if (argc == 3 && std::string_view(argv[1]) == "--write-guest") {
            const auto bytes = assemble("probe", argv[2]);
            std::ofstream output("module.wasm", std::ios::binary);
            output.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
            output.close();
            return output ? 0 : 1;
        }
        if (argc != 1) return 1;
        checkDomain();
        checkResourceLimits();
        checkLocalLevels();
        checkNamRouting();
        checkInvalidSettings();
    }
    catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
