"""Tests for the code space advice (codespace.advise, catalog.space_groups): python -I tools/builder/test_codespace.py
(prints OK). The user, 16 Nov 2026: "QoL takes priority": when a part has no room, Core's quality-of-life items keep their
place like the bug fixes and the Extensions; only the optional sections' items are named for turning off."""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import codespace, catalog

codespace._packer['mod'] = None            # the sum against the room (no placement): the figures below are exact


def unit(name, base, room, changes):
    """a measured unit with one function (BASE bytes of C in a ROOM-byte slot) and switches that each add CHANGES[k]"""
    return {name: {'kind': 'module', 'funcs': [[0x1000, room, base]], 'room': room, 'free': room - base, 'largest': room - base,
                   'switches': {k: {'funcs': [[0x1000, room, base + c]], 'free': room - base - c, 'ok': True}
                                for k, c in changes.items()}}}


def advise(name, d, fixed, optional):
    return codespace.advise(name, fixed, optional, d={'units': d})


# QoL alone would make room, the optional items only together: the optional ones are named, QoL never (before 16 Nov it was)
d = unit('T1', 85, 100, {'CORE': 0, 'QOL': 12, 'A': 5, 'B': 5})
assert advise('T1', d, ['CORE', 'QOL'], [('a', ['A']), ('b', ['B'])]) == ('all', ['a', 'b'])
# one optional item is enough: it is named, the largest first
d = unit('T2', 87, 100, {'QOL': 6, 'BIG': 8, 'SMALL': 1})
assert advise('T2', d, ['QOL'], [('small', ['SMALL']), ('big', ['BIG'])]) == ('one', ['big'])
d = unit('T3', 80, 100, {'QOL': 6, 'BIG': 8, 'SMALL': 7})
assert advise('T3', d, ['QOL'], [('small', ['SMALL']), ('big', ['BIG'])]) == ('one', ['big', 'small'])
# Core with its QoL doesn't fit by itself: the project's problem, nothing named (QoL is not offered)
d = unit('T4', 85, 100, {'CORE': 0, 'QOL': 20, 'A': 1})
assert advise('T4', d, ['CORE', 'QOL'], [('a', ['A'])]) == ('core', [])
# it fits: nothing to do; an optional item that doesn't touch the unit is never named
d = unit('T5', 85, 100, {'QOL': 5, 'A': 5})
assert advise('T5', d, ['QOL'], [('a', ['A']), ('other', ['ELSEWHERE'])]) == ('fits', [])
d = unit('T6', 85, 100, {'QOL': 10, 'A': 10})
assert advise('T6', d, ['QOL'], [('a', ['A']), ('other', ['ELSEWHERE'])]) == ('one', ['a'])

# the catalog's groups: Core's quality of life (on by default, and Ease of use, off by default) is fixed with Core; a
# Tweak is optional
cat = catalog.load()
core = {n for n, _ in cat.sections()[:2]}       # (10 Dec 2026) System and Features: the sections that keep their place
qol = [i for i, m in cat.items.items() if m['kind'] == 'mod' and m['optional_core'] and m['switches']]
ease = [i for i, m in cat.items.items() if m['kind'] == 'mod' and m['section'] in core and not m['core']
        and not m['optional_core'] and m['switches']]
tweak = [i for i, m in cat.items.items() if m['kind'] == 'mod' and m['section'] not in core and m['switches'] and i != 'retail-debug-mode']      # (it has DEBUG_PAD1 and STRIP_DEBUG's off switch: tested below)
assert qol and tweak, (qol, tweak)
on = qol[:2] + ease[:1] + tweak[:2]
fixed, optional = catalog.space_groups(cat, on, [], {})
named = [i for i, _ in optional]
assert named == tweak[:2], named
for i in qol[:2] + ease[:1]:
    assert set(catalog.item_switches(cat.items[i])) <= set(fixed), i
# (23 Nov 2026) and the off switches of the items not on (the retail debug mode's STRIP_DEBUG)
offs = {o for i, m in cat.items.items() if m['kind'] == 'mod' and i not in on for o in m['off_switches']}
assert 'STRIP_DEBUG' in offs, offs
assert fixed == sorted({o for i in qol[:2] + ease[:1] for o in catalog.item_switches(cat.items[i])} | offs), fixed
assert 'STRIP_DEBUG' not in catalog.space_groups(cat, on + ['retail-debug-mode'], [], {})[0]
# the build's switches: the off switch while its item is off, in a template that takes mods; never in Base
assert 'STRIP_DEBUG' in catalog.template_switches(cat, 'definitive-s1') and not catalog.template_switches(cat, 'base')
t1 = cat.items['definitive-s1']
assert 'STRIP_DEBUG' not in catalog.build_switches(cat, t1, catalog.default_on(cat, t1) + ['retail-debug-mode'])

# (17 Nov 2026) scene files: a unit DISC/NAME. S3's is judged as any unit; S1's and S2's have SCENARIO_BANKS as their base
# (the scenario builds always have it on): the spare is what it leaves, and it alone touches nothing
def scene(name, base, room, changes):
    return {name: dict(unit(name, base, room, changes)[name], kind='scene')}
d = {**scene('S3/X1T', 80, 100, {'HQ_BESTIARY': 6}), **scene('S2/X1T', 80, 100, {'SCENARIO_BANKS': 4, 'HQ_BESTIARY': 6})}
est = codespace.estimate([], {'units': d})
assert not est['S3/X1T']['touched'] and not est['S2/X1T']['touched'] and est['S2/X1T']['spare'] == 16, est
est = codespace.estimate(['HQ_BESTIARY'], {'units': d})
assert est['S3/X1T']['taken'] == 6 and est['S3/X1T']['spare'] == 20 and est['S3/X1T']['switches'] == ['HQ_BESTIARY'], est['S3/X1T']
assert est['S2/X1T']['taken'] == 6 and est['S2/X1T']['spare'] == 16 and est['S2/X1T']['switches'] == ['HQ_BESTIARY'], est['S2/X1T']
d = scene('S2/X1U', 90, 100, {'SCENARIO_BANKS': 4, 'FIX': 8})               # 4 + 8 > the 10 free: no room
assert codespace.estimate(['FIX'], {'units': d})['S2/X1U']['fits'] is False
assert codespace.fits('S2/X1U', ['FIX'], {'units': d}) is False and codespace.fits('S2/X1U', [], {'units': d}) is True

# (17 Nov 2026) Core's unlocked items whose requirement isn't chosen are off by themselves (unmet_optional), with no
# problem: Bestiary Trackers without the HQ Bestiary in every template's default plan
for tid in [i for i, m in cat.items.items() if m['kind'] == 'template']:
    on = catalog.default_on(cat, cat.items[tid])
    for i in on:
        assert all(r in on for r in cat.items[i]['requires'] if r in cat.items), (tid, i)
if 'bestiary-trackers' in cat.items and 'hq-bestiary' in cat.items:
    assert catalog.unmet_optional(cat, ['bestiary-trackers'], ['bestiary-trackers']) == {'bestiary-trackers': ['hq-bestiary']}
    assert catalog.unmet_optional(cat, ['bestiary-trackers', 'hq-bestiary'], ['bestiary-trackers']) == {}
print('OK')
