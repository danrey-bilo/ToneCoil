#pragma once
#include <juce_core/juce_core.h>

namespace tonecoil
{
// Preview builds must never read or replace a player's stable session or imported files.
inline juce::String applicationProfile()
{
   #if defined(TONECOIL_2027_PREVIEW)
    if (juce::SystemStats::getEnvironmentVariable("TONECOIL_STUDIO_QA", {}) == "1")
        return "ToneCoil 2027 QA";
    return "ToneCoil 2027 Preview";
   #elif defined(TONECOIL_STUDIO_MIC_LEVELS)
    if (juce::SystemStats::getEnvironmentVariable("TONECOIL_STUDIO_QA", {}) == "1")
        return "ToneCoil Mic Balance QA";
    return "ToneCoil Studio Optimized Test";
   #elif defined(TONECOIL_STUDIO_PREVIEW)
    if (juce::SystemStats::getEnvironmentVariable("TONECOIL_STUDIO_QA", {}) == "1")
        return "ToneCoil Studio QA";
    return "ToneCoil Studio Test";
   #else
    return "ToneCoil Offline";
   #endif
}
}
