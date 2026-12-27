#include "InterfaceLanguage.h"
#include "adapters/localization/Translation.h"
#include "infrastructure/packages/PackageLibrary.h"

namespace tonecoil
{
InterfaceLanguage::InterfaceLanguage()
{
    useSettingsFile(PackageLibrary::defaultRoot().getSiblingFile("interface-language.txt"));
}

void InterfaceLanguage::useSettingsFile(juce::File preference)
{
    file = std::move(preference);
    const auto stored = file.loadFileAsString().trim();
   #if defined(TONECOIL_STUDIO_PREVIEW)
    current = i18n::knownLanguage(stored) ? stored : juce::String("ru");
   #else
    current = i18n::knownLanguage(stored) ? stored : i18n::defaultLanguage();
   #endif
}

void InterfaceLanguage::select(const juce::String& language)
{
    if (!i18n::knownLanguage(language)) return;
    current = language;
    saved = file.getParentDirectory().createDirectory().wasOk() && file.replaceWithText(current);
    sendSynchronousChangeMessage();
}

}
