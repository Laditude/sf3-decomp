"""Tests for the Extensions' steps (catalog.extension_step, extension_steps, plan): python -I tools/builder/test_extension_steps.py (prints OK).
The user, 20 and 22 Nov 2026: "all extensions should be in the Extensions section of Core where they automatically adjust based on the mods
installed"; "Yes, this behaviour should be characteristic of any module of the Extension type." Dummy content (no Gaiden exists yet): copies
of a real mod's manifest made to add battles, a Gaiden, or a need for rounds."""
import copy, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
bn, gb = cat.items['battle-numbering'], cat.items['gaiden-bank']
assert bn['extension'] and gb['extension'] and bn['core'] and gb['core'] and bn['section'] == 'System', 'both sit in System (Core)'
assert ['System', 'Extensions'] == bn['category'][:2], bn['category']
base = cat.items['faster-auto-cursor']                     # an ordinary optional mod to copy


def dummy(name, **kw):
    m = copy.deepcopy(base)
    m.update(id=name, name=name, switches=[], setting_switches={}, settings=[], category=['Mods'], section='Mods', core=False, optional_core=False,
             extension=False, adds=[], adds_battles=0, needs_extensions=[], requires=[], conflicts=[], limits=[], auto=None, steps=[])
    m.update(kw)
    cat.items[name] = m
    return m


dummy('d-three', adds_battles=3)                          # 3 new battles: the four spare numbers hold them
dummy('d-two', adds_battles=2)
dummy('d-gaiden', adds=['gaidens'])                      # a Gaiden: no real one exists yet
dummy('d-rounds', adds=['rounds'], adds_battles=1)       # a mod that reads the per-scenario rounds record
dummy('d-pick')


def step(*ids):
    st, why = catalog.extension_step(bn, [cat.items[i] for i in ids])
    return (st or {}).get('id'), why


assert step() == (None, []) and step('d-three') == (None, []), step('d-three')             # fits the shared numbering: off
assert step('d-three', 'd-two')[0] == '1' and 'new battles' in step('d-three', 'd-two')[1][0]  # 5 new battles: more than 4
assert step('d-gaiden')[0] == '1' and 'Gaiden' in step('d-gaiden')[1][0], step('d-gaiden')    # any Gaiden
assert step('d-rounds')[0] == '2' and step('d-gaiden', 'd-rounds')[0] == '2'                    # rounds per scenario: step 2 only

env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}


def plan(*mods, step_pick=None):
    sel = {'template': 'definitive', 'enabled': list(mods)}
    if step_pick: sel['settings'] = {'battle-numbering': {'step': step_pick}}
    return catalog.plan(cat, sel, env)


p = plan()
assert 'battle-numbering' not in p['on'] and 'gaiden-bank' not in p['on'], 'nothing chosen: both off'
assert not any(o.startswith('BANK_BATTLES') for o in p['switches'])
p = plan('d-three', 'd-two')
assert 'battle-numbering' in p['on'] and 'BANK_BATTLES=1' in p['switches'] and 'gaiden-bank' not in p['on'], p['switches']
assert p['extension_steps']['battle-numbering']['effective'] == '1' and 'step 1' in p['auto']['battle-numbering'], p['auto']
p = plan('d-gaiden')
assert 'gaiden-bank' in p['on'] and 'battle-numbering' in p['on'] and 'BANK_BATTLES=1' in p['switches'], 'a Gaiden brings its bank and step 1'
p = plan('d-rounds')
assert 'BANK_BATTLES=2' in p['switches'] and 'BANK_BATTLES=1' not in p['switches'], p['switches']
p = plan('d-three', step_pick='2')                       # the player picks a larger step than the content needs: built at the pick
assert 'BANK_BATTLES=2' in p['switches'] and p['extension_steps']['battle-numbering']['needed'] is None
assert p['settings']['battle-numbering']['step'] == '2'
p = plan('d-gaiden', step_pick='2')
assert 'BANK_BATTLES=2' in p['switches'] and p['extension_steps']['battle-numbering']['needed'] == '1'
p = plan('d-rounds', step_pick='1')                      # a smaller pick than the content needs is not honoured
assert 'BANK_BATTLES=2' in p['switches']
st = p['extension_steps']['battle-numbering']['steps']
assert [s['id'] for s in st] == ['1', '2'] and all(s['cost'] for s in st), 'each step shows its cost'
print('OK')
