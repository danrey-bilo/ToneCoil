"""Check device identities and preset chains in the factory catalog."""

import json
import re
import sys
from pathlib import Path
from uuid import UUID

from factory_defaults import read_defaults


COLLECTIONS = Path(__file__).resolve().parents[1] / "collections"
ROUTING = {"split", "merge"}


def read_index(folder):
    path = folder / "index.json"
    entries = json.loads(path.read_text(encoding="utf-8"))
    if not isinstance(entries, list) or not entries:
        raise ValueError(f"{path} must contain a nonempty list")

    names = set()
    for position, entry in enumerate(entries, start=1):
        if not isinstance(entry, dict):
            raise ValueError(f"{path} has an invalid entry at position {position}")
        name = entry.get("name")
        if not isinstance(name, str) or not name.strip() or name.strip() != name:
            raise ValueError(f"{path} has an invalid name at position {position}")
        if name.casefold() in names:
            raise ValueError(f"{path} lists {name} twice")
        names.add(name.casefold())
    return entries


def bank_folders(library=COLLECTIONS):
    """Load device collections before banks that only reference existing devices."""
    devices, shared = [], []
    for path in sorted(p for p in library.iterdir() if p.is_dir()):
        if (path / "presets").is_dir() and not (path / "modules").exists():
            shared.append(path)
        else:
            devices.append(path)
    return devices, shared


def check_presets(folder, slugs):
    presets = read_index(folder / "presets")
    for preset in presets:
        name = preset["name"]
        chain = preset.get("chain")
        if not isinstance(chain, list) or not chain:
            raise ValueError(f"{name} has an empty or invalid chain")
        for step in chain:
            if not isinstance(step, str) or (step not in slugs and step not in ROUTING):
                raise ValueError(f"{name} refers to an unknown device {step!r}")
        if not slugs.intersection(chain):
            raise ValueError(f"{name} contains only routing steps")

    return presets


def check_collection(folder, owners):
    modules = read_index(folder / "modules")
    slugs = set()
    for module in modules:
        name = module["name"]
        slug = module.get("slug")
        if not isinstance(slug, str) or not re.fullmatch(r"[a-z0-9]+(-[a-z0-9]+)*", slug):
            raise ValueError(f"{name} has an invalid slug")
        if slug in slugs or slug in ROUTING:
            raise ValueError(f"{folder.name} uses a duplicate or reserved slug {slug}")
        slugs.add(slug)

        uid = module.get("id")
        if not isinstance(uid, str) or str(UUID(uid)) != uid or UUID(uid).int == 0:
            raise ValueError(f"{name} needs a canonical, nonzero UUID")
        if uid in owners:
            raise ValueError(f"{name} and {owners[uid]} share the UUID {uid}")
        owners[uid] = name

    presets = check_presets(folder, slugs)
    return modules, presets, read_defaults(folder / "modules", modules)


def main():
    owners = {}
    total = 0
    folders, shared = bank_folders()
    slugs = set()
    if not folders:
        raise ValueError("No collections found")
    for folder in folders:
        modules, presets, _ = check_collection(folder, owners)
        for module in modules:
            if module["slug"] in slugs:
                raise ValueError(f"Ambiguous processor slug {module['slug']}")
            slugs.add(module["slug"])
        print(f"{folder.name}  {len(modules)} devices, {len(presets)} presets")
        total += len(presets)
    for folder in shared:
        presets = check_presets(folder, slugs)
        print(f"{folder.name}  {len(presets)} presets using shared devices")
        total += len(presets)
    print(f"Checked {len(folders) + len(shared)} collections, {len(owners)} devices and {total} presets.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError) as error:
        sys.exit(str(error))
