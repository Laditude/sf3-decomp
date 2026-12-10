"""Tests for the extended-specials Extension's steps (catalog.extension_step on `adds_specials`, plan): python -I tools/builder/test_specials_steps.py
(prints OK). The user, 20 Nov 2026: "RAM only versions are fine, 75 is enough for the basic extension. 120, 300 and 512 (or closest too) would be
roughly the goal, but stray from those if it's more efficient.."; round 18: "cartridge-only steps say 'needs the 4 MB cartridge'", every step shows
its cost; 22 Nov, round 20: every Extension switches itself on, at the smallest step the chosen content needs. Dummy content: copies of a real
mod's manifest made to add specials past 255.
8 Dec 2026 (spx1, round 34, 24 Nov: "Basic step of 16 sounds good"; "Can do 63 and 75?"): the steps are 16 (1,088 B), 16t (1,600 B with the full weapon
table), 63t / 75 (3,584 B), 124t / 136, 319t / 331, 514t / 526 (\"t\" = the 256-row weapon table reserved); the smallest that holds the content by
exact bytes is built, a full-table step only when picked."""
import copy, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
es = cat.items['extended-specials']
assert es['extension'] and es['core'] and ['System', 'Extensions'] == es['category'][:2]
sb_tool = catalog.specials_block_tool()     # tools/data/specials_block.py
CAPS = [16, 16, 63, 75, 124, 136, 319, 331, 514, 526]
BYTES = [1088, 1600, 3584, 3584, 6144, 6144, 14336, 14336, 22528, 22528]
assert [s['id'] for s in es['steps']] == ['16', '16t', '63t', '75', '124t', '136', '319t', '331', '514t', '526'], [s['id'] for s in es['steps']]
assert [s['fits'] for s in es['steps']] == CAPS and [s['bytes'] for s in es['steps']] == BYTES, 'the owner\'s caps and sizes (round 34)'
assert [bool(s.get('table')) for s in es['steps']] == [False, True, True, False] * 1 + [True, False] * 3, 'every cap with and without the full weapon table'
assert [bool(s.get('cartridge')) for s in es['steps']] == [False] * 4 + [True] * 6, 'only the RAM steps need no cartridge'
assert [(t['id'], t['named'], t['bytes'], t['table'], bool(t['cart'])) for t in sb_tool.STEPS] == \
    [(s['id'], s['fits'], s['bytes'], bool(s.get('table')), bool(s.get('cartridge'))) for s in es['steps']], 'the catalog agrees with the block writer'
base = cat.items['faster-auto-cursor']
NAMED, WEAPONS, ANIMS = catalog.specials_content()      # the build's own: Flame Prison, Demon Call, one weapon row, one animation row


def dummy(name, **kw):
    m = copy.deepcopy(base)
    m.update(id=name, name=name, switches=[], setting_switches={}, settings=[], category=['Mods'], section='Mods', core=False, optional_core=False,
             extension=False, adds=[], adds_battles=0, adds_specials=0, needs_extensions=[], requires=[], conflicts=[], limits=[], auto=None, steps=[])
    m.update(kw)
    cat.items[name] = m
    return m


# the most a step holds beside the build's own content: W named with the weapon rows and animation rows, in the exact bytes
def most(t): return max(w for w in range(0, 700) if sb_tool.step_fits(t, w, WEAPONS, ANIMS))


LEAN = [t for t in sb_tool.STEPS if not t['table']]
for n in sorted({most(t) - NAMED for t in LEAN} | {most(t) - NAMED + 1 for t in LEAN} | {1, 2, 70}):
    if n >= 1: dummy(f'd-{n}', adds_specials=n)
dummy('d-sp-a', adds_specials=50)
dummy('d-sp-b', adds_specials=50)
dummy('d-none')


def step(*ids):
    st, why = catalog.extension_step(es, [cat.items[i] for i in ids])
    return (st or {}).get('id'), why


assert step() == (None, []) and step('d-none') == (None, []), 'no new specials: no step (the Extension stays on only for its own needs)'
want = []
for t in LEAN:                                       # the last count each lean step holds, and the first past it
    n = most(t) - NAMED
    if n >= 1: want += [(n, t['id'])]
for n, sid in want: assert step(f'd-{n}')[0] == sid, (n, sid, step(f'd-{n}')[0])
for t, nxt in zip(LEAN, LEAN[1:]):
    n = most(t) - NAMED + 1
    assert step(f'd-{n}')[0] == nxt['id'], (n, nxt['id'], step(f'd-{n}')[0])
assert most(LEAN[0]) == 15 and most(LEAN[1]) == 75 and most(LEAN[2]) == 136, 'a weapon row and an animation row take 8 B of a step\'s room (16 holds 15 beside them)'
assert step('d-sp-a', 'd-sp-b')[0] == '136' and 'special attacks past 255' in step('d-sp-a', 'd-sp-b')[1][0], 'counts add up across mods'

env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}


def plan(*mods, pick=None, template='definitive'):
    sel = {'template': template, 'enabled': list(mods)}
    if pick: sel['settings'] = {'extended-specials': {'step': pick}}
    return catalog.plan(cat, sel, env)


def sw(p):
    """the three switches a step sets"""
    out = {k: 0 for k in ('SPECIALS_CART', 'SPECIALS_RAM', 'SPECIALS_TABLE')}
    for o in p['switches']:
        k, _, v = o.partition('=')
        if k in out: out[k] = int(v or 1)
    return out


def eff(p): return p['extension_steps']['extended-specials']['effective']


p = plan('d-none')
assert 'extended-specials' not in p['on'] and sw(p) == {'SPECIALS_CART': 0, 'SPECIALS_RAM': 0, 'SPECIALS_TABLE': 0} and 'EXTENDED_SPECIALS' not in p['switches'], 'nothing adds specials: off'
p = plan('d-1')
assert 'extended-specials' in p['on'] and 'EXTENDED_SPECIALS' in p['switches'], p['switches']
assert eff(p) == '16' and sw(p) == {'SPECIALS_CART': 0, 'SPECIALS_RAM': 1, 'SPECIALS_TABLE': 0}, (eff(p), sw(p))
assert not p['extension_steps']['extended-specials']['cartridge'] and 'step 16' in p['auto']['extended-specials'], p['auto']
assert not any('4 MB' in i['text'] for i in p['issues']), 'the RAM steps need no cartridge'
assert {x['id']: x for x in p['limits']}['specials']['max'] == 16
p = plan('d-70')                                    # 72 named: 75 (the 3,584 B block, no switch)
assert eff(p) == '75' and sw(p) == {'SPECIALS_CART': 0, 'SPECIALS_RAM': 0, 'SPECIALS_TABLE': 0}, (eff(p), sw(p))
assert {x['id']: x for x in p['limits']}['specials']['max'] == 75
# each step's switches (the player picks it, the content fits it)
SWITCHES = {'16': (0, 1, 0), '16t': (0, 2, 1), '63t': (0, 0, 1), '75': (0, 0, 0), '124t': (1, 0, 1), '136': (1, 0, 0), '319t': (2, 0, 1),
            '331': (2, 0, 0), '514t': (3, 0, 1), '526': (3, 0, 0)}
for sid, (c, r, t) in SWITCHES.items():
    p = plan('d-1', pick=sid)
    assert eff(p) == sid and sw(p) == {'SPECIALS_CART': c, 'SPECIALS_RAM': r, 'SPECIALS_TABLE': t}, (sid, eff(p), sw(p))
    assert p['extension_steps']['extended-specials']['cartridge'] == (c > 0)
    assert any('4 MB' in i['text'] for i in p['issues']) == (c > 0), (sid, [i['text'] for i in p['issues']])
    tt = sb_tool.step_by_id(sid)               # the switches are the writer's step
    assert (tt['cart'], tt['ram'], int(tt['table'])) == (c, r, t), sid
n = most(sb_tool.step_by_id('136')) - NAMED
p = plan(f'd-{n}')
assert eff(p) == '136' and sw(p)['SPECIALS_CART'] == 1 and {x['id']: x for x in p['limits']}['specials']['max'] == 136
p = plan('d-70', pick='319t')                      # the player picks a larger step than the content needs: built at the pick
assert sw(p) == {'SPECIALS_CART': 2, 'SPECIALS_RAM': 0, 'SPECIALS_TABLE': 1} and p['extension_steps']['extended-specials']['needed'] == '75'
p = plan('d-70', pick='63t')                       # a pick that cannot hold 72 named is not honoured
assert eff(p) == '75', eff(p)
p = plan('d-1', pick='63t')                        # one that holds the content is, with its full weapon table
assert eff(p) == '63t' and sw(p) == {'SPECIALS_CART': 0, 'SPECIALS_RAM': 0, 'SPECIALS_TABLE': 1}
p = plan('d-1', pick='16t')
assert eff(p) == '16t' and p['extension_steps']['extended-specials']['needed'] == '16'
dummy('d-600', adds_specials=600)
p = plan('d-600')
assert any('more than its largest step' in i['text'] for i in p['issues'] if i['level'] == 'bad'), [i['text'] for i in p['issues']]
st = p['extension_steps']['extended-specials']['steps']
assert [s['id'] for s in st] == [s['id'] for s in es['steps']] and all(s['cost'] and s['label'] for s in st), 'each step shows its cost'
assert all(('needs the 4 MB cartridge' in s['label']) == bool(s['cartridge']) for s in st), 'cartridge steps say so'
assert [s['fits'] for s in st] == CAPS
for s in st:                                       # each cost names the RAM, the cartridge, the save and the disc, and its real byte count
    for w in ('Work RAM', 'cartridge', 'save', 'disc'): assert w in s['cost'], (s['id'], w)
    assert f'{BYTES[[x["id"] for x in st].index(s["id"])]:,} bytes' in s['cost'], s['id']
    assert str(s['fits']) in s['label'], s['id']
print('OK')
