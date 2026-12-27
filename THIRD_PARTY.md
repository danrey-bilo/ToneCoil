# Components and credits

The [personal use license](LICENSE) covers original ToneCoil material. The projects and assets below have separate terms.

## Application

| Component | Use | Where to check the terms |
| --- | --- | --- |
| JUCE 9 | Desktop audio, plug-in wrappers and browser hosting | [JUCE license at the pinned revision](https://github.com/juce-framework/JUCE/blob/ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a/LICENSE.md) |
| Microsoft WebView2 | Windows editor runtime and loader | License in the Microsoft.Web.WebView2 SDK package |
| Wasmtime 51.0.0 | WebAssembly execution | [Wasmtime license](https://github.com/bytecodealliance/wasmtime/blob/v51.0.0/LICENSE) |
| NeuralAmpModelerCore | Playback of user-supplied NAM files | [MIT license](https://github.com/sdatkinson/NeuralAmpModelerCore/blob/1f42f88535884450104b8711d7595019afa0495b/LICENSE) |
| Eigen | Matrix operations for NAM | [Eigen license breakdown](https://gitlab.com/libeigen/eigen/-/blob/bc3b39870ecb690a623a3f49149a358b95c5781d/COPYING.README) |
| SpeexDSP 1.2.1 | Audio resampling | `COPYING` in the SpeexDSP source archive |
| Monocypher | Verification of signed modules | [Included license](src/infrastructure/packages/vendor/monocypher/LICENCE.md) |
| React, React DOM and React Flow | Editor and signal chain | [Dependency lock](frontend/package-lock.json) and the license files in each installed package |

The Windows standalone app includes ASIO support. The build uses the Steinberg ASIO headers supplied with JUCE or a separate SDK selected at configuration time. Check the terms for the headers and compatibility logo before distribution. VST and ASIO are trademarks of Steinberg Media Technologies GmbH.

## Factory library

The device panels use [Roboto Condensed](collections/tweed-custom/art/controls-license.txt) and [Barlow Condensed](collections/tweed-custom/art/title-license.txt) under the SIL Open Font License 1.1.

The cabinet readers include zlib. Each copy retains its license and notes on changes.

* [Sunset Drive](collections/sunset-drive/dsp/third_party/zlib/LICENSE)
* [Iron Horizon](collections/iron-horizon/dsp/cabs/zlib/LICENSE)
* [Velvet Room](collections/velvet-room/dsp/third_party/zlib/LICENSE)
* [Crimson Flight](collections/crimson-flight/dsp/cabs/zlib/LICENSE)

Before public distribution, confirm the applicable JUCE licensing terms and document the rights to the translated FFT routines, processor implementations, captured responses, coefficient banks and device artwork. Matching a processor to its package establishes which code runs. It cannot establish distribution rights.

## Project page

[Goldtop photograph](https://unsplash.com/photos/closeup-photography-of-electric-guitar-OwMIhcZu_X8) by Mikkel Bech, used under the [Unsplash License](https://unsplash.com/license).
