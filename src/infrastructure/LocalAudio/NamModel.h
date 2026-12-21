#pragma once

#include <NAM/model_config.h>
#include <span>

namespace tonecoil::localAudio {
enum class NamKind { waveNet, lstm, fullAndLite, a2 };

struct NamModel {
    std::unique_ptr<nam::ModelConfig> definition;
    std::vector<float> weights;
    double sampleRate;
    NamKind kind = NamKind::waveNet;
};

NamModel readNamModel(std::span<const unsigned char> bytes, bool lite = false, NamModel* probeLite = nullptr);
}
