#pragma once
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

// Independent source translation of the located GraphicEq StompModule_7Bands
// core in ReyFX 5.8.2. No plugin loader, binary code, or extracted executable data.
// Physical controls: seven band gains [-15,15] dB, level [-12,12] dB.
namespace reyfx {
struct EQ7Settings {
    std::array<float, 7> band_db{};
    float level_db = 0.0f;
    bool high_quality = true;
    bool bypass = false; // Local hard bypass. ReyFX framework transition unverified.
};

struct EQ7Band {
    float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
    float z1 = 0, z2 = 0, gain_db = 0, frequency = 100;
    float q = 4, width = 1, sample_rate = 0;

    void design() {
        if (sample_rate == 0) return;
        const float omega = (frequency * 6.283185482025146484375f) / sample_rate;
        // Original width-to-Q path uses CRT sinf, asinhf and sinhf.
        const float width_term = std::asinh(1.0f / (width + width));
        const float scaled = (width_term * omega) / std::sin(omega);
        const float sh = std::sinh(scaled);
        q = 1.0f / (sh + sh);
        const float amplitude = std::exp((gain_db * 0.5f) * 0.1151292547583580017f);

        // The original coefficient designer uses float polynomials rather than
        // CRT sin/cos. Order and every float rounding are intentional.
        float angle = omega;
        bool cosine_positive = true, sine_positive = true;
        if (omega > 1.5707963705062866211f) {
            if (omega <= 3.1415927410125732422f) {
                angle = 3.1415927410125732422f - omega;
                cosine_positive = false;
            } else if (omega <= 4.7123889923095703125f) {
                angle = omega - 3.1415927410125732422f;
                cosine_positive = false;
                sine_positive = false;
            } else {
                angle = 6.2831854820251464844f - omega;
                sine_positive = false;
            }
        }
        const float t = angle * angle;
        float cosine = 2.4801587642286904156e-5f - t * 2.7557319981497130357e-7f;
        cosine = cosine * t;
        cosine = cosine - 0.0013888889225199818611f;
        cosine = cosine * t;
        cosine = cosine + 0.041666667908430099487f;
        cosine = cosine * t;
        cosine = cosine - 0.5f;
        cosine = cosine * t;
        cosine = cosine + 1.0f;
        if (!cosine_positive) cosine = -cosine;
        float sine = 2.7557318844628753131e-6f - t * 2.5052107943679402533e-8f;
        sine = sine * t;
        sine = sine - 0.00019841270113829523325f;
        sine = sine * t;
        sine = sine + 0.0083333337679505348206f;
        sine = sine * t;
        sine = sine - 0.16666667163372039795f;
        sine = sine * t;
        sine = sine + 1.0f;
        sine = sine * angle;
        if (!sine_positive) sine = -sine;

        const float alpha = sine / (q + q);
        const float num = alpha * amplitude;
        const float den = alpha / amplitude;
        const float inverse = 1.0f / (den + 1.0f);
        const float middle = cosine * -2.0f;
        b0 = (num + 1.0f) * inverse;
        b1 = middle * inverse;
        b2 = (1.0f - num) * inverse;
        a1 = middle * inverse;
        a2 = (1.0f - den) * inverse;
    }

    void process(const float* input, float* output, std::size_t frames) {
        // Transposed DF-II, matching separate SSE mul/add/sub operations.
        for (std::size_t i = 0; i < frames; ++i) {
            const float x = input[i];
            const float y = x * b0 + z1;
            const float next1 = (x * b1 - y * a1) + z2;
            const float next2 = x * b2 - y * a2;
            output[i] = y;
            z1 = next1;
            z2 = next2;
        }
    }
};

static_assert(sizeof(EQ7Band) == 12 * sizeof(float), "Coefficient diagnostic layout");

class GraphicEQ7 {
public:
    GraphicEQ7() {
        constexpr std::array<float, 7> frequencies{100, 200, 400, 800, 1600, 3200, 6400};
        for (std::size_t i = 0; i < bands_.size(); ++i) bands_[i].frequency = frequencies[i];
    }

    void prepare(float sample_rate, std::size_t maximum_block_size) {
        if (!std::isfinite(sample_rate) || sample_rate < 32000 || sample_rate > 192000 ||
            maximum_block_size == 0 || maximum_block_size > (1u << 20))
            throw std::invalid_argument("Supported rates: 32000..192000; block size: 1..1048576");
        rate_ = sample_rate;
        buffer_.resize(maximum_block_size * 2);
        update_rates();
    }

    void reset() {
        // This matches the located original core reset: biquad delay states
        // clear, while the two resampler histories are retained.
        for (auto& b : bands_) {
            b.z1 = 0;
            b.z2 = 0;
        }
    }

    void reset_to_initial_state() {
        reset();
        up_.fill(0);
        down_.fill(0);
    }

    void set_band(std::size_t band, float db) {
        if (band >= 7 || !std::isfinite(db) || db < -15 || db > 15)
            throw std::invalid_argument("Band gain outside [-15, 15] dB");
        settings_.band_db[band] = db;
        bands_[band].gain_db = db;
        bands_[band].design();
    }

    void set_level(float db) {
        if (!std::isfinite(db) || db < -12 || db > 12)
            throw std::invalid_argument("Level outside [-12, 12] dB");
        settings_.level_db = db;
        level_ = std::pow(10.0f, db / 20.0f);
    }

    void set_high_quality(bool high_quality) {
        settings_.high_quality = high_quality;
        update_rates();
    }

    void set_bypass(bool value) { settings_.bypass = value; }

    const EQ7Settings& settings() const { return settings_; }

    void restore_settings(const EQ7Settings& value) {
        for (std::size_t i = 0; i < 7; ++i) set_band(i, value.band_db[i]);
        set_level(value.level_db);
        set_high_quality(value.high_quality);
        set_bypass(value.bypass);
    }

    const std::array<EQ7Band, 7>& bands() const { return bands_; }

    std::vector<unsigned char> save_state() const {
        std::vector<unsigned char> result;
        auto word = [&result](std::uint32_t v) {
            for (int i = 0; i < 4; ++i) result.push_back(static_cast<unsigned char>(v >> (8 * i)));
        };
        auto real = [&word](float value) {
            std::uint32_t v;
            std::memcpy(&v, &value, 4);
            word(v);
        };
        word(0x53375145);
        word(1);
        real(rate_);
        real(level_);
        word(static_cast<std::uint32_t>(buffer_.size() / 2));
        word(settings_.high_quality ? 1 : 0);
        word(settings_.bypass ? 1 : 0);
        for (const auto& band : bands_) {
            const float* values = reinterpret_cast<const float*>(&band);
            for (int i = 0; i < 12; ++i) real(values[i]);
        }
        for (float value : up_) real(value);
        for (float value : down_) real(value);
        return result;
    }

    void restore_state(const unsigned char* data, std::size_t bytes) {
        if (bytes != 396 || !data) throw std::invalid_argument("Invalid EQ7S state size");
        std::size_t offset = 0;
        auto word = [&]() {
            std::uint32_t value = 0;
            for (int i = 0; i < 4; ++i) value |= std::uint32_t(data[offset++]) << (8 * i);
            return value;
        };
        auto real = [&word]() {
            const auto value = word();
            float result;
            std::memcpy(&result, &value, 4);
            if (!std::isfinite(result)) throw std::invalid_argument("Nonfinite EQ7S state");
            return result;
        };
        if (word() != 0x53375145 || word() != 1) throw std::invalid_argument("Unsupported EQ7S state");
        const auto rate = real();
        const auto level = real();
        const auto block = word();
        const auto quality = word();
        const auto bypass = word();
        if (quality > 1 || bypass > 1 || level <= 0) throw std::invalid_argument("Invalid EQ7S flags/level");
        GraphicEQ7 restored;
        restored.prepare(rate, block);
        restored.settings_.high_quality = quality != 0;
        restored.settings_.bypass = bypass != 0;
        for (std::size_t b = 0; b < 7; ++b) {
            float* values = reinterpret_cast<float*>(&restored.bands_[b]);
            for (int i = 0; i < 12; ++i) values[i] = real();
            restored.settings_.band_db[b] = restored.bands_[b].gain_db;
            if (restored.bands_[b].gain_db < -15 || restored.bands_[b].gain_db > 15)
                throw std::invalid_argument("Invalid EQ7S band gain");
        }
        for (float& value : restored.up_) value = real();
        for (float& value : restored.down_) value = real();
        restored.level_ = level;
        restored.settings_.level_db = 20.0f * std::log10(level);
        *this = std::move(restored);
    }

    void process(const float* input, float* output, std::size_t frames) {
        if (!rate_ || frames * 2 > buffer_.size())
            throw std::invalid_argument("Call prepare; do not exceed maximum block size");
        if (settings_.bypass) {
            for (std::size_t i = 0; i < frames; ++i) output[i] = input[i];
            return;
        }
        if (!frames) return;
        bands_[0].process(input, output, frames);
        const std::size_t normal_bands = settings_.high_quality ? 6 : 7;
        for (std::size_t b = 1; b < normal_bands; ++b) bands_[b].process(output, output, frames);
        if (settings_.high_quality) {
            upsample(output, frames);
            bands_[6].process(buffer_.data(), buffer_.data(), frames * 2);
            downsample(output, frames);
        }
        for (std::size_t i = 0; i < frames; ++i) output[i] = output[i] * level_;
    }

private:
    void update_rates() {
        if (!rate_) return;
        for (std::size_t i = 0; i < 7; ++i) {
            bands_[i].sample_rate = (settings_.high_quality && i == 6) ? rate_ + rate_ : rate_;
            bands_[i].design();
        }
    }

    void upsample(const float* input, std::size_t frames) {
        for (std::size_t i = 0; i < frames; ++i) {
            const float x = input[i];
            const float a = (x - up_[2]) * 0.19284254312515258789f + up_[0];
            const float b = (x - up_[3]) * 0.67263507843017578125f + up_[1];
            up_[0] = x;
            up_[1] = x;
            up_[2] = a;
            up_[3] = b;
            buffer_[2 * i] = a;
            buffer_[2 * i + 1] = b;
        }
    }

    void downsample(float* output, std::size_t frames) {
        for (std::size_t i = 0; i < frames; ++i) {
            const float x = buffer_[2 * i], y = buffer_[2 * i + 1];
            const float a = (x - down_[2]) * 0.19284254312515258789f + down_[0];
            output[i] = (a + down_[3]) * 0.5f;
            const float b = (y - down_[3]) * 0.67263507843017578125f + down_[1];
            down_[0] = x;
            down_[1] = y;
            down_[2] = a;
            down_[3] = b;
        }
    }

    std::array<EQ7Band, 7> bands_{};
    EQ7Settings settings_{};
    std::array<float, 4> up_{}, down_{};
    std::vector<float> buffer_;
    float rate_ = 0, level_ = 1;
};
} // namespace reyfx
