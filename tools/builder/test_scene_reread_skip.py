"""Faster scene changes in the build plan (2 Dec 2026): python -I tools/builder/test_scene_reread_skip.py (prints OK).
The item (SCENE_REREAD_SKIP) is Core > Quality of life: on in the Definitive templates and the single-scenario Definitives, off in Base."""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}
m = cat.items['scene-reread-skip']
assert m['status'] == 'available' and m['switches'] == ['SCENE_REREAD_SKIP'] and not m['cart_only'], m


def sw(template):
    return catalog.plan(cat, {'template': template, 'enabled': []}, env)['switches']


for t in ('definitive', 'definitive-s1', 'definitive-s2', 'definitive-s3'):
    assert 'SCENE_REREAD_SKIP' in sw(t), t
assert 'SCENE_REREAD_SKIP' not in sw('base')
print('OK')
