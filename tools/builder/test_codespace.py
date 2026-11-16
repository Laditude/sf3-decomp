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
core = cat.sections()[0][0]
qol = [i for i, m in cat.items.items() if m['kind'] == 'mod' and m['optional_core'] and m['switches']]
ease = [i for i, m in cat.items.items() if m['kind'] == 'mod' and m['section'] == core and not m['core']
        and not m['optional_core'] and m['switches']]
tweak = [i for i, m in cat.items.items() if m['kind'] == 'mod' and m['section'] != core and m['switches']]
assert qol and tweak, (qol, tweak)
on = qol[:2] + ease[:1] + tweak[:2]
fixed, optional = catalog.space_groups(cat, on, [], {})
named = [i for i, _ in optional]
assert named == tweak[:2], named
for i in qol[:2] + ease[:1]:
    assert set(catalog.item_switches(cat.items[i])) <= set(fixed), i
assert fixed == sorted({o for i in qol[:2] + ease[:1] for o in catalog.item_switches(cat.items[i])}), fixed
print('OK')
