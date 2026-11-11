"""Portraits (docs/DATA_FORMATS.md §6): the dialogue faces (KAOnnn.DAT), the menu faces (FACE32*.DAT) and the
64 x 64 status portraits (FACE64*.DAT) of every disc as images plus machine manifests, and the writer that rebuilds
the files from them byte for byte.

    python -I tools/data/portraits.py [--discs S1,S2,S3,PD] [--out DIR]     # extract + round trip (the default)
    python -I tools/data/portraits.py --build DIR/<disc>/portraits OUTDIR    # rebuild the files from edited images

Per disc, DIR/<disc>/portraits/ (DIR = Work/data; game data, never into the repository):
  kao/<FILE>_<block>.png       a dialogue face's sheet, 8-bit indexed with its own palette: the face at (0, 0), its
                               eye and mouth frames in a column to the right
  face32/<FILE>_<entry>.png    a menu face, 32 x 32 indexed (its file's shared palette copied in for viewing)
  face64/<FILE>_<slot>.png     a status portrait, 64 x 64 RGB
  manifests/<FILE>.json        the machine file: KAO header words, frame rectangles, slot sizes; FACE32 table size,
                               storage and the shared palette (kept here: nobody edits it as a palette, the writer takes
                               the PNGs' indices); FACE64 slot order; compression notes (all empty)
Which face, slot or menu face belongs to which character, tier or NPC is in the data tables (tools/data/art.py:
dialogue_faces, portrait_slots, monster_portraits, npc_faces). Assets are named 'KAO005.DAT:1' (a block),
'FACE64A.DAT:6' (a slot), 'FACE32A.DAT:21' (an entry). DIR/portraits_report.txt has the round trip.
Colours: 5 bits a channel, PNG value = v << 3 | v >> 2; every portrait colour has bit 15 set (the writer sets it)."""
import os, sys, struct, argparse, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, lzss, pngio, manifest                                 # noqa: E402

SECTOR = 0x800
FRAME_GAP, SHEET_GAP = 2, 4


# ------------------------------------------------------------------------------------------------ colours
def to_rgb(c): return ((c & 31) << 3 | (c & 31) >> 2, (c >> 5 & 31) << 3 | (c >> 5 & 31) >> 2,
                       (c >> 10 & 31) << 3 | (c >> 10 & 31) >> 2)


def from_rgb(p): return 0x8000 | (p[2] >> 3) << 10 | (p[1] >> 3) << 5 | p[0] >> 3


def check_msb(colours, where):
    if any(not c & 0x8000 for c in colours):
        raise ValueError(f'{where}: a colour without bit 15 (the format would need to keep it)')


def hexw(v): return f'0x{v:04X}'


def num(s): return int(s, 0) if isinstance(s, str) and s else (s or 0)


def words_of(b): return list(struct.unpack(f'>{len(b) // 2}H', b))


def bytes_of(ws): return struct.pack(f'>{len(ws)}H', *ws)


def pad(b, to, fill=0xFF): return b + bytes([fill]) * (-len(b) % to)


# ------------------------------------------------------------------------------------------------ KAO
def kao_frames(h, nbytes):
    """the frame pieces after the face: [(byte offset from the face's start, w, h)]"""
    w, ht = h[0], h[1]
    offs = sorted(set(x for x in h[2:11] if w * ht <= x < 0xFFF0))
    pts = offs + [nbytes]; out = []
    if offs and offs[0] != w * ht: raise ValueError('frames do not start after the face')
    if not offs and nbytes != w * ht: raise ValueError('data after the face but no frame offsets')
    for a, b in zip(pts, pts[1:]):
        L = b - a
        if L == h[11] * h[12]: out.append((a, h[11], h[12]))
        elif L == h[13] * h[14]: out.append((a, h[13], h[14]))
        else: out.append((a, L, 1))
    return out


def kao_read(name, b, outdir):
    """-> the file's manifest; writes its sheets"""
    blocks = []; off = 0; blk = 0
    while off < len(b):
        words, end = lzss.decode(b, off)
        note = lzss.tail_note(words, b, off)
        if note is None: raise ValueError(f'{name} +{off:#x}: no tail note fits')
        slot = (end - off + SECTOR - 1) // SECTOR * SECTOR
        if b[end:off + slot] != b'\xff' * (off + slot - end): raise ValueError(f'{name} +{off:#x}: padding')
        h = words[:17]; pal = words[17:273]; px = bytes_of(words[273:])
        check_msb(pal, f'{name} +{off:#x}')
        fw, fh = h[0], h[1]
        pieces = kao_frames(h, len(px))
        sw = fw + (SHEET_GAP + max(w for _, w, _ in pieces) if pieces else 0)
        sh = max(fh, sum(ph + FRAME_GAP for _, _, ph in pieces) - FRAME_GAP if pieces else 0)
        sheet = [0] * (sw * sh); rects = []
        for y in range(fh): sheet[y * sw:y * sw + fw] = px[y * fw:(y + 1) * fw]
        y0 = 0
        for a, pw, ph in pieces:
            x0 = fw + SHEET_GAP
            for y in range(ph): sheet[(y0 + y) * sw + x0:(y0 + y) * sw + x0 + pw] = px[a + y * pw:a + (y + 1) * pw]
            rects.append([x0, y0, pw, ph]); y0 += ph + FRAME_GAP
        png = f'kao/{name[:-4]}_{blk}.png'
        pngio.write(os.path.join(outdir, png), sw, sh, sheet, [to_rgb(c) for c in pal])
        blocks.append(dict(png=png, header=h, frames=rects, slot_size=slot, lz_tail=note))
        off += slot; blk += 1
    return dict(format='kao', file=name, blocks=blocks)


def kao_write(m, srcdir):
    out = b''
    for k, blk in enumerate(m['blocks']):
        w, h, px, pal = pngio.read(os.path.join(srcdir, blk['png']))
        if pal is None: raise ValueError(f"{blk['png']}: an indexed (palette) PNG is needed")
        pal = (list(pal) + [(0, 0, 0)] * 256)[:256]
        head = list(blk['header']); fw, fh = head[0], head[1]
        data = bytearray()
        for y in range(fh): data += bytes(px[y * w:y * w + fw])
        for x0, y0, pw, ph in blk['frames']:
            for y in range(ph): data += bytes(px[(y0 + y) * w + x0:(y0 + y) * w + x0 + pw])
        words = head + [from_rgb(c) for c in pal] + words_of(bytes(data))
        stream = pad(lzss.encode(words, blk['lz_tail']), SECTOR)
        if len(stream) > blk['slot_size']:
            print(f"note: {m['file']} block {k} grows to {len(stream):#x} bytes (the blocks after it move: the "
                  f"dialogue_faces table follows)")
        out += stream
    return out


def kao_places(m):
    """[(offset, slot size)] of a KAO manifest's blocks as the file holds them"""
    out, o = [], 0
    for blk in m['blocks']:
        out.append((o, blk['slot_size'])); o += blk['slot_size']
    return out


# ------------------------------------------------------------------------------------------------ FACE32
def face32_read(name, b, outdir):
    for cnt in (256, 64):                        # the table's size: the first picture follows the table + palette
        table = struct.unpack_from(f'>{cnt}i', b, 0)
        vals = [o for o in table if o != -1]
        if vals and min(vals) == cnt * 4 + 0x200 and max(vals) < len(b): break
    else:
        raise ValueError(f'{name}: no offset table')
    pal = list(struct.unpack_from('>256H', b, cnt * 4))
    check_msb(pal, f'{name} palette')
    rgb = [to_rgb(c) for c in pal]
    ents = sorted((o, e) for e, o in enumerate(table) if o != -1)
    stored = 'raw' if all(ents[k + 1][0] - ents[k][0] == 1024 for k in range(len(ents) - 1)) \
        and len(b) - ents[-1][0] == 1024 else 'lzss'
    pos = cnt * 4 + 0x200; pics = []
    for o, e in ents:
        if o != pos: raise ValueError(f'{name}: entry {e} at {o:#x}, expected {pos:#x}')
        if stored == 'raw':
            px = list(b[o:o + 1024]); note = ''; pos = o + 1024
        else:
            words, pos = lzss.decode(b, o)
            note = lzss.tail_note(words, b, o)
            if note is None: raise ValueError(f'{name} entry {e}: no tail note fits')
            px = list(bytes_of(words))
        if len(px) != 1024: raise ValueError(f'{name} entry {e}: {len(px)} pixels')
        png = f'face32/{name[:-4]}_{e}.png'
        pngio.write(os.path.join(outdir, png), 32, 32, px, rgb)
        pics.append(dict(entry=e, png=png, lz_tail=note))
    if pos != len(b): raise ValueError(f'{name}: {len(b) - pos} bytes after the last picture')
    return dict(format='face32', file=name, entries=cnt, stored=stored, palette=pal, pictures=pics)


def face32_write(m, srcdir):
    cnt = m['entries']; table = [-1] * cnt; body = bytearray(); base = cnt * 4 + 0x200
    for p in m['pictures']:
        w, h, px, ppal = pngio.read(os.path.join(srcdir, p['png']))
        if ppal is None or (w, h) != (32, 32): raise ValueError(f"{p['png']}: a 32 x 32 indexed PNG is needed")
        table[p['entry']] = base + len(body)
        body += bytes(px) if m['stored'] == 'raw' else lzss.encode(words_of(bytes(px)), p['lz_tail'])
    return struct.pack(f'>{cnt}i', *table) + bytes_of([c | 0x8000 for c in m['palette']]) + bytes(body)


# ------------------------------------------------------------------------------------------------ FACE64
def face64_read(name, b, outdir):
    if len(b) % 0x2000: raise ValueError(f'{name}: not whole 0x2000-byte slots')
    slots = []
    for s in range(len(b) // 0x2000):
        ws = words_of(b[s * 0x2000:(s + 1) * 0x2000])
        check_msb(ws, f'{name} slot {s}')
        png = f'face64/{name[:-4]}_{s}.png'
        pngio.write(os.path.join(outdir, png), 64, 64, [to_rgb(c) for c in ws])
        slots.append(png)
    return dict(format='face64', file=name, slots=slots)


def face64_write(m, srcdir):
    out = b''
    for png in m['slots']:
        w, h, px, pal = pngio.read(os.path.join(srcdir, png))
        if (w, h) != (64, 64): raise ValueError(f'{png}: 64 x 64 expected')
        if pal is not None: px = [pal[i] for i in px]
        out += bytes_of([from_rgb(p) for p in px])
    return out


# ------------------------------------------------------------------------------------------------ driver
READ = dict(KAO=kao_read, FACE32=face32_read, FACE64=face64_read)
WRITE = dict(kao=kao_write, face32=face32_write, face64=face64_write)


def is_portrait(n): return n.startswith(('KAO', 'FACE32', 'FACE64'))


def build(srcdir):
    """every portrait file rebuilt from a portraits directory's manifests and images alone"""
    return {n: WRITE[m['format']](m, srcdir) for n, m in manifest.all_in(srcdir).items()}


def extract(tag, root):
    d = common.disc(tag); outdir = os.path.join(root, tag, 'portraits')
    for sub in ('kao', 'face32', 'face64'): os.makedirs(os.path.join(outdir, sub), exist_ok=True)
    for f in os.listdir(outdir):                           # the CSVs of the first layout (11 Nov): gone
        if f.endswith('.csv'): os.remove(os.path.join(outdir, f))
    names = sorted(n for n in d.files if is_portrait(n))
    counts = dict(kao=0, face32=0, face64=0); notes = streams = 0
    for n in names:
        m = READ[next(k for k in READ if n.startswith(k))](n, d.read(n), outdir)
        manifest.write(manifest.path(outdir, n), m)
        if m['format'] == 'kao':
            counts['kao'] += len(m['blocks']); streams += len(m['blocks']); notes += sum(1 for b in m['blocks'] if b['lz_tail'])
        elif m['format'] == 'face32':
            counts['face32'] += len(m['pictures'])
            if m['stored'] == 'lzss':
                streams += len(m['pictures']); notes += sum(1 for p in m['pictures'] if p['lz_tail'])
        else: counts['face64'] += len(m['slots'])
    built = build(outdir)                                  # the round trip: from the files just written
    bad = [n for n in names if built.get(n) != d.read(n)]
    lines = [f'{tag}: {len(names)} files ({sum(len(d.read(n)) for n in names):,} bytes): {len(names) - len(bad)} rebuilt '
             f'byte-identical' + (f', DIFFERENT: {" ".join(bad)}' if bad else ''),
             f'    kao {counts["kao"]} blocks, face32 {counts["face32"]} pictures, face64 {counts["face64"]} slots; '
             f'{streams} LZSS streams, {notes} with a tail note']
    return lines, not bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(common.TAGS))
    ap.add_argument('--out', default=common.WORK_DATA)
    ap.add_argument('--build', nargs=2, metavar=('SRC', 'OUTDIR'), help='rebuild the files from SRC into OUTDIR')
    a = ap.parse_args()
    if a.build:
        os.makedirs(a.build[1], exist_ok=True)
        for n, b in build(a.build[0]).items():
            with open(os.path.join(a.build[1], n), 'wb') as f: f.write(b)
            print(n, len(b), hashlib.sha1(b).hexdigest())
        return
    report, ok = [], True
    for tag in a.discs.split(','):
        lines, good = extract(tag, a.out); ok &= good
        print('\n'.join(lines)); report += lines
    with open(os.path.join(a.out, 'portraits_report.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('Portraits: images + manifests -> files, compared with the disc (tools/data/portraits.py)\n\n'
                + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
