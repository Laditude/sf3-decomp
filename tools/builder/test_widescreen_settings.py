"""The widescreen item's settings in the build plan (catalog.item_switches through plan()): python -I
tools/builder/test_widescreen_settings.py (prints OK). The user, 26 Nov 2026: "Sit beside, not replace" (352 beside B and
C). "width" picks WIDESCREEN_352 (320 = 0, left out; 352-a = 1; 352-b = 2), "windows" WIDESCREEN_2D (original = 0,
narrowed = 1), WIDESCREEN_3D comes with the item. With 352 on the C itself decides 3D (only (b)) and 2D (never:
decomp/include/widescreen.h WIDE_3D_ON / WIDE_2D_ON), so "windows" takes effect at 320 only and a 352 build with
"narrowed" compiles as the same 352 build (fitcheck --with WIDESCREEN_352=2,WIDESCREEN_3D,WIDESCREEN_2D, 26 Nov)."""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}
TEMPLATE = 'definitive'


def ws(settings=None, on=True):
    sel = {'template': TEMPLATE, 'enabled': ['widescreen'] if on else []}
    if settings is not None: sel['settings'] = {'widescreen': settings}
    p = catalog.plan(cat, sel, env)
    return sorted(o for o in p['switches'] if o.startswith('WIDESCREEN_'))


m = cat.items['widescreen']
assert m['status'] == 'available' and 'width' in [s['id'] for s in m['settings']]
assert ws(on=False) == [], ws(on=False)
# the defaults: B (320, the original windows)
assert ws() == ['WIDESCREEN_3D'], ws()
assert ws({'width': '320', 'windows': 'original'}) == ['WIDESCREEN_3D']
# C: 320 with the windows narrowed
assert ws({'windows': 'narrowed'}) == ['WIDESCREEN_2D=1', 'WIDESCREEN_3D'], ws({'windows': 'narrowed'})
assert ws({'width': '320', 'windows': 'narrowed'}) == ['WIDESCREEN_2D=1', 'WIDESCREEN_3D']
# (a) and (b)
assert ws({'width': '352-a'}) == ['WIDESCREEN_352=1', 'WIDESCREEN_3D'], ws({'width': '352-a'})
assert ws({'width': '352-b'}) == ['WIDESCREEN_352=2', 'WIDESCREEN_3D'], ws({'width': '352-b'})
# 352 with "narrowed": the switch is passed, the C ignores it at 352 (the same objects as without it)
assert ws({'width': '352-a', 'windows': 'narrowed'}) == ['WIDESCREEN_2D=1', 'WIDESCREEN_352=1', 'WIDESCREEN_3D']
assert ws({'width': '352-b', 'windows': 'narrowed'}) == ['WIDESCREEN_2D=1', 'WIDESCREEN_352=2', 'WIDESCREEN_3D']
# an unknown value falls back to the default (320)
assert ws({'width': '384'}) == ['WIDESCREEN_3D'], ws({'width': '384'})
# the manifest check refuses a mapping that leaves a choice without a number
bad = dict(m, setting_switches=dict(m['setting_switches'], width={'switch': 'WIDESCREEN_352', 'values': {'320': 0, '352-a': 1}}))
assert any(e.startswith('setting_switches: width') for e in catalog.check_manifest(bad)), catalog.check_manifest(bad)
print('OK')
