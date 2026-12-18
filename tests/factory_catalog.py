"""Regression tests for the inputs to the embedded library."""

import hashlib
import json
from pathlib import Path
import sys
import tempfile
import unittest
import xml.etree.ElementTree as ET
import zipfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

from check_catalog import COLLECTIONS, read_index
from embed_factory import check_module, check_preset
from factory_defaults import read_defaults


class FactoryCatalogTest(unittest.TestCase):
    def setUp(self):
        self.bank = COLLECTIONS / "sunset-drive"
        self.key = (self.bank / "modules/publisher.pub").read_text(encoding="ascii").strip()
        self.modules = read_index(self.bank / "modules")

    def test_module_checksum(self):
        module = dict(self.modules[0], sha256="0" * 64)
        with self.assertRaisesRegex(ValueError, "checksum"):
            check_module(self.bank / "modules" / (module["slug"] + ".tcm"), module, self.key)

    def test_signed_module_requires_its_publisher(self):
        module = self.modules[0]
        with self.assertRaisesRegex(ValueError, "publisher key"):
            check_module(self.bank / "modules" / (module["slug"] + ".tcm"), module, "")

    def test_preset_revision(self):
        preset = read_index(self.bank / "presets")[0]
        path = self.bank / "presets" / (preset["name"] + ".tonecoilpreset")
        devices = {}
        for module in self.modules:
            with zipfile.ZipFile(self.bank / "modules" / (module["slug"] + ".tcm")) as archive:
                digest = hashlib.sha256(archive.read("manifest.json")).hexdigest()
            devices[module["id"]] = (module, digest)
        source = check_preset(path, preset, devices)
        root = ET.fromstring(source)
        effect = root.find("Effect[@revision]")
        self.assertIsNotNone(effect)
        effect.set("revision", "0" * 64)
        with tempfile.TemporaryDirectory() as output:
            changed = Path(output) / path.name
            ET.ElementTree(root).write(changed, encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "different revision"):
                check_preset(changed, preset, devices)

    def test_duplicate_device_name(self):
        with tempfile.TemporaryDirectory() as output:
            folder = Path(output)
            (folder / "index.json").write_text(json.dumps(self.modules * 2), encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "twice"):
                read_index(folder)

    def test_one_setup_per_module(self):
        for folder in COLLECTIONS.iterdir():
            if not folder.is_dir():
                continue
            modules = folder / "modules"
            index = read_index(modules)
            settings = read_defaults(modules, index)
            self.assertEqual(set(settings), {item["slug"] for item in index})

    def test_invalid_module_setup(self):
        valid = {"choices": {"mode": 1}, "controls": {"gain": 4.5}}
        cases = [
            {}, {"extra": valid}, {"amp": valid, "other": valid},
            {"amp": {"choices": {}, "controls": {}}},
            {"amp": dict(valid, controls={"mode": 3})},
            {"amp": dict(valid, choices={"mode": 1.5})},
            {"amp": dict(valid, choices={"mode": -1})},
            {"amp": dict(valid, controls={"gain": True})},
            {"amp": dict(valid, controls={"gain": float("inf")})},
            {"amp": dict(valid, controls={"bad key": 1})},
        ]
        with tempfile.TemporaryDirectory() as output:
            folder = Path(output)
            for case in cases:
                with self.subTest(case=case):
                    (folder / "defaults.json").write_text(json.dumps(case), encoding="utf-8")
                    with self.assertRaises(ValueError):
                        read_defaults(folder, [{"slug": "amp"}])
            (folder / "defaults.json").write_text('{"amp":{}, "amp":{}}', encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "Duplicate"):
                read_defaults(folder, [{"slug": "amp"}])


if __name__ == "__main__":
    unittest.main()
