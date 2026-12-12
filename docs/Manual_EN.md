# SR-ACTIVE User Manual (draft)

**SR-ACTIVE — Vintage Bass Preamp** / SR-AUDIO / v1.0.0

A three-knob bass preamp that feels like the active electronics inside your bass — right in your DAW. Deep lows, sparkling highs and a tidy midrange with just three knobs.

- Free forever, fully featured, no account, no license key, no internet connection required
- Free for commercial music production
- Windows VST3 / macOS VST3 & AU (Apple Silicon & Intel), mono & stereo, 44.1–192 kHz
- Zero latency

## Installation
- **Windows**: run the installer; the plugin goes to `C:\Program Files\Common Files\VST3\SR-AUDIO\`.
- **macOS**: run the .pkg; VST3 → `/Library/Audio/Plug-Ins/VST3/`, AU → `/Library/Audio/Plug-Ins/Components/`.
- Rescan plugins in your DAW.

## Usage
Insert SR-ACTIVE first on a bass DI/line track — before amp simulators or compressors — just like an onboard preamp.

| Knob | Range | What it does |
|---|---|---|
| **BASS** | ±12 dB at 50 Hz | Low-end weight. Boosts open up deep and wide; cuts keep the low-mids intact |
| **TREBLE** | ±13 dB at 6 kHz | Definition and attack for slap and pick playing |
| **VOLUME** | -∞ … +12 dB | Output level. 12 o'clock = 0 dB, fully left = mute |

- BASS and TREBLE **interact**: boosting both naturally scoops the area around 500 Hz for the classic vintage-active "smile".
- 12 o'clock is the neutral position (not a perfectly flat response — there is a subtle mid voicing).

**Controls:** double-click a knob to reset · Ctrl/Cmd-drag for fine adjustment · double-click a value box to type (`4.5`, `-3`, `-inf`) · **BYPASS** passes the dry signal, click-free · **CLIP** LEDs: IN = input reached 0 dBFS, OUT = output reached 0 dBFS (lower VOLUME).

**Input level & saturation:** at normal recording levels (peaks -12…-6 dBFS) SR-ACTIVE is essentially transparent. Hot input plus strong boosts gradually adds a natural, asymmetric "9 V preamp working hard" saturation. Lower the input for a cleaner sound.

**Presets:** Default, Studio Clean, Vintage Warm, Classic Slap, Modern Slap, Finger Style, Pick Attack, Deep Bass, Low Tuning, Mix Ready. Presets store only VOLUME/BASS/TREBLE. A trailing "*" means the knobs were changed after loading. The disk button saves a user preset.

**Window size:** drag the bottom-right corner (75–200 %, HiDPI-sharp).

SR-ACTIVE is an original SR-AUDIO design. It is not an official reproduction of, or affiliated with, any other manufacturer's product.
