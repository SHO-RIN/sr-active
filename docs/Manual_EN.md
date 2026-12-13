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
| **GAIN** | -12 … +12 dB | Level into the preamp: more = denser, thicker saturation. About half of the added level is taken back automatically (+12 dB ≈ +5–6 dB louder). 0 dB = the original sound |
| **BASS** | ±19.2 dB at 50 Hz | Low-end weight. Lifts or cuts the whole 80–250 Hz region, so small moves are clearly audible |
| **TREBLE** | ±20.8 dB at 6 kHz | Definition and attack for slap and pick playing; works from about 1.5 kHz up |
| **VOLUME** | -∞ … +12 dB | Output level. 12 o'clock = 0 dB, fully left = mute |

- A fixed internal cut around 500 Hz (not a user control) gives the vintage-active character; boosting BASS and TREBLE produces the classic "smile".
- 12 o'clock is the neutral position (not a perfectly flat response — the mid voicing above is always present).
- The knobs use a centre-weighted curve (e.g. BASS about +5.7 dB at 60 % and +12.5 dB at 75 % rotation). The value box shows the effective dB.

**Controls:** double-click a knob to reset · Ctrl/Cmd-drag for fine adjustment · double-click a value box to type (`4.5`, `-3`, `-inf`) · **BYPASS** passes the dry signal, click-free · **IN** LED = input level (green = signal above -48 dBFS, yellow = hot above -6 dBFS, red = input reached 0 dBFS; also lit in BYPASS) · **OUT** LED = output level (green = signal above -48 dBFS, yellow = hot above -6 dBFS, red = the output soft ceiling is working, a hint to lower VOLUME; in BYPASS it shows the dry output and never turns red). The soft ceiling holds the processed (wet) signal below -0.1 dBFS. It does nothing below -1.5 dBFS and catches anything above that smoothly instead of hard clipping. It is not applied to the dry signal in BYPASS. During the 20 ms BYPASS crossfade, a dry input above 0 dBFS can briefly take the output above -0.1 dBFS.

**Input level & saturation:** even at normal recording levels (peaks -12…-6 dBFS) and with the knobs at 12 o'clock, SR-ACTIVE adds noticeable harmonic density. Hot input plus strong BASS boosts adds more of a natural, asymmetric "9 V preamp working hard" saturation. Turn GAIN down (or lower the input) for a cleaner sound, up for more density. The IN LED shows the input before GAIN.

**Presets:** Default, Studio Clean, Vintage Warm, Classic Slap, Modern Slap, Finger Style, Pick Attack, Deep Bass, Low Tuning, Mix Ready. Presets store GAIN/BASS/TREBLE/VOLUME (factory presets use GAIN 0 dB; user presets saved before GAIN existed load with GAIN 0 dB). A trailing "*" means the knobs were changed after loading. The disk button saves a user preset.

**Window size:** drag the bottom-right corner (75–200 %, HiDPI-sharp).

SR-ACTIVE is SR-AUDIO's own DSP design. No other company's source code, schematics or images are used. Open-source components such as JUCE are listed in the bundled THIRD_PARTY_NOTICES.md and the licenses folder. The terms of use are in the bundled EULA.txt (End User License Agreement).

This product is independently developed by SR-AUDIO and is not affiliated with, endorsed by, or sponsored by Bartolini, Inc. All third-party trademarks belong to their respective owners.
