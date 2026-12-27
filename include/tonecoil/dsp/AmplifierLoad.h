#pragma once

#include <array>
#include <cstdint>
#include <span>

namespace tonecoil::dsp {

class AmplifierLoad {
public:
    static constexpr unsigned busCount = 3;

    void load(std::span<const uint8_t> bytes);
    void process(unsigned bus, float* interleaved, unsigned frames);
    // A fresh load has zero history. Silence only consumes initial skip.
    void primeSilence(unsigned index, unsigned samples) {
        auto& pending = buses[index].skip;
        pending = pending > samples ? pending - samples : 0;
    }
    void clearHistory(unsigned index) {
        for (auto& ch : buses[index].channel)
            for (unsigned i=48;i<54;++i) ch[i]=0.;
    }
    bool active(unsigned bus) const;

private:
    struct Bus {
        unsigned dimension{}, skip{};
        bool enabled{}, bypass{};
        float scale{1.0f};
        std::array<double, 55> channel[2]{};
    };

    template<unsigned Dimension>
    static void render(Bus& bus, float* interleaved, unsigned first, unsigned frames);
    std::array<Bus, busCount> buses{};
};

} // namespace tonecoil::dsp
