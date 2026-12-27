// Bit-exact real FFT of factory_cabinet_v4.dll / factory_bostoncab.dll: MKL DFTI single precision,
// real domain, CCS storage, backward scale 1/N, MKL_CBWR_COMPATIBLE. Sizes 64, 256, 512, 1024, 2048, 4096, 8192.
// The kernels are statically translated from the DLL (see Engine/tools/fft_lift/sbt.js).
#pragma once

#include <memory>

namespace reyfx
{

class MklFftExact
{
public:
    MklFftExact();
    ~MklFftExact();
    MklFftExact (MklFftExact&&) noexcept;
    MklFftExact& operator= (MklFftExact&&) noexcept;

    // false if the size is not available
    bool init (int n);
    int size() const { return n; }

    // In place, like DftiComputeForward/Backward on a buffer of n + 2 floats.
    // io must be 64-byte aligned (the translated code paths were captured with aligned buffers).
    void forward (float* io);
    void inverse (float* io);

    static bool supported (int n);

private:
    struct Impl;
    std::unique_ptr<Impl> impl;
    int n = 0;
};

} // namespace reyfx
