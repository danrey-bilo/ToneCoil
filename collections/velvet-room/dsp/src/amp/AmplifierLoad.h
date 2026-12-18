#pragma once

#include <array>
#include <cstdint>
#include <span>

namespace velvet {

class AmplifierLoad {
public:
    static constexpr unsigned busCount = 3;

    void load(std::span<const uint8_t> bytes);
    void process(unsigned bus, float* interleaved, unsigned frames);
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

} // namespace velvet
