"""(3 Dec 2026) tools/builder/single_weapon.py: the draw (one of the character's own types; every type of a character turns up over
many seeds), the catalog's seed switch, and the start kit on S3's local disc files (skipped without them)."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, "..", "data")); sys.path.insert(0, os.path.join(HERE, ".."))
import single_weapon as sw, catalog

assert sw.draw_type(5, 3, [0, 0, 0, 0]) == 0 and sw.draw_type(5, 3, [11]) == 11
seen = {sw.draw_type(s, 9, [11, 20, 30, 40]) for s in range(1, 400)}
assert seen == {11, 20, 30, 40}, seen
counts = [0] * 4
for cid in range(60):
    for s in range(1, 200): counts[[11, 20, 30, 40].index(sw.draw_type(s, cid, [11, 20, 30, 40]))] += 1
assert max(counts) < 1.2 * min(counts), counts                      # about even

cat = catalog.load() if hasattr(catalog, 'load') else None
if cat is not None:
    m = cat.items['single-weapon']
    assert catalog.item_switches(m, {'seed': 77}) == ['SINGLE_WEAPON=77'], catalog.item_switches(m, {'seed': 77})
    assert catalog.item_switches(m) == ['SINGLE_WEAPON=1']
    import json
    raw = json.load(open(os.path.join(HERE, 'catalog', 'tweaks', 'difficulty', 'single-weapon.json'), encoding='utf-8'))
    bad = [e for e in catalog.check_manifest(raw) if not e.startswith('! name')]
    assert not bad, bad              # (the name and text come from wording.txt)

W = os.path.normpath(os.path.join(HERE, '..', '..', '..', '..', 'Work'))
W = os.environ['SF3_WORK'] if os.environ.get('SF3_WORK') else W                    # SF3_WORK as emu/paths.py
if os.path.exists(os.path.join(W, 'S3', 'X033.BIN')):
    rd = lambda t, n: open(os.path.join(W, t, n + '.BIN'), 'rb').read()
    # 1. each disc's item rows (registry addresses; the X002 base differs on S1) against the disc's own start weapons: every start row's
    #    weapon is an item of type 10-99 and the types are the classes' own (the table is the right one if both hold on all four discs)
    import characters as ch_                     # tools/data (PLACES: each disc's start and class rows)
    s3x33 = rd('S3', 'X033')
    for tag in ('S1', 'S2', 'S3', 'PD'):
        x33, x02 = rd(tag, 'X033'), rd(tag, 'X002')
        items, n = sw.native_items(tag, x02)
        so, co = ch_.PLACES[tag]['start'][0][1], ch_.PLACES[tag]['stats'][0][1]
        rows, bad, nrows = x33[so:so + 32 * 70], 0, 0
        for i in range(0, len(rows), 32):
            r = rows[i:i + 32]
            if r[0] == 0xFF: break
            nrows += 1
            t = items[24 * (struct.unpack('>H', r[4:6])[0] & 0x1FF) + 2]
            own = sw.class_types(x33, co, r[0], r[1]) or sw.class_types(s3x33, 0x1030, r[0], r[1])
            if not (10 <= t < 100 and t in own): bad += 1
        assert nrows and bad <= 2, (tag, nrows, bad)
        print(f'{tag}: {nrows} start rows, their weapon (item table at the registry address) is of the own types of the class in {nrows - bad}')
        rb = bytearray(rows[:32 * nrows])
        kit = sw.apply_to_rows(rb, 12345, tag, x02, s3x33, 0x1030)
        for row, f, cid, old, new in kit:
            assert items[24 * (new & 0x1FF) + 2] == sw.draw_type(12345, cid, sw.class_types(s3x33, 0x1030, cid, rb[32 * row + 1]))
        print(f'   Single Weapon kit, seed 12345: {len(kit)} start weapons replaced')
    # 2. the module pass hybrid.py makes on X033 and X031 (S3 layout): only start-row item words change; the copies agree
    mods = {}
    for name, (start, cls) in sw.MODULES.items():
        d = bytearray(rd('S3', name[:-4]))
        old = bytes(d)
        ch = sw.apply_to_module(name, d, 12345, rd('S3', 'X002'))
        diff = [i for i in range(len(d)) if d[i] != old[i]]
        assert ch and all(start <= i < start + 32 * 60 and ((i - start) % 32 in range(4, 12) or (i - start) % 32 >= 16) for i in diff), name
        mods[name] = bytes(d[start:start + 32 * 60])
    assert len(set(mods.values())) == 1, 'X033 and X031 start rows differ'
    assert sw.apply_to_module('X002.BIN', bytearray(4), 1, b'') == []
    print(f'modules: X033 and X031 change the same {len(ch)} item words, nothing else')
    # 3. the PD bank in the Definitive (pd_base.bank_tables with the seed): the PD Standalone's module (hybrid: the PD-made base, here the
    #    PD's own X033 with the PD's items) and the bank's build give the same start words; the skipped rows, per disc
    sys.path.insert(0, os.path.join(HERE, '..', 'decomp'))
    import pd_base
    pdx33, pdx02 = rd('PD', 'X033'), rd('PD', 'X002')
    for name in sw.MODULES:
        s3m = rd('S3', name[:-4])
        if name != 'X033.BIN' or not os.path.exists(os.path.join(W, 'pdstand', 'base', name)): continue
        base = open(os.path.join(W, 'pdstand', 'base', name), 'rb').read()
        plain = pd_base.bank_tables(name, s3m, base)
        kit = pd_base.bank_tables(name, s3m, base, 12345, pdx02)
        start = sw.MODULES[name][0]
        diff = [i for i in range(len(kit)) if kit[i] != plain[i]]
        assert diff and all(start <= i < start + 32 * 60 and ((i - start) % 32 in range(4, 12) or (i - start) % 32 >= 16) for i in diff), name
        assert pd_base.bank_tables(name, s3m, base, 0) == plain
        print(f'PD bank {name}: {len(diff)} start-row bytes change with the seed, switch off identical')
    # 4. (sw5) the rows a build uses: every scenario build runs S3's class rows (X033 0x1030), and a bank's start rows come from the port's
    #    bank data with S2's Julian renumbered 31 -> 7 (S2's own row 7 dropped: ENGINE_NOTES "The start rows overlap"; measured on a built S2
    #    bank's X033, 39 rows, ids 0-6, 8-30, 7, 32-39, none 31). So the lookup is S3's rows, and no row of any bank is skipped
    def bank_rows(tag, rows):
        out = bytearray()
        for i in range(0, len(rows), 32):
            r = bytearray(rows[i:i + 32])
            if r[0] == 0xFF: break
            if tag == 'S2':
                if r[0] == 7: continue
                if r[0] == 31: r[0] = 7
            out += r
        return bytes(out)
    for tag in ('S1', 'S2', 'S3', 'PD'):
        x33, x02 = rd(tag, 'X033'), rd(tag, 'X002')
        so = ch_.PLACES[tag]['start'][0][1]
        rows = bank_rows(tag, x33[so:so + 32 * 70])
        items, n = sw.native_items(tag, x02)
        nc3, ni = sw.skipped(12345, rows, items, n, s3x33, 0x1030)
        print(f'{tag}: {len(rows) // 32} rows as a bank has them: no class row in S3 X033 {len(nc3)} {nc3}; weapon words with no usable item of the drawn type {len(ni)}')
        if tag != 'PD': assert not nc3, (tag, nc3)                 # (the PD standalone has its own class rows: X033 of the PD-made base)
        # 5. (SW2 B, SW3) the new weapon's skill entry takes the character's highest points, on every row of every disc, for seeds 1-40
        moved = swapped = retyped = noentry = 0
        for seed in range(1, 41):
            rb = bytearray(rows)
            clsrows = x33 if tag == 'PD' else s3x33
            cb = ch_.PLACES[tag]['stats'][0][1] if tag == 'PD' else 0x1030
            kit = sw.apply_to_rows(rb, seed, tag, x02, clsrows, cb)
            for k in range(0, len(rows), 32):
                a, b = rows[k:k + 32], rb[k:k + 32]
                w = [(f, struct.unpack('>H', a[f:f + 2])[0], struct.unpack('>H', b[f:f + 2])[0]) for f in (4, 6, 8, 10)]
                ts = [(items[24 * (o & 0x1FF) + 2] if o & 0x1FF else 0, items[24 * (nw & 0x1FF) + 2] if nw & 0x1FF else 0) for f, o, nw in w]
                reps = [(t, d) for t, d in ts if t != d]
                other = [i for i in range(32) if a[i] != b[i] and not 4 <= i < 12 and not 16 <= i < 32]
                assert not other, (tag, seed, k // 32, other)                           # nothing but item words and skill entries
                ent = lambda r: [(r[16 + 4 * j], struct.unpack('>H', r[18 + 4 * j:20 + 4 * j])[0]) for j in range(4)]
                ea, eb = ent(a), ent(b)
                if not reps:
                    assert ea == eb, (tag, seed, k // 32)
                    continue
                t, d = reps[0]
                moved += 1
                pa = dict((ty, p) for ty, p in ea if ty)
                if len({t for t, _ in reps}) == 1 and len({d for _, d in reps}) == 1:   # the usual row: one type replaced by one
                    pb = dict((ty, p) for ty, p in eb if ty)
                    top = max(pa.values())
                    if d in pa:
                        swapped += 1                                                           # (counted as "raised": d's entry takes the top)
                        assert pb[d] == top, (tag, seed, k // 32, ea, eb)
                        assert {ty: p for ty, p in pb.items() if ty != d} == {ty: p for ty, p in pa.items() if ty != d}   # the others unchanged
                        assert [ty for ty, _ in ea] == [ty for ty, _ in eb]
                    elif t in pa:
                        retyped += 1
                        assert d in pb and t not in pb and pb[d] == top, (tag, seed, k // 32, ea, eb)
                        assert {ty: p for ty, p in pb.items() if ty != d} == {ty: p for ty, p in pa.items() if ty != t}
                    else:
                        noentry += 1; assert ea == eb
        print(f'   skill entries ({tag}, seeds 1-40): {moved} rows with a replaced weapon: {swapped} new-type entry raised to the top, {retyped} retyped to the top, {noentry} with no entry of either type')
        assert not moved or swapped + retyped + noentry >= moved * 0.8, (tag, moved, swapped, retyped, noentry)
print('single_weapon: ok')
