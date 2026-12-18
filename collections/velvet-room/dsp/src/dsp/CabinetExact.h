// Bit-exact portable replacement for factory_cabinet_v4.dll (fe_cab_*). See README.md.
#pragma once

#include <cstdint>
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

    // Loads cabinet.fcb (FCB1, versions 1..4). Returns false and fills error() on failure.
    bool load (const std::string& assetPathUtf8);
    bool loadBytes (std::vector<uint8_t> profile);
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

    using MicrophoneTransform = void (*)(void*, float&, float&);
    void setMicrophoneTransform (void* context, MicrophoneTransform transform)
    {
        microphoneContext = context;
        microphoneTransform = transform;
    }

    // State right after load().
    void reset();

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
    std::vector<uint8_t> asset;
    std::string err;
    unsigned rate = 0;
};

} // namespace reyfx
