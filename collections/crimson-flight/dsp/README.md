# Crimson Flight DSP

Run these commands from the ToneCoil repository root with Python 3.10+, CMake 3.24+, Ninja and WASI SDK 34. Set WASI_SDK_PATH to the extracted SDK directory or pass its path with --sdk.

~~~sh
python collections/crimson-flight/dsp/build.py --output build/crimson-flight --jobs 3
~~~

Each output is build/crimson-flight/{device}.wasm. The three heads use amp parameter tables and binary banks. The V3M also embeds its spring response. Cabinets embed microphone captures and their corresponding load tables. The four pedals compile directly from their circuit definitions.

The script only rebuilds the DSP. To compare a result with its packaged counterpart, extract payload/module.wasm from the matching ../modules/{device}.tcm and compare the files byte for byte.

The cabinet decoder includes [zlib](cabs/zlib/LICENSE) with [documented changes](cabs/zlib/JUCE_CHANGES.txt). Review redistribution rights for the translated FFT kernels, device models and bank data before distribution.
