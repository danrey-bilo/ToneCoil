#pragma once
#include <juce_audio_devices/juce_audio_devices.h>

namespace tonecoil
{
bool hasActiveOutput(juce::AudioDeviceManager&);
juce::var deviceSettings(juce::AudioDeviceManager&);
juce::String editDevice(juce::AudioDeviceManager&, const juce::String& key, const juce::var& value);
}
