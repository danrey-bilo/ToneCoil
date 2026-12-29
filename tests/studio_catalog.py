"""Guard the data contract between source packages, Studio and the editor."""
import hashlib
import json
from pathlib import Path
import sys
import xml.etree.ElementTree as ET
import zipfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from check_catalog import COLLECTIONS, bank_folders, check_collection, check_presets
from embed_factory import check_module, module_public_key, predecessor_revisions
from mic_levels import add_levels
from studio_dsp import CABINETS, UNCHANGED, devices


def require(ok, message):
    if not ok:
        raise ValueError(message)


def read(path):
    return json.loads(path.read_bytes())


def package(path, module, expected_hash):
    _, revision = check_module(path, module, module_public_key(path))
    with zipfile.ZipFile(path) as archive:
        program = archive.read("payload/module.wasm")
        panel = archive.read("payload/panel.json")
    require(hashlib.sha256(program).hexdigest() == expected_hash, f"Unverified processor in {path}")
    return revision, panel


def microphone_profiles(name, slug, panel, earlier, versions):
    if earlier is not None:
        require(earlier["base"] == versions[0][1], f"Wrong source revision for {slug}")
        require([earlier["version"], earlier["revision"]] in versions, f"Missing level upgrade for {slug}")
    expected = json.loads(add_levels(name, slug, panel))
    require(json.loads(panel) == expected, f"Wrong microphone levels for {slug}")
    view = expected["equipment"]
    return len(view.get("cabinet", view)["profileMicDb10"])


def session(path):
    root = ET.parse(path).getroot()
    for slot in root.findall("Effect"):
        slot.attrib.pop("version", None)
        slot.attrib.pop("revision", None)
    return ET.tostring(root, encoding="utf-8")


def compare_presets(original, dest, patches):
    for preset in patches:
        filename = "presets/" + preset["name"] + ".tonecoilpreset"
        require(session(original / filename) == session(dest / filename),
                f"Changed sound or routing in {filename}")


def check(studio):
    previous = read(ROOT / "tools/mic_balance_revisions.json")
    references = read(ROOT / "tools/studio_processors.json")
    descriptions = read(ROOT / "frontend/src/i18n/devices.json")["descriptions"]
    released = predecessor_revisions(COLLECTIONS)
    known = {}
    owners = {}
    studio_owners = {}
    profiles = 0
    presets = 0
    slugs = set()
    for name in devices():
        original = COLLECTIONS / name
        modules, patches, defaults = check_collection(original, owners)
        presets += len(patches)
        for module in modules:
            slug = module["slug"]
            slugs.add(slug)
            require(module["id"] in descriptions, f"Missing translated description for {slug}")
            for locale in ("uk", "de", "fr"):
                require(descriptions[module["id"]].get(locale), f"No {locale} description for {slug}")
        dest = studio / name
        copies, staged, starts = check_collection(dest, studio_owners)
        require(staged == patches and starts == defaults, f"Changed factory wiring or defaults in {name}")
        require(len(modules) == len(copies), f"Missing modules in {name}")
        for module, replacement in zip(modules, copies, strict=True):
            slug = module["slug"]
            uid = module["id"]
            for field in ("slug", "id", "category", "name"):
                require(replacement[field] == module[field], f"Changed {field} for {slug}")
            file = "modules/" + slug + ".tcm"
            current, displayed = package(dest / file, replacement, references[slug])
            fixture = read(ROOT / "hardware/fixtures" / (slug + ".json"))
            require(fixture["id"] == uid and fixture["version"] == module["version"],
                    f"Stale workshop slot for {slug}")
            require(fixture["panel"]["equipment"] == json.loads(displayed)["equipment"],
                    f"Wrong panel in workshop for {slug}")
            if slug in UNCHANGED:
                require((original / file).read_bytes() == (dest / file).read_bytes(), f"Repacked {slug}")
                continue
            # Preview collections have no predecessor in the released catalog.
            debut = name in ("california-drive", "metal-pedals")
            if debut:
                require(uid not in released, f"Unexpected factory predecessor for {slug}")
            versions = [] if debut else list(released[uid])
            if dest != original:
                _, revision = check_module(original / file, module, module_public_key(original / file))
                if revision != current:
                    versions.append([module["version"], revision])
                with zipfile.ZipFile(original / file) as archive:
                    require(json.loads(archive.read("payload/panel.json")) == json.loads(displayed),
                            f"Wrong Studio panel for {slug}")
            if slug in CABINETS[name]:
                earlier = None if debut else previous[slug]
                if earlier is not None:
                    require(earlier["id"] == uid, f"Wrong predecessor for {slug}")
                profiles += microphone_profiles(name, slug, displayed, earlier, versions)
            require(all(old != current for _, old in versions), f"Old revision for {slug}")
            if versions:
                known[uid] = versions
        compare_presets(original, dest, patches)
    for original in bank_folders()[1]:
        dest = studio / original.name
        patches = check_presets(original, slugs)
        require(check_presets(dest, slugs) == patches, f"Changed preset index in {original.name}")
        presets += len(patches)
        compare_presets(original, dest, patches)
    require(owners.keys() == descriptions.keys(), "Device description index has stale entries")
    require(slugs == references.keys(), "Processor reference does not match the catalog")
    upgraded = {s for name, slugs in CABINETS.items() if name != "california-drive" for s in slugs}
    require(previous.keys() == upgraded, "Stale microphone revision list")
    require(known == predecessor_revisions(studio), "Unexpected or missing preset migrations")
    print(f"Checked {sum(map(len, known.values()))} eligible upgrades and {profiles} microphone profiles")
    print(f"Matched {len(owners)} devices, {presets} presets and translated descriptions")


if __name__ == "__main__":
    check(Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else COLLECTIONS)
