#!/bin/bash
set -euo pipefail

if [[ $(uname -s) != Darwin || $(uname -m) != arm64 ]]; then
    echo "Build the installer on an Apple Silicon Mac." >&2
    exit 1
fi

here=$(cd "$(dirname "$0")" && pwd)
build=$(cd "${1:-build}" && pwd)
output=${2:-dist}
version=$(sed -n 's/^CMAKE_PROJECT_VERSION:STATIC=//p' "$build/CMakeCache.txt")
if [[ ! $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo "Missing project version in $build/CMakeCache.txt" >&2
    exit 1
fi

work=$(mktemp -d "${TMPDIR:-/tmp}/tonecoil.XXXXXXXX")
trap 'rm -rf "$work"' EXIT
root="$work/root"
plugins=Library/Audio/Plug-Ins
support="Library/Application Support/ToneCoil"
standalone=Applications/ToneCoil.app
vst="$plugins/VST3/ToneCoil.vst3"
au="$plugins/Components/ToneCoil.component"
artifacts="$build/ToneCoil_artefacts/Release"

stage_bundle() {
    local bundle="$root/$2"
    local plist="$bundle/Contents/Info.plist"
    mkdir -p "$(dirname "$bundle")"
    ditto "$artifacts/$1/$(basename "$bundle")" "$bundle"

    local executable binary
    executable=$(/usr/libexec/PlistBuddy -c 'Print CFBundleExecutable' "$plist")
    binary="$bundle/Contents/MacOS/$executable"
    echo "Checking $2"
    test "$(/usr/libexec/PlistBuddy -c 'Print CFBundleShortVersionString' "$plist")" = "$version"
    test "$(lipo -archs "$binary")" = arm64
    xcrun vtool -show-build "$binary" | awk '/minos/ {version=$2} END {exit (version !~ /^13([.]0)?([.]0)?$/)}'
    otool -L "$binary" | awk '
        NR > 1 && $1 !~ /^\/(usr\/lib|System\/Library)\// {
            print "Unexpected runtime dependency:", $1
            invalid = 1
        }
        END { exit invalid }
    '
    # Sign the staged copies only. The package has no Developer ID signature.
    codesign --force --sign - --timestamp=none "$bundle"
    codesign --verify --deep --strict "$bundle"
}

stage_bundle Standalone "$standalone"
stage_bundle VST3 "$vst"
stage_bundle AU "$au"
test -n "$(/usr/libexec/PlistBuddy -c 'Print NSMicrophoneUsageDescription' "$root/$standalone/Contents/Info.plist")"
python3 "$here/../notices.py" --build-dir "$build" --output-dir "$root/$support"

# Updates belong in the system folders even if a copy exists in Downloads.
components="$work/components.plist"
pkgbuild --analyze --root "$root" "$components"
python3 - "$components" <<'PY'
from pathlib import Path
import plistlib
import sys

path = Path(sys.argv[1])
bundles = plistlib.loads(path.read_bytes())
for bundle in bundles:
    bundle["BundleIsRelocatable"] = False
    bundle["BundleOverwriteAction"] = "upgrade"
path.write_bytes(plistlib.dumps(bundles))
PY

pkgbuild --root "$root" --install-location / --ownership recommended \
    --component-plist "$components" --identifier com.tonecoil.audio.installer \
    --version "$version" "$work/ToneCoil.pkg"
package="ToneCoil-$version-macos-arm64.pkg"
productbuild --distribution "$here/distribution.xml" --package-path "$work" "$work/$package"

# Inspect the actual installer payload without overwriting an installed copy.
pkgutil --expand-full "$work/$package" "$work/check"
payloads=("$work/check/"*.pkg/Payload)
test "${#payloads[@]}" -eq 1
payload=${payloads[0]}
for bundle in "$standalone" "$vst" "$au"; do
    codesign --verify --deep --strict "$payload/$bundle"
    diff -qr "$root/$bundle" "$payload/$bundle"
done
diff -qr "$root/$support" "$payload/$support"
mkdir -p "$output"
mv "$work/$package" "$output/$package"
echo "Created $output/$package"
