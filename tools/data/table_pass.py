"""The edit sets' table changes written into a build (16 Dec 2026, the lead's option A: docs/DATA_EDITOR.md "Builds").

A player's edit set (the data editor: tools/editor/data_api.py) holds override rows per table in tables/<table>.csv, the
mod file action "changes" (docs/BUILDER_MODS.md). The builder gives a build the ticked sets' tables folders in the Mods
step's load order (SF3_TABLE_SETS, os.pathsep between them: tools/builder/recipes.py table_env). This pass writes only
what the sets change:
- for each table a set changes, the rows as the build has them (its own module's records) with data/overrides applied,
  then the same with the sets applied after them (tools/data/merge.py apply_overrides, apply_sets): only the cells that
  differ are written. data/overrides alone never writes anything (builds don't apply it to these records today).
- Items (APPLIED): X002's item rows. The table's place is found in the build, not taken from the disc: the build's map
  (<module>.BIN.map, relink_modules.py) says where x002_item_row (0x0602BC48 in S3's X002) is now, its code's literal
  pool holds the table's address, and the table must lie outside the relinked code region and its islands, inside the
  file. Not found: the build stops (Problem). Ids 0x12C-0x13D are the banks' rows (banks_build.item_rows: the source
  discs' records, then the sets' changes: bank_rows).
- Each value is checked against its column's own range (tools/data/items.py: Col and Field), here and before the build.
- Not applied yet (scan names them; the builder refuses such a set): the other tables, an item's name and description
  (the text steps don't take them yet), a scenario's own value (column@S1 ...: every bank shares S3's X002), new entries.

    python -I tools/data/table_pass.py check --set DIR [--set DIR ...]            what a build would apply, what it refuses
    python -I tools/data/table_pass.py x002 MODULE MAP OUT --set DIR [--set ...]  X002 with the sets' item changes"""
import os, sys, copy, json, struct, re, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path: sys.path.insert(0, HERE)

ENV = 'SF3_TABLE_SETS'
SHOP_FILE = 'shop_inventories.csv'           # an edit set's shop lists: tools/data/shop_inventory.py, not this pass
APPLIED = ('items',)                         # the tables a build writes today
TEXT_COLS = ('name', 'description')          # the project's text: the text steps don't take an edit set's yet
X002_BASE = 0x0602A000
ITEM_ROW_FN = 0x0602BC48                     # x002_item_row in S3's X002 (decomp/s3/x002.c): its literal is the table
ITEM_ROWS, ROW = 300, 24                     # the module's table: ids 0x000-0x12B
BANK_FIRST, BANK_ROWS = 300, 18              # the banks' rows: ids 0x12C-0x13D (banks.h BANK_ITEM_FIRST, _ROWS_N)
KEEP = ('sf3sync_id', 'note', 'based_on')


class Problem(Exception):
    pass


def sets_setting():
    """the ticked edit sets' tables folders the build was given (SF3_TABLE_SETS), in load order; [] when none"""
    return [q for q in (os.environ.get(ENV) or '').split(os.pathsep) if q.strip()]


def set_name(d):
    """an edit set's name for messages (its mod.json, the folder above tables/), else the folder's"""
    m = os.path.dirname(os.path.abspath(d))
    try: return json.load(open(os.path.join(m, 'mod.json'), encoding='utf-8')).get('name') or os.path.basename(m)
    except (OSError, ValueError): return os.path.basename(m)


def set_tables(d):
    """{table: path} of an edit set's table changes (its tables folder, without the shop lists)"""
    try: names = sorted(os.listdir(d))
    except OSError: return {}
    return {n[:-4]: os.path.join(d, n) for n in names if n.endswith('.csv') and n != SHOP_FILE}


def _merge():
    import merge
    return merge


def _items():
    import items
    return items


def _read(path):
    from common import read_csv
    return read_csv(path)


def _layout_fields():
    """{column: Field} of an item row (tools/data/items.py LAYOUT)"""
    return {f.col.name: f for f in _items().LAYOUT.fields}


def _cells(r):
    """a set row's filled cells (the key, based_on's place and the note left out)"""
    return {c: (v or '').strip() for c, v in r.items() if c and c not in KEEP and (v or '').strip()}


def _id(s):
    from common import number
    return number(s)


# ---------------------------------------------------------------------------------------------- what a set changes
def scan(sets):
    """SETS: [tables folder] -> (problems, applied): every change the build can't apply, in words (the builder refuses the
    set: "not applied in builds yet", a value outside its column's range, an unknown item), and [(set, table, count)] of
    the rows it applies. Needs no module: the values' own columns are checked"""
    fields = _layout_fields()
    problems, applied = [], []
    for d in sets:
        name = set_name(d)
        for t, path in set_tables(d).items():
            if t not in APPLIED:
                head, rows = _read(path)
                if rows: problems.append(f'{name}: the {t.replace("_", " ")} changes are not applied in builds yet')
                continue
            head, rows = _read(path)
            n = 0
            for r in rows:
                sid = (r.get('sf3sync_id') or '').strip()
                cells = _cells(r)
                if not cells: continue
                n += 1
                try: i = _id(sid)
                except ValueError: i = None
                if (r.get('based_on') or '').strip() or i is None or not 0 <= i < BANK_FIRST + BANK_ROWS:
                    problems.append(f'{name}: items {sid}: new entries are not applied in builds yet'); continue
                for c, v in cells.items():
                    base, at, disc = c.partition('@')
                    if at:
                        problems.append(f'{name}: items {sid} {c}: a scenario\'s own value is not applied in builds yet '
                                        '(every scenario uses one item table)')
                    elif c in TEXT_COLS:
                        problems.append(f'{name}: items {sid} {c}: names and descriptions are not applied in builds yet')
                    elif c not in fields:
                        problems.append(f'{name}: items {sid}: {c} is not a column a build writes')
                    else:
                        try: fields[c].put(bytearray(ROW), fields[c].col.parse(v))
                        except ValueError as e: problems.append(f'{name}: items {sid} {e}')
            if n: applied.append((name, t, n))
    return problems, applied


# ---------------------------------------------------------------------------------------------- the cells to write
def item_changes(recs, sets, odir=None):
    """RECS {item id: 24-byte row as the build has it} -> ({id: {column: value}} of the cells the sets change, notes).
    The rows with data/overrides, then with data/overrides and the sets in order: only the cells that differ"""
    merge = _merge()
    odir = odir or merge.OVERRIDES
    L = _items().LAYOUT
    rows = [dict(sf3sync_id=f'0x{i:03X}', **L.unpack(r)) for i, r in sorted(recs.items())]
    head = ['sf3sync_id'] + [c.name for c in L.cols()]
    M = type('M', (), {})
    before = M(); before.out = {'items': (list(head), rows)}
    merge.apply_overrides(before, odir)
    after = M(); after.out = {'items': (list(head), copy.deepcopy(rows))}
    notes = [n for n in merge.apply_sets(after, [(set_name(d), d) for d in sets], {}) if ': overrides changed ' not in n]
    fields = _layout_fields()
    was = {merge.id_key(r['sf3sync_id']): r for r in before.out['items'][1]}
    out = {}
    for r in after.out['items'][1]:
        k = merge.id_key(r['sf3sync_id'])
        if k not in was: continue                       # (a new entry: scan refuses it)
        for c, v in r.items():
            if c not in fields or '@' in c: continue
            a, b = fields[c].col.parse(was[k].get(c, '')), fields[c].col.parse(v)
            if b is not None and a != b: out.setdefault(_id(r['sf3sync_id']), {})[c] = b
    return out, notes


def put_row(rec, cells, label=''):
    """REC with CELLS {column: value} written by the columns' own fields (items.py; the area last, as the layout has it);
    a value outside its column's range -> Problem"""
    rec = bytearray(rec)
    for f in _items().LAYOUT.fields:
        if f.col.name in cells:
            try: f.put(rec, cells[f.col.name])
            except ValueError as e: raise Problem(f'{label}{e}')
    return bytes(rec)


# --------------------------------------------------------------------------------------------- the place in X002
def read_map(text):
    """a relinked module's map (relink_modules.py) -> (region lo, hi, [(island start, end)], {old: (new, size)})"""
    lines = text.splitlines()
    g = re.search(r'the region ([0-9A-F]{8})-([0-9A-F]{8})', lines[0] if lines else '')
    if not g: raise Problem('the module\'s map has no region line')
    isl = next((ln for ln in lines[1:3] if ln.startswith('islands: ')), 'islands: ')
    fns = {int(m.group(1), 16): (int(m.group(2), 16), int(m.group(3)))
           for m in re.finditer(r'^([0-9A-F]{8}) -> ([0-9A-F]{8})\s+(\d+) bytes', text, re.M)}
    return (int(g.group(1), 16), int(g.group(2), 16),
            [(int(a, 16), int(b, 16)) for a, b in re.findall(r'([0-9A-F]{8})-([0-9A-F]{8})', isl)], fns)


def x002_place(x02, map_text):
    """the address of the item table in this build of X002: the literal of x002_item_row (where the build's map puts it)
    that names a table of 300 rows outside the relinked region and its islands, inside the file. Not exactly one: Problem"""
    lo, hi, isl, fns = read_map(map_text)
    if ITEM_ROW_FN not in fns: raise Problem('X002\'s map doesn\'t name x002_item_row (0x0602BC48): the item table can\'t be found')
    at, size = fns[ITEM_ROW_FN]
    o = at - X002_BASE
    if not 0 <= o < len(x02): raise Problem(f'x002_item_row is at {at:08X}, outside X002')
    end = X002_BASE + len(x02)
    words = {struct.unpack_from('>I', x02, o + k)[0] for k in range(0, min(size, len(x02) - o) - 3, 2)}
    span = ITEM_ROWS * ROW
    cands = sorted(w for w in words if X002_BASE <= w and w + span <= end and (w % 2 == 0)
                   and not (w < hi and w + span > lo) and not any(w < b and w + span > a for a, b in isl))
    if len(cands) != 1:
        raise Problem(f'the item table can\'t be found in this build of X002 (x002_item_row at {at:08X} names '
                      f'{", ".join(f"{w:08X}" for w in cands) or "no table"} outside its code)')
    return cands[0]


# ------------------------------------------------------------------------------------------------------ the writes
def apply_x002(x02, map_text, sets, odir=None):
    """X002 (a build's) with the sets' item changes for ids 0x000-0x12B -> (bytes, report lines). Without sets, or when they
    change nothing there, X02 as it is (no map read)"""
    x02 = bytes(x02)
    if not sets: return x02, []
    problems, _ = scan(sets)
    if problems: raise Problem('the edit sets\' changes a build can\'t apply:\n  ' + '\n  '.join(problems))
    wanted = {i for d in sets for p in [set_tables(d).get('items')] if p for r in _read(p)[1] if _cells(r)
              for i in [_id(r['sf3sync_id'])] if i < ITEM_ROWS}      # (a row with no cells is not read: its id may be anything)
    if not wanted: return x02, []
    base = x002_place(x02, map_text) - X002_BASE
    recs = {i: x02[base + ROW * i:base + ROW * (i + 1)] for i in range(ITEM_ROWS)}
    cells, notes = item_changes(recs, sets, odir)
    if not cells: return x02, [f'X002: the edit sets change no item row ({len(wanted)} rows say the build\'s values)'] + notes
    out = bytearray(x02)
    for i, c in sorted(cells.items()):
        out[base + ROW * i:base + ROW * (i + 1)] = put_row(recs[i], c, f'items 0x{i:03X} ')
    rep = [f'X002: the edit sets\' item changes, {sum(len(c) for c in cells.values())} cells in {len(cells)} rows (the table '
           f'at {X002_BASE + base:08X}, from x002_item_row in the build\'s map): '
           + '; '.join(f'0x{i:03X} ' + ', '.join(f'{k} {v}' for k, v in c.items()) for i, c in sorted(cells.items())[:12])
           + (' ...' if len(cells) > 12 else '')]
    return bytes(out), rep + notes


def bank_rows(rows, sets, odir=None):
    """the banks' rows (ids 0x12C-0x13D, 24 bytes each, as banks_build.item_rows reads them from their discs) with the
    sets' changes -> (bytes, report lines)"""
    if not sets: return bytes(rows), []
    problems, _ = scan(sets)
    if problems: raise Problem('the edit sets\' changes a build can\'t apply:\n  ' + '\n  '.join(problems))
    recs = {BANK_FIRST + k: bytes(rows[ROW * k:ROW * (k + 1)]) for k in range(len(rows) // ROW)}
    cells, notes = item_changes(recs, sets, odir)
    if not cells: return bytes(rows), []
    out = bytearray(rows)
    for i, c in sorted(cells.items()):
        k = i - BANK_FIRST
        out[ROW * k:ROW * (k + 1)] = put_row(recs[i], c, f'items 0x{i:03X} ')
    return bytes(out), [f'X002: the edit sets\' changes to the banks\' rows: ' +
                        '; '.join(f'0x{i:03X} ' + ', '.join(f'{k} {v}' for k, v in c.items()) for i, c in sorted(cells.items()))] + notes


def apply_to_module(name, data, map_text, sets, odir=None):
    """one module with the sets' changes (SF3PC's request, 16 Dec 2026: one call, as growth_randomizer.apply_to_module) ->
    (bytes, report lines); a module this pass doesn't write comes back as it is"""
    if name.upper() == 'X002.BIN': return apply_x002(data, map_text, sets, odir)
    return bytes(data), []


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    c = sub.add_parser('check'); c.add_argument('--set', action='append', default=[])
    x = sub.add_parser('x002'); x.add_argument('module'); x.add_argument('map'); x.add_argument('out')
    x.add_argument('--set', action='append', default=[])
    a = ap.parse_args(argv)
    if a.cmd == 'check':
        problems, applied = scan(a.set)
        for name, t, n in applied: print(f'{name}: {t}: {n} rows a build applies')
        for p in problems: print('PROBLEM:', p)
        return 1 if problems else 0
    try:
        new, rep = apply_x002(open(a.module, 'rb').read(), open(a.map, encoding='utf-8').read(), a.set)
    except Problem as e:
        print(e, file=sys.stderr); return 1
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    open(a.out, 'wb').write(new)
    print('\n'.join(rep) or 'X002: no item changes')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
