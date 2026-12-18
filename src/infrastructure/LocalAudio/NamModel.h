#pragma once

#include <NAM/model_config.h>
#include <span>

namespace tonecoil::localAudio {
struct NamModel {
    std::unique_ptr<nam::ModelConfig> definition;
    std::vector<float> weights;
    double sampleRate;
};

NamModel readNamModel(std::span<const unsigned char> bytes);
}
