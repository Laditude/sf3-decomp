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
    character word; the sets those sectors point at (CBPss.CHP, CBFss.CHP) carry their sprite id in
    their entries, rewritten from S to P;
  - status portraits: FACE64A/B/C slot 3 + 3 (c % 20) + t and FACE64D slot 3 + 3 c + t (0x2000 bytes
    each) take S's pictures;
  - menu faces: FACE32A-D entry 4 c + t (u32 offset into the file) takes S's entry when S's face is
    in the same file;
  - the name (--no-names leaves it): a new game copies string 0x13A + c of the loaded text bank
    into each record's 14-byte name (X033 0x0607807C), and dialogue (code 0x11) and the menus print
    the record's name. NAME_BANKS are rebuilt with strings 0x13A + P taken from 0x13A + S (whole
    files: the bank is re-encoded).
Not yet: the leaders (0, 7, 20: X008's scene-start table and CBW files), Jane (59: S3's own special
cases), and the X013 friendship/support tables (slot-bound).
"""
import os, sys, json, struct, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
sys.path.insert(0, os.path.join(HERE, '..', 'text'))
from iso import Iso
import x5lib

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

    def write(self, out, title, desc):
        g = os.path.join(out, title, 'GS-9203'); os.makedirs(g, exist_ok=True)
        for f in os.listdir(g): os.remove(os.path.join(g, f))
        for name, data in sorted(self.whole.items()):
            open(os.path.join(g, name), 'wb').write(data)
            self.rep.append(f'{name}: whole file, {len(data)} bytes (was {len(self.disc.read(name))})')
        for name in sorted(self.new):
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


def set_ids(mod, name, sectors, old_id, new_id, why):
    """rewrite sprite id old_id -> new_id in the entries of the sets starting at these sectors"""
    d = mod.disc.read(name); n = 0
    for s in sectors:
        o = s * 0x800
        for k in range(16):
            sid = rd16(d, o + 0x18 * k)
            if sid == 0xFFFF: break
            if sid == old_id:
                mod.put(name, o + 0x18 * k, struct.pack('>H', new_id)); n += 1
    if not n: raise SystemExit(f'{name}: no set entry with id {old_id} at sectors {sectors}')
    mod.rep.append(f'{name}: {n} set entries {old_id} -> {new_id} ({why})')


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
            set_ids(mod, f'{kind}{s:02d}.CHP', sectors, s, p, f'{name} row {p}')

    # status portraits: picture slots
    for p, s in moves:
        for t in range(3):
            src = disc.read(f'FACE64{"ABC"[s // 20]}.DAT')[(3 + 3 * (s % 20) + t) * SLOT64:][:SLOT64]
            mod.put(f'FACE64{"ABC"[p // 20]}.DAT', (3 + 3 * (p % 20) + t) * SLOT64, src)
            src = disc.read('FACE64D.DAT')[(3 + 3 * s + t) * SLOT64:][:SLOT64]
            mod.put('FACE64D.DAT', (3 + 3 * p + t) * SLOT64, src)
    mod.rep.append('FACE64A-D status portraits: ' + ', '.join(f'{p} <- {s}' for p, s in moves))

    # menu faces: offset entries inside each file
    for f in ('FACE32A.DAT', 'FACE32B.DAT', 'FACE32C.DAT', 'FACE32D.DAT'):
        d = disc.read(f)
        ent = lambda c, t: struct.unpack_from('>i', d, 4 * (4 * c + t))[0]
        for p, s in moves:
            for t in range(3):
                if ent(s, t) == -1 and ent(p, t) == -1: continue
                if ent(s, t) == -1:
                    mod.rep.append(f'WARNING {f}: no face for {s} tier {t}; slot {p} keeps its own'); continue
                mod.put(f, 4 * (4 * p + t), struct.pack('>i', ent(s, t)))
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
    new_of = {}
    for x in a.pairs:
        p, s = (int(v, 0) for v in x.split('='))
        new_of[p] = s
    if sorted(new_of) != sorted(new_of.values()):
        raise SystemExit('the pairs must form a permutation (each source once, sources = slots)')
    for c in new_of:
        if not 0 <= c < 60: raise SystemExit(f'{c}: characters are 0-59')
        if c in LEADERS + SPECIAL: raise SystemExit(f'{c}: leaders and Jane are not supported yet')
    disc = Disc(a.image)
    title = a.title or 'Character swap ' + ' '.join(f'{p}={s}' for p, s in sorted(new_of.items()))
    mod = swap(disc, new_of, a.names)
    desc = 'Moves characters between slots (graphics and gameplay): ' + \
           ', '.join(f'slot {p} gets character {s}' for p, s in sorted(new_of.items()) if p != s) + '.'
    mod.write(a.out, title, desc)
    print('\n'.join(mod.rep))


if __name__ == '__main__':
    main()
