"""Sprite sheets (docs/DATA_FORMATS.md "chr / chp"): every X*.CHR and *.CHP file of a disc as CSV plus one PNG per
sheet, and the writer that rebuilds the files from them byte for byte.

    python -I tools/data/sprites.py [--discs S1,S2,S3,PD] [--files PREFIX] [--out DIR]   # extract + round trip
    python -I tools/data/sprites.py --build DIR/<disc>/sprites OUTDIR                     # rebuild from edited CSV/PNG

The format. A file holds sheets, each starting on a 0x800-byte sector (a CHR file: one sheet, the room's, cutscene's or
battle's; a CHP file: one per set, X007 / X022 / X008 point at them by sector). A sheet: 0x18-byte entries {u16 sprite
id, u16 width, u16 height, u8 directions, u8 vertical offset, u8 ?, u8 shadow diameter, u8 promotion, u8 pad, u32
scale (16.16), u32 frame table, u32 animation table} up to an entry with id 0xFFFF; animation tables (u32 script
offsets, 0 ended; on the discs zero-filled to 64 bytes), scripts ({u16 frame or command, u16 time or parameter} up
to a command F2 stop, FE goto, FF next animation; F1 sets the directions, others take a parameter), frame tables (u32
frame offsets, two 0 words), frames (u32 offset of the run-length feed, a byte per run: a colour of the 125 last
literals or 0x7D-0x7F for 0x0000 / 0x8000 / 0x7FFF, or a literal colour word with bit 15 set; then the runs'
lengths as Elias-gamma codes; tools/randomizer/chpenc.py, whose encoder writes the disc's frames byte for byte).
Offsets count from the sheet's start. Between pieces: frames on even offsets (0xFF fill), the rest on multiples of
4 (zero fill). After a sheet: 0xFF to even, zeros to 4, 4 zero bytes; then to the next sector what the original
tool's sector buffer still held: the bytes 0x800 before (reproduced; in a file's first sector they are stored).

The editable form, DIR/<disc>/sprites/ (DIR = Work/data; game data, never into the repository):
  sprite_files.csv    file, length, head (bytes before the first sheet, hex; usually none)
  sprite_sheets.csv   file, sheet, offset, layout (the pieces in file order; '~hex' a gap other than the fill rule,
                      'X@Y+n' a piece inside another), tail ('' the rule, else 'raw:hex'), png, end_raw
  sprite_entries.csv  one row per entry: id, size, directions, ..., its frame table (T#) and animation table (A#)
  sprite_tables.csv   one row per table: kind (frames / anims), items (F# / S# in order), size (bytes taken)
  sprite_scripts.csv  one row per script: steps 'frame:time ... 0xF2:0'
  sprite_frames.csv   one row per frame: its rectangle on the sheet's PNG (x, y, width, height), raw (unused: the
                      encoder writes every disc frame)
  sprites/<FILE>_<sheet>.png   the sheet's frames, RGBA: alpha 255 = bit 15 set, 0 = colour 0, 128 = a colour
                      without bit 15 (none on the discs so far); 5 bits a channel (v << 3 | v >> 2)."""
import os, sys, struct, argparse, hashlib, zlib, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common                                                           # noqa: E402

SECTOR = 0x800
ENDS = (0xF2, 0xFE, 0xFF)
FIXED = {0x0000: 0x7D, 0x8000: 0x7E, 0x7FFF: 0x7F}
RING = 0x7D
PNG_W = 512
rd16 = lambda d, o: struct.unpack_from('>H', d, o)[0]
rd32 = lambda d, o: struct.unpack_from('>I', d, o)[0]


# ------------------------------------------------------------------------------------------------ frame codec
def decode_frame(s, off):
    """-> (pixels, bytes the frame takes)"""
    feedp = rd32(s, off); pos = off + 4; end = off + feedp
    ring = [0] * 0x80; ring[0x7E] = 0x8000; ring[0x7F] = 0x7FFF; bp = 0; out = []
    st = [0x8000, feedp]

    def bit():
        if st[0] == 0x8000:
            st[0] = (s[off + st[1]] << 8) | 0x80; st[1] += 1
        b = st[0] & 0x8000; st[0] = (st[0] << 1) & 0xFFFF
        return 1 if b else 0
    while pos < end:
        b = s[pos]; pos += 1
        if b & 0x80:
            v = (b << 8) | s[pos]; pos += 1; ring[bp] = v; bp = (bp + 1) % RING
        else: v = ring[b]
        n = 1
        while bit(): n += 1
        c = 1
        for _ in range(n - 1): c = (c << 1) | bit()
        out += [v] * c
    return out, max(st[1], end - off)


def encode_frame(px):
    """pixels (16-bit words) -> frame bytes (SF3's own choices: tools/randomizer/chpenc.py)"""
    ring, slot_of, bp = [None] * RING, {}, 0
    cols, bits = bytearray(), []
    i, n_px = 0, len(px)
    while i < n_px:
        v, j = px[i], i + 1
        while j < n_px and px[j] == v: j += 1
        n, i = j - i, j
        if v in FIXED: cols.append(FIXED[v])
        elif v in slot_of: cols.append(slot_of[v])
        else:
            if not v & 0x8000: raise ValueError(f'colour {v:#06x}: a literal colour needs bit 15')
            cols += struct.pack('>H', v)
            if ring[bp] is not None: del slot_of[ring[bp]]
            ring[bp] = v; slot_of[v] = bp; bp = (bp + 1) % RING
        k = n.bit_length()
        bits += [1] * (k - 1) + [0] + [(n >> b) & 1 for b in range(k - 2, -1, -1)]
    bits += [0] * (-len(bits) % 8)
    feed = bytes(int(''.join(map(str, bits[b:b + 8])), 2) for b in range(0, len(bits), 8))
    return struct.pack('>I', 4 + len(cols)) + bytes(cols) + feed


# ------------------------------------------------------------------------------------------------ RGBA PNG (fast)
def _lut():
    e = lambda c: (c << 3) | (c >> 2)
    out = []
    for v in range(0x10000):
        r, g, b = e(v & 31), e(v >> 5 & 31), e(v >> 10 & 31)
        a = 255 if v & 0x8000 else (0 if v == 0 else 128)
        out.append(bytes((r, g, b, a)) if a else b'\0\0\0\0')
    return out


_TO_RGBA = None


def png_write(path, w, h, px):
    global _TO_RGBA
    if _TO_RGBA is None: _TO_RGBA = _lut()
    t = _TO_RGBA
    raw = b''.join(b'\0' + b''.join(t[v] for v in px[y * w:(y + 1) * w]) for y in range(h))
    ch = lambda k, d: struct.pack('>I', len(d)) + k + d + struct.pack('>I', zlib.crc32(k + d) & 0xFFFFFFFF)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)) +
                ch(b'IDAT', zlib.compress(raw, 6)) + ch(b'IEND', b''))


def _paeth(a, b, c):
    p = a + b - c; pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
    return a if pa <= pb and pa <= pc else (b if pb <= pc else c)


def png_read(path):
    """(w, h, 16-bit pixels) of an 8-bit RGBA or RGB PNG: alpha >= 192 bit 15 set, 64-191 a colour without it, below 0"""
    with open(path, 'rb') as f: d = f.read()
    if d[:8] != b'\x89PNG\r\n\x1a\n': raise ValueError(f'{path}: not a PNG')
    pos = 8; idat = []; plte = trns = None
    while pos < len(d):
        n, k = struct.unpack_from('>I4s', d, pos); body = d[pos + 8:pos + 8 + n]; pos += 12 + n
        if k == b'IHDR': w, h, depth, ctype, _, _, inter = struct.unpack('>IIBBBBB', body)
        elif k == b'IDAT': idat.append(body)
        elif k == b'PLTE': plte = body
        elif k == b'tRNS': trns = body
        elif k == b'IEND': break
    if depth != 8 or inter or ctype not in (2, 3, 6):
        raise ValueError(f'{path}: an 8-bit RGBA, RGB or palette PNG without interlacing is needed')
    bpp = {2: 3, 3: 1, 6: 4}[ctype]; stride = w * bpp
    raw = zlib.decompress(b''.join(idat)); prev = bytearray(stride); rows = []
    for y in range(h):
        ft = raw[y * (stride + 1)]; line = bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        if ft:
            for i in range(stride):
                a = line[i - bpp] if i >= bpp else 0; b = prev[i]; c = prev[i - bpp] if i >= bpp else 0
                if ft == 1: line[i] = (line[i] + a) & 255
                elif ft == 2: line[i] = (line[i] + b) & 255
                elif ft == 3: line[i] = (line[i] + ((a + b) >> 1)) & 255
                elif ft == 4: line[i] = (line[i] + _paeth(a, b, c)) & 255
        rows.append(line); prev = line
    cache = {}

    def val(q):
        v = cache.get(q)
        if v is None:
            r, g, b, a = q
            v = 0 if a < 64 else ((b >> 3) << 10 | (g >> 3) << 5 | r >> 3) | (0x8000 if a >= 192 else 0)
            cache[q] = v
        return v
    px = []
    for line in rows:
        if ctype == 6: px += [val(bytes(line[4 * x:4 * x + 4])) for x in range(w)]
        elif ctype == 2: px += [val(bytes(line[3 * x:3 * x + 3]) + b'\xff') for x in range(w)]
        else:
            px += [val(plte[3 * i:3 * i + 3] + bytes((trns[i] if trns and i < len(trns) else 255,))) for i in line]
    return w, h, px


# ------------------------------------------------------------------------------------------------ reading a sheet
def header_ok(s, o):
    """a sheet starts here (sf3tools' test: an end entry, or a plausible first entry)"""
    if o + 0x18 > len(s): return False
    sid, w, h = struct.unpack_from('>HHH', s, o)
    if sid == 0xFFFF: return not any(s[o + 4:o + 0x18])
    scale, ft, at = struct.unpack_from('>III', s, o + 12)
    return sid < 0x800 and 0 < w < 0x200 and 0 < h < 0x200 and ft < 0xC0000 and at < 0xC0000 and \
        0x500 < scale < 0x30000 and s[o + 6] > 0


def script_len(s, o, limit):
    p = o
    while p < limit:
        if p + 4 > len(s): raise ValueError(f'a script at {o:#x} runs past the end')
        c = rd16(s, p); p += 4
        if c in ENDS: break
    return p - o


def table_items(s, o):
    out = []
    while rd32(s, o + 4 * len(out)): out.append(rd32(s, o + 4 * len(out)))
    return out


class Sheet:
    """one sheet: pieces with offsets relative to its start"""
    def __init__(self, s, base):
        self.base = base
        sh = memoryview(s)[base:]
        o = 0; ents = []
        while rd16(sh, o) != 0xFFFF:
            ents.append(o); o += 0x18
        self.end_raw = bytes(sh[o + 2:o + 0x18])
        self.entries = [bytes(sh[e:e + 0x18]) for e in ents]
        p = {0: ('E', o + 0x18)}
        fts = sorted({rd32(r, 0x10) for r in self.entries}); ats = sorted({rd32(r, 0x14) for r in self.entries})
        frames, scripts = set(), set()
        for t in fts:
            it = table_items(sh, t); frames.update(it); p[t] = ('T', 4 * len(it) + 4)
        for t in ats:
            it = table_items(sh, t); scripts.update(it); p[t] = ('A', 4 * len(it) + 4)
        self.px = {}
        for f in frames:
            if f in p: raise ValueError(f'frame at {f:#x} is also a {p[f][0]}')
            px, n = decode_frame(sh, f); p[f] = ('F', n); self.px[f] = px
        starts = sorted(set(p) | scripts)
        for sc in scripts:                  # to its end command, or to the next piece (a script running into another)
            if sc in p: continue
            nxt = next((x for x in starts if x > sc), len(sh))
            p[sc] = ('S', script_len(sh, sc, nxt))
        order = sorted(p)
        # names by kind and order
        cnt = collections.Counter(); self.name = {}
        for o_ in order:
            k = p[o_][0]
            self.name[o_] = k if k == 'E' else f'{k}{cnt[k]}'
            cnt[k] += 1
        # tables take the zeros after them (to the next piece; the last frame table one more 0 word)
        size = {o_: p[o_][1] for o_ in order}
        for i, o_ in enumerate(order):
            if p[o_][0] in 'AT':
                e = o_ + size[o_]
                nxt = order[i + 1] if i + 1 < len(order) else None
                if nxt is not None and nxt >= e and not any(sh[e:nxt]): e = nxt
                elif nxt is None and p[o_][0] == 'T' and e + 4 <= len(sh) and not any(sh[e:e + 4]): e += 4
                size[o_] = e - o_
        self.order, self.kind, self.size = order, {o_: p[o_][0] for o_ in order}, size
        self.end = max(o_ + size[o_] for o_ in order)
        self.data = bytes(sh[:self.end])
        self.fts, self.ats = fts, ats

    def items(self, o): return table_items(self.data, o)

    def layout(self):
        """the layout string and whether every gap follows the rule"""
        toks = []; pos = 0; host = None
        for o in self.order:
            nm = self.name[o]
            if o < pos:                               # inside an earlier piece
                h = max((x for x in self.order if x <= o and x + self.size[x] > o and x != o), default=None)
                toks.append(f'{nm}@{self.name[h]}+{o - h}')
                pos = max(pos, o + self.size[o]); continue
            g = self.data[pos:o]
            if g != rule_gap(pos, self.kind[o]): toks.append('~' + g.hex())
            toks.append(nm); pos = o + self.size[o]
        return ' '.join(toks)


def rule_gap(a, kind):
    g = b'\xff' if a % 2 else b''
    if kind != 'F': g += bytes(-(a + len(g)) % 4)
    return g


def std_tail(a):
    t = b'\xff' if a % 2 else b''
    return t + bytes(-(a + len(t)) % 4) + bytes(4)


def filler(out, a, b, raw=None):
    """the bytes from a to b after a sheet (out: the file so far, ending at a)"""
    if raw is not None: return raw
    t = bytearray(std_tail(a)[:b - a])
    buf = bytearray(out) + t
    for p in range(a + len(t), b):
        buf.append(buf[p - SECTOR] if p >= SECTOR else 0)
    return bytes(buf[a:b])


def sheets_of(s):
    out = []; o = 0; limit = 0
    while o + 0x18 <= len(s):
        if o >= limit and header_ok(s, o):
            sh = Sheet(s, o); out.append(sh); limit = o + sh.end
        o += SECTOR
    return out


# ------------------------------------------------------------------------------------------------ CSV columns
FILE_COLS = ['file', 'length', 'sheets', 'head']
SHEET_COLS = ['file', 'sheet', 'offset', 'entries', 'end', 'layout', 'tail', 'png', 'end_raw']
ENTRY_COLS = ['file', 'sheet', 'entry', 'id', 'width', 'height', 'directions', 'v_offset', 'unknown8', 'shadow',
              'promotion', 'pad', 'scale', 'frames', 'anims']
TABLE_COLS = ['file', 'sheet', 'table', 'kind', 'size', 'items']
SCRIPT_COLS = ['file', 'sheet', 'script', 'steps']
FRAME_COLS = ['file', 'sheet', 'frame', 'x', 'y', 'width', 'height', 'bytes', 'raw']


def fmt_steps(b):
    out = []
    for k in range(0, len(b), 4):
        a, t = struct.unpack_from('>HH', b, k)
        out.append(f'{a}:{t}' if a < 0xF1 or a == 0xFC else f'0x{a:02X}:{t}')
    return ' '.join(out)


def parse_steps(s):
    return b''.join(struct.pack('>HH', *(int(x, 0) for x in tok.split(':'))) for tok in s.split())


def pack_png(dims):
    """[(w, h)] -> ([(x, y)], sheet w, sheet h): rows left to right, 2 pixels apart"""
    W = max([PNG_W] + [w for w, h in dims]); x = y = rowh = 0; out = []
    for w, h in dims:
        if x and x + w > W: x, y, rowh = 0, y + rowh + 2, 0
        out.append((x, y)); x += w + 2; rowh = max(rowh, h)
    return out, W, (y + rowh) if dims else 1


def read_file(tag, name, s, outdir, rows):
    shs = sheets_of(s)
    head = s[:shs[0].base] if shs else s
    rows['files'].append(dict(file=name, length=len(s), sheets=len(shs), head=head.hex()))
    for k, sh in enumerate(shs):
        nxt = shs[k + 1].base if k + 1 < len(shs) else len(s)
        a = sh.base + sh.end
        tail = '' if filler(s[:a], a, nxt) == s[a:nxt] else 'raw:' + s[a:nxt].hex()
        # frames: size from the first entry whose table lists them
        dims = {}
        for r in sh.entries:
            w, h = struct.unpack_from('>HH', r, 2)
            for f in sh.items(rd32(r, 0x10)):
                dims.setdefault(f, (w, h))
        fr = [o for o in sh.order if sh.kind[o] == 'F']
        fd = []
        for f in fr:
            w, h = dims[f]
            if w * h != len(sh.px[f]): w, h = len(sh.px[f]), 1
            fd.append((w, h))
        pos, W, H = pack_png(fd)
        png = f'sprites/{name.replace(".", "_")}_{k}.png'
        canvas = [0] * (W * H)
        for f, (w, h), (x, y) in zip(fr, fd, pos):
            p = sh.px[f]
            for yy in range(h): canvas[(y + yy) * W + x:(y + yy) * W + x + w] = p[yy * w:(yy + 1) * w]
            enc = encode_frame(p)
            raw = '' if enc == sh.data[f:f + sh.size[f]] else sh.data[f:f + sh.size[f]].hex()
            rows['frames'].append(dict(file=name, sheet=k, frame=sh.name[f], x=x, y=y, width=w, height=h,
                                       bytes=sh.size[f], raw=raw))
        if fr: png_write(os.path.join(outdir, png), W, H, canvas)
        rows['sheets'].append(dict(file=name, sheet=k, offset=hex(sh.base), entries=len(sh.entries), end=hex(sh.end),
                                   layout=sh.layout(), tail=tail, png=png if fr else '',
                                   end_raw='' if not any(sh.end_raw) else sh.end_raw.hex()))
        for i, r in enumerate(sh.entries):
            sid, w, h, dirs, vo, u8, shd, pro, pad, scale, ft, at = struct.unpack('>HHHBBBBBBIII', r)
            rows['entries'].append(dict(file=name, sheet=k, entry=i, id=f'0x{sid:03X}', width=w, height=h,
                                        directions=dirs, v_offset=vo, unknown8=u8, shadow=shd, promotion=pro, pad=pad,
                                        scale=f'0x{scale:05X}', frames=sh.name[ft], anims=sh.name[at]))
        for o in sh.order:
            kd = sh.kind[o]
            if kd in 'AT':
                rows['tables'].append(dict(file=name, sheet=k, table=sh.name[o], kind='frames' if kd == 'T' else 'anims',
                                           size=sh.size[o], items=' '.join(sh.name[x] for x in sh.items(o))))
            elif kd == 'S':
                rows['scripts'].append(dict(file=name, sheet=k, script=sh.name[o],
                                            steps=fmt_steps(sh.data[o:o + sh.size[o]])))
    return shs


# ------------------------------------------------------------------------------------------------ writer
def build_sheet(srow, ents, tabs, scrs, frs, srcdir):
    """one sheet's bytes from its rows"""
    body = {}                                                         # piece name -> bytes (tables: size only)
    for r in scrs: body[r['script']] = parse_steps(r['steps'])
    if frs:
        w, h, px = png_read(os.path.join(srcdir, srow['png']))
        for r in frs:
            x, y, fw, fh = (int(r[c]) for c in ('x', 'y', 'width', 'height'))
            p = []
            for yy in range(fh): p += px[(y + yy) * w + x:(y + yy) * w + x + fw]
            enc = encode_frame(p)
            if r['raw']:
                old = bytes.fromhex(r['raw'])
                if decode_frame(old, 0)[0] == p: enc = old
            body[r['frame']] = enc
    tsize = {r['table']: int(r['size']) for r in tabs}
    n_ent = len(ents)
    body['E'] = bytes(0x18 * (n_ent + 1))
    for t, sz in tsize.items(): body[t] = bytes(sz)
    # positions
    pos, at, last = 0, {}, None
    toks = srow['layout'].split()
    gap = None
    for tok in toks:
        if tok.startswith('~'): gap = bytes.fromhex(tok[1:]); continue
        if '@' in tok:
            nm, rest = tok.split('@'); hn, delta = rest.split('+')
            at[nm] = at[hn] + int(delta); pos = max(pos, at[nm] + len(body[nm])); continue
        g = gap if gap is not None else rule_gap(pos, tok[0])
        gap = None
        at[tok] = pos + len(g); pos = at[tok] + len(body[tok])
    out = bytearray(pos); gap = None; pos = 0
    for tok in toks:
        if tok.startswith('~'): gap = bytes.fromhex(tok[1:]); continue
        if '@' in tok: continue
        g = gap if gap is not None else rule_gap(pos, tok[0])
        gap = None
        out[pos:pos + len(g)] = g; pos += len(g)
        out[pos:pos + len(body[tok])] = body[tok]; pos += len(body[tok])
    # entries and tables, now that the places are known
    for r in sorted(ents, key=lambda r: int(r['entry'])):
        i = int(r['entry'])
        rec = struct.pack('>HHHBBBBBBIII', int(r['id'], 0), int(r['width']), int(r['height']), int(r['directions']),
                          int(r['v_offset']), int(r['unknown8']), int(r['shadow']), int(r['promotion']), int(r['pad']),
                          int(r['scale'], 0), at[r['frames']], at[r['anims']])
        out[at['E'] + 0x18 * i:at['E'] + 0x18 * (i + 1)] = rec
    end = bytes.fromhex(srow['end_raw']) if srow['end_raw'] else bytes(0x16)
    out[at['E'] + 0x18 * n_ent:at['E'] + 0x18 * (n_ent + 1)] = b'\xff\xff' + end
    for r in tabs:
        o = at[r['table']]
        for k, it in enumerate(r['items'].split()): struct.pack_into('>I', out, o + 4 * k, at[it])
    # pieces inside others must read the same bytes they did
    for tok in toks:
        if '@' in tok:
            nm = tok.split('@')[0]
            if nm in body and nm[0] in 'SF' and bytes(out[at[nm]:at[nm] + len(body[nm])]) != body[nm]:
                raise ValueError(f"{srow['file']} sheet {srow['sheet']}: {nm} no longer matches the piece it sits in")
    return bytes(out)


def build(srcdir):
    rd = lambda n: common.read_csv(os.path.join(srcdir, n))[1]
    files, sheets, ents, tabs, scrs, frs = (rd(f'sprite_{n}.csv') for n in
                                            ('files', 'sheets', 'entries', 'tables', 'scripts', 'frames'))
    group = lambda rows: collections.defaultdict(list, {k: v for k, v in _groups(rows).items()})
    E, T, S, F = group(ents), group(tabs), group(scrs), group(frs)
    by_file = collections.defaultdict(list)
    for r in sheets: by_file[r['file']].append(r)
    out = {}
    for f in files:
        name = f['file']; length = int(f['length'])
        b = bytearray(bytes.fromhex(f['head']))
        shs = sorted(by_file[name], key=lambda r: int(r['sheet']))
        prev = None
        for r in shs:
            key = (name, r['sheet'])
            data = build_sheet(r, E[key], T[key], S[key], F[key], srcdir)
            off = int(r['offset'], 0)
            if prev is not None:
                a = len(b)
                if off < a + len(std_tail(a)):
                    off = (a + len(std_tail(a)) + SECTOR - 1) // SECTOR * SECTOR
                    print(f'note: {name} sheet {r["sheet"]} moves to {off:#x} (its tables\' sectors must follow)')
                b += filler(b, a, off, _raw(prev['tail'], off - a))
            elif off != len(b): raise ValueError(f'{name}: the first sheet at {off:#x} but head ends {len(b):#x}')
            b += data; prev = r
        if prev is not None:
            a = len(b)
            b += filler(b, a, max(length, a), _raw(prev['tail'], max(length, a) - a))
        out[name] = bytes(b)
    return out


def _raw(tail, n):
    if not tail: return None
    raw = bytes.fromhex(tail[4:])
    return raw[:n] + bytes(max(0, n - len(raw)))


def _groups(rows):
    g = collections.defaultdict(list)
    for r in rows: g[(r['file'], r['sheet'])].append(r)
    return g


# ------------------------------------------------------------------------------------------------ driver
def extract(tag, root, prefix=''):
    d = common.disc(tag); outdir = os.path.join(root, tag, 'sprites')
    os.makedirs(os.path.join(outdir, 'sprites'), exist_ok=True)
    rows = collections.defaultdict(list)
    names = sorted(n for n in d.files if n.endswith(('.CHR', '.CHP')) and n.startswith(prefix))
    stats = collections.Counter()
    for n in names:
        shs = read_file(tag, n, d.read(n), outdir, rows)
        stats['sheets'] += len(shs)
    for k, cols in (('files', FILE_COLS), ('sheets', SHEET_COLS), ('entries', ENTRY_COLS), ('tables', TABLE_COLS),
                    ('scripts', SCRIPT_COLS), ('frames', FRAME_COLS)):
        common.write_csv(os.path.join(outdir, f'sprite_{k}.csv'), cols, rows[k])
    built = build(outdir)
    bad = [n for n in names if built.get(n) != d.read(n)]
    gaps = sum(r['layout'].count('~') for r in rows['sheets'])
    gap_bytes = sum(len(t) // 2 - 1 for r in rows['sheets'] for t in r['layout'].split() if t.startswith('~'))
    inside = sum(r['layout'].count('@') for r in rows['sheets'])
    raw_tails = sum(1 for r in rows['sheets'] if r['tail'])
    raw_frames = sum(1 for r in rows['frames'] if r['raw'])
    lines = [f'{tag}: {len(names)} files ({sum(len(d.read(n)) for n in names):,} bytes): {len(names) - len(bad)} rebuilt '
             f'byte-identical' + (f', DIFFERENT: {" ".join(bad[:20])}' if bad else ''),
             f'    {stats["sheets"]} sheets, {len(rows["entries"])} entries, {len(rows["frames"])} frames '
             f'({raw_frames} kept raw), {len(rows["scripts"])} scripts, {len(rows["tables"])} tables; '
             f'{gaps} gaps off the fill rule ({gap_bytes:,} bytes), {inside} pieces inside others, '
             f'{raw_tails} sheet tails stored']
    return lines, not bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--discs', default=','.join(common.TAGS))
    ap.add_argument('--files', default='', help='only files starting with this')
    ap.add_argument('--out', default=common.WORK_DATA)
    ap.add_argument('--report', default='sprites_report.txt')
    ap.add_argument('--build', nargs=2, metavar=('SRC', 'OUTDIR'))
    a = ap.parse_args()
    if a.build:
        os.makedirs(a.build[1], exist_ok=True)
        for n, b in build(a.build[0]).items():
            with open(os.path.join(a.build[1], n), 'wb') as f: f.write(b)
            print(n, len(b), hashlib.sha1(b).hexdigest())
        return
    report, ok = [], True
    for tag in a.discs.split(','):
        lines, good = extract(tag, a.out, a.files); ok &= good
        print('\n'.join(lines), flush=True); report += lines
    with open(os.path.join(a.out, a.report), 'w', encoding='utf-8', newline='\n') as f:
        f.write('Sprite sheets: CSV + PNG -> files, compared with the disc (tools/data/sprites.py)\n\n' +
                '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
