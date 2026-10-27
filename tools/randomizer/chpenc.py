"""Map sprite frames into the game's sprite sets (.CHP): the encoder for the frame format tools/port/chpset.py
decodes, and a set rebuilt with new frames in a host set's shape (its entry, animation scripts and frame order).

A frame: u32 offset of its bit feed (from the frame), then a byte per run of one colour (bit 7 clear: slot of a
125-colour ring of recent literals, or 0x7D / 0x7E / 0x7F for 0x0000 / 0x8000 / 0x7FFF; set: a literal colour word,
which the decoder also stores in the ring's next slot), then the runs' lengths as Elias-gamma codes, MSB first. A
colour costs one byte while it is among the last 125 literals and two otherwise, so colours cost bytes, not a cap.

    python chpenc.py IMAGE.bin [CHARACTER ...]      re-encode every party set of the disc's characters and report
                                                    sizes against the originals (all frames must decode the same)
"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'port'))
import chpset

FIXED = {0x0000: 0x7D, 0x8000: 0x7E, 0x7FFF: 0x7F}
RING = 0x7D


def encode_frame(px):
    """pixels (15-bit colours, bit 15 = opaque, 0 = transparent; row after row) -> frame bytes"""
    ring, slot_of, bp = [None] * RING, {}, 0
    cols, bits = bytearray(), []
    i = 0
    while i < len(px):
        v, j = px[i], i + 1
        while j < len(px) and px[j] == v: j += 1
        n, i = j - i, j
        if v in FIXED: cols.append(FIXED[v])
        elif v in slot_of: cols.append(slot_of[v])
        else:
            if not v & 0x8000: raise ValueError(f'colour {v:#06x}: a stored colour must be opaque (bit 15) or 0')
            cols += struct.pack('>H', v)
            if ring[bp] is not None: del slot_of[ring[bp]]
            ring[bp] = v; slot_of[v] = bp; bp = (bp + 1) % RING
        k = n.bit_length()                      # Elias gamma: k - 1 ones, a zero, the k - 1 bits under the top one
        bits += [1] * (k - 1) + [0] + [(n >> b) & 1 for b in range(k - 2, -1, -1)]
    bits += [0] * (-len(bits) % 8)
    feed = bytes(int(''.join(map(str, bits[b:b + 8])), 2) for b in range(0, len(bits), 8))
    return struct.pack('>I', 4 + len(cols)) + bytes(cols) + feed


def from_rgba(im):
    """a PIL RGBA image -> 15-bit pixels (alpha 128 or more opaque; 5 bits a channel, as the importer's frames are)"""
    d = im.convert('RGBA').tobytes()
    return [0x8000 | (d[i + 2] >> 3) << 10 | (d[i + 1] >> 3) << 5 | d[i] >> 3 if d[i + 3] >= 128 else 0
            for i in range(0, len(d), 4)]


def layout(s):
    """(entry, script offsets, frame offsets) of a one-entry party set: its header and scripts lie below the first
    frame, its frame table below them too or after the last (10 of S3's 726 party sets)"""
    es = chpset.entries(s)
    if len(es) != 1: raise ValueError(f'{len(es)} entries in the set, expected 1')
    e = es[0]
    frames = chpset.offsets(s, e['ft'])
    scripts = chpset.offsets(s, e['at_'])
    if not frames or max([e['at_']] + scripts) >= min(frames) or min(frames) <= e['ft'] <= max(frames):
        raise ValueError('a set laid out otherwise')
    return e, scripts, frames


def rebuild(s, new_frames):
    """the set s (one entry) with its frames replaced by new_frames (pixel lists, in its frame table's order, each
    the entry's width x height): header, scripts and frame table kept, identical frames stored once, each frame
    2-byte aligned as the disc's are, the set padded to 16 bytes"""
    e, _, frames = layout(s)
    if len(new_frames) != len(frames): raise ValueError(f'{len(new_frames)} frames for a set of {len(frames)}')
    size = e['w'] * e['h']
    out = bytearray(s[:min(frames)])
    at, offs = {}, []
    for k, px in enumerate(new_frames):
        if len(px) != size: raise ValueError(f'frame {k}: {len(px)} pixels, expected {e["w"]} x {e["h"]}')
        key = tuple(px)
        if key not in at:
            at[key] = len(out); out += encode_frame(px); out += bytes(len(out) % 2)
        offs.append(at[key])
    ft = e['ft']
    if ft > min(frames):                        # the table after the frames: so again
        out += bytes(-len(out) % 4); ft = len(out); out += bytes(4 * len(offs) + 4)
        struct.pack_into('>I', out, e['at'] + 0x10, ft)
    for k, o in enumerate(offs): struct.pack_into('>I', out, ft + 4 * k, o)
    out += bytes(-len(out) % 16)
    return bytes(out)


def main():
    a = sys.argv[1:]
    if not a: print(__doc__); return 2
    sys.path.insert(0, HERE)
    from s3_swap import Disc
    import cast
    d = Disc(a[0]); t = cast.Tables(d)
    chars = [int(x, 0) for x in a[1:]] or sorted(t.cast())
    tot_old = tot_new = sets = larger = 0
    for kind, tabs in t.sprite.items():
        for name, fmt, rows in tabs:
            for c in chars:
                if c not in rows: continue
                for f, off, size in t.row_sets(name, fmt, rows[c]):
                    if size < 0x30: continue
                    s = d.read(f)[off:off + size]
                    e, _, frames = layout(s)
                    old = [chpset.decode(s, o)[0][:e['w'] * e['h']] for o in frames]
                    new = rebuild(s, old)
                    ne = chpset.entries(new)[0]
                    back = [chpset.decode(new, o)[0][:e['w'] * e['h']] for o in chpset.offsets(new, ne['ft'])]
                    if back != old: raise SystemExit(f'{f} {off:#x}: a frame decodes differently')
                    tot_old += size; tot_new += len(new); sets += 1; larger += len(new) > size
    print(f'{sets} sets re-encoded, every frame the same; {larger} larger than the original; '
          f'{tot_new} bytes against {tot_old} ({tot_new / tot_old:.4f})')


if __name__ == '__main__':
    sys.exit(main())
