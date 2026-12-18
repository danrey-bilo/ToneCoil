[ToneCoil](../README.md) / **Development** &nbsp; · &nbsp; [Player’s guide](guide.md) · [Collections](collections.md)

# Building ToneCoil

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

Before publishing, check the tag against the CMake version and the tested commit. Push a signed version tag and prepare an empty draft for that tag with both Donatello links. Run [Fill a release draft](../.github/workflows/draft.yml) from main, with the numeric run ID from the build URL and the version without the v prefix. This separate workflow checks the signed tag, uploads the four packages and adds SHA-256 checksums. Inspect the files and release notes before publishing the immutable release.

## Project layout

| Directory | Responsibility |
| --- | --- |
| [src/core](../src/core/) and [src/usecases](../src/usecases/) | Pitch detection, routing rules and editing a signal chain |
| [src/adapters](../src/adapters/) | Commands and data exchanged between the editor and host |
| [src/infrastructure](../src/infrastructure/) | Audio processing, plug-in lifecycle, local files and embedded content |
| [include](../include/) | Shared interface headers |
| [frontend](../frontend/README.md) | React editor, controls, translations and editor tests |
| [collections](collections.md) | Device packages, DSP sources, data banks and playable presets |
| [tools](../tools/) and [tests](../tests/) | Catalog checks, resource generation, DSP verification and host tests |
| [docs](../docs/) | Player guides, developer documentation and the static project page |


## After a change

* **Editor** — follow the [frontend test instructions](../frontend/README.md#run-and-verify). Check native interactions in the app after the browser tests.
* **Audio devices** — run `ctest --test-dir build -R windows_asio --output-on-failure` on Windows. With a physical interface, also check driver selection, input, output and the return to Windows Audio.
* **Sounds and processors** — follow the [collection checks](collections.md#check-your-changes) before rebuilding the app.

---

[Player’s guide](guide.md) · [Factory library](collections.md) · [Third-party components](../THIRD_PARTY.md) · [License](../LICENSE)
