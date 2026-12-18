[ToneCoil](../README.md) / [Development](development.md) / **Collections**

# Devices and presets

The [collections directory](../collections/) holds 21 devices and 38 presets. CMake packages them with the standalone app and plug-ins. For playing and saving presets, see the [player’s guide](guide.md#pick-a-sound).

## Factory library

| Collection | Devices | Presets | Try first |
| --- | ---: | ---: | --- |
| [Sunset Drive](../collections/sunset-drive/) | 3 | 4 | Golden Hour |
| [Iron Horizon](../collections/iron-horizon/) | 7 | 19 | Aurora Shimmer |
| [Velvet Room](../collections/velvet-room/) | 1 | 3 | Jazz Tone |
| [Crimson Flight](../collections/crimson-flight/) | 10 | 12 | Prism Clean |

[Aurora Shimmer](../collections/iron-horizon/presets/Aurora%20Shimmer.tonecoilpreset) sends the guitar through a Diezel VH4, a Mesa/Boogie 4×12 cabinet and Shimmer Reverb. A combo includes its cabinet. The speaker load is part of the device. The built-in `split` sends the mono signal to both channels.

## Files in a collection

Each collection has three directories. Keep a device's UUID stable when changing its display name.

* `dsp/` contains the processing code, model data and instructions for rebuilding that collection.
* `modules/` contains an index and one unencrypted `.tcm` archive per device. The archive holds the manifest, artwork, controls and WebAssembly processor. A collection with signed archives includes its public verification key.
* `presets/` contains an index of signal paths and one `.tonecoilpreset` file per sound. Each device in a preset references the module version and the SHA-256 digest of its manifest.

## Starting sounds

Each device has one entry in [modules/defaults.json](../collections/iron-horizon/modules/defaults.json), keyed by its slug in `index.json`. Use `choices` for zero-based switch and profile indices and `controls` for numeric values in the processor's units. Leave microphone positions out when the cabinet profile supplies them. The build binds each setup to the device ID and manifest revision. Saved presets and DAW sessions keep their own values.

## Check your changes

From the repository root, run `python -B tools/check_catalog.py` for a quick check. The app build also checks package hashes, file lists and preset revisions before embedding them. The host checks signatures for signed collections. Velvet Room uses a pinned package checksum without a publisher signature.

After changing a starting sound, rebuild and run `ctest --test-dir build -R module_defaults --output-on-failure`. This renders every device, checks the values the processor actually applied and exercises edits, resets, undo, replacement and session recall.

## Rebuild the processors

To rebuild and compare all processors byte for byte, install WASI SDK 34 and put CMake and Ninja on your PATH. Run the following from the repository root.

```sh
python -B tools/verify_dsp.py --sdk <path-to-wasi-sdk>
```

The comparison runs in a temporary directory and leaves the packages untouched. For individual builds see [Sunset Drive](../collections/sunset-drive/dsp/README.md), [Iron Horizon](../collections/iron-horizon/dsp/README.md), [Velvet Room](../collections/velvet-room/dsp/README.md) and [Crimson Flight](../collections/crimson-flight/dsp/README.md).


---

[Build and test](development.md) · [Editor](../frontend/README.md) · [License](../LICENSE)
