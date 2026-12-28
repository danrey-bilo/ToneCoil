"""Read the original, pre-pan A/B gains for the matching signed cabinet panel."""
import json
import math
import struct
import zlib

from check_catalog import COLLECTIONS


def bank_for(collection, slug):
    dsp = COLLECTIONS / collection / 'dsp'
    if collection in ('california-drive', 'crimson-flight'):
        return dsp / 'banks/cabs' / (slug + '.cab')
    if collection == 'iron-horizon':
        return dsp / 'cabs/banks' / (slug + '.cab')
    if collection == 'sunset-drive':
        return dsp / 'assets/banks' / {'mark-iii': 'mb-112.cab', 'super-sonic': 'sonic-112.cab'}[slug]
    if collection == 'velvet-room':
        return dsp / 'assets/coefficients/cabinet.bin'
    if collection == 'tweed-custom':
        return dsp / 'banks' / ('cab-' + slug + '.cab')
    raise ValueError(collection)


def add_levels(collection, slug, panel):
    data = memoryview(bank_for(collection, slug).read_bytes())
    pos = 0

    def take(size):
        nonlocal pos
        pos += size
        if pos > len(data):
            raise ValueError(f'Truncated cabinet bank: {slug}')
        return data[pos-size:pos]

    def words(n=1):
        return struct.unpack(f'<{n}I', take(4*n))

    def skip_label():
        take(words()[0])

    if take(8) != b'TCREYC01' or words()[0] != 0:
        raise ValueError(f'Unexpected cabinet bank: {slug}')
    rows, mics, rooms, count, _ = words(5)
    skip_label()
    captures = []
    for _ in range(rows):
        skip_label()
        captures.append([words(10) for _ in range(3)])
    picks = []
    for _ in range(mics + rooms):
        skip_label()
        picks.append(words(2))
    chunks = [take(words(2)[1]) for _ in range(count)]
    if pos != len(data):
        raise ValueError(f'Unexpected trailing cabinet data for {slug}')

    def gain_pair(capture):
        header = zlib.decompress(chunks[capture[2]])
        gains = struct.unpack_from('<ff', header, 20)
        pan = struct.unpack_from('<ff', header, 28)
        for gain, balance in zip(gains, pan):
            if not (math.isfinite(gain) and (gain > 0 or (gain == 0 and balance == .5))):
                raise ValueError(f'Invalid pre-pan level for {slug}')
        # One unit is 0.1 dB. Distinguish zero amplitude from an active -200 dB mic.
        return [round(200 * math.log10(a)) if a else -2010 for a in gains]

    panel = json.loads(panel)
    design = panel['equipment']
    cabinet = design.get('cabinet', design)
    if rows != len(cabinet['profileMics']):
        raise ValueError(f'Different numbers of captures and microphone pairs for {slug}')
    levels = []
    for row, rates in enumerate(captures):
        pair = gain_pair(rates[1])
        if any(gain_pair(rate) != pair for rate in rates):
            raise ValueError(f'Inconsistent levels across sample rates for {slug} profile {row}')
        levels.append(pair)
        for slot, selected in enumerate(cabinet['profileMics'][row]):
            if selected != 1 or pair[slot] == -2010:
                continue
            # A few Super-Sonic stereo pairs reuse an existing IR without a second label.
            matches = [i for i, (src, ch) in enumerate(picks[:mics], 2)
                       if all(r[3+slot] == donor[3+ch] for r, donor in zip(rates, captures[src]))]
            if not matches:
                raise ValueError(f'Missing live microphone for {slug} {row} {slot}')
            cabinet['profileMics'][row][slot] = matches[0]
    cabinet['profileMicDb10'] = levels
    return json.dumps(panel, ensure_ascii=False, separators=(',', ':')).encode('utf-8')
