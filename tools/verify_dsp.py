"""Rebuild each factory processor and compare it with its packaged WebAssembly."""

import argparse
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import zipfile

from check_catalog import COLLECTIONS, read_index


def build(source, output, sdk):
    project = source / "dsp"
    if (project / "build.py").is_file():
        subprocess.run([
            sys.executable, "-B", project / "build.py", "--sdk", sdk, "--output", output
        ], check=True)
        return
    toolchain = sdk / "share/cmake/wasi-sdk-p1.cmake"
    subprocess.run([
        "cmake", "-S", project, "-B", output, "-G", "Ninja",
        "-DCMAKE_BUILD_TYPE=Release", f"-DCMAKE_TOOLCHAIN_FILE={toolchain}"
    ], check=True)
    subprocess.run(["cmake", "--build", output, "--parallel", "3"], check=True)


def verify(collection, output):
    modules = collection / "modules"
    entries = read_index(modules)
    for entry in entries:
        slug = entry["slug"]
        with zipfile.ZipFile(modules / f"{slug}.tcm") as archive:
            packaged = archive.read("payload/module.wasm")
        if (output / f"{slug}.wasm").read_bytes() != packaged:
            raise ValueError(f"{collection.name}/{slug} differs from its packaged processor")
    print(f"{collection.name} matched all {len(entries)} processors.", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sdk", type=Path, default=os.environ.get("WASI_SDK_PATH"))
    args = parser.parse_args()
    if not args.sdk or not (args.sdk / "share/cmake/wasi-sdk-p1.cmake").is_file():
        parser.error("Provide WASI SDK 34 via --sdk or WASI_SDK_PATH")
    collections = sorted(path for path in COLLECTIONS.iterdir() if path.is_dir())
    if not collections:
        parser.error("No factory collections found")
    with tempfile.TemporaryDirectory(prefix="tonecoil-dsp-") as directory:
        for collection in collections:
            output = Path(directory) / collection.name
            build(collection, output, args.sdk.resolve())
            verify(collection, output)


if __name__ == "__main__":
    main()
