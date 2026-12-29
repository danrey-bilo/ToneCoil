[ToneCoil](../README.md) / **Development** &nbsp; · &nbsp; [Player’s guide](guide.md) · [Collections](collections.md)

# Building ToneCoil

The [hardware guide in Russian](ru/hardware.md) covers the offline workshop, editable layers and control checks.

The standalone app and plug-ins share a JUCE audio engine, a [React editor](../frontend/README.md) and an embedded [factory library](collections.md). Run the commands from the repository root.

## Build the app

Use a C++20 compiler, CMake 3.24 or newer, Ninja, Python 3.10 or newer, Node.js 22 or newer and npm. On Windows, run the commands below from an x64 Visual Studio developer shell with the Desktop development with C++ workload. The editor uses the WebView2 Runtime.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DTONECOIL_BUILD_TESTS=ON
cmake --build build --parallel 4
ctest --test-dir build --output-on-failure
```

The first build fetches pinned dependencies and installs the editor packages in the build directory. CMake embeds the editor and factory data. A normal app build uses the packaged processors and needs no WASI toolchain, credentials or signing keys.

Find the standalone app and VST3 under `build/ToneCoil_artefacts/Release/`. The build leaves installed plug-ins alone. This version shares its VST3 identity with earlier ToneCoil builds. Keep just one copy in the folders scanned by the DAW.

## ToneCoil 2027

Use the following configuration for a separate Windows preview of [California Drive](../collections/california-drive/dsp/README.md) and [Metal Pedals](../collections/metal-pedals/dsp/README.md). The app and VST3 use the name **ToneCoil 2027**, bundle ID `com.tonecoil.audio.preview2027` and plug-in code `Tc27`. A new profile opens VXV with input muted and output at −12 dB. Set `TONECOIL_STUDIO_QA=1` for the separate automated test profile `ToneCoil 2027 QA`.

```sh
cmake -S . -B build-2027 -G Ninja -DCMAKE_BUILD_TYPE=Release -DTONECOIL_BUILD_TESTS=ON -DTONECOIL_2027_PREVIEW=ON
cmake --build build-2027 --parallel 4
ctest --test-dir build-2027 --output-on-failure
```

The standalone executable and VST3 bundle are under `build-2027/ToneCoil_artefacts/Release/`. The preview includes the seven device collections and the [Aqua Archive preset bank](../collections/aqua-archive/README.md).

## Studio Optimized

The regular build includes the full optimized library and all 16 microphone mixers. Use this optional configuration to try a different processor build without opening a player’s session. The standalone filename, window title and data folder distinguish the preview. Keep its build directory separate.

Start with the tools above, WASI SDK 34 for Preview 1 and Python with `cryptography` 40 or newer. Set `WASI_SDK_PATH` to the extracted SDK directory. Set up a virtual environment if needed. Use the same Python environment for the processor and staging commands.

```sh
python -B tools/check_catalog.py
python -B tools/studio_dsp.py --jobs 3 --output build-dsp
python -B tools/studio_catalog.py --output build-dsp
python -B tools/verify_dsp.py --wasm build-dsp/wasm --library build-dsp/catalog
python -B tests/studio_catalog.py build-dsp/catalog
cmake -S . -B build-studio -G Ninja -DCMAKE_BUILD_TYPE=Release -DTONECOIL_BUILD_TESTS=ON -DTONECOIL_STUDIO_PREVIEW=ON -DTONECOIL_STUDIO_MIC_LIBRARY:PATH=build-dsp/catalog
cmake --build build-studio --parallel 2 --target ToneCoil_Standalone ToneCoil_VST3 ToneCoilHostTest ToneCoilPortableTest ToneCoilRoutingTest
ctest --test-dir build-studio -j 2 --output-on-failure
```

On Windows open `build-studio/ToneCoil_artefacts/Release/Standalone/ToneCoil-Studio-Optimized.exe`. CMake does not install a plug-in after building. Keep staging outputs outside `collections/`. The local source tree already includes the display sizes, so a normal app build does not require the artwork tools.

| Configuration | Catalog | First standalone preset | Windows profile |
| --- | --- | --- | --- |
| Standard, preview options unset | Packages in this branch | Golden Hour | `ToneCoil Offline` |
| `TONECOIL_2027_PREVIEW=ON` | Packages in this branch | VXV | `ToneCoil 2027 Preview` |
| `TONECOIL_STUDIO_PREVIEW=ON` alone | Packages in this branch | Stereo Jazz Clean 1 | `ToneCoil Studio Test` |
| Preview with `TONECOIL_STUDIO_MIC_LIBRARY` | Separate development catalog | Stereo Jazz Clean 1 | `ToneCoil Studio Optimized Test` |

The preview defaults to Russian and starts with automatic update checks off. A new standalone session mutes the input. The output starts at −12 dB. Existing sessions retain the saved board, including an empty board. The `TONECOIL_STUDIO_QA=1` switch is reserved for isolated automated preview sessions. The optimized QA profile retains its earlier name `ToneCoil Mic Balance QA` so that previous builds can be measured with the same fixture.

### Rebuild one processor

After a complete build, pass device slugs to `tools/studio_dsp.py` to limit the work. For a header shared by several collections, rebuild every affected device. For example, after changing only Mark III, run `python -B tools/studio_dsp.py --output build-dsp mark-iii`, repeat staging and the checks above, then rebuild the native targets. The tools accept `--sdk` and `--ninja` paths when the SDK or Ninja is outside the search path.

### Audio and memory measurements

The test host writes tab-separated rows for one module per run. In PowerShell, run the following from the source root. The tests synthesize the input in memory. They do not open a sound card.

```powershell
$hostTest = './build-studio/tests/ToneCoilHostTest.exe'
& $hostTest profile 5 48000 128 dual > dual.tsv
& $hostTest profile 5 48000 128 stereo > stereo.tsv
& $hostTest profile 3 96000 64 stereo > stress.tsv
```

`dual` supplies identical left and right samples, `stereo` supplies independent signals and `mono` uses one channel. Each pass warms up ten blocks, then measures approximately one second of audio. `activePct` and `bypassedPct` are fractions of the audio deadline expressed as percentages. `p99us` is the active block time at the 99th percentile. `graphBytes` estimates the engine allocation. It excludes the OS, browser and unrelated graphs. `resolveMs` can include compilation on a cache miss. `revisitMs` measures a subsequent lookup.

Use the same block size, rate, preset, display scaling and test profile when comparing builds. Collect medians across launches. Measure the first board paint, first decoded faceplates and audio readiness separately. Driver startup can vary considerably across computers.

### Runtime boundaries

* The graph worker and preset scanner notify the editor after completing work. The editor reads committed state on the message thread. Audio callbacks never wait for the UI. Consecutive arrow commands share a short navigation window. A full board refresh cannot consume a partial burst.
* The graph worker can prepare two distinct cold processors concurrently on systems reporting eight or more logical CPUs. Across host instances only one extra preparation may run at once. A single preset choice starts immediately. If a new interactive choice replaces an unfinished one within 90 ms, the worker waits 55 ms for the next choice before preparing the final graph. Host state restoration and offline renders skip this wait.
* The immutable catalog exposes verified, encoded panel artwork. For a stored processor, the host verifies the complete package and its program member on first audio use. Compressed entries use the checked extraction path.
* Each device keeps independent mutable DSP state. A bounded cache retains at most eight recently compiled immutable programs and 64 MiB of program images while the catalog is alive. Each WebAssembly store still has a 256 MiB linear-memory limit.
* Matching left and right input may share a calculation only in processors with identical lane state. The first different sample block separates the states. Active stereo history stays independent even if subsequent input becomes identical.
* A bypassed processor that exports `tc_suspend` can sleep after the 128-sample transition. The dry path keeps latency alignment. Other processors preserve their existing bypass behavior.
* The Windows standalone app opens the editor and prepares the recalled processors before connecting the driver. The first board image decode signals readiness, with a timer fallback. Opening a driver still runs on the message thread for driver compatibility. Hosts control device setup for plug-ins.

## Windows audio

The x64 standalone build includes ASIO. See [Connect an interface](guide.md#get-connected) for setup. The DAW controls audio devices for plug-in instances.

Windows builds use the ASIO headers bundled with JUCE. To use a separate SDK instead, set `-DTONECOIL_ASIO_SDK_DIR=...` to the directory containing `common/iasiodrv.h`. The `windows_asio` test checks the driver list used by the editor without opening any hardware.

## macOS

Build on Apple Silicon with Xcode command line tools. Add `-DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=13.0` to the configure command for the PKG. The build includes an Audio Unit alongside the app and VST3.

## Linux

The Linux installer targets 64-bit Ubuntu 24.04 on Intel and AMD processors. Install the build dependencies listed in the [build workflow](../.github/workflows/build.yml) in addition to the tools above. On a headless machine, run the build and tests under `xvfb-run -a`. JUCE uses WebKitGTK for the editor.

## Release packages

Start with a clean **Release** build and passing tests. Use the same build directory for packaging so the binaries and dependency notices match. Run the command for your platform from the repository root.

| System | Command | Files in `dist/` |
| --- | --- | --- |
| Windows x64 | `python -B packaging/windows/package.py --build-dir build --output-dir dist` | Portable ZIP and setup EXE, each with the app and VST3 |
| Apple Silicon | `bash packaging/macos/package.sh build dist` | PKG with the app, VST3 and Audio Unit |
| Ubuntu 24.04 x64 | `bash packaging/linux/package.sh build dist` | DEB with the app, desktop launcher and VST3 |

The Windows packager uses Inno Setup 7.1.1 in the build workflow. Use `--iscc PATH` for a custom installation. The macOS packager checks the deployment target and applies ad hoc signatures to the staged bundles. These scripts do not provide Authenticode, Developer ID or notarization.

The workflow runs on pushes to `main` or by manual request. Each runner builds from the same commit, runs CTest and uploads its packages for review. The workflow has read-only access to the repository. It does not publish releases.

Before publishing, check the tag against the CMake version and the tested commit. Push a signed version tag and prepare a draft for that tag with short release notes and no assets. Run [Fill a release draft](../.github/workflows/draft.yml) from main, with the numeric run ID from the build URL and the version without the v prefix. This separate workflow checks the signed tag, uploads the four packages and adds SHA-256 checksums. Inspect the files and release notes before publishing the immutable release.

## Project layout

| Directory | Responsibility |
| --- | --- |
| [src/core](../src/core/) and [src/usecases](../src/usecases/) | Pitch detection, routing rules and editing a signal chain |
| [src/adapters](../src/adapters/) | Commands and data exchanged between the editor and host |
| [src/infrastructure](../src/infrastructure/) | Audio processing, plug-in lifecycle, local files and embedded content |
| [include](../include/) | Shared ABI and [DSP kernels](../include/tonecoil/dsp/) |
| [hardware](../hardware/) | Runtime artwork, reference controls, UI fixtures and offline renderer |
| [frontend](../frontend/README.md) | React editor, controls, translations and editor tests |
| [collections](collections.md) | Device packages, DSP sources, data banks and playable presets |
| [tools](../tools/) and [tests](../tests/) | Catalog checks, resource generation, DSP verification and host tests |
| [docs](../docs/) | Player guides, developer documentation and the static project page |


## After a change

* **Manuals** — run `python -B tests/documentation.py` to check local links, headings, collection counts and example presets. CTest runs this check on both configurations.
* **Processor and preset checks** — run CTest against the build you intend to ship. The `studio_catalog` test checks descriptions, wiring, defaults, microphone levels and predecessor records. `studio_audio` renders all 104 presets at three sample rates. To capture the output, point `TONECOIL_TEST_CAPTURE` at an empty directory and run only `ctest --test-dir build -R '^studio_audio$' --output-on-failure`. For a recall comparison, set `TONECOIL_TEST_PRESET_ROOT` to a directory of saved presets grouped by display name, for example `Crimson Flight/Thunder Riff.tonecoilpreset`. Include the seven device collections and Aqua Archive. Use the same sample rates, buffer sizes and preset order for both captures.
* **Graphics** — see [display sizes](../frontend/README.md#display-sizes) and the [hardware guide](ru/hardware.md). Check the ordinary panel and full zoom in the native window.

* **Editor** — follow the [frontend test instructions](../frontend/README.md#run-and-verify). Check native interactions in the app after the browser tests.
* **Audio devices** — run `ctest --test-dir build -R windows_asio --output-on-failure` on Windows. With a physical interface, also check driver selection, input, output and the return to Windows Audio.
* **Sounds and processors** — follow the [collection checks](collections.md#check-your-changes) before rebuilding the app.

---

[Player’s guide](guide.md) · [Factory library](collections.md) · [Third-party components](../THIRD_PARTY.md) · [License](../LICENSE)
