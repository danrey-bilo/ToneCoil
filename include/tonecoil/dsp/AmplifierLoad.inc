#include "AmplifierLoad.h"
#include "ByteReader.h"
#include <algorithm>
#include <cstring>

namespace tonecoil::dsp {
namespace {

constexpr size_t inputCoefficients = 36;
constexpr size_t outputCoefficients = 42;
constexpr size_t stateVector = 48;
constexpr size_t directCoefficient = 54;

template<unsigned Dimension>
float step(double* coefficients, float input) {
    const auto* previous = coefficients + stateVector;
    const auto* feed = coefficients + inputCoefficients;
    const auto* out = coefficients + outputCoefficients;
    const double s0 = previous[0], s1 = previous[1], s2 = previous[2], s3 = previous[3];
    const double s4 = previous[4], s5 = previous[5];
    const double u = input;
    double even, odd;
    // Keep the measured circuit's summation order.
    if constexpr (Dimension == 4) {
        for (unsigned row = 0; row < Dimension; ++row) {
            const auto* a = coefficients + row * Dimension;
            coefficients[stateVector + row] = ((a[2] * s2 + s0 * a[0]) + feed[row] * u)
                                             + (s3 * a[3] + s1 * a[1]);
        }
        even = s2 * out[2] + s0 * out[0];
        odd = out[3] * s3 + s1 * out[1];
    } else {
        for (unsigned row = 0; row < Dimension; ++row) {
            const auto* a = coefficients + row * Dimension;
            coefficients[stateVector + row] = (feed[row] * u + ((a[2] * s2 + s0 * a[0]) + a[4] * s4))
                                             + ((a[3] * s3 + a[1] * s1) + a[5] * s5);
        }
        even = s2 * out[2] + out[0] * s0 + s4 * out[4];
        odd = out[3] * s3 + s1 * out[1] + s5 * out[5];
    }
    return float(odd + even + coefficients[directCoefficient] * u);
}

}

void AmplifierLoad::load(std::span<const uint8_t> bytes) {
    ByteReader data(bytes);
    if (data.read<uint32_t>() != 0x314c4146u || data.read<uint32_t>() != busCount)
        throw std::runtime_error("Invalid speaker load format");

    for (auto& bus : buses) {
        const auto family = data.read<uint32_t>();
        bus.enabled = data.read<uint32_t>() != 0;
        bus.bypass = data.read<uint32_t>() != 0;
        bus.skip = data.read<uint32_t>();
        const auto base = data.read<float>();
        const auto output = data.read<float>();
        if (family < 1 || family > 2 || base == 0.0f) throw std::runtime_error("Invalid speaker load");
        bus.dimension = family == 1 ? 4 : 6;
        bus.scale = (output + base) / base;
        for (auto& coefficients : bus.channel) {
            coefficients.fill(0);
            const auto copy = [&](size_t offset, size_t count) {
                const auto block = data.take(count * sizeof(double));
                std::memcpy(coefficients.data() + offset, block.data(), block.size());
            };
            copy(0, bus.dimension * bus.dimension);
            copy(inputCoefficients, bus.dimension);
            copy(outputCoefficients, bus.dimension);
            copy(directCoefficient, 1);
        }
    }
}

bool AmplifierLoad::active(unsigned bus) const {
    return bus < buses.size() && buses[bus].enabled && !buses[bus].bypass;
}

template<unsigned Dimension>
void AmplifierLoad::render(Bus& bus, float* interleaved, unsigned first, unsigned frames) {
    for (unsigned channel = 0; channel < 2; ++channel) {
        auto* coefficients = bus.channel[channel].data();
        for (unsigned frame = first; frame < frames; ++frame) {
            auto& sample = interleaved[2 * frame + channel];
            sample = step<Dimension>(coefficients, sample) * bus.scale;
        }
    }
}

void AmplifierLoad::process(unsigned index, float* interleaved, unsigned frames) {
    if (!active(index)) return;
    auto& bus = buses[index];
    const unsigned first = std::min(bus.skip, frames);
    bus.skip -= first;
    if (bus.dimension == 4) render<4>(bus, interleaved, first, frames);
    else render<6>(bus, interleaved, first, frames);
}

} // namespace tonecoil::dsp
