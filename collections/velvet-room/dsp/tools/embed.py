"""Prepare compiler inputs for the portable module."""
import hashlib
import json
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
COEFFICIENTS = ROOT / "assets/coefficients"


def stage_coefficients(output):
    manifest = json.loads((COEFFICIENTS / "manifest.json").read_text(encoding="utf-8"))
    for bank in manifest["banks"]:
        asset = COEFFICIENTS / bank["file"]
        data = asset.read_bytes()
        if hashlib.sha256(data).hexdigest() != bank["sha256"]:
            raise ValueError(f"Coefficient checksum mismatch for {asset.name}")
        symbol = bank["symbol"]
        (output / asset.with_suffix(".s").name).write_text(
            f'.section .rodata.{symbol},"",@\n'
            f'.globl {symbol}\n.p2align 4\n{symbol}:\n'
            f'.incbin "{asset.as_posix()}"\n.size {symbol}, {len(data)}\n'
            f'.globl {symbol}_size\n.p2align 2\n{symbol}_size:\n'
            f'.int32 {len(data)}\n.size {symbol}_size, 4\n',
            encoding="utf-8",
        )


if __name__ == "__main__":
    output = Path(sys.argv[1])
    output.mkdir(parents=True, exist_ok=True)
    stage_coefficients(output)
