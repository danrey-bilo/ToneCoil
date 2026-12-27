#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>

namespace tonecoil {
// One clock per processor, shared by every graph, including both sides of a
// graph transition. The audio thread latches it once per incoming host block.
class EngineTempo {
public:
    static constexpr double initial = 120., minimum = 20., maximum = 400.;
    static constexpr bool valid(double value) noexcept { return value >= minimum && value <= maximum; }

    double bpm() const noexcept { return requested.load(std::memory_order_relaxed); }
    void beginBlock() noexcept { blockValue = bpm(); }
    double forBlock() const noexcept { return blockValue; }

    // Only the control thread changes tempo and the tap history.
    bool set(double value) noexcept {
        if (!valid(value)) return false;
        lastTap = -1.;
        count = cursor = 0;
        return publish(value);
    }

    bool tap(double milliseconds) noexcept {
        constexpr double millisecondsPerMinute = 60000.;
        constexpr double tempoChangeThreshold = 0.22;
        constexpr double tenthsPerBpm = 10.;
        if (!std::isfinite(milliseconds) || milliseconds < 0.) return false;
        const double interval = milliseconds - lastTap;
        if (lastTap < 0. || interval > millisecondsPerMinute / minimum) {
            lastTap = milliseconds;
            count = cursor = 0;
            return false;
        }
        if (interval < millisecondsPerMinute / maximum) return false;
        lastTap = milliseconds;

        // A new beat should take effect immediately instead of being averaged
        // into the old tempo. Smooth normal timing variations over four beats.
        if (count > 0) {
            const double previousAverage = average();
            if (std::abs(interval - previousAverage) > previousAverage * tempoChangeThreshold)
                count = cursor = 0;
        }
        intervals[cursor] = interval;
        cursor = (cursor + 1) % intervals.size();
        count = std::min(count + 1, intervals.size());
        const double tenths = millisecondsPerMinute * tenthsPerBpm / average();
        return publish(std::round(tenths) / tenthsPerBpm);
    }

private:
    bool publish(double value) noexcept {
        return requested.exchange(value, std::memory_order_relaxed) != value;
    }

    double average() const noexcept {
        double sum = 0.;
        for (size_t i = 0; i < count; ++i) sum += intervals[i];
        return sum / static_cast<double>(count);
    }

    static_assert(std::atomic<double>::is_always_lock_free);
    std::atomic<double> requested{initial};
    double blockValue = initial;
    double lastTap = -1.;
    std::array<double, 4> intervals{};
    size_t cursor = 0, count = 0;
};
}
