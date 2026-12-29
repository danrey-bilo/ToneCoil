"""Build the portable Studio processors outside the source and shipping catalogs."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import runpy
import shutil
import subprocess

from check_catalog import COLLECTIONS, read_index

CABINETS = {
    "california-drive": ("california-tweed-112", "road-king-212", "rectifier-traditional-412",
                         "road-king-vintage-412"),
    "crimson-flight": ("satch-60", "satch-green", "v3m-212"),
    "metal-pedals": (),
    "iron-horizon": ("hiwatt-cab", "mesa-cab"),
    "sunset-drive": ("mark-iii", "super-sonic"),
    "velvet-room": ("jazz-combo",),
    "tweed-custom": ("champ", "deluxe", "pro", "twin"),
}
# These six pedals have no cabinet and retain their original processor format.
UNCHANGED = frozenset(("eq", "chorus", "delay", "digital", "flanger", "tremolo"))


def devices():
    banks = {p.name for p in COLLECTIONS.iterdir() if (p / "modules/index.json").is_file()}
    if banks != CABINETS.keys():
        raise ValueError(f"Update the Studio bank list for {banks ^ CABINETS.keys()}")
    catalog = {}
    seen = set()
    for name in CABINETS:
        slugs = [m["slug"] for m in read_index(COLLECTIONS / name / "modules")]
        if len(set(slugs)) != len(slugs) or seen.intersection(slugs):
            raise ValueError(f"Ambiguous processor slug in {name}")
        seen.update(slugs)
        if set(CABINETS[name]) - set(slugs):
            raise ValueError(f"Unknown cabinet in {name}")
        catalog[name] = slugs
    if set(catalog["tweed-custom"]) - set(CABINETS["tweed-custom"]) != UNCHANGED:
        raise ValueError("Check the list of unchanged Tweed pedals")
    return catalog


def output_path(path):
    path = path.resolve()
    if path.is_relative_to(COLLECTIONS) or COLLECTIONS.is_relative_to(path):
        raise ValueError("Choose a dedicated build directory outside the collections")
    return path


def cmake_build(bank, target_dir, requested, sdk, jobs, ninja):
    source = COLLECTIONS / bank / "dsp"
    if (source / "build.py").is_file():
        source /= "cabs"
    selected = ["cab-" + s if bank == "tweed-custom" and s in CABINETS[bank] else s
                for s in requested]
    toolchain = sdk / "share/cmake/wasi-sdk-p1.cmake"
    configure = ["cmake", "-S", source, "-B", target_dir, "-G", "Ninja",
                 "-DCMAKE_BUILD_TYPE=Release", f"-DCMAKE_TOOLCHAIN_FILE={toolchain.as_posix()}"]
    if ninja:
        configure.append(f"-DCMAKE_MAKE_PROGRAM={Path(ninja).resolve().as_posix()}")
    subprocess.run(configure, check=True)
    subprocess.run(["cmake", "--build", target_dir, "--parallel", str(jobs),
                    "--target", *selected], check=True)


def circuits(bank, target_dir, requested, sdk, jobs):
    # Reuse the collection's generators and compiler flags without invoking its release verifier.
    api = runpy.run_path(str(COLLECTIONS / bank / "dsp/build.py"))
    amps = json.loads((api["AMPS"] / "targets.json").read_text(encoding="utf-8"))
    compiler = sdk / "bin/wasm32-wasip1-clang++"
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        tasks = {}
        for item in amps:
            slug = item["slug"]
            if slug in requested:
                args = (compiler, target_dir, item) if bank == "crimson-flight" else (item, sdk, target_dir)
                tasks[slug] = pool.submit(api["amplifier"], *args)
        for slug in api.get("PEDAL_NAMES", ()):
            if slug in requested:
                tasks[slug] = pool.submit(api["pedal"], compiler, target_dir, slug)
        if "shimmer" in requested:
            tasks["shimmer"] = pool.submit(api["reverb"], sdk, target_dir)
        if tasks.keys() != set(requested):
            raise ValueError(f"Unresolved circuit targets in {bank}")
        for task in tasks.values():
            task.result()


def build(output, sdk, jobs, ninja=None, selected=()):
    output = output_path(output)
    if jobs < 1:
        raise ValueError("Choose at least one build job")
    if not sdk or not (sdk / "share/cmake/wasi-sdk-p1.cmake").is_file():
        raise ValueError("Provide WASI SDK 34 via --sdk or WASI_SDK_PATH")
    catalog = devices()
    missing = set(selected).difference(*catalog.values())
    if missing:
        raise ValueError(f"Unknown processors {sorted(missing)}")
    wasm = output / "wasm"
    wasm.mkdir(exist_ok=True, parents=True)
    for bank, names in catalog.items():
        required = [s for s in names if not selected or s in selected]
        if not required:
            continue
        target_dir = output / "targets" / bank
        target_dir.mkdir(parents=True, exist_ok=True)
        has_circuits = (COLLECTIONS / bank / "dsp/build.py").is_file()
        targets = [s for s in required if not has_circuits or s in CABINETS[bank]]
        other = [s for s in required if s not in targets]
        if targets:
            cmake_build(bank, target_dir, targets, sdk.resolve(), jobs, ninja)
        if other:
            circuits(bank, target_dir, other, sdk.resolve(), jobs)
        for slug in required:
            path = target_dir / (slug + ".wasm")
            data = path.read_bytes()
            if not data.startswith(b"\0asm") or (slug not in UNCHANGED and b"tc_suspend" not in data):
                raise ValueError(f"Invalid or stale processor for {slug}")
            if slug in CABINETS[bank] and not all(k in data for k in (b"mic.a.db", b"mic.b.db")):
                raise ValueError(f"Missing microphone levels for {slug}")
            dest = wasm / path.name
            if not dest.exists() or dest.read_bytes() != data:
                shutil.copyfile(path, dest)
            print(slug, len(data), flush=True)


def options(parser):
    parser.add_argument("--sdk", type=Path, default=os.environ.get("WASI_SDK_PATH"))
    parser.add_argument("--ninja", type=Path, help="Ninja executable when it is outside PATH")
    parser.add_argument("--jobs", type=int, default=3)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    options(parser)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("devices", nargs="*", help="Optional device slugs to rebuild")
    args = parser.parse_args()
    build(args.output, args.sdk, args.jobs, args.ninja, args.devices)


if __name__ == "__main__":
    main()
