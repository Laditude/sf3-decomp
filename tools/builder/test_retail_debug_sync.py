"""O178 plan B (30 Nov 2026): Retail debug mode conflicts with the Synchronology (X007 has no room for both): python
tools/builder/test_retail_debug_sync.py (prints OK). The plan shows a bad problem with the reason; the Standalones are clean."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
env = {'discs': {s: {'state': 'ok', 'slot': s} for s in ('S1', 'S2', 'S3', 'PD')}, 'patch': {}, 'recipes': {}, 'layouts': {}}
RDM = 'retail-debug-mode'


def clash(p):
    return [x for x in p['issues'] if x.get('tech', '').startswith('conflicts:') and RDM in (x.get('item'), x.get('other'))]


p = catalog.plan(cat, {'template': 'definitive', 'enabled': [RDM]}, env)
c = clash(p)
if 'chronological-cut' in p['on']:
    assert c and c[0]['level'] == 'bad' and 'no room' in c[0]['text'] and not p['can_build'], p['issues']
    print('Definitive:', c[0]['text'])
else:
    print('chronological-cut not on in the Definitive; on =', [i for i in p['on'] if 'chron' in i])
for t in ('definitive-s3', 'definitive-s1', 'definitive-s2', 'definitive-pd'):
    p = catalog.plan(cat, {'template': t, 'enabled': [RDM]}, env)
    assert not clash(p) and RDM in p['on'], (t, p['issues'])
print('OK')
