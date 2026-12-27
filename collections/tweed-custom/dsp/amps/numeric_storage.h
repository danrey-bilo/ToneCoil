#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace reyfx {
struct NumericLink {
    unsigned source, offset, target, addend;
};

struct NumericMask {
    unsigned source, word, mask;
};

// Source-owned numeric storage. Layout and coefficients are captured before input;
// executable arithmetic is separately reconstructed and independently qualified.
template<class L> class NumericStorage {
public:
    alignas(32) std::array<uint32_t, L::rootWords> w{};
    std::array<std::vector<uint32_t>, L::regionCount> regions;
    std::array<unsigned, L::regionCount> regionSizes = L::sizes;

    uint32_t* words(unsigned i) { return i ? regions[i].data() : w.data(); }

    const uint32_t* words(unsigned i) const { return i ? regions[i].data() : w.data(); }

    int64_t address() { return reinterpret_cast<int64_t>(w.data()); }

    void relink() {
        for (const auto& l : L::links) {
            const auto p = reinterpret_cast<uint64_t>(words(l.target)) + l.addend;
            std::memcpy(reinterpret_cast<unsigned char*>(words(l.source)) + l.offset, &p, 8);
        }
    }

    void allocate() {
        for (unsigned i = 1; i < L::regionCount; ++i) regions[i].assign(regionSizes[i], 0);
    }

    void allocate(const std::array<unsigned, L::regionCount>& sizes) {
        regionSizes = sizes;
        allocate();
    }

    void loadCanonical(const uint32_t* a) {
        unsigned pos = 0;
        for (unsigned i = 0; i < L::regionCount; ++i)
            if (!L::scratch[i]) {
                std::copy_n(a + pos, regionSizes[i], words(i));
                pos += regionSizes[i];
            }
        relink();
    }

    auto snapshot() const {
        std::vector<uint32_t> a;
        a.reserve(L::stateWords);
        for (unsigned ix = 0; ix < L::regionCount; ++ix) {
            if (L::scratch[ix]) continue;
            std::vector<uint32_t> r(words(ix), words(ix) + regionSizes[ix]);
            for (const auto& l : L::links)
                if (l.source == ix) {
                    r[l.offset / 4] = 0;
                    r[l.offset / 4 + 1] = 0;
                }
            for (const auto& m : L::masks)
                if (m.source == ix) r[m.word] &= m.mask;
            if (ix == 0) {
                for (unsigned i : L::zero) r[i] = 0;
                for (unsigned i : L::booleans) r[i] &= 255;
            }
            a.insert(a.end(), r.begin(), r.end());
        }
        return a;
    }
};
}
