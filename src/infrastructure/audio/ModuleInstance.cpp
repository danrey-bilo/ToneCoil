#include "ModuleInstance.h"
#include "PortableProgram.h"
#include "core/audio/LocalAudioId.h"
#include <exception>

namespace tonecoil::engineDetail
{
bool ModuleInstance::load(const EffectModule& module, const tonecoil_audio_config_v1* config, std::string& error)
{
    branchSide = module.branchSide;
    branchBuffer = module.branchBuffer;
    feed = module.feed;
    channelProcessing = module.channelProcessing;
    dryTarget.store(module.hostBypassed, std::memory_order_relaxed);
    dryMix = module.hostBypassed ? 1.f : 0.f;
    if (module.localFactory || module.program) {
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
                config.channel_count, module.values, module.controls);
            portableRender = renderer.get();
            localRender = std::move(renderer);
        } else {
            // Only content-addressed, single-input NAM slots on a mono segment qualify.
            // renderChannels already duplicates the result for a second output.
            monoNam = channelProcessing == ChannelProcessing::mono && localAudio::isId(module.effectId)
                && localAudio::hasNamPrefix(module.effectId);
            localRender = module.localFactory(config.sample_rate, config.max_frames, monoNam ? 1 : config.channel_count);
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
