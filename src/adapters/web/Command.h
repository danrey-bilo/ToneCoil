#pragma once

#include "usecases/session/Patch.h"
#include <optional>

namespace tonecoil::web
{
enum class Command
{
    #define TONECOIL_WEB_COMMAND(name, wireName) name,
    #define TONECOIL_WEB_SLOT_COMMAND TONECOIL_WEB_COMMAND
    #include "CommandNames.def"
    #undef TONECOIL_WEB_SLOT_COMMAND
    #undef TONECOIL_WEB_COMMAND
};

enum class SlotCommand
{
    #define TONECOIL_WEB_COMMAND(name, wireName)
    #define TONECOIL_WEB_SLOT_COMMAND(name, wireName) name = static_cast<int>(Command::name),
    #include "CommandNames.def"
    #undef TONECOIL_WEB_SLOT_COMMAND
    #undef TONECOIL_WEB_COMMAND
};

struct AudioFileFilter
{
    const char* title = "host.chooseAudio";
    const char* wildcard = "*.nam;*.wav";
};

struct CommandMessage
{
    Command action;
    std::optional<patch::Edit> wiring;
    const char* projectUrl = nullptr;
    AudioFileFilter audio;
};

// Validates the browser message before the editor applies it to the session.
std::optional<CommandMessage> parseCommand(const juce::var&);
const char* commandName(Command);
bool isPresetNavigation(Command);
std::optional<Command> readCommandName(const juce::var&);
std::uint64_t slotId(const juce::var& value);
}
