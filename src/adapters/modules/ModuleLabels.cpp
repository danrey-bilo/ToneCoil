#include "ModuleLabels.h"
#include "core/audio/LocalAudioId.h"
#include "core/audio/ChannelConverter.h"

namespace tonecoil::moduleLabels
{
using juce::String;

String name(const String& id, const InstalledEffect* module)
{
    if (module && module->name.isNotEmpty()) return module->name;
    if (id == converter::splitId) return "Mono to Stereo";
    if (id == converter::sumId) return "Stereo to Mono";
    const auto idText = id.toRawUTF8();
    if (localAudio::isId(idText)) {
        const auto prefix = localAudio::hasNamPrefix(idText) ? "Local NAM " : "Local IR ";
        return prefix + String::charToString(0xb7) + " " + id.getLastCharacters(8);
    }
    return id;
}

String family(const String& id, const InstalledEffect* installed)
{
    if (installed && installed->metadata.family.isNotEmpty()) return installed->metadata.family;
    if (id == converter::splitId) return "Split";
    if (id == converter::sumId) return "Mix";
    const bool local = localAudio::isId(id.toRawUTF8());
    const auto type = installed ? installed->type : InstalledEffect::Type::program;
    if (type == InstalledEffect::Type::neural || (local && localAudio::hasNamPrefix(id.toRawUTF8()))) return "Neural";
    if (type == InstalledEffect::Type::impulse || local) return "Impulse";
    return "Module";
}
}
