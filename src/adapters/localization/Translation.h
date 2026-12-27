#pragma once

#include <juce_core/juce_core.h>
#include <span>

namespace tonecoil::i18n
{
bool knownLanguage(const juce::String& locale);
juce::String defaultLanguage();
juce::String deviceLabel(const juce::String& original, const juce::String& locale);
juce::String deviceDescription(const juce::String& id, const juce::String& locale, const juce::String& fallback);
void addSectionLanguages(juce::var& panel);
juce::String translate(const juce::String& id, const juce::String& locale);
juce::String localizeDiagnostic(juce::String message, const juce::String& locale);
struct Diagnostic
{
    juce::String message;
    juce::String context;
    juce::NamedValueSet values;
    juce::String detailId;
};
juce::String localizeDiagnostic(const Diagnostic&, const juce::String& locale);
juce::String localizeDiagnostics(std::span<const Diagnostic>, const juce::String& locale);
juce::var diagnosticForWeb(const juce::String& message, const juce::String& locale);
juce::var diagnosticForWeb(const Diagnostic&, const juce::String& locale);
}
