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

    bool loadBytes (std::vector<uint8_t> profile);
    const std::string& error() const { return err; }
    // In-place stereo blocks of at most 64 frames.
    int process (unsigned bus, float* interleaved, unsigned frames);
    using MicrophoneTransform = void (*)(void*, float&, float&);
    void setMicrophoneTransform (void* context, MicrophoneTransform transform)
    {
        microphoneContext = context;
        microphoneTransform = transform;
    }

    // State right after load().
    void reset();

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
