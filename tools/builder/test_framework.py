"""Tests for the Framework group (Core > Framework: switches on when a chosen item requires it, as the Extensions do, and
can be ticked by hand) and the extended-characters steps. python -I tools/builder/test_framework.py (prints OK)
The user, 23 Nov 2026: "'Framework' types should follow Extensions behaviour and automatically enable if required by a mod,
but also be available for people who are using the editors as part of the asset library."; characters steps 80 / 100 / 120."""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
fw = {i for i, m in cat.items.items() if m.get('framework')}
assert fw == {'rename-characters', 'restored-friendships', 'stha-music', 'new-attack-targetting', 'battle-tint-list', 'config-page',
              'reserves-always-accessible', 'pd-battle-tints'}, fw      # (12 Dec 2026, the Config sheets: PD Battle Tints moved here)
for i in fw:
    m = cat.items[i]
    assert m['category'][:2] == ['System', 'Framework'] and not m['core'] and not m['optional_core'] and not m['extension'], i
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}, 'include_planned': True}     # Developer on: the test mods are still planned, and U1 leaves planned items out otherwise
rs = cat.items['revised-soundtrack']
# (28 Nov 2026) built without Shining the Holy Ark's music: every revised song is one of Scenario 3's own 0x01-0x47
assert not rs['requires'] and rs['default_off'] and not rs['optional_core'] and rs['status'] == 'available', 'off by default, needs nothing'

on = catalog.default_on(cat, cat.items['definitive'])
# needed by default-on items, so on (Framework follows the Extensions): the options page (the default QoL rows) and the
# tint list (the options page's Sky Tint and Tint Strength rows, options2a)
NEEDED = {'config-page'}      # (11 Dec 2026, the Menu retired) Sky Tint and Tint Strength come only with PD battle tints, so the tint list is not on by default
assert not (fw - NEEDED) & set(on) and 'revised-soundtrack' not in on and 'hq-bestiary' in on, 'Framework and the default-off items start off; the HQ Bestiary is on (round 28)'

p = catalog.plan(cat, {'template': 'definitive', 'enabled': []}, env)
assert not (fw - NEEDED) & set(p['on']), 'nothing else needs a Framework item: all off'
assert NEEDED <= set(p['on']) and 'battle-tint-list' not in p['on'], p['auto']
p = catalog.plan(cat, {'template': 'definitive', 'enabled': ['pd-battle-tints']}, dict(env, include_planned=True))
assert 'battle-tint-list' in p['on'] and 'Sky Tint' in p['auto']['battle-tint-list'], p['auto']
p = catalog.plan(cat, {'template': 'definitive', 'enabled': []}, env)
p = catalog.plan(cat, {'template': 'definitive', 'enabled': ['revised-soundtrack']}, env)
assert 'revised-soundtrack' in p['on'] and 'stha-music' not in p['on'] and 'REVISED_SOUNDTRACK' in p['switches'], 'Revised Soundtrack no longer brings StHA Music'
assert not [i for i in p['issues'] if i['level'] == 'bad' and i.get('item') == 'revised-soundtrack'], p['issues']
p = catalog.plan(cat, {'template': 'definitive', 'enabled': ['stha-music']}, env)
assert 'stha-music' in p['on'] and 'stha-music' not in p['auto'] and 'revised-soundtrack' not in p['on'], 'ticked by hand: on, nothing else follows'

# the characters steps
ec = cat.items['extended-characters']
assert [s['id'] for s in ec['steps']] == ['80', '100', '120', '126'] and [s['fits'] for s in ec['steps']] == [20, 40, 60, 66]
ex = cat.items['example-extra-character']
assert catalog.extension_step(ec, [])[0] is None and catalog.extension_step(ec, [ex])[0]['id'] == '80'
p = catalog.plan(cat, {'template': 'definitive', 'enabled': ['example-extra-character']}, env)
assert 'extended-characters' in p['on'] and p['extension_steps']['extended-characters']['effective'] == '80', p.get('extension_steps')

# (26 Nov 2026, round 41, R12) Reserves always accessible: on with any mod that adds characters (the Character extension's
# rule, with_extension), off otherwise, and can be ticked by hand
ra = cat.items['reserves-always-accessible']
assert ra['with_extension'] == 'extended-characters' and ra['switches'] == ['RESERVES_ALWAYS'], ra
assert 'reserves-always-accessible' in p['on'] and 'reserves-always-accessible' in p['auto'], p['auto']
assert 'adds characters' in p['auto']['reserves-always-accessible'], p['auto']['reserves-always-accessible']
assert 'RESERVES_ALWAYS' in p['switches'], 'the switch goes to the build'
p = catalog.plan(cat, {'template': 'definitive', 'enabled': []}, env)
assert 'reserves-always-accessible' not in p['on'] and 'RESERVES_ALWAYS' not in p['switches'], 'no character mod: off'
p = catalog.plan(cat, {'template': 'definitive', 'enabled': ['reserves-always-accessible']}, env)
assert 'reserves-always-accessible' in p['on'] and 'reserves-always-accessible' not in p['auto'], 'ticked by hand'
assert 'reserves-always-accessible' not in catalog.default_on(cat, cat.items['definitive']), 'off in the Definitive by default'
print('OK')
