#pragma once
#include <juce_events/juce_events.h>

namespace tonecoil
{
class InterfaceLanguage : public juce::ChangeBroadcaster
{
public:
    InterfaceLanguage();
    void useSettingsFile(juce::File);
    void select(const juce::String& language);
    const juce::String& code() const { return current; }
    bool isEnglish() const { return current != "ru"; }
    bool saved = true;
private:
    juce::File file;
    juce::String current;
};

}
