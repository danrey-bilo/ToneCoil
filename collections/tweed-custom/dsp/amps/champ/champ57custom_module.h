#pragma once
#include "champ57custom_core.h"
#include "champ57custom_clock.h"
#include "mapped_module.h"

namespace reyfx {
struct Champ57customTraits {
    using Raw = Champ57customRaw;
    inline static constexpr unsigned count = 3, bypass = 2, rateWord = 1;
    inline static constexpr std::array<const char*, 3> names{
        {"Volume_Fender57CustomChamp", "Input_Fender57CustomChamp", "Bypass"}};
    inline static constexpr std::array<float, 3> defaults{{5.0f, 0.0f, 0.0f}}, low{{1, 0, 0}},
        high{{12, 1, 1}};
    inline static constexpr std::array<bool, 3> discrete{{false, true, true}};
    inline static constexpr const char* tag = "CF51";
    inline static constexpr auto skipped = champ57customSkipped;
    inline static constexpr auto resetAt = champ57customResetAt;

    static float rate(const Raw& r) { return r.channels[0].f(1); }

    static float mapped(unsigned i, float v) {
        switch (i) {
            case 0:
                return std::max(0.0f, std::min(1.0f, ((v - (1.0f)) * 1.0f) / 11.0f));
            case 1: {
                constexpr float values[]{0.0f, 1.0f};
                return values[unsigned(v)];
            }
            default:
                return v;
        }
    }

    static void update(Raw& r, const std::array<float, 3>& v) {
        constexpr unsigned indices[]{0, 5, 6}, fixed[]{1u, 1050798235u, 1025708175u};
        for (unsigned c = 0; c < 2; ++c) {
            auto& q = r.channels[c];
            for (unsigned i = 0; i < 3; ++i) q.w[indices[i]] = fixed[i];
            q.w[0] = (q.w[0] & ~255u) | 1u;
            if (q.w[3] != 1u) r.rawSet(c, 3, 1.f);
            r.rawSet(c, 2, 1.f);
            {
                const float value = mapped(0, v[0]);
                if (q.f(68) != value) r.rawSet(c, 5, value);
            }
            {
                const float value = mapped(1, v[1]);
                if (((q.w[11] >> 0) & 4294967295u) != unsigned(value)) r.rawSet(c, 4, value);
            }
        }
    }
};

using Champ57customModule = MappedModule<Champ57customTraits>;
}
