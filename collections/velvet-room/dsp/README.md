# Velvet Room DSP

The Jazz Amp 120 combines the amplifier, speaker load and stereo cabinet. The three coefficient banks are checked against their hashes before assembly.

Run these commands from this directory in PowerShell. Install CMake 3.24 or newer, Ninja, Python 3 and WASI SDK 34.0. Set `WASI_SDK_PATH` to the SDK root.

```powershell
$out = Join-Path $env:TEMP "tonecoil-velvet-room"
cmake -S . -B "$out" -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_TOOLCHAIN_FILE=$env:WASI_SDK_PATH/share/cmake/wasi-sdk-p1.cmake"
cmake --build "$out"
Get-FileHash -Algorithm SHA256 -Path "$out/*.wasm"
```

The build writes `jazz-combo.wasm`. Compare the SHA-256 output with the [reviewed Studio processors](../../../tools/studio_processors.json). For full verification, staging and embedding, see [Studio Optimized](../../../docs/development.md#studio-optimized). Rebuilding leaves the original packages untouched.

The bundled decompressor retains the [zlib license](third_party/zlib/LICENSE) and [JUCE modifications](third_party/zlib/JUCE_CHANGES.txt).
