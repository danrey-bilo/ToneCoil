#pragma once
#include "twin57custom_core.h"
#include "twin57custom_clock.h"
#include "mapped_module.h"

namespace reyfx {
struct Twin57customTraits {
    using Raw = Twin57customRaw;
    inline static constexpr unsigned count = 7, bypass = 6, rateWord = 1;
    inline static constexpr std::array<const char*, 7> names{
        {"Input_FenderCustomTwin", "Presence_FenderCustomTwin", "Bass_FenderCustomTwin",
         "Treble_FenderCustomTwin", "VolBright_FenderCustomTwin", "VolNormal_FenderCustomTwin", "Bypass"}};
    inline static constexpr std::array<float, 7> defaults{{0.0f, 2.0f, 8.0f, 6.5f, 5.0f, 5.0f, 0.0f}},
        low{{0, 1, 1, 1, 1, 1, 0}}, high{{1, 12, 12, 12, 12, 12, 1}};
    inline static constexpr std::array<bool, 7> discrete{{true, false, false, false, false, false, true}};
    inline static constexpr const char* tag = "TF51";
    inline static constexpr auto skipped = twin57customSkipped;
    inline static constexpr auto resetAt = twin57customResetAt;

    static float rate(const Raw& r) { return r.channels[0].f(1); }

    static float mapped(unsigned i, float v) {
        switch (i) {
            case 0: {
                constexpr float values[]{0.0f, 2.0f};
                return values[unsigned(v)];
            }
            case 1:
                return std::max(0.0f, std::min(1.0f, ((v - (1.0f)) * 1.0f) / 11.0f));
            case 2:
                return std::max(0.0f, std::min(1.0f, ((v - (1.0f)) * 1.0f) / 11.0f));
            case 3:
                return std::max(0.0f, std::min(1.0f, ((v - (1.0f)) * 1.0f) / 11.0f));
            case 4:
                return std::max(1.0000000116860974e-07f, std::min(1.0f, ((v - (1.0f)) * 1.0f) / 11.0f));
            case 5:
                return std::max(0.0f, std::min(1.0f, ((v - (1.0f)) * 1.0f) / 11.0f));
            default:
                return v;
        }
    }

    static void update(Raw& r, const std::array<float, 7>& v) {
        constexpr unsigned indices[]{0, 5, 6}, fixed[]{1u, 1062692268u, 1015645970u};
        for (unsigned c = 0; c < 2; ++c) {
            auto& q = r.channels[c];
            for (unsigned i = 0; i < 3; ++i) q.w[indices[i]] = fixed[i];
            q.w[0] = (q.w[0] & ~255u) | 1u;
            if (q.w[3] != 1u) r.rawSet(c, 3, 1.f);
            r.rawSet(c, 2, 1.f);
            {
                const float value = mapped(0, v[0]);
                if (((q.w[94] >> 0) & 4294967295u) != unsigned(value)) r.rawSet(c, 4, value);
            }
            {
                const float value = mapped(1, v[1]);
                if (q.f(188) != value) r.rawSet(c, 9, value);
            }
            {
                const float value = mapped(2, v[2]);
                if (q.f(97) != value) r.rawSet(c, 8, value);
            }
            {
                const float value = mapped(3, v[3]);
                if (q.f(98) != value) r.rawSet(c, 7, value);
            }
            {
                const float value = mapped(4, v[4]);
                if (q.f(96) != value) r.rawSet(c, 6, value);
            }
            {
                const float value = mapped(5, v[5]);
                if (q.f(95) != value) r.rawSet(c, 5, value);
            }
        }
    }
};

using Twin57customModule = MappedModule<Twin57customTraits>;
}
