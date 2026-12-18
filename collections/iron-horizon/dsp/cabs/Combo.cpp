#include "Combo.h"
#include "audio/Blocks.h"
#include "audio/ByteReader.h"

extern "C" const uint8_t sunset_load[];
extern "C" const uint32_t sunset_load_size;

namespace sunset {
void Combo::prepare(double rate, std::span<const uint32_t> selection, std::span<const double> values) {
    speaker.prepare(rate, selection, values);
    const unsigned rateIndex = rate == 44100 ? 0 : rate == 48000 ? 1 : 2;
    const auto target = selection.front() * 3 + rateIndex;
    const bool warmUp = selection.back() != 0;
    ByteReader data({sunset_load, sunset_load_size});
    for (unsigned index = 0; index <= target; ++index) {
        bus = data.read<uint32_t>();
        const auto warm = data.read<uint32_t>();
        const auto coefficients = data.take(data.read<uint32_t>());
        if (index != target) continue;
        if (bus >= AmplifierLoad::busCount || warm > 1600000)
            throw std::runtime_error("Invalid speaker load");
        load.load(coefficients);
        matched = load.active(bus);
        if (matched && warmUp) {
            for (uint32_t i = 0; i < warm; i += blockFrames) {
                StereoBlock silent{};
                load.process(bus, silent.data(), std::min(blockFrames, warm - i));
            }
        }
    }
}
}
