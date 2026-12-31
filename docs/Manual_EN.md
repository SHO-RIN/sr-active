# SR-ACTIVE User Manual

**SR-ACTIVE — Vintage Bass Preamp** / SR-AUDIO / v1.0.0

A bass preamp that feels like the active electronics inside your bass — right in your DAW. Three tone knobs (GAIN, BASS, TREBLE) plus VOLUME give you deep lows, sparkling highs and a tidy midrange.

- Free forever, fully featured, no account, no license key, no internet connection required
- Free for commercial music production
- Windows VST3 / macOS VST3 & AU (Apple Silicon & Intel), mono & stereo, 44.1–192 kHz
- Zero latency

## System requirements
| | Windows | macOS |
|---|---|---|
| OS | Windows 10 / 11 (64-bit) | macOS (Apple Silicon / Intel) |
| Format | VST3 | VST3 / AU |
| Host | A DAW that supports VST3 | A DAW that supports VST3 or AU |

- The minimum macOS version in the build settings is 10.13. This is a build setting; it has not been tested on macOS 10.13.
- Tested OS and DAWs:
  - Windows 11 Home (64-bit) + PreSonus Studio One 7.2.3 (VST3)
  - macOS 27.2.1 (Apple Silicon) + Fender Studio Pro 8.1.2 (AU / VST3)
  - Not tested in Logic Pro or GarageBand, or on an Intel Mac (the AU also passes Apple's auval validation).
  - Other OS versions and DAWs have not been tested.

## Installation
- **Windows**: run the installer. The plug-in goes to `C:\Program Files\Common Files\VST3\SR-AUDIO\SR-ACTIVE.vst3`; the manuals and licence texts go to `C:\Program Files\SR-AUDIO\SR-ACTIVE\`.
  - If Windows says "Windows protected your PC": this appears because the installer is not code-signed. Click "More info", then "Run anyway". Only run files downloaded from the official download page.
- **macOS**: run the .pkg. VST3 → `/Library/Audio/Plug-Ins/VST3/SR-ACTIVE.vst3`, AU → `/Library/Audio/Plug-Ins/Components/SR-ACTIVE.component`; the manuals and licence texts go to `/Library/Application Support/SR-AUDIO/SR-ACTIVE/`.
- Rescan plug-ins in your DAW.

### If it does not show up after a rescan
1. Check that VST3 (and AU on macOS) is enabled in your DAW's settings.
2. Check that the files are in the locations above (Windows: `SR-ACTIVE.vst3`; macOS: `SR-ACTIVE.vst3` and `SR-ACTIVE.component`).
3. Restart the DAW and rescan. Some DAWs can rebuild their plug-in list from scratch.

## Uninstalling
- **Windows**: Settings → Apps → Installed apps (Windows 10: Apps & features) → "SR-AUDIO SR-ACTIVE" → Uninstall. This removes the plug-in, the manuals and the licence texts.
- **macOS**: delete these by hand (an administrator password is needed):
  - `/Library/Audio/Plug-Ins/VST3/SR-ACTIVE.vst3`
  - `/Library/Audio/Plug-Ins/Components/SR-ACTIVE.component`
  - `/Library/Application Support/SR-AUDIO/SR-ACTIVE/`
- User presets are kept when you uninstall. Delete the preset folder (see "Presets") if you no longer need them.

## Usage
Insert SR-ACTIVE first on a bass DI/line track — before amp simulators or compressors — just like an onboard preamp.

### Knobs (left to right, as on screen)
| Knob | Range | What it does |
|---|---|---|
| **GAIN** | -12 … +12 dB | Level into the preamp: more = denser, thicker saturation. About half of the added level is taken back automatically (a rough guide: +12 dB ≈ +5–6 dB louder; it depends on the input). At 0 dB, GAIN adds or removes nothing (the preamp voicing is still active) |
| **VOLUME** | -∞ … +12 dB | Preamp output. 12 o'clock = 0 dB, fully left = mute |
| **BASS** | ±19.2 dB at 50 Hz | Low-end weight. Lifts or cuts the whole 80–250 Hz region, so small moves are clearly audible |
| **TREBLE** | ±20.8 dB at 6 kHz | Definition and attack for slap and pick playing; works from about 1.5 kHz up |

**INPUT and OUTPUT** (bottom left and right):

| Knob | Range | What it does |
|---|---|---|
| **INPUT** | -24 … +24 dB | Level coming into SR-ACTIVE. Use it to match quiet or hot recordings. It sits before GAIN, so turning it up also adds drive |
| **OUTPUT** | -24 … +24 dB | Level leaving SR-ACTIVE, to set what the next plug-in receives |

Both are 0 dB at 12 o'clock. They are global trims: switching presets does not change them (presets store GAIN, VOLUME, BASS and TREBLE), but your DAW project saves them. In BYPASS they are skipped too and the input passes untouched.

- SR-ACTIVE has a voicing you hear as soon as you insert it. With the knobs at 12 o'clock the lows (about +4 dB around 50 Hz) and highs (about +3 dB around 6 kHz) are lifted, the area around 500 Hz is cut (about -10 dB), and harmonics add thickness. BASS and TREBLE add to or take away from this sound.
- The knob values (0 dB and so on) are changes from this base sound.
- The BASS and TREBLE knobs use a centre-weighted curve (e.g. BASS about +5.7 dB at 60 % and +12.5 dB at 75 % rotation). The value box shows the effective dB.

### Controls
- **Double-click** a knob: reset
- **Ctrl (Mac: Cmd) + drag**: fine adjustment
- **Double-click a value box**: type a value (`4.5`, `-3`; `-inf` to mute VOLUME)
- **BYPASS**: passes the dry signal, click-free
- **IN** LED (next to INPUT): input level after INPUT. Green = signal (-40 dBFS and up), yellow = a solid level (-12 dBFS and up), red = peaks close to full scale (-3 dBFS and up). In BYPASS it shows the input before INPUT
- **OUT** LED (next to OUTPUT): final output level, same green and yellow points as IN. Red = peaks close to full scale (-3 dBFS and up) or the output soft ceiling is working. If it stays red, lower OUTPUT or VOLUME
- **Soft ceiling**: holds the processed (wet) signal below -0.1 dBFS. It does nothing below -1.5 dBFS and catches anything above that smoothly instead of hard clipping. It is not applied to the dry signal in BYPASS. During the 20 ms BYPASS crossfade the dry signal is mixed in, so if the dry signal is above -0.1 dBFS, the output can briefly go above -0.1 dBFS

### Input level & saturation
Even at normal recording levels (peaks -12…-6 dBFS) and with the knobs at 12 o'clock, SR-ACTIVE adds clear harmonic density. Hot input plus strong BASS boosts adds more of a natural, asymmetric "9 V preamp working hard" saturation. Turn GAIN or INPUT down for a cleaner sound, up for more density. As a guide, a level where hard notes flash the IN LED yellow, with an occasional red, gives a solid drive.

### Presets
Default, Studio Clean, Vintage Warm, Classic Slap, Modern Slap, Finger Style, Pick Attack, Deep Bass, Low Tuning, Mix Ready, Cut Default, Cut Finger, Cut Pick, Cut Slap.
Presets store GAIN, VOLUME, BASS and TREBLE (the four Cut presets use GAIN +2 to +3 dB, the others 0 dB). The Cut presets lift the upper mids and add a little GAIN so the bass stands out in a band mix: everyday, fingerstyle, pick and slap. A trailing "*" means the current knob values differ from the preset (it disappears when you set them back).
The disk button saves the current settings as a user preset (Windows: `%APPDATA%\SR-AUDIO\SR-ACTIVE\Presets`, macOS: `~/Library/SR-AUDIO/SR-ACTIVE/Presets`).

### Window size
Drag the bottom-right corner (75–200 %, HiDPI-sharp).

## Support & bug reports
- Download page: [fill in: store product page URL]
- Bug reports: the "Bug report" form in GitHub Issues (https://github.com/SHO-RIN/sr-active/issues). Please do not post personal information such as your e-mail address.

## Notes
SR-ACTIVE is SR-AUDIO's own DSP design. No other company's source code, schematics or images are used. Open-source components such as JUCE are listed in the bundled THIRD_PARTY_NOTICES.md and the licenses folder. The terms of use are in the bundled EULA.txt (End User License Agreement).

This product is independently developed by SR-AUDIO and is not affiliated with, endorsed by, or sponsored by Bartolini, Inc. All third-party trademarks belong to their respective owners.
