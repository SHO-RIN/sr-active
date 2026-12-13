Third-party licence texts shipped with SR-ACTIVE (installer, zip and pkg all contain this folder).

  Michroma_OFL.txt       Michroma font  - SIL Open Font License 1.1 (copyright notice + full licence text)
  Rajdhani_OFL.txt       Rajdhani font  - SIL Open Font License 1.1 (copyright notice + full licence text)
  VST3_SDK_LICENSE.txt   Steinberg VST3 SDK, as bundled with JUCE 9.0.5 - MIT License
  AudioUnitSDK_LICENSE.txt  Apple AudioUnitSDK (used by the macOS Audio Unit), as bundled with JUCE 9.0.5 -
                         Apache License 2.0, (c) 2000-2021 Apple Inc. (no NOTICE file is distributed with it)

VST is a registered trademark of Steinberg Media Technologies GmbH.
See THIRD_PARTY_NOTICES.md for the full list. The font files are identical to Resources/fonts/*_OFL.txt;
ci/check_licenses.sh fails the build if any of these files is missing or out of sync.
