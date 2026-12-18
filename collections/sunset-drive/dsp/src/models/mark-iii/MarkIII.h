#pragma once

#include "american_mk3_lead_module.h"

namespace reyfx {
// Choices are supplied before prepare. Use the existing two-channel circuit and
// its normal coefficient setup, keeping the original Lead calibration.
struct MarkIIITraits : AmericanMk3LeadTraits {
    struct Raw : AmericanMk3LeadRaw {
        bool lead = true;
        bool volumeBright = false;
        bool simulClass = true;
        float leadMaster = 4.0f;

        void applyLeadMaster() {
            if (!lead) return;
            // Dial 4 is the exact factory setting of stage 13 in older presets.
            const float taper = leadMaster <= 4.0f ? (leadMaster - 1.0f) / 6.0f
                                                   : 0.5f + (leadMaster - 4.0f) / 12.0f;
            for (auto& channel : channels)
                channel.set(13, taper);
        }
    };

    static void initializeFactory(Raw& raw) {
        // The Clean and Lead banks differ at byte 53. Byte 52 holds Deep.
        // Select the path before the tone stack is calculated.
        constexpr uint32_t leadMask = 1u << 8;
        if (!raw.lead)
            for (auto& channel : raw.channels)
                channel.w[13] &= ~leadMask;

        AmericanMk3LeadTraits::initializeFactory(raw);
        raw.applyLeadMaster();
        // Raw switch 14 is Lead Bright (the legacy Bright preset key).
        // Switch 3 belongs to the input volume stage.
        if (raw.volumeBright)
            for (auto& channel : raw.channels)
                channel.set(3, 1.0f);

        if (!raw.simulClass)
            for (auto& channel : raw.channels)
                selectClassA(channel);
    }

private:
    static void selectClassA(AmericanMk3LeadMono& channel) {
        // The separate Mark III model uses -1/-1 dB in Simul-Class and
        // 0/-5 dB in Class A around the nonlinear power stage. Apply only
        // that difference to the existing calibration (raw setters 27, 32).
        constexpr unsigned drive = 1680 / sizeof(float);
        constexpr unsigned output = 1860 / sizeof(float);
        using american_mk3_lead_native::nativeDecibels;
        channel.put(drive, channel.f(drive) * nativeDecibels(1.0f));
        channel.put(output, channel.f(output) * nativeDecibels(-4.0f));
    }
};

class MarkIII : public MappedModule<MarkIIITraits> {
public:
    void set(unsigned index, float value) {
        // Leave the original 0..18 mapping and internal bypass (19) intact.
        constexpr unsigned lead = MarkIIITraits::count;
        constexpr unsigned volumeBright = lead + 1;
        constexpr unsigned powerClass = volumeBright + 1;
        constexpr unsigned leadMaster = powerClass + 1;
        switch (index) {
            case lead: raw.lead = value != 0; break;
            case volumeBright: raw.volumeBright = value != 0; break;
            case powerClass: raw.simulClass = value != 0; break;
            case leadMaster:
                raw.leadMaster = value;
                if (prepared) raw.applyLeadMaster();
                break;
            default: MappedModule::set(index, value); break;
        }
    }
};
}
