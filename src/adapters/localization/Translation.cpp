#include "Translation.h"
#include <ToneCoilTranslations.h>
#include "usecases/presets/PresetFormat.h"
#include <map>
#include <vector>

namespace tonecoil::i18n
{
namespace
{
using namespace juce;

String messageText(const var& values, const String& locale)
{
    if (locale.isNotEmpty())
    {
        const auto text = values[Identifier(locale)].toString();
        if (text.isNotEmpty()) return text;
    }
    return values["en"].toString();
}

String renderMessage(const var& values, const String& id, const String& locale)
{
    const auto text = messageText(values, locale);
    return id == "native.wiring.slotLimit" ? text.replace("{limit}", String(presetFormat::maxSlots)) : text;
}

struct Replacement
{
    String source, destination;
    int length;
};

var resourceJson(const char* name)
{
    int bytes = 0;
    const auto* json = ToneCoilTranslations::getNamedResource(name,bytes);
    return json && bytes > 0 ? JSON::parse(String::fromUTF8(json,bytes)) : var{};
}

struct Catalog
{
    const var data = resourceJson("catalog_json");
    const String defaultCode = data["defaultLanguage"].toString();
    const var& messages = data["messages"];
    std::map<String, std::vector<Replacement>> diagnostics;
    std::map<String, String> originalIds;
    std::map<String, var> labels, descriptions;

    Catalog()
    {
        // Use the stable device id for descriptions. Display strings never become
        // parameter keys, capture identifiers or saved values.
        const auto devices = resourceJson("devices_json");
        const auto indexRows = [](const var& table, auto& index) {
            if (const auto* rows = table.getDynamicObject())
                for (const auto& row : rows->getProperties()) index.emplace(row.name.toString(), row.value);
        };
        indexRows(devices["labels"], labels);
        indexRows(devices["descriptions"], descriptions);

        const auto aliases = resourceJson("legacy_diagnostics_json");
        const auto* languages = data["languages"].getDynamicObject();
        const auto* rows = aliases.getDynamicObject();
        if (!languages || !rows) return;

        for (const auto& row : rows->getProperties())
            if (const auto* originals = row.value.getArray())
                for (const auto& original : *originals) originalIds.try_emplace(original.toString(), row.name.toString());
        for (const auto& language : languages->getProperties())
        {
            const auto code = language.name.toString();
            auto& replacements = diagnostics[code];
            for (const auto& row : rows->getProperties())
            {
                const auto destination = renderMessage(messages[row.name], row.name.toString(), code);
                const auto* originals = row.value.getArray();
                if (destination.isEmpty() || !originals) continue;
                for (const auto& original : *originals)
                {
                    const auto source = original.toString();
                    if (source.isNotEmpty()) replacements.push_back({source, destination, source.length()});
                }
            }
        }
    }
};

const Catalog& catalog()
{
    static const Catalog dictionary;
    return dictionary;
}

String diagnosticId(const String& message)
{
    const auto& dictionary = catalog();
    if (message.isNotEmpty() && message.containsOnly("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-_")
        && dictionary.messages.hasProperty(Identifier(message))) return message;
    const auto match = dictionary.originalIds.find(message);
    return match == dictionary.originalIds.end() ? String{} : match->second;
}
}

bool knownLanguage(const juce::String& locale) { return catalog().diagnostics.contains(locale); }

juce::String defaultLanguage() { return catalog().defaultCode; }

juce::String deviceLabel(const juce::String& original, const juce::String& locale)
{
    // Some original labels are internal identifiers, e.g. Band3200 or EqHi.
    if (locale.isEmpty()) return original;
    const auto& labels = catalog().labels;
    const auto found = labels.find(original);
    if (found == labels.end()) return original;
    const auto text = found->second[juce::Identifier(locale)].toString();
    return text.isNotEmpty() ? text : original;
}

juce::String deviceDescription(const juce::String& id, const juce::String& locale, const juce::String& fallback)
{
    const auto& rows = catalog().descriptions;
    const auto found = rows.find(id);
    if (found == rows.end() || locale.isEmpty()) return fallback;
    const auto text = found->second[juce::Identifier(locale)].toString();
    return text.isNotEmpty() ? text : fallback;
}

void addSectionLanguages(juce::var& panel)
{
    const auto* sections = panel["sections"].getArray();
    if (!sections) return;
    const auto& labels = catalog().labels;
    for (const auto& section : *sections) {
        const auto& title = section["title"];
        auto* target = title.getDynamicObject();
        if (!target) continue;
        const auto row = labels.find(title["en"].toString());
        if (row == labels.end()) continue;
        if (const auto* values = row->second.getDynamicObject())
            for (const auto& label : values->getProperties())
                if (!target->hasProperty(label.name)) target->setProperty(label.name, label.value);
    }
}

juce::String translate(const juce::String& id, const juce::String& locale)
{
    if (id.isEmpty()) return {};
    const auto text = renderMessage(catalog().messages[juce::Identifier(id)], id, locale);
    return text.isNotEmpty() ? text : id;
}

juce::String localizeDiagnostic(juce::String message, const juce::String& locale)
{
    if (message.isEmpty()) return message;
    if (const auto id = diagnosticId(message); id.isNotEmpty()) return tonecoil::i18n::translate(id, locale);
    const auto& replacements = catalog().diagnostics;
    const auto found = replacements.find(locale);
    if (found == replacements.end()) return message;

    // Match original text once, favoring a longer phrase at the same position.
    juce::String output;
    int position = 0;
    for (;;)
    {
        const Replacement* next = nullptr;
        int start = message.length();
        for (const auto& rule : found->second)
        {
            const int candidate = message.indexOf(position, rule.source);
            if (candidate < 0 || candidate > start) continue;
            if (candidate == start && next && rule.length <= next->length) continue;
            next = &rule;
            start = candidate;
        }
        if (!next) return position == 0 ? message : output + message.substring(position);

        output += message.substring(position, start);
        output += next->destination;
        position = start + next->length;
    }
}

juce::String localizeDiagnostic(const Diagnostic& diagnostic, const juce::String& locale)
{
    auto text = localizeDiagnostic(diagnostic.message, locale);
    for (const auto& value : diagnostic.values)
        text = text.replace("{" + value.name.toString() + "}", value.value.toString());
    if (diagnostic.detailId.isNotEmpty()) text = text.replace("{reason}", tonecoil::i18n::translate(diagnostic.detailId, locale));
    return diagnostic.context.isEmpty() ? text : diagnostic.context + " · " + text;
}

juce::String localizeDiagnostics(std::span<const Diagnostic> diagnostics, const juce::String& locale)
{
    juce::StringArray messages;
    for (const auto& diagnostic : diagnostics) messages.add(localizeDiagnostic(diagnostic, locale));
    return messages.joinIntoString(" · ");
}

juce::var diagnosticForWeb(const juce::String& message, const juce::String& locale)
{
    return diagnosticForWeb(Diagnostic{message}, locale);
}

juce::var diagnosticForWeb(const Diagnostic& diagnostic, const juce::String& locale)
{
    using namespace juce;
    if (diagnostic.message.isEmpty()) return {};
    DynamicObject::Ptr result = new DynamicObject();
    const auto id = diagnosticId(diagnostic.message);
    if (id.isEmpty()) {
        result->setProperty("text", localizeDiagnostic(diagnostic.message, locale));
    } else {
        result->setProperty("id", id);
        if (diagnostic.detailId.isNotEmpty()) result->setProperty("detail", diagnosticForWeb(diagnostic.detailId, locale));
        auto values = diagnostic.values;
        if (id == "native.wiring.slotLimit") values.set("limit", presetFormat::maxSlots);
        if (values.size() != 0) {
            DynamicObject::Ptr arguments = new DynamicObject();
            for (const auto& value : values) arguments->setProperty(value.name, value.value);
            result->setProperty("values", arguments.get());
        }
    }
    if (diagnostic.context.isNotEmpty()) result->setProperty("context", diagnostic.context);
    return result.get();
}
}
