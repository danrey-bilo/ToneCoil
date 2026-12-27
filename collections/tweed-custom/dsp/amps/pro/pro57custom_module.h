#pragma once
#include "pro57custom_core.h"
#include "pro57custom_clock.h"
#include "mapped_module.h"

namespace reyfx {
struct Pro57customTraits {
    using Raw = Pro57customRaw;
    inline static constexpr unsigned count = 8, bypass = 7, rateWord = 1;
    inline static constexpr std::array<const char*, 8> names{
        {"Input_FenderCustomPro", "Bridge_FenderCustomPro", "Presence_FenderCustomPro",
         "Bass_FenderCustomPro", "Treble_FenderCustomPro", "VolInst_FenderCustomPro",
         "VolMic_FenderCustomPro", "Bypass"}};
    inline static constexpr std::array<float, 8> defaults{
        {1.0f, 0.0f, 11.0f, 7.499999523162842f, 10.5f, 2.4600000381469727f, 4.5f, 0.0f}},
        low{{0, 0, 1, 1, 1, 1, 1, 0}}, high{{1, 1, 12, 12, 12, 12, 12, 1}};
    inline static constexpr std::array<bool, 8> discrete{
        {true, true, false, false, false, false, false, true}};
    inline static constexpr const char* tag = "PF51";
    inline static constexpr auto skipped = pro57customSkipped;
    inline static constexpr auto resetAt = pro57customResetAt;

    static float rate(const Raw& r) { return r.channels[0].f(1); }

    static float mapped(unsigned i, float v) {
        switch (i) {
            case 0: {
                constexpr float values[]{0.0f, 1.0f};
                return values[unsigned(v)];
            }
            case 1: {
                constexpr float values[]{0.0f, 1.0f};
                return values[unsigned(v)];
            }
            case 2:
                return std::max(0.0f, std::min(1.0f, ((v - (1.0f)) * 1.0f) / 11.0f));
            case 3:
                return std::max(0.0f, std::min(1.0f, ((v - (1.0f)) * 1.0f) / 11.0f));
            case 4:
                return std::max(0.0f, std::min(1.0f, ((v - (1.0f)) * 1.0f) / 11.0f));
            case 5:
                return std::max(0.0f, std::min(1.0f, ((v - (1.0f)) * 1.0f) / 11.0f));
            case 6:
                return std::max(0.0f, std::min(1.0f, ((v - (1.0f)) * 1.0f) / 11.0f));
            default:
                return v;
        }
    }

    static void update(Raw& r, const std::array<float, 8>& v) {
        constexpr unsigned indices[]{0, 5, 6}, fixed[]{1u, 1065353216u, 1010291935u};
        for (unsigned c = 0; c < 2; ++c) {
            auto& q = r.channels[c];
            for (unsigned i = 0; i < 3; ++i) q.w[indices[i]] = fixed[i];
            q.w[0] = (q.w[0] & ~255u) | 1u;
            if (q.w[3] != 1u) r.rawSet(c, 3, 1.f);
            if (q.w[16] != (q.f(1) <= 48000.f ? 2u : 1u)) r.rawSet(c, 2, 1.f);
            {
                const float value = mapped(2, v[2]);
                if (q.f(226) != value) r.rawSet(c, 5, value);
            }
            {
                const float value = mapped(3, v[3]);
                if (q.f(11) != value) r.rawSet(c, 6, value);
            }
            {
                const float value = mapped(4, v[4]);
                if (q.f(12) != value) r.rawSet(c, 7, value);
            }
            {
                const float value = mapped(5, v[5]);
                if (q.f(14) != value) r.rawSet(c, 8, value);
            }
            {
                const float value = mapped(6, v[6]);
                if (q.f(13) != value) r.rawSet(c, 9, value);
            }
            {
                const unsigned mode = (unsigned(v[0]) + 2u * unsigned(v[1]));
                if (q.w[15] != mode) r.rawSet(c, 4, float(mode));
            }
        }
    }
};

using Pro57customModule = MappedModule<Pro57customTraits>;
}
