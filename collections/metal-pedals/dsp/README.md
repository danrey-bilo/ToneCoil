# Metal Pedals

The local ToneCoil 2027 preview includes six portable effects. **Metal Pedals → Pedal Check** loads them in the order below. The Silencer and flat EQ start active. Switch each pedal with its footswitch or the bypass button. This preset contains no amp or cabinet, so you can also place the pedals before your usual rig.

| Pedal | Controls |
| --- | --- |
| Electro-Harmonix The Silencer | Release in milliseconds, threshold in dB and reduction in dB. Turning Reduction clockwise increases attenuation. |
| Dunlop Cry Baby GCB95 | Drag the treadle, click the toe to bypass, or select Auto to add envelope tracking. |
| ToneCoil Pitch Shifter | Coarse covers ±24 semitones, Fine covers ±50 cents. Level blends direct and shifted signals with equal power. |
| MXR Micro Amp | Gain ranges from 0 to 20 dB with smoothing. |
| BOSS HM-2 Heavy Metal | Level, low and high Color Mix, and Dist. The distortion stage runs at 4× the host sample rate. |
| MXR M108 Ten Band EQ | Volume and ten bands, each ±15 dB. Only the red LED under POWER lights up. The highest band runs at 2× the host sample rate. |

## Building and testing

Use the [portable processor build](../../../docs/development.md) with WASI SDK 34. From the repository root, build this bank with the following command.

```sh
python tools/studio_dsp.py --output build-review silencer dunlop-gcb95 tonecoil-pitch-shifter mxr-micro-amp boss-hm2 mxr-m108
```

Each module uses the same slot adapter. Each channel has independent state at 44.1, 48 or 96 kHz. The HM-2 and pitch shifter each embed their own three little-endian coefficient banks in `designs.bin`. The latter uses the shared real FFT and carries one sample across calls to handle odd block sizes. It reports that one sample of buffering to the host. The transposed signal also has the analysis delay intrinsic to the effect.

Use `tools/verify_dsp.py --wasm build-review/wasm` after rebuilding all collections to compare the binaries with the packaged release. The control names and default values in each signed module are checked against the workshop and host.
