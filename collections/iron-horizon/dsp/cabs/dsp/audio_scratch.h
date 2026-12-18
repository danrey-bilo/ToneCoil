#pragma once

#include <array>
#include <cstddef>
#include <vector>

namespace reyfx_opt
{
class AudioScratch
{
public:
    explicit AudioScratch(std::size_t frames)
        : overflow(frames > packet.size() ? frames : 0),
          samples(overflow.empty() ? packet.data() : overflow.data())
    {
    }

    AudioScratch(const AudioScratch&) = delete;
    AudioScratch& operator=(const AudioScratch&) = delete;

    float* data() { return samples; }
    float& operator[](std::size_t index) { return samples[index]; }

private:
    // Module callbacks normally run on 64-frame packets. Keep longer calls valid.
    std::array<float, 64> packet{};
    std::vector<float> overflow;
    float* samples;
};
}
