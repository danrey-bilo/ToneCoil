#pragma once
#include <juce_core/juce_core.h>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <future>
#include <functional>
#include <utility>
#include <map>
#include <mutex>
#include <thread>
#include <string_view>

namespace tonecoil::presetCatalog
{
struct Index
{
    juce::Array<juce::File> files;
    juce::Array<juce::File> unreadableFolders;
    std::map<juce::File, juce::String> userStamps;
    std::map<juce::File, juce::StringArray> dependencies;
    juce::String name(const juce::File&) const;
    juce::String bank(const juce::File&, const juce::File& root) const;
};
// A reserved path keeps built-in presets addressable in saved sessions without extracting them.
juce::File factoryRoot(const juce::File& root);
juce::File firstSessionPreset(const juce::File& root);
std::string_view factoryData(const juce::File& file, const juce::File& root);
bool isFactory(const juce::File&, const juce::File& root);
juce::String userStamp(const juce::File&, const juce::File& root);
Index available(const juce::File& root, const juce::StringArray& modules, const juce::File& selected,
                const std::atomic<bool>* cancelled = nullptr);

class Scanner
{
public:
    Scanner() = default;
    explicit Scanner(std::function<void()> notify) : onComplete(std::move(notify)) {}
    ~Scanner();
    // The returned result can be discarded while the processor still owns the job.
    std::future<Index> scan(juce::File root, juce::StringArray modules, juce::File selected, std::shared_ptr<std::atomic<bool>> cancelled);
    void requestStop();

private:
    void run();
    struct Scan
    {
        std::shared_ptr<std::atomic<bool>> cancelled;
        std::packaged_task<Index()> job;
    };
    const std::function<void()> onComplete;
    std::mutex guard;
    std::condition_variable changed;
    std::deque<Scan> jobs;
    std::shared_ptr<std::atomic<bool>> active;
    bool stopping = false;
    std::thread worker;
};
}
