"""Build the ten Crimson Flight devices with WASI SDK 34 preview 1."""
import argparse
import json
import os
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent
AMPS = ROOT / "amps"
CABS = ROOT / "cabs"
PEDALS = ROOT / "pedals"
PEDAL_NAMES = ("ds-1", "od-1", "ultimate-octave", "tube-driver")


def describe(item):
    source = AMPS / item["slug"] / "parameters.json"
    parameters = json.loads(source.read_text(encoding="utf-8"))
    lines = [f'#include "{item["header"]}"', f'using Circuit = reyfx::{item["model"]};',
             f'static constexpr const char* effectId = "{item["id"]}";',
             f'static constexpr double tailTime = {item.get("tail", 0.0)};']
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
            controls.append(f'{{"{key}", "{name}", "", {lo}, {hi}, 0.001, {start}}}')
            floats.append(str(index))
    for name, kind, entries in [("controlSpecs", "tonecoil_control_spec_v1", controls),
                                ("choiceSpecs", "tonecoil_choice_spec_v1", choices),
                                ("controlMap", "unsigned", floats), ("choiceMap", "unsigned", enums)]:
        lines.append(f'static constexpr std::array<{kind}, {len(entries)}> {name} {{{{')
        lines.append(",\n".join(entries))
        lines.append("}};")
    return "\n".join(lines) + "\n"


def flags(compiler):
    return [compiler, "-I", ROOT.parents[2] / "include", "-std=c++20", "-O3", "-fwasm-exceptions", "-mllvm", "-wasm-use-legacy-eh=false",
            "-ffp-contract=off", "-fno-fast-math", "-msimd128",
            "-mexec-model=reactor", "-Wl,--export-memory,--strip-all,--max-memory=268435456,-z,stack-size=1048576"]


def amplifier(compiler, build, item):
    slug = item["slug"]
    output = build / ("amp-" + slug)
    output.mkdir(parents=True, exist_ok=True)
    (output / "Circuit.inc").write_text(describe(item), encoding="utf-8")
    bank = ROOT / "banks/amps" / (slug + ".bin")
    assembly = output / "banks.s"
    assembly.write_text('.section .rodata.ampBank,"",@\n.globl ampBank\n.p2align 4\n'
                        f'ampBank:\n.incbin "{bank.as_posix()}"\n.size ampBank, {bank.stat().st_size}\n',
                        encoding="utf-8")
    args = flags(compiler) + ["-Wno-parentheses-equality"]
    for directory in [output, AMPS, AMPS / slug, ROOT / "shared", CABS, CABS / "amp", CABS / "dsp"]:
        args += ["-I", directory]
    args += [AMPS / "Amp.cpp", assembly]
    if slug == "v3m":
        spring = bank.with_suffix(".spring")
        size = spring.stat().st_size
        with assembly.open("a", encoding="utf-8") as stream:
            stream.write('.section .rodata.sunset_amp_asset,"",@\n.globl sunset_amp_asset\n.p2align 4\n'
                         f'sunset_amp_asset:\n.incbin "{spring.as_posix()}"\n.size sunset_amp_asset, {size}\n'
                         '.globl sunset_amp_asset_size\n.p2align 2\nsunset_amp_asset_size:\n'
                         f'.int32 {size}\n.size sunset_amp_asset_size, 4\n')
        args.append(CABS / "dsp/MklFftExact.cpp")
    args += ["-lunwind", "-o", build / (slug + ".wasm")]
    subprocess.run(args, check=True)


def pedal(compiler, build, slug):
    args = flags(compiler) + ["-fno-strict-aliasing"]
    for folder in (PEDALS / slug, PEDALS, ROOT / "shared", CABS):
        args += ["-I", folder]
    args += [PEDALS / "Module.cpp", "-lunwind", "-o", build / (slug + ".wasm")]
    subprocess.run(args, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sdk", type=Path, default=os.environ.get("WASI_SDK_PATH"))
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--jobs", type=int, default=3)
    args = parser.parse_args()
    if not args.sdk:
        parser.error("Provide --sdk or set WASI_SDK_PATH")
    if args.jobs < 1:
        parser.error("Choose at least one build job")
    sdk = args.sdk.resolve()
    build = args.output.resolve()
    if build.is_relative_to(ROOT):
        parser.error("Use an output directory outside the DSP sources")
    build.mkdir(parents=True, exist_ok=True)
    targets = json.loads((AMPS / "targets.json").read_text(encoding="utf-8"))
    compiler = sdk / "bin/wasm32-wasip1-clang++"
    with ThreadPoolExecutor(max_workers=args.jobs) as executor:
        jobs = [executor.submit(amplifier, compiler, build, item) for item in targets]
        jobs += [executor.submit(pedal, compiler, build, slug) for slug in PEDAL_NAMES]
        for job in jobs:
            job.result()
    toolchain = sdk / "share/cmake/wasi-sdk-p1.cmake"
    subprocess.run(["cmake", "-S", CABS, "-B", build, "-G", "Ninja",
                    f"-DCMAKE_TOOLCHAIN_FILE={toolchain.as_posix()}", "-DCMAKE_BUILD_TYPE=Release"], check=True)
    subprocess.run(["cmake", "--build", build, "--parallel", str(args.jobs)], check=True)


if __name__ == "__main__":
    main()
