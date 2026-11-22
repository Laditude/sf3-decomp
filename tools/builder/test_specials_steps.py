"""Tests for the extended-specials Extension's steps (catalog.extension_step on `adds_specials`, plan): python -I tools/builder/test_specials_steps.py
(prints OK). The user, 20 Nov 2026: "RAM only versions are fine, 75 is enough for the basic extension. 120, 300 and 512 (or closest too) would be
roughly the goal, but stray from those if it's more efficient.."; round 18: "cartridge-only steps say 'needs the 4 MB cartridge'", every step shows
its cost; 22 Nov, round 20: every Extension switches itself on, at the smallest step the chosen content needs. Dummy content: copies of a real
mod's manifest made to add specials past 255."""
import copy, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
es = cat.items['extended-specials']
assert es['extension'] and es['core'] and ['Core', 'Extensions'] == es['category'][:2]
assert [s['id'] for s in es['steps']] == ['basic', '120', '300', '512'] and [s['fits'] for s in es['steps']] == [75, 124, 319, 514]
assert [bool(s.get('cartridge')) for s in es['steps']] == [False, True, True, True], 'only the basic step needs no cartridge'
base = cat.items['enemy-movement-speed']


def dummy(name, **kw):
    m = copy.deepcopy(base)
    m.update(id=name, name=name, switches=[], setting_switches={}, settings=[], category=['Mods'], section='Mods', core=False, optional_core=False,
             extension=False, adds=[], adds_battles=0, adds_specials=0, needs_extensions=[], requires=[], conflicts=[], limits=[], auto=None, steps=[])
    m.update(kw)
    cat.items[name] = m
    return m


for n in (1, 70, 75, 76, 124, 125, 300, 319, 320, 514, 515, 600):
    dummy(f'd-{n}', adds_specials=n)
dummy('d-sp-a', adds_specials=50)
dummy('d-sp-b', adds_specials=50)
dummy('d-none')


def step(*ids):
    st, why = catalog.extension_step(es, [cat.items[i] for i in ids])
    return (st or {}).get('id'), why


assert step() == (None, []) and step('d-none') == (None, []), 'no new specials: no step (the Extension stays on only for its own needs)'
assert [step(f'd-{n}')[0] for n in (1, 70, 75, 76, 124, 125, 300, 319, 320, 514)] == \
    ['basic', 'basic', 'basic', '120', '120', '300', '300', '300', '512', '512'], 'the smallest step that holds the count'
assert step('d-sp-a', 'd-sp-b')[0] == '120' and 'special attacks past 255' in step('d-sp-a', 'd-sp-b')[1][0], 'counts add up across mods'
assert step('d-600')[0] == '512', 'more than the largest: the last step (the plan says it is over)'

env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}


def plan(*mods, pick=None, template='definitive'):
    sel = {'template': template, 'enabled': list(mods)}
    if pick: sel['settings'] = {'extended-specials': {'step': pick}}
    return catalog.plan(cat, sel, env)


def cart(p): return [o for o in p['switches'] if o.startswith('SPECIALS_CART')]


p = plan('d-none')
assert 'extended-specials' not in p['on'] and not cart(p) and 'EXTENDED_SPECIALS' not in p['switches'], 'nothing adds specials: off'
p = plan('d-70')
assert 'extended-specials' in p['on'] and 'EXTENDED_SPECIALS' in p['switches'] and not cart(p), p['switches']
assert p['extension_steps']['extended-specials']['effective'] == 'basic' and not p['extension_steps']['extended-specials']['cartridge']
assert 'step basic' in p['auto']['extended-specials'], p['auto']
assert not any('4 MB' in i['text'] for i in p['issues']), 'the basic step needs no cartridge'
lim = {x['id']: x for x in p['limits']}['specials']
assert lim['max'] == 75, lim
p = plan('d-124')
info = p['extension_steps']['extended-specials']
assert cart(p) == ['SPECIALS_CART=1'] and info['effective'] == '120' and info['cartridge'], (p['switches'], info)
assert any('4 MB' in i['text'] for i in p['issues']), [i['text'] for i in p['issues']]
assert {x['id']: x for x in p['limits']}['specials']['max'] == 124
assert cart(plan('d-300')) == ['SPECIALS_CART=2'] and cart(plan('d-514')) == ['SPECIALS_CART=3']
p = plan('d-70', pick='300')                       # the player picks a larger step than the content needs: built at the pick
assert cart(p) == ['SPECIALS_CART=2'] and p['extension_steps']['extended-specials']['needed'] == 'basic'
p = plan('d-300', pick='120')                      # a smaller pick than the content needs is not honoured
assert cart(p) == ['SPECIALS_CART=2']
p = plan('d-600')
assert any('more than its largest step' in i['text'] for i in p['issues'] if i['level'] == 'bad'), [i['text'] for i in p['issues']]
st = p['extension_steps']['extended-specials']['steps']
assert [s['id'] for s in st] == ['basic', '120', '300', '512'] and all(s['cost'] and s['label'] for s in st), 'each step shows its cost'
assert not ('needs the 4 MB cartridge' in st[0]['label']) and all('needs the 4 MB cartridge' in s['label'] for s in st[1:]), 'cartridge steps say so'
for s in st:                                       # each cost names the RAM, the cartridge, the save and the disc
    for w in ('Work RAM', 'cartridge', 'save', 'disc'): assert w in s['cost'], (s['id'], w)
print('OK')
