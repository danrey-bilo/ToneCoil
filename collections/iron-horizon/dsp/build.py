"""Build the seven Iron Horizon processors with WASI SDK 34."""

import argparse
import hashlib
import json
import os
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent
AMPS = ROOT / "amps"
SHARED = ROOT / "cabs"
WASM_FLAGS = [
    "-std=c++20", "-O3", "-fwasm-exceptions", "-mllvm", "-wasm-use-legacy-eh=false",
    "-ffp-contract=off", "-fno-fast-math", "-msimd128", "-mexec-model=reactor",
    "-Wl,--export-memory,--strip-all,--max-memory=268435456,-z,stack-size=1048576",
]


def describe(item):
    source = AMPS / item["slug"] / "parameters.json"
    parameters = json.loads(source.read_text(encoding="utf-8"))
    lines = [f'#include "{item["header"]}"', f'using Circuit = reyfx::{item["model"]};',
             f'static constexpr const char* effectId = "{item["id"]}";',
             f'static constexpr bool pairedAt96k = {json.dumps(item.get("pairedAt96k", False))};']
    controls, choices, floats, enums = [], [], [], []
    for key, spec in parameters.items():
        name = spec["label"]
        lo, hi = spec["range"]
        start = spec["default"]
        index = spec["index"]
        if spec["type"] == "choice":
            labels = ", ".join(json.dumps(s) for s in spec["choices"])
            lines.append(f'static constexpr const char* labels{index}[] = {{{labels}}};')
            choices.append(f'{{"{key}", "{name}", {len(spec["choices"])}, {start}, labels{index}}}')
            enums.append(str(index))
        else:
            controls.append(f'{{"{key}", "{name}", "", {lo}, {hi}, 0, {start}}}')
            floats.append(str(index))
    for name, kind, entries in [("controlSpecs", "tonecoil_control_spec_v1", controls),
                                ("choiceSpecs", "tonecoil_choice_spec_v1", choices),
                                ("controlMap", "unsigned", floats), ("choiceMap", "unsigned", enums)]:
        lines.append(f'static constexpr std::array<{kind}, {len(entries)}> {name} {{{{')
        lines.append(",\n".join(entries))
        lines.append("}};")
    return "\n".join(lines) + "\n"


def amplifier(item, sdk, destination):
    slug = item["slug"]
    output = destination / ("amp-" + slug)
    output.mkdir(parents=True, exist_ok=True)
    (output / "Circuit.inc").write_text(describe(item), encoding="utf-8")
    bank = AMPS / slug / "banks.bin"
    assembly = output / "banks.s"
    assembly.write_text('.section .rodata.ampBank,"",@\n.globl ampBank\n.p2align 4\n'
                        f'ampBank:\n.incbin "{bank.as_posix()}"\n.size ampBank, {bank.stat().st_size}\n',
                        encoding="utf-8")
    command = [sdk / "bin/wasm32-wasip1-clang++", *WASM_FLAGS, "-Wno-parentheses-equality"]
    for directory in [ROOT.parents[2] / "include", output, AMPS, AMPS / slug, SHARED, SHARED / "amp", SHARED / "dsp"]:
        command.extend(["-I", directory])
    command.extend([AMPS / "Amp.cpp", assembly])
    if slug == "vh4":
        command.append(SHARED / "dsp/MklFftExact.cpp")
    subprocess.run([*command, "-lunwind", "-o", destination / (slug + ".wasm")], check=True)


def reverb(sdk, destination):
    subprocess.run([
        sdk / "bin/clang++", *WASM_FLAGS, "-fno-strict-aliasing", "-I", ROOT.parents[2] / "include", "-I", SHARED,
        ROOT / "shimmer/Module.cpp", "-lunwind", "-o", destination / "shimmer.wasm",
    ], check=True)


def cabinets(sdk, destination):
    build = destination / "cabinets"
    toolchain = sdk / "share/cmake/wasi-sdk-p1.cmake"
    subprocess.run([
        "cmake", "-S", SHARED, "-B", build, "-G", "Ninja",
        f"-DCMAKE_TOOLCHAIN_FILE={toolchain.as_posix()}",
        f"-DCMAKE_RUNTIME_OUTPUT_DIRECTORY={destination.as_posix()}",
        "-DCMAKE_BUILD_TYPE=Release",
    ], check=True)
    subprocess.run(["cmake", "--build", build, "--parallel", "3"], check=True)


def verify(destination, slugs):
    manifest = ROOT.parents[2] / "tools/studio_processors.json"
    expected = json.loads(manifest.read_bytes())
    changed = [slug for slug in slugs if
               hashlib.sha256((destination / (slug + ".wasm")).read_bytes()).hexdigest() != expected[slug]]
    if changed:
        raise SystemExit("Different WebAssembly bytes for " + ", ".join(changed))
    print(f"All {len(slugs)} processors match the Studio reference.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sdk", type=Path, default=os.environ.get("WASI_SDK_PATH"))
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--verify", action="store_true", help="Check the reviewed Studio WebAssembly hashes")
    args = parser.parse_args()
    if not args.sdk:
        parser.error("Provide --sdk or set WASI_SDK_PATH")

    sdk = args.sdk.resolve()
    destination = args.output.resolve()
    destination.mkdir(parents=True, exist_ok=True)
    targets = json.loads((AMPS / "targets.json").read_text(encoding="utf-8"))
    with ThreadPoolExecutor(max_workers=3) as executor:
        jobs = [executor.submit(amplifier, item, sdk, destination) for item in targets]
        jobs.append(executor.submit(reverb, sdk, destination))
        for job in jobs:
            job.result()
    cabinets(sdk, destination)
    if args.verify:
        verify(destination, [item["slug"] for item in targets] + ["shimmer", "hiwatt-cab", "mesa-cab"])


if __name__ == "__main__":
    main()
