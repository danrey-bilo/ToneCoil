#include "TunerPitch.h"
#include <algorithm>
#include <cmath>
#include <numeric>

namespace tonecoil
{
double detectTunerPitch(const TunerFrame& frame)
{
    // Cumulative mean normalised difference (YIN), measured on the UI thread.
    // A 28 Hz floor includes the open B of a five-string bass.
    const auto& samples = frame.samples;
    if (!std::isfinite(frame.sampleRate) || frame.sampleRate <= 0.0 || frame.sampleRate > 192000.0)
        return 0.0;
    const int first = std::max(2, static_cast<int>(std::floor(frame.sampleRate / 1500.0)));
    const int last = std::min(510, static_cast<int>(std::ceil(frame.sampleRate / 28.0)));
    if (last <= first + 2) return 0.0;
    const double mean = std::accumulate(samples.begin(), samples.end(), 0.0) / samples.size();
    double energy = 0;
    for (const auto sample : samples) energy += (sample - mean) * (sample - mean);
    if (!(energy > 1.0e-7 * samples.size()) || !std::isfinite(energy)) return 0.0;
    const size_t window = samples.size() - static_cast<size_t>(last);
    std::array<double, 511> difference {};
    double running = 0.0;
    for (int lag = 1; lag <= last; ++lag)
    {
        double sum = 0.0;
        for (size_t i = 0; i < window; ++i)
        {
            const double d = samples[i] - samples[i + static_cast<size_t>(lag)];
            sum += d * d;
        }
        running += sum;
        difference[static_cast<size_t>(lag)] = running > 0 ? sum * lag / running : 1.0;
        const int k = lag - 1;
        if (k >= first && difference[k] < .14 && difference[k] <= difference[k - 1]
                       && difference[k] <= difference[lag])
        {
            const double curvature = difference[k - 1] - 2.0 * difference[k] + difference[lag];
            const double adjustment = curvature > 0.0
                ? std::clamp(.5 * (difference[k - 1] - difference[lag]) / curvature, -.5, .5)
                : 0.0;
            const double period = k + adjustment;
            // At high notes a fraction of a sample spans several cents. Estimate across
            // multiple whole cycles, keeping the original YIN period if the note drifts.
            constexpr int length = 512;
            const int cycles = std::min(6, static_cast<int>((samples.size() / 2) / period));
            if (cycles < 2) return frame.sampleRate / period;
            const int centre = static_cast<int>(std::round(period * cycles));
            const int radius = std::max(2, static_cast<int>(std::round(period * .16)));
            const auto squaredDistance = [&](int delay) {
                double sum = 0.0;
                for (int i = 0; i < length; ++i)
                {
                    const double delta = samples[i] - samples[i + delay];
                    sum += delta * delta;
                }
                return sum;
            };
            int best = centre;
            double minimum = squaredDistance(centre);
            for (int delay = centre - radius; delay <= centre + radius; ++delay)
            {
                const double distance = squaredDistance(delay);
                if (distance < minimum) { best = delay; minimum = distance; }
            }
            const double before = squaredDistance(best - 1), after = squaredDistance(best + 1);
            const double bend = before - 2.0 * minimum + after;
            const double fine = bend > 0.0 ? std::clamp(.5 * (before - after) / bend, -.5, .5) : 0.0;
            const double refinedMinimum = minimum + .25 * (after - before) * fine;
            if (refinedMinimum > .25 * length * energy / samples.size()) return frame.sampleRate / period;
            return frame.sampleRate * cycles / (best + fine);
        }
    }
    return 0.0;
}

}
