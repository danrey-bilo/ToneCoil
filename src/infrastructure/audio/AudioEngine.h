#pragma once

#include "usecases/audio/SlotDescriptors.h"
#include "core/audio/EngineTempo.h"
#include <functional>
#include <span>

namespace tonecoil {
namespace portable { class Program; }

class LocalRender {
public:
    virtual ~LocalRender() = default;
    virtual void process(float* const* channels, int count, int frames) = 0;
    virtual double tail() const noexcept { return 0.; }
    virtual int latency() const noexcept { return 0; }
    virtual void describe(SlotOptions&) const {}
    virtual void apply(size_t, double) {}
    virtual bool healthy() const noexcept { return true; }
    virtual std::uint64_t estimatedBytes() const noexcept { return 0; }
    virtual void finishPreparation() noexcept {}
    // Opt in only when history can be discarded without allocating in the callback.
    virtual bool canSuspend() const noexcept { return false; }
    virtual void suspend() noexcept {}
};

// The budget includes host buffers and DSP storage across all patch stages.
class GraphBudget {
public:
    struct Exceeded {};
    static constexpr std::uint64_t limit = 512ull * 1024 * 1024;
    static constexpr int maxLatency = 8 * 1024 * 1024;
    void charge(std::uint64_t bytes) {
        if (bytes > limit - used) throw Exceeded{};
        used += bytes;
    }
    void samples(std::uint64_t frames) {
        if (frames > limit / sizeof(float)) throw Exceeded{};
        charge(frames * sizeof(float));
    }
    std::uint64_t estimate() const noexcept { return used; }
private:
    std::uint64_t used = 0;
};
// Instances may select different networks from one shared file snapshot.
using LocalRenderFactory = std::function<std::unique_ptr<LocalRender>(double, int, int, const ChoiceValues&)>;

struct EffectModule {
    std::string effectId;
    int slotNumber = 0;
    ChoiceValues values;
    ControlValues controls;
    bool hostBypassed = false;
    ChannelFeed feed = ChannelFeed::module;
    LocalRenderFactory localFactory;
    ChannelProcessing channelProcessing = ChannelProcessing::full;
    int branchSide=-1;
    std::shared_ptr<std::vector<float>> branchBuffer;
    std::string assetRevision;
    std::shared_ptr<const portable::Program> program;
    const EngineTempo* clock = nullptr;
};

struct ChainReport {
    int latencySamples = 0;
    double tailSeconds = 0.0;
    std::vector<SlotOptions> options;
    std::uint64_t estimatedBytes = 0;
};

struct DspProfile {
    std::span<double> slotSeconds; // Indexed by slot number, with element zero unused.
    double bridgeSeconds = 0.0;
};

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();
    AudioEngine(const AudioEngine&) = delete;
    AudioEngine& operator=(const AudioEngine&) = delete;

    // Call with processing stopped. Failed preparation leaves dry audio.
    // Release keeps the requested module list for the next prepare.
    bool prepare(double sampleRate, int maxBlockSize, int channelCount, std::string& error);
    void release();

    // Validate immediately on a control thread, even before prepare.
    // Empty selects dry. Failure keeps the previous list.
    bool setChain(std::vector<EffectModule> modules, std::string& error);
    // A fixed graph is rebuilt from the library on each format change. It
    // doesn't need to keep file snapshots alive for a second prepare().
    enum class Selection { retain, discard };
    ChainReport loadAvailableSlots(std::vector<EffectModule> modules, std::string& omissions,
                                   GraphBudget* graphBudget = nullptr, Selection selection = Selection::retain);
    bool setSlotBypassed(int slotNumber, bool bypassed);
    bool setLiveControl(int slotNumber, const std::string& key, double value);

    // One audio thread renders planar float32 in place. Returns the first faulted slot
    // or zero. Faults use latency-aligned bypass until a rebuild.
    int process(float* const* channels, int channelCount, int frameCount, DspProfile* profile = nullptr) noexcept;

private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};

} // namespace tonecoil
