#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

namespace tonecoil::engineDetail
{
class SlotBypass {
public:
    void prepare(int channels, int samples) {
        delay = samples;
        delayCursor = 0;
        faulted = false;
        dryDelay.assign(static_cast<size_t>(channels) * samples, 0.0f);
    }

    // An opted-in sleeping processor still owes the graph its declared delay.
    // Keep the dry ring current even when the host changes block length.
    bool passDry(float* const* channels, int count, int frames) noexcept {
        if (delay > 0) {
            for (int c = 0; c < count; ++c) {
                auto* ring = dryDelay.data() + c * delay;
                auto cursor = delayCursor;
                for (int i = 0; i < frames; ++i) {
                    std::swap(channels[c][i], ring[cursor]);
                    if (++cursor == delay) cursor = 0;
                }
            }
            delayCursor = (delayCursor + frames) % delay;
        }
        return !faulted;
    }

    template<typename Render>
    bool process(float* const* channels, int count, int frames, float* scratch, Render render) noexcept {
        if (faulted && delay == 0)
            return false;
        for (int c = 0; c < count; ++c) {
            auto* saved = scratch + c * frames;
            if (delay == 0) {
                std::copy_n(channels[c], frames, saved);
            } else {
                auto* ring = dryDelay.data() + c * delay;
                auto cursor = delayCursor;
                for (int i = 0; i < frames; ++i) {
                    saved[i] = ring[cursor];
                    ring[cursor] = channels[c][i];
                    if (++cursor == delay) cursor = 0;
                }
            }
        }
        if (delay > 0) delayCursor = (delayCursor + frames) % delay;
        if (!faulted) {
            try {
                if (!render()) faulted = true;
                for (int c = 0; c < count && !faulted; ++c)
                    faulted = !std::all_of(channels[c], channels[c] + frames,
                                           [](float value) { return std::isfinite(value); });
            } catch (...) {
                faulted = true;
            }
        }
        if (faulted)
            for (int c = 0; c < count; ++c)
                std::copy_n(scratch + c * frames, frames, channels[c]);
        return !faulted;
    }

private:
    std::vector<float> dryDelay;
    int delay = 0, delayCursor = 0;
    bool faulted = false;
};
}
