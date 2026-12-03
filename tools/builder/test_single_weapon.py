"""(3 Dec 2026) tools/builder/single_weapon.py: the draw (one of the character's own types; every type of a character turns up over
many seeds), the catalog's seed switch, and the start kit on S3's local disc files (skipped without them)."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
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

W = os.path.normpath(os.path.join(HERE, '..', '..', '..', '..', 'Work', 'S3'))
W = os.path.join(os.environ['SF3_WORK'], 'S3') if os.environ.get('SF3_WORK') else W      # SF3_WORK as emu/paths.py
if os.path.exists(os.path.join(W, 'X033.BIN')):
    x33, x02 = (open(os.path.join(W, f'{n}.BIN'), 'rb').read() for n in ('X033', 'X002'))
    items = x02[0x0602D54C - 0x0602A000:]
    rows = x33[0x54E6:0x54E6 + 32 * 60]
    ch = sw.start_kit(12345, rows, items, 0x1B0, x33, 0x1030)
    assert ch, 'no start weapon changes'
    for i, cid, old, new in ch:
        assert new and items[24 * (new & 0x1FF) + 2] == sw.draw_type(12345, cid, sw.class_types(x33, 0x1030, cid, rows[32 * i + 1]))
    print(f'S3 start kit with seed 12345: {len(ch)} of {len(rows) // 32} start weapons replaced, e.g. {ch[:3]}')
print('single_weapon: ok')
