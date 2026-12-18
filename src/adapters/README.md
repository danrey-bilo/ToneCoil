# Editor adapters

[CommandNames.def](web/CommandNames.def) lists the messages the editor can send.
[Command.cpp](web/Command.cpp) checks the arguments before
[WebCommands.cpp](../infrastructure/desktop/editor/WebCommands.cpp) changes a session.

[SignalMap.cpp](web/SignalMap.cpp) turns routing decisions into cables on the board.
[SlotParameters.cpp](web/SlotParameters.cpp) combines [module artwork and defaults](modules/README.md)
with the controls exposed by the active processor. [WebAudioDevice.cpp](web/WebAudioDevice.cpp)
connects the standalone settings panel to JUCE.
