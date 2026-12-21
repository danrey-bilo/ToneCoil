#include "NamModel.h"
#include <NAM/activations.h>
#include <NAM/lstm.h>
#include <NAM/wavenet/a2_fast.h>
#include <NAM/wavenet/model.h>
#include <algorithm>
#include <cmath>
#include <mutex>
#include <string_view>

namespace tonecoil::localAudio {
namespace {
using Json = nlohmann::json;
constexpr size_t maxWeights = 250000;

class VectorTanh final : public nam::activations::Activation {
public:
    static void install()
    {
        // All networks go through readNamModel before creating any layers.
        // Publish this stateless activation once, even with multiple editors.
        if constexpr (Eigen::internal::packet_traits<float>::HasTanh) {
            static std::once_flag once;
            std::call_once(once, [] { _activations.at("Tanh") = std::make_shared<VectorTanh>(); });
        }
    }

    void apply(float* data, long size) override
    {
        Eigen::Map<Eigen::ArrayXf> samples(data, size);
        samples = samples.tanh();
    }
};

void require(bool valid, const char* message)
{
    if (!valid) throw std::runtime_error(message);
}

void onlyKeys(const Json& object, std::initializer_list<std::string_view> allowed)
{
    require(object.is_object(), "Invalid NAM configuration");
    for (auto i = object.begin(); i != object.end(); ++i)
        require(std::find(allowed.begin(), allowed.end(), i.key()) != allowed.end(), "Unsupported NAM configuration option");
}

int dimension(int number, int limit)
{
    require(number > 0 && number <= limit, "Unsupported NAM dimensions");
    return number;
}

void validateVersion(const Json& model)
{
    const auto version = model.at("version").get<std::string>();
    require(version.size() > 4 && version.size() <= 8 && version[0] == '0' && version[1] == '.' &&
            version[2] >= '5' && version[2] <= '7' && version[3] == '.' &&
            version.find_first_not_of("0123456789", 4) == std::string::npos, "Supported NAM file versions: 0.5.x to 0.7.x");
}

double sampleRate(const Json& model, double fallback)
{
    const double rate = model.value("sample_rate", fallback);
    require(rate >= 8000 && rate <= 192000, "Invalid NAM sample rate");
    return rate;
}

void validateActivation(const nam::activations::ActivationConfig& activation)
{
    using Type = nam::activations::ActivationType;
    require(activation.type == Type::Tanh || activation.type == Type::ReLU || activation.type == Type::Sigmoid ||
            (activation.type == Type::LeakyReLU && std::isfinite(activation.negative_slope.value_or(0.01f))),
            "Unsupported NAM activation");
}

// Compute the exact count before NAM Core hands iterators over the flattened
// weights to its convolution layers. Matrix dimensions come from Core's parser.
size_t waveWeights(const nam::wavenet::WaveNetConfig& config)
{
    size_t count = 1; // serialized output scale
    int input = 1, previousHead = 0;
    for (const auto& layer : config.layer_array_params) {
        const int channels = dimension(layer.channels, 32);
        const int neck = dimension(layer.bottleneck, 32);
        const int head = dimension(layer.head_size, 32);
        const int headKernel = dimension(layer.head_kernel_size, 32);
        const auto& residual = layer.layer1x1_params;
        const auto& skip = layer.head1x1_params;
        const int skipChannels = skip.active ? dimension(skip.out_channels, 32) : neck;
        require(layer.input_size == input && layer.condition_size == 1 &&
                (!previousHead || (previousHead == channels && previousHead == skipChannels)),
                "Incompatible NAM layer dimensions");
        require(layer.groups_input == 1 && layer.groups_input_mixin == 1 && residual.groups == 1 && skip.groups == 1 &&
                (residual.active || channels == neck), "Unsupported NAM grouped convolution");
        require(!layer.conv_pre_film_params.active && !layer.conv_post_film_params.active &&
                !layer.input_mixin_pre_film_params.active && !layer.input_mixin_post_film_params.active &&
                !layer.activation_pre_film_params.active && !layer.activation_post_film_params.active &&
                !layer._layer1x1_post_film_params.active && !layer.head1x1_post_film_params.active,
                "Unsupported NAM modulation layer");
        count += input * channels + skipChannels * head * headKernel + (layer.head_bias ? head : 0);
        int receptive = headKernel - 1;
        for (size_t i = 0; i < layer.dilations.size(); ++i) {
            const int kernel = dimension(layer.kernel_sizes[i], 32);
            receptive += (kernel - 1) * dimension(layer.dilations[i], 4096);
            validateActivation(layer.activation_configs[i]);
            const bool gated = layer.gating_modes[i] != nam::wavenet::GatingMode::NONE;
            if (gated) validateActivation(layer.secondary_activation_configs[i]);
            const int output = gated ? 2 * neck : neck;
            count += output * (channels * kernel + 2); // main weights, bias, one conditioning input
            if (residual.active) count += channels * (neck + 1);
            if (skip.active) count += skipChannels * (neck + 1);
        }
        require(receptive <= 32768, "NAM receptive field too long");
        input = channels;
        previousHead = head;
    }
    require(previousHead == 1, "Only mono NAM captures are supported");
    return count;
}

// The file name and metadata are optional. Identify the A2 pair by the two
// validated WaveNet topologies, keeping other containers generically labelled.
int a2Channels(const nam::wavenet::WaveNetConfig& config)
{
    constexpr int dilations[]{1,3,7,17,41,101,239, 1,3,7,17,41,101,239, 1,13, 1,3,7,17,41,101,239};
    if (config.layer_array_params.size() != 1) return 0;
    const auto& layer = config.layer_array_params.front();
    if (layer.channels != layer.bottleneck || layer.head_kernel_size != 16 || !layer.head_bias
        || !layer.layer1x1_params.active || layer.head1x1_params.active
        || !std::ranges::equal(layer.dilations, dilations)) return 0;
    for (size_t i = 0; i < layer.dilations.size(); ++i) {
        const auto& activation = layer.activation_configs[i];
        if (layer.kernel_sizes[i] != (i == 14 || i == 15 ? 15 : 6)
            || layer.gating_modes[i] != nam::wavenet::GatingMode::NONE
            || activation.type != nam::activations::ActivationType::LeakyReLU
            || std::abs(activation.negative_slope.value_or(.01f) - .01f) > 1.e-6f) return 0;
    }
    return layer.channels;
}

NamModel readNetwork(const Json& model, double rate, int* a2 = nullptr)
{
    validateVersion(model);
    NamModel result{nullptr, {}, sampleRate(model, rate)};
    const auto& config = model.at("config");
    size_t required = 0;
    if (model.at("architecture") == "LSTM") {
        result.kind = NamKind::lstm;
        onlyKeys(config, {"input_size", "hidden_size", "num_layers"});
        require(config.at("hidden_size").is_number_integer() && config.at("num_layers").is_number_integer(),
                "Unsupported NAM dimensions");
        const int h = dimension(config.at("hidden_size"), 64);
        const int layers = dimension(config.at("num_layers"), 4);
        require(config.at("input_size") == 1, "Only mono NAM captures are supported");
        for (int i = 0; i < layers; ++i) required += 4 * h * ((i == 0 ? 1 : h) + h) + 6 * h;
        required += h + 1;
        result.definition = nam::lstm::create_config(config, result.sampleRate);
    } else {
        require(model.at("architecture") == "WaveNet", "Supported NAM architectures: WaveNet, LSTM and SlimmableContainer");
        onlyKeys(config, {"layers", "head", "head_scale", "in_channels"});
        require(config.value("head", Json(nullptr)).is_null() && config.value("in_channels", 1) == 1 &&
                config.at("head_scale").is_number() && std::isfinite(config.at("head_scale").get<float>()),
                "Unsupported NAM WaveNet head");
        const auto& groups = config.at("layers");
        require(groups.is_array() && !groups.empty() && groups.size() <= 4, "Unsupported NAM layer arrays");
        for (const auto& layer : groups) {
            onlyKeys(layer, {"input_size","condition_size","head_size","head_bias","head","channels","bottleneck","kernel_size",
                "kernel_sizes","dilations","activation","gated","gating_mode","secondary_activation","layer1x1","head1x1",
                "groups_input","groups_input_mixin","conv_pre_film","conv_post_film","input_mixin_pre_film","input_mixin_post_film",
                "activation_pre_film","activation_post_film","layer1x1_post_film","head1x1_post_film","slimmable"});
            const auto& delays = layer.at("dilations");
            require(delays.is_array() && !delays.empty() && delays.size() <= 24, "Unsupported NAM dilation count");
            if (layer.contains("head") && !layer["head"].is_null()) {
                const auto& head = layer["head"];
                onlyKeys(head, {"out_channels","kernel_size","bias","head_dilation"});
                require(head.value("head_dilation", 1) == 1, "Unsupported NAM head dilation");
            }
            require(!layer.contains("slimmable") || layer["slimmable"].is_null(), "Unsupported NAM channel-slicing layer");
        }
        auto wave = nam::wavenet::parse_config_json(config, result.sampleRate);
        required = waveWeights(wave);
        const int channels = a2Channels(wave);
        if (a2) *a2 = channels;
        // The badge identifies the pair. A fast kernel must also match
        // Core's exact layout for the individual network being loaded.
        if (channels && nam::wavenet::a2_fast::is_a2_shape(config, nullptr))
            result.definition = nam::wavenet::a2_fast::create_a2_fast_config(config, result.sampleRate);
        else
            result.definition = std::make_unique<nam::wavenet::WaveNetConfig>(std::move(wave));
    }
    const auto& weights = model.at("weights");
    require(weights.is_array() && weights.size() == required && required <= maxWeights, "Invalid NAM weight count");
    result.weights.reserve(required);
    for (const auto& value : weights) {
        require(value.is_number() && std::isfinite(value.get<float>()), "Invalid NAM weight");
        result.weights.push_back(value.get<float>());
    }
    return result;
}
}

NamModel readNamModel(std::span<const unsigned char> bytes, bool lite, NamModel* probeLite)
{
    VectorTanh::install();
    size_t tokens = 0;
    const auto json = Json::parse(bytes.begin(), bytes.end(), [&](int depth, auto, auto&) {
        require(depth <= 32 && ++tokens < 600000, "NAM document exceeds complexity limit");
        return true;
    });
    const auto rate = sampleRate(json, 48000.);
    if (json.at("architecture") != "SlimmableContainer") {
        require(!lite, "This NAM has no Lite model");
        return readNetwork(json, rate);
    }

    validateVersion(json);
    onlyKeys(json.at("config"), {"submodels"});
    const auto& submodels = json.at("config").at("submodels");
    require(submodels.is_array() && !submodels.empty() && submodels.size() <= 16, "Invalid NAM submodel list");
    require(!lite || submodels.size() > 1, "This NAM has no Lite model");
    const auto selectedIndex = lite ? 0 : submodels.size() - 1;
    bool a2 = submodels.size() == 2;
    double previous = 0.;
    NamModel selected{};
    for (size_t i = 0; i < submodels.size(); ++i) {
        const auto& entry = submodels[i];
        const auto threshold = entry.at("max_value").get<double>();
        require(std::isfinite(threshold) && threshold > previous, "Invalid NAM submodel thresholds");
        int width = 0;
        auto network = readNetwork(entry.at("model"), rate, a2 ? &width : nullptr);
        require(network.sampleRate == rate, "NAM submodel sample rate mismatch");
        a2 = a2 && width == (i == 0 ? 3 : 8) && threshold == (i == 0 ? .5 : 1.);
        // Only import needs both networks. Validate the rest without retaining them.
        if (i == selectedIndex) selected = std::move(network);
        else if (i == 0 && probeLite) *probeLite = std::move(network);
        previous = threshold;
    }
    require(previous >= 1., "Incomplete NAM submodel range");
    if (submodels.size() > 1) selected.kind = a2 ? NamKind::a2 : NamKind::fullAndLite;
    return selected;
}
}
