"""Bookcase letters in the build plan (15 Dec 2026, bc7): python -I tools/builder/test_bookcase_pool_fix.py (prints OK).
The item (FIX_BOOKCASE_POOL) is Core > Bug fixes: on in the Definitive templates, the single-scenario Definitives with a bookcase (S1, S2,
S3) and the Base edition, off in the Reference (template base)."""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}
m = cat.items['bookcase-pool-fix']
assert m['status'] == 'available' and m['switches'] == ['FIX_BOOKCASE_POOL'] and not m['cart_only'], m


def sw(template):
    return catalog.plan(cat, {'template': template, 'enabled': []}, env)['switches']


for t in ('definitive', 'definitive-s1', 'definitive-s2', 'definitive-s3', 'base-edition', 'enhanced'):
    assert 'FIX_BOOKCASE_POOL' in sw(t), t
assert 'FIX_BOOKCASE_POOL' not in sw('base')
print('OK')
