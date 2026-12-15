"""The catalog moves of the owner's 10 Dec 2026 play notes (rows 1, 2, 4, 5, 6, 23, 24, 26, 27, 40). python -I tools/builder/test_notes_1210.py (prints OK)"""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
it = cat.items
assert [n for n, _ in cat.sections()][:2] == ['System', 'Features'], cat.sections()           # rows 4 + 5: Core is System; Features follows
assert not [i for i, m in it.items() if m['category'][:1] == ['Core']], 'no item is left under "Core"'
fold = cat.folders
assert not fold[('System',)].get('collapsed') is False and fold[('System',)].get('collapsed'), 'System starts collapsed'
assert not fold[('Features',)].get('collapsed'), 'Features starts open'
# rows 4: Quality of life keeps what it had (11 Dec 2026: the Menu section is retired, its rows are hidden Core under System > Config menu): unlocked and on by default (except the items marked default_off)
for i, m in it.items():
    if m['category'][:2] == ['Features', 'Quality of life']:
        assert not m['core'], i
        assert m['optional_core'] == (not m.get('default_off')), i
assert it['hq-bestiary']['optional_core'] and it['config-page']['category'][:2] == ['System', 'Framework']
# row 1: the title screen art, Campaign select and Leaders Speak are Unification; Leaders Speak stays optional and on by default
for i in ('title-screen-art', 'new-opening-menu', 'leaders-speak'):
    assert it[i]['category'] == ['System', 'Unification'], (i, it[i]['category'])
assert it['leaders-speak']['core'] and not it['leaders-speak']['optional_core']      # UN1 (10 Dec): locked
assert it['title-screen-art']['core'] and it['new-opening-menu']['core']
# row 2: the port fix is a bug fix; no Port fixes folder
assert it['map-animations-fix']['category'] == ['System', 'Bug fixes'] and ('System', 'Port fixes') not in fold
# row 23 + 24 + 26: Battle preparation and the Turn order strip lead Quality of life, both off by default; the strip's animation is part of it
qol = sorted((m for m in it.values() if m['category'][:2] == ['Features', 'Quality of life']), key=lambda m: m['_sort'])
assert [m['id'] for m in qol[:2]] == ['battle-preparation', 'turn-order-strip'], [m['id'] for m in qol[:3]]
assert all(it[i].get('default_off') for i in ('turn-order-strip', 'combat-fade-length')) and not it['battle-preparation'].get('default_off')      # (12 Dec 2026, the Config sheets: Battle Prep Screen On in the Definitive and Enhanced)
assert it['combat-fade-length']['category'][:2] == ['Features', 'Quality of life'] and 'turn-strip-animations' not in it
# row 27: the blacksmith items that are gone, and the Silver Beak in Unification
for i in ('blacksmith-selection', 'hq-blacksmith'): assert i not in it, i
assert it['tp-silver-beak-in-sc1']['category'] == ['System', 'Unification'] and ('Packages', 'Expanded Blacksmith') not in fold
# row 40: Smart Target is on by default
assert it['menu-smart-target']['core'] and it['menu-smart-target']['hidden'] and not it['menu-smart-target'].get('default_off')      # (11 Dec: comes with the Config page)
on = catalog.default_on(cat, it['definitive'])
assert 'menu-smart-target' in on and 'leaders-speak' in on and 'turn-order-strip' not in on and 'battle-preparation' in on, on
assert {'battle-preparation', 'free-zoom'} <= set(it['base-edition']['starts_off']), 'off in the Base edition'

# row 6: Rename characters is the Characters tab; the hidden item switches itself on once a name is set
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}
rn = it['rename-characters']
assert rn['hidden'] and rn['framework']
p = catalog.plan(cat, {'template': 'definitive', 'enabled': []}, env)
assert 'rename-characters' not in p['on']
p = catalog.plan(cat, {'template': 'definitive', 'enabled': [], 'settings': {'rename-characters': {'names': {'0': 'Synbi'}}}}, env)
assert 'rename-characters' in p['on'], 'a name set in the Characters tab turns the carrier on'
p = catalog.plan(cat, {'template': 'definitive', 'enabled': [], 'settings': {'rename-characters': {'names': {}}}}, env)
assert 'rename-characters' not in p['on']
# row 6: Framework items the defaults need are in the plan with their reason (the page shows them as on, as the Extensions are)
p = catalog.plan(cat, {'template': 'definitive', 'enabled': []}, env)
assert 'config-page' in p['on'] and 'config-page' in p['auto'] and 'battle-tint-list' not in p['on'], p['auto']      # (11 Dec: the tint list comes only with PD battle tints)

# the owner's D answers (10 Dec 2026, cat2)
assert it['enemy-movement-speed']['category'] == ['Tweaks', 'Speed'] and not it['enemy-movement-speed']['optional_core']      # D6
# D9 "A)" (Work/runs/agents/2026-12-10_cat2_brief.md line 31) folded only the five planned HQ kiosk items (accessory, church, item shop,
# record, weapon shop) into hq-facilities-and-rooms; hq-sell (Sell from HQ storage) is a separate item the owner asked for (the Skills
# sheet of 6 Dec 2026, rounds 94-95 HQS1, round 107 HQI1), so it is not one of them (15 Dec 2026, hqs8, the lead)
assert [i for i in it if i.startswith('hq-') and i not in ('hq-bestiary', 'hq-facilities-and-rooms', 'hq-sell')] == [] and it['hq-facilities-and-rooms']['status'] == 'planned'   # D9
assert it['janes-integration']['category'] == ['System', 'Unification'] and it['janes-integration']['applies_to'] == ['PD'] and it['janes-integration']['status'] == 'planned'   # D12
assert it['chronological-cut']['_sort'] < it['campaign-s1']['_sort'], 'Synchronology is the top entry of Campaigns'
# D8: a Menu row that belongs to a mod is on and fixed with it (a reason names the mod); alone it is off (11 Dec: it comes only with that mod)
assert it['menu-sky-tint']['with_mods'] == ['pd-battle-tints'] == it['menu-tint-strength']['with_mods']
p = catalog.plan(cat, {'template': 'definitive', 'enabled': ['pd-battle-tints']}, dict(env, include_planned=True))
for i in ('menu-sky-tint', 'menu-tint-strength'):
    assert i in p['on'] and i in p['locked'] and 'PD Battle Tints' in p['auto'][i], (i, p['auto'])
p = catalog.plan(cat, {'template': 'definitive', 'enabled': []}, dict(env, include_planned=True))
assert 'menu-sky-tint' not in p['auto'] and 'menu-sky-tint' not in p['locked'] and 'menu-sky-tint' not in p['on']
# UN1: every Unification item is locked (12 Dec 2026, CS7: but Scenario Colours, a switch on the Config page, on at first); N4: First-person view on by default, the off-by-default rest at the bottom of Quality of life
assert [i for i, m in it.items() if m['category'] == ['System', 'Unification'] and not (m['core'] and not m['optional_core'])] == ['scenario-window-colours']
assert not it['first-person-view'].get('default_off') and it['first-person-view']['optional_core']
qol = sorted((m for m in it.values() if m['category'][:2] == ['Features', 'Quality of life']), key=lambda m: m['_sort'])
assert [m['id'] for m in qol[-8:]] == ['friendship-counter', 'revised-soundtrack', 'sort-hq-by-level', 'combat-fade-length', 'death-fade', 'barrel-specials', 'damage-estimate', 'b-enters-doors'], [m['id'] for m in qol[-9:]]      # (12 Dec 2026: R3's and R4's four after them)
print('OK')
