"""Validate factory PNG data without creating native bitmaps at application launch."""

import struct
import zlib

# PNG sample depths and samples per pixel for each colour type.
CHANNELS = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}
DEPTHS = {0: (1, 2, 4, 8, 16), 2: (8, 16), 3: (1, 2, 4, 8), 4: (8, 16), 6: (8, 16)}
ADAM7 = ((0, 0, 8, 8), (4, 0, 8, 8), (0, 4, 4, 8), (2, 0, 4, 4),
         (0, 2, 2, 4), (1, 0, 2, 2), (0, 1, 1, 2))


def _scanlines(header, limit):
    width, height, depth, colour, compression, filtering, interlace = struct.unpack(">IIBBBBB", header)
    if not (0 < width <= limit and 0 < height <= limit):
        raise ValueError("Invalid thumbnail dimensions")
    if depth not in DEPTHS.get(colour, ()) or compression or filtering or interlace > 1:
        raise ValueError("Invalid PNG format")
    rows = []
    for x, y, dx, dy in ADAM7 if interlace else ((0, 0, 1, 1),):
        count = len(range(x, width, dx))
        if count:
            width_bytes = (count * CHANNELS[colour] * depth + 7) // 8
            rows.extend([1 + width_bytes] * len(range(y, height, dy)))
    return rows


def check_thumbnail(data, *, icon):
    limit, maximum = (256, 64 << 10) if icon else (1600, 1 << 20)
    if not data.startswith(b"\x89PNG\r\n\x1a\n") or len(data) > maximum:
        raise ValueError("Invalid thumbnail signature or size")
    pos = 8
    pixels = bytearray()
    header = None
    palette = 0
    last = None
    while True:
        if pos + 12 > len(data):
            raise ValueError("Incomplete PNG")
        size, kind = struct.unpack_from(">I4s", data, pos)
        end = pos + 8 + size
        if end + 4 > len(data) or zlib.crc32(data[pos + 4:end]) != struct.unpack_from(">I", data, end)[0]:
            raise ValueError("Bad PNG chunk or checksum")
        payload = data[pos + 8:end]
        pos = end + 4
        if header is None:
            if kind != b"IHDR" or size != 13:
                raise ValueError("Missing PNG header")
            header = payload
            rows = _scanlines(header, limit)
        elif kind == b"PLTE":
            if palette or pixels or not 0 < size <= 768 or size % 3 or header[9] in (0, 4):
                raise ValueError("Invalid PNG palette")
            palette = size // 3
        elif kind == b"IDAT":
            if pixels and last != kind:
                raise ValueError("Non-contiguous PNG image data")
            pixels.extend(payload)
        elif kind == b"IEND":
            if size or pos != len(data) or not pixels:
                raise ValueError("Invalid PNG end")
            break
        elif not kind[0] & 32:
            raise ValueError("Unexpected critical PNG chunk")
        last = kind

    if header[9] == 3 and not 0 < palette <= 1 << header[8]:
        raise ValueError("Missing or oversized PNG palette")
    # Bound inflation before touching any scanline, including in malformed inputs.
    expected = sum(rows)
    dec = zlib.decompressobj()
    try:
        png = dec.decompress(pixels, expected + 1)
    except zlib.error as exc:
        raise ValueError("Bad PNG compression") from exc
    if not dec.eof or dec.unused_data or len(png) != expected:
        raise ValueError("Invalid PNG image length")
    offset = 0
    for length in rows:
        if png[offset] > 4:
            raise ValueError("Invalid PNG filter")
        offset += length
