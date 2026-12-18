# Sunset Drive DSP

The two combos include their speaker load and cabinet. The pedal runs on its own. The module list in `collection.json` selects the model and cabinet bank for each target.

Run these commands from this directory in PowerShell. Install CMake 3.24 or newer, Ninja, Python 3 and WASI SDK 34.0. Set `WASI_SDK_PATH` to the SDK root.

```powershell
$out = Join-Path $env:TEMP "tonecoil-sunset-drive"
cmake -S . -B "$out" -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_TOOLCHAIN_FILE=$env:WASI_SDK_PATH/share/cmake/wasi-sdk-p1.cmake"
cmake --build "$out"
Get-FileHash -Algorithm SHA256 -Path "$out/*.wasm"
```

The build writes the following files to the output directory. Their hashes match the programs in the bundled modules. Rebuilding leaves those packages untouched.

| File | SHA-256 |
| --- | --- |
| mark-iii.wasm | `5d4ab71bec016fbd4554ebabe61c6852ffcb085ae6fa12a5b6c7ca34e1fbf003` |
| metal-zone.wasm | `1f20991bbfbff084816029705910e07f3407080772736dbd2c0f900748608369` |
| super-sonic.wasm | `c4211390e267658d9903567e4f7a8e5f52c522b6785a84110a95ab18408c7906` |

The bundled decompressor retains the [zlib license](third_party/zlib/LICENSE) and [JUCE modifications](third_party/zlib/JUCE_CHANGES.txt).
