"""The spell pack's changes to the game's own spells (OPT_SPELL_PACK, catalog spell-pack, 4MB only; 6 Dec 2026, the owner's Spells
sheet Book2, plan phase P2). data/spells/spell_pack_changes.csv holds only the owner's values where the sheet differs from the game:
one row per spell and level (level blank: the spell's own byte, its element), only the changed cells filled (a level's range_max and
range_min share one byte: both or neither), never a copy of the game's rows. This writes the two headers the C reads:

    decomp/s3/x002_spell_pack.h    x002.c's DATA_AT lines (under OPT_SPELL_PACK): each run of filled cells over X002's spell table
                                   (0x0602F16C + 20 x id: +2 element, +4 + 4 x (level - 1) {range max << 4 | min, area, MP, power})
    decomp/include/spell_pack.h    spell_pack_fx_level(spell, level): x013_fx_code (X013 0x06086978) shows a level with an anim_level
                                   as that level's animation (0-based in, 0-based out), so EFFECT.BIN's block sees a code it knows

    python -I tools/data/spell_pack.py [--check]       write the headers from the CSV (--check: exit 1 when they differ from it)
    python -I tools/data/spell_pack.py --sheet BOOK2.xlsx [--game Work/data/S3/spells.csv]
                                       the game's rows with the CSV applied against the owner's sheet, row by row (the game's rows are
                                       read from the player's extracted table at run time, not stored); exit 1 when a row differs
                                       that the pack should cover
Library: read_changes(path) -> [row dict]; apply(table, changes) -> the table (bytes, 20 a spell) with the changes."""
import os, sys, csv, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
CSV = os.path.join(REPO, 'data', 'spells', 'spell_pack_changes.csv')
OUT_ROWS = os.path.join(REPO, 'decomp', 's3', 'x002_spell_pack.h')
OUT_FX = os.path.join(REPO, 'decomp', 'include', 'spell_pack.h')
TABLE, ROW, N_SPELLS = 0x0602F16C, 20, 74          # X002's spell table (S3; the PD Standalone's rows 0-73 are in the same place)
ELEMENTS = ('Earth', 'Fire', 'Ice', 'Lightning', 'Wind', 'Light', 'Dark', 'Poison')
LEVEL_FIELDS = ('range_max', 'range_min', 'area', 'mp', 'power')
# the sheet's rows the pack leaves out, with the reason (the brief: the * rows wait for question SPL1; the Poison element is
# POISON_ELEMENT's). Drain's levels 3-4 were left out until the owner's SPL8 answer (6 Dec 2026, A: level 3 takes HP, level 4 MP)
LEFT_OUT = {'Rockfall*': 'question SPL1 (the * rows)', 'Blizzard*': 'question SPL1 (the * rows)'}
LEFT_OUT_LEVELS = {}
SHEET_IDS = {'Blessing': 0x46, 'Rockfall*': 0x32}  # sheet names the game repeats (Blessing 0x46 / 0x49) or marks
# the element byte (+2) of these rows is POISON_ELEMENT's (psn1, branch poison-element: Charm, Antidote, Acid Breath, Demon King): the
# pack never writes it, so the two switches compose; the pack writes only the cells the CSV fills, never whole rows
POISON_OWNED = {0x0F: 'Charm', 0x14: 'Antidote', 0x24: 'Acid Breath', 0x3F: 'Demon King'}


def _int(v, what):
    try: return int(v, 0)
    except ValueError: raise ValueError(f'{what}: {v!r} is not a number')


def read_changes(path=CSV):
    """[{id, name, level (1-4 or None), element, range_max, ..., anim_level (None when blank)}], checked"""
    out, seen = [], set()
    with open(path, encoding='utf-8', newline='') as f:
        for n, r in enumerate(csv.DictReader(f), 2):
            if not (r.get('id') or '').strip(): continue
            w = f'{os.path.basename(path)} line {n}'
            g = lambda k: (r.get(k) or '').strip()
            c = dict(id=_int(g('id'), w), name=g('name'), level=_int(g('level'), w) if g('level') else None,
                     note=g('note'), line=n)
            for k in ('element',) + LEVEL_FIELDS + ('anim_level',):
                c[k] = _int(g(k), f'{w} {k}') if g(k) else None
            if not 0 < c['id'] < N_SPELLS: raise ValueError(f'{w}: id {c["id"]:#x} is not one of the game\'s spells (1-{N_SPELLS - 1}); a new spell is Extended Spells\'')
            if not c['name']: raise ValueError(f'{w}: no name (the owner\'s row name)')
            key = (c['id'], c['level'])
            if key in seen: raise ValueError(f'{w}: {c["name"]} level {c["level"]} twice')
            seen.add(key)
            if c['level'] is None:
                if any(c[k] is not None for k in LEVEL_FIELDS + ('anim_level',)):
                    raise ValueError(f'{w}: a row without a level holds the element only')
                if c['element'] is None: raise ValueError(f'{w}: nothing changed')
                if c['id'] in POISON_OWNED:
                    raise ValueError(f'{w}: {POISON_OWNED[c["id"]]}\'s element byte is POISON_ELEMENT\'s, not the spell pack\'s')
                if not 0 <= c['element'] < len(ELEMENTS): raise ValueError(f'{w}: element {c["element"]} (0-{len(ELEMENTS) - 1})')
            else:
                if not 1 <= c['level'] <= 4: raise ValueError(f'{w}: level {c["level"]} (1-4)')
                if c['element'] is not None: raise ValueError(f'{w}: the element is the spell\'s (a row without a level)')
                if (c['range_max'] is None) != (c['range_min'] is None):
                    raise ValueError(f'{w}: range_max and range_min share a byte: give both or neither')
                if c['range_max'] is not None and not (0 <= c['range_min'] <= c['range_max'] <= 3):
                    raise ValueError(f'{w}: range {c["range_min"]}-{c["range_max"]} (0-3, the nearest first: X012\'s reach table has 4 entries)')
                if c['area'] is not None and not 1 <= c['area'] <= 4: raise ValueError(f'{w}: area {c["area"]} (1-4)')
                for k in ('mp', 'power'):
                    if c[k] is not None and not 0 <= c[k] <= 255: raise ValueError(f'{w}: {k} {c[k]} (0-255)')
                if c['anim_level'] is not None and not 1 <= c['anim_level'] < c['level']:
                    raise ValueError(f'{w}: anim_level {c["anim_level"]} (a lower level of the spell whose animation the game has)')
                if all(c[k] is None for k in LEVEL_FIELDS + ('anim_level',)): raise ValueError(f'{w}: nothing changed')
            out.append(c)
    return out


def row_bytes(c):
    """{offset in the spell's row: byte} of a change"""
    if c['level'] is None: return {2: c['element']}
    o, b = 4 + 4 * (c['level'] - 1), {}
    if c['range_max'] is not None: b[o] = c['range_max'] << 4 | c['range_min']
    for i, k in enumerate(('area', 'mp', 'power'), 1):
        if c[k] is not None: b[o + i] = c[k]
    return b


def apply(table, changes):
    t = bytearray(table)
    for c in changes:
        for o, v in row_bytes(c).items(): t[ROW * c['id'] + o] = v
    return bytes(t)


def _what(c):
    if c['level'] is None: return f'element {ELEMENTS[c["element"]]}'
    p = []
    if c['range_max'] is not None: p.append(f'range {c["range_min"]}-{c["range_max"]}')
    p += [f'{k if k != "mp" else "MP"} {c[k]}' for k in ('area', 'mp', 'power') if c[k] is not None]
    return ', '.join(p)


def rows_header(changes):
    L = ['/* x002_spell_pack.h: generated by tools/data/spell_pack.py from data/spells/spell_pack_changes.csv (the owner\'s values only);',
         ' * edit the CSV, not this file. OPT_SPELL_PACK: X002\'s spell table 0x0602F16C + 20 x id (+2 element; level n at +4 + 4 x (n - 1):',
         ' * range max << 4 | min, area, MP, power), one DATA_AT a run of changed bytes. Included by x002.c */']
    for c in sorted(changes, key=lambda c: (c['id'], c['level'] or 0)):
        b = row_bytes(c)
        offs = sorted(b)
        runs, cur = [], [offs[0]]
        for o in offs[1:]:
            if o == cur[-1] + 1: cur.append(o)
            else: runs.append(cur); cur = [o]
        runs.append(cur)
        lv = f' L{c["level"]}' if c['level'] else ''
        for run in runs:
            a = TABLE + ROW * c['id'] + run[0]
            vals = ', '.join(str(b[o]) for o in run)
            L.append(f'DATA_AT(0x{a:08X}) const u8 x002_sp_{c["id"]:02x}_{run[0]:02d}[{len(run)}] = {{ {vals} }};    /* {c["name"]}{lv}: {_what(c)} */')
    return '\n'.join(L) + '\n'


def fx_map(changes):
    """{spell: {0-based level: 0-based level shown}}"""
    m = {}
    for c in changes:
        if c['anim_level'] is not None: m.setdefault(c['id'], {})[c['level'] - 1] = c['anim_level'] - 1
    return m


def fx_header(changes, names=None):
    m = fx_map(changes)
    names = names or {c['id']: c['name'] for c in changes}
    groups = {}                                     # the same level map: one test for all its spells
    for s, lv in sorted(m.items()): groups.setdefault(tuple(sorted(lv.items())), []).append(s)
    L = ['/* spell_pack.h: generated by tools/data/spell_pack.py from data/spells/spell_pack_changes.csv (its anim_level column); edit the',
         ' * CSV, not this file. OPT_SPELL_PACK (X013 x013_fx_code 0x06086978): a level the game\'s effect-code table (0x06087A58) and its',
         ' * blocks never had shows a level they have, so the effect block gets a code it was written for. Comparisons only: the hybrid',
         ' * linker has no data sections. */', '#ifndef SPELL_PACK_H', '#define SPELL_PACK_H', '', '#include "sf3.h"', '',
         '/* the 0-based level whose animation spell s at 0-based level lv shows */',
         'static inline __attribute__((always_inline)) s32 spell_pack_fx_level(s32 s, s32 lv)', '{']
    for lvmap, spells in groups.items():
        cond_s = ' || '.join(f's == 0x{s:02X}' for s in spells)
        if len(spells) > 1: cond_s = f'({cond_s})'
        shown = {t for _, t in lvmap}
        lvs = [l for l, _ in lvmap]
        who = ', '.join(names.get(s, f'0x{s:02X}') for s in spells)
        if len(shown) == 1 and lvs == list(range(lvs[0], lvs[-1] + 1)):
            cond_l = f'lv == {lvs[0]}' if len(lvs) == 1 else f'lv >= {lvs[0]} && lv <= {lvs[-1]}'
            L.append(f'    if ({cond_l} && {cond_s}) return {shown.pop()};   /* {who}: L{"/L".join(str(l + 1) for l in lvs)} as L{lvmap[0][1] + 1} */')
        else:
            for l, t in lvmap:
                L.append(f'    if (lv == {l} && {cond_s}) return {t};   /* {who}: L{l + 1} as L{t + 1} */')
    L += ['    return lv;', '}', '', '#endif', '']
    return '\n'.join(L)


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8', newline='\n') as f: f.write(text)


# ---- the owner's sheet ---------------------------------------------------------------------------------------------------
def sheet_rows(path):
    """the Spells sheet's rows as lists of cell texts (standard library only: no openpyxl in a python -I run)"""
    import zipfile, re
    import xml.etree.ElementTree as ET
    ns = {'m': 'http://schemas.openxmlformats.org/spreadsheetml/2006/main',
          'r': 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
    col = lambda ref: sum((ord(ch) - 64) * 26 ** i for i, ch in enumerate(reversed(re.match(r'[A-Z]+', ref).group(0)))) - 1
    with zipfile.ZipFile(path) as z:
        shared = []
        if 'xl/sharedStrings.xml' in z.namelist():
            for si in ET.fromstring(z.read('xl/sharedStrings.xml')).findall('m:si', ns):
                shared.append(''.join(t.text or '' for t in si.iter('{%s}t' % ns['m'])))
        sheets = ET.fromstring(z.read('xl/workbook.xml')).find('m:sheets', ns).findall('m:sheet', ns)
        sh = next((s for s in sheets if s.get('name') == 'Spells'), sheets[0])
        rid = sh.get('{%s}id' % ns['r'])
        tgt = next(r.get('Target') for r in ET.fromstring(z.read('xl/_rels/workbook.xml.rels')) if r.get('Id') == rid).lstrip('/')
        tgt = tgt if tgt.startswith('xl/') else 'xl/' + tgt
        out = []
        for row in ET.fromstring(z.read(tgt)).iter('{%s}row' % ns['m']):
            cells = {}
            for c in row.findall('m:c', ns):
                t, v = c.get('t'), c.find('m:v', ns)
                if t == 'inlineStr': val = ''.join(x.text or '' for x in c.iter('{%s}t' % ns['m']))
                elif v is None: val = ''
                elif t == 's': val = shared[int(v.text)]
                else: val = v.text
                cells[col(c.get('r'))] = val
            if cells: out.append((int(row.get('r')), [cells.get(i, '') for i in range(max(cells) + 1)]))
        return out


def check_sheet(sheet, game, changes):
    """lines and the number of problems: each sheet row naming one of the game's spells against the game's row with the CSV
    applied (the element, and per level the distance max x 10 + min, targets = area, damage = power, cost = MP)"""
    grows = {}
    with open(game, encoding='utf-8', newline='') as f:
        for r in csv.DictReader(f): grows[int(r['id'], 0)] = r
    byname = {}
    for i, r in sorted(grows.items()): byname.setdefault(r['name'], i)
    def num(v):
        try: return int(float(v))
        except ValueError: return None
    lines, bad = [], 0
    rows = sheet_rows(sheet)
    head = [h.strip().lower() for h in rows[0][1]]
    ix = lambda name: head.index(name.lower())
    for rn, cells in rows[1:]:
        cells = cells + [''] * (len(head) - len(cells))
        name = cells[ix('Name')].strip()
        if not name or cells[ix('Element')].strip() not in ELEMENTS: continue
        sid = SHEET_IDS.get(name, byname.get(name))
        if name in LEFT_OUT: lines.append(f'row {rn} {name}: left out ({LEFT_OUT[name]})'); continue
        if sid is None: lines.append(f'row {rn} {name}: a new spell (Extended Spells)'); continue
        g = grows[sid]
        have = {k: num(g[k]) for k in g if k.startswith('L') or k == 'element'}
        for c in changes:
            if c['id'] != sid: continue
            if c['level'] is None: have['element'] = c['element']; continue
            p = f'L{c["level"]}_'
            for k in LEVEL_FIELDS:
                if c[k] is not None: have[p + k] = c[k]
        diffs, skipped = [], []
        el = ELEMENTS.index(cells[ix('Element')].strip())
        if el != have['element']:
            (skipped if el == 7 else diffs).append(f'element {ELEMENTS[have["element"]]} -> {ELEMENTS[el]}' + (' (POISON_ELEMENT\'s)' if el == 7 else ''))
        for lv in range(1, 5):
            p = f'L{lv}_'
            want = dict(dist=num(cells[ix(f'Lv{lv}Distance')]), area=num(cells[ix(f'Lv{lv}Targes')]),
                        power=num(cells[ix(f'Lv{lv}Damage')]), mp=num(cells[ix(f'Lvl{lv}Cost')]))
            got = dict(dist=have[p + 'range_max'] * 10 + have[p + 'range_min'], area=have[p + 'area'], power=have[p + 'power'], mp=have[p + 'mp'])
            d = [f'{k} {got[k]} -> {want[k]}' for k in want if want[k] != got[k]]
            if d: (skipped if (sid, lv) in LEFT_OUT_LEVELS else diffs).append(f'L{lv} ' + ', '.join(d) + (f' ({LEFT_OUT_LEVELS[(sid, lv)]})' if (sid, lv) in LEFT_OUT_LEVELS else ''))
        if diffs: bad += 1; lines.append(f'row {rn} {name} (0x{sid:02X}): DIFFERS: ' + '; '.join(diffs))
        elif skipped: lines.append(f'row {rn} {name} (0x{sid:02X}): equal but for the left-out parts: ' + '; '.join(skipped))
        else: lines.append(f'row {rn} {name} (0x{sid:02X}): equal')
    return lines, bad


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--check', action='store_true', help='exit 1 when a header differs from what the CSV gives')
    ap.add_argument('--csv', default=CSV)
    ap.add_argument('--sheet', metavar='BOOK2.xlsx', help='compare the game\'s rows with the CSV applied against the owner\'s sheet')
    ap.add_argument('--game', help='the game\'s spells table (default Work/data/S3/spells.csv, tools/data/extract.py)')
    a = ap.parse_args()
    ch = read_changes(a.csv)
    if a.sheet:
        sys.path.insert(0, HERE)
        from common import WORK_DATA
        lines, bad = check_sheet(a.sheet, a.game or os.path.join(WORK_DATA, 'S3', 'spells.csv'), ch)
        print('\n'.join(lines))
        print(f'{len(lines)} sheet rows; {bad} differ from the game with the pack')
        return 1 if bad else 0
    outs = ((OUT_ROWS, rows_header(ch)), (OUT_FX, fx_header(ch)))
    if a.check:
        bad = [p for p, t in outs if not os.path.isfile(p) or open(p, encoding='utf-8', newline='').read() != t]
        for p in bad: print(f'{os.path.relpath(p, REPO)} differs from {os.path.relpath(a.csv, REPO)} (run tools/data/spell_pack.py)')
        print(f'{len(ch)} changes; headers {"DIFFER" if bad else "match"}')
        return 1 if bad else 0
    for p, t in outs: write(p, t)
    print(f'{len(ch)} changes: {os.path.relpath(OUT_ROWS, REPO)} ({rows_header(ch).count("DATA_AT(")} DATA_AT runs), '
          f'{os.path.relpath(OUT_FX, REPO)} ({sum(len(v) for v in fx_map(ch).values())} levels mapped)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
