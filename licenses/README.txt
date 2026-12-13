Third-party licence texts shipped with SR-ACTIVE (the Windows installer, the zips and the macOS pkg all
contain this folder). See THIRD_PARTY_NOTICES.md for the overview. ci/check_licenses.sh fails the build or
the packaging if a file is missing, or differs from the copy bundled with the fetched JUCE 9.0.5
(the source paths are listed in JUCE_SOURCES.txt).

Fonts (embedded in the plug-in UI)
  Michroma_OFL.txt        Michroma - SIL Open Font License 1.1, (c) 2011 The Michroma Project Authors
  Rajdhani_OFL.txt        Rajdhani - SIL Open Font License 1.1, (c) 2014 Indian Type Foundry

  Source: Google Fonts repository, https://github.com/google/fonts (files ofl/michroma/Michroma-Regular.ttf,
  ofl/rajdhani/Rajdhani-Bold.ttf, ofl/rajdhani/Rajdhani-SemiBold.ttf). The files are byte-identical to that
  repository's main branch as checked on 2026-12-13. They are unmodified.
    michroma_Michroma-Regular.ttf  Version 1.100  SHA256 b62301163788bc5b7f8fcac0b74b184e34e1827e577b499ecb724da065098f87
    rajdhani_Rajdhani-Bold.ttf     Version 1.201  SHA256 691470dd3286a14e9677940d0bf75796179841ba5215cbda1a2c8910a3226afd
    rajdhani_Rajdhani-SemiBold.ttf Version 1.201  SHA256 94bbd25a18ca665999feb05a537de9fd2b860dcfb78bbe9ca00270825bf235da

Plug-in SDKs (bundled with JUCE 9.0.5)
  VST3_SDK_LICENSE.txt      Steinberg VST3 SDK 3.8.0 - MIT License, (c) 2025 Steinberg Media Technologies GmbH
  AudioUnitSDK_LICENSE.txt  Apple AudioUnitSDK 1.1.0 (macOS Audio Unit only) - Apache License 2.0,
                            (c) 2000-2021 Apple Inc. (no NOTICE file is distributed with it)

Libraries compiled into the plug-in by JUCE 9.0.5 (juce_graphics / juce_core)
  HarfBuzz_COPYING.txt      HarfBuzz 15.0.0 - "Old MIT" licence (MIT-Modern-Variant), (c) Google, Inc. and others
  SheenBidi_LICENSE.txt     SheenBidi 2.9.0 - Apache License 2.0, (c) 2014-2025 Muhammad Tayyab Akram
  LunaSVG_LICENSE.txt       LunaSVG 3.5.0 - MIT License, (c) 2020-2025 Samuel Ugochukwu
  PlutoVG_LICENSE.txt       PlutoVG 1.3.2 - MIT License, (c) 2020-2025 Samuel Ugochukwu
  libpng_LICENSE.txt        libpng 1.6.58 - PNG Reference Library License v2, (c) 1995-2026 The PNG Reference Library Authors
  IJG_libjpeg_README.txt    IJG libjpeg 10 - IJG licence (see LEGAL ISSUES in the file), (c) 1991-2026 Thomas G. Lane,
                            Guido Vollbeding. This software is based in part on the work of the Independent JPEG Group.
  libwebp_COPYING.txt       libwebp 1.6.0 - BSD 3-Clause, (c) 2010 Google Inc.  (+ libwebp_PATENTS.txt)
  zlib_LICENSE.txt          zlib 1.3.2 - zlib License, (c) 1995-2026 Jean-loup Gailly and Mark Adler

VST is a registered trademark of Steinberg Media Technologies GmbH.
