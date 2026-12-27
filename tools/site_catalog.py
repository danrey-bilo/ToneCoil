"""Refresh the static ToneCoil website library from the release manifests."""

from __future__ import annotations

import json
import re
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ASSETS = ROOT / "docs" / "assets"
ORDER = """
jvm410hjs ds-1 deluxe chorus
mesa-cab mark-iii od-1 sj50
shimmer super-sonic satch-green digital
jca100h eq champ vh4
tube-driver hiwatt-cab hiamp tremolo
jazz-combo powerball delay satch-60
metal-zone twin ultimate-octave v3m
flanger v3m-212 pro
""".split()
FIRST_PRESETS = [
    "Golden Hour", "Thunder Riff", "Aurora Shimmer", "A Deluxe Clean 2",
    "Stereo Jazz Clean 2", "Ragged Fuzz", "Twin Pong", "Steel Riff",
]


def read(path: Path):
    return json.loads(path.read_text(encoding="utf-8"))


def kind(device: dict) -> str:
    equipment = read(ROOT / "hardware" / "fixtures" / (device["slug"] + ".json"))["panel"]["equipment"]
    if equipment["kind"] == "combo":
        return "combo"
    if device["category"] in {"amp", "cabinet"}:
        return device["category"]
    return "pedal"


def require_asset(path: Path) -> None:
    if not path.is_file() or path.stat().st_size < 500:
        raise FileNotFoundError(path)


def build() -> None:
    devices = {}
    presets = []
    for index in sorted((ROOT / "collections").glob("*/modules/index.json")):
        collection = index.parents[1]
        title = collection.name.replace("-", " ").title()
        for device in read(index):
            key = device["slug"]
            if key in devices:
                raise ValueError(f"Duplicate module {key}")
            category = kind(device)
            devices[key] = dict(id=key, name=device["name"], kind=category,
                                family=device["category"], collection=title)
            image = key + ".webp"
            shutil.copyfile(ROOT / "hardware/art/cards" / image, ASSETS / "gear" / image)
            require_asset(ASSETS / "details" / image)
            if category == "combo":
                require_asset(ASSETS / "details" / (key + "-panel.webp"))
        for preset in read(collection / "presets/index.json"):
            name = preset["name"]
            slug = re.sub("[^a-z0-9]+", "-", name.lower()).strip("-")
            chain = [s for s in preset["chain"] if s not in {"split", "merge"}]
            presets.append(dict(id=slug, name=name, collection=title, chain=chain))

    if set(ORDER) != set(devices) or len(ORDER) != len(devices):
        raise ValueError("Check the module display order")
    if len({p["id"] for p in presets}) != len(presets):
        raise ValueError("Duplicate preset slugs")
    if {s for p in presets for s in p["chain"]} != set(devices):
        raise ValueError("The preset chains do not cover the module catalog")

    name_order = {name: index for index, name in enumerate(FIRST_PRESETS)}
    presets.sort(key=lambda p: (name_order.get(p["name"], len(name_order)), p["name"]))
    output = ["// Factory library for the static website. Refresh with tools/site_catalog.py."]
    for name, items in [("modules", [devices[key] for key in ORDER]), ("presets", presets)]:
        output.append(f"const {name} = [")
        output.extend(f"  {json.dumps(item, ensure_ascii=False)}," for item in items)
        output.append("];\n")
    (ROOT / "docs/catalog.js").write_text("\n".join(output), encoding="utf-8", newline="\n")
    print(f"{len(devices)} modules and {len(presets)} presets")


if __name__ == "__main__":
    build()
