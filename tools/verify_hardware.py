"""Read-only check of ToneCoil artwork, signed packages and rendered control lists."""
from __future__ import annotations

import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import sys
import zipfile


def read(path: Path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def need(ok: bool, message: str):
    if not ok:
        raise ValueError(message)


def digest(path: Path):
    h = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def webp(path: Path):
    with path.open("rb") as stream:
        header = stream.read(12)
    need(header[:4] == b"RIFF" and header[8:] == b"WEBP"
         and int.from_bytes(header[4:8], "little") + 8 == path.stat().st_size,
         f"Invalid WebP container {path}")


def control_list(source: Path):
    data = read(source)
    need(isinstance(data, dict) and bool(data), f"Empty control inventory: {source}")
    for key, rows in data.items():
        need(re.fullmatch(r"[a-z0-9-]+/(front|rear)", key) is not None, f"Unexpected face {key}")
        need(isinstance(rows, list) and bool(rows) and all(
            isinstance(t, str) and len(t.split()) >= 2 and "??" not in t for t in rows),
            f"Missing or incomplete controls in {key}")
    return data


def compare(reference, candidate):
    differences = []
    for key in sorted(set(reference) | set(candidate)):
        old = Counter(reference.get(key, []))
        new = Counter(candidate.get(key, []))
        if new != old:
            differences.append(f"{key} missing {dict(old-new)} extra {dict(new-old)}")
    need(not differences, "Control identity changed\n" + "\n".join(differences))


def files(root: Path, reference, include_layers: bool):
    art = root / "hardware"
    cards = read(root / "frontend/src/modules/hardware/cards.json")
    expected = {}
    sides = set()
    kinds = Counter()
    seen = set()
    for catalog in sorted((root / "collections").glob("*/modules/index.json")):
        for row in read(catalog):
            slug, uid = row["slug"], row["id"]
            need(bool(re.fullmatch(r"[a-z0-9-]+", slug)), f"Invalid module slug {slug}")
            need(slug not in seen and uid not in expected, f"Duplicate factory module {slug}")
            seen.add(slug)
            expected[uid] = slug
            path = catalog.with_name(slug + ".tcm")
            need(digest(path) == row["sha256"].lower(), f"Catalog digest mismatch for {slug}")
            fixture = read(art / "fixtures" / (slug + ".json"))
            need(fixture["id"] == uid and fixture["version"] == row["version"], f"Outdated fixture for {slug}")
            with zipfile.ZipFile(path) as package:
                raw = json.loads(package.read("payload/panel.json"))
            panel = fixture["panel"]["equipment"]
            need(raw["equipment"] == panel, f"Fixture geometry differs from the package for {slug}")
            kind = panel["kind"]
            kinds[kind] += 1
            if kind != "cabinet":
                sides.add(slug + "/front")
                if panel.get("amp", panel).get("flip"):
                    sides.add(slug + "/rear")
            webp(art / "art/cards" / (slug + ".webp"))
    need(expected and cards == expected, "Factory catalogue and card IDs differ")
    need(set(reference) == sides, f"Check reference panel membership {sorted(set(reference) ^ sides)}")
    profiles = read(art / "renderer/finishes.json")
    for item, profile in profiles.items():
        need(bool(re.fullmatch(r"[a-z0-9-]+", item)), "Invalid part ID")
        directory = "collections/tweed-custom/art/hardware" if profile.get("tweed") else "hardware/art/parts"
        webp(root / directory / (item + ".webp"))
        if include_layers:
            for layer in ("shadow", "body", "specular", "index"):
                webp(root / "out/hardware/passes" / item / (layer + ".webp"))
    print(f"Packages and cards {len(expected)}, {dict(kinds)}, runtime atlases {len(profiles)}")
    if include_layers:
        print(f"Source layers {len(profiles)*4}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path.cwd(), help="ToneCoil source tree")
    parser.add_argument("--reference", type=Path, help="Pre-edit control list, defaults to hardware/controls.json")
    parser.add_argument("--actual", action="append", type=Path, default=[], help="Rendered control list, repeat for each host")
    parser.add_argument("--layers", action="store_true", help="Check all lossless authoring passes as well")
    parser.add_argument("--controls-only", action="store_true", help="Check inventories without reading packages")
    args = parser.parse_args()
    base = args.root.resolve()
    ref = control_list(args.reference or base / "hardware/controls.json")
    if not args.controls_only:
        files(base, ref, args.layers)
    elif not args.actual or args.layers:
        parser.error("--controls-only needs --actual and cannot check --layers")
    totals = Counter(k.split()[0] for rows in ref.values() for k in rows)
    print(f"Reference: {len(ref)} views, {sum(totals.values())} controls, {dict(totals)}")
    for candidate in args.actual:
        compare(ref, control_list(candidate))
        print(f"Matches: {candidate}")
    if not args.actual:
        print("No rendered inventory supplied. Interactive control parity remains unverified.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, KeyError, TypeError, ValueError, zipfile.BadZipFile) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        sys.exit(1)
