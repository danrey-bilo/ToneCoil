#pragma once

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>
#include <string_view>

namespace tonecoil::cabinet {

struct Position {
    double x, y;
};

inline constexpr double useCapture = -1.0;

inline Position measuredPosition(const std::string& label, Position fallback)
{
    const auto xTag = label.find(" · X ");
    const auto yTag = label.find(" Y ");
    if (xTag == std::string::npos || yTag == std::string::npos || yTag <= xTag)
        return fallback;

    const auto read = [&](std::size_t offset, double alternate) {
        const auto* start = label.c_str() + offset;
        char* end = nullptr;
        const double value = std::strtod(start, &end);
        return end != start && std::isfinite(value) ? value : alternate;
    };
    constexpr std::string_view xPrefix = " · X ";
    const auto x = read(xTag + xPrefix.size(), 2.0 * fallback.x - 1.0);
    const auto y = read(yTag + 3, 1.0 - 2.0 * fallback.y);
    return {std::clamp((1.0 + x) / 2.0, 0.0, 1.0), std::clamp((1.0 - y) / 2.0, 0.0, 1.0)};
}

template <const auto& cabinetSpeakerCircles>
class MicrophonePosition {
public:
    void clearHistory() {
        low = 0.f;
        gain = targetGain;
        highs = targetHighs;
    }
    static constexpr Position center(unsigned speaker)
    {
        const auto& circle = cabinetSpeakerCircles[speaker];
        return {(circle[0] + circle[2] / 2.0) / 1000.0, (circle[1] + circle[3] / 2.0) / 1000.0};
    }

    void prepare(double rate, unsigned speakerIndex, Position measured, Position saved)
    {
        speaker = speakerIndex;
        anchor = constrain(measured);
        requested = saved;
        reference = coneDistance(anchor);
        crossover = 1.0f - static_cast<float>(std::exp(-2.0 * 3.141592653589793 * 1650.0 / rate));
        slew = 1.0f - static_cast<float>(std::exp(-1.0 / (.014 * rate)));
        low = 0.0f;
        update();
        gain = targetGain;
        highs = targetHighs;
    }

    void setAxis(unsigned axis, double value)
    {
        (axis == 0 ? requested.x : requested.y) = value;
        update();
    }

    float process(float sample)
    {
        // Keep the filter warm at the capture position.
        low += crossover * (sample - low);
        if (gain != targetGain) gain = approach(gain, targetGain);
        if (highs != targetHighs) highs = approach(highs, targetHighs);
        if (gain == 1.0f && highs == 1.0f) return sample;
        return gain * (sample + (highs - 1.0f) * (sample - low));
    }

private:
    double coneDistance(Position point) const
    {
        const auto& circle = cabinetSpeakerCircles[speaker];
        const auto origin = center(speaker);
        return std::hypot((point.x - origin.x) / (circle[2] / 2000.0),
                          (point.y - origin.y) / (circle[3] / 2000.0));
    }

    Position constrain(Position point) const
    {
        const auto origin = center(speaker);
        const double length = coneDistance(point);
        return length > 1.0 ? Position{origin.x + (point.x - origin.x) / length,
                                      origin.y + (point.y - origin.y) / length} : point;
    }

    void update()
    {
        const auto position = constrain({requested.x < 0.0 ? anchor.x : requested.x,
                                         requested.y < 0.0 ? anchor.y : requested.y});
        // Shape the response relative to the recorded position.
        const double delta = std::clamp(coneDistance(position) - reference, -1.0, 1.0);
        targetGain = static_cast<float>(std::pow(10.0, -1.0 * delta / 20.0));
        targetHighs = static_cast<float>(std::pow(10.0, -7.0 * delta / 20.0));
    }

    float approach(float current, float target) const
    {
        if (std::abs(target - current) < 0.00002f) return target;
        return current + slew * (target - current);
    }

    Position anchor{}, requested{};
    unsigned speaker{};
    double reference{};
    float low{}, crossover{}, slew{}, gain{1}, highs{1}, targetGain{1}, targetHighs{1};
};

} // namespace tonecoil::cabinet
