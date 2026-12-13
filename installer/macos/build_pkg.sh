#!/usr/bin/env bash
# SR-ACTIVE — macOS installer (.pkg) for VST3 + AU (universal arm64/x86_64).
# Requires: Developer ID Application + Developer ID Installer certificates and a notarytool profile.
# Usage: SIGN_APP="Developer ID Application: ..." SIGN_PKG="Developer ID Installer: ..." NOTARY_PROFILE=sr-notary ./build_pkg.sh 1.0.0
set -euo pipefail
VERSION="${1:?version}"
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
ART="$ROOT/build/release/SR_ACTIVE_artefacts/Release"
WORK="$(mktemp -d)"
"$ROOT/ci/check_licenses.sh"     # fails if a third-party licence text is missing
mkdir -p "$WORK/vst3/Library/Audio/Plug-Ins/VST3" "$WORK/au/Library/Audio/Plug-Ins/Components"
cp -R "$ART/VST3/SR-ACTIVE.vst3" "$WORK/vst3/Library/Audio/Plug-Ins/VST3/"
cp -R "$ART/AU/SR-ACTIVE.component" "$WORK/au/Library/Audio/Plug-Ins/Components/"
for b in "$WORK/vst3/Library/Audio/Plug-Ins/VST3/SR-ACTIVE.vst3" "$WORK/au/Library/Audio/Plug-Ins/Components/SR-ACTIVE.component"; do
  codesign --force --deep --options runtime --timestamp --sign "$SIGN_APP" "$b"
done
# Licence texts go into both component packages (either may be deselected).
for r in vst3 au; do
  "$ROOT/ci/check_licenses.sh" "$WORK/$r/Library/Application Support/SR-AUDIO/SR-ACTIVE"
  cp "$ROOT/docs/Manual_JA.md" "$ROOT/docs/Manual_EN.md" "$WORK/$r/Library/Application Support/SR-AUDIO/SR-ACTIVE/"   # manuals (JA / EN)
done
pkgbuild --root "$WORK/vst3" --identifier com.sr-audio.sr-active.vst3 --version "$VERSION" --install-location / "$WORK/vst3.pkg"
pkgbuild --root "$WORK/au"   --identifier com.sr-audio.sr-active.au   --version "$VERSION" --install-location / "$WORK/au.pkg"
cat > "$WORK/dist.xml" <<XML
<?xml version="1.0" encoding="utf-8"?>
<installer-gui-script minSpecVersion="2">
  <title>SR-ACTIVE ${VERSION}</title>
  <license file="EULA_DRAFT.txt"/>
  <options customize="allow" require-scripts="false" hostArchitectures="arm64,x86_64"/>
  <choices-outline><line choice="vst3"/><line choice="au"/></choices-outline>
  <choice id="vst3" title="VST3"><pkg-ref id="com.sr-audio.sr-active.vst3"/></choice>
  <choice id="au" title="Audio Unit"><pkg-ref id="com.sr-audio.sr-active.au"/></choice>
  <pkg-ref id="com.sr-audio.sr-active.vst3">vst3.pkg</pkg-ref>
  <pkg-ref id="com.sr-audio.sr-active.au">au.pkg</pkg-ref>
</installer-gui-script>
XML
mkdir -p "$WORK/res" && cp "$ROOT/docs/EULA_DRAFT.txt" "$WORK/res/"
productbuild --distribution "$WORK/dist.xml" --package-path "$WORK" --resources "$WORK/res" \
  --sign "$SIGN_PKG" "$ROOT/build/SR-ACTIVE_${VERSION}_macOS.pkg"
xcrun notarytool submit "$ROOT/build/SR-ACTIVE_${VERSION}_macOS.pkg" --keychain-profile "$NOTARY_PROFILE" --wait
xcrun stapler staple "$ROOT/build/SR-ACTIVE_${VERSION}_macOS.pkg"
echo "built: build/SR-ACTIVE_${VERSION}_macOS.pkg"
