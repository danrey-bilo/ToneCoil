"""Verify rebuilt processors against audited hashes and the selected package library."""
import argparse
import hashlib
import json
from pathlib import Path
import tempfile
import zipfile

from check_catalog import COLLECTIONS
from studio_dsp import build, devices, options


def verify(wasm, library=COLLECTIONS):
    known = json.loads(Path(__file__).with_name("studio_processors.json").read_bytes())
    catalog = devices()
    expected = {slug for names in catalog.values() for slug in names}
    if expected != known.keys():
        raise ValueError(f"Unreviewed processor list {expected ^ known.keys()}")
    for bank, names in catalog.items():
        for slug in names:
            data = (wasm / f"{slug}.wasm").read_bytes()
            if hashlib.sha256(data).hexdigest() != known[slug]:
                raise ValueError(f"Different processor bytes for {bank}/{slug}")
            with zipfile.ZipFile(library / bank / "modules" / f"{slug}.tcm") as archive:
                if archive.read("payload/module.wasm") != data:
                    raise ValueError(f"Packaged processor differs for {bank}/{slug}")
        print(f"{bank} matched all {len(names)} processors.", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    options(parser)
    parser.add_argument("--wasm", type=Path, help="Verify an existing wasm/ directory instead of rebuilding")
    parser.add_argument("--library", type=Path, default=COLLECTIONS, help="Package library (default: collections/)")
    args = parser.parse_args()
    if args.wasm:
        verify(args.wasm, args.library)
        return
    with tempfile.TemporaryDirectory(prefix="tonecoil-dsp-") as directory:
        output = Path(directory)
        build(output, args.sdk, args.jobs, args.ninja)
        verify(output / "wasm", args.library)


if __name__ == "__main__":
    main()
