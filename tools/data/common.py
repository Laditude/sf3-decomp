"""Shared code for the game-data tables (docs/DATA_TABLES.md): the player's discs, the text banks, the column codecs,
CSV in and out, and the round trip that proves a table's CSV is a complete source of its binary.

A table module (tools/data/<table>.py) defines one or more Table objects. A Table knows, per disc:
  - read(disc)  -> rows: list of {column: text}, every stored byte of its blocks in some column;
  - write(disc, rows) -> [Patch(file, offset, bytes)]: the blocks rebuilt from rows alone (the disc is used only to
    find where the blocks are and for info columns, never for the values);
  - the round trip: rows -> CSV text -> rows -> write -> the same bytes as the disc's blocks.
Columns are 'stored' (written back) or 'info' (names and derived values, for reading; the writer ignores them).

No game data goes into the repository: everything read here is written to Work/data (tools/data/extract.py)."""
import os, sys, csv, io, struct, zlib, collections

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
for _d in ('disc', 'text'):
    _p = os.path.join(REPO, 'tools', _d)
    if _p not in sys.path: sys.path.insert(0, _p)
import x5lib                                         # noqa: E402
from iso import Iso                                  # noqa: E402

TAGS = ('S1', 'S2', 'S3', 'PD')
PROJECT = x5lib.PROJECT
# (22 Nov 2026: SF3_WORK as emu/paths.py's rule: the builder's runs read the tables made from the player's discs)
WORK_DATA = os.path.join(os.environ.get('SF3_WORK') or os.path.join(PROJECT, 'Work'), 'data')
OVERRIDES = os.path.join(REPO, 'data', 'overrides')

# where each module loads (docs/MODULES.md, "Load addresses"); only the modules the tables read
BASES = {
    'X002': dict(S1=0x06028800, S2=0x0602A000, S3=0x0602A000, PD=0x0602A000),
    'X005': dict(S1=0x0603DC00, S2=0x0603C100, S3=0x0603C900, PD=0x0603C900),
    'X007': dict(S1=0x06056000, S2=0x06054800, S3=0x06054500, PD=0x06054500),
    'X008': dict(S1=0x06056000, S2=0x06054800, S3=0x06054500, PD=0x06054500),
    'X011': dict(S1=0x06068000, S2=0x06068000, S3=0x06068000, PD=0x06068000),
    'X013': dict(S1=0x06080000, S2=0x06080000, S3=0x06080000, PD=0x06080000),
    'X014': dict(S1=0x06088000, S2=0x06088000, S3=0x06088000, PD=0x06088000),
    'X018': dict(S1=0x06088000, S2=0x06088000, S3=0x06088000, PD=0x06088000),
    'X019': dict(S1=0x060A0000, S2=0x060A0000, S3=0x060A0000, PD=0x060A0000),
    'X022': dict(S1=0x06070000, S2=0x06070000, S3=0x06070000, PD=0x06070000),
    'X023': dict(S1=0x06078000, S2=0x06078000, S3=0x06078000, PD=0x06078000),
    'X024': dict(S1=0x0607B000, S2=0x0028C000, S3=0x0028C000, PD=0x0028C000),
    'X027': dict(S3=0x06078000, PD=0x06078000),
    'X031': dict(S1=0x06053000, S2=0x0604C800, S3=0x0604C800, PD=0x0604C800),
    'X033': dict(S1=0x06078000, S2=0x06078000, S3=0x06078000, PD=0x06078000),
    'X044': dict(S3=0x06078000, PD=0x06078000),
    'X046': dict(S1=0x06046000, S2=0x06060000, S3=0x06040000, PD=0x06040000),
}

# the shared part of every dialogue bank (X5SAMPLE.BIN used): message numbers of the name lists, (first, count)
TEXT = {
    'S1': dict(characters=(0x137, 60), classes=(0x19C, 0x46), spells=(0x316, 52), items=(0x34A, 256), descs=0x216,
               types=0x6ED, specials=(0x4D7, 188), monsters=(0x44A, 142)),
    'S2': dict(characters=(0x13A, 60), classes=(0x19F, 0x46), spells=(0x4BE, 61), items=(0x4FB, 256), descs=0x3BE,
               types=0x782, specials=(0x6B9, 201), monsters=(0x5FB, 191)),
    'S3': dict(characters=(0x13A, 60), classes=(0x19F, 0x6B), spells=(0x4D2, 74), items=(0x51C, 300), descs=0x3A6,
               types=0x81B, specials=(0x71B, 256), monsters=(0x648, 212)),
    'PD': dict(characters=(0x13A, 60), classes=(0x19F, 0x6C), spells=(0x3C0, 77), items=(0x40D, 300), descs=0x294,
               types=0x70C, specials=(0x60C, 256), monsters=(0x539, 212)),
}

ELEMENTS = ('earth', 'fire', 'ice', 'spark', 'wind', 'light', 'dark', 'poison')   # resistances' and element rows' order
# (6 Dec 2026) the eighth, 'unused' before, is the Poison element's (OPT_POISON_ELEMENT; nothing reads it without the switch):
# res_unused -> res_poison, element_bonus's unused -> poison. A table extracted before keeps the old names: read_csv takes them
POISON_NOTE = ' (read with the Poison element, POISON_ELEMENT; nothing reads it without)'
RES_POISON_NOTE = (' (read with the Poison element, POISON_ELEMENT, whose build sets a 0 to the average of Dark, Wind and Ice:'
                   ' tools/data/poison_res.py; nothing reads it without)')     # (the owner's SPL9, 6 Dec 2026)
OLD_ELEMENT_COLUMNS = {'res_unused': 'res_poison'}               # and 'unused' right after 'dark' (element_bonus): 'poison'
MOVEMENT = {0: 'Unknown', 1: 'Normal', 2: 'Centaur', 3: 'Beast', 4: 'Tank', 5: 'Flying', 6: 'Floating', 7: 'Aquatic',
            8: 'Archer', 9: 'Bowknight', 10: 'Elf', 11: 'Mage', 12: 'Healer'}     # tools/classes/dump_classes.py
EFFECTIVE = {1: 'Sword', 2: 'Lance', 3: 'Axe/Mace', 4: 'Bow', 5: 'Magic/Rod', 6: 'Holy/Ankh', 7: 'Demon/Wand',
             8: 'Vandal'}                                          # WEAPON_TYPES_AUDIT.md 1.3 (SF3Tools' names)


# ----------------------------------------------------------------------------------------------- the discs
class Disc:
    """one player's disc: files by name (read once), module addresses, the text of the shared dialogue bank.
    12 Nov 2026 (docs/TRANSLATION_CHANGES.md): the files and every value come from the original disc
    (x5lib.original(tag): S1US, S2JP, S3JP, PDJP); the shared bank's names, which only label columns use, from the fan
    translation's image (x5lib.DISCS[tag]) when it is there, else from the original's own bank (text_path)"""
    def __init__(self, tag, path=None, text_path=None):
        self.tag = tag
        self.path = path or x5lib.DISCS[x5lib.original(tag)]
        if text_path is None and path is None and tag in x5lib.ORIGINALS and os.path.exists(x5lib.DISCS[tag]):
            text_path = x5lib.DISCS[tag]
        self.text_path = text_path                   # None: the labels from this disc's own bank
        self.iso = Iso(self.path)
        self.files = {e['name']: e for e in self.iso.walk()}
        self.by_index = {e['dirindex']: e['name'] for e in self.files.values()}
        self._cache, self._text = {}, None

    def read(self, name):
        if name not in self._cache:
            e = self.files[name]
            self._cache[name] = self.iso.read(e['lba'], e['size'])
        return self._cache[name]

    def has(self, name): return name in self.files

    def base(self, module): return BASES[module][self.tag]

    def off(self, module, addr):
        """the file offset of a RAM address inside a module"""
        return addr - self.base(module)

    def ram(self, module, addr, size):
        o = self.off(module, addr)
        return self.read(module + '.BIN')[o:o + size]

    def u32(self, module, addr): return struct.unpack('>I', self.ram(module, addr, 4))[0]

    @property
    def strings(self):
        if self._text is None:
            if self.text_path:
                iso = Iso(self.text_path)
                e = next(e for e in iso.walk() if e['name'] == 'X5SAMPLE.BIN')
                bank = iso.read(e['lba'], e['size'])
            else:
                bank = self.read('X5SAMPLE.BIN')
            x5 = x5lib.X5(bank, 'X5SAMPLE.BIN')
            self._text = [x5lib.codes_to_text(c).replace('\n', ' ').strip() for c in x5.strings]
        return self._text

    def text(self, i):
        s = self.strings
        return s[i] if 0 <= i < len(s) else ''

    def name(self, kind, i):
        """a name from the shared bank: kind characters, classes, spells, items, specials, monsters (by id), types"""
        t = TEXT[self.tag]
        if kind == 'types': return self.text(t['types'] + i)
        if kind == 'descs': return self.text(t['descs'] + i)
        first, n = t[kind]
        return self.text(first + i) if 0 <= i < n else ''


_DISCS = {}


class TagOnly:
    """a stand-in for a Disc where only the tag matters (column lists without opening the image)"""
    def __init__(self, tag): self.tag = tag


def disc(tag, path=None):
    if (tag, path) not in _DISCS: _DISCS[tag, path] = Disc(tag, path)
    return _DISCS[tag, path]


# ----------------------------------------------------------------------------------------------- columns
class Col:
    """a column: name, stored (written back) or info, codec, what it means and where the engine reads it.
    fmt: 'u' unsigned, 's' signed (decimal), 'x' unsigned in hex (ids, flags), 'raw' bytes as hex digits, 'text' a
    name or a list the table's own code reads (a file name, space-separated ids);
    size: bytes (or 0.5 for a nibble); ref: the table an id refers to (the merge checks it); valid: (lo, hi) the
    values that make sense (the merge warns outside it; the codec range is the hard limit)"""
    def __init__(self, name, fmt='u', size=1, stored=True, desc='', where='', ref=None, valid=None, width=None):
        self.name, self.fmt, self.size, self.stored = name, fmt, size, stored
        self.desc, self.where, self.ref, self.width, self.valid = desc, where, ref, width, valid
        bits = int(size * 8)
        if fmt == 's': self.lo, self.hi = -(1 << (bits - 1)), (1 << (bits - 1)) - 1
        elif fmt == 'raw': self.lo = self.hi = None
        else: self.lo, self.hi = 0, (1 << bits) - 1

    def fmt_value(self, v):
        if v is None or v == '': return ''
        if self.fmt == 'raw': return v.hex() if isinstance(v, (bytes, bytearray)) else str(v)
        if self.fmt == 'x':
            w = self.width or max(2, int(self.size * 2))
            return f'0x{v:0{w}X}'
        return str(v)

    def parse(self, s):
        """text -> value (int or bytes); '' -> None"""
        s = (s or '').strip()
        if s == '': return None
        if self.fmt == 'raw': return bytes.fromhex(s)
        return number(s)


def number(s):
    s = str(s).strip()
    neg = s.startswith('-')
    t = s[1:] if neg else s
    v = int(t, 16) if t.lower().startswith('0x') else int(t, 10)
    return -v if neg else v


def info(name, desc='', where=''):
    return Col(name, 'raw', 0, stored=False, desc=desc, where=where)


class Field:
    """a stored column's place in a fixed-size record: byte offset, size (1, 2, 4; a nibble: 'hi' or 'lo')"""
    def __init__(self, col, off, nib=None):
        self.col, self.off, self.nib = col, off, nib

    def get(self, rec):
        c = self.col
        if self.nib: return (rec[self.off] >> 4) if self.nib == 'hi' else (rec[self.off] & 15)
        if c.fmt == 'raw': return bytes(rec[self.off:self.off + c.size])
        return int.from_bytes(rec[self.off:self.off + int(c.size)], 'big', signed=(c.fmt == 's'))

    def put(self, rec, v):
        c = self.col
        if v is None: raise ValueError(f'{c.name}: empty')
        if self.nib:
            if not 0 <= v <= 15: raise ValueError(f'{c.name}: {v} is not a nibble')
            rec[self.off] = (rec[self.off] & 0x0F) | (v << 4) if self.nib == 'hi' else (rec[self.off] & 0xF0) | v
            return
        if c.fmt == 'raw':
            if len(v) != c.size: raise ValueError(f'{c.name}: {len(v)} bytes, not {c.size}')
            rec[self.off:self.off + c.size] = v
            return
        n = int(c.size)
        if c.lo is not None and not (c.lo <= v <= c.hi):
            raise ValueError(f'{c.name}: {v} out of range {c.lo}..{c.hi}')
        rec[self.off:self.off + n] = (v & ((1 << (8 * n)) - 1)).to_bytes(n, 'big')


class Layout:
    """a fixed-size record as stored fields; every byte must belong to a field (check())"""
    def __init__(self, size, fields):
        self.size, self.fields = size, fields

    def check(self):
        cover = [0] * self.size
        for f in self.fields:
            if getattr(f, 'virtual', False): continue          # a column that reads and writes other fields' bytes (items: area)
            if f.nib: cover[f.off] += 0.5
            else:
                for k in range(int(f.col.size)): cover[f.off + k] += 1
        bad = [i for i, c in enumerate(cover) if c != 1]
        if bad: raise AssertionError(f'layout: bytes {bad} covered {[cover[i] for i in bad]} times')
        return self

    def cols(self):
        seen, out = set(), []
        for f in self.fields:
            if f.col.name not in seen: seen.add(f.col.name); out.append(f.col)
        return out

    def unpack(self, rec):
        return {f.col.name: f.col.fmt_value(f.get(rec)) for f in self.fields}

    def pack(self, row, cols=None):
        rec = bytearray(self.size)
        for f in self.fields:
            f.put(rec, f.col.parse(row.get(f.col.name, '')))
        return bytes(rec)


# ----------------------------------------------------------------------------------------------- blocks and tables
Patch = collections.namedtuple('Patch', 'file off data')


class Table:
    """a CSV table: name, key columns, columns (stored and info), and the per-disc reader and writer"""
    name = ''
    key = ('id',)
    doc = ''
    merge = 'stack'          # 'stack': merged = the four discs' rows with a 'scenario' column; 'id': one row per id

    def columns(self, tag=None):
        raise NotImplementedError

    def available(self, d):
        """whether this disc has the table (False: listed as missing in the report)"""
        return True

    def read(self, d):
        raise NotImplementedError

    def write(self, d, rows):
        raise NotImplementedError

    def blocks(self, d):
        """[Patch] of the disc's own bytes the table holds: the write must reproduce exactly these"""
        return [Patch(f, o, d.read(f)[o:o + len(b)]) for f, o, b in self.write(d, self.read(d))]

    def header(self, tag=None):
        return [c.name for c in self.columns(tag)]


class ArrayTable(Table):
    """`count` records of one Layout at (file, offset), record i = row id i; copies get the same bytes.
    Subclasses give id_col, layout(d), where(d) -> ([(file, offset)], count) or None, info(d, i, rec) -> {column}"""
    id_col = None

    def layout(self, d): raise NotImplementedError
    def where(self, d): raise NotImplementedError
    def info(self, d, i, rec): return {}
    def info_cols(self): return []

    def available(self, d): return self.where(d) is not None

    def columns(self, tag=None):
        # the stored columns in record order with each one's info columns after it (info_cols: [(after, Col)])
        lay = self.layout(TagOnly(tag or 'S3'))
        out = [self.id_col]
        after = collections.defaultdict(list)
        for a, c in self.info_cols(): after[a].append(c)
        out += after.get(None, [])
        for c in lay.cols():
            out.append(c)
            out += after.get(c.name, [])
        return out

    def read(self, d):
        (places, n) = self.where(d)
        f, o = places[0]
        lay = self.layout(d)
        data = d.read(f)
        rows = []
        for i in range(n):
            rec = data[o + lay.size * i:o + lay.size * (i + 1)]
            r = {self.id_col.name: self.id_col.fmt_value(i)}
            r.update(lay.unpack(rec))
            r.update(self.info(d, i, rec))
            rows.append(r)
        return rows

    def pack(self, d, rows):
        (places, n) = self.where(d)
        lay = self.layout(d)
        by = {}
        for r in rows:
            i = number(r[self.id_col.name])
            if i in by: raise ValueError(f'{self.name}: id {i:#x} twice')
            by[i] = r
        missing = [i for i in range(n) if i not in by]
        extra = [i for i in by if not 0 <= i < n]
        if missing or extra: raise ValueError(f'{self.name}: ids missing {missing[:8]} / outside 0..{n - 1} {extra[:8]}')
        return b''.join(lay.pack(by[i]) for i in range(n))

    def write(self, d, rows):
        data = self.pack(d, rows)
        return [Patch(f, o, data) for f, o in self.where(d)[0]]


class ListTable(Table):
    """records of one Layout until an end mark, in the CSV's order; copies get the same bytes. The writer refuses a list
    longer than the room the disc gives it (the list, its end mark and the zero bytes after it).
    Subclasses give layout(d), where(d) -> [(file, offset)] or None, end (bytes), info(d, rec) -> {column},
    first: the leading columns (the key) before the layout's"""
    end = b'\xFF'

    def layout(self, d): raise NotImplementedError
    def where(self, d): raise NotImplementedError
    def info(self, d, rec): return {}
    def info_cols(self): return []
    def available(self, d): return self.where(d) is not None

    def columns(self, tag=None):
        lay = self.layout(TagOnly(tag or 'S3'))
        after = collections.defaultdict(list)
        for a, c in self.info_cols(): after[a].append(c)
        out = list(after.get(None, []))
        for c in lay.cols():
            out.append(c)
            out += after.get(c.name, [])
        return out

    def records(self, d):
        f, o = self.where(d)[0]
        data = d.read(f)
        lay = self.layout(d)
        out = []
        while data[o:o + len(self.end)] != self.end:
            out.append(data[o:o + lay.size]); o += lay.size
        return out

    def room(self, d):
        f, o = self.where(d)[0]
        data = d.read(f)
        n = len(self.records(d)) * self.layout(d).size + len(self.end)
        e = o + n
        while e < len(data) and data[e] == 0: e += 1
        return e - o

    def read(self, d):
        lay = self.layout(d)
        rows = []
        for rec in self.records(d):
            r = lay.unpack(rec)
            r.update(self.info(d, rec))
            rows.append(r)
        return rows

    def write(self, d, rows):
        lay = self.layout(d)
        data = b''.join(lay.pack(r) for r in rows) + self.end
        if len(data) > self.room(d):
            raise ValueError(f'{self.name}: {len(rows)} rows need {len(data)} bytes, the disc has room for {self.room(d)}')
        return [Patch(f, o, data) for f, o in self.where(d)]


def to_csv(header, rows):
    s = io.StringIO()
    w = csv.writer(s, lineterminator='\n')
    w.writerow(header)
    for r in rows:
        w.writerow([r.get(h, '') for h in header])
    return s.getvalue()


def _element_names(head):
    """(6 Dec 2026) a table written before the eighth element was named Poison: res_unused -> res_poison, element_bonus's 'unused'
    (the column right after 'dark') -> 'poison'"""
    if 'res_unused' not in head and 'unused' not in head: return head
    out = [OLD_ELEMENT_COLUMNS.get(h, h) for h in head]
    for i in range(1, len(out)):
        if out[i] == 'unused' and out[i - 1] == 'dark' and 'poison' not in out: out[i] = 'poison'
    return out


def from_csv(text):
    rd = csv.reader(io.StringIO(text))
    head = _element_names(next(rd))
    return head, [dict(zip(head, r + [''] * (len(head) - len(r)))) for r in rd if any(x.strip() for x in r)]


def write_csv(path, header, rows):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8', newline='') as f:
        f.write(to_csv(header, rows))


def read_csv(path):
    with open(path, encoding='utf-8-sig', newline='') as f:
        return from_csv(f.read())


def round_trip(table, d, rows=None):
    """-> (ok, message): rows -> CSV -> rows -> write; every written block equals the disc's bytes, and the written
    blocks are the same set as the table's own"""
    rows = rows if rows is not None else table.read(d)
    text = to_csv(table.header(d.tag), rows)
    _, back = from_csv(text)
    try:
        out = table.write(d, back)
    except Exception as e:                      # a value the writer refuses
        return False, f'write failed: {e}'
    bad, total = [], 0
    for f, o, b in out:
        orig = d.read(f)[o:o + len(b)]
        total += len(b)
        if orig != b:
            k = next(i for i in range(len(b)) if b[i] != orig[i])
            bad.append(f'{f} +{o:#x}: first difference at +{k:#x} ({orig[k]:02x} on the disc, {b[k]:02x} written)')
        elif len(orig) != len(b):
            bad.append(f'{f} +{o:#x}: past the end of the file')
    if bad: return False, '; '.join(bad)
    return True, f'{len(out)} block(s), {total} bytes identical'


def crc(b): return '%08X' % (zlib.crc32(b) & 0xFFFFFFFF)


def terminated(data, off, size, end=0xFF, endsize=1):
    """[records] of a list ended by `end` in its first byte(s); -> (records, offset of the end mark)"""
    out = []
    while off + endsize <= len(data) and int.from_bytes(data[off:off + endsize], 'big') != end:
        out.append(bytes(data[off:off + size])); off += size
    return out, off


def hexid(v, w=2): return f'0x{v:0{w}X}'
