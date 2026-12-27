#include "infrastructure/desktop/PluginProcessor.h"
#include <algorithm>
#include <cmath>
#include <utility>

namespace tonecoil
{
namespace
{
float normaliseTrim(float low, float high, float db)
{
    return (db - low) / (high - low);
}

float restoreTrim(float low, float high, float position)
{
    const float db = low + (high - low) * position;
    // A fused multiply-add can leave a small gain error even at unity.
    // Recover a panel setting only when it maps to this exact host position.
    const float tick = std::round(db * 10.f) / 10.f;
    return normaliseTrim(low, high, tick) == position ? tick : db;
}
}

float PluginProcessor::initialOutputDb() const noexcept
{
    // Keep offline measurement at unity. New standalone and DAW instances need headroom for driven rigs.
    return wrapperType == wrapperType_Undefined ? 0.f : -12.f;
}

void PluginProcessor::registerParameters()
{
    const auto add = [this](Parameter& parameter, juce::String id, juce::String name, float initial) {
        parameter.value = new juce::AudioParameterFloat(juce::ParameterID{id, 1}, name,
            juce::NormalisableRange<float>(minTrimDb, maxTrimDb, restoreTrim, normaliseTrim), initial);
        addParameter(parameter.value);
    };
    add(trims[0], "inputTrim", "Input Trim (dB)", 0.f);
    add(trims[1], "outputTrim", "Output Trim (dB)", initialOutputDb());
}

void PluginProcessor::Parameter::gesture(bool begin)
{
    if (std::exchange(editing, begin) == begin) return;
    if (begin) value->beginChangeGesture();
    else value->endChangeGesture();
}

void PluginProcessor::Parameter::change(float target)
{
    if (!std::isfinite(target) || value->get() == target) return;
    const bool single = !editing;
    if (single) gesture(true);
    value->setValueNotifyingHost(value->convertTo0to1(target));
    if (single) gesture(false);
}

void PluginProcessor::Parameter::recall(float target)
{
    static_cast<juce::AudioProcessorParameter&>(*value).setValue(value->convertTo0to1(target));
}

float PluginProcessor::trimDb(int side) const noexcept
{
    return juce::isPositiveAndBelow(side, 2) ? trims[side].value->get() : 0.f;
}

void PluginProcessor::setTempoBpm(double bpm)
{
    {
        std::lock_guard lock(control);
        if (!tempo.set(bpm)) return;
    }
    notifyHostOfStateChange();
}

void PluginProcessor::tapTempo(double milliseconds)
{
    {
        std::lock_guard lock(control);
        if (!tempo.tap(milliseconds)) return;
    }
    notifyHostOfStateChange();
}

void PluginProcessor::setTrimDb(int side, float db)
{
    if (juce::isPositiveAndBelow(side, 2) && std::isfinite(db)) trims[side].change(std::clamp(db, minTrimDb, maxTrimDb));
}

void PluginProcessor::beginTrimGesture(int side) { if (juce::isPositiveAndBelow(side, 2)) trims[side].gesture(true); }
void PluginProcessor::endTrimGesture(int side) { if (juce::isPositiveAndBelow(side, 2)) trims[side].gesture(false); }
}
