# California Drive

The local [ToneCoil 2027 build](../../../docs/development.md#tonecoil-2027) opens **VXV** in a new profile. All nine devices also appear in the library. Select **California Drive** in the preset browser to try these chains.

| Preset | Amplifier | Cabinet |
| --- | --- | --- |
| VXV | Mark V | Road King 2×12 |
| LolliPop | California Tweed | California Tweed 1×12 |
| Mark 2 Crunch, Mark2 Crunch | Mark IIC+ | Rectifier Traditional Slant 4×12 |
| Mark 2 Scream | TS9 into Mark IIC+ | Rectifier Traditional Slant 4×12 |
| ACDZ | Triple Crown TC-100 | Rectifier Traditional Slant 4×12 |
| Triple Crunch | Triple Crown TC-100 | Road King 2×12 |
| Triple Strum, Triple Trick | Triple Crown TC-100 | Road King Vintage 4×12 |

The two Crunch names with different spacing identify different saved settings. The built-in split feeds each stereo head. Each cabinet applies its matching amplifier load before the two microphone paths. The four cabinets contain 55 profiles across 44.1, 48 and 96 kHz.

## Controls

* **Mark V** — click a front CHANNEL indicator, its CH label or its number. The rear selector and the three shortcuts write the same choice. The EL34 / 6L6 switch represents changing the four output tubes in this model. The 5U4G rectifier stays in place. Wattage and triode/pentode switches leave the glass unchanged.
* **California Tweed** — this custom layout combines the five power settings and four 6V6s of the 4:Forty with a front Master and rear Reverb. Presets retain separate values for both controls.
* **TS9** — the three dials control Drive, Tone and Level. Use the Processing tab for 4× oversampling.

## Rebuild

The [CMake project](CMakeLists.txt) embeds the measured banks, spring responses and load data under `banks/`. It reuses the [Crimson Flight](../../crimson-flight/dsp/README.md) stereo adapter and cabinet engine. The TS9 uses the OverScream processor. The app builds from the packages in [modules](../modules/) without rebuilding the processors.

From the repository root, follow the [WASI SDK setup](../../../docs/development.md#studio-optimized) and run the commands below to compile this collection alone.

```sh
python -B tools/check_catalog.py
python -B tools/studio_dsp.py --output build-dsp mark-iic-plus mark-v triple-crown california-tweed ibanez-ts9 california-tweed-112 road-king-212 rectifier-traditional-412 road-king-vintage-412
python -B tests/studio_catalog.py
```

For a complete rebuild and a byte comparison of all 40 processors against the reviewed hashes and the embedded packages, run `python -B tools/verify_dsp.py` from the repository root.
