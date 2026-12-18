#pragma once

#include "MklFftExact.h"
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <new>
#include <stdexcept>

extern "C" const unsigned char sunset_amp_asset[];
extern "C" const uint32_t sunset_amp_asset_size;

namespace reyfx {
class SpringFFT {
public:
    explicit SpringFFT(unsigned n) : buffer(static_cast<float*>(std::aligned_alloc(64, (n + 17) / 16 * 64))),
                                      size(n) {
        if (!buffer) throw std::bad_alloc();
        if (!fft.init(int(n))) throw std::runtime_error("Unsupported spring FFT size");
    }

    void forward(float* audio) {
        std::copy_n(audio, size, buffer.get());
        std::fill_n(buffer.get() + size, 2, 0.0f);
        fft.forward(buffer.get());
        std::copy_n(buffer.get(), size + 2, audio);
        audio[1] = audio[size];
        if (audio[size / 2 + 1] == 0.0f) audio[size / 2 + 1] = -0.0f;
    }

    void inverse(float* audio) {
        std::copy_n(audio, size, buffer.get());
        buffer.get()[size] = audio[1];
        buffer.get()[size + 1] = 0.0f;
        fft.inverse(buffer.get());
        std::copy_n(buffer.get(), size, audio);
    }

private:
    struct Free {
        void operator()(float* address) const { std::free(address); }
    };
    std::unique_ptr<float, Free> buffer;
    MklFftExact fft;
    unsigned size;
};

inline const unsigned char* springDesignResource(unsigned& bytes) {
    bytes = sunset_amp_asset_size;
    return sunset_amp_asset;
}
}
