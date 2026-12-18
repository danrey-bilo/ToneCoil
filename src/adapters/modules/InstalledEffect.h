#pragma once
#include "usecases/audio/SlotDescriptors.h"
#include <juce_graphics/juce_graphics.h>

namespace tonecoil
{
struct ModuleMetadata
{
    juce::String family, collection, descriptionEn, descriptionRu;
    juce::Image icon;
    juce::Image photo;
    juce::var panel;
    std::shared_ptr<const juce::MemoryBlock> equipment, equipmentSprites, cabinetArt, cabinetSprites;

    ChoiceValues newSlotChoices() const
    {
        ChoiceValues values;
        const auto defaults = panel["newSlotChoices"];
        if (const auto* choices = defaults.getDynamicObject())
            for (const auto& choice : choices->getProperties())
                values.emplace(choice.name.toString().toStdString(), static_cast<uint32_t>(static_cast<int>(choice.value)));
        return values;
    }

    juce::String description(bool english) const
    {
        const auto& preferred = english ? descriptionEn : descriptionRu;
        return preferred.isNotEmpty() ? preferred : english ? descriptionRu : descriptionEn;
    }
};

struct InstalledEffect
{
    enum class Type { impulse, neural, program };
    juce::String id;
    juce::String name;
    juce::String version;
    Type type = Type::program;
    ModuleMetadata metadata;
    juce::String revision;
};
}
