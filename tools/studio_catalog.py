"""Assemble the isolated local Studio library and upgrade only known preset revisions."""
import argparse
import hashlib
import io
import json
from pathlib import Path
import tempfile
import xml.etree.ElementTree as ET
import zipfile

from cryptography.exceptions import InvalidSignature
from cryptography.hazmat.primitives.asymmetric.ed25519 import Ed25519PrivateKey, Ed25519PublicKey

from check_catalog import COLLECTIONS, bank_folders, check_collection, check_presets
from embed_factory import check_files, check_module, check_preset, module_public_key, predecessor_revisions
from mic_levels import add_levels
from studio_dsp import CABINETS, UNCHANGED, devices, output_path


def digest(data):
    return hashlib.sha256(data).hexdigest()


def save(path, data):
    if not isinstance(data, bytes):
        data = (json.dumps(data, ensure_ascii=False, indent=2) + "\n").encode()
    if path.exists() and path.read_bytes() == data:
        return
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as temp:
        temp.write(data)
    local = Path(temp.name)
    try:
        local.replace(path)
    finally:
        local.unlink(missing_ok=True)


def previous_signature(path, meta):
    """Reuse a valid local signature for identical content to avoid needless relinking."""
    if not path.exists() or not path.with_suffix(".pub").exists():
        return None
    try:
        public = path.with_suffix(".pub").read_text(encoding="ascii").strip()
        with zipfile.ZipFile(path) as old:
            if old.read("manifest.json") != meta:
                return None
            signature = old.read("manifest.sig")
        Ed25519PublicKey.from_public_bytes(bytes.fromhex(public)).verify(signature, meta)
        return public, signature
    except (InvalidSignature, ValueError, KeyError, zipfile.BadZipFile):
        return None


def write_package(path, manifest, payload, signer):
    for item in manifest["files"]:
        data = payload[item["path"]]
        item.update(bytes=len(data), sha256=digest(data))
    prefix, patch = manifest["version"].rsplit(".", 1)
    manifest["version"] = prefix + "." + str(int(patch) + 1)
    meta = json.dumps(manifest, ensure_ascii=False, separators=(",", ":"), sort_keys=True,
                      allow_nan=False).encode()
    previous = previous_signature(path, meta)
    if previous:
        public, signature = previous
    else:
        public = signer.public_key().public_bytes_raw().hex()
        signature = signer.sign(meta)
        signer.public_key().verify(signature, meta)
    result = io.BytesIO()
    with zipfile.ZipFile(result, "w", compression=zipfile.ZIP_STORED) as out:
        for name, content in [("manifest.json", meta), ("manifest.sig", signature), *payload.items()]:
            out.writestr(zipfile.ZipInfo(name, (2026, 1, 1, 0, 0, 0)), content)
    raw = result.getvalue()
    save(path, raw)
    save(path.with_suffix(".pub"), (public + "\n").encode("ascii"))
    return public, digest(raw)


def stage_module(folder, output, module, signer):
    """Preserve the shipped manifest and signature unless the actual payload changed."""
    slug = module["slug"]
    source = folder / "modules" / (slug + ".tcm")
    dest = output / "catalog" / folder.name / "modules" / source.name
    publisher = module_public_key(source)
    raw, revision = check_module(source, module, publisher)
    sound = (output / "wasm" / (slug + ".wasm")).read_bytes()
    with zipfile.ZipFile(source) as archive:
        if publisher:
            Ed25519PublicKey.from_public_bytes(bytes.fromhex(publisher)).verify(
                archive.read("manifest.sig"), archive.read("manifest.json"))
        manifest = json.loads(archive.read("manifest.json"))
        entry = manifest["entry"]
        if entry != "payload/module.wasm":
            raise ValueError(f"Unexpected processor entry for {slug}")
        payload = {item["path"]: archive.read(item["path"]) for item in manifest["files"]}

    changed = sound != payload[entry]
    if slug in UNCHANGED:
        if changed:
            raise ValueError(f"Check the original Tweed processor for {slug}")
    elif not sound.startswith(b"\0asm") or b"tc_suspend" not in sound:
        raise ValueError(f"Invalid processor for {slug}")
    payload[entry] = sound
    if slug in CABINETS[folder.name]:
        if not all(k in sound for k in (b"mic.a.db", b"mic.b.db")):
            raise ValueError(f"Missing microphone levels for {slug}")
        panel = "payload/panel.json"
        updated = add_levels(folder.name, slug, payload[panel])
        changed |= updated != payload[panel]
        payload[panel] = updated

    if not changed:
        save(dest, raw)
        if publisher:
            save(dest.with_suffix(".pub"), (publisher + "\n").encode("ascii"))
        return module, revision, revision

    public, checksum = write_package(dest, manifest, payload, signer)
    replacement = dict(module, version=manifest["version"], sha256=checksum)
    _, new_revision = check_module(dest, replacement, public)
    return replacement, revision, new_revision


def presets_for(source, dest, presets, original, staged):
    for preset in presets:
        path = source / (preset["name"] + ".tonecoilpreset")
        root = ET.fromstring(check_preset(path, preset, original))
        for effect in root.findall("Effect"):
            if effect.get("id") in staged:
                module, revision = staged[effect.get("id")]
                effect.set("version", module["version"])
                effect.set("revision", revision)
        target = dest / path.name
        save(target, ET.tostring(root, encoding="utf-8"))
        check_preset(target, preset, staged)


def assemble(output):
    output = output_path(output)
    root = output / "catalog"
    compatibility = predecessor_revisions(COLLECTIONS)
    owners = {}
    result = {}
    # Generate a local signing key only in memory. Keep the release packages untouched.
    signer = Ed25519PrivateKey.generate()
    total = 0
    all_original, all_staged = {}, {}
    for name in devices():
        src = COLLECTIONS / name
        dest = root / name
        for portion in ("modules", "presets"):
            (dest / portion).mkdir(exist_ok=True, parents=True)
        modules, presets, defaults = check_collection(src, owners)
        upstream = src / "modules/publisher.pub"
        if upstream.exists():
            save(dest / "modules/publisher.pub", upstream.read_bytes())
        original = {}
        staged = {}
        for module in modules:
            uid = module["id"]
            updated, original_revision, revision = stage_module(src, output, module, signer)
            original[uid] = (module, original_revision)
            staged[uid] = (updated, revision)
            if revision != original_revision:
                compatibility.setdefault(uid, []).append([module["version"], original_revision])
            slug = module["slug"]
            if slug not in UNCHANGED:
                sound = output / "wasm" / (slug + ".wasm")
                result[slug] = dict(id=uid, version=updated["version"], base=original_revision,
                                    revision=revision, wasm=digest(sound.read_bytes()))
        save(dest / "modules/index.json", [module for module, _ in staged.values()])
        save(dest / "modules/defaults.json", defaults)
        save(dest / "presets/index.json", presets)
        presets_for(src / "presets", dest / "presets", presets, original, staged)
        check_files(dest / "modules", ".tcm", (m["slug"] for m in modules))
        check_files(dest / "presets", ".tonecoilpreset", (p["name"] for p in presets))
        total += len(presets)
        all_original.update(original)
        all_staged.update(staged)
    slugs = {m["slug"] for m, _ in all_original.values()}
    for src in bank_folders()[1]:
        presets = check_presets(src, slugs)
        dest = root / src.name / "presets"
        dest.mkdir(exist_ok=True, parents=True)
        save(dest / "index.json", presets)
        presets_for(src / "presets", dest, presets, all_original, all_staged)
        check_files(dest, ".tonecoilpreset", (p["name"] for p in presets))
        total += len(presets)
    pairs = {slug: result[slug] for names in CABINETS.values() for slug in names}
    save(output / "manifest.json", pairs)
    save(output / "studio-manifest.json", result)
    save(root / "compatibility.json", compatibility)
    print(f"Checked {len(owners)} modules, staged {len(result)} processors, {len(pairs)} mic pairs "
          f"and {total} presets.", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, required=True, help="Build directory containing wasm/")
    assemble(parser.parse_args().output)
