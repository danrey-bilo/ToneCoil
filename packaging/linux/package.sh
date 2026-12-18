#!/usr/bin/env bash
# Package the release build from a native x86-64 Ubuntu runner.
set -euo pipefail

if [[ $# != 2 ]]; then
    echo "Usage: bash packaging/linux/package.sh BUILD_DIR OUTPUT_DIR" >&2
    exit 2
fi

root=$(cd "$(dirname "$0")/../.." && pwd)
build=$(realpath "$1")
mkdir -p "$2"
out=$(realpath "$2")
version=$(sed -n 's/^CMAKE_PROJECT_VERSION:STATIC=//p' "$build/CMakeCache.txt")
if [[ ! $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ || $(dpkg --print-architecture) != amd64 ]]; then
    echo "Expected a versioned amd64 build." >&2
    exit 1
fi

release="$build/ToneCoil_artefacts/Release"
bundle=ToneCoil.vst3
binary=Contents/x86_64-linux/ToneCoil.so
stage=$(mktemp -d)
trap 'rm -rf -- "$stage"' EXIT

pkg="$stage/tonecoil"
app="$pkg/usr/bin/tonecoil"
plugin="$pkg/usr/lib/vst3/$bundle"
docs="$pkg/usr/share/doc/tonecoil"
desktop="$pkg/usr/share/applications/com.tonecoil.audio.desktop"

install -Dm755 "$release/Standalone/ToneCoil" "$app"
install -Dm755 "$release/VST3/$bundle/$binary" "$plugin/$binary"
manifest=Contents/Resources/moduleinfo.json
install -Dm644 "$release/VST3/$bundle/$manifest" "$plugin/$manifest"
install -Dm644 "$root/Config/ToneCoilIcon.png" "$pkg/usr/share/pixmaps/tonecoil.png"
install -Dm644 "$root/packaging/linux/com.tonecoil.audio.desktop" "$desktop"
desktop-file-validate "$desktop"
python3 "$root/packaging/notices.py" --build-dir "$build" --output-dir "$docs"
install -m644 "$docs/LICENSE" "$docs/copyright"
strip --strip-unneeded "$app" "$plugin/$binary"

# Derive linked library versions from both binaries. JUCE loads WebKit and
# several X11 libraries at runtime, so the linker cannot list them for us.
cd "$stage"
mkdir debian
cat >debian/control <<EOF
Source: tonecoil
Section: sound
Priority: optional
Maintainer: Balochi Daniel <tonecoilofficial@gmail.com>

Package: tonecoil
Architecture: amd64
Description: ToneCoil guitar effects
EOF
deps=$(dpkg-shlibdeps -O "$app" "$plugin/$binary")
deps=${deps#shlibs:Depends=}
test -n "$deps"
size=$(du -sk "$pkg" | cut -f1)
mkdir "$pkg/DEBIAN"
cat >"$pkg/DEBIAN/control" <<EOF
Package: tonecoil
Version: $version
Architecture: amd64
Section: sound
Priority: optional
Installed-Size: $size
Maintainer: Balochi Daniel <tonecoilofficial@gmail.com>
Homepage: https://github.com/danrey-bilo/ToneCoil
Depends: $deps, libwebkit2gtk-4.1-0, libx11-6, libxcomposite1, libxcursor1, libxext6, libxi6, libxinerama1, libxrandr2, libxrender1, xdg-utils
Description: ToneCoil guitar effects
 Play guitar through amps, cabinets and pedals in the standalone app
 or on a recording track with the VST3 plug-in.
EOF

dest="$out/ToneCoil-$version-Linux-x86_64.deb"
dpkg-deb --build --root-owner-group "$pkg" "$dest"
dpkg-deb --info "$dest"
dpkg-deb --extract "$dest" unpacked
diff -qr "$pkg/usr" unpacked/usr
test -x unpacked/usr/bin/tonecoil
test -x "unpacked/usr/lib/vst3/$bundle/$binary"
