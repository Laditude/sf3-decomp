"""Faster start-up in the build plan (2 Dec 2026): python -I tools/builder/test_bank_read_skip.py (prints OK).
The item (BANK_READ_SKIP) is Core > Bug fixes: on in the Definitive templates, the single-scenario Definitives and the Base edition,
off in the Reference (template base)."""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}
m = cat.items['bank-read-skip']
assert m['status'] == 'available' and m['switches'] == ['BANK_READ_SKIP'] and not m['cart_only'], m


def sw(template):
    return catalog.plan(cat, {'template': template, 'enabled': []}, env)['switches']


for t in ('definitive', 'definitive-s1', 'definitive-s2', 'definitive-s3'):
    assert 'BANK_READ_SKIP' in sw(t), t
assert 'BANK_READ_SKIP' not in sw('base')
assert 'BANK_READ_SKIP' in sw('base-edition') and 'LOAD_TURNAROUND' in sw('base-edition') and 'LOAD_TURNAROUND' in sw('definitive')
print('OK')
