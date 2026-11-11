"""Turn an edited copy of the merged tables into override rows: only the changed cells and the new rows go to
data/overrides/<table>.csv (docs/DATA_TABLES.md "Editing a copy").

    python -I diff_overrides.py EDITED [--base DIR] [--fresh DIR] [--overrides DIR] [--dry-run]
    python -I diff_overrides.py --schema BASE [--fresh DIR]      what changed between an older copy and the fresh merge

EDITED: the folder the user edits (e.g. Work/data_edit; never written). FRESH: the freshly merged tables
(default Work/data/merged; run tools/data/extract.py first). BASE: the merged tables the copy was made from (a
snapshot, Work/data/snapshots/...): with it, an edit is a cell where EDITED differs from BASE (so changes the merge
itself made since are not taken for the user's); without it, every cell where EDITED differs from FRESH.

Rows are matched by their key columns; when the project id of a row moved between BASE and FRESH (an enemy type
renumbered), by its per-disc id columns (S1_id .. PD_id), which do not move. Edits in a column the schema renamed
go to the new name (RENAMES, or a column of FRESH that holds BASE's values of the old one on nearly every row);
cells nothing can place are listed. New rows (no match in BASE or FRESH) become override rows with all their filled
cells. Rows missing from EDITED are reported, never applied. Existing override rows are kept: the diff's cells are
written into them by key."""
import os, sys, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import read_csv, write_csv, number, WORK_DATA, OVERRIDES, TAGS
import merge

# schema changes since a copy was made: {table: {old column: new column}}, {old table: new table}
RENAMES = {t: {c: 'sf3sync_id'} for t, c in merge.RENAMED.items()}
RENAMES['monster_types'] = {'type': 'sf3sync_id'}
for _t in ('weapon_spells', 'element_bonus'):
    RENAMES[_t].update({f'{d}_row': f'{d}_id' for d in TAGS})
TABLE_RENAMES = {'monsters': 'monster_types'}
ID_COLS = [f'{t}_id' for t in TAGS] + [f'{t}_row' for t in TAGS]     # _row: copies made before sf3sync_id


def cell(col, v):
    """a cell for comparing: in a '<column>@<disc>' column an older copy's blank means 'same' and 0 means 'none'"""
    v = (v or '').strip()
    if '@' in col:
        if v == '': return 'same'
        if v.lower() in ('0', '0x00', '0x000', '0x0000'): return 'none'
    return v


def best_snapshot(edited, snaps):
    """the snapshot the copy was most likely made from: the most rows identical to the copy's"""
    ed = {t: {tuple(sorted(r.items())) for r in rows} for t, (h, rows) in load_dir(edited).items()}
    def score(sd):
        return sum(len(ed.get(t, set()) & {tuple(sorted(r.items())) for r in rows}) for t, (h, rows) in load_dir(sd).items())
    return max(snaps, key=lambda sd: (score(sd), sd))


def load_dir(d):
    out = {}
    if not d or not os.path.isdir(d): return out
    for f in sorted(os.listdir(d)):
        if f.endswith('.csv'):
            out[f[:-4]] = read_csv(os.path.join(d, f))
    return out


def key_tuple(table, r):
    """a row's project id; an older copy without sf3sync_id: from its id / type / row column or its natural key"""
    v = r.get('sf3sync_id')
    if not v:
        old = merge.RENAMED.get(table) or ('type' if table == 'monster_types' else None)
        v = r.get(old, '') if old else '/'.join(r.get(c, '') for c in merge.NATURAL.get(table, ()))
    return merge.id_key(v)


def ids_key(r):
    """the per-disc ids of a row: stable across renumbering"""
    t = tuple((c.replace('_row', '_id'), r[c]) for c in ID_COLS if r.get(c))
    return t or None


class Index:
    def __init__(self, table, rows):
        self.by_key = {key_tuple(table, r): r for r in rows}
        self.by_ids = {}
        self.by_one = collections.defaultdict(list)      # (column, one disc id) -> rows
        for r in rows:
            k = ids_key(r)
            if k: self.by_ids.setdefault(k, r)
            for c in ID_COLS:
                for v in (r.get(c) or '').split(): self.by_one[c, v.upper()].append(r)

    def find(self, table, r):
        """the row with the same key; for tables the merge numbers itself (enemy types), the row with the same
        per-disc ids first (a type keeps its disc ids when its project id moves)"""
        k = ids_key(r)
        if table in merge.ANCHORED and k:
            if k in self.by_ids: return self.by_ids[k]
            # the row holding every disc id the old row held (a type that merged with another disc's since)
            pairs = [(c, v.upper()) for c, vs in k for v in vs.split()]
            cand = [x for x in self.by_one.get(pairs[0], []) if all(x in self.by_one.get(p, []) for p in pairs[1:])]
            return cand[0] if len(cand) == 1 else None        # none, or ambiguous: listed as unplaced
        return self.by_key.get(key_tuple(table, r))


def column_map(table, base_head, base_rows, fresh_head, fresh_rows, bidx):
    """{base column: fresh column} for columns of BASE: the same name, an explicit rename, or a new column of FRESH
    holding BASE's values on at least 90% of the matched rows (only one such column)"""
    cm = {c: c for c in base_head if c in fresh_head}
    cm.update({o: n for o, n in RENAMES.get(table, {}).items() if o in base_head and n in fresh_head})
    gone = [c for c in base_head if c not in cm]
    new = [c for c in fresh_head if c not in base_head]
    fidx = Index(table, fresh_rows)
    pairs = [(b, fidx.find(table, b)) for b in base_rows]
    pairs = [(b, f) for b, f in pairs if f]
    for g in gone:
        cands = []
        for n in new:
            filled = [(b.get(g, ''), f.get(n, '')) for b, f in pairs if b.get(g, '')]
            if filled and sum(x == y for x, y in filled) >= 0.9 * len(filled): cands.append(n)
        if len(cands) == 1: cm[g] = cands[0]
    return cm


def diff_table(table, edited, base, fresh, notes):
    """-> (override rows, header columns used)"""
    eh, er = edited
    fh, fr = fresh
    bh, br = base if base else (fh, fr)
    cm = column_map(table, eh, br if base else fr, fh, fr, None)
    unplaced = [c for c in eh if c not in cm]
    bidx, fidx = Index(table, br), Index(table, fr)
    key = merge.key_of(table)
    cols = merge.cols_of(table)
    writable = set(merge.override_header(table)) | {c for c in fh if '@' in c}
    out, used = [], []
    seen_base = set()
    for r in er:
        b = bidx.find(table, r)
        f = fidx.find(table, r)
        if b is not None: seen_base.add(id(b))
        if b is None and f is None:
            # a new row: every filled cell (the key as written; per-disc ids are the discs', not the user's)
            o = {k: r.get(k, '') for k in key}
            for c, v in r.items():
                if c in key or c in ID_COLS or not (v or '').strip(): continue
                n = cm.get(c)
                if n is None: notes.append(f'{table} new row {key_tuple(table, r)}: column {c} has no place'); continue
                if n not in writable: continue
                o[n] = v
            out.append(o); continue
        if f is None:
            if b is not None and any((r.get(c) or '') != (b.get(c) or '') for c in r):
                notes.append(f'{table} {key_tuple(table, r)}: edited, but the merge no longer has this row (an unused '
                             'slot or a renumbered entry without per-disc ids): edits not placed')
            continue
        o, changed = {k: f[k] for k in key}, False
        o.update({c: f[c] for c in merge.anchor_cols(table) if f.get(c)})
        for c, v in r.items():
            if c in key or c in ID_COLS: continue
            was = (b if b is not None else f).get(c, '')
            if cell(c, v) == cell(c, was): continue
            if '@' in c and not (v or '').strip(): continue      # a blank per-disc cell states nothing
            n = cm.get(c)
            if n is None:
                notes.append(f'{table} {key_tuple(table, f)}: edited column {c} has no place in the new schema ({v!r})'); continue
            if n not in writable:
                notes.append(f'{table} {key_tuple(table, f)}: {n} is derived (info): edit {v!r} not applied'); continue
            if cell(n, v) == cell(n, f.get(n, '')): continue        # the merge has it already
            o[n] = v; changed = True
        if changed: out.append(o)
    eidx = Index(table, er)
    for b in (br if base else fr):
        if id(b) not in seen_base and eidx.find(table, b) is None:
            notes.append(f'{table} {key_tuple(table, b)}: deleted in the copy (reported, not applied)')
    if unplaced: notes.append(f'{table}: columns of the copy with no place in the new schema: {unplaced}')
    for o in out:
        for c in o:
            if c not in used: used.append(c)
    return out, used


def write_overrides(odir, table, rows, notes, dry):
    if not rows: return 0
    p = os.path.join(odir, table + '.csv')
    head, old = read_csv(p) if os.path.exists(p) else (merge.override_header(table), [])
    key = merge.key_of(table)
    idx = {key_tuple(table, r): r for r in old}
    for r in rows:
        k = key_tuple(table, r)
        if k in idx:
            idx[k].update({c: v for c, v in r.items() if c not in key})
        else:
            new = dict(r); new.setdefault('note', 'from the edited copy'); old.append(new); idx[k] = new
        for c in r:
            if c not in head: head.insert(len(head) - 1 if head and head[-1] == 'note' else len(head), c)
    if not dry: write_csv(p, head, old)
    return len(rows)


def schema_report(base_dir, fresh_dir):
    """what changed between an older copy and the fresh merge: columns added, removed, and per column the cells
    whose value changed on rows matched by key (or per-disc ids)"""
    base, fresh = load_dir(base_dir), load_dir(fresh_dir)
    lines = []
    for t in sorted(set(base) | set(fresh)):
        nt = TABLE_RENAMES.get(t, t)
        if t not in fresh and nt not in fresh: lines.append(f'{t}: table removed'); continue
        if t not in base: lines.append(f'{t}: new table'); continue
        bh, br = base[t]
        fh, fr = fresh[nt]
        cm = column_map(nt, bh, br, fh, fr, None)
        added = [c for c in fh if c not in cm.values()]
        removed = [c for c in bh if c not in cm]
        renamed = [f'{o} -> {n}' for o, n in cm.items() if o != n]
        fidx = Index(nt, fr)
        changed, fmt = collections.Counter(), set()
        matched = 0
        for b in br:
            f = fidx.find(nt, b)
            if f is None: continue
            matched += 1
            for o, n in cm.items():
                bv, fv = (b.get(o, '') or '').strip(), (f.get(n, '') or '').strip()
                if '@' in n and bv == '' and fv in ('same', 'none'): fmt.add(n); continue    # the cell format only
                if cell(n, bv) != cell(n, fv): changed[n] += 1
        bits = []
        if len(br) != len(fr): bits.append(f'rows {len(br)} -> {len(fr)} ({len(br) - matched} of the copy\'s unmatched)')
        if added: bits.append('columns added: ' + ', '.join(added))
        if removed: bits.append('columns removed: ' + ', '.join(removed))
        if renamed: bits.append('renamed: ' + ', '.join(renamed))
        if changed: bits.append('values changed: ' + ', '.join(f'{c} ({n})' for c, n in changed.most_common()))
        if fmt: bits.append(f'{len(fmt)} per-disc columns now write same/none where the copy has blanks')
        lines.append(f'{t}: ' + ('; '.join(bits) if bits else 'unchanged'))
    return lines


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('edited', nargs='?')
    ap.add_argument('--base', help='the merged tables the copy was made from (default: the newest of Work/data/snapshots)')
    ap.add_argument('--no-base', action='store_true', help='compare with the fresh merge only (every difference is an edit)')
    ap.add_argument('--fresh', default=os.path.join(WORK_DATA, 'merged'))
    ap.add_argument('--overrides', default=OVERRIDES)
    ap.add_argument('--schema', metavar='BASE', help='only report what changed between BASE and FRESH')
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    if a.schema:
        print('\n'.join(schema_report(a.schema, a.fresh))); return 0
    if not a.edited: ap.error('EDITED folder needed')
    if not a.base and not a.no_base:
        snaps = os.path.join(WORK_DATA, 'snapshots')
        found = sorted(os.listdir(snaps)) if os.path.isdir(snaps) else []
        if not found: ap.error('no --base and no snapshot in Work/data/snapshots: give --base or --no-base')
        a.base = best_snapshot(a.edited, [os.path.join(snaps, f) for f in found])
    print('base:', a.base or '(none: the fresh merge)')
    edited, base, fresh = load_dir(a.edited), load_dir(a.base), load_dir(a.fresh)
    notes, total = [], 0
    for t, e in sorted(edited.items()):
        nt = TABLE_RENAMES.get(t, t)
        if nt not in fresh: notes.append(f'{t}: no such table in the merge'); continue
        if nt not in merge.MERGED_TABLES:           # a read-only view (name_slots, promotion_view)
            b = base.get(t)
            if b and sorted(map(lambda r: sorted(r.items()), e[1])) != sorted(map(lambda r: sorted(r.items()), b[1])):
                notes.append(f'{t}: a read-only view, edited: not applied (edit the table it shows: DATA_TABLES.md)')
            continue
        rows, used = diff_table(nt, e, base.get(t), fresh[nt], notes)
        n = write_overrides(a.overrides, nt, rows, notes, a.dry_run)
        total += n
        if n: print(f'{nt}: {n} override rows ({", ".join(c for c in used if c not in merge.key_of(nt))})')
    print(f'{total} override rows {"(dry run: nothing written)" if a.dry_run else "written to " + a.overrides}')
    for n in notes: print('  ' + n)
    return 0


if __name__ == '__main__':
    sys.exit(main())
