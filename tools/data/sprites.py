"""Sprite sheets (docs/DATA_FORMATS.md §6b): every X*.CHR and *.CHP file of a disc as one PNG per sheet, the
editable properties in two CSVs and a machine manifest per file, and the writer that rebuilds the files byte for byte.

    python -I tools/data/sprites.py [--discs S1,S2,S3,PD] [--files PREFIX] [--out DIR]   # extract + round trip
    python -I tools/data/sprites.py --build DIR/<disc>/sprites OUTDIR                     # rebuild from edited files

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
  sprites/<FILE>_<EXT>_<sheet>.png   a sheet's frames, RGBA (the colours are 15-bit, not a palette): alpha 255 = bit
                      15 set, 0 = colour 0, 128 = a colour without bit 15: on the discs these are VDP1 end codes
                      (0x7FFF), one just left and right of each line's pixels (two at each end of an empty line);
                      VDP1 stops the line there and never draws them, so treat alpha 128 as transparent when
                      compositing (15 Nov 2026); 5 bits a channel
  sprite_entries.csv  what a user changes on a sprite: its id (the sprite id the set registers under), scale (16.16),
                      vertical offset, shadow diameter, promotion
  sprite_animations.csv  the animation scripts: 'frame:time ... 0xF2:0' (commands in hex), used_by = entry.animation
  manifests/<FILE>.json  the machine file: sheets' sectors, the pieces' order and the gaps off the fill rule ('~hex'),
                      pieces inside others ('X@Y+n'), the tails the sector rule does not give, each entry's size,
                      directions and tables, the tables (size, items), each frame's rectangle on the PNG
Which sheet belongs to which character (tier) or monster is in the data tables (tools/data/art.py: character_sprites,
monster_sprite_sets); a sheet is named '<FILE>:<n>'."""
import os, sys, struct, argparse, hashlib, zlib, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common, manifest                                                 # noqa: E402

SECTOR = 0x800
ENDS = (0xF2, 0xFE, 0xFF)
FIXED = {0x0000: 0x7D, 0x8000: 0x7E, 0x7FFF: 0x7F}
RING = 0x7D
PNG_W = 512
rd16 = lambda d, o: struct.unpack_from('>H', d, o)[0]
rd32 = lambda d, o: struct.unpack_from('>I', d, o)[0]


# ------------------------------------------------------------------------------------------------ frame codec
def frame_len(s, off):
    """the bytes a frame takes, without expanding its pixels"""
    feedp = rd32(s, off); pos = off + 4; end = off + feedp; runs = 0
    while pos < end:
        pos += 2 if s[pos] & 0x80 else 1; runs += 1
    st, fp = 0x8000, feedp
    for _ in range(runs):
        n = 1
        while True:
            if st == 0x8000: st = (s[off + fp] << 8) | 0x80; fp += 1
            b = st & 0x8000; st = (st << 1) & 0xFFFF
            if not b: break
            n += 1
        for _ in range(n - 1):
            if st == 0x8000: st = (s[off + fp] << 8) | 0x80; fp += 1
            st = (st << 1) & 0xFFFF
    return max(fp, end - off)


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
    def __init__(self, s, base, pixels=True):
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
            if pixels:
                px, n = decode_frame(sh, f); self.px[f] = px
            else: n = frame_len(sh, f)
            p[f] = ('F', n)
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


def sheets_of(s, pixels=True):
    out = []; o = 0; limit = 0
    while o + 0x18 <= len(s):
        if o >= limit and header_ok(s, o):
            sh = Sheet(s, o, pixels); out.append(sh); limit = o + sh.end
        o += SECTOR
    return out


# ------------------------------------------------------------------------------------------------ CSV and manifest
ENTRY_COLS = ['file', 'sheet', 'entry', 'id', 'scale', 'v_offset', 'shadow', 'promotion']
ANIM_COLS = ['file', 'sheet', 'script', 'used_by', 'steps']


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


def read_file(name, s, outdir, rows):
    """-> the file's manifest; writes its sheets' PNGs, adds its entries' and scripts' CSV rows"""
    shs = sheets_of(s)
    head = s[:shs[0].base] if shs else s
    m = dict(format='sprites', file=name, length=len(s), head=head.hex(), sheets=[])
    for k, sh in enumerate(shs):
        nxt = shs[k + 1].base if k + 1 < len(shs) else len(s)
        a = sh.base + sh.end
        tail = '' if filler(s[:a], a, nxt) == s[a:nxt] else 'raw:' + s[a:nxt].hex()
        dims = {}                                  # a frame's size: its first entry's
        for r in sh.entries:
            w, h = struct.unpack_from('>HH', r, 2)
            for f in sh.items(rd32(r, 0x10)): dims.setdefault(f, (w, h))
        fr = [o for o in sh.order if sh.kind[o] == 'F']
        fd = []
        for f in fr:
            w, h = dims[f]
            if w * h != len(sh.px[f]): w, h = len(sh.px[f]), 1
            fd.append((w, h))
        pos, W, H = pack_png(fd)
        png = f'sprites/{name.replace(".", "_")}_{k}.png' if fr else ''
        canvas = [0] * (W * H); frames = {}
        for f, (w, h), (x, y) in zip(fr, fd, pos):
            p = sh.px[f]
            for yy in range(h): canvas[(y + yy) * W + x:(y + yy) * W + x + w] = p[yy * w:(yy + 1) * w]
            raw = '' if encode_frame(p) == sh.data[f:f + sh.size[f]] else sh.data[f:f + sh.size[f]].hex()
            frames[sh.name[f]] = [x, y, w, h] + ([raw] if raw else [])
        if fr: png_write(os.path.join(outdir, png), W, H, canvas)
        used = collections.defaultdict(list)
        ents = []
        for i, r in enumerate(sh.entries):
            sid, w, h, dirs, vo, u8, shd, pro, pd, scale, ft, at = struct.unpack('>HHHBBBBBBIII', r)
            ents.append(dict(width=w, height=h, directions=dirs, unknown8=u8, pad=pd, frames=sh.name[ft], anims=sh.name[at]))
            rows['entries'].append(dict(file=name, sheet=k, entry=i, id=f'0x{sid:03X}', scale=f'0x{scale:05X}',
                                        v_offset=vo, shadow=shd, promotion=pro))
            for j, sc in enumerate(sh.items(at)): used[sh.name[sc]].append(f'{i}.{j}')
        tables = {}
        for o in sh.order:
            kd = sh.kind[o]
            if kd in 'AT':
                tables[sh.name[o]] = [sh.size[o]] + [sh.name[x] for x in sh.items(o)]
            elif kd == 'S':
                rows['anims'].append(dict(file=name, sheet=k, script=sh.name[o], used_by=' '.join(used[sh.name[o]]),
                                          steps=fmt_steps(sh.data[o:o + sh.size[o]])))
        m['sheets'].append(dict(offset=sh.base, end=sh.end, layout=sh.layout(), tail=tail, png=png,
                                end_raw=sh.end_raw.hex() if any(sh.end_raw) else '', entries=ents, tables=tables,
                                frames=frames))
    return m


def sheet_places(m=None, data=None):
    """[(offset, bytes the sprite rows' size counts)] of a file's sheets, from its manifest or its bytes: the rows'
    sector is offset / 0x800, their size / 16 is the sheet with its end fill, rounded up to 16"""
    ends = [(sh['offset'], sh['end']) for sh in m['sheets']] if m else [(sh.base, sh.end) for sh in sheets_of(data, False)]
    return [(o, (e + len(std_tail(o + e)) + 15) // 16 * 16) for o, e in ends]


# ------------------------------------------------------------------------------------------------ writer
def build_sheet(name, k, sm, ents, anims, srcdir):
    """one sheet's bytes from its manifest entry, its entries' and scripts' rows and its PNG"""
    body = {r['script']: parse_steps(r['steps']) for r in anims}
    if sm['frames']:
        w, h, px = png_read(os.path.join(srcdir, sm['png']))
        for fn, fr in sm['frames'].items():
            x, y, fw, fh = fr[:4]
            p = []
            for yy in range(fh): p += px[(y + yy) * w + x:(y + yy) * w + x + fw]
            enc = encode_frame(p)
            if len(fr) > 4:
                old = bytes.fromhex(fr[4])
                if decode_frame(old, 0)[0] == p: enc = old
            body[fn] = enc
    n_ent = len(sm['entries'])
    body['E'] = bytes(0x18 * (n_ent + 1))
    for t, v in sm['tables'].items(): body[t] = bytes(v[0])
    toks = sm['layout'].split()
    at, pos, gap = {}, 0, None
    for tok in toks:                                      # places
        if tok.startswith('~'): gap = bytes.fromhex(tok[1:]); continue
        if '@' in tok:
            nm, rest = tok.split('@'); hn, delta = rest.split('+')
            at[nm] = at[hn] + int(delta); pos = max(pos, at[nm] + len(body[nm])); continue
        g = gap if gap is not None else rule_gap(pos, tok[0]); gap = None
        at[tok] = pos + len(g); pos = at[tok] + len(body[tok])
    out = bytearray(pos); pos, gap = 0, None
    for tok in toks:                                      # bytes
        if tok.startswith('~'): gap = bytes.fromhex(tok[1:]); continue
        if '@' in tok: continue
        g = gap if gap is not None else rule_gap(pos, tok[0]); gap = None
        out[pos:pos + len(g)] = g; pos += len(g)
        out[pos:pos + len(body[tok])] = body[tok]; pos += len(body[tok])
    if len(ents) != n_ent: raise ValueError(f'{name} sheet {k}: {len(ents)} entry rows, the sheet has {n_ent}')
    for r in ents:
        i = int(r['entry']); e = sm['entries'][i]
        rec = struct.pack('>HHHBBBBBBIII', int(r['id'], 0), e['width'], e['height'], e['directions'], int(r['v_offset']),
                          e['unknown8'], int(r['shadow']), int(r['promotion']), e['pad'], int(r['scale'], 0),
                          at[e['frames']], at[e['anims']])
        out[at['E'] + 0x18 * i:at['E'] + 0x18 * (i + 1)] = rec
    end = bytes.fromhex(sm['end_raw']) if sm['end_raw'] else bytes(0x16)
    out[at['E'] + 0x18 * n_ent:at['E'] + 0x18 * (n_ent + 1)] = b'\xff\xff' + end
    for t, v in sm['tables'].items():
        for j, it in enumerate(v[1:]): struct.pack_into('>I', out, at[t] + 4 * j, at[it])
    for tok in toks:                                      # a piece inside another must still read the same
        if '@' in tok:
            nm = tok.split('@')[0]
            if nm[0] in 'SF' and bytes(out[at[nm]:at[nm] + len(body[nm])]) != body[nm]:
                raise ValueError(f'{name} sheet {k}: {nm} no longer matches the piece it sits in')
    return bytes(out)


def _groups(rows):
    g = collections.defaultdict(list)
    for r in rows: g[(r['file'], int(r['sheet']))].append(r)
    return g


def build(srcdir):
    rd = lambda n: common.read_csv(os.path.join(srcdir, n))[1]
    E, A = _groups(rd('sprite_entries.csv')), _groups(rd('sprite_animations.csv'))
    out = {}
    for name, m in manifest.all_in(srcdir).items():
        b = bytearray(bytes.fromhex(m['head'])); prev = None
        for k, sm in enumerate(m['sheets']):
            data = build_sheet(name, k, sm, E[(name, k)], A[(name, k)], srcdir)
            off = sm['offset']
            if prev is not None:
                a = len(b)
                if off < a + len(std_tail(a)):
                    off = (a + len(std_tail(a)) + SECTOR - 1) // SECTOR * SECTOR
                    print(f'note: {name} sheet {k} moves to {off:#x} (the sprite rows\' sectors follow)')
                b += filler(b, a, off, _raw(prev['tail'], off - a))
            elif off != len(b): raise ValueError(f'{name}: the first sheet at {off:#x} but the head ends {len(b):#x}')
            b += data; prev = sm
        if prev is not None:
            a = len(b); e = max(m['length'], a)
            b += filler(b, a, e, _raw(prev['tail'], e - a))
        out[name] = bytes(b)
    return out


def _raw(tail, n):
    if not tail: return None
    raw = bytes.fromhex(tail[4:])
    return raw[:n] + bytes(max(0, n - len(raw)))


# ------------------------------------------------------------------------------------------------ driver
def extract(tag, root, prefix=''):
    d = common.disc(tag); outdir = os.path.join(root, tag, 'sprites')
    os.makedirs(os.path.join(outdir, 'sprites'), exist_ok=True)
    for f in os.listdir(outdir):                           # the first layout's CSVs (11 Nov): gone
        if f.startswith('sprite_') and f.endswith('.csv') and f not in ('sprite_entries.csv', 'sprite_animations.csv'):
            os.remove(os.path.join(outdir, f))
    rows = collections.defaultdict(list)
    names = sorted(n for n in d.files if n.endswith(('.CHR', '.CHP')) and n.startswith(prefix))
    st = collections.Counter()
    for n in names:
        m = read_file(n, d.read(n), outdir, rows)
        manifest.write(manifest.path(outdir, n), m)
        st['sheets'] += len(m['sheets'])
        for sm in m['sheets']:
            st['frames'] += len(sm['frames']); st['raw'] += sum(1 for f in sm['frames'].values() if len(f) > 4)
            toks = sm['layout'].split()
            st['gaps'] += sum(1 for t in toks if t.startswith('~'))
            st['gap_bytes'] += sum(len(t) // 2 for t in toks if t.startswith('~'))
            st['inside'] += sum(1 for t in toks if '@' in t); st['tails'] += bool(sm['tail'])
    common.write_csv(os.path.join(outdir, 'sprite_entries.csv'), ENTRY_COLS, rows['entries'])
    common.write_csv(os.path.join(outdir, 'sprite_animations.csv'), ANIM_COLS, rows['anims'])
    built = build(outdir)
    bad = [n for n in names if built.get(n) != d.read(n)]
    lines = [f'{tag}: {len(names)} files ({sum(len(d.read(n)) for n in names):,} bytes): {len(names) - len(bad)} rebuilt '
             f'byte-identical' + (f', DIFFERENT: {" ".join(bad[:20])}' if bad else ''),
             f'    {st["sheets"]} sheets, {len(rows["entries"])} entries, {st["frames"]} frames ({st["raw"]} kept raw), '
             f'{len(rows["anims"])} scripts; {st["gaps"]} gaps off the fill rule ({st["gap_bytes"]:,} bytes), '
             f'{st["inside"]} pieces inside others, {st["tails"]} sheet tails stored']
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
        f.write('Sprite sheets: images + manifests + CSV -> files, compared with the disc (tools/data/sprites.py)\n\n' +
                '\n'.join(report) + '\n')
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
