"""Item table built at start-up (build 5): the X001 block ships no game data; sf3x_boot copies the
300 original rows from X002 and the icon offsets from X011 on the disc, then applies the recipe.

Rewritten 20 Oct 2026 (build 81): build 4's finished table (fixtures/X001_build4.BIN) no longer matches
any build, since the rows moved to the cartridge and the recipe grew (items_ext.json, the scenario
banks' ported items, the PD's Thunder Wand in S3's empty slot 299). The rows after boot are checked
against a model of the recipe: X002's rows, then each item's clone, whole row and field sets."""
import json, struct, sys
from sf3xenv import *
sys.path.insert(0, paths.SF3X)
import build_sf3x as B
fails = 0
def check(cond, msg):
    global fails
    print(('ok:   ' if cond else 'FAIL: ') + msg)
    if not cond: fails += 1

cfg = json.load(open(os.path.join(paths.SF3X, 'items_ext.json'), encoding='utf-8'))
N = int(cfg.get('count', B.MAX_ITEMS))
new = file_bytes('X001.BIN')
lo = B.ICONS_ADDR - 0x060F6000
check(not any(new[lo:lo + N * 4]), 'X001 block ships no icon offsets (all zero)')

# the model: X002's 300 rows, row 0 for the new ids, then the recipe (items_ext.json and every bank's
# ported items, as build_sf3x.py reads them through --port)
x002 = paths.disc_file('X002.BIN'); o = B.OLD_ITEMS - 0x0602A000
rows = [bytearray(x002[o + 24 * i:o + 24 * (i + 1)]) for i in range(300)] + [bytearray(x002[o:o + 24]) for _ in range(N - 300)]
port = []
for bank in ('S2bank', 'PDbank', 'S1bank'):
    p = os.path.join(paths.WORK, 'port', bank, 'scenes.json')
    if os.path.exists(p): port += json.load(open(p, encoding='utf-8')).get('items', [])
recipe = cfg.get('items', []) + port
for it in recipe:
    i = int(str(it['id']), 0)
    if 'clone' in it: rows[i] = bytearray(rows[int(str(it['clone']), 0)])
    if 'row' in it: rows[i] = bytearray(bytes.fromhex(it['row']))
    for k, v in it.get('set', {}).items():
        f, sz = B.FIELDS[k]; rows[i][f:f + sz] = v.to_bytes(sz, 'big', signed=v < 0)

LOADS.clear()
c = sf3x_state(0)
check(any(l[0] == '0x1cd' and l[1] == 'X011.BIN' for l in LOADS), 'boot read X011 from the disc for the icon table')
got = [c.read_bytes(B.ITEM_ROWS_CART + 24 * i, 24) for i in range(N)]
bad = [i for i in range(N) if got[i] != bytes(rows[i])]
check(not bad, f'rows 0..{N - 1} on the cartridge as X002 plus the recipe ({len(recipe)} items; differing: {bad[:8]})')
check(got[299] != bytes(24) and any(it.get('id') == 299 for it in port), "item 299: the PD's Thunder Wand in S3's empty slot (build 81)")
x011 = paths.disc_file('X011.BIN'); t0, t1, _ = B.ICON_TABLES['X011.BIN']
icons = [c.rl(B.ICONS_ADDR + 4 * i) for i in range(N)]
game = [struct.unpack_from('>I', x011, t1 - t0 + 4 * i)[0] for i in range(300)]
changed = {int(str(it['id']), 0) for it in recipe}
same = [i for i in range(300) if i not in changed]
check(all(icons[i] == game[i] for i in same), f'icon offsets of the {len(same)} unchanged game items as X011 has them')
print('items fails:', fails)
