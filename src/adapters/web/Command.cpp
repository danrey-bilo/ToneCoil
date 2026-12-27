#include "Command.h"
#include "core/audio/ParameterLimits.h"
#include "core/audio/EngineTempo.h"
#include "core/audio/ChannelConverter.h"
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <limits>
#include <string_view>

namespace tonecoil::web
{
using juce::String;
using juce::var;
namespace
{
constexpr std::array commandNames{
    #define TONECOIL_WEB_COMMAND(name, wireName) wireName,
    #define TONECOIL_WEB_SLOT_COMMAND TONECOIL_WEB_COMMAND
    #include "CommandNames.def"
    #undef TONECOIL_WEB_SLOT_COMMAND
    #undef TONECOIL_WEB_COMMAND
};
constexpr int maxPort = patch::maxPorts - 1;
constexpr int maxInt = std::numeric_limits<int>::max();

std::optional<std::uint64_t> decimalId(const var& value)
{
    if (!value.isString()) return {};
    const auto text = value.toString();
    const std::string_view bytes(text.toRawUTF8(), text.getNumBytesAsUTF8());
    if (bytes.size() > 20 || (bytes.size() > 1 && bytes.front() == '0')) return {};
    std::uint64_t id;
    const auto end = bytes.data() + bytes.size();
    const auto result = std::from_chars(bytes.data(), end, id);
    if (result.ec != std::errc{} || result.ptr != end) return {};
    return id;
}

bool numeric(const var& value)
{
    return (value.isInt() || value.isInt64() || value.isDouble()) && std::isfinite(static_cast<double>(value));
}

bool integer(const var& value, int minimum, int maximum)
{
    if (!numeric(value)) return false;
    const auto number = static_cast<double>(value);
    return number >= minimum && number <= maximum && std::trunc(number) == number;
}

bool text(const var& value)
{
    return value.isString() && value.toString().isNotEmpty();
}

bool key(const var& value)
{
    return value.isString() && limits::validKey(value.toString().toRawUTF8());
}

bool validDevice(const var& message)
{
    const auto name = message["key"];
    if (!name.isString()) return false;
    const auto setting = name.toString();
    const auto value = message["value"];
    if (setting == "test" || setting == "panel") return value.isVoid();
    if (setting == "type" || setting == "input" || setting == "output") return value.isString();
    if (setting == "rate") return numeric(value) && static_cast<double>(value) > 0;
    if (setting == "buffer") return integer(value, 1, maxInt);
    if (setting == "inPorts" || setting == "outPorts") return integer(value, 0, maxInt);
    return false;
}

bool navigationValue(Command action, const var& value)
{
    if (action == Command::load) return text(value);
    if (action == Command::step) return value.isString() && (value.toString() == "-1" || value.toString() == "1");
    return true;
}

bool validSaveContinuation(const var& message)
{
    if (message.isVoid()) return true;
    if (!message.isObject()) return false;
    const auto next = readCommandName(message["action"]);
    return next && isPresetNavigation(*next) && navigationValue(*next, message["value"]);
}

bool validPayload(Command action, const var& message)
{
    const auto value = message["value"];
    const auto instance = [&] { return slotId(message["instance"]) > 0; };
    const auto parameter = [&] { return instance() && key(message["key"]); };
    const auto versioned = [&] { return message.hasProperty("generation") && message.hasProperty("presetEdits"); };
    const auto pair = [&] {
        return parameter() && key(message["secondKey"]) && message["key"] != message["secondKey"];
    };
    switch (action) {
        case Command::ready:
        case Command::boardPainted:
        case Command::retryCatalog:
        case Command::refresh:
        case Command::audioFolder:
            return true;
        case Command::newPreset:
        case Command::openFile:
        case Command::load:
        case Command::step:
            return message.hasProperty("generation") && message.hasProperty("presetEdits") && navigationValue(action, value);
        case Command::undo:
        case Command::redo:
        case Command::reloadPreset:
        case Command::exportPreset:
        case Command::retryGraph:
            return versioned();
        case Command::useInstalled:
            return versioned() && instance() && text(message["revision"]);
        case Command::compare:
            return versioned() && value.isString() && (value == "A" || value == "B" || value == "keep");
        case Command::trimGesture:
            return integer(message["side"], 0, 1) && value.isBool();
        case Command::page: {
            if (!value.isString()) return false;
            const auto page = value.toString();
            return page == "chain" || page == "presets" || page == "tuner" || page == "settings";
        }
        case Command::picker:
        case Command::mute:
        case Command::silentTuning:
            return value.isBool();
        case Command::language:
            return text(value);
        case Command::device:
            return validDevice(message);
        case Command::clearClip:
            return integer(message["side"], 0, 1);
        case Command::trim:
            return integer(message["side"], 0, 1) && numeric(value);
        case Command::tempo:
            return numeric(value) && EngineTempo::valid(static_cast<double>(value));
        case Command::tapTempo:
            return value.isVoid();
        case Command::deletePreset:
            return message.hasProperty("generation") && message.hasProperty("presetEdits")
                && text(value) && text(message["stamp"]);
        case Command::save:
            return message.hasProperty("generation") && value.isString() && message["copy"].isBool()
                && validSaveContinuation(message["after"]);
        case Command::add:
            return message.hasProperty("generation") && text(value) && decimalId(message["before"])
                && integer(message["lane"], 0, 2)
                && (static_cast<int>(message["lane"]) == 0 || !converter::isBuiltIn(value.toString().toRawUTF8()));
        case Command::inspect:
        case Command::remove:
        case Command::split:
            return instance();
        case Command::replace:
            return instance() && message.hasProperty("generation") && text(value);
        case Command::move:
            return instance() && decimalId(message["before"]).has_value()
                && (!message.hasProperty("lane") || integer(message["lane"], 0, 2));
        case Command::lane:
            return instance() && integer(value, 0, 2);
        case Command::feed:
            return instance() && integer(value, 0, 4);
        case Command::resetModule:
            return instance() && message.hasProperty("generation");
        case Command::bypass:
            return instance() && value.isBool();
        case Command::choice:
            return parameter() && message.hasProperty("value") && (value.isVoid() || integer(value, 0, maxInt));
        case Command::control:
            return parameter() && message.hasProperty("value") && (value.isVoid() || numeric(value));
        case Command::controlPair:
        case Command::previewControlPair:
            return pair() && message.hasProperty("generation") && value.isArray() && value.size() == 2
                && numeric(value[0]) && numeric(value[1]);
        case Command::endControlPreview:
            return pair();
        case Command::audio:
        case Command::openProject:
        case Command::wiring:
            return false; // Decoded directly by parseCommand.
    }
    return false;
}

std::optional<patch::Edit> readWiring(const var& message)
{
    const auto kind = message["kind"];
    const auto to = message["to"];
    if (!kind.isString() || !to.isString() || !message.hasProperty("generation")) return {};
    using patch::Action;
    patch::Edit edit;
    const auto action = kind.toString();
    if (action == "connect") edit.action = Action::connect;
    else if (action == "disconnect") edit.action = Action::disconnect;
    else if (action == "insert") edit.action = Action::insert;
    else if (action == "resize") edit.action = Action::resize;
    else if (action == "move") edit.action = Action::move;
    else if (action == "remove") edit.action = Action::remove;
    else return {};

    edit.to = slotId(to);
    if (!edit.to && to.toString() != "out") return {};
    if (edit.action != Action::resize && edit.action != Action::remove) {
        const auto inlet = message["inlet"], previousPort = message["previousPort"], previous = message["previous"];
        if (!integer(inlet, 0, maxPort) || !integer(previousPort, 0, maxPort) || !previous.isString()) return {};
        edit.inlet = static_cast<int>(inlet);
        const auto token = previous.toString();
        const auto source = token == "in" ? std::optional<std::uint64_t>{0} : decimalId(previous);
        if (!source && token != "open") return {};
        edit.expected = patch::ExpectedCable{source, static_cast<int>(previousPort)};
    }
    switch (edit.action) {
        case Action::connect: {
            const auto from = message["from"], outlet = message["outlet"];
            edit.from = slotId(from);
            if ((!edit.from && (!from.isString() || from.toString() != "in")) || !integer(outlet, 0, maxPort)) return {};
            edit.outlet = static_cast<int>(outlet);
            break;
        }
        case Action::insert:
            if (!text(message["value"])) return {};
            edit.module = message["value"].toString();
            break;
        case Action::split:
            return {}; // Old fan-outs remain readable, but new sessions use channel converters.
        case Action::resize:
            if (!integer(message["width"], 2, patch::maxPorts)) return {};
            edit.width = static_cast<int>(message["width"]);
            break;
        case Action::move:
        case Action::remove:
            edit.moving = slotId(message["instance"]);
            if (!edit.moving || (edit.action == Action::remove && edit.to != 0)) return {};
            break;
        case Action::disconnect:
            break;
    }
    return edit;
}
}

std::optional<Command> readCommandName(const var& value)
{
    if (!value.isString()) return {};
    const auto name = value.toString();
    const auto found = std::ranges::find_if(commandNames, [&](const char* candidate) { return name == candidate; });
    if (found == commandNames.end()) return {};
    return static_cast<Command>(found - commandNames.begin());
}

const char* commandName(Command action)
{
    return commandNames[static_cast<size_t>(action)];
}

bool isPresetNavigation(Command action)
{
    return action == Command::newPreset || action == Command::load || action == Command::step || action == Command::openFile;
}

std::uint64_t slotId(const var& value)
{
    return decimalId(value).value_or(0);
}

std::optional<CommandMessage> parseCommand(const var& message)
{
    if (!message.isObject()) return {};
    const auto action = readCommandName(message["action"]);
    if (!action || (message.hasProperty("generation") && !decimalId(message["generation"]))
        || (message.hasProperty("presetEdits") && !decimalId(message["presetEdits"]))) return {};
    if (*action == Command::audio) {
        if (!message.hasProperty("format")) return CommandMessage{*action, {}};
        const auto format = message["format"];
        if (!format.isString()) return {};
        if (format == "nam") return CommandMessage{*action, {}, nullptr, {"host.chooseNam", "*.nam"}};
        if (format == "wav") return CommandMessage{*action, {}, nullptr, {"host.chooseIr", "*.wav"}};
        return {};
    }
    if (*action == Command::openProject) {
        // Only native constants can reach the system browser.
        const auto value = message["value"];
        if (!value.isString()) return {};
        if (value == "repository") return CommandMessage{*action, {}, "https://github.com/danrey-bilo/ToneCoil"};
        if (value == "release") return CommandMessage{*action, {}, "https://github.com/danrey-bilo/ToneCoil/releases/latest"};
        return {};
    }
    if (*action == Command::wiring) {
        auto wiring = readWiring(message);
        if (!wiring) return {};
        return CommandMessage{*action, std::move(wiring)};
    }
    if (!validPayload(*action, message)) return {};
    return CommandMessage{*action, {}};
}
}
