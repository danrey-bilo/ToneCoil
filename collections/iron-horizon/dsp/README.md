# Iron Horizon DSP

Install Python 3.10 or later, WASI SDK 34, CMake 3.24 or later and Ninja.
Put CMake and Ninja on your PATH. Set `WASI_SDK_PATH` to the unpacked SDK.
From the repository root, run

```sh
python collections/iron-horizon/dsp/build.py --output build/iron-horizon --verify
```

The build produces seven independent WebAssembly files in `build/iron-horizon/`.
The optional `--verify` flag checks their SHA-256 digests against the [reviewed Studio processors](../../../tools/studio_processors.json). The original packages, artwork and presets stay untouched. To assemble the app, follow [Studio Optimized](../../../docs/development.md#studio-optimized).

| Source | Output |
| --- | --- |
| [Amplifiers](amps/targets.json) | `hiamp.wasm`, `jca100h.wasm`, `powerball.wasm`, `vh4.wasm` |
| [Cabinets](cabs/CMakeLists.txt) | `hiwatt-cab.wasm`, `mesa-cab.wasm` |
| [Reverb](shimmer/Module.cpp) | `shimmer.wasm` |

Each amplifier uses its own `parameters.json` and `banks.bin` for the controls
and initial states at 44.1, 48 and 96 kHz. Each cabinet embeds a microphone bank
and its matching amplifier loads from [banks](cabs/banks/).
The cabinet reader uses [zlib](cabs/zlib/LICENSE) with the
[documented changes](cabs/zlib/JUCE_CHANGES.txt).
