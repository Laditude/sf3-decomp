"""Cartridge-only items on the no-cartridge target (6 Dec 2026, round 93): python -I tools/builder/test_cart_refusal.py (prints OK).
The plan REFUSES ('bad': can_build False, the cartridge-target fix offered) an item that breaks without the 4 MB RAM cartridge
(cart_only, or an engine switch that reads / runs from it) and an Extension step that needs it; the read cache (cart_only +
cart_safe_without: safe without one) keeps its warning. The page shows the plan's issue texts and reasons, so both agree."""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
cat.items['cart-code-test']['status'] = 'available'      # (12 Dec 2026) every item that needs the cartridge is in development now: this one switched on for the test
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}, 'output_dir': 'x'}
TECH_BAD, TECH_WARN, TECH_STEP = ('a cartridge-only mod + target none: refused', 'a 4MB-only mod + target none',
                                  'an Extension step that needs the 4 MB cartridge + target none')


def plan(enabled, target=None, settings=None):
    sel = {'template': 'definitive', 'enabled': list(enabled)}
    if target: sel['target'] = target
    if settings: sel['settings'] = settings
    return catalog.plan(cat, sel, env)


def issues(p, tech):
    return [i for i in p['issues'] if i.get('tech') == tech]


# a CART_CODE user: refused with no cartridge, with the fix; fine with it
p = plan(['cart-code-test'], 'none')
b = issues(p, TECH_BAD)
assert len(b) == 1 and b[0]['level'] == 'bad' and b[0]['fix'] == {'target': 'cart'}, p['issues']
assert not issues(p, TECH_WARN) and b[0]['text'] in p['reasons'] and not p['can_build'], 'the plan refuses, and says why'
p = plan(['cart-code-test'], 'cart')
assert not issues(p, TECH_BAD) and b[0]['text'] not in p['reasons']

# the read cache: still a warning, never a refusal
p = plan(['ramcart-cache'], 'none')
w = issues(p, TECH_WARN)
assert len(w) == 1 and w[0]['level'] == 'warn' and not issues(p, TECH_BAD) and w[0]['text'] not in p['reasons']

# an Extension step that needs the cartridge (the specials list's 124t): refused
p = plan(['extended-specials'], 'none', {'extended-specials': {'step': '124t'}})
s = issues(p, TECH_STEP)
assert len(s) == 1 and s[0]['level'] == 'bad' and s[0]['text'] in p['reasons'], p['issues']
p = plan(['extended-specials'], 'none', {'extended-specials': {'step': '75'}})
assert not issues(p, TECH_STEP)

# nothing cartridge-only on: nothing about the cartridge
p = plan([], 'none')
assert not (issues(p, TECH_BAD) or issues(p, TECH_WARN) or issues(p, TECH_STEP))
print('OK')
