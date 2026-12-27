#pragma once
#include "core/audio/LocalLevels.h"
#include "usecases/audio/SlotDescriptors.h"
#include <juce_graphics/juce_graphics.h>
#include <array>

namespace tonecoil
{
struct ModuleMetadata
{
    juce::String family, collection, descriptionEn, descriptionRu;
    // Keep the original encoded thumbnails. The browser decodes them on demand.
    std::shared_ptr<const juce::MemoryBlock> icon, photo;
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

    juce::String description(const juce::String& locale) const
    {
        const bool english = locale != "ru";
        const auto& preferred = english ? descriptionEn : descriptionRu;
        return preferred.isNotEmpty() ? preferred : english ? descriptionRu : descriptionEn;
    }
};

struct ImpulsePreview
{
    int channels = 0;
    double seconds = 0.;
    std::array<unsigned char, 48> peaks{};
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
    std::uint64_t importedAt = 0;
    juce::String namFormat;
    localAudio::LocalLevels levels;
    std::shared_ptr<const ImpulsePreview> impulse;
};
}
