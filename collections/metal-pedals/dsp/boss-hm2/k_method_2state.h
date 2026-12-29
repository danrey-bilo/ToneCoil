#pragma once
#include <array>
#include <cmath>
#include <stdexcept>
namespace reyfx {
namespace kis {
// Recovered scalar form of the original two-state K-method matrix step.
// Design data belongs to the model; this code has no original-library calls.
struct CubicInverse {
    struct Point {
        double x, y;
    };
    struct Segment {
        double a, b, c, inverseSpacing;
    };
    std::array<Point, 201> points;
    std::array<Segment, 200> segments;
    double slopeLeft = 0, slopeRight = 0;
    double evaluate(double x) const {

        if (x <= points.front().x || points.back().x <= x) {
            if (x < points.back().x)
                return (x - points.front().x) * slopeLeft + points.front().y;
            return (x - points.back().x) * slopeRight + points.back().y;
        }
        unsigned lo = 0, hi = unsigned(points.size() - 1);
        while (hi - lo > 1) {
            const unsigned mid = (hi + lo) >> 1;
            if (points[mid].x <= x)
                lo = mid;
            else
                hi = mid;
        }
        const auto& s = segments[lo];
        const double t = (points[lo + 1].x - x) * s.inverseSpacing;
        return ((t * s.a + s.b) * t + s.c) * t + points[lo + 1].y;
    }
};
} // namespace kis
} // namespace reyfx
