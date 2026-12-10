"""The items merged on 1-2 Dec 2026 stay wired (nightly `fast`): python -I tools/builder/test_upkeep_items.py (prints OK; no disc needed).

Each item's catalog file is there and `available` (or `planned` where the user's sheet still holds it), every engine switch the
catalog names is an OPT_ the C headers define (a rename of one in options.h would turn the item into a silent no-op), the
valued switch COMBAT_FADE_PCT takes exactly the offered percentages, and the switches each template plans are the ones the
2 Dec merges left (a switch dropped from the Definitive by accident shows here, not as a missing fix in a player's image)."""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
opts = open(os.path.join(ROOT, 'decomp', 'include', 'options.h'), encoding='utf-8').read()
cat = catalog.load()
assert not cat.problems, cat.problems

# item id -> (status, engine switches)
ITEMS = {
    'combat-fade-length': ('available', ['COMBAT_FADE_PCT']),
    'enemy-status': ('available', ['ENEMY_STATUS']),
    'pd-yasha-boss-rule-fix': ('available', ['FIX_PD_YASHA_RULE']),
    'tp-garosh-leveling-fix': ('available', ['FIX_GAROSH_GROWTH']),
    'tp-difficulty-options-and-sound-test': ('available', ['DIFFICULTY_ALWAYS']),
    'tp-reserves-available-in-shops': ('available', ['RESERVES_IN_SHOPS']),
    'pd-friendship-rates': ('available', ['PD_FRIENDSHIP_RATES']),
    'tp-pd-portraits': ('available', ['PD_PORTRAITS']),
    'tp-dantares-paladin-sprite-fix': ('available', ['FIX_SPRITES']),
    'jane-pd-data': ('available', ['JANE_PD_DATA']),
    'scene-reread-skip': ('available', ['SCENE_REREAD_SKIP']),
    'new-attack-targetting': ('planned', ['NEW_ATTACK_TARGETING']),
    'restored-friendships': ('planned', ['RESTORED_FRIENDSHIPS']),
    'combat-fast-load': ('available', ['COMBAT_FAST_LOAD']),
    'rename-characters': ('available', []),
    'first-person-view': ('available', ['FIRST_PERSON_VIEW']),   # FP4 (round 89): available; on by default in the Definitive templates since 10 Dec 2026 (N4)
}
for iid, (status, switches) in ITEMS.items():
    m = cat.items[iid]
    assert m['status'] == status, (iid, m['status'])
    named = set(m.get('switches') or []) | {v['switch'] for v in (m.get('setting_switches') or {}).values()}
    assert set(switches) <= named, (iid, switches, named)
    for sw in switches:
        assert re.search(r'^#define OPT_%s\b' % sw, opts, re.M), f'{sw}: no OPT_{sw} in options.h'

fade = cat.items['combat-fade-length']['setting_switches']['length']['values']
assert fade == {f'p{n}': n for n in (50, 60, 70, 80, 90, 100)}, fade

env = {'discs': {s: {'state': 'ok', 'slot': s} for s in ('S1', 'S2', 'S3', 'PD')}, 'patch': {}, 'recipes': {}, 'layouts': {}}
WATCH = {sw for _, (_, s) in ITEMS.items() for sw in s}
EXPECT = {                                    # what the templates plan (2 Dec 2026, main 0de5cf4d)
    'base': set(),
    'definitive': {'FIRST_PERSON_VIEW', 'COMBAT_FAST_LOAD', 'DIFFICULTY_ALWAYS', 'ENEMY_STATUS', 'FIX_GAROSH_GROWTH', 'FIX_PD_YASHA_RULE', 'FIX_SPRITES',
                   'JANE_PD_DATA', 'PD_FRIENDSHIP_RATES', 'RESERVES_IN_SHOPS', 'SCENE_REREAD_SKIP'},
    'definitive-s1': {'FIRST_PERSON_VIEW', 'COMBAT_FAST_LOAD', 'DIFFICULTY_ALWAYS', 'ENEMY_STATUS', 'FIX_GAROSH_GROWTH', 'RESERVES_IN_SHOPS', 'SCENE_REREAD_SKIP'},
    'definitive-s2': {'FIRST_PERSON_VIEW', 'COMBAT_FAST_LOAD', 'DIFFICULTY_ALWAYS', 'ENEMY_STATUS', 'SCENE_REREAD_SKIP'},
    'definitive-s3': {'FIRST_PERSON_VIEW', 'COMBAT_FAST_LOAD', 'DIFFICULTY_ALWAYS', 'ENEMY_STATUS', 'FIX_GAROSH_GROWTH', 'FIX_SPRITES', 'PD_FRIENDSHIP_RATES',
                      'SCENE_REREAD_SKIP'},
    'definitive-pd': {'FIRST_PERSON_VIEW', 'COMBAT_FAST_LOAD', 'DIFFICULTY_ALWAYS', 'ENEMY_STATUS', 'FIX_GAROSH_GROWTH', 'FIX_PD_YASHA_RULE', 'FIX_SPRITES',
                      'JANE_PD_DATA', 'PD_FRIENDSHIP_RATES', 'SCENE_REREAD_SKIP'},
}
for t, want in EXPECT.items():
    got = {s for s in catalog.plan(cat, {'template': t, 'enabled': []}, env)['switches'] if s in WATCH}
    got -= {'PD_PORTRAITS'}                   # planned by the art step with the discs, not a plain switch of the plan
    assert got == want, (t, 'extra', sorted(got - want), 'missing', sorted(want - got))

# a Tweak chosen by hand reaches the plan as its valued switch
p = catalog.plan(cat, {'template': 'definitive', 'enabled': ['combat-fade-length'], 'settings': {'combat-fade-length': {'length': 'p60'}}}, env)
assert 'COMBAT_FADE_PCT=60' in p['switches'], [s for s in p['switches'] if 'FADE' in s]
print('OK')
