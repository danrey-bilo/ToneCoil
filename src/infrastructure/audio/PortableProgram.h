#pragma once
#include "AudioEngine.h"
#include "tonecoil/effect.h"

namespace tonecoil::portable {
class Render : public LocalRender {
public:
    virtual const tonecoil_block_domain_api_v1* blockDomain() const noexcept = 0;
    virtual void* createBridge(const tonecoil_audio_config_v1&) = 0;
    virtual tonecoil_prepare_block_group_v1_fn groupInitializer() const noexcept = 0;
};
class Program {
public:
    virtual ~Program() = default;
    virtual void validateNewChoices(const ChoiceValues&) const = 0;
    virtual std::unique_ptr<Render> create(double rate, int frames, int channels,
        const ChoiceValues& choices, const ControlValues& controls) const = 0;
};
}
