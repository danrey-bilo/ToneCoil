"""Collect notices from the same dependencies used to build the app."""

import argparse
from collections.abc import Iterator
import json
from pathlib import Path
import re
import shutil
import sys


PROJECT = Path(__file__).resolve().parents[1]
JUCE_NOTICES = {
    "VST3": "juce_audio_processors_headless/format_types/VST3_SDK/LICENSE.txt",
    "FLAC": "juce_audio_formats/codecs/flac/Flac Licence.txt",
    "Ogg": "juce_audio_formats/codecs/ogg/COPYING",
    "Vorbis": "juce_audio_formats/codecs/vorbis/COPYING",
    "Opus": "juce_audio_formats/codecs/opus/opus/COPYING",
    "OpusFile": "juce_audio_formats/codecs/opus/opusfile/COPYING",
    "OpusEnc": "juce_audio_formats/codecs/opus/libopusenc/COPYING",
    "JPEG": "juce_graphics/image_formats/jpglib/README",
    "libpng": "juce_graphics/image_formats/pnglib/LICENSE",
    "libwebp": "juce_graphics/image_formats/libwebp/COPYING",
    "zlib": "juce_core/zip/zlib/LICENSE",
    "HarfBuzz": "juce_graphics/fonts/harfbuzz/COPYING",
    "SheenBidi": "juce_graphics/unicode/sheenbidi/LICENSE",
    "LunaSVG": "juce_graphics/drawables/lunasvg/LICENSE",
    "PlutoVG": "juce_graphics/drawables/lunasvg/plutovg/LICENSE",
    "WebViewInterop": "juce_gui_extra/native/typescript/webview-interop/LICENSE.md",
}


def editor_notices(editor, dest):
    lock = json.loads((editor / "package-lock.json").read_text(encoding="utf-8"))
    for package, record in lock["packages"].items():
        if not package or record.get("dev") or "/@types/" in package:
            continue
        source = (editor / package).resolve()
        if not source.is_relative_to(editor.resolve()) or "\\" in package or ".." in package:
            raise ValueError(f"Unexpected dependency path {package}")
        # The compiler runtime uses the React repository's root license.
        if package == "node_modules/react-compiler-runtime":
            source = editor / "node_modules/react"
        files = [p for p in source.iterdir() if p.is_file()
                 and p.stem.lower() in {"license", "licence", "notice", "copying"}]
        if not files:
            raise FileNotFoundError(f"Missing editor license for {package}")
        name = package.removeprefix("node_modules/").replace("/", "-")
        for path in files:
            label = path.name if len(files) > 1 else "license"
            shutil.copyfile(path, dest / f"{name}-{label}.txt")


def _bundled_licenses() -> Iterator[tuple[Path, str]]:
    yield PROJECT / "src/infrastructure/packages/vendor/monocypher/LICENCE.md", "Monocypher.md"
    art = PROJECT / "collections/tweed-custom/art"
    yield art / "controls-license.txt", "RobotoCondensed.txt"
    yield art / "title-license.txt", "BarlowCondensed.txt"
    for path in sorted(PROJECT.glob("collections/*/dsp/*/zlib/LICENSE")):
        yield path, f"zlib-{path.parents[3].name}.txt"


def collect(build, output):
    cache_text = (build / "CMakeCache.txt").read_text(encoding="utf-8")
    cache = dict(re.findall(r"^(\w+):\w+=(.*)$", cache_text, flags=re.MULTILINE))

    def dependency(name):
        override = cache.get(f"FETCHCONTENT_SOURCE_DIR_{name.upper()}")
        return Path(override) if override else build / "_deps" / f"{name}-src"

    licenses = output / "licenses"
    licenses.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(PROJECT / "LICENSE", output / "LICENSE")
    credits = (PROJECT / "THIRD_PARTY.md").read_text(encoding="utf-8")
    for path, name in _bundled_licenses():
        credits = credits.replace(f"({path.relative_to(PROJECT).as_posix()})", f"(licenses/{name})")
        shutil.copyfile(path, licenses / name)
    credits = credits.replace("[Dependency lock](frontend/package-lock.json) and the license files in each installed package",
                              "[Editor licenses](licenses/editor/)")
    (output / "THIRD_PARTY.md").write_text(credits, encoding="utf-8")

    juce = Path(cache["JUCE_SOURCE_DIR"])
    shutil.copyfile(juce / "LICENSE.md", licenses / "JUCE.md")
    modules = juce / "modules"
    for name, path in JUCE_NOTICES.items():
        shutil.copyfile(modules / path, licenses / f"{name}.txt")

    if sys.platform == "win32":
        sdk = cache.get("TONECOIL_ASIO_SDK_DIR")
        asio = Path(sdk) if sdk else modules / "juce_audio_devices/native/asio"
        shutil.copyfile(asio / "LICENSE.txt", licenses / "ASIO.txt")
        webview = Path(cache["WebView2_root_dir"])
        for name in ("LICENSE", "NOTICE"):
            shutil.copyfile(webview / f"{name}.txt", licenses / f"WebView2-{name}.txt")
    elif sys.platform == "darwin":
        shutil.copyfile(modules / "juce_audio_plugin_client/AU/AudioUnitSDK/LICENSE.txt",
                        licenses / "AudioUnitSDK.txt")

    shutil.copyfile(dependency("wasmtime") / "LICENSE", licenses / "Wasmtime.txt")
    shutil.copyfile(dependency("tonecoil_nam") / "LICENSE", licenses / "NeuralAmpModelerCore.txt")
    shutil.copyfile(PROJECT / "packaging/nlohmann-json.txt", licenses / "nlohmann-json.txt")
    eigen = dependency("tonecoil_eigen")
    for name in ("APACHE", "BSD", "MINPACK", "MPL2", "README"):
        shutil.copyfile(eigen / f"COPYING.{name}", licenses / f"Eigen-{name}.txt")
    speex = dependency("tonecoil_speexdsp")
    shutil.copyfile(speex / "COPYING", licenses / "SpeexDSP.txt")
    source = (speex / "libspeexdsp/resample.c").read_text(encoding="utf-8")
    notice = source[:source.index("*/") + 2]
    (licenses / "SpeexDSP-resampler.txt").write_text(notice + "\n", encoding="utf-8")

    editor = build / "tonecoil-web-assets"
    if cache.get("TONECOIL_WEB_DIST"):
        editor = Path(cache["TONECOIL_WEB_DIST"]).parent
    (licenses / "editor").mkdir(exist_ok=True)
    editor_notices(editor, licenses / "editor")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", type=Path, required=True)
    parser.add_argument("--output-dir", type=Path, required=True)
    args = parser.parse_args()
    collect(args.build_dir.resolve(), args.output_dir.resolve())
