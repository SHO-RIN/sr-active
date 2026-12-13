# Third-party notices — SR-ACTIVE

| Component | License | Notes |
|---|---|---|
| JUCE 9.0.5 (d60b7a7) | JUCE licence (commercial tiers) or AGPLv3 | The SR-ACTIVE source is public but "All rights reserved" (LICENSE.md). Which JUCE licence SR-AUDIO uses (a JUCE tier, or AGPLv3 for SR-ACTIVE's own code as well) is **pending the owner's decision and confirmation with JUCE** (EULA: one licence type across all products). Must be settled before the first public release. |
| VST3 SDK (bundled in JUCE 9.0.5) | MIT License, © 2025 Steinberg Media Technologies GmbH (checked in JUCE 9.0.5's `VST3_SDK/LICENSE.txt`) | Full text: licenses/VST3_SDK_LICENSE.txt. "VST" is a trademark of Steinberg Media Technologies GmbH. Use the VST3 logo only per Steinberg's usage guidelines. |
| Apple AudioUnitSDK (bundled in JUCE 9.0.5; macOS Audio Unit only) | Apache License 2.0, © 2000-2021 Apple Inc. (checked in JUCE 9.0.5's `AU/AudioUnitSDK/LICENSE.txt`; JUCE made small changes, listed in its `JUCE_UPSTREAM.txt`) | Full text: licenses/AudioUnitSDK_LICENSE.txt |
| Michroma font | SIL Open Font License 1.1, © 2011 The Michroma Project Authors | Full text: licenses/Michroma_OFL.txt |
| Rajdhani font | SIL Open Font License 1.1, © 2014 Indian Type Foundry | Full text: licenses/Rajdhani_OFL.txt |

No other third-party code is used. No code, firmware, schematics, names or artwork of any other manufacturer is included.

The Windows installer, the zips and the macOS pkg all contain LICENSE.md, this file and the `licenses/` folder. The packaging step fails if any of them is missing (`ci/check_licenses.sh`).
