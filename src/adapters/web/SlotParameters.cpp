#include "SlotParameters.h"
#include "BridgeValues.h"
#include "adapters/localization/Translation.h"
#include "core/audio/ChannelConverter.h"

namespace tonecoil::web
{
using namespace juce;

var slotParameters(const ChainSlot& slot, const SlotOptions& options, const var& panel, bool english)
{
    Array<var> fields;
    const auto textOf = [&](const var& label, const std::string& fallback) {
        const auto preferred = label[english ? "en" : "ru"].toString();
        if (preferred.isNotEmpty()) return preferred;
        const auto alternate = label[english ? "ru" : "en"].toString();
        return alternate.isNotEmpty() ? alternate : String::fromUTF8(fallback.c_str());
    };
    const auto equipment = panel["equipment"];
    const auto micKeys = (equipment["kind"].toString() == "combo" ? equipment["cabinet"] : equipment)["micKeys"];
    const auto controlName = [&](const auto& spec, const Identifier& key) {
        const bool right = spec.id == converter::rightGain;
        if (converter::isBuiltIn(slot.id.toRawUTF8()) && (right || spec.id == converter::leftGain)) {
            const auto label = slot.id == converter::splitId ? (right ? "routing.rightOutput" : "routing.leftOutput")
                                                            : (right ? "routing.rightInput" : "routing.leftInput");
            return i18n::translate(label, english ? "en" : "ru");
        }
        return textOf(panel["labels"][key], spec.name);
    };
    for (const auto& spec : options.controls) {
        const auto key = Identifier(String::fromUTF8(spec.id.c_str()));
        const auto it = slot.controls.find(spec.id);
        auto field = object({{"key", key.toString()}, {"name", controlName(spec, key)},
            {"kind", "control"}, {"unit", String::fromUTF8(spec.unit.c_str())}, {"min", spec.minimum}, {"max", spec.maximum},
            {"step", spec.step}, {"value", it != slot.controls.end() ? it->second : spec.value}});
        const auto& labels = panel["choiceLabels"][key];
        if (const auto* items = labels.getArray(); items && spec.minimum == 0 && spec.step == 1
            && spec.maximum == items->size() - 1) {
            Array<var> values;
            for (const auto& label : *items)
                values.add(textOf(label, std::to_string(values.size())));
            field.getDynamicObject()->setProperty("items", std::move(values));
        }
        fields.add(std::move(field));
    }
    for (const auto& spec : options.choices) {
        if (!spec.items) continue;
        const auto key = Identifier(String::fromUTF8(spec.id.c_str()));
        const auto* labels = panel["choiceLabels"][key].getArray();
        const bool translated = labels && labels->size() == static_cast<int>(spec.items->size());
        Array<var> items, captureItems;
        const bool preserveCaptures = translated && micKeys.getArray() && micKeys.getArray()->contains(key.toString());
        for (const auto& item : *spec.items) {
            items.add(translated ? textOf((*labels)[items.size()], item) : String::fromUTF8(item.c_str()));
            if (preserveCaptures) captureItems.add(String::fromUTF8(item.c_str()));
        }
        const auto it = slot.values.find(spec.id);
        auto field = object({{"key", key.toString()}, {"name", textOf(panel["labels"][key], spec.name)},
            {"kind", "choice"}, {"items", std::move(items)}, {"value", static_cast<int>(it != slot.values.end() ? it->second : spec.defaultIndex)}});
        if (preserveCaptures) field.getDynamicObject()->setProperty("captureItems", std::move(captureItems));
        fields.add(std::move(field));
    }
    return fields;
}
}
