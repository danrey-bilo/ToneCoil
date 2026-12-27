#include "ModuleInstance.h"
#include "PortableProgram.h"
#include "usecases/audio/LocalSlot.h"
#include <algorithm>
#include <cmath>
#include <exception>

namespace tonecoil::engineDetail
{
namespace
{
// Match after rendering so a capture's drive never depends on its import measurement.
class LocalOutput final : public LocalRender {
public:
    LocalOutput(std::unique_ptr<LocalRender> source, double rate, double matchDb, double trimDb)
        : model(std::move(source)), match(linear(matchDb)),
          rampFrames(std::max(1, static_cast<int>(rate * .005))),
          gain(match * linear(trimDb)), target(gain) {}

    void describe(SlotOptions& settings) const override
    {
        model->describe(settings);
        settings.controls.push_back({localAudio::outputKey, "Output", "dB",
            localAudio::minOutputDb, localAudio::maxOutputDb, .1, 0., true});
    }

    void apply(size_t, double db) noexcept override
    {
        const auto next = match * linear(db);
        if (next == target) return;
        target = next;
        remaining = rampFrames;
        step = (target - gain) / rampFrames;
    }

    void process(float* const* audio, int count, int frames) override
    {
        model->process(audio, count, frames);
        const auto ramp = std::min(frames, remaining);
        for (int i = 0; i < ramp; ++i) {
            gain = --remaining ? gain + step : target;
            for (int c = 0; c < count; ++c) audio[c][i] *= gain;
        }
        if (gain == 1.f) return;
        for (int c = 0; c < count; ++c) {
            auto* samples = audio[c];
            for (int i = ramp; i < frames; ++i) samples[i] *= gain;
        }
    }

    int latency() const noexcept override { return model->latency(); }
    double tail() const noexcept override { return model->tail(); }
    bool healthy() const noexcept override { return model->healthy(); }
    void finishPreparation() noexcept override { model->finishPreparation(); }
    std::uint64_t estimatedBytes() const noexcept override { return sizeof(*this) + model->estimatedBytes(); }
private:
    static float linear(double db) { return static_cast<float>(std::pow(10., db / 20.)); }
    std::unique_ptr<LocalRender> model;
    const float match;
    const int rampFrames;
    int remaining = 0;
    float gain, target, step = 0.f;
};
}

bool ModuleInstance::load(const EffectModule& module, const tonecoil_audio_config_v1* config, std::string& error)
{
    branchSide = module.branchSide;
    branchBuffer = module.branchBuffer;
    feed = module.feed;
    channelProcessing = module.channelProcessing;
    dryTarget.store(module.hostBypassed, std::memory_order_relaxed);
    dryMix = module.hostBypassed ? 1.f : 0.f;
    if (module.localFactory || module.program) {
        if (module.localFactory && localAudio::isId(module.effectId)
            && !localAudio::validSlot(localAudio::hasNamPrefix(module.effectId), module.values, module.controls)) {
            error = "Invalid local audio settings";
            return false;
        }
        if (config && !loadLocal(module, *config, error)) return false;
    } else if (converter::isBuiltIn(module.effectId)) {
        return loadConverter(module, config, error);
    } else {
        error = "Could not prepare local audio";
        return false;
    }
    if (config && feed != ChannelFeed::module && (!domain || domain->channels != 2)) {
        error = "Channel connection requires a stereo native domain";
        return false;
    }
    return true;
}

bool ModuleInstance::loadLocal(const EffectModule& module, const tonecoil_audio_config_v1& config, std::string& error)
{
    try {
        if (module.program) {
            auto renderer = module.program->create(config.sample_rate, config.max_frames,
                config.channel_count, module.values, module.controls, module.clock);
            portableRender = renderer.get();
            localRender = std::move(renderer);
        } else {
            // A NAM on one lane only needs the selected input. Full stereo
            // still needs independent model history for each channel.
            const bool local = localAudio::isId(module.effectId);
            monoNam = (channelProcessing == ChannelProcessing::mono || hasDryLane())
                && local && localAudio::hasNamPrefix(module.effectId);
            localRender = module.localFactory(config.sample_rate, config.max_frames,
                monoNam ? 1 : config.channel_count, module.values);
            if (localRender && local) {
                const auto level = [&](const char* key) {
                    const auto it = module.controls.find(key);
                    return it == module.controls.end() ? 0. : it->second;
                };
                const auto mode = module.values.find(localAudio::modeKey);
                const bool lite = mode != module.values.end() && mode->second == localAudio::liteMode;
                const double matchDb = level(lite ? localAudio::liteMatchKey : localAudio::matchKey);
                localRender = std::make_unique<LocalOutput>(std::move(localRender), config.sample_rate,
                    matchDb, level(localAudio::outputKey));
            }
        }
        if (!localRender) {
            error = "Could not prepare local audio";
            return false;
        }
        if (portableRender) {
            domain = portableRender->blockDomain();
            prepareGroup = portableRender->groupInitializer();
            portableId = module.effectId;
        }
        latencySamples = localRender->latency();
        canSleep = !domain && localRender->canSuspend();
        sleeping = canSleep && module.hostBypassed;
        if (!domain) bypass.prepare(config.channel_count, latencySamples);
        tailSeconds = localRender->tail();
        SlotOptions settings;
        localRender->describe(settings);
        sourceSampleRate = settings.sourceSampleRate;
        options = std::move(settings.choices);
        controls = std::move(settings.controls);
        bypassed = settings.bypassed;
        for (size_t i = 0; i < controls.size(); ++i) {
            const auto& spec = controls[i];
            if (spec.live) live.emplace(spec.id, std::make_unique<LiveTarget>(
                static_cast<uint32_t>(i), spec.minimum, spec.maximum));
        }
    } catch (const std::exception& e) {
        error = e.what();
        return false;
    }
    return true;
}

bool ModuleInstance::loadConverter(const EffectModule& module, const tonecoil_audio_config_v1* config, std::string& error)
{
    converterSplit = module.effectId == converter::splitId;
    isConverter = true;
    if (!validConverterChoices(module.effectId, module.values) || module.feed != ChannelFeed::module) {
        error = "Unsupported channel converter mode";
        return false;
    }
    for (const auto& [key, value] : module.controls)
        if (!converter::validGain(key, value)) {
            error = "Invalid channel converter gain";
            return false;
        }
    for (int side = 0; side < 2; ++side) {
        const char* key = side ? converter::rightGain : converter::leftGain;
        const char* label = converterSplit ? (side ? "Right output" : "Left output") : (side ? "Right input" : "Left input");
        controls.push_back({key, label, "dB", converter::minDb, converter::maxDb, .1, 0., true});
        const auto it = module.controls.find(key);
        currentGain[side] = it == module.controls.end() ? 1.f : gainForDb(it->second);
        destinationGain[side] = currentGain[side];
        gainTarget[side].store(currentGain[side]);
    }
    if (config) {
        bypass.prepare(config->channel_count, 0);
        rampLength = std::max(1, static_cast<int>(config->sample_rate * .005));
    }
    return true;
}

void* ModuleInstance::createBridge(const tonecoil_audio_config_v1& config)
{
    return portableRender->createBridge(config);
}
}
