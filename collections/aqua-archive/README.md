# Aqua Archive

Open the preset browser and select **Aqua Archive**. These 41 factory presets use devices already included in the 2027 preview. **Juicy** uses the Mark V, **DropFun** uses the Triple Crown and **Elastic** uses the Mark IIC+. Try **Palm Muting 333** for the Jet City or **Time Machine** for two delay stages after a Peavey 5150.

| Amplifier | Presets |
| --- | --- |
| Mesa/Boogie Triple Crown | Black, Bold, Burp, DropFun, Triple Drive, Triple Edgy |
| Mesa/Boogie Mark V | Juicy, Mark V Almost Clean, R&R |
| Mesa/Boogie Mark IIC+ | Elastic, IT, ZZDown |
| Mesa/Boogie California Tweed | Cali1, JimiinCali, JustCali, Magic |
| Marshall JVM410HJS | 40 Years Late, Desert Stone, For The Ballads, Play Along, Satch Crunch Default, Satch OD Default, The Mighty Turtle Head, The Power Cosmic 2000 |
| Peavey 5150 | Hot Colors, Time Machine, Unexpected Clean |
| Hiwatt DR103 | More Drive, On the Road, Who |
| Jet City JCA100H | Lead 333, Mid Drive, Palm Muting 333 |
| Fender Super-Sonic | Driven Rhythm 1, Driven Rhythm 2, DynTouch Sonic 1, DynTouch Sonic 2, Saturday Saturday |
| Fender ’57 Custom Pro-Amp | Floyd+Solo |
| Fender ’57 Custom Deluxe | Pulp Fiction |
| Jazz Amp 120 | Stereo Ambience |

## How the presets were transferred

The source archive contains 1,431 programs. Of the 1,012 editable Aqua chains, 62 already have factory equivalents in the 2027 preview. We matched the remaining chains by device ID, amp load, cabinet capture, signal order and available controls. The 419 other programs use parallel routing, a DI mix or a loop between preamp and power amp that the old converter could not represent. The original case number appears in [the index](presets/index.json).

* Each schema 13 file uses the version and manifest digest of the installed processor. Each cabinet or combo supplies the matching load and microphone capture. Stereo Ambience uses the Jazz Amp 120 combo with capture 5.
* The original Studio Bus stages here only set levels. Input gain uses both outputs of the first mono-to-stereo split. For level changes after the cabinet, a BOSS GE-7 has its seven bands at 0 dB and High Quality off. This keeps the high band at the audio sample rate. Adjust Level to change that gain. Adjacent gain stages are combined. Saturday Saturday uses two stages to cover an attenuation greater than 12 dB. Time Machine keeps distinct levels before and after the delays.
* Tempo-aware pedals follow the host. The original patches use 120 BPM. Use that tempo to recall the saved delay timing. Presets leave the session's input and output trims alone.
* Five presets omit unavailable devices that were already bypassed. Floyd+Solo omits the compressor and Diode Overdrive. For The Ballads omits the compressor. Desert Stone, Satch Crunch Default and Satch OD Default omit Parametric EQ 3. Other bypassed devices remain available, including the first GE-7 in Pulp Fiction and the first digital delay in Satch OD Default.
* The factory name Satch OD Default omits the trailing period in the archive title for Windows filename compatibility.
