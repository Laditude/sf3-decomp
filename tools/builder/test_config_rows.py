"""The Config page's row table (10 Dec 2026, OS3 "A)"; cfg1): every row maps to a real catalog item or is one of the PC's own rows, every
Features and Menu item has a row, the texts are in the wording file, the group counts are the agreed mockup's (screenshot 9), and the Menu
rows' D8 mapping (with_mods). python -I tools/builder/test_config_rows.py (prints OK)"""
import os, sys, collections

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog, wording

cat = catalog.load()
assert not cat.problems, cat.problems
it, cfg, W = cat.items, cat.config, wording.load()
rows = cfg['rows']
cats = [c['id'] for c in cfg['cats']]
assert cats == ['text', 'battle', 'camera', 'ui', 'sound', 'display', 'input', 'preset'], cats
assert len(rows) == 86 and len({r['key'] for r in rows}) == 86

# every row maps to a catalog item (a Features, Menu or Tweaks mod, the same switch as in the Mods tree) or is the PC's own / a Preset row
for r in rows:
    k = r['key']
    assert r['cat'] in cats, k
    if r['kind'] in ('menu', 'feature'):
        m = it.get(r['item'])
        assert m and m['kind'] == 'mod', (k, r['item'])
        assert not r.get('pc_only'), k
        assert m['category'][0] in ('Features', 'Tweaks') or r['item'] == 'translation', (k, m['category'])
    else:
        assert r['kind'] in ('pc', 'preset') and 'item' not in r, k
        assert bool(r.get('pc_only')) == (r['kind'] == 'pc'), k
    # its texts: a label (the item's name, or its own key), a help line, the choices of a list, its group and cat
    assert bool(r['kind'] in ('pc', 'preset') or r.get('own_label')) == (f'ui.config.row.{k}.label' in W), k
    assert f'ui.config.row.{k}.help' in W, k
    for i in range(r.get('n', 0)): assert f'ui.config.row.{k}.choice.{i}' in W, (k, i)
    assert f'ui.config.group.{r["group"]}' in W and f'ui.config.cat.{r["cat"]}' in W, k
    if r['t'] if 't' in r else False:
        assert r['t'] in ('toggle', 'list', 'slider', 'action', 'info')
# no orphan the other way: every Features item (and every Menu row) has a row; the rows' Options are the item's own settings
have = {r['item'] for r in rows if r.get('item')}
for i, m in it.items():
    if m['category'][:1] == ['Features']: assert i in have, f'{i} (Features) has no Config row'
    if i.startswith('menu-'): assert i in have, i
assert len(have) == len([r for r in rows if r.get('item')]), 'an item has two rows'

# the agreed mockup: the Saturn page has 67 rows (the PC's 19 are hidden), by group as screenshot 9 shows
sat = [r for r in rows if not r.get('pc_only')]
assert len(sat) == 67 and len(rows) - len(sat) == 19
by = collections.Counter(r['cat'] for r in sat)
assert [by[c] for c in cats] == [6, 16, 9, 18, 10, 1, 2, 5], by
sound = [r for r in sat if r['cat'] == 'sound']
assert collections.Counter(r['group'] for r in sound) == {'channels': 6, 'map_music': 4}
# Enhanced is dropped (OS2): no row or text names it
for k, v in W.items():
    if k.startswith('ui.config.'): assert 'nhanced' not in v, k

# the Saturn's "In game" check: a Menu row is on the options pages 1 and 2; of the others only the items on page 3 are (decomp/include/config_page.h
# CFG_HAS_CURSOR .. CFG_HAS_TOWN_*), whatever the 25 Nov table said (Enemy Movement Speed is build-time only)
PAGE3 = {'faster-auto-cursor', 'colour-blind-colours', 'tp-walcuray-be-quiet', 'pd-battle-tints', 'friendship-counter', 'sort-hq-by-level', 'unbroken-music'}
for r in sat:
    if r['kind'] == 'menu': assert r['game'][0] == 1, r['key']
    elif r['kind'] == 'feature': assert bool(r['game'][0]) == (r['item'] in PAGE3), (r['key'], r['game'])
    else: assert r['game'][0] == 0, r['key']
# D7: a Speed group holds Faster Automatic Cursor and the other in-game speed rows
speed = [r.get('item') for r in rows if r['group'] == 'speed']
assert speed == ['faster-auto-cursor', 'enemy-movement-speed'], speed
# U1: a planned item's row is In development; the rows of an item that is not planned are not
assert [r['key'] for r in sat if it.get(r.get('item'), {}).get('status') == 'planned'] == ['btl_skip', 'bestiary-trackers'], 'the planned rows'
# the voice language is the translation's own Option (shared with the first step's header)
v = next(r for r in rows if r['key'] == 'voice_lang')
assert v['item'] == 'translation' and [s['id'] for s in it['translation']['settings']] == ['voice_language']

# D8 (the owner, 10 Dec): which Menu row belongs to which mod. A row serves a mod only where the C proves it (see the cfg1 handover's table);
# the others are the original game's own options or the item's own switch, so they stay ordinary rows
BELONGS = {'menu-sky-tint': ['pd-battle-tints'], 'menu-tint-strength': ['pd-battle-tints'], 'menu-difficulty': ['tp-difficulty-options-and-sound-test']}
for i, m in it.items():
    if i.startswith('menu-'):
        assert m.get('with_mods', []) == BELONGS.get(i, []), (i, m.get('with_mods'))
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}, 'include_planned': True}
p = catalog.plan(cat, {'template': 'definitive', 'enabled': []}, env)
assert 'menu-difficulty' in p['on'] and 'menu-difficulty' in p['locked'] and 'Difficulty Always Available' in p['auto']['menu-difficulty'], p['auto']
off = catalog.default_on(cat, it['definitive'])
p = catalog.plan(cat, {'template': 'definitive', 'enabled': [], 'disabled': ['tp-difficulty-options-and-sound-test']}, env)
assert 'tp-difficulty-options-and-sound-test' not in p['on'] and 'menu-difficulty' not in p['locked'], 'alone it is an ordinary row'
print('OK')
