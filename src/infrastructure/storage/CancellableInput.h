#pragma once

#include <juce_core/juce_core.h>
#include <atomic>

namespace tonecoil::store
{
inline bool stopRequested(const std::atomic<bool>* stop)
{
    return stop && stop->load(std::memory_order_relaxed);
}

class CancellableInput final : public juce::InputStream
{
public:
    CancellableInput(juce::InputStream& input, const std::atomic<bool>* stop) : source(input), cancelled(stop) {}

    juce::int64 getTotalLength() override { return source.getTotalLength(); }
    juce::int64 getPosition() override { return source.getPosition(); }
    bool setPosition(juce::int64 position) override { return !stopRequested(cancelled) && source.setPosition(position); }
    bool isExhausted() override { return stopRequested(cancelled) || source.isExhausted(); }
    int read(void* output, int size) override { return stopRequested(cancelled) ? 0 : source.read(output, size); }

private:
    juce::InputStream& source;
    const std::atomic<bool>* cancelled;
};
}
