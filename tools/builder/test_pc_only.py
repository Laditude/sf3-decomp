"""PC-only items (16 Dec 2026, the owner's BT1: "Make trackers PC exclusive for now, so where ever works."):
python -I tools/builder/test_pc_only.py (prints OK).
Bestiary Trackers ("pc_only") on a Definitive: a Saturn plan (env 'platform' 'saturn': server.make_plan, which plans for the page's Saturn
cards, build.py and fitcheck) lists it as unavailable with its reason (item.bestiary-trackers.pc_only_why) and never turns it on; the PC's
plans (no platform: pcapp's own catalog.plan; 'pc': make_plan inside a PC hook, server.pc_call) offer it, take it with the HQ Bestiary,
and hold no refusal of it (X032's save buffer is the Saturn's). The PC's game save has no Trackers' block (save_unified.h under PLATFORM_PC:
the counters go in the .sf3sav container's wide key, PC Native's option B), so its save is the size without them. Off by default on both."""
import os, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
os.environ['SF3SYNC_BUILDER_DATA'] = tempfile.mkdtemp(prefix='sf3b_pconly_')      # the settings of this test, not the player's
sys.path.insert(0, HERE)
import catalog, wording

cat = catalog.load()
assert not cat.problems, cat.problems
m = cat.items['bestiary-trackers']
assert m['pc_only'] and m['status'] == 'available' and m['default_off'] and m['cart_only'], m
assert [i for i, x in cat.items.items() if x.get('pc_only')] == ['bestiary-trackers']
why = wording.t('item.bestiary-trackers.pc_only_why')
assert why and 'PC' in why and 'Saturn' in why
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}, 'include_planned': True}
sel = {'template': 'definitive', 'enabled': ['hq-bestiary', 'bestiary-trackers'], 'target': 'emulator'}
ours = lambda p: [x for x in p['issues'] if x.get('item') == 'bestiary-trackers' or 'trackers' in (x.get('tech') or '')]

# the Saturn: unavailable, with the reason; not on, no switch, nothing about it among the issues
sat = catalog.plan(cat, sel, dict(env, platform='saturn'))
assert sat['unavailable'].get('bestiary-trackers') == why, sat['unavailable']
assert 'bestiary-trackers' not in sat['on'] and 'BESTIARY_TRACKERS' not in sat['switches'] and not ours(sat), ours(sat)

# the PC (pcapp's plan says no platform; make_plan in a PC hook says 'pc'): offered and on, its switches, no refusal of it, the save the
# size without the Trackers (no block in the PC's game save)
save = lambda p: next(x for x in p['limits'] if x['id'] == 'save')['value']
for pf in (None, 'pc'):
    p = catalog.plan(cat, sel, env if pf is None else dict(env, platform=pf))
    assert 'bestiary-trackers' not in p['unavailable'], (pf, p['unavailable'])
    assert 'bestiary-trackers' in p['on'] and {'BESTIARY_TRACKERS', 'CART_CODE'} <= set(p['switches']), (pf, p['on'])
    assert not ours(p), (pf, ours(p))
    assert not [r for r in p['reasons'] if 'Bestiary Trackers' in r], (pf, p['reasons'])
    without = catalog.plan(cat, dict(sel, enabled=['hq-bestiary']), env if pf is None else dict(env, platform=pf))
    assert save(p) == save(without) == save(sat) and save(p) + catalog.BESTIARY_BLOCK > catalog.X032_BUFFER, (pf, save(p), save(without), save(sat))

# off until ticked, on either platform; the template's own plan is the same on both
d_sat = catalog.plan(cat, {'template': 'definitive', 'enabled': []}, dict(env, platform='saturn'))
d_pc = catalog.plan(cat, {'template': 'definitive', 'enabled': []}, env)
assert 'bestiary-trackers' not in d_pc['on'] and 'bestiary-trackers' not in d_sat['on']
assert d_sat['switches'] == d_pc['switches'] and d_sat['on'] == d_pc['on']

# server.make_plan: the Saturn's, and the PC's while a PC hook runs (server.pc_call); the mark is the thread's and ends with the call
import server
sp = server.make_plan(sel)
assert sp['unavailable'].get('bestiary-trackers') == why and 'bestiary-trackers' not in sp['on']
pp = server.pc_call(server.make_plan, sel)
assert 'bestiary-trackers' not in pp['unavailable'] and 'bestiary-trackers' in pp['on'], pp['unavailable']
assert not getattr(server.PC_CALL, 'on', False)
assert server.make_plan(sel)['unavailable'].get('bestiary-trackers') == why
print('OK')
