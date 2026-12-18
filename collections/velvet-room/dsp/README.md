# Velvet Room DSP

The Jazz Amp 120 combines the amplifier, speaker load and stereo cabinet. The three coefficient banks are checked against their hashes before assembly.

Run these commands from this directory in PowerShell. Install CMake 3.24 or newer, Ninja, Python 3 and WASI SDK 34.0. Set `WASI_SDK_PATH` to the SDK root.

```powershell
$out = Join-Path $env:TEMP "tonecoil-velvet-room"
cmake -S . -B "$out" -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_TOOLCHAIN_FILE=$env:WASI_SDK_PATH/share/cmake/wasi-sdk-p1.cmake"
cmake --build "$out"
Get-FileHash -Algorithm SHA256 -Path "$out/*.wasm"
```

The build writes the following files to the output directory. Their hashes match the programs in the bundled modules. Rebuilding leaves those packages untouched.

| File | SHA-256 |
| --- | --- |
| jazz-combo.wasm | `6950a4dbe7ecaf1465a3f4cff872e5a264dc595fd0371e826581de942d169989` |

The bundled decompressor retains the [zlib license](third_party/zlib/LICENSE) and [JUCE modifications](third_party/zlib/JUCE_CHANGES.txt).
