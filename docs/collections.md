[ToneCoil](../README.md) / [Development](development.md) / **Collections**

# Factory devices and presets

The [factory library](../collections/) in this branch includes **46 devices and 104 presets** across seven device collections and one shared preset bank. The app and plug-ins share the same processors and control ranges. Seven combo amps and nine speaker cabinets provide separate level controls for both microphones.

| Collection | Devices | Presets | Try first |
| --- | ---: | ---: | --- |
| [Sunset Drive](../collections/sunset-drive/dsp/README.md) | 3 | 4 | Golden Hour |
| [Iron Horizon](../collections/iron-horizon/dsp/README.md) | 7 | 19 | Aurora Shimmer |
| [Velvet Room](../collections/velvet-room/dsp/README.md) | 1 | 3 | Stereo Jazz Clean 1 |
| [Crimson Flight](../collections/crimson-flight/dsp/README.md) | 10 | 12 | Thunder Riff |
| [Tweed Custom](../collections/tweed-custom/dsp/README.md) | 10 | 15 | A Deluxe Clean 2 |
| [California Drive](../collections/california-drive/dsp/README.md) | 9 | 9 | VXV |
| [Metal Pedals](../collections/metal-pedals/dsp/README.md) | 6 | 1 | Pedal Check |
| [Aqua Archive](../collections/aqua-archive/README.md) | 0 | 41 | Juicy |
| **Total** | **46** | **104** | |

## Files and identities

A bank with only a `presets/` directory can use devices from any collection. The packer resolves these banks after all device collections and checks the same UUIDs, versions and revisions. Collections with their own `modules/` directory keep their local chain checks.

* `dsp/` holds the collection generators, model sources and measurements. Common DSP code lives under [include/tonecoil/dsp](../include/tonecoil/dsp/). The four Tweed Custom combos and the four California Drive cabinets also use Crimson Flight’s cabinet reader.
* `modules/index.json` maps each slug to a UUID, name, category, version and package digest. Keep UUIDs stable across naming, language and artwork changes. Each `.tcm` contains a manifest, a DSP payload and panel data. Signed modules use `modules/publisher.pub` or a `<slug>.pub` for an individually signed package. A public key and signature must always appear together.
* `modules/defaults.json` holds a starting state per slug. The `choices` map uses zero-based indices. The `controls` map uses native units. Leave microphone positions unset to inherit a profile. Presets and saved projects retain their own values.
* `presets/index.json` lists each preset and its chain. A `.tonecoilpreset` file binds each device to a UUID, version and manifest digest. A combo includes its speaker load and cabinet in one slot. Built-in channel conversions do not count as devices.
* `art/` is optional. Shared cases, switches, atlas masters and derived sizes are in [hardware/art](../hardware/art/). Keep editable artwork separate from signed DSP packages.

## Processor revisions

ToneCoil 0.9.5 ships the optimized versions of 25 processors. The six effects in Tweed Custom retain their original bytes. [Studio assembly](../tools/studio_catalog.py) checks the source packages and their signatures where present. When a rebuild reproduces the same payload, it preserves the entire package, including its version and signature. For a changed development build, it creates a separate local revision and signs it with a temporary key held in memory.

The [compatibility table](../collections/compatibility.json) records the exact device, version and manifest digest of each supported predecessor. A matching session opens with the current processor. Unrecognized combinations still require recovery. Opening a session leaves its original file intact. Use **Save copy** if you need to open the old version again.

For microphone panels, [mic_levels.py](../tools/mic_levels.py) reads gain from each capture before panning. It checks all three sample rates, preserves A/B order and supplies tenths of a decibel to the editor. The engine retains the original full-precision gain for an inherited value. Explicit controls replace it. The wire values `-62` and `-61` mean inherit and silence. The user-facing range is −60 to +6 dB, plus −∞. A disconnected microphone and a muted fader are separate states.

## Check your changes

From the repository root, run `python -B tools/check_catalog.py`. This checks unique identities, module references, defaults and chain entries. `tools/embed_factory.py` also verifies package and member digests, PNG structure, exact preset revisions, artwork paths and the embedded offsets.

Follow [Studio Optimized](development.md#studio-optimized) for an isolated development build. To compare a clean WASI SDK 34 rebuild with the reviewed processor hashes and the shipping catalog, set `WASI_SDK_PATH`, put Ninja on the executable search path and run the following command.

```sh
python -B tools/verify_dsp.py
```

For an existing processor directory, add `--wasm build-dsp/wasm`. The default check compares every binary with both [the reviewed hashes](../tools/studio_processors.json) and the packages in `collections/`. Use `--library build-dsp/catalog` to compare against a staged catalog instead. After intentionally changing a processor, review its control contract and audio at 44.1, 48 and 96 kHz before updating the reference. Rebuild the app and run the [host and editor checks](development.md#after-a-change). A different binary hash calls for investigation even when a short render happens to match.

[Player’s guide](guide.md) · [Editor](../frontend/README.md) · [License](../LICENSE)
