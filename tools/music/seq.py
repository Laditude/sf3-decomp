"""Sega Saturn sound data (SEQ banks and TON tone banks), as SF3 and Shining the Holy Ark use them
(docs/MUSIC_AUDIT.md 1.4).

SEQ bank: u16 song count, u32 offsets. Song: u16 resolution, u16 tempo-event count, u16 data offset,
u16 tempo-loop offset, tempo events {u32 step, u32 us per beat}, then events from the data offset:
notes (status < 0x80, 5 bytes), 0x81 reference {u16 offset from the data start, u8 count}, 0x82 loop,
0x83 end, 0x88-0x8B gate extensions and 0x8C-0x8F time (step) extensions, Bx/Ax 4 bytes, Cx/Dx/Ex 3 bytes. Tone bank select is control
change 0x20; program change Cx.

TON: u16 offsets {mixer, velocity, PEG, PLFO tables, voice 0, voice 1, ...} (the first offset / 2 is
their count). Voice: 4 bytes (byte 2 = layers - 1), then 0x20 bytes per layer: start note, end
note, SCSP slot registers 0-10 (reg 0: bits 6-5 loop mode, bit 4 8-bit PCM, bits 3-0 sample address
19-16; reg 1 sample address 15-0, relative to the TON; reg 2 loop start, reg 3 loop end, in
samples), +0x18 direct send level/pan, +0x19 base note, +0x1A fine tune.
"""
import struct


def be16(d, o): return struct.unpack_from('>H', d, o)[0]
def be32(d, o): return struct.unpack_from('>I', d, o)[0]


def bank_offsets(d):
    return [be32(d, 2 + 4 * i) for i in range(be16(d, 0))]


def _len(d, p):
    s = d[p]
    if s < 0x80: return 5
    if s == 0x81: return 4
    if s == 0x82: return 2
    if s == 0x83 or 0x88 <= s <= 0x8F: return 1
    if s & 0xF0 in (0xB0, 0xA0): return 4
    if s & 0xF0 in (0xC0, 0xD0, 0xE0): return 3
    raise ValueError(f'unknown status {s:02X} at {p:X}')


def events(d, so):
    """Every event of the song at bank offset so, once each, in stream order: (position, bytes).
    Referenced blocks (0x81) are earlier parts of the stream, so they are not visited again."""
    p = so + be16(d, so + 4)
    while True:
        n = _len(d, p)
        yield p, d[p:p + n]
        if d[p] == 0x83: return
        p += n


def song_end(d, so):
    return max(p + len(b) for p, b in events(d, so))


def usage(d, so):
    """{program: set of keys} over the song (references followed: a block replays with the
    channel state at the time it is referenced), and the tone banks selected"""
    base = so + be16(d, so + 4)
    prog, bank, keys, banks = {}, {}, {}, set()
    def run(p, count=None):
        k = 0
        while count is None or k < count:
            s = d[p]
            if s == 0x83: return
            if s == 0x81:
                run(base + be16(d, p + 1), d[p + 3]); p += 4; k += 1; continue
            if s < 0x80: keys.setdefault(prog.get(s & 15), set()).add(d[p + 1])
            elif s & 0xF0 == 0xB0 and d[p + 1] == 0x20: bank[s & 15] = d[p + 2]; banks.add(d[p + 2])
            elif s & 0xF0 == 0xC0: prog[s & 15] = d[p + 1]
            p += _len(d, p); k += 1
    run(base)
    return keys, banks


def timing(d, so):
    """(seconds, loop (start, end) seconds or None) of the song"""
    res, nt = be16(d, so), be16(d, so + 2)
    tm, a = [], 0
    for i in range(nt):
        # an event's tempo holds for its ticks, the next starts after them (2 Nov 2026: the loop's tempo event
        # starts where the loop does, CASTTEI, ENDING, PIANOL; soundlib.tempo_map)
        dt, us = struct.unpack_from('>II', d, so + 8 + 8 * i); tm.append((a, us)); a += dt
    base = so + be16(d, so + 4)
    marks, t, text = [], 0, 0
    TIME_EXT = {0x8C: 0x100, 0x8D: 0x200, 0x8E: 0x800, 0x8F: 0x1000}   # the drivers' table (SF3 2.2.0 0x5542, SW 1.28 0x502E)
    def step(p):
        # the 0x8C-0x8F prefixes' sum goes into the step of the event after them (gate prefixes 0x88-0x8B: none)
        nonlocal text
        s = d[p]
        if s in TIME_EXT: text += TIME_EXT[s]; return 0
        if 0x88 <= s <= 0x8B: return 0
        r, text = step0(p) + text, 0
        return r
    def step0(p):
        s = d[p]
        if s < 0x80: return d[p + 4]
        if s == 0x82: return d[p + 1]
        if s & 0xF0 in (0xB0, 0xA0): return d[p + 3]
        if s & 0xF0 in (0xC0, 0xD0, 0xE0): return d[p + 2]
        return 0
    p = base
    while True:
        s = d[p]
        if s == 0x81:
            q = base + be16(d, p + 1)
            for _ in range(d[p + 3]): t += step(q); q += _len(d, q)
            p += 4; continue
        if s in (0x82, 0x83): marks.append(t)
        t += step(p)
        if s == 0x83: break
        p += _len(d, p)
    def sec(x):
        out, last, us = 0.0, 0, tm[0][1] if tm else 500000
        for a2, u in tm:
            if a2 > x: break
            out += (a2 - last) * us / res / 1e6; last, us = a2, u
        return out + (x - last) * us / res / 1e6
    return sec(t), ((sec(marks[0]), sec(marks[1])) if len(marks) >= 3 else None)


def parse_ton(d):
    offs = [be16(d, 2 * i) for i in range(be16(d, 0) // 2)]
    voices = []
    for o in offs[4:]:
        nl = struct.unpack_from('b', d, o + 2)[0] + 1
        layers = []
        for k in range(nl):
            L = d[o + 4 + 0x20 * k:o + 4 + 0x20 * (k + 1)]
            r0 = be16(L, 2)
            pcm8 = r0 >> 4 & 1
            layers.append(dict(lo=L[0], hi=L[1], raw=bytes(L), sa=(r0 & 0xF) << 16 | be16(L, 4), pcm8=pcm8,
                               lpctl=r0 >> 5 & 3, lsa=be16(L, 6), lea=be16(L, 8), base=L[0x19]))
        voices.append(dict(off=o, hdr=d[o:o + 4], layers=layers))
    return dict(tables=d[offs[0]:offs[4]], toff=[x - offs[0] for x in offs[:4]], voices=voices)


def samples16(d, layer):
    """the layer's sample data as signed 16-bit values"""
    n = layer['lea'] + 1
    if layer['pcm8']: return [v << 8 for v in struct.unpack_from(f'{n}b', d, layer['sa'])]
    return list(struct.unpack_from(f'>{n}h', d, layer['sa']))
