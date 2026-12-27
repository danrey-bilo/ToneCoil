#include "ModuleDescriptors.h"
#include "PortableCompiler.h"
#include "core/audio/ParameterLimits.h"
#define WASM_API_EXTERN
#define WASI_API_EXTERN
#include <wasmtime.h>
#include <wasi.h>
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstring>
#include <mutex>
#include <stdexcept>

namespace tonecoil::portable {
namespace {
static_assert(std::endian::native == std::endian::little);
template<class T, auto Delete> using Owner = std::unique_ptr<T, decltype(Delete)>;
using Value = wasmtime_val_raw_t;
Value integer(int32_t v) { Value a{}; a.i32 = v; return a; }
Value number(double v) { Value a{}; a.f64 = v; return a; }

void check(wasmtime_error_t* error, wasm_trap_t* trap = nullptr) {
    if (!error && !trap) return;
    wasm_byte_vec_t message{};
    if (error) wasmtime_error_message(error, &message);
    else wasm_trap_message(trap, &message);
    std::string text(message.data, message.size);
    wasm_byte_vec_delete(&message);
    if (error) wasmtime_error_delete(error);
    if (trap) wasm_trap_delete(trap);
    throw std::runtime_error(text);
}
wasm_engine_t* engine() {
    static Owner<wasm_engine_t, wasm_engine_delete> shared([] {
        auto* cfg = wasm_config_new();
        wasmtime_config_wasm_exceptions_set(cfg, true);
        // Keep the platform's address-space reservation policy. The per-store
        // linear memory budget and the WASM maximum remain 256 MiB.
        return wasm_engine_new_with_config(cfg);
    }(), wasm_engine_delete);
    if (!shared) throw std::runtime_error("Portable DSP runtime unavailable");
    return shared.get();
}

class Instance final : public Render {
public:
    Instance(wasmtime_module_t* program, const std::string& id)
        : store(wasmtime_store_new(engine(), nullptr, nullptr), wasmtime_store_delete) {
        if (!store) throw std::bad_alloc();
        ctx = wasmtime_store_context(store.get());
        wasmtime_store_limiter(store.get(), 268435456, 65536, 1, 2, 1);
        Owner<wasmtime_linker_t, wasmtime_linker_delete> linker(wasmtime_linker_new(engine()), wasmtime_linker_delete);
        // Leave WASI without files, streams, arguments or environment.
        check(wasmtime_context_set_wasi(ctx, wasi_config_new()));
        check(wasmtime_linker_define_wasi(linker.get()));
        wasm_valtype_vec_t inputs{}, outputs{};
        wasm_valtype_vec_new_uninitialized(&inputs,4);
        for (size_t i=0;i<inputs.size;++i) inputs.data[i]=wasm_valtype_new_i32();
        wasm_valtype_vec_new_empty(&outputs);
        Owner<wasm_functype_t,wasm_functype_delete> callback(wasm_functype_new(&inputs,&outputs),wasm_functype_delete);
        check(wasmtime_linker_define_func(linker.get(),"tonecoil",8,"render_block",12,callback.get(),renderBlock,this,nullptr));
        wasm_trap_t* trap{};
        auto* error = wasmtime_linker_instantiate(linker.get(), ctx, program, &instance, &trap);
        check(error, trap);
        memory = exported("memory", WASMTIME_EXTERN_MEMORY).of.memory;
        call(function("_initialize", "", 0));
        if (call(function("tc_abi", "", 'i')).i32 != 1
            || stringAt(call(function("tc_id", "", 'i')).i32) != id)
            throw std::runtime_error("Portable program ID or ABI mismatch");
    }

    void validateExports() const {
        struct Signature { const char* name; const char* arguments; char result; };
        static constexpr Signature required[] {
            {"tc_choice_count", "", 'i'}, {"tc_choices", "", 'i'}, {"tc_choose", "ii", 'i'},
            {"tc_control_count", "", 'i'}, {"tc_controls", "", 'i'}, {"tc_set", "id", 'i'},
            {"tc_prepare", "dii", 'i'}, {"tc_current_choice", "i", 'i'},
            {"tc_current_control", "i", 'd'}, {"tc_can_apply", "i", 'i'}, {"tc_apply", "id", 0},
            {"tc_bypassed", "", 'i'}, {"tc_latency", "", 'i'}, {"tc_tail", "", 'd'},
            {"tc_plane", "i", 'i'}, {"tc_process", "i", 'i'}
        };
        for (const auto& entry : required) function(entry.name, entry.arguments, entry.result);
        wasmtime_extern_t capability{};
        if (wasmtime_instance_export_get(ctx,&instance,"tc_tempo",8,&capability))
            function("tc_tempo","d",0);
        if (wasmtime_instance_export_get(ctx,&instance,"tc_suspend",10,&capability))
            function("tc_suspend","",0);
        wasmtime_extern_t visibility{};
        if (wasmtime_instance_export_get(ctx, &instance, "tc_choice_visible", 17, &visibility))
            function("tc_choice_visible", "i", 'i');
        wasmtime_extern_t domainExport{};
        if (wasmtime_instance_export_get(ctx, &instance, "tc_domain", 9, &domainExport)) {
            static constexpr Signature grouped[] {
                {"tc_domain", "", 'i'}, {"tc_block_size", "", 'i'}, {"tc_native", "", 0},
                {"tc_bridge_process", "i", 0}, {"tc_bridge_setup", "dii", 'i'}, {"tc_bridge_plane", "i", 'i'},
                {"tc_group_members", "i", 'i'}, {"tc_member_id", "i", 'i'}, {"tc_prime_group", "", 'i'}
            };
            for (const auto& entry : grouped) function(entry.name, entry.arguments, entry.result);
        }
    }

    void configureChoices(const ChoiceValues& choices) {
        const auto choiceCount = count("tc_choice_count", limits::choices);
        const auto choiceBase = call(function("tc_choices", "", 'i')).i32;
        const auto choose = function("tc_choose", "ii", 'i');
        settings.choices.reserve(choiceCount);
        engineDetail::ChoiceCatalog<uint32_t> catalog(settings.choices);
        for (int i = 0; i < choiceCount; ++i) {
            const auto at = static_cast<uint32_t>(choiceBase) + uint64_t(i) * 20;
            const auto itemsPtr = read<uint32_t>(at + 16);
            if (const auto* issue = catalog.append(stringAt(read<uint32_t>(at)), stringAt(read<uint32_t>(at+4)),
                    read<uint32_t>(at+8), read<uint32_t>(at+12), itemsPtr, [&](uint32_t j) {
                        return stringAt(read<uint32_t>(uint64_t(itemsPtr) + j * 4));
                    }))
                throw std::runtime_error(issue);
        }
        size_t usedChoices = 0;
        for (int i = 0; i < choiceCount; ++i) {
            if (const auto it = choices.find(settings.choices[i].id); it != choices.end()) {
                if (it->second >= settings.choices[i].items->size() || !call(choose, {integer(i), integer(it->second)}).i32)
                    throw std::runtime_error("Invalid portable choice");
                ++usedChoices;
            }
        }
        if (usedChoices != choices.size()) throw std::runtime_error("Unknown portable choice");
    }

    void prepare(double rate, int frames, int channels, const ChoiceValues& saved,
                 const ControlValues& controls, const EngineTempo* hostClock) {
        configureChoices(saved);
        // Optional WASM callback. A clock is shared by the graph and never becomes
        // a per-instance control, automation value or preset field.
        wasmtime_extern_t clockEntry{};
        if (wasmtime_instance_export_get(ctx,&instance,"tc_tempo",8,&clockEntry)) {
            tempoSetter = function("tc_tempo","d",0);
            clockSource = hostClock;
            appliedBpm = hostClock ? hostClock->bpm() : EngineTempo::initial;
            call(tempoSetter,{number(appliedBpm)});
        }
        const auto choiceCount = static_cast<int>(settings.choices.size());
        size_t usedControls = 0;
        const auto numControls = count("tc_control_count", limits::controls);
        const auto controlBase = call(function("tc_controls", "", 'i')).i32;
        const auto set = function("tc_set", "id", 'i');
        settings.controls.reserve(numControls);
        for (int i = 0; i < numControls; ++i) {
            const auto at = static_cast<uint32_t>(controlBase) + uint64_t(i) * 48;
            SlotOptions::Control spec{stringAt(read<uint32_t>(at)), stringAt(read<uint32_t>(at+4)),
                stringAt(read<uint32_t>(at+8)), read<double>(at+16), read<double>(at+24),
                read<double>(at+32), read<double>(at+40)};
            if (!engineDetail::validControl(spec, settings.controls)) throw std::runtime_error("Invalid numeric descriptor");
            if (const auto it = controls.find(spec.id); it != controls.end()) {
                if (!std::isfinite(it->second) || it->second < spec.minimum || it->second > spec.maximum ||
                    !call(set, {integer(i),number(it->second)}).i32)
                    throw std::runtime_error("Invalid portable control");
                ++usedControls;
            }
            settings.controls.push_back(std::move(spec));
        }
        if (usedControls != controls.size()
            || !call(function("tc_prepare","dii",'i'), {number(rate),integer(frames),integer(channels)}).i32)
            throw std::runtime_error("Portable DSP rejected the slot settings");
        const auto currentChoice = function("tc_current_choice","i",'i');
        for (int i = 0; i < choiceCount; ++i) {
            auto& spec = settings.choices[i];
            spec.defaultIndex = call(currentChoice,{integer(i)}).i32;
            if (spec.defaultIndex >= spec.items->size()) throw std::runtime_error("Invalid active portable choice");
        }
        wasmtime_extern_t visibility{};
        constexpr char visibilityName[] = "tc_choice_visible";
        if (wasmtime_instance_export_get(ctx, &instance, visibilityName, sizeof(visibilityName) - 1, &visibility)) {
            const auto isVisible = function(visibilityName, "i", 'i');
            auto& descriptors = settings.choices;
            // Keep ABI indices intact while applying saved choices and resolving current values.
            std::vector<ChoiceSpec> shown;
            for (int i = 0; i < choiceCount; ++i)
                if (call(isVisible, {integer(i)}).i32 != 0)
                    shown.push_back(std::move(descriptors[i]));
            descriptors.swap(shown);
        }
        const auto currentControl = function("tc_current_control","i",'d');
        const auto canApply = function("tc_can_apply","i",'i');
        std::vector<SlotOptions::Control> visible;
        for (int i = 0; i < numControls; ++i) {
            auto& spec = settings.controls[i];
            spec.value = call(currentControl,{integer(i)}).f64;
            if (std::isnan(spec.value)) continue;
            if (!std::isfinite(spec.value) || !(spec.value >= spec.minimum && spec.value <= spec.maximum))
                throw std::runtime_error("Invalid portable control range");
            spec.live = call(canApply,{integer(i)}).i32 != 0;
            visible.push_back(std::move(spec));
            visibleIndices.push_back(i);
        }
        settings.controls.swap(visible);
        settings.bypassed = call(function("tc_bypassed","",'i')).i32 != 0;
        samples = call(function("tc_latency","",'i')).i32;
        seconds = call(function("tc_tail","",'d')).f64;
        if (samples < 0 || samples > engineDetail::maxLatencySamples || !std::isfinite(seconds) ||
            seconds < 0 || seconds > engineDetail::maxTailSeconds)
            throw std::runtime_error("Invalid portable latency or tail");
        render = function("tc_process","i",'i');
        wasmtime_extern_t sleepEntry{};
        if (wasmtime_instance_export_get(ctx,&instance,"tc_suspend",10,&sleepEntry)) {
            suspendFunction = function("tc_suspend","",0);
            suspendable = true;
        }
        setter = function("tc_apply","id",0);
        const auto plane = function("tc_plane","i",'i');
        for (int ch = 0; ch < channels; ++ch) {
            offsets[ch] = static_cast<uint32_t>(call(plane,{integer(ch)}).i32);
            address(offsets[ch], size_t(frames)*sizeof(float));
        }
        wasmtime_extern_t optional{};
        if (wasmtime_instance_export_get(ctx,&instance,"tc_domain",9,&optional)) {
            domainId = stringAt(call(function("tc_domain","",'i')).i32);
            const auto blockSize = call(function("tc_block_size","",'i')).i32;
            if (domainId.empty() || blockSize <= 0 || blockSize > static_cast<int>(engineDetail::maxDomainFrames))
                throw std::runtime_error("Invalid native block domain");
            nativeRender = function("tc_native","",0);
            bridgeRender = function("tc_bridge_process","i",0);
            if (channels == 1) offsets[1] = static_cast<uint32_t>(call(plane,{integer(1)}).i32);
            for (auto off : offsets) address(off, blockSize * sizeof(float));
            callbackScratch.resize(2 * blockSize);
            domain.domain_id = domainId.c_str();
            domain.frames = static_cast<uint32_t>(blockSize);
        }
    }
    void process(float* const* audio, int channels, int frames) noexcept override {
        syncTempo();
        transfer(audio, channels, frames, offsets, render, true, true);
    }
    void syncTempo() noexcept {
        if (!clockSource) return;
        const auto bpm = clockSource->forBlock();
        if (appliedBpm == bpm) return;
        renderCall(tempoSetter,{number(bpm)});
        appliedBpm = bpm;
    }
    void apply(size_t i, double value) noexcept override {
        if (i >= visibleIndices.size()) { failed = true; return; }
        renderCall(setter, {integer(visibleIndices[i]), number(value)});
    }
    bool healthy() const noexcept override { return !failed; }
    bool canSuspend() const noexcept override { return suspendable; }
    void suspend() noexcept override { if (suspendable) renderCall(suspendFunction,{}); }
    std::uint64_t estimatedBytes() const noexcept override {
        return wasmtime_memory_data_size(ctx, &memory) + callbackScratch.size() * sizeof(float);
    }
    void finishPreparation() noexcept override {
        // All planes, scratch and group state have been prepared. Don't grow guest memory in process().
        wasmtime_store_limiter(store.get(), wasmtime_memory_data_size(ctx, &memory), 65536, 1, 2, 1);
    }
    int latency() const noexcept override { return samples; }
    double tail() const noexcept override { return seconds; }
    void describe(SlotOptions& result) const override { result = settings; }
    const tonecoil_block_domain_api_v1* blockDomain() const noexcept override {
        return domain.domain_id ? &domain : nullptr;
    }
    void* createBridge(const tonecoil_audio_config_v1& cfg) override {
        bridgeSamples=call(function("tc_bridge_setup","dii",'i'),{number(cfg.sample_rate),
            integer(cfg.max_frames),integer(cfg.channel_count)}).i32;
        if (bridgeSamples < 0 || bridgeSamples > engineDetail::maxLatencySamples) return nullptr;
        bridgeChannels=cfg.channel_count;
        const auto plane=function("tc_bridge_plane","i",'i');
        for (int i = 0; i < bridgeChannels; ++i) {
            bridgeOffsets[i] = call(plane, {integer(i)}).i32;
            address(bridgeOffsets[i], cfg.max_frames * sizeof(float));
        }
        return static_cast<Render*>(this);
    }
    tonecoil_prepare_block_group_v1_fn groupInitializer() const noexcept override {
        if (!blockDomain()) return nullptr;
        return [](void* p,const tonecoil_domain_member_v1* members,uint32_t n)->int32_t {
            auto& s=self(p);
            if (!s.call(s.function("tc_group_members","i",'i'),{integer(n)}).i32) return 0;
            const auto id=s.function("tc_member_id","i",'i');
            for (uint32_t i=0;i<n;++i) {
                if (!members[i].effect_id || !members[i].process_native || !members[i].instance) return 0;
                const auto length=std::strlen(members[i].effect_id);
                if (length>64) return 0;
                std::memcpy(s.address(s.call(id,{integer(i)}).i32,65),members[i].effect_id,length+1);
            }
            s.members={members,n};
            try { const auto result=s.call(s.function("tc_prime_group","",'i')).i32; s.members={}; return result; }
            catch (...) { s.members={}; throw; }
        };
    }

private:
    static Instance& self(void* p) { return *static_cast<Instance*>(static_cast<Render*>(p)); }
    // Keep diagnostics owned until the worker releases this instance. Do not format
    // runtime messages or unwind through the audio callback on guest failure.
    Value renderCall(const wasmtime_func_t& fn, std::initializer_list<Value> values) noexcept {
        if (failed) return {};
        std::array<Value, 3> args{};
        std::copy(values.begin(), values.end(), args.begin());
        wasm_trap_t* trap{};
        auto* error = wasmtime_func_call_unchecked(ctx, &fn, args.data(), args.size(), &trap);
        if (error || trap) {
            failed = true;
            renderError.reset(error);
            renderTrap.reset(trap);
        }
        return args[0];
    }
    uint8_t* renderAddress(uint32_t at, size_t count) noexcept {
        const auto size = wasmtime_memory_data_size(ctx, &memory);
        if (at > size || count > size - at) { failed = true; return nullptr; }
        return wasmtime_memory_data(ctx, &memory) + at;
    }
    void transfer(float* const* audio,int channels,uint32_t frames,const std::array<uint32_t,2>& off,
                  const wasmtime_func_t& fn,bool withFrames, bool checkStatus = false) noexcept {
        if (failed) return;
        const size_t size=size_t(frames)*sizeof(float);
        for (int ch=0;ch<channels;++ch) {
            auto* p = renderAddress(off[ch], size);
            if (!p) return;
            std::memcpy(p, audio[ch], size);
        }
        const auto result = withFrames ? renderCall(fn,{integer(frames)}) : renderCall(fn,{});
        if (checkStatus && !result.i32) failed = true;
        if (failed) return;
        for (int ch=0;ch<channels;++ch) {
            auto* p = renderAddress(off[ch], size);
            if (!p) return;
            std::memcpy(audio[ch], p, size);
        }
    }
    static wasm_trap_t* renderBlock(void* env,wasmtime_caller_t*,const wasmtime_val_t* args,size_t,
                                    wasmtime_val_t*,size_t) noexcept {
        auto& s=*static_cast<Instance*>(env);
        try {
            const int index=args[0].of.i32, frames=args[3].of.i32;
            if (!s.blockDomain() || static_cast<uint32_t>(frames) != s.domain.frames || s.renderingBlock ||
                (args[1].of.i32 & 3) || (args[2].of.i32 & 3))
                { s.failed = true; return nullptr; }
            // A nested guest call may grow linear memory. Keep the chain's scratch outside that memory.
            const auto bytes = frames * sizeof(float);
            float* planes[]{s.callbackScratch.data(), s.callbackScratch.data() + frames};
            for (int ch = 0; ch < 2; ++ch) {
                const auto* p = s.renderAddress(uint32_t(args[1+ch].of.i32), bytes);
                if (!p) return nullptr;
                std::memcpy(planes[ch], p, bytes);
            }
            struct CallbackScope {
                bool& active;
                ~CallbackScope() { active = false; }
            } scope{s.renderingBlock};
            s.renderingBlock = true;
            if (index==-1 && s.chainCallback) s.chainCallback(s.chainContext,planes,frames);
            else if (index>=0 && size_t(index)<s.members.size()) {
                const auto& member=s.members[index]; member.process_native(member.instance,planes,frames);
            } else { s.failed = true; return nullptr; }
            for (int ch = 0; ch < 2; ++ch) {
                auto* p = s.renderAddress(uint32_t(args[1+ch].of.i32), bytes);
                if (!p) return nullptr;
                std::memcpy(p, planes[ch], bytes);
            }
            return nullptr;
        } catch (...) {
            s.failed = true;
            return nullptr;
        }
    }
    wasmtime_extern_t exported(const char* name, wasmtime_extern_kind_t kind) const {
        wasmtime_extern_t item{};
        if (!wasmtime_instance_export_get(ctx,&instance,name,std::strlen(name),&item) || item.kind != kind)
            throw std::runtime_error(std::string("Missing portable export: ") + name);
        return item;
    }
    wasmtime_func_t function(const char* name, std::string_view args, char result) const {
        const auto fn = exported(name,WASMTIME_EXTERN_FUNC).of.func;
        Owner<wasm_functype_t, wasm_functype_delete> type(wasmtime_func_type(ctx,&fn),wasm_functype_delete);
        const auto matches = [](const wasm_valtype_vec_t* types, std::string_view expected) {
            if (types->size != expected.size()) return false;
            for (size_t i = 0; i < types->size; ++i)
                if (wasm_valtype_kind(types->data[i]) != (expected[i] == 'd' ? WASM_F64 : WASM_I32)) return false;
            return true;
        };
        if (!matches(wasm_functype_params(type.get()),args)
            || !matches(wasm_functype_results(type.get()),{&result,size_t(result != 0)}))
            throw std::runtime_error(std::string("Invalid signature for ") + name);
        return fn;
    }
    Value call(const wasmtime_func_t& fn, std::initializer_list<Value> values = {}) const {
        std::array<Value,3> args{};
        std::copy(values.begin(),values.end(),args.begin());
        wasm_trap_t* trap{};
        auto* error = wasmtime_func_call_unchecked(ctx,&fn,args.data(),args.size(),&trap);
        check(error,trap);
        if (failed) throw std::runtime_error("Portable block callback failed during preparation");
        return args[0];
    }
    int count(const char* name, int maximum) const {
        const int n = call(function(name,"",'i')).i32;
        if (n < 0 || n > maximum) throw std::runtime_error("Invalid portable descriptor count");
        return n;
    }
    uint8_t* address(uint64_t at, size_t n) const {
        const auto size = wasmtime_memory_data_size(ctx,&memory);
        if (at > size || n > size-at) throw std::runtime_error("Invalid portable memory range");
        return wasmtime_memory_data(ctx,&memory) + at;
    }
    template<class T> T read(uint64_t at) const { T v; std::memcpy(&v,address(at,sizeof(v)),sizeof(v)); return v; }
    std::string stringAt(uint32_t at) const {
        const char* text = reinterpret_cast<const char*>(address(at,1));
        const auto maximum = std::min<size_t>(4097,wasmtime_memory_data_size(ctx,&memory)-at);
        const auto* end = static_cast<const char*>(std::memchr(text,0,maximum));
        if (!end) throw std::runtime_error("Invalid portable text");
        return {text,end};
    }

    Owner<wasmtime_store_t, wasmtime_store_delete> store;
    Owner<wasmtime_error_t, wasmtime_error_delete> renderError{nullptr, wasmtime_error_delete};
    Owner<wasm_trap_t, wasm_trap_delete> renderTrap{nullptr, wasm_trap_delete};
    bool failed = false;
    wasmtime_context_t* ctx{};
    wasmtime_instance_t instance{};
    wasmtime_memory_t memory{};
    wasmtime_func_t render{}, setter{}, tempoSetter{};
    wasmtime_func_t suspendFunction{};
    bool suspendable{};
    const EngineTempo* clockSource{};
    double appliedBpm = EngineTempo::initial;
    // The v1 bridge exchanges stereo planes at 48 kHz. Each program declares its
    // own protocol ID and frame count, retained for the lifetime of the instance.
    std::string domainId;
    tonecoil_block_domain_api_v1 domain{sizeof(domain), nullptr, 2, 0, 48000.0,
        nullptr, [](void*) {}, [](void* p) -> uint32_t { return self(p).bridgeSamples; },
        [](void* p, float* const* audio, uint32_t frames, void* context, tonecoil_domain_callback_v1 callback) {
            auto& s = self(p);
            s.chainContext = context;
            s.chainCallback = callback;
            s.transfer(audio, s.bridgeChannels, frames, s.bridgeOffsets, s.bridgeRender, true);
            s.chainCallback = nullptr;
            s.chainContext = nullptr;
        },
        [](void* p, float* const* audio, uint32_t frames) {
            auto& s = self(p);
            if (frames != s.domain.frames) { s.failed = true; return; }
            s.syncTempo();
            s.transfer(audio, 2, frames, s.offsets, s.nativeRender, false);
        }};
    std::vector<float> callbackScratch;
    bool renderingBlock{};
    wasmtime_func_t nativeRender{}, bridgeRender{};
    int bridgeSamples{}, bridgeChannels{};
    std::array<uint32_t,2> bridgeOffsets{};
    void* chainContext{};
    tonecoil_domain_callback_v1 chainCallback{};
    std::span<const tonecoil_domain_member_v1> members;
    SlotOptions settings;
    std::array<uint32_t,2> offsets{};
    std::vector<int> visibleIndices;
    int samples{};
    double seconds{};
};
class Compiled final : public Program {
public:
    Compiled(std::span<const uint8_t> bytes, std::string id)
        : module(nullptr,wasmtime_module_delete), effectId(std::move(id)) {
        wasmtime_module_t* result{};
        check(wasmtime_module_new(engine(),bytes.data(),bytes.size(),&result));
        module.reset(result);
        Instance probe(module.get(),effectId);
        probe.validateExports();
    }
    size_t imageBytes() const noexcept override {
        void* first{};
        void* last{};
        wasmtime_module_image_range(module.get(), &first, &last);
        return reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(first);
    }
    void validateNewChoices(const ChoiceValues& choices) const override {
        Instance probe(module.get(), effectId);
        probe.configureChoices(choices);
    }
    std::unique_ptr<Render> create(double rate, int frames, int channels,
        const ChoiceValues& choices, const ControlValues& controls, const EngineTempo* clock) const override {
        auto instance = std::make_unique<Instance>(module.get(),effectId);
        instance->prepare(rate,frames,channels,choices,controls,clock);
        return instance;
    }
private:
    Owner<wasmtime_module_t, wasmtime_module_delete> module;
    std::string effectId;
};
}

std::shared_ptr<const Program> compile(std::span<const uint8_t> bytes, const std::string& effectId,
                                       const std::string& revision) {
    struct Compilation {
        std::mutex gate;
        std::weak_ptr<const Program> result;
    };
    static std::mutex guard;
    static std::map<std::string, std::shared_ptr<Compilation>> programs;
    const auto key = effectId + "/" + revision;
    std::shared_ptr<Compilation> request;
    {
        std::lock_guard lock(guard);
        std::erase_if(programs, [](const auto& entry) {
            if (!entry.second || entry.second.use_count() != 1) return false;
            std::unique_lock gate(entry.second->gate, std::try_to_lock);
            return gate && entry.second->result.expired();
        });
        auto& cached = programs[key];
        if (!cached) cached = std::make_shared<Compilation>();
        request = cached;
    }
    // Equivalent requests share a compilation. Unrelated programs do not queue behind it.
    std::lock_guard lock(request->gate);
    if (auto existing = request->result.lock()) return existing;
    auto compiled = std::make_shared<Compiled>(bytes,effectId);
    request->result = compiled;
    return compiled;
}
}
