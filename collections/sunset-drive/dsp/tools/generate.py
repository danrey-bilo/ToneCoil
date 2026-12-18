"""Generate per-target descriptors and assembly for the embedded measurement banks."""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BANKS = ROOT / "assets/banks"


def embed(path, symbol):
    size = path.stat().st_size
    return (f'.section .rodata.{symbol},"",@\n.globl {symbol}\n.p2align 4\n{symbol}:\n'
            f'.incbin "{path.as_posix()}"\n.size {symbol}, {size}\n'
            f'.globl {symbol}_size\n.p2align 2\n{symbol}_size:\n.int32 {size}\n.size {symbol}_size, 4\n')


def descriptors(item):
    source = ROOT / "src/models" / item["slug"] / "parameters.json"
    values = json.loads(source.read_text(encoding="utf-8"))
    rows = [f'#include "{item["header"]}"', f'using Circuit = reyfx::{item["model"]};']
    controls, choices, floats, enums = [], [], [], []
    for key, spec in values.items():
        name = spec.get("label", key)
        lo, hi = spec["range"]
        start = spec["default"]
        index = spec["index"]
        if spec["type"] == "choice":
            options = ", ".join(json.dumps(s) for s in spec["choices"])
            rows.append(f'static constexpr const char* labels{index}[] = {{{options}}};')
            choices.append(f'{{"{key}", "{name}", {len(spec["choices"])}, {start}, labels{index}}}')
            enums.append(str(index))
        else:
            unit = "dB" if lo == -15 else ""
            controls.append(f'{{"{key}", "{name}", "{unit}", {lo}, {hi}, 0, {start}}}')
            floats.append(str(index))
    for name, type_name, entries in [("controlSpecs", "tonecoil_control_spec_v1", controls),
                                     ("choiceSpecs", "tonecoil_choice_spec_v1", choices),
                                     ("controlMap", "unsigned", floats), ("choiceMap", "unsigned", enums)]:
        rows.append(f'static constexpr std::array<{type_name}, {len(entries)}> {name} {{{{')
        rows.append(",\n".join(entries))
        rows.append("}};")
    rows.append("static constexpr double tailTime = " + ("4.0;" if item["category"] == "amp" else "0.0;"))
    return "\n".join(rows) + "\n"


def generate(destination, item):
    key = item["slug"]
    destination.mkdir(parents=True, exist_ok=True)
    (destination / "Circuit.inc").write_text(descriptors(item), encoding="utf-8")
    if item["category"] == "amp":
        bank = item["cabinet"]["slug"]
        asm = (embed(BANKS / (key + ".spring"), "sunset_amp_asset")
               + embed(BANKS / (bank + ".cab"), "sunset_asset")
               + embed(BANKS / (bank + ".loads"), "sunset_load"))
        (destination / "banks.s").write_text(asm, encoding="utf-8")


if __name__ == "__main__":
    config = json.loads((ROOT / "collection.json").read_text(encoding="utf-8"))
    generate(Path(sys.argv[1]), next(item for item in config["modules"] if item["slug"] == sys.argv[2]))
