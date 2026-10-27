"""Character slot swap for Scenario 3 (GS-9203 V1.001, with or without the translation): writes a
patch-wizard mod folder (for the wizard's Custom Mods) that moves characters between slots, graphics
and gameplay data together. The first step of the character randomizer (docs/RANDOMIZER.md).

    python -I s3_swap.py IMAGE.bin OUT_DIR P=S [P=S ...] [--title TITLE]

IMAGE.bin is the disc the mod will be applied to (the translated S3 disc: the DFR records' old
bytes come from it). P=S: slot P gets character S. The pairs must form a permutation of their slots,
e.g. 30=33 33=30 swaps Hedva and Hera. OUT_DIR gets TITLE/metadata.json, TITLE/GS-9203/ (whole files
and *.DFR) and report.txt.

What moves with S (S3 file offsets; ENGINE_NOTES "Characters and portraits", WEAPON_TYPES_AUDIT §4):
  - X033 stats rows (0x1030, 123 bytes {character, class, curves, spells, specials, movement ...})
    and starting rows (0x54E6, 32 bytes): looked up by (character, class), so the character byte is
    rewritten;
  - X024's second-promotion table (0x21F4, {character, from, to, 0});
  - X022's dialogue faces (0x65B0, 300 x {file, offset, size}): faces P + 60 t take S's entries;
  - X014's combat model rows (0x12A00, 12 bytes {file, stride, mask}) and X044's copy (0x6304);
  - X007's battle-map sprite rows (0x8150) and X022's field sprite rows (0x5EE0), 28 bytes {u16
    character, u16 file, 6 x {sector, size / 16}}: P's row takes S's file and sectors and keeps its
    character word; the sets those sectors point at (the row's file, by its directory index) register
    under the id of their first entry, which becomes P (S3's own sets are not always S's: CBP41/CBF41,
    Rogan, register under 0x36 as the wizard's Rogan Sprite Fix notes; CBF53/55/56 have stray ids);
  - status portraits: FACE64A/B/C slot 3 + 3 (c % 20) + t and FACE64D slot 3 + 3 c + t (0x2000 bytes
    each) take S's pictures;
  - menu faces: every FACE32 file with an entry 4 P + t gets S's tier-t face (the files group the
    characters by force, and C also holds 7, 31 and 32): the file's own picture of S when it has
    one (the entry is copied), otherwise FACE32D's, re-coloured to the file's palette and appended
    (the file is rebuilt and shipped whole);
  - the name (--no-names leaves it): a new game copies string 0x13A + c of the loaded text bank
    into each record's 14-byte name (X033 0x0607807C), and dialogue (code 0x11) and the menus print
    the record's name. NAME_BANKS are rebuilt with strings 0x13A + P taken from 0x13A + S (whole
    files: the bank is re-encoded from the disc given, so build the mod from the disc the player
    patches).
Not yet: the leaders (0, 7, 20: X008's scene-start table and CBW files), Jane (59: S3's own special
cases), and the X013 friendship/support tables (slot-bound). An S1/S2 save imported into a swapped S3
brings records whose class has no stats row for their new slot unless those discs were swapped the
same way.
"""
import os, sys, json, struct, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
sys.path.insert(0, os.path.join(HERE, '..', 'text'))
sys.path.insert(0, os.path.join(HERE, '..', 'port'))
from iso import Iso
import x5lib, wlzss

LEADERS = (0, 7, 20)
SPECIAL = (59,)
STATS, STATS_LEN = 0x1030, 123          # X033
START, START_LEN = 0x54E6, 32           # X033
PROMO = 0x21F4                          # X024
FACES = 0x65B0                          # X022, 300 x 12
FIELD_ROWS = 0x5EE0                     # X022, 60 x 28
BATTLE_ROWS = 0x8150                    # X007, 60 x 28
MODELS = {'X014.BIN': 0x12A00, 'X044.BIN': 0x6304}   # 12-byte rows by character
SLOT64 = 0x2000
NAMES = 0x13A                           # string 0x13A + character in S3's dialogue banks
NAME_BANKS = ('X5DREAM.BIN',)           # Gabriel's room: the bank loaded when a new game names the records

rd16 = lambda d, o: struct.unpack_from('>H', d, o)[0]


class Disc:
    def __init__(self, path):
        self.iso = Iso(path)
        self.files = {e['name']: e for e in self.iso.walk()}
        self.by_index = {e['dirindex']: e['name'] for e in self.files.values()}   # GFS file id -> name
        self._cache = {}

    def read(self, name):
        if name not in self._cache:
            e = self.files[name]
            self._cache[name] = self.iso.read(e['lba'], e['size'])
        return self._cache[name]


class Mod:
    """the mod folder's edits: DFR records against the disc's files"""
    def __init__(self, disc):
        self.disc, self.new, self.whole, self.rep = disc, {}, {}, []

    def buf(self, name):
        if name not in self.new: self.new[name] = bytearray(self.disc.read(name))
        return self.new[name]

    def put(self, name, off, data):
        self.buf(name)[off:off + len(data)] = data

    def records(self, name):
        """differing runs as (offset, old, new), runs closer than 8 bytes merged"""
        old, new = self.disc.read(name), self.new[name]
        runs, i = [], 0
        while i < len(new):
            if old[i] == new[i]: i += 1; continue
            j = i
            while j < len(new):
                k = j
                while k < len(new) and old[k] != new[k]: k += 1
                g = k
                while g < len(new) and old[g] == new[g] and g - k < 8: g += 1
                if g < len(new) and g - k < 8 and old[g] != new[g]: j = g; continue
                j = k; break
            runs.append((i, bytes(old[i:j]), bytes(new[i:j]))); i = j
        return runs

    def write(self, out, title, desc, product='GS-9203'):
        """OUT/TITLE/metadata.json and OUT/TITLE/<product code>/ (whole files and DFRs), OUT/report.txt"""
        g = os.path.join(out, title, product); os.makedirs(g, exist_ok=True)
        for f in os.listdir(g): os.remove(os.path.join(g, f))
        for name, data in sorted(self.whole.items()):
            open(os.path.join(g, name), 'wb').write(data)
            self.rep.append(f'{name}: whole file, {len(data)} bytes (was {len(self.disc.read(name))})')
        for name in sorted(self.new):
            if name in self.whole: continue
            recs = self.records(name)
            if not recs: continue
            open(os.path.join(g, name + '.DFR'), 'w', encoding='utf-8', newline='\r\n').write(
                ''.join(f'{o:X},{a.hex().upper()},{b.hex().upper()}\n' for o, a, b in recs))
            self.rep.append(f'{name}.DFR: {len(recs)} records, {sum(len(b) for _o, _a, b in recs)} bytes')
        meta = {'title': title, 'text': title, 'desc': desc, 'notes': '', 'category': 'General',
                'enabled': True, 'priority': 900}
        open(os.path.join(out, title, 'metadata.json'), 'w', encoding='utf-8').write(json.dumps(meta, indent=2) + '\n')
        open(os.path.join(out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(self.rep) + '\n')


def rows_by_char(data, start, size):
    """offsets of a 0xFF-terminated table's rows, by their first byte"""
    out, t = collections.defaultdict(list), start
    while data[t] != 0xFF:
        out[data[t]].append(t); t += size
    return out


def set_ids(mod, name, sectors, new_id, why):
    """the sets starting at these sectors register under their first entry's id: make that id new_id
    (in every entry carrying it; other sprites in a set keep theirs)"""
    d = mod.disc.read(name); n, olds = 0, set()
    for s in sectors:
        o = s * 0x800; owner = rd16(d, o)
        if owner == 0xFFFF: raise SystemExit(f'{name}: no sprite set at sector {s:#x}')
        olds.add(owner)
        for k in range(16):
            sid = rd16(d, o + 0x18 * k)
            if sid == 0xFFFF: break
            if sid == owner:
                mod.put(name, o + 0x18 * k, struct.pack('>H', new_id)); n += 1
    mod.rep.append(f'{name}: {n} set entries {sorted(olds)} -> {new_id} ({why})')


FACE32 = ('FACE32A.DAT', 'FACE32B.DAT', 'FACE32C.DAT', 'FACE32D.DAT')
FACE32_LIMIT = 0x10000      # X026 loads the active force's FACE32A/B/C at 0x06090000 (C, the largest, ends 0x0609FD68)


def face32_parts(d):
    """(256 entry offsets, offset of the first picture, the 256-colour palette before it)"""
    offs = list(struct.unpack_from('>256i', d))
    first = min(o for o in offs if o != -1)
    return offs, first, struct.unpack_from('>256H', d, first - 0x200)


def face32_raw(d):
    """the file stores its pictures uncompressed, 1024 bytes each (the PD's FACE32D and FACE32P)"""
    offs = sorted({o for o in face32_parts(d)[0] if o != -1})
    return len(offs) > 1 and all(b - a == 0x400 for a, b in zip(offs, offs[1:]))


def face32_pixels(d, off):
    if face32_raw(d): return bytes(d[off:off + 1024])
    words, _ = wlzss.decompress(d, off)
    return b''.join(struct.pack('>H', w) for w in words)[:1024]


def recolour(px, src_pal, dst_pal):
    """32 x 32 8-bit picture from one palette to the nearest colours of another (index 0, the files'
    unused 0x801F, is never picked)"""
    rgb = lambda v: (v & 31, (v >> 5) & 31, (v >> 10) & 31)
    dst, near = [rgb(v) for v in dst_pal], {}
    for i in set(px):
        r, g, b = rgb(src_pal[i])
        near[i] = min(range(1, 256), key=lambda k: (dst[k][0] - r) ** 2 + (dst[k][1] - g) ** 2 + (dst[k][2] - b) ** 2)
    return bytes(near[i] for i in px)


def rebuild_face32(d, offs, fresh):
    """the file with entry offsets offs (old pictures, packed again in entry order) and freshly
    compressed pictures for the entries in fresh {entry: pixels}"""
    _, first, _ = face32_parts(d)
    out, placed, final = bytearray(d[:first]), {}, [-1] * 256
    for e in range(256):
        if e in fresh:
            final[e] = len(out); out += wlzss.compress(list(struct.unpack('>512H', fresh[e])))
        elif offs[e] != -1:
            o = offs[e]
            if o not in placed:
                _, end = wlzss.decompress(d, o)
                placed[o] = len(out); out += d[o:end]
            final[e] = placed[o]
        if len(out) % 2: out.append(0)
    struct.pack_into('>256i', out, 0, *final)
    return bytes(out)


def move_face32(mod, disc, moves):
    dd = disc.read('FACE32D.DAT'); d_offs, _, d_pal = face32_parts(dd)
    for f in FACE32:
        d = disc.read(f); offs, _, pal = face32_parts(d)
        new, fresh = list(offs), {}
        for p, s in moves:
            for t in range(3):
                e = 4 * p + t
                if offs[e] == -1: continue                     # this file shows no face for slot p
                if offs[4 * s + t] != -1:
                    new[e] = offs[4 * s + t]
                elif d_offs[4 * s + t] != -1:
                    fresh[e] = recolour(face32_pixels(dd, d_offs[4 * s + t]), d_pal, pal)
                else:
                    mod.rep.append(f'WARNING {f}: no tier-{t} face of {s} anywhere; slot {p} keeps its own')
        if fresh:
            data = rebuild_face32(d, new, fresh)
            if len(data) > FACE32_LIMIT:
                raise SystemExit(f'{f}: {len(data)} bytes after re-colouring, more than the {FACE32_LIMIT:#x} its loader has')
            mod.whole[f] = data
            mod.rep.append(f'{f}: {len(fresh)} faces re-coloured from FACE32D ({len(d)} -> {len(data)} bytes)')
        else:
            for e in range(256):
                if new[e] != offs[e]: mod.put(f, 4 * e, struct.pack('>i', new[e]))


def swap(disc, new_of, names=True):
    mod = Mod(disc)
    inv = {s: p for p, s in new_of.items()}
    moves = [(p, s) for p, s in sorted(new_of.items()) if p != s]

    # gameplay: the rows keyed by character id
    x033 = disc.read('X033.BIN')
    for table, size, what in ((STATS, STATS_LEN, 'stats'), (START, START_LEN, 'start')):
        rows = rows_by_char(x033, table, size)
        for s, p in inv.items():
            if not rows.get(s): raise SystemExit(f'X033: character {s} has no {what} row')
            for t in rows[s]: mod.put('X033.BIN', t, bytes([p]))
            mod.rep.append(f'X033 {what} rows of {s} ({len(rows[s])}) -> slot {p}')
    x024 = disc.read('X024.BIN')
    for s, p in inv.items():
        rows = rows_by_char(x024, PROMO, 4).get(s, [])
        for t in rows: mod.put('X024.BIN', t, bytes([p]))
        mod.rep.append(f'X024 promotion rows of {s} ({len(rows)}) -> slot {p}')

    # dialogue faces and combat models
    x022 = disc.read('X022.BIN')
    for p, s in moves:
        for t in range(3):
            mod.put('X022.BIN', FACES + 12 * (p + 60 * t), x022[FACES + 12 * (s + 60 * t):][:12])
        for name, base in MODELS.items():
            mod.put(name, base + 12 * p, disc.read(name)[base + 12 * s:][:12])
    mod.rep.append('X022 dialogue faces, X014/X044 model rows: ' + ', '.join(f'{p} <- {s}' for p, s in moves))

    # map sprites: the rows point at S's sets; the sets answer to P's id
    for name, base, kind in (('X007.BIN', BATTLE_ROWS, 'CBP'), ('X022.BIN', FIELD_ROWS, 'CBF')):
        d = disc.read(name)
        for p, s in moves:
            row = d[base + 28 * s:][:28]
            if rd16(row, 0) != s or rd16(d, base + 28 * p) != p:
                raise SystemExit(f'{name}: sprite rows {s}/{p} are not where expected')
            mod.put(name, base + 28 * p + 2, row[2:])
            sectors = sorted({rd16(row, 4 + 4 * k) for k in range(6)})
            sets = disc.by_index.get(rd16(row, 2))
            if not sets or not sets.startswith(kind): raise SystemExit(f'{name} row {s}: file {rd16(row, 2):#x} is not a {kind} file')
            set_ids(mod, sets, sectors, p, f'{name} row {p}')

    # status portraits: picture slots
    for p, s in moves:
        for t in range(3):
            src = disc.read(f'FACE64{"ABC"[s // 20]}.DAT')[(3 + 3 * (s % 20) + t) * SLOT64:][:SLOT64]
            mod.put(f'FACE64{"ABC"[p // 20]}.DAT', (3 + 3 * (p % 20) + t) * SLOT64, src)
            src = disc.read('FACE64D.DAT')[(3 + 3 * s + t) * SLOT64:][:SLOT64]
            mod.put('FACE64D.DAT', (3 + 3 * p + t) * SLOT64, src)
    mod.rep.append('FACE64A-D status portraits: ' + ', '.join(f'{p} <- {s}' for p, s in moves))

    # menu faces
    move_face32(mod, disc, moves)
    mod.rep.append('FACE32A-D menu faces: ' + ', '.join(f'{p} <- {s}' for p, s in moves))

    # names: the strings a new game copies into the records
    if names:
        for bank in NAME_BANKS:
            x = x5lib.X5(disc.read(bank), bank)
            strings = list(x.strings)
            for p, s in moves:
                strings[NAMES + p] = x.strings[NAMES + s]
            data = x5lib.encode(strings, x.font_base, x.font_kanji)
            if x5lib.X5(data, bank).strings != strings: raise SystemExit(f'{bank}: re-encoded bank does not read back')
            mod.whole[bank] = data
            mod.rep.append(f'{bank} names: ' + ', '.join(
                f'{p} "{x5lib.codes_to_text(x.strings[NAMES + p]).split("{")[0]}" -> '
                f'"{x5lib.codes_to_text(strings[NAMES + p]).split("{")[0]}"' for p, s in moves))
    return mod


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('image'); ap.add_argument('out'); ap.add_argument('pairs', nargs='+')
    ap.add_argument('--title', default=None)
    ap.add_argument('--no-names', dest='names', action='store_false', help='keep the slots\' names')
    a = ap.parse_args()
    num = lambda v: int(v, 16) if v.strip().lower().startswith('0x') else int(v)
    new_of = {}
    for x in a.pairs:
        try:
            p, s = (num(v) for v in x.split('='))
        except ValueError:
            raise SystemExit(f'"{x}": expected SLOT=CHARACTER, e.g. 30=33')
        if p in new_of: raise SystemExit(f'slot {p} given twice')
        new_of[p] = s
    if sorted(new_of) != sorted(new_of.values()):
        raise SystemExit('the pairs must form a permutation (each source once, sources = slots)')
    for c in new_of:
        if not 0 <= c < 60: raise SystemExit(f'{c}: characters are 0-59')
        if c in LEADERS + SPECIAL: raise SystemExit(f'{c}: leaders and Jane are not supported yet')
    disc = Disc(a.image)
    moved = [(p, s) for p, s in sorted(new_of.items()) if p != s]
    title = a.title or ('Character swap ' + ' '.join(f'{p}={s}' for p, s in moved) if len(moved) <= 4
                        else f'Character swap ({len(moved)} slots)')
    mod = swap(disc, new_of, a.names)
    desc = 'Moves characters between slots (graphics and gameplay): ' + \
           ', '.join(f'slot {p} gets character {s}' for p, s in sorted(new_of.items()) if p != s) + '.'
    mod.write(a.out, title, desc)
    print('\n'.join(mod.rep))


if __name__ == '__main__':
    main()
