#pragma once
#include "core/audio/ChannelConverter.h"
#include "core/audio/SlotBypass.h"
#include "infrastructure/audio/AudioEngine.h"
#include "ModuleDescriptors.h"
#include "tonecoil/effect.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>

namespace tonecoil::portable { class Render; }

namespace tonecoil::engineDetail
{
class ModuleInstance {
public:
    ModuleInstance() = default;
    ModuleInstance(const ModuleInstance&) = delete;
    ModuleInstance& operator=(const ModuleInstance&) = delete;

    bool load(const EffectModule&, const tonecoil_audio_config_v1*, std::string& error);

    bool process(float* const* channels, int count, int frames, float* scratch) noexcept {
        // A straight connection has no samples to change or state to advance.
        if (feed == ChannelFeed::through || channelProcessing == ChannelProcessing::direct) return true;
        // A self-contained effect can relinquish its CPU only
        // after the 128-sample dry crossfade. Group bridges, converters and
        // time effects without this explicit capability retain their histories.
        const float target = dryTarget.load(std::memory_order_relaxed) ? 1.f : 0.f;
        if (canSleep && target == 1.f && dryMix == 1.f) {
            if (!sleeping) localRender->suspend();
            sleeping = true;
            return bypass.passDry(channels, count, frames) && renderHealthy();
        }
        sleeping = false;
        const bool healthy = bypass.process(channels, count, frames, scratch, [&] {
            if (pending.load(std::memory_order_relaxed) && pending.exchange(false, std::memory_order_acquire)) {
                for (const auto& entry : live) {
                    auto& target = *entry.second;
                    if (target.changed.exchange(false, std::memory_order_acquire)) {
                        const auto value = target.value.load(std::memory_order_relaxed);
                        localRender->apply(target.index, value);
                    }
                }
            }
            renderChannels(channels, count, frames, scratch, [&] {
                if (isConverter) processConverter(channels,count,frames);
                else if (feed != ChannelFeed::module) routeChannels(this, channels, static_cast<uint32_t>(frames));
                else if (domain) domain->process_native(portableRender, channels, static_cast<uint32_t>(frames));
                else if (monoNam) localRender->process(channels + (count == 1 ? 0 : wetLane()), 1, frames);
                else localRender->process(channels, count, frames);
            });
            return renderHealthy();
        });
        if (!healthy) return false;
        if (target == 0.f && dryMix == 0.f) return true;
        if (target == 1.f && dryMix == 1.f) {
            for (int c = 0; c < count; ++c) std::copy_n(scratch + c * frames, frames, channels[c]);
        } else {
            for (int i = 0; i < frames; ++i) {
                // Blend the latency-aligned dry signal over 128 samples. Keep time effects warm.
                dryMix += std::clamp(target - dryMix, -1.f/128.f, 1.f/128.f);
                for (int c = 0; c < count; ++c)
                    channels[c][i] = std::lerp(channels[c][i], scratch[c * frames + i], dryMix);
            }
        }
        return true;
    }
    void setBypassed(bool value) { dryTarget.store(value, std::memory_order_relaxed); }
    bool renderHealthy() const noexcept { return !localRender || localRender->healthy(); }
    std::uint64_t estimatedBytes() const noexcept { return localRender ? localRender->estimatedBytes() : 0; }
    void finishPreparation() noexcept { if (localRender) localRender->finishPreparation(); }

    // Branch converters always run on the host side of any DSP transport bridge.
    bool prepareBranch(int offset, std::vector<std::pair<const void*, int>>& stack, size_t& total) {
        if (!branchBuffer) return true;
        if (converterSplit) {
            stack.emplace_back(branchBuffer.get(), offset);
            return true;
        }
        if (stack.empty() || stack.back().first != branchBuffer.get() || offset < stack.back().second) return false;
        const auto length = static_cast<size_t>(offset - stack.back().second);
        stack.pop_back();
        total += length;
        if (total > 16u * 1024 * 1024) throw GraphBudget::Exceeded{};
        branchDelay.resize(length);
        return true;
    }

    bool queueControl(const std::string& key, double value) {
        if (isConverter) {
            if (!converter::validGain(key, value)) return false;
            gainTarget[key == converter::rightGain].store(gainForDb(value),std::memory_order_relaxed);
            return true;
        }
        const auto it = live.find(key);
        if (it == live.end() || !std::isfinite(value)) return false;
        auto& target = *it->second;
        if (value < target.min || value > target.max) return false;
        target.value.store(value, std::memory_order_relaxed);
        target.changed.store(true, std::memory_order_release);
        pending.store(true, std::memory_order_release);
        return true;
    }

    const tonecoil_block_domain_api_v1* domain = nullptr;
    tonecoil_prepare_block_group_v1_fn prepareGroup = nullptr;
    void* createBridge(const tonecoil_audio_config_v1&);
    bool canJoin(const tonecoil_block_domain_api_v1* group) const {
        // A nested branch shares its buffer with another converter at the host rate.
        return isConverter && !branchBuffer && group && group->channels == 2;
    }
    void useDomainRate(double rate) { if (isConverter) rampLength=std::max(1,static_cast<int>(rate*.005)); }
    tonecoil_domain_member_v1 member() {
        if (isConverter) {
            const char* id = converterSplit ? converter::splitId : converter::sumId;
            return {id,this,[](void* context,float* const* channels,uint32_t frames) {
                auto& slot=*static_cast<ModuleInstance*>(context);
                if (slot.channelProcessing != ChannelProcessing::direct && !slot.dryTarget.load(std::memory_order_relaxed))
                    slot.processConverter(channels,2,(int)frames);
            }};
        }
        // The native group's off-thread warm-up must hear the same connection as playback.
        const char* id = portableId.c_str();
        if (feed != ChannelFeed::module) return {id, this, routeChannels};
        if (channelProcessing != ChannelProcessing::full) {
            return {id, this, [](void* context, float* const* channels, uint32_t frames) {
                auto& slot = *static_cast<ModuleInstance*>(context);
                std::array<float, maxDomainFrames * 2> dry;
                if (frames > maxDomainFrames) return;
                const int bypassedLane = slot.wetLane() == 0 ? 1 : 0;
                const int count = static_cast<int>(slot.domain->channels);
                if (count == 2 && slot.hasDryLane())
                    std::copy_n(channels[bypassedLane], frames, dry.data() + bypassedLane * frames);
                slot.renderChannels(channels, count, static_cast<int>(frames), dry.data(), [&] {
                    slot.domain->process_native(slot.portableRender, channels, frames);
                });
            }};
        }
        return {id, portableRender, domain->process_native};
    }
    int latencySamples = 0;
    double sourceSampleRate = 0.;
    double tailSeconds = 0.0;
    std::vector<ChoiceSpec> options;
    std::vector<SlotOptions::Control> controls;
    bool bypassed = false;
    int slotNumber = 0;
private:
    bool loadLocal(const EffectModule&, const tonecoil_audio_config_v1&, std::string&);
    bool loadConverter(const EffectModule&, const tonecoil_audio_config_v1*, std::string&);

    bool hasDryLane() const {
        return channelProcessing == ChannelProcessing::left || channelProcessing == ChannelProcessing::right;
    }
    int wetLane() const {
        return channelProcessing == ChannelProcessing::right ? 1 : 0;
    }

    template<typename Render>
    void renderChannels(float* const* audio, int channels, int frames, const float* dry, Render render) const {
        if (channelProcessing == ChannelProcessing::full || channels == 1) {
            render();
            return;
        }
        const int wet = wetLane();
        const int other = 1 - wet;
        if (!monoNam) std::copy_n(audio[wet], frames, audio[other]);
        render();
        const auto* otherSignal = hasDryLane() ? dry + other * frames : audio[wet];
        std::copy_n(otherSignal, frames, audio[other]);
    }

    ChannelProcessing channelProcessing = ChannelProcessing::full;
    int branchSide=-1;
    std::shared_ptr<std::vector<float>> branchBuffer;
    std::vector<float> branchDelay;
    size_t branchCursor = 0;
    bool monoNam = false;
    bool isConverter = false, converterSplit = false;
    std::atomic<float> gainTarget[2]{};
    float currentGain[2]{1.f,1.f}, destinationGain[2]{1.f,1.f}, increment[2]{};
    int rampLength=1, remaining[2]{};
    static float gainForDb(double db) { return static_cast<float>(std::pow(10.,db/20.)); }
    void processConverter(float* const* audio,int count,int frames) noexcept {
        for (int side=0;side<2;++side) {
            const float target=gainTarget[side].load(std::memory_order_relaxed);
            if (target!=destinationGain[side]) {
                destinationGain[side]=target;
                remaining[side]=rampLength;
                increment[side]=(target-currentGain[side])/rampLength;
            }
        }
        for (int i=0;i<frames;++i) {
            for (int side=0;side<2;++side) if (remaining[side]>0)
                currentGain[side]=--remaining[side] ? currentGain[side]+increment[side] : destinationGain[side];
            if (branchBuffer && converterSplit && count==2) {
                (*branchBuffer)[i]=audio[1-branchSide][i];
                audio[0][i]=audio[branchSide][i];
            }
            const float mono=audio[0][i];
            const float l=mono*currentGain[0];
            const float r=(converterSplit || count==1 ? mono : audio[1][i])*currentGain[1];
            if (count==1) audio[0][i]=.5f*l+.5f*r;
            else if (converterSplit) { audio[0][i]=l; audio[1][i]=r; }
            else {
                audio[0][i]=audio[1][i]=.5f*l+.5f*r;
                if (branchBuffer) {
                    float dry = (*branchBuffer)[i];
                    if (!branchDelay.empty()) {
                        std::swap(dry, branchDelay[branchCursor]);
                        if (++branchCursor == branchDelay.size()) branchCursor = 0;
                    }
                    audio[1-branchSide][i] = dry;
                }
            }
        }
    }
    ChannelFeed feed = ChannelFeed::module;
    static void TONECOIL_EFFECT_CALL routeChannels(void* context, float* const* channels, uint32_t frames) {
        const auto mode = static_cast<ModuleInstance*>(context)->feed;
        if (mode == ChannelFeed::left) std::copy_n(channels[0],frames,channels[1]);
        if (mode == ChannelFeed::right) std::copy_n(channels[1],frames,channels[0]);
        if (mode == ChannelFeed::sum) {
            for (uint32_t i=0;i<frames;++i) {
                const float mono = .5f * channels[0][i] + .5f * channels[1][i];
                channels[0][i] = channels[1][i] = mono;
            }
        }
    }
    struct LiveTarget {
        uint32_t index;
        double min, max;
        std::atomic<double> value{};
        std::atomic<bool> changed{};
        LiveTarget(uint32_t i, double lo, double hi)
            : index(i), min(lo), max(hi) {}
    };
    static_assert(std::atomic<double>::is_always_lock_free);
    std::map<std::string, std::unique_ptr<LiveTarget>> live;
    std::atomic<bool> pending{};
    SlotBypass bypass;
    std::unique_ptr<LocalRender> localRender;
    portable::Render* portableRender{};
    std::string portableId;
    std::atomic<bool> dryTarget{false};
    float dryMix = 0.f;
    bool canSleep = false, sleeping = false;
};
}
