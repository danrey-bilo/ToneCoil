#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace reyfx {
struct DelayBiquad {
    float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;

    float process(float x) {
        const float y = x * b0 + z1;
        z1 = (x * b1 - y * a1) + z2;
        z2 = x * b2 - y * a2;
        return y;
    }

    void reset() {
        z1 = 0;
        z2 = 0;
    }

    void design(float rate, float frequency, float q, bool highpass = false) {
        if (highpass && frequency <= 0) {
            b0 = 1;
            b1 = b2 = a1 = a2 = 0;
            return;
        }
        const float omega = (frequency * 6.2831854820251465f) / rate;
        float angle = omega;
        bool cos_positive = true, sin_positive = true;
        if (omega > 1.5707963705062866f) {
            if (omega <= 3.1415927410125732f) {
                angle = 3.1415927410125732f - omega;
                cos_positive = false;
            } else if (omega <= 4.7123889923095703f) {
                angle = omega - 3.1415927410125732f;
                cos_positive = false;
                sin_positive = false;
            } else {
                angle = 6.2831854820251465f - omega;
                sin_positive = false;
            }
        }
        const float t = angle * angle;
        float cosine = 2.4801587642286904e-5f - t * 2.755731998149713e-7f;
        cosine = cosine * t;
        cosine = cosine - 0.001388888922519982f;
        cosine = cosine * t;
        cosine = cosine + 0.0416666679084301f;
        cosine = cosine * t;
        cosine = cosine - 0.5f;
        cosine = cosine * t;
        cosine = cosine + 1.0f;
        if (!cos_positive) cosine = -cosine;
        float sine = 2.7557318844628753e-6f - t * 2.5052107943679403e-8f;
        sine = sine * t;
        sine = sine - 0.00019841270113829523f;
        sine = sine * t;
        sine = sine + 0.008333333767950535f;
        sine = sine * t;
        sine = sine - 0.1666666716337204f;
        sine = sine * t;
        sine = sine + 1.0f;
        sine = sine * angle;
        if (!sin_positive) sine = -sine;
        const float alpha = sine / (q + q), inverse = 1.0f / (alpha + 1.0f);
        a1 = (cosine * -2.0f) * inverse;
        a2 = (1.0f - alpha) * inverse;
        if (highpass) {
            const float negative = -(cosine + 1.0f);
            b0 = (-negative * 0.5f) * inverse;
            b1 = inverse * negative;
            b2 = b0;
        } else {
            const float numerator = 1.0f - cosine;
            b0 = (numerator * 0.5f) * inverse;
            b1 = inverse * numerator;
            b2 = b0;
        }
    }
};

static_assert(sizeof(DelayBiquad) == 7 * sizeof(float), "Biquad diagnostic layout");

struct MultiTapDelay {
    std::vector<float> buffer;
    std::array<int, 3> old_taps{}, new_taps{};
    int write = 0, delay = 0, taps = 1, queued = 0;
    float progress = 0, step = 0;
    bool pending = false, fading = false;

    void prepare(int maximum_delay, int number_of_taps) {
        taps = number_of_taps;
        buffer.assign(std::size_t(maximum_delay) * taps + 1, 0);
        write = 0;
        old_taps.fill(0);
        new_taps.fill(0);
        progress = 0;
        pending = false;
        fading = false;
        queued = 0;
    }

    void set_delay(int samples) {
        delay = samples;
        set_internal_delay(samples);
    }

    void set_internal_delay(int samples) {
        if (fading) {
            queued = samples;
            pending = true;
            return;
        }
        int first = write - samples;
        if (first < 0) first += int(buffer.size());
        new_taps[0] = first;
        int multiple = samples;
        for (int i = 1; i < taps; ++i) {
            int pos = first - multiple;
            if (pos < 0) pos += int(buffer.size());
            new_taps[i] = pos;
            multiple += samples;
        }
        pending = false;
        fading = true;
        progress = 0;
    }

    std::array<float, 3> process(float x, bool read_all) {
        buffer[std::size_t(write)] = x;
        write = (write + 1) % int(buffer.size());
        std::array<float, 3> out{};
        const int count = read_all ? taps : 1;
        for (int i = 0; i < count; ++i) {
            const float old = buffer[std::size_t(old_taps[i])];
            old_taps[i] = (old_taps[i] + 1) % int(buffer.size());
            if (fading) {
                const float next = buffer[std::size_t(new_taps[i])];
                new_taps[i] = (new_taps[i] + 1) % int(buffer.size());
                out[i] = (1.0f - progress) * old + progress * next;
            } else
                out[i] = old;
        }
        if (fading) {
            progress = step + progress;
            if (1.0f < progress) {
                fading = false;
                for (int i = 0; i < count; ++i) old_taps[i] = new_taps[i];
                if (pending) set_internal_delay(queued);
            }
        }
        return out;
    }
};

class DigitalDelay {
public:
    // Original mode numbers are preserved. Native string names are qualified
    // separately against complete minimal VST3 states.
    enum class Mode : int { Mono = 0, Stereo = 1, Double = 2, LeftRight = 3, LCR = 4 };

    explicit DigitalDelay(bool native_model_defaults = true) {
        native_controls_ = native_model_defaults;
        if (native_model_defaults) {
            // MAF DigitalDelay attachment at RVA 0x221ae70 sets these three
            // fixed model values after obtaining the bare circuit instance.
            q_ = 1.0f;
            double_offset_seconds_ = 10.0f / 1000.0f;
            fade_seconds_ = 30.0f / 1000.0f;
        }
    }

    void prepare(float rate, std::size_t maximum_block) {
        if (!std::isfinite(rate) || rate < 32000 || rate > 192000 || !maximum_block ||
            maximum_block > (1u << 20))
            throw std::invalid_argument("Unsupported rate/block");
        if (rate_ != rate) {
            rate_ = rate;
            reallocate();
            design_filters();
            update_delays(false);
            reset();
        }
        maximum_block_ = maximum_block;
    }

    void reset() {
        // Original reset mutes wet output for the left delay's current length;
        // it resets filters/feedback without clearing the circular buffers.
        warmup_ = left_.delay;
        for (auto& filter : filters_) filter.reset();
        feedback_state_.fill(0);
    }

    void clearHistory() {
        std::fill(left_.buffer.begin(), left_.buffer.end(), 0.f);
        std::fill(right_.buffer.begin(), right_.buffer.end(), 0.f);
        for (auto& filter : filters_) filter.reset();
        feedback_state_.fill(0);
        warmup_ = 0;
    }

    void set_mode(Mode mode) {
        const int v = int(mode);
        if (v < 0 || v > 4) throw std::invalid_argument("Delay mode 0..4");
        if (mode_ != mode) {
            mode_ = mode;
            update_delays(true);
        }
    }

    void set_time(float milliseconds) {
        set_time_left(milliseconds);
        set_time_right(milliseconds);
    }

    void set_time_left(float milliseconds) {
        time(milliseconds);
        if (native_controls_) milliseconds = float(int(milliseconds));
        const float v = milliseconds / 1000.0f;
        if (seconds_[0] != v) {
            seconds_[0] = v;
            update_delays(false);
        }
    }

    void set_time_right(float milliseconds) {
        time(milliseconds);
        if (native_controls_) milliseconds = float(int(milliseconds));
        const float v = milliseconds / 1000.0f;
        if (seconds_[1] != v) {
            seconds_[1] = v;
            update_delays(false);
        }
    }

    void set_feedback(float value) {
        set_feedback_left(value);
        set_feedback_right(value);
    }

    void set_feedback_left(float value) {
        unit(value);
        feedback_[0] = value;
    }

    void set_feedback_right(float value) {
        unit(value);
        feedback_[1] = value;
    }

    void set_mix(float value) {
        unit(value);
        mix_ = value;
    }

    void set_filter(float frequency) {
        set_filter_left(frequency);
        set_filter_right(frequency);
    }

    void set_filter_left(float value) {
        frequency(value);
        if (cutoff_[0] != value) {
            cutoff_[0] = value;
            design_filters();
        }
    }

    void set_filter_right(float value) {
        frequency(value);
        if (cutoff_[1] != value) {
            cutoff_[1] = value;
            design_filters();
        }
    }

    void set_highpass(float value) {
        if (!std::isfinite(value) || value < 0 || value > 20000)
            throw std::invalid_argument("High-pass frequency");
        highpass_ = value;
        design_filters();
    }

    void set_filter_order(int left, int right) {
        if (left < 0 || left > 2 || right < 0 || right > 2) throw std::invalid_argument("Filter order");
        order_ = {left, right};
    }

    void set_filter_q(float value) {
        if (!std::isfinite(value) || value <= 0) throw std::invalid_argument("Filter Q");
        q_ = value;
        design_filters();
    }

    void set_double_offset(float milliseconds) {
        time(milliseconds);
        double_offset_seconds_ = milliseconds / 1000.0f;
        update_delays(false);
    }

    void set_fade_time(float milliseconds) {
        time(milliseconds);
        fade_seconds_ = milliseconds / 1000.0f;
        update_delays(false);
    }

    void set_bpm(float value) {
        if (!std::isfinite(value) || value <= 0) throw std::invalid_argument("BPM");
        bpm_ = value;
        if (sync_) update_delays(false);
    }

    void set_sync(bool value) {
        sync_ = value;
        update_delays(false);
    }

    void set_meter(int value) {
        set_meter_left(value);
        set_meter_right(value);
    }

    void set_meter_left(int value) {
        meter(value);
        if (meters_[0] != value) {
            meters_[0] = value;
            update_delays(false);
        }
    }

    void set_meter_right(int value) {
        meter(value);
        if (meters_[1] != value) {
            meters_[1] = value;
            update_delays(false);
        }
    }

    void set_input_db(float value) {
        finite(value);
        input_gain_ = std::exp(value * 0.115129254758358f);
    }

    void set_output_db(float value) {
        finite(value);
        const float v = value <= -180 ? 0.0f : std::exp(value * 0.115129254758358f);
        output_gain_ = {v, v};
    }

    void set_output_linear(float value) {
        finite(value);
        output_gain_ = {value, value};
    }

    void set_polarity(bool left_inverted, bool right_inverted) {
        polarity_ = {left_inverted ? -1.0f : 1.0f, right_inverted ? -1.0f : 1.0f};
    }

    void set_bypass(bool value) { bypass_ = value; }

    const std::array<DelayBiquad, 8>& filters() const { return filters_; }

    const MultiTapDelay& left() const { return left_; }

    const MultiTapDelay& right() const { return right_; }

    int warmup() const { return warmup_; }

    const std::array<float, 2>& feedback_state() const { return feedback_state_; }

    std::vector<unsigned char> save_state() const {
        std::vector<unsigned char> bytes;
        bytes.reserve((left_.buffer.size() + right_.buffer.size()) * 4 + 1024);
        auto word = [&bytes](std::uint32_t v) {
            for (int i = 0; i < 4; ++i) bytes.push_back(static_cast<unsigned char>(v >> (i * 8)));
        };
        auto real = [&word](float v) {
            std::uint32_t u;
            std::memcpy(&u, &v, 4);
            word(u);
        };
        auto array = [&real](const auto& values) {
            for (float v : values) real(v);
        };
        word(0x31534444);
        word(1);
        real(rate_);
        word(static_cast<unsigned>(maximum_block_));
        word(static_cast<unsigned>(maximum_delay_));
        word(static_cast<unsigned>(warmup_));
        word(static_cast<unsigned>(mode_));
        word((sync_ ? 1u : 0u) | (bypass_ ? 2u : 0u) | (native_controls_ ? 4u : 0u));
        real(input_gain_);
        real(mix_);
        real(bpm_);
        real(highpass_);
        real(q_);
        real(double_offset_seconds_);
        real(fade_seconds_);
        array(seconds_);
        array(feedback_);
        array(feedback_state_);
        array(output_gain_);
        array(polarity_);
        array(cutoff_);
        for (int v : order_) word(static_cast<unsigned>(v));
        for (int v : meters_) word(static_cast<unsigned>(v));
        for (const auto& f : filters_)
            for (float v : {f.b0, f.b1, f.b2, f.a1, f.a2, f.z1, f.z2}) real(v);
        for (const auto* line : {&left_, &right_}) {
            word(static_cast<unsigned>(line->write));
            word(static_cast<unsigned>(line->delay));
            word(static_cast<unsigned>(line->taps));
            word(static_cast<unsigned>(line->queued));
            real(line->progress);
            real(line->step);
            word((line->pending ? 1u : 0u) | (line->fading ? 2u : 0u));
            for (int v : line->old_taps) word(static_cast<unsigned>(v));
            for (int v : line->new_taps) word(static_cast<unsigned>(v));
            word(static_cast<unsigned>(line->buffer.size()));
            array(line->buffer);
        }
        return bytes;
    }

    void restore_state(const unsigned char* data, std::size_t size) {
        if (!data) throw std::invalid_argument("Missing DDS1 state");
        std::size_t pos = 0;
        auto word = [&]() {
            if (size - pos < 4) throw std::invalid_argument("Truncated DDS1 state");
            std::uint32_t v = 0;
            for (int i = 0; i < 4; ++i) v |= std::uint32_t(data[pos++]) << (i * 8);
            return v;
        };
        auto real = [&](bool allow_infinity = false) {
            const auto u = word();
            float v;
            std::memcpy(&v, &u, 4);
            if (std::isnan(v) || (!allow_infinity && !std::isfinite(v)))
                throw std::invalid_argument("Nonfinite DDS1 value");
            return v;
        };
        if (word() != 0x31534444 || word() != 1) throw std::invalid_argument("Unsupported DDS1 state");
        DigitalDelay result(false);
        result.rate_ = real();
        result.maximum_block_ = word();
        result.maximum_delay_ = int(word());
        result.warmup_ = int(word());
        const auto mode = word(), flags = word();
        if (result.rate_ < 32000 || result.rate_ > 192000 || !result.maximum_block_ ||
            result.maximum_block_ > (1u << 20) ||
            result.maximum_delay_ != int((result.rate_ * 2000.0f) / 1000.0f) || mode > 4 || flags > 7 ||
            result.warmup_ < 0 || result.warmup_ > result.maximum_delay_)
            throw std::invalid_argument("Invalid DDS1 preparation");
        result.mode_ = static_cast<Mode>(mode);
        result.sync_ = (flags & 1) != 0;
        result.bypass_ = (flags & 2) != 0;
        result.native_controls_ = (flags & 4) != 0;
        result.input_gain_ = real();
        result.mix_ = real();
        result.bpm_ = real();
        result.highpass_ = real();
        result.q_ = real();
        result.double_offset_seconds_ = real();
        result.fade_seconds_ = real();
        auto array = [&real](auto& values) {
            for (float& v : values) v = real();
        };
        array(result.seconds_);
        array(result.feedback_);
        array(result.feedback_state_);
        array(result.output_gain_);
        array(result.polarity_);
        array(result.cutoff_);
        for (int& v : result.order_) v = int(word());
        for (int& v : result.meters_) v = int(word());
        unit(result.mix_);
        if (result.bpm_ <= 0 || result.q_ <= 0 || result.highpass_ < 0 || result.highpass_ > 20000 ||
            result.double_offset_seconds_ < 0 || result.double_offset_seconds_ > 2 ||
            result.fade_seconds_ < 0 || result.fade_seconds_ > 2)
            throw std::invalid_argument("Invalid DDS1 controls");
        for (int i = 0; i < 2; ++i) {
            unit(result.feedback_[i]);
            frequency(result.cutoff_[i]);
            meter(result.meters_[i]);
            if (result.order_[i] < 0 || result.order_[i] > 2 || result.seconds_[i] < 0 ||
                result.seconds_[i] > 2)
                throw std::invalid_argument("Invalid DDS1 channel controls");
        }
        for (auto& f : result.filters_) {
            f.b0 = real();
            f.b1 = real();
            f.b2 = real();
            f.a1 = real();
            f.a2 = real();
            f.z1 = real();
            f.z2 = real();
        }
        int channel = 0;
        for (auto* line : {&result.left_, &result.right_}) {
            line->write = int(word());
            line->delay = int(word());
            line->taps = int(word());
            line->queued = int(word());
            line->progress = real(true);
            line->step = real(true);
            const auto state_flags = word();
            if (state_flags > 3) throw std::invalid_argument("Invalid DDS1 fade flags");
            line->pending = (state_flags & 1) != 0;
            line->fading = (state_flags & 2) != 0;
            for (int& v : line->old_taps) v = int(word());
            for (int& v : line->new_taps) v = int(word());
            const auto count = word();
            const int taps = channel++ == 0 ? 3 : 1;
            if (line->taps != taps || count != static_cast<unsigned>(result.maximum_delay_ * taps + 1) ||
                count > (size - pos) / 4 || line->write < 0 || line->write >= int(count) || line->delay < 0 ||
                line->delay > result.maximum_delay_ || line->queued < 0 ||
                line->queued > result.maximum_delay_ || line->step < 0 || line->progress < 0)
                throw std::invalid_argument("Invalid DDS1 circular buffer");
            for (int i = 0; i < taps; ++i)
                if (line->old_taps[i] < 0 || line->old_taps[i] >= int(count) || line->new_taps[i] < 0 ||
                    line->new_taps[i] >= int(count))
                    throw std::invalid_argument("Invalid DDS1 read tap");
            line->buffer.resize(count);
            array(line->buffer);
        }
        if (pos != size) throw std::invalid_argument("Unexpected DDS1 state length");
        *this = std::move(result);
    }

    void process(const float* left, const float* right, float* out_left, float* out_right,
                 std::size_t frames) {
        if (!rate_ || frames > maximum_block_) throw std::invalid_argument("Prepare sufficient block first");
        if (bypass_) {
            std::copy(left, left + frames, out_left);
            std::copy(right, right + frames, out_right);
            return;
        }
        const float sine = std::sin((mix_ - 0.5f) * 3.1415927410125732f);
        const float dry = std::sqrt((1.0f - sine) * 0.5f), wet = std::sqrt((sine + 1.0f) * 0.5f);
        for (std::size_t i = 0; i < frames; ++i) {
            const float l = left[i] * input_gain_, r = right[i] * input_gain_;
            float a, b;
            if (mode_ == Mode::Stereo || mode_ == Mode::Double) {
                const float hp_l = filters_[0].process(l), hp_r = filters_[1].process(r);
                const float feed_l = (polarity_[0] * feedback_[0]) * feedback_state_[0] + hp_l;
                const float feed_r = (polarity_[1] * feedback_[1]) * feedback_state_[1] + hp_r;
                const float lp_l = filter_chain(clamp(feed_l), 0), lp_r = filter_chain(clamp(feed_r), 1);
                a = left_.process(lp_l, false)[0];
                b = right_.process(lp_r, false)[0];
                if (warmup_ < 1) {
                    feedback_state_ = {a, b};
                    a = a * wet + dry * l;
                    b = b * wet + dry * r;
                } else {
                    a = dry * l;
                    b = dry * r;
                    --warmup_;
                }
            } else {
                const float mono = (r + l) * 0.5f;
                const float hp = filters_[0].process(mono);
                const float feed = (polarity_[0] * feedback_[0]) * feedback_state_[0] + hp;
                const auto taps = left_.process(filter_chain(clamp(feed), 0), mode_ != Mode::Mono);
                if (warmup_ < 1) {
                    if (mode_ == Mode::Mono) {
                        feedback_state_[0] = taps[0];
                        a = dry * l + taps[0] * wet;
                        b = dry * r + taps[0] * wet;
                    } else if (mode_ == Mode::LeftRight) {
                        feedback_state_[0] = taps[1];
                        a = taps[0] * wet + dry * l;
                        b = taps[1] * wet + dry * r;
                    } else {
                        feedback_state_[0] = taps[2];
                        a = (taps[0] + taps[1] * 0.7070000171661377f) * wet + dry * l;
                        b = (taps[2] + taps[1] * 0.7070000171661377f) * wet + dry * r;
                    }
                } else {
                    a = dry * l;
                    b = dry * r;
                    --warmup_;
                }
            }
            out_left[i] = output_gain_[0] * a;
            out_right[i] = output_gain_[1] * b;
        }
    }

private:
    static void finite(float v) {
        if (!std::isfinite(v)) throw std::invalid_argument("Nonfinite value");
    }

    static void unit(float v) {
        finite(v);
        if (v < 0 || v > 1) throw std::invalid_argument("Control 0..1");
    }

    static void time(float v) {
        finite(v);
        if (v < 0 || v > 2000) throw std::invalid_argument("Delay 0..2000 ms");
    }

    static void frequency(float v) {
        finite(v);
        if (v < 20 || v > 20000) throw std::invalid_argument("Filter 20..20000 Hz");
    }

    static void meter(int v) {
        if (v < 0 || v > 17) throw std::invalid_argument("Meter 0..17");
    }

    static float clamp(float v) {
        return -3.981071710586548f < v ? std::min(v, 3.981071710586548f) : -3.981071710586548f;
    }

    float filter_chain(float x, int channel) {
        const int first = channel == 0 ? 2 : 5;
        x = filters_[static_cast<std::size_t>(first)].process(x);
        if (order_[channel] == 2) x = filters_[static_cast<std::size_t>(first + 1)].process(x);
        if (order_[channel] >= 1) x = filters_[static_cast<std::size_t>(first + 2)].process(x);
        return x;
    }

    void design_filters() {
        if (!rate_) return;
        filters_[0].design(rate_, highpass_, 0.7070000171661377f, true);
        filters_[1].design(rate_, highpass_, 0.7070000171661377f, true);
        for (int i = 2; i < 5; ++i) filters_[static_cast<std::size_t>(i)].design(rate_, cutoff_[0], q_);
        for (int i = 5; i < 8; ++i) filters_[static_cast<std::size_t>(i)].design(rate_, cutoff_[1], q_);
    }

    void reallocate() {
        maximum_delay_ = int((rate_ * 2000.0f) / 1000.0f);
        left_.prepare(maximum_delay_, 3);
        right_.prepare(maximum_delay_, 1);
    }

    void update_delays(bool reset_feedback) {
        if (!rate_) return;
        const int fade_samples = int(rate_ * fade_seconds_);
        left_.step = 1.0f / float(fade_samples);
        right_.step = 1.0f / float(fade_samples);
        float samples_l, samples_r;
        if (!sync_) {
            samples_l = rate_ * seconds_[0];
            samples_r = rate_ * seconds_[1];
        } else if (native_controls_) {
            // The native effect framework sends the circuit an integer number
            // of milliseconds even when the note value is a triplet.
            const float ms_l = float(int(((meter_factors_[meters_[0]] * 60.0f) / bpm_) * 1000.0f));
            const float ms_r = float(int(((meter_factors_[meters_[1]] * 60.0f) / bpm_) * 1000.0f));
            samples_l = (ms_l / 1000.0f) * rate_;
            samples_r = (ms_r / 1000.0f) * rate_;
        } else {
            samples_l = ((meter_factors_[meters_[0]] * 60.0f) / bpm_) * rate_;
            samples_r = ((meter_factors_[meters_[1]] * 60.0f) / bpm_) * rate_;
        }
        int a = std::min(int(samples_l), maximum_delay_), b = std::min(int(samples_r), maximum_delay_);
        if (mode_ == Mode::Double) {
            b = a - int(rate_ * double_offset_seconds_);
            if (b < 1)
                b = 0;
            else
                b = std::min(b, int((2000.0f / 1000.0f) * rate_));
        }
        left_.set_delay(a);
        if (mode_ == Mode::Stereo || mode_ == Mode::Double) right_.set_delay(b);
        if (reset_feedback) {
            warmup_ = (mode_ == Mode::Stereo || mode_ == Mode::Double) ? std::max(a, b) : a;
            feedback_state_.fill(0);
        }
    }

    static constexpr std::array<float, 18> meter_factors_{
        .125f, .1875f, .0833333358168602f, .25f, .375f, .1666666716337204f,  .5f, .75f, .3333333432674408f,
        1.f,   1.5f,   .6666666865348816f, 2.f,  3.f,   1.3333333730697632f, 4.f, 6.f,  2.6666667461395264f};
    float rate_ = 0;
    std::size_t maximum_block_ = 0;
    int maximum_delay_ = 0, warmup_ = 0;
    Mode mode_ = Mode::Stereo;
    float input_gain_ = 1, mix_ = .5f, bpm_ = 120, highpass_ = 0, q_ = .7070000171661377f;
    float double_offset_seconds_ = 0, fade_seconds_ = 0.0020000000949949026f;
    std::array<float, 2> seconds_{}, feedback_{}, feedback_state_{}, output_gain_{1, 1}, polarity_{1, 1},
        cutoff_{10000, 10000};
    std::array<int, 2> order_{}, meters_{};
    bool sync_ = false, bypass_ = false, native_controls_ = false;
    std::array<DelayBiquad, 8> filters_{};
    MultiTapDelay left_, right_;
};
}
