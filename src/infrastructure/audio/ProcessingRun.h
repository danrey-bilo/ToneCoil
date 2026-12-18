#pragma once
#include "ModuleInstance.h"
#include <chrono>
#include <string_view>

namespace tonecoil::engineDetail
{
// A run owns one transport bridge for contiguous native stages. The module
// instances outlive it and own their own parameters, histories and DSP code.
class ProcessingRun {
public:
    explicit ProcessingRun(ModuleInstance& first) : api(first.domain), slots{&first} {}
    ProcessingRun(const ProcessingRun&) = delete;
    ProcessingRun& operator=(const ProcessingRun&) = delete;
    ~ProcessingRun() {
        if (bridge) {
            try { api->release_bridge(bridge); } catch (...) {}
        }
    }

    bool accepts(const ModuleInstance& next) const {
        if (next.canJoin(api)) return true;
        const auto* other = next.domain;
        return api && other && std::string_view(api->domain_id) == other->domain_id &&
               api->channels == other->channels && api->frames == other->frames && api->sample_rate == other->sample_rate;
    }
    void append(ModuleInstance& next) { next.useDomainRate(api->sample_rate); slots.push_back(&next); }
    size_t size() const noexcept { return slots.size(); }
    double tail() const {
        double result = 0.0;
        for (auto* slot : slots) result += slot->tailSeconds;
        return result;
    }
    int firstSlot() const { return slots.front()->slotNumber; }

    bool initialiseMembers() const {
        const auto init = slots.front()->prepareGroup;
        if (!api || !init) return true;
        std::vector<tonecoil_domain_member_v1> members;
        members.reserve(slots.size());
        for (auto* slot : slots) members.push_back(slot->member());
        try { return init(bridge, members.data(), static_cast<uint32_t>(members.size())) == 1; }
        catch (...) { return false; }
    }

    bool prepare(const tonecoil_audio_config_v1& format) {
        bridgeLatency = slots.front()->latencySamples;
        if (!api) return true;
        bridge = slots.front()->createBridge(format);
        if (!bridge) return false;
        const auto samples = api->latency_samples(bridge);
        if (samples > maxLatencySamples) return false;
        bridgeLatency = static_cast<int>(samples);
        bypass.prepare(format.channel_count, bridgeLatency);
        scratch.resize(static_cast<size_t>(api->channels) * api->frames);
        return true;
    }

    int process(float* const* audio, int channels, int frames, float* hostScratch, DspProfile* profile) noexcept {
        using Clock = std::chrono::steady_clock;
        const auto start = profile ? Clock::now() : Clock::time_point{};
        if (!api)
        {
            const auto* slot = slots.front();
            const auto fault = slots.front()->process(audio, channels, frames, hostScratch) ? 0 : slot->slotNumber;
            if (profile && static_cast<size_t>(slot->slotNumber) < profile->slotSeconds.size())
                profile->slotSeconds[slot->slotNumber] += std::chrono::duration<double>(Clock::now() - start).count();
            return fault;
        }
        activeProfile = profile;
        memberSeconds = 0.0;
        const bool ok = bypass.process(audio, channels, frames, hostScratch, [&] {
            api->process_bridge(bridge, audio, static_cast<uint32_t>(frames), this, processNative);
            return validBlocks && slots.front()->renderHealthy();
        });
        if (profile) profile->bridgeSeconds += std::max(0.0, std::chrono::duration<double>(Clock::now() - start).count() - memberSeconds);
        activeProfile = nullptr;
        return ok ? firstFault : slots.front()->slotNumber;
    }

    int latency() const noexcept { return bridgeLatency; }
private:
    int bridgeLatency = 0;
    static void TONECOIL_EFFECT_CALL processNative(void* context, float* const* audio, uint32_t frames) {
        auto& self = *static_cast<ProcessingRun*>(context);
        if (frames != self.api->frames || !audio || !audio[0] || (self.api->channels == 2 && !audio[1])) {
            self.validBlocks = false;
            return;
        }
        for (auto* slot : self.slots) {
            using Clock = std::chrono::steady_clock;
            const auto start = self.activeProfile ? Clock::now() : Clock::time_point{};
            if (!slot->process(audio, self.api->channels, static_cast<int>(frames), self.scratch.data()) && self.firstFault == 0)
                self.firstFault = slot->slotNumber;
            if (self.activeProfile) {
                const auto elapsed = std::chrono::duration<double>(Clock::now() - start).count();
                self.memberSeconds += elapsed;
                if (static_cast<size_t>(slot->slotNumber) < self.activeProfile->slotSeconds.size())
                    self.activeProfile->slotSeconds[slot->slotNumber] += elapsed;
            }
        }
    }

    const tonecoil_block_domain_api_v1* api;
    std::vector<ModuleInstance*> slots;
    void* bridge = nullptr;
    SlotBypass bypass;
    std::vector<float> scratch;
    int firstFault = 0;
    bool validBlocks = true;
    DspProfile* activeProfile = nullptr;
    double memberSeconds = 0.0;
};
}
