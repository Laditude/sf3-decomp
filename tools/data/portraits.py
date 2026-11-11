"""Portraits (docs/DATA_FORMATS.md "Portraits"): the dialogue faces (KAOnnn.DAT), the menu faces (FACE32*.DAT) and the
64 x 64 status portraits (FACE64*.DAT) of every disc, as CSV plus PNG, and the writer that rebuilds the files from them.

    python -I tools/data/portraits.py [--discs S1,S2,S3,PD] [--out DIR]     # extract + round trip (the default)
    python -I tools/data/portraits.py --build DIR/<disc>/portraits OUTDIR    # rebuild the files from edited CSV/PNG

Per disc, DIR/<disc>/portraits/ (DIR = Work/data; game data, never into the repository):
  kao.csv + kao/<file>_<block>.png         one row per face block: header, frame layout, the LZSS tail note
  face32.csv + face32/<file>_<entry>.png   one row per menu face (32 x 32, 8-bit)
  face32_files.csv, face32_palettes.csv    each FACE32 file's table size, storage and shared palette
  face64.csv + face64/<file>_<slot>.png    one row per 64 x 64 slot (15-bit colour)
The round trip reads the CSV and PNG files back from disk, rebuilds every portrait file and compares it with the disc;
DIR/portraits_report.txt has the results.

Pictures: a KAO block's PNG is a sheet: the face at (0, 0) and its eye and mouth frames to the right (the `frames`
column gives each frame's x, y, w, h on the sheet); its PNG palette is the block's palette. FACE32 pictures share
their file's palette (face32_palettes.csv); their PNGs carry a copy for viewing, the writer takes only the indices.
Every colour on the discs has bit 15 set; the writer sets it. Colours: 5 bits a channel, PNG value = v << 3 | v >> 2."""
import os, sys, struct, argparse, hashlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, lzss, pngio                                           # noqa: E402

SECTOR = 0x800
FRAME_GAP, SHEET_GAP = 2, 4


# ------------------------------------------------------------------------------------------------ colours
def to_rgb(c): return ((c & 31) << 3 | (c & 31) >> 2, (c >> 5 & 31) << 3 | (c >> 5 & 31) >> 2,
                       (c >> 10 & 31) << 3 | (c >> 10 & 31) >> 2)


def from_rgb(p): return 0x8000 | (p[2] >> 3) << 10 | (p[1] >> 3) << 5 | p[0] >> 3


def check_msb(colours, where):
    if any(not c & 0x8000 for c in colours):
        raise ValueError(f'{where}: a colour without bit 15 (the format would need a column for it)')


def hexw(v): return f'0x{v:04X}'


def num(s): return int(s, 0) if s else 0


def words_of(b): return list(struct.unpack(f'>{len(b) // 2}H', b))


def bytes_of(ws): return struct.pack(f'>{len(ws)}H', *ws)


def pad(b, to, fill=0xFF): return b + bytes([fill]) * (-len(b) % to)


# ------------------------------------------------------------------------------------------------ what points here
def face_table(d):
    """X022's face table (the module's last 300 x 12 bytes on S3/PD, 256 x 12 on S1/S2): face -> (file id, offset)"""
    x = d.read('X022.BIN'); cnt = 300 if d.tag in ('S3', 'PD') else 256
    out = {}
    for k in range(cnt):
        f, o, s = struct.unpack_from('>III', x, len(x) - cnt * 12 + 12 * k)
        if f != 0xFFFFFFFF: out.setdefault((d.by_index.get(f), o), []).append(k)
    return out


def face64_who(tag, name, slot):
    """(character, tier) by ENGINE_NOTES' rule, or None: A/B/C 3 placeholder slots, then 3 tiers a character
    (2 on S1, S2)"""
    letter = name[6]; per = 3 if tag in ('S3', 'PD') else 2
    if letter in 'ABC' and slot >= 3:
        c, t = divmod(slot - 3, per); return 20 * 'ABC'.index(letter) + c, t
    if letter == 'D' and per == 3 and slot >= 3:
        c, t = divmod(slot - 3, 3); return c, t
    return None


# ------------------------------------------------------------------------------------------------ KAO
KAO_HEAD = ['width', 'height'] + [f'frame{k}' for k in range(1, 10)] + ['eye_w', 'eye_h', 'mouth_w', 'mouth_h',
                                                                        'pos_a', 'pos_b']
KAO_COLS = ['file', 'block', 'offset', 'slot_size'] + KAO_HEAD + ['frames', 'png', 'lz_tail', 'faces']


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


def kao_read(d, outdir):
    rows = []; faces = face_table(d)
    os.makedirs(os.path.join(outdir, 'kao'), exist_ok=True)
    for name in sorted(n for n in d.files if n.startswith('KAO')):
        b = d.read(name); off = 0; blk = 0
        while off < len(b):
            words, end = lzss.decode(b, off)
            note = lzss.tail_note(words, b, off)
            if note is None: raise ValueError(f'{d.tag} {name} +{off:#x}: no tail note fits')
            slot = (end - off + SECTOR - 1) // SECTOR * SECTOR
            if b[end:off + slot] != b'\xff' * (off + slot - end): raise ValueError(f'{name} +{off:#x}: padding')
            h = words[:17]; pal = words[17:273]; px = bytes_of(words[273:])
            check_msb(pal, f'{d.tag} {name} +{off:#x}')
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
                rects.append(f'{x0},{y0},{pw},{ph}'); y0 += ph + FRAME_GAP
            png = f'kao/{name[:-4]}_{blk}.png'
            pngio.write(os.path.join(outdir, png), sw, sh, sheet, [to_rgb(c) for c in pal])
            r = dict(file=name, block=blk, offset=hex(off), slot_size=slot, frames=';'.join(rects), png=png,
                     lz_tail=note, faces=' '.join(str(f) for f in faces.get((name, off), [])))
            for k, col in enumerate(KAO_HEAD):
                r[col] = h[k] if col in ('width', 'height', 'eye_w', 'eye_h', 'mouth_w', 'mouth_h') else hexw(h[k])
            rows.append(r)
            off += slot; blk += 1
    return rows


def kao_write(rows, srcdir):
    """{file name: bytes} from the rows (in block order) and their PNGs"""
    out = {}
    for r in rows:
        w, h, px, pal = pngio.read(os.path.join(srcdir, r['png']))
        if pal is None: raise ValueError(f"{r['png']}: an indexed (palette) PNG is needed")
        pal = (list(pal) + [(0, 0, 0)] * 256)[:256]
        head = [num(r[c]) for c in KAO_HEAD]
        fw, fh = head[0], head[1]
        data = bytearray()
        for y in range(fh): data += bytes(px[y * w:y * w + fw])
        for rect in filter(None, r['frames'].split(';')):
            x0, y0, pw, ph = (int(v) for v in rect.split(','))
            for y in range(ph): data += bytes(px[(y0 + y) * w + x0:(y0 + y) * w + x0 + pw])
        words = head + [from_rgb(c) for c in pal] + words_of(bytes(data))
        stream = pad(lzss.encode(words, r['lz_tail']), SECTOR)
        if len(stream) > num(r['slot_size']):
            print(f"note: {r['file']} block {r['block']} grows to {len(stream):#x} bytes (X022's face table "
                  f"offsets after it must move)")
        out[r['file']] = out.get(r['file'], b'') + stream
    return out


# ------------------------------------------------------------------------------------------------ FACE32
F32_COLS = ['file', 'entry', 'offset', 'png', 'lz_tail', 'character', 'tier', 'name']
F32_FILE_COLS = ['file', 'entries', 'stored']
PAL_COLS = ['file', 'index', 'colour', 'r', 'g', 'b']


def face32_read(d, outdir):
    rows, files, pals = [], [], []
    os.makedirs(os.path.join(outdir, 'face32'), exist_ok=True)
    for name in sorted(n for n in d.files if n.startswith('FACE32')):
        b = d.read(name)
        for cnt in (256, 64):                    # the table's size: the first picture follows the table + palette
            table = struct.unpack_from(f'>{cnt}i', b, 0)
            vals = [o for o in table if o != -1]
            if vals and min(vals) == cnt * 4 + 0x200 and max(vals) < len(b): break
        else:
            raise ValueError(f'{d.tag} {name}: no offset table')
        pal = list(struct.unpack_from('>256H', b, cnt * 4))
        check_msb(pal, f'{d.tag} {name} palette')
        rgb = [to_rgb(c) for c in pal]
        for i, c in enumerate(pal):
            pals.append(dict(file=name, index=i, colour=hexw(c), r=rgb[i][0], g=rgb[i][1], b=rgb[i][2]))
        ents = sorted((o, e) for e, o in enumerate(table) if o != -1)
        stored = 'raw' if all(ents[k + 1][0] - ents[k][0] == 1024 for k in range(len(ents) - 1)) \
            and len(b) - ents[-1][0] == 1024 else 'lzss'
        files.append(dict(file=name, entries=cnt, stored=stored))
        pos = cnt * 4 + 0x200
        for o, e in ents:
            if o != pos: raise ValueError(f'{d.tag} {name}: entry {e} at {o:#x}, expected {pos:#x}')
            if stored == 'raw':
                px = list(b[o:o + 1024]); note = ''; pos = o + 1024
            else:
                words, pos = lzss.decode(b, o)
                note = lzss.tail_note(words, b, o)
                if note is None: raise ValueError(f'{d.tag} {name} entry {e}: no tail note fits')
                px = list(bytes_of(words))
            if len(px) != 1024: raise ValueError(f'{d.tag} {name} entry {e}: {len(px)} pixels')
            png = f'face32/{name[:-4]}_{e}.png'
            pngio.write(os.path.join(outdir, png), 32, 32, px, rgb)
            c, t = (e, '') if cnt == 64 else divmod(e, 4)
            known = name != 'FACE32P.DAT'
            rows.append(dict(file=name, entry=e, offset=hex(o), png=png, lz_tail=note,
                             character=c if known else '', tier=t if known else '',
                             name=d.name('characters', c) if known else ''))
        if pos != len(b): raise ValueError(f'{d.tag} {name}: {len(b) - pos} bytes after the last picture')
    return rows, files, pals


def face32_write(rows, files, pals, srcdir):
    out = {}
    for f in files:
        name, cnt = f['file'], int(f['entries'])
        pal = [0x8000] * 256
        for p in pals:
            if p['file'] == name: pal[int(p['index'])] = num(p['colour']) | 0x8000
        table = [-1] * cnt; body = bytearray(); base = cnt * 4 + 0x200
        for r in (r for r in rows if r['file'] == name):
            w, h, px, ppal = pngio.read(os.path.join(srcdir, r['png']))
            if ppal is None or (w, h) != (32, 32): raise ValueError(f"{r['png']}: a 32 x 32 indexed PNG is needed")
            table[int(r['entry'])] = base + len(body)
            body += bytes(px) if f['stored'] == 'raw' else lzss.encode(words_of(bytes(px)), r['lz_tail'])
        out[name] = struct.pack(f'>{cnt}i', *table) + bytes_of(pal) + bytes(body)
    return out


# ------------------------------------------------------------------------------------------------ FACE64
F64_COLS = ['file', 'slot', 'png', 'character', 'tier', 'name']


def face64_read(d, outdir):
    rows = []
    os.makedirs(os.path.join(outdir, 'face64'), exist_ok=True)
    for name in sorted(n for n in d.files if n.startswith('FACE64')):
        b = d.read(name)
        if len(b) % 0x2000: raise ValueError(f'{d.tag} {name}: not whole 0x2000-byte slots')
        for s in range(len(b) // 0x2000):
            ws = words_of(b[s * 0x2000:(s + 1) * 0x2000])
            check_msb(ws, f'{d.tag} {name} slot {s}')
            png = f'face64/{name[:-4]}_{s}.png'
            pngio.write(os.path.join(outdir, png), 64, 64, [to_rgb(c) for c in ws])
            who = face64_who(d.tag, name, s)
            if name[6] == 'M':
                info = dict(character='', tier='', name=f'portrait {s} (monster / NPC, parameter 0x80 | {s})')
            elif who: info = dict(character=who[0], tier=who[1], name=d.name('characters', who[0]))
            else: info = dict(character='', tier='', name='placeholder' if name[6] in 'ABCD' and s < 3 else '')
            rows.append(dict(file=name, slot=s, png=png, **info))
    return rows


def face64_write(rows, srcdir):
    out = {}
    for r in rows:
        w, h, px, pal = pngio.read(os.path.join(srcdir, r['png']))
        if (w, h) != (64, 64): raise ValueError(f"{r['png']}: 64 x 64 expected")
        if pal is not None: px = [pal[i] for i in px]
        out[r['file']] = out.get(r['file'], b'') + bytes_of([from_rgb(p) for p in px])
    return out


# ------------------------------------------------------------------------------------------------ driver
def build(srcdir):
    """every portrait file rebuilt from a portraits directory's CSV and PNG files alone"""
    rd = lambda n: common.read_csv(os.path.join(srcdir, n))[1]
    out = {}
    out.update(kao_write(rd('kao.csv'), srcdir))
    out.update(face32_write(rd('face32.csv'), rd('face32_files.csv'), rd('face32_palettes.csv'), srcdir))
    out.update(face64_write(rd('face64.csv'), srcdir))
    return out


def extract(tag, root):
    d = common.disc(tag); outdir = os.path.join(root, tag, 'portraits')
    os.makedirs(outdir, exist_ok=True)
    kao = kao_read(d, outdir)
    f32, f32files, f32pals = face32_read(d, outdir)
    f64 = face64_read(d, outdir)
    common.write_csv(os.path.join(outdir, 'kao.csv'), KAO_COLS, kao)
    common.write_csv(os.path.join(outdir, 'face32.csv'), F32_COLS, f32)
    common.write_csv(os.path.join(outdir, 'face32_files.csv'), F32_FILE_COLS, f32files)
    common.write_csv(os.path.join(outdir, 'face32_palettes.csv'), PAL_COLS, f32pals)
    common.write_csv(os.path.join(outdir, 'face64.csv'), F64_COLS, f64)
    # the round trip: from the files just written, nothing else
    built = build(outdir)
    names = sorted(n for n in d.files if n.startswith(('KAO', 'FACE32', 'FACE64')))
    same = [n for n in names if built.get(n) == d.read(n)]
    bad = [n for n in names if n not in same]
    notes = sum(1 for r in kao + f32 if r['lz_tail'])
    packed = {f['file'] for f in f32files if f['stored'] == 'lzss'}
    streams = len(kao) + sum(1 for r in f32 if r['file'] in packed)
    lines = [f'{tag}: {len(names)} files ({sum(len(d.read(n)) for n in names):,} bytes): {len(same)} rebuilt '
             f'byte-identical' + (f', DIFFERENT: {" ".join(bad)}' if bad else ''),
             f'    kao {len(kao)} blocks, face32 {len(f32)} pictures, face64 {len(f64)} slots; '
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
        f.write('Portraits: CSV + PNG -> files, compared with the disc (tools/data/portraits.py)\n\n'
                + '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
