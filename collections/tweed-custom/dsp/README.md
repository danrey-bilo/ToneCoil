# Tweed Custom DSP

This directory contains the sources for four combos and six effects. Each combo is a single module that processes its amplifier stage, load, speakers and microphone pair. Amp control keys and cabinet controls appear together in the descriptor. The horizontal speaker layout belongs to Twin-Amp. Champ, Deluxe and Pro use the single-speaker footprint.

| Source | Role |
| --- | --- |
| [Amp.cpp](Amp.cpp) and [amps](amps/) | Per-combo models and controls |
| [banks](banks/) | Four impulse-response banks and four corresponding speaker loads |
| [Pedal.cpp](Pedal.cpp) and [pedals](pedals/) | Equalizer, chorus, delay, digital delay, flanger and tremolo |
| [Crimson Flight cabinet code](../../crimson-flight/dsp/cabs/) and [shared DSP](../../../include/tonecoil/dsp/) | Cabinet reader, vector FFT, gain and positioning |
| [CMakeLists.txt](CMakeLists.txt) | WASI Preview 1 targets and asset embedding |

## Where to make changes

* For a knob or switch, start with the device's `Circuit.inc` or `Pedal.inc`. The [Champ](amps/champ/Circuit.inc) and [Chorus](pedals/chorus/Pedal.inc) show the control IDs, ranges, steps and defaults. Saved presets depend on their order.
* [Amp.cpp](Amp.cpp) appends the cabinet controls after the amp controls. In each amp folder, `*_module.h` maps control values and `*_core.h` manages channel state. Keep the sample-rate banks in `*_data.h` and the arithmetic in `*_kernel.h` together when validating a model.
* [EngineTempo.h](../../../src/core/audio/EngineTempo.h) handles taps and shares the current tempo across the signal chain. [Pedal.cpp](Pedal.cpp) passes it to tempo-aware effects through `tc_tempo`. Sync and note division belong to each effect.

## Rebuild and verify

From the repository root, set `WASI_SDK_PATH` to WASI SDK 34 and put CMake and Ninja on the search path. The ten-device build writes only to the chosen build directory.

```sh
python -B tools/studio_dsp.py --output build-dsp champ deluxe pro twin eq chorus delay digital flanger tremolo
```

The [Tweed panel guide in Russian](../../../docs/ru/hardware/tweed-custom.md) lists the controls, ranges, input routing and sync positions for each model.

The [Studio procedure](../../../docs/development.md#studio-optimized) checks all 31 processors. It verifies the six effects against their shipped bytes and derives the initial microphone levels from the cabinet banks. It preserves package versions and signatures for unchanged builds.

The cabinet reader uses [zlib](../../crimson-flight/dsp/cabs/zlib/LICENSE) with [documented changes](../../crimson-flight/dsp/cabs/zlib/JUCE_CHANGES.txt). Review rights to model data, photographs and third-party components before distribution.
