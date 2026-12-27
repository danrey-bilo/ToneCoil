#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace reyfx
{

class MklFftExact;

class CabinetExact
{
public:
    static constexpr unsigned kMaxBlock = 64;
    static constexpr unsigned kBuses = 3;

    CabinetExact();
    ~CabinetExact();
    CabinetExact (const CabinetExact&) = delete;
    CabinetExact& operator= (const CabinetExact&) = delete;

    #if !defined(__wasm__)
    // Loads cabinet.fcb (FCB1, versions 1..4). Returns false and fills error() on failure.
    bool load (const std::string& assetPathUtf8);
    void reset();
    #endif
    bool loadBytes (std::vector<uint8_t> profile);

    // Non-realtime. A version 4 single-bus header followed by three FIRs and,
    // when enabled, two room responses. No reader or source is kept afterwards.
    using Expand = std::function<void(unsigned, std::vector<uint8_t>&)>;
    bool loadParts(const std::vector<uint8_t>& header, const Expand& expand);
    const std::string& error() const { return err; }
    unsigned sampleRate() const { return rate; }
    unsigned kind (unsigned bus) const;   // 0 = ordinary cabinet, 3..8 rotary/boston post-stage, 9 boston

    // fe_cab_process: in place, interleaved stereo, frames <= 64. Returns 0, or -1 on error
    // (bad bus/size, or a rotary-kind cabinet called without its side cabinet, like the DLL).
    int process (unsigned bus, float* interleaved, unsigned frames);
    // fe_cab_process_rotary: post-stage after the rotary / boston side cabinet (in place).
    int processRotary (unsigned bus, float* interleaved, unsigned frames);
    // fe_cab_process_vibratone: `low` (in place) and `wet` are the vibratone outputs.
    int processVibratone (unsigned bus, float* low, const float* wet, unsigned frames);

    using MicrophoneTransform = void (*)(void*, float&, float&, float*);
    void setMicrophoneTransform (void* context, MicrophoneTransform transform)
    {
        microphoneContext = context;
        microphoneTransform = transform;
    }

    // Advance a newly prepared, silent cabinet without evaluating its FFTs.
    void primeSilence(uint32_t samples);
    void clearHistory();
    void setConnectedMics(bool a, bool b) { connected[0] = a; connected[1] = b; }

    // Diagnostics (last processed block, like the DLL's internal taps): 0 = room 0 output,
    // 1 = room 1 output, 2 = room 0 input, 3 = room 1 input. nullptr for a bad bus.
    const float* debugBuffer (unsigned bus, int which) const;

    struct Cab;
private:
    int run (unsigned bus, float* io, unsigned n, bool rotary, const float* wet);
    void* microphoneContext = nullptr;
    MicrophoneTransform microphoneTransform = nullptr;
    std::vector<std::unique_ptr<Cab>> cabs;
    std::map<int, std::unique_ptr<MklFftExact>> ffts;
    void parse(const std::vector<uint8_t>& bytes, const Expand* expand = nullptr);
    bool connected[2]{ true, true };
    #if !defined(__wasm__)
    std::vector<uint8_t> asset;
    #endif
    std::string err;
    unsigned rate = 0;
};

} // namespace reyfx
