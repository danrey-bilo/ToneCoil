"""Assemble the local, silent preview. Only named image payloads may leave a package."""
from __future__ import annotations

import base64
import hashlib
import json
import os
from pathlib import Path
import shutil
import zipfile

PROJECT = Path(__file__).resolve().parents[2]
DEST = Path(os.environ.get("TONECOIL_ATELIER_OUTPUT") or PROJECT / "out" / "Atelier").resolve()
COLLECTIONS = PROJECT / "collections"
HARDWARE = PROJECT / "hardware"
STATIC = DEST / "assets"
IMAGES = {
    "equipmentUrl": ("equipment.webp", "amplifier.webp"),
    "equipmentSpritesUrl": ("sprites.webp", "amplifier-sprites.webp"),
    "cabinetUrl": ("cabinet.webp", "speaker.webp"),
    "cabinetSpritesUrl": ("cabinet-sprites.webp",),
    "iconUrl": ("device.png",),
}


def read(path: Path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def package_images(manifest: Path, item: dict):
    slug = item["slug"]
    path = manifest.parent / (slug + ".tcm")
    if hashlib.sha256(path.read_bytes()).hexdigest() != item["sha256"].lower():
        raise ValueError(f"{path.name} differs from the catalogue")
    slot = read(HARDWARE / "fixtures" / (slug + ".json"))
    if slot["id"] != item["id"]:
        raise ValueError(f"{slug} UI fixture mismatch")
    with zipfile.ZipFile(path) as module:
        directory = STATIC / "equipment" / slug
        directory.mkdir(parents=True, exist_ok=True)
        for key, candidates in IMAGES.items():
            for asset in candidates:
                name = "payload/" + asset
                if name in module.namelist():
                    target = directory / asset
                    target.write_bytes(module.read(name))
                    slot[key] = target.relative_to(DEST).as_posix()
                    break
    card=HARDWARE / "art/cards" / (slug+".webp")
    if card.is_file():
        slot["iconUrl"]="assets/hardware/cards/"+card.name
    return slot


def prepare():
    rows = {}
    for manifest in sorted(COLLECTIONS.glob("*/modules/index.json")):
        for module in read(manifest):
            slug = module["slug"]
            if slug in rows:
                raise ValueError(f"Duplicate module slug {slug}")
            rows[slug] = package_images(manifest, module)
    for target, source in (
        ("hardware", HARDWARE / "art"),
        ("tweed-custom", COLLECTIONS / "tweed-custom" / "art"),
    ):
        for path in source.rglob("*"):
            if path.is_file() and path.suffix in {".svg", ".png", ".webp", ".txt", ".woff2"}:
                out = STATIC / target / path.relative_to(source)
                out.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(path, out)
    finishes = read(HARDWARE / "renderer/finishes.json")
    # Each part has a separate local payload so inspecting one knob never
    # decodes a room full of atlases. Data URLs keep the canvas exportable when
    # opening the workshop directly from Explorer without a local server.
    target = DEST / "plates"
    target.mkdir(parents=True, exist_ok=True)
    for name in finishes:
        images = {}
        for layer in ["shadow", "body", "specular", "index"]:
            source = PROJECT / f"out/hardware/passes/{name}/{layer}.webp"
            if not source.is_file():
                raise FileNotFoundError(f"Render {name} with hardware/renderer/atlas.cjs first")
            images[layer] = "data:image/webp;base64," + base64.b64encode(source.read_bytes()).decode("ascii")
        packet = json.dumps({"id": name, "images": images}, separators=(",", ":"))
        (target / (name + ".js")).write_text(
            'window.dispatchEvent(new CustomEvent("tc-part",{detail:' + packet + '}));', encoding="utf-8"
        )
    payload = json.dumps({"slots": rows, "finishes": finishes}, ensure_ascii=False, separators=(",", ":"))
    (DEST / "library.js").write_text("window.ToneCoilArt = " + payload + ";\n", encoding="utf-8")
    print(f"Prepared {len(rows)} devices and {len(finishes)} parts in {DEST}")


if __name__ == "__main__":
    prepare()
