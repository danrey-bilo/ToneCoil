#pragma once
#include <juce_cryptography/juce_cryptography.h>
#include <atomic>
#include <chrono>
#include <mutex>

namespace tonecoil::store {
class LibraryLock
{
public:
    explicit LibraryLock(const juce::File& root, const std::atomic<bool>* cancelled = nullptr)
        : local(processMutex, std::defer_lock),
          shared("ToneCoil-Packages-" + juce::SHA256(root.getFullPathName().toLowerCase().toUTF8()).toHexString()),
          locked(acquire(cancelled)) {}
    ~LibraryLock() { if (locked) shared.exit(); }
private:
    bool acquire(const std::atomic<bool>* cancelled)
    {
        using namespace std::chrono;
        const auto until = steady_clock::now() + seconds(10);
        const auto waiting = [&] {
            return (!cancelled || !cancelled->load(std::memory_order_relaxed)) && steady_clock::now() < until;
        };
        while (waiting()) {
            if (local.try_lock_for(milliseconds(25))) break;
        }
        if (!local.owns_lock()) return false;
        while (waiting()) {
            if (shared.enter(25)) return true;
        }
        return false;
    }

    inline static std::timed_mutex processMutex;
    std::unique_lock<std::timed_mutex> local;
    juce::InterProcessLock shared;
public:
    const bool locked;
};
}
