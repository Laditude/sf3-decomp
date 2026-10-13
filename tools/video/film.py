"""Generate placeholder Sega FILM (.CPK) files from scratch: Cinepak ('cvid') video, no audio.
The frame layout mirrors what the Saturn-era encoder wrote (checked against the disc files):
- frame: flags(1: 0 key / 1 inter) len24 (= frame bytes - 8) w(2) h(2) nstrips(2) + 2 zero bytes
- strips of 112 lines: id 0x1000 (first key strip) / 0x1100, size, y0=0, x0=0, y1=112, x1=w
- key strip: [0x2000 V4 codebook, 1 black entry | 0x2100 empty], [0x2200 / 0x2300 empty], 0x3000 all-V4 index 0
- inter strip: 0x2100 empty, 0x2300 empty, 0x3100 all-skip flags
Content is generated (black); no data copied from the discs.
"""
import struct

STRIP_H = 112


def _blocks(w, h): return (w // 4) * (h // 4)


def key_frame(w, h):
    strips = []
    nstrips = (h + STRIP_H - 1) // STRIP_H
    for s in range(nstrips):
        sh = min(STRIP_H, h - s * STRIP_H); nb = _blocks(w, sh)
        if s == 0:
            cb = struct.pack('>HH', 0x2000, 12) + bytes(8) + struct.pack('>HH', 0x2200, 4)
        else:
            cb = struct.pack('>HH', 0x2100, 4) + struct.pack('>HH', 0x2300, 4)
        vec = bytearray()
        for g in range(0, nb, 32):
            n = min(32, nb - g)
            vec += struct.pack('>I', (0xFFFFFFFF << (32 - n)) & 0xFFFFFFFF) + bytes(4 * n)
        vec = struct.pack('>HH', 0x3000, 4 + len(vec)) + vec
        body = cb + vec
        strips.append(struct.pack('>HHHHHH', 0x1000 if s == 0 else 0x1100, 12 + len(body), 0, 0, sh, w) + body)
    return _frame(0, w, h, strips)


def inter_frame(w, h):
    strips = []
    nstrips = (h + STRIP_H - 1) // STRIP_H
    for s in range(nstrips):
        sh = min(STRIP_H, h - s * STRIP_H); nb = _blocks(w, sh)
        vec = bytes(4 * ((nb + 31) // 32))
        body = (struct.pack('>HH', 0x2100, 4) + struct.pack('>HH', 0x2300, 4)
                + struct.pack('>HH', 0x3100, 4 + len(vec)) + vec)
        strips.append(struct.pack('>HHHHHH', 0x1100, 12 + len(body), 0, 0, sh, w) + body)
    return _frame(1, w, h, strips)


def _frame(flags, w, h, strips):
    data = b''.join(strips)
    total = 12 + len(data)
    return bytes([flags]) + (total - 8).to_bytes(3, 'big') + struct.pack('>HHH', w, h, len(strips)) + b'\0\0' + data


def film(w, h, base, seconds, fps, keyint=0):
    """One black clip of `seconds`: a key frame, then all-skip inter frames at `fps` (fps=0: one frame
    lasting the whole clip). keyint: key frame every N frames (0 = only the first)."""
    if fps:
        n = max(1, round(seconds * fps)); dur = round(base / fps)
    else:
        n = 1; dur = max(1, round(seconds * base))
    kf, inf = key_frame(w, h), inter_frame(w, h)
    samples, data, t = [], bytearray(), 0
    for i in range(n):
        key = i == 0 or (keyint and i % keyint == 0)
        fr = kf if key else inf
        samples.append((len(data), len(fr), (t if key else (t | 0x80000000)), dur))
        data += fr; t += dur
    hl = 16 + 32 + 16 + 16 * len(samples)
    out = bytearray(b'FILM' + struct.pack('>I', hl) + b'1.09' + bytes(4))
    out += b'FDSC' + struct.pack('>I', 0x20) + b'cvid' + struct.pack('>II', h, w) + bytes([24, 0, 0, 0]) + bytes(8)
    out += b'STAB' + struct.pack('>III', 16 + 16 * len(samples), base, len(samples))
    for s in samples: out += struct.pack('>IIII', *s)
    assert len(out) == hl
    return bytes(out + data)


def pad_sector(b): return b + bytes(-len(b) % 2048)


def concat(clips):
    """Sector-aligned concatenation; returns (bytes, sector offsets)."""
    out, offs = bytearray(), []
    for c in clips:
        offs.append(len(out) // 2048); out += pad_sector(c)
    return bytes(out), offs
