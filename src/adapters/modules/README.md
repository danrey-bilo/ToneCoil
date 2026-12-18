# Module presentation

[InstalledEffect.h](InstalledEffect.h) describes one entry in the local library.
A built-in program carries its panel, artwork, initial choices, version and revision.
Imported NAM models and impulse responses use the same structure with their own type.

[ModuleLabels.cpp](ModuleLabels.cpp) chooses the name and family shown in the editor.
It also labels the built-in channel converters and keeps unknown IDs visible so a musician
can identify a missing module in an older preset.
