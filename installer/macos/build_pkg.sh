#!/usr/bin/env bash
# SR-ACTIVE — macOS installer (.pkg) for VST3 + AU (universal arm64/x86_64).
# Requires: Developer ID Application + Developer ID Installer certificates and a notarytool profile.
# Usage: SIGN_APP="Developer ID Application: ..." SIGN_PKG="Developer ID Installer: ..." NOTARY_PROFILE=sr-notary ./build_pkg.sh 1.0.0
#   NOTARY_POLL=1: submit without --wait and poll "notarytool info" every minute (NOTARY_TIMEOUT_MIN, default 360;
#   stops early after NOTARY_MAX_UNKNOWN, default 5, failed "info" calls in a row).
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
  <license file="EULA.txt"/>
  <options customize="allow" require-scripts="false" hostArchitectures="arm64,x86_64"/>
  <choices-outline><line choice="vst3"/><line choice="au"/></choices-outline>
  <choice id="vst3" title="VST3"><pkg-ref id="com.sr-audio.sr-active.vst3"/></choice>
  <choice id="au" title="Audio Unit"><pkg-ref id="com.sr-audio.sr-active.au"/></choice>
  <pkg-ref id="com.sr-audio.sr-active.vst3">vst3.pkg</pkg-ref>
  <pkg-ref id="com.sr-audio.sr-active.au">au.pkg</pkg-ref>
</installer-gui-script>
XML
mkdir -p "$WORK/res" && cp "$ROOT/docs/EULA.txt" "$WORK/res/"
productbuild --distribution "$WORK/dist.xml" --package-path "$WORK" --resources "$WORK/res" \
  --sign "$SIGN_PKG" "$ROOT/build/SR-ACTIVE_${VERSION}_macOS.pkg"
PKG="$ROOT/build/SR-ACTIVE_${VERSION}_macOS.pkg"
if [ "${NOTARY_POLL:-0}" = "1" ]; then
  # Submit without --wait (which can hang for hours) and poll "notarytool info" instead.
  # NOTARY_TIMEOUT_MIN (default 360) limits the wait; the submission id is printed so it can be checked by hand.
  xcrun notarytool submit "$PKG" --keychain-profile "$NOTARY_PROFILE" --output-format plist > "$WORK/submit.plist"
  SUB_ID="$(/usr/libexec/PlistBuddy -c 'Print :id' "$WORK/submit.plist")"
  echo "notarization submitted: $SUB_ID"
  deadline=$(( $(date +%s) + 60 * ${NOTARY_TIMEOUT_MIN:-360} ))
  unknown=0
  while :; do
    xcrun notarytool info "$SUB_ID" --keychain-profile "$NOTARY_PROFILE" --output-format plist > "$WORK/info.plist" 2> "$WORK/info.err" || true
    st="$(/usr/libexec/PlistBuddy -c 'Print :status' "$WORK/info.plist" 2>/dev/null || echo unknown)"
    echo "$(date '+%H:%M:%S') notarization status: $st"
    # "notarytool info" failing over and over (network, or a locked keychain) should not wait the whole timeout.
    if [ "$st" = unknown ]; then
      unknown=$((unknown + 1))
      if [ "$unknown" -ge "${NOTARY_MAX_UNKNOWN:-5}" ]; then
        echo "notarytool info failed $unknown times in a row. Last error:" >&2
        cat "$WORK/info.err" >&2
        echo "submission id: $SUB_ID  (check later: xcrun notarytool info $SUB_ID --keychain-profile \"$NOTARY_PROFILE\")" >&2
        exit 1
      fi
    else
      unknown=0
    fi
    case "$st" in
      Accepted) break ;;
      Invalid|Rejected)
        xcrun notarytool log "$SUB_ID" --keychain-profile "$NOTARY_PROFILE" || true
        echo "notarization failed ($st)" >&2; exit 1 ;;
    esac
    [ "$(date +%s)" -lt "$deadline" ] || { echo "notarization still '$st' after ${NOTARY_TIMEOUT_MIN:-360} min; check later: xcrun notarytool info $SUB_ID" >&2; exit 1; }
    sleep 60
  done
else
  xcrun notarytool submit "$PKG" --keychain-profile "$NOTARY_PROFILE" --wait
fi
xcrun stapler staple "$PKG"
xcrun stapler validate "$PKG"
echo "built: build/SR-ACTIVE_${VERSION}_macOS.pkg"
