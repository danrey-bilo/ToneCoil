[ToneCoil](../README.md) / **Player’s guide** &nbsp; · &nbsp; [На русском](ru/guide.md)

# Playing through ToneCoil

**Local ToneCoil 2027 preview** · [California Drive](../collections/california-drive/dsp/README.md) brings the library to 40 devices and 62 presets. Use the [isolated build](development.md#tonecoil-2027) to open VXV in a separate profile. On first launch the input is muted.

[Get connected](#get-connected) · [Pick a sound](#pick-a-sound) · [Save a preset](#save-a-preset) · [Record in a DAW](#record-in-a-daw) · [No sound?](#no-sound)

ToneCoil 0.9.5 includes 31 devices and 53 presets across five collections. Play through the standalone app or put ToneCoil on a recording track as a VST3 effect.

Choose the interface language in **Settings → Interface → Language**. The options are **English**, **Русский**, [Українська](uk/guide.md), [Deutsch](de/guide.md) or [Français](fr/guide.md).

[Tempo and controls](#tempo-and-device-controls) · [Microphone mixer](#microphone-mixer)

## Install ToneCoil

Open [Releases](https://github.com/danrey-bilo/ToneCoil/releases) and choose one file under **Assets**. Each download includes the app, VST3 and all factory sounds.

| Platform | File | How to start |
| --- | --- | --- |
| Windows x64 | **Setup.exe** | Run the installer and choose the app, the plug-in or both. |
| Windows x64, portable | **Portable.zip** | Extract the whole ZIP. Open **ToneCoil.exe**. For recording, copy the complete **ToneCoil.vst3** folder to a plug-in folder your recording software scans. |
| macOS 13 or later, Apple Silicon | **.pkg** | Open the package and follow the installer. Launch ToneCoil from Applications. This package also installs an Audio Unit for Logic Pro. |
| Ubuntu 24.04 x64 | **.deb** | Open the package in the software installer. Launch ToneCoil from the applications menu. |

**Source code** is for building the program. Windows needs the WebView2 Runtime. The portable version uses the same local presets and preferences as the installed app on your computer. Keep just one copy of the plug-in in your recording program’s scan folders.

## Get connected

1. Turn the headphone volume down. Plug your guitar into an instrument input on your interface. If the input has an **Inst** or **Hi-Z** switch, turn it on for a guitar plugged straight in. Connect the headphones to the same interface.
2. Open **Settings → Audio device**. On macOS, use **CoreAudio**. On Linux, select an available driver for your interface. On Windows, choose one of the following.
   - **ASIO** uses one interface for both recording and playback. Select it under **Device**. If the list is empty, check that the manufacturer’s 64-bit ASIO driver is installed, then reopen ToneCoil.
   - **Windows Audio** lets you choose an **Input** and **Output** separately. Choose the interface your guitar and headphones are plugged into.
3. Under **Guitar input · mono**, choose the socket you used. Under **Output · mono or stereo**, select the channels feeding your headphones. Start with the first pair if you’re unsure.
4. Click **Test output** with the volume low. If you hear the test, return to **Signal chain**. Click **Unmute input** if shown. **Mute input** means the input is already on.
5. Play a few hard notes. Watch **Input** at the bottom. If **CLIP** lights up, lower the input gain on the interface, click **CLIP** to clear the light and play again.

Open **Tuner** to tune one string at a time. Choose **Silent tuning** to keep the guitar out of the speakers while tuning. Press **Esc** to return to the board.

## Pick a sound

On first launch the standalone app opens **Golden Hour** with the input muted and the output at −12 dB. Later sessions bring back your last board, even an empty one. Click the preset name to open the list, or use the arrows beside it to step through sounds.

![Golden Hour in the standalone app, with the input and output meters along the bottom.](images/studio-en-golden.png)

| Try this preset | What to listen for | Collection | Presets |
| --- | --- | --- | ---: |
| **Golden Hour** | Warm chords and blues leads | Sunset Drive | 4 |
| **Aurora Shimmer** | A long reverb tail after each note | Iron Horizon | 19 |
| **Jazz Tone** | A clear, rounded clean tone | Velvet Room | 3 |
| **Thunder Riff** | Tight, heavy rhythm guitar | Crimson Flight | 12 |
| **A Deluxe Clean 2** | A combo with EQ and delay | Tweed Custom | 15 |

For a cleaner sound in Crimson Flight, try **Prism Clean**.

## Tempo and device controls

Set **BPM** in the top bar or press **TAP** twice or more in time with the music. The engine starts at 120 BPM and accepts 20 to 400 BPM. A synchronized delay or modulation pedal uses that tempo. Choose its note division on the pedal. Disabling sync restores its own time or rate. In the standalone app, the tempo belongs to the session. Opening a different preset keeps the current BPM.

Turn a knob by dragging vertically. Hold **Shift** for smaller steps. To follow the dial in a circle, hold **Ctrl** or **⌘** before grabbing its rim. Use the amp power switch, the pedal tread or the footswitch to bypass a module. A standalone cabinet has a power button on its toolbar. A combo has one slot for both views, with the same power state.

## Microphone mixer

Open a cabinet or select **Microphones** on a combo. Choose A and B on the grille or from the selectors above the faders. Drag the capsule to move the microphone. Double-click the microphone to return it to its recorded position.

The readout shows the saved microphone gain before stereo panning. A fresh factory preset inherits the gain in its capture. Moving the fader replaces that gain. For example, entering −6 dB for a mic recorded at −12 dB raises that channel by 6 dB. The output meter can still differ because the two microphones, room sound and downstream effects all contribute to the output.

| Action | Result |
| --- | --- |
| Double-click a fader | Restore the gain in the active profile |
| Focus the fader and press **0** | Set unity gain |
| Arrow keys, **Shift** + arrow, **Page Up** / **Page Down** | Move by 1, 0.1 or 3 dB |
| **Home** or **End** | Silence that mic or set +6 dB |
| Click the readout | Type a number with a comma or decimal point. **Enter** applies it and **Esc** cancels |
| Choose **Off** | Disconnect that microphone. The other microphone and room retain their settings |

Use **Thunder Riff** to compare the two channels. Save a copy before experimenting. A fader set to −∞ keeps the microphone selected. An off channel has a disabled fader.

![Thunder Riff starts with microphone A at 0 dB and microphone B at −∞.](images/studio-en-mixer.png)

## Save a preset

1. Click the amp and drag a knob up or down. Double-click the knob to return it to its starting value.
2. Open **Library** and choose a category. Click a device to add it or drag it to a cable. On a stereo cable, drop it in the middle for both channels or on **L** or **R** for one side. A combo already includes a cabinet.
3. Starting from a factory sound, click **Save**, enter a name and choose **Save copy**. To find it again, click the preset name and choose **All banks → My presets**.

To start over with one device, open it and click the sliders icon **Module settings → Restore factory settings**. The device stays in place with the same connections and bypass state. Use **Undo** to get your edits back.

**Keyboard shortcuts on the board** &nbsp; `Ctrl+O` opens presets, `Ctrl+S` saves and `Ctrl+Shift+S` saves a copy. Use `Ctrl+Z` to undo an edit.

## Record in a DAW

Add **ToneCoil** as a VST3 effect on an audio track. Select the driver and guitar input in your recording program, then enable input monitoring on the track. Check the input mute button in ToneCoil before recording or exporting. Muting the plug-in input also affects the export.

A new instance starts with input at **0 dB** and output at **−12 dB** to leave room for loud presets. This also applies to an empty board. Bypassing the plug-in in your recording program restores the original level, which may sound louder. Saved sessions recall their own levels. Click a level readout to reset that side.

If you install a VST3 bundle manually, keep the entire `.vst3` folder together. Earlier versions share the same plug-in ID. Keep one copy in the folders your recording program scans, then rescan.

## No sound?

Strum a chord and look at the two meters at the bottom of the window.

| What you see or hear | What to check |
| --- | --- |
| **Input** stays still | Click **Unmute input** if shown. Check the guitar volume, cable and selected input socket. In a DAW, check track monitoring. |
| **Input** moves, **Output** stays still | Leave the tuner, check the volume on the amp and load **Golden Hour** to try a known setup. Save your changes first. |
| Both meters move, but you hear nothing | Check the headphone socket, its volume and the output channels. Try **Test output** in the standalone app. |
| You hear two guitars | If your interface mixes the dry guitar into your headphones, turn down its direct monitoring while listening through ToneCoil. |
| The sound crackles or arrives late | Try a buffer of 256 samples if it crackles. Try 128 if it feels late. Use the closest available setting and listen after each change. |

For a closer look, open **Settings → Advanced → Check sound**.

## Local files and updates

Choose **NAM models** or **Impulse responses (IR)** in **Library**. Use **Import NAM…** for `.nam` files and **Import IR (.wav)…** for impulses. You can select multiple files or import a folder in **Settings → Library**. New files appear first. Click one to add it, or drag it onto a cable.

During import, ToneCoil plays a short test signal internally, measures the input and output, then sets a starting level for each sound. It measures A2 and A2 Lite separately and includes the full decay of an impulse. The adjustment stays fixed as you play. Your guitar and the notes you play can still make some sounds louder than others.

On either pedal, turn **Volume** or type a value below the knob. Double-click the knob to return to the measured level. Use the footswitch to hear the signal with and without the pedal.

The teal **IR** pedal shows the waveform, channel count and duration. Click the file name to switch impulses. ToneCoil accepts mono, stereo and four-channel WAV files at 8–192 kHz. There is no fixed time limit. Very long files can exhaust the processing memory available to the chain.

ToneCoil prepares the impulse at your audio device or project sample rate before you play. Silence and delayed reflections in the recording stay intact. For a cabinet impulse, try placing the IR directly after the amp. If the preset already has a cabinet, bypass it first to hear the new cabinet on its own.

Open the NAM pedal and click the model name at the top to change sounds. You can import another file from the same window. The switch beside **Volume** appears when the file contains more than one network. On an A2 capture, flip it up for **A2** or down for **A2 Lite** to use less processing power. Single-network files have no switch.

Drag **Volume** up or down, or click the number to type a value in dB. Double-click the knob to return to 0 dB. Click the metal **Bypass** footswitch to hear the signal without this model. The light is on when the pedal is active.

Switching files on a pedal keeps your volume adjustment and bypass setting. Each new NAM starts in full mode. Presets save these settings and the measurement. Existing projects keep their original levels. To measure a file imported in an earlier build, import it again and add a new instance. Use this build or newer to open presets with measured levels.

Before moving to another Windows computer, close ToneCoil and back up both folders.

- `%LOCALAPPDATA%/ToneCoil Offline` contains the library data and the language choice. Look in `Presets/User` for your own `.tcpr` files.
- `%APPDATA%/ToneCoil Offline` contains the standalone session and audio settings. Check the audio ports after moving to a different computer.

The **GitHub** button opens the project. When a newer stable build is available, **Download** opens the release in your browser. You choose when to install it.

When enabled, the editor checks the public release tag when it opens and remembers a successful check for a day. It compares versions on your computer. The request contains no audio, presets, credentials or installed version. For fully offline use, turn off **Settings → Interface → Check GitHub for updates**.

## Sharing your music

You can release, stream and sell your music. The app and factory library are free for [personal use](../LICENSE). For other uses, including resale, redistribution or use in another product, email [Balochi Daniel](mailto:tonecoilofficial@gmail.com). [Donations](https://donatello.to/tonecoil) are optional. Every sound is included.

---

[Quick start](../README.md) · [Build and test ToneCoil](development.md) · [Collections](collections.md) · [Credits and third-party terms](../THIRD_PARTY.md)
