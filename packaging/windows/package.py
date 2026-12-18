"""Package the Windows x64 app and VST3 bundle from a CMake Release build."""

import argparse
import csv
import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile


HERE = Path(__file__).resolve().parent
PROJECT = HERE.parents[1]
PLUGIN_FILES = (
    "Contents/x86_64-win/ToneCoil.vst3",
    "Contents/Resources/moduleinfo.json",
    "Plugin.ico",
    "desktop.ini",
)


def find_iscc():
    compiler = shutil.which("ISCC.exe")
    if compiler:
        return Path(compiler)
    for version in (7, 6):
        for folder in ("ProgramFiles", "ProgramFiles(x86)", "LOCALAPPDATA"):
            if folder in os.environ:
                root = Path(os.environ[folder])
                if folder == "LOCALAPPDATA":
                    root /= "Programs"
                candidate = root / f"Inno Setup {version}/ISCC.exe"
                if candidate.is_file():
                    return candidate
    raise FileNotFoundError("Install Inno Setup 6.3 or later, or pass --iscc PATH.")


def check_x64(binary):
    with binary.open("rb") as stream:
        stream.seek(0x3C)
        stream.seek(int.from_bytes(stream.read(4), "little"))
        if stream.read(6) != b"PE\0\0\x64\x86":
            raise ValueError(f"{binary} is not a Windows x64 binary")


def stage(build, payload):
    cmake = (PROJECT / "CMakeLists.txt").read_text(encoding="utf-8")
    version = re.search(r"project\(ToneCoil VERSION (\d+\.\d+\.\d+) ", cmake)[1]
    release = build / "ToneCoil_artefacts/Release"
    app = release / "Standalone/ToneCoil.exe"
    plugin = release / "VST3/ToneCoil.vst3"
    check_x64(app)
    check_x64(plugin / PLUGIN_FILES[0])
    info = (plugin / "Contents/Resources/moduleinfo.json").read_text(encoding="utf-8")
    if set(re.findall(r'"Version"\s*:\s*"([^"]+)"', info)) != {version}:
        raise ValueError(f"VST3 metadata must match ToneCoil {version}")

    # Keep compiler outputs such as import libraries out of both packages.
    payload.mkdir()
    shutil.copyfile(app, payload / app.name)
    for name in PLUGIN_FILES:
        dest = payload / plugin.name / name
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(plugin / name, dest)
    subprocess.run([
        sys.executable, "-B", PROJECT / "packaging/notices.py",
        "--build-dir", build, "--output-dir", payload / "Notices",
    ], check=True)
    return version


def digest(stream):
    result = hashlib.sha256()
    for block in iter(lambda: stream.read(1024 * 1024), b""):
        result.update(block)
    return result.hexdigest()


def package(build, output, iscc):
    output.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output) as temp:
        staging = Path(temp)
        payload = staging / "payload"
        version = stage(build, payload)
        name = f"ToneCoil-{version}-Windows-x64"
        setup = staging / f"{name}-Setup.exe"
        portable = staging / f"{name}-Portable.zip"
        files = sorted(p for p in payload.rglob("*") if p.is_file())
        hashes = {}
        with zipfile.ZipFile(portable, "w", zipfile.ZIP_DEFLATED, compresslevel=6) as archive:
            for file in files:
                member = file.relative_to(payload).as_posix()
                with file.open("rb") as data:
                    hashes[member] = digest(data)
                archive.write(file, member)

        with zipfile.ZipFile(portable) as archive:
            if archive.namelist() != list(hashes):
                raise ValueError("Unexpected portable ZIP contents")
            for member, expected in hashes.items():
                with archive.open(member) as data:
                    if digest(data) != expected:
                        raise ValueError(f"Portable ZIP verification failed for {member}")

        subprocess.run([
            iscc, "/Q", f"/DAppVersion={version}", f"/DPayload={payload}",
            f"/O{staging}", f"/F{setup.stem}", HERE / "ToneCoil.iss",
        ], check=True)
        # Inno Setup can store repeated licenses only once in the payload.
        with (staging / "manifest.tsv").open(encoding="utf-8-sig", newline="") as manifest:
            stored = {row["SHA256Sum"].lower() for row in csv.DictReader(manifest, delimiter="\t")}
        if stored != set(hashes.values()):
            raise ValueError("Installer contents differ from the portable package")

        for file in (setup, portable):
            with file.open("rb") as data:
                print(f"{digest(data)}  {file.name}")
            file.replace(output / file.name)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", type=Path, default=Path("build"))
    parser.add_argument("--output-dir", type=Path, default=Path("dist"))
    parser.add_argument("--iscc", type=Path, help="Path to ISCC.exe")
    args = parser.parse_args()
    package(args.build_dir.resolve(), args.output_dir.resolve(), args.iscc or find_iscc())
