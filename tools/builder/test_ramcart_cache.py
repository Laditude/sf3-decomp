"""The 4MB-only RAM cartridge cache in the build plan (30 Nov 2026): python -I tools/builder/test_ramcart_cache.py (prints OK).
The item turns RAMCART_CACHE on; the plan marks the build as needing the cartridge and warns (with the target fix) on the
no-cartridge target; with the cartridge target nothing warns about it."""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}
m = cat.items['ramcart-cache']
assert m['cart_only'] and m['status'] == 'available'


def plan(on, target=None):
    sel = {'template': 'definitive', 'enabled': ['ramcart-cache'] if on else []}
    if target: sel['target'] = target
    return catalog.plan(cat, sel, env)


off, on = plan(False), plan(True)
assert 'RAMCART_CACHE' not in off['switches'] and 'RAMCART_CACHE' in on['switches'], on['switches']
w = [i for i in on['issues'] if i.get('tech') == 'a 4MB-only mod + target none']
assert len(w) == 1 and w[0]['level'] == 'warn' and w[0]['fix'] == {'target': 'cart'}, on['issues']
assert not [i for i in off['issues'] if i.get('tech') == 'a 4MB-only mod + target none']
c = plan(True, 'cart')
assert not [i for i in c['issues'] if i.get('tech') == 'a 4MB-only mod + target none']
print('OK')
