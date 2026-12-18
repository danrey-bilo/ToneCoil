#pragma once
#include <juce_core/juce_core.h>

namespace tonecoil::presetFormat
{
inline constexpr char changedWhileOpening[] = "preset.changedWhileOpening";
inline constexpr char sourceChanged[] = "preset.sourceChanged";
inline constexpr int maxSlots = 256;
inline constexpr int maxBytes = 16 * 1024 * 1024;
inline constexpr auto wildcard = "*.tonecoilpreset;*.tcpr";
inline constexpr auto extensions = ".tonecoilpreset;.tcpr";
inline bool safeLabel(const juce::String& name, int maximum = 100)
{
    if (name.isEmpty() || name.length() > maximum || name != name.trim() || name.endsWithChar('.')
        || name.containsAnyOf("<>:\"/\\|?*")) return false;
    for (auto cursor = name.getCharPointer(); !cursor.isEmpty();) {
        const auto c = cursor.getAndAdvance();
        if (c < 32 || (c >= 127 && c <= 159)) return false;
    }
    const auto base = name.upToFirstOccurrenceOf(".", false, false).toUpperCase();
    if (base == "CON" || base == "PRN" || base == "AUX" || base == "NUL") return false;
    return !(base.length() == 4 && (base.startsWith("COM") || base.startsWith("LPT"))
             && base[3] >= '1' && base[3] <= '9');
}
}
