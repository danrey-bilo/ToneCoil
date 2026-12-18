"""Build the read-only library resource and its lookup table from the catalog."""

import argparse
import hashlib
import json
from pathlib import Path
import re
import xml.etree.ElementTree as ET
import zipfile

from check_catalog import COLLECTIONS, check_collection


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
            if hashlib.sha256(archive.read(member)).hexdigest() != item["sha256"]:
                raise ValueError(f"Wrong checksum for {name} in {path}")
            names.add(name)
        if len(archive.infolist()) != len(names):
            raise ValueError(f"{path} contains unlisted files")
    return raw, hashlib.sha256(manifest).hexdigest()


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


def build(stream):
    owners = {}
    modules, presets, setups = [], [], []
    for bank in sorted(p for p in COLLECTIONS.iterdir() if p.is_dir()):
        device_index, preset_index, defaults = check_collection(bank, owners)
        folder = bank / "modules"
        key_file = folder / "publisher.pub"
        key = key_file.read_text(encoding="ascii").strip() if key_file.exists() else ""
        if key_file.exists() and not re.fullmatch("[0-9a-f]{64}", key):
            raise ValueError(f"Invalid Ed25519 public key in {key_file}")
        devices = {}
        check_files(folder, ".tcm", (m["slug"] for m in device_index))
        for module in device_index:
            raw, revision = check_module(folder / (module["slug"] + ".tcm"), module, key)
            devices[module["id"]] = module, revision
            description = module.get("description", {})
            setups.append(setup_row(defaults[module["slug"]]))
            modules.append(append_entry(stream, raw, module["id"], revision, module["sha256"], key,
                                        description.get("en", ""), description.get("ru", "")))
        folder = bank / "presets"
        check_files(folder, ".tonecoilpreset", (p["name"] for p in preset_index))
        for preset in preset_index:
            path = folder / (preset["name"] + ".tonecoilpreset")
            raw = check_preset(path, preset, devices)
            presets.append(append_entry(stream, raw, preset["name"], bank.name.replace("-", " ").title(),
                                        hashlib.sha256(raw).hexdigest()))
    if not modules or not presets:
        raise ValueError("Empty factory library")
    catalog = "\n".join([
        f"constexpr size_t factorySize = {stream.tell()};",
        "constexpr ModuleEntry modules[] = {", *modules, "};",
        "constexpr PresetEntry presets[] = {", *presets, "};", "",
    ])
    return catalog, "\n".join(setups) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    folder = parser.parse_args().output
    folder.mkdir(parents=True, exist_ok=True)
    temporary = folder / "factory.tmp"
    with temporary.open("wb") as stream:
        index, defaults = build(stream)
    temporary.replace(folder / "factory.bin")
    (folder / "FactoryData.inc").write_text(index, encoding="utf-8", newline="\n")
    (folder / "FactoryDefaults.inc").write_text(defaults, encoding="utf-8", newline="\n")


if __name__ == "__main__":
    main()
