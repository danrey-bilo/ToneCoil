#include "adapters/localization/Translation.h"
#include "infrastructure/desktop/InterfaceLanguage.h"
#include <stdexcept>

void checkInterfaceLanguages()
{
    using namespace tonecoil;
    struct Example { const char* locale; const char* chain; const char* rate; };
    const Example examples[] {
        {"en", "Signal chain", "Rate"},
        {"ru", "Схема подключения", "Скорость"},
        {"uk", "Схема підключення", "Швидкість"},
        {"de", "Signalkette", "Geschwindigkeit"},
        {"fr", "Chaîne du signal", "Vitesse"}
    };
    const juce::TemporaryFile preference;
    InterfaceLanguage language;
    language.useSettingsFile(preference.getFile());
    for (const auto& test : examples) {
        const juce::String code(test.locale);
        if (!i18n::knownLanguage(code)
            || i18n::translate("nav.signalChain", code) != juce::String::fromUTF8(test.chain)
            || i18n::deviceLabel("Rate", code) != juce::String::fromUTF8(test.rate))
            throw std::runtime_error("Incorrect embedded UI language " + code.toStdString());
        language.select(code);
        language.select("unknown");
        if (!language.saved || language.code() != code)
            throw std::runtime_error("Unexpected language selection");
        InterfaceLanguage reopened;
        reopened.useSettingsFile(preference.getFile());
        if (reopened.code() != code) throw std::runtime_error("Language preference lost after reopening");
        const auto text = i18n::translate("native.wiring.feedbackLoop", code);
        if (text.isEmpty() || text.startsWith("native.")
            || i18n::localizeDiagnostic(juce::String("This cable would create a feedback loop."), code) != text)
            throw std::runtime_error("Untranslated routing diagnostic");
        if (i18n::deviceLabel("User IR 04", code) != "User IR 04")
            throw std::runtime_error("User asset name changed");
    }
    if (i18n::deviceLabel("Band1600", "en") != "1600 Hz" || i18n::deviceLabel("EqHi", "en") != "High EQ")
        throw std::runtime_error("Internal parameter key leaked into the panel");
}
