"""Check the FFT data used by the portable cabinet."""

from hashlib import sha256
from pathlib import Path


snapshot = Path(__file__).resolve().parents[4] / "include/tonecoil/dsp/fft/MklFftSbtData.inc"
digest = sha256(snapshot.read_bytes().replace(b"\r\n", b"\n")).hexdigest()
if digest != "92604bba07f77af0d4380ea963316460ab6ff783f6cd03fb91c88524707dadb9":
    raise ValueError("Unexpected cabinet FFT coefficients")
