# Third-party notices — SR-ACTIVE

| Component | License | Notes |
|---|---|---|
| JUCE 9.0.5 (d60b7a7) | JUCE licence (commercial tiers) or AGPLv3 | The SR-ACTIVE source is public but "All rights reserved" (LICENSE.md). Which JUCE licence SR-AUDIO uses (a JUCE tier, or AGPLv3 for SR-ACTIVE's own code as well) is **pending the owner's decision and confirmation with JUCE** (EULA: one licence type across all products). Must be settled before the first public release. |
| VST3 SDK (bundled in JUCE 9.0.5) | MIT License, © 2025 Steinberg Media Technologies GmbH (checked in JUCE 9.0.5's `VST3_SDK/LICENSE.txt`) | Full text: licenses/VST3_SDK_LICENSE.txt. "VST" is a trademark of Steinberg Media Technologies GmbH. Use the VST3 logo only per Steinberg's usage guidelines. |
| Apple AudioUnitSDK (bundled in JUCE 9.0.5; macOS Audio Unit only) | Apache License 2.0, © 2000-2021 Apple Inc. (checked in JUCE 9.0.5's `AU/AudioUnitSDK/LICENSE.txt`; JUCE made small changes, listed in its `JUCE_UPSTREAM.txt`) | Full text: licenses/AudioUnitSDK_LICENSE.txt |
| HarfBuzz 15.0.0 (JUCE juce_graphics) | "Old MIT" (MIT-Modern-Variant), © 2010-2022 Google, Inc. and the other holders listed in the file | Full text: licenses/HarfBuzz_COPYING.txt |
| SheenBidi 2.9.0 (JUCE juce_graphics) | Apache License 2.0, © 2014-2025 Muhammad Tayyab Akram | Full text: licenses/SheenBidi_LICENSE.txt (no NOTICE file is distributed with it) |
| LunaSVG 3.5.0 (JUCE juce_graphics) | MIT License, © 2020-2025 Samuel Ugochukwu | Full text: licenses/LunaSVG_LICENSE.txt |
| PlutoVG 1.3.2 (JUCE juce_graphics) | MIT License, © 2020-2025 Samuel Ugochukwu | Full text: licenses/PlutoVG_LICENSE.txt |
| libpng 1.6.58 (JUCE juce_graphics) | PNG Reference Library License v2, © 1995-2026 The PNG Reference Library Authors | Full text: licenses/libpng_LICENSE.txt |
| IJG libjpeg 10 (JUCE juce_graphics) | IJG licence, © 1991-2026 Thomas G. Lane, Guido Vollbeding | This software is based in part on the work of the Independent JPEG Group. Full text: licenses/IJG_libjpeg_README.txt (LEGAL ISSUES) |
| libwebp 1.6.0 (JUCE juce_graphics) | BSD 3-Clause, © 2010 Google Inc. | Full text: licenses/libwebp_COPYING.txt, patent grant: licenses/libwebp_PATENTS.txt |
| zlib 1.3.2 (JUCE juce_core) | zlib License, © 1995-2026 Jean-loup Gailly and Mark Adler | Full text: licenses/zlib_LICENSE.txt |
| Michroma font | SIL Open Font License 1.1, © 2011 The Michroma Project Authors | Full text: licenses/Michroma_OFL.txt |
| Rajdhani font | SIL Open Font License 1.1, © 2014 Indian Type Foundry | Full text: licenses/Rajdhani_OFL.txt |

How this list was made: the components come from JUCE 9.0.5's `JUCE.spdx.json`. The list keeps those that are compiled into the SR-ACTIVE VST3 / AU, as checked in the built Linux VST3's symbol table. The others in that file (FLAC, Ogg/Vorbis, Opus, Box2D, QuickJS, LV2, ASIO, AAX, Oboe and so on) are not in SR-ACTIVE's modules, or are turned off. The licence texts of all the libraries above are shipped, even where a platform uses its own system library instead (for example macOS image loading).

Apart from these open-source components, SR-ACTIVE's code, DSP, UI and artwork are SR-AUDIO's own. No other company's source code, firmware, schematics or images are used. Trademarks mentioned in the technical documents belong to their owners (see the non-affiliation notice in the manuals).

The Windows installer, the zips and the macOS pkg all contain LICENSE.md, this file and the `licenses/` folder. The packaging step fails if any of them is missing (`ci/check_licenses.sh`).
