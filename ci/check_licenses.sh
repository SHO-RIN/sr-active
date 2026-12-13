#!/usr/bin/env bash
# Verifies the third-party licence texts that every package must contain, and optionally copies them.
#   ci/check_licenses.sh                 check only
#   ci/check_licenses.sh <dest-dir>      check, then copy LICENSE.md, docs/EULA.txt, THIRD_PARTY_NOTICES.md and licenses/ into <dest-dir>
# Fails (exit 1) if a file is missing or empty, if the font licences differ from Resources/fonts, or if the
# VST3 SDK licence differs from the one bundled with the fetched JUCE (when a JUCE checkout is found).
set -euo pipefail
cd "$(dirname "$0")/.."
fail() { echo "LICENSE CHECK: FAIL - $*" >&2; exit 1; }
# Compare ignoring CR, so a CRLF checkout (Windows git with core.autocrlf=true) still matches the LF originals.
same() { cmp -s <(tr -d '\r' < "$1") <(tr -d '\r' < "$2"); }
req=(LICENSE.md docs/EULA.txt THIRD_PARTY_NOTICES.md licenses/README.txt licenses/JUCE_SOURCES.txt licenses/Michroma_OFL.txt licenses/Rajdhani_OFL.txt)
while read -r dst src; do [ -n "$dst" ] && req+=("licenses/$dst"); done < licenses/JUCE_SOURCES.txt
for f in "${req[@]}"; do [ -s "$f" ] || fail "missing or empty: $f"; done
same licenses/Michroma_OFL.txt Resources/fonts/michroma_OFL.txt || fail "licenses/Michroma_OFL.txt differs from Resources/fonts"
same licenses/Rajdhani_OFL.txt Resources/fonts/rajdhani_OFL.txt || fail "licenses/Rajdhani_OFL.txt differs from Resources/fonts"
for f in licenses/Michroma_OFL.txt licenses/Rajdhani_OFL.txt; do
  grep -q '^Copyright' "$f" || fail "$f has no copyright notice"
  grep -q 'SIL OPEN FONT LICENSE Version 1.1' "$f" || fail "$f has no full OFL text"
done
grep -q 'MIT License' licenses/VST3_SDK_LICENSE.txt || fail "VST3 SDK licence text is not MIT"
grep -q 'Apache License' licenses/AudioUnitSDK_LICENSE.txt || fail "AudioUnitSDK licence text is not Apache 2.0"
juce=""
for d in "${SR_JUCE_PATH:-}" .fc/juce-src build/release/_deps/juce-src build/_deps/juce-src; do
  [ -n "$d" ] && [ -d "$d/modules" ] && { juce="$d"; break; }
done
n=0
if [ -n "$juce" ]; then
  while read -r dst src; do
    [ -n "$dst" ] || continue
    [ -f "$juce/$src" ] || fail "JUCE no longer has $src (JUCE updated? review the third-party list)"
    same "$juce/$src" "licenses/$dst" || fail "licenses/$dst differs from the JUCE copy ($src)"
    n=$((n + 1))
  done < licenses/JUCE_SOURCES.txt
fi
if [ $# -ge 1 ]; then
  mkdir -p "$1/licenses"
  cp LICENSE.md docs/EULA.txt THIRD_PARTY_NOTICES.md "$1/"
  cp licenses/*.txt "$1/licenses/"
fi
echo "LICENSE CHECK: OK${juce:+ ($n third-party licence files match the JUCE copy in $juce)}"
