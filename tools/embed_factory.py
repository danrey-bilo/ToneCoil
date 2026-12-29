"""Build the read-only library resource and its lookup table from the catalog."""

import argparse
import hashlib
import io
import json
import struct
from pathlib import Path
import re
import xml.etree.ElementTree as ET
import zipfile

from check_catalog import COLLECTIONS, bank_folders, check_collection, check_presets
from factory_png import check_thumbnail


ROUTING = {
    "463dfedd-67b3-5854-84ad-841d671ab9ae": "split",
    "106c5187-3728-58eb-ba94-d5942024bee0": "merge",
}


def check_module(path, module, key):
    raw = path.read_bytes()
    if hashlib.sha256(raw).hexdigest() != module["sha256"]:
        raise ValueError(f"{path} does not match the catalog checksum")
    with zipfile.ZipFile(path) as archive:
        manifest = archive.read("manifest.json")
        info = json.loads(manifest)
        if info["effectId"] != module["id"] or info["version"] != module["version"]:
            raise ValueError(f"{path} has a different identity or version")
        if ("manifest.sig" in archive.namelist()) != bool(key):
            raise ValueError(f"{path} signature and publisher key must be supplied together")
        names = {"manifest.json", "manifest.sig"} if key else {"manifest.json"}
        for item in info["files"]:
            name = item["path"]
            if name in names or not name.startswith("payload/") or ".." in name:
                raise ValueError(f"Unexpected member {name} in {path}")
            member = archive.getinfo(name)
            if member.flag_bits & 1 or member.file_size != item["bytes"] or member.file_size > 64 << 20:
                raise ValueError(f"Unexpected format or size for {name} in {path}")
            data = archive.read(member)
            if hashlib.sha256(data).hexdigest() != item["sha256"]:
                raise ValueError(f"Wrong checksum for {name} in {path}")
            meta = info.get("metadata", {})
            if name in (meta.get("icon"), meta.get("photo")):
                check_thumbnail(data, icon=name == meta.get("icon"))
            names.add(name)
        if len(archive.infolist()) != len(names):
            raise ValueError(f"{path} contains unlisted files")
    return raw, hashlib.sha256(manifest).hexdigest()


def program_offset(raw: bytes) -> int:
    """Locate a stored program in the immutable resource. Other codecs use JUCE."""
    with zipfile.ZipFile(io.BytesIO(raw)) as archive:
        manifest = json.loads(archive.read("manifest.json"))
        if manifest.get("entry") != "payload/module.wasm":
            return 0
        member = archive.getinfo(manifest["entry"])
        if member.compress_type != zipfile.ZIP_STORED:
            return 0
        name_size, extra_size = struct.unpack_from("<HH", raw, member.header_offset + 26)
        offset = member.header_offset + 30 + name_size + extra_size
        if raw[offset:offset + member.file_size] != archive.read(member):
            raise ValueError("Invalid program offset in factory archive")
        return offset


def check_preset(path, preset, devices):
    raw = path.read_bytes()
    root = ET.fromstring(raw)
    if root.tag != "ToneCoil" or root.get("schema") != "13":
        raise ValueError(f"Unsupported factory preset format in {path}")
    chain = []
    for slot in root.findall("Effect"):
        uid = slot.attrib["id"]
        if uid in ROUTING:
            chain.append(ROUTING[uid])
            continue
        if uid not in devices:
            raise ValueError(f"Unknown module {uid} in {path}")
        module, revision = devices[uid]
        if slot.get("version") != module["version"] or slot.get("revision") != revision:
            raise ValueError(f"{path} needs a different revision of {module['name']}")
        chain.append(module["slug"])
    if preset["chain"] != chain:
        raise ValueError(f"{path} does not follow its catalog chain")
    return raw


def check_files(folder, suffix, names):
    expected = {name + suffix for name in names}
    actual = {file.name for file in folder.glob("*" + suffix)}
    if expected != actual:
        raise ValueError(f"Files in {folder} differ from index.json by {sorted(expected ^ actual)}")


def append_entry(stream, data, *fields):
    offset = stream.tell()
    stream.write(data)
    quoted = [json.dumps(value, ensure_ascii=False) for value in fields]
    return "    {" + ", ".join([str(offset), str(len(data)), *quoted]) + "},"


def setup_row(setup):
    def entries(values):
        pairs = (f'{{"{key}", {value}}}' for key, value in values.items())
        return "{" + ", ".join(pairs) + "}"
    return "    {" + entries(setup["choices"]) + ", " + entries(setup["controls"]) + "},"


ART_MIME = {".webp":"image/webp", ".png":"image/png", ".woff2":"font/woff2",
            ".svg":"image/svg+xml", ".txt":"text/plain"}


def embed_art(stream, bank):
    """Only embed trusted, build-time collection images, fonts and notices."""
    root = bank / "art"
    for path in sorted(p for p in root.rglob("*") if p.is_file()):
        file = path.relative_to(root).as_posix()
        # The four registered parts are exact native-scale extracts in hardware/art/display.
        # Keep the sheets as editable masters without embedding the unused pixels too.
        if bank.name == "tweed-custom" and file in ("parts.png", "fittings.png"):
            continue
        if (path.suffix not in ART_MIME or not re.fullmatch(r"[a-z0-9_./-]+", file)
                or not path.resolve().is_relative_to(root.resolve()) or path.stat().st_size > 16 << 20):
            raise ValueError(f"Unknown factory artwork {path}")
        data = path.read_bytes()
        yield append_entry(stream, data, f"/factory/{bank.name}/{file}", ART_MIME[path.suffix],
                           hashlib.sha256(data).hexdigest())


def module_public_key(path: Path) -> str:
    """A per-module key covers signed updates in a mixed collection."""
    for key_path in (path.with_suffix(".pub"), path.with_name("publisher.pub")):
        if key_path.is_file():
            key = key_path.read_text(encoding="ascii").strip()
            if not re.fullmatch("[0-9a-f]{64}", key):
                raise ValueError(f"Invalid Ed25519 public key in {key_path}")
            return key
    return ""


def predecessor_revisions(library: Path) -> dict:
    entries = json.loads((library / "compatibility.json").read_bytes())
    if not isinstance(entries, dict):
        raise ValueError("Expected a mapping from module IDs to older revisions")
    for uid, versions in entries.items():
        seen = set()
        if not isinstance(versions, list) or not versions:
            raise ValueError(f"Missing predecessor versions for {uid}")
        for version, revision in versions:
            if (not re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", version)
                    or not re.fullmatch("[0-9a-f]{64}", revision) or revision in seen):
                raise ValueError(f"Invalid predecessor for {uid}")
            seen.add(revision)
    return entries


def build(stream, studio=None):
    owners = {}
    modules, presets, setups, artwork = [], [], [], []
    upgrades = []
    previous = predecessor_revisions(studio or COLLECTIONS)
    # Shared mechanics belong to the host. A skin update must never change a
    # signed audio module, a preset revision, or the user's installed packages.
    artwork.extend(embed_art(stream, COLLECTIONS.parent / "hardware"))

    def append_presets(bank, preset_index, devices):
        folder = bank / "presets"
        check_files(folder, ".tonecoilpreset", (p["name"] for p in preset_index))
        for preset in preset_index:
            path = folder / (preset["name"] + ".tonecoilpreset")
            raw = check_preset(path, preset, devices)
            presets.append(append_entry(stream, raw, preset["name"], bank.name.replace("-", " ").title(),
                                        hashlib.sha256(raw).hexdigest()))

    collections, shared = bank_folders()
    all_devices = {}
    for original in collections:
        bank = studio / original.name if studio is not None else original
        device_index, preset_index, defaults = check_collection(bank, owners)
        artwork.extend(embed_art(stream, original))
        folder = bank / "modules"
        devices = {}
        check_files(folder, ".tcm", (m["slug"] for m in device_index))
        for module in device_index:
            path = folder / (module["slug"] + ".tcm")
            public_key = module_public_key(path)
            raw, revision = check_module(path, module, public_key)
            devices[module["id"]] = module, revision
            for version, digest in previous.pop(module["id"], []):
                if digest == revision:
                    raise ValueError(f"Current version listed as a predecessor for {path}")
                fields = [module["id"], version, digest, module["version"], revision]
                upgrades.append("    {" + ", ".join(map(json.dumps, fields)) + "},")
            description = module.get("description", {})
            setups.append(setup_row(defaults[module["slug"]]))
            modules.append(append_entry(stream, raw, module["id"], revision, module["sha256"], public_key, program_offset(raw),
                                        description.get("en", ""), description.get("ru", "")))
        append_presets(bank, preset_index, devices)
        all_devices.update(devices)
    slugs = {m["slug"] for m, _ in all_devices.values()}
    for original in shared:
        bank = studio / original.name if studio is not None else original
        append_presets(bank, check_presets(bank, slugs), all_devices)
    if previous:
        raise ValueError(f'Unknown modules in compatibility table {sorted(previous)}')
    if not modules or not presets:
        raise ValueError("Empty factory library")
    catalog = "\n".join([
        f"constexpr size_t factorySize = {stream.tell()};",
        "constexpr ModuleEntry modules[] = {", *modules, "};",
        f"constexpr std::array<StudioUpgrade, {len(upgrades)}> studioUpgrades {{{{", *upgrades, "}};",
        f"constexpr std::array<ArtworkEntry, {len(artwork)}> factoryArt {{{{", *artwork, "}};",
        "constexpr PresetEntry presets[] = {", *presets, "};", "",
    ])
    return catalog, "\n".join(setups) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    parser.add_argument("--studio-library", type=Path)
    args = parser.parse_args()
    folder = args.output
    folder.mkdir(parents=True, exist_ok=True)
    temporary = folder / "factory.tmp"
    with temporary.open("wb") as stream:
        index, defaults = build(stream, args.studio_library)
    temporary.replace(folder / "factory.bin")
    (folder / "FactoryData.inc").write_text(index, encoding="utf-8", newline="\n")
    (folder / "FactoryDefaults.inc").write_text(defaults, encoding="utf-8", newline="\n")


if __name__ == "__main__":
    main()
