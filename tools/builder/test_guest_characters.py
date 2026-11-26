"""Tests for the guests a mod adds as characters (catalog.guest_switches, guest_clashes, check_manifest's
"guest_characters", plan): python -I tools/builder/test_guest_characters.py (prints OK). The user, 26 Nov 2026 (round 37):
"A), unless the character (Domaric/Melinda/Rogan) has been added by a mod, in which case they're treated as a full party
member for their temporary stint." No mod adds those characters yet (mods are parked), so the manifests here are
SYNTHETIC: a plain mod's manifest saying in guest_characters which guest it adds as which engine id."""
import copy, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
base = cat.items['enemy-movement-speed']


def dummy(name, **kw):
    m = copy.deepcopy(base)
    m.update(id=name, name=name, switches=[], setting_switches={}, settings=[], category=['Mods'], section='Mods', core=False,
             optional_core=False, extension=False, adds=[], adds_battles=0, needs_extensions=[], requires=[], conflicts=[],
             limits=[], auto=None, steps=[], keeps_fields=[])
    m.update(kw)
    cat.items[name] = m
    return m


# SYNTHETIC manifests: Melinda as character 11, Domaric as 98, a second Melinda as 99, and a plain mod
dummy('d-melinda', guest_characters={'melinda': 11})
dummy('d-domaric', guest_characters={'domaric': 98})
dummy('d-melinda2', guest_characters={'melinda': 99})
dummy('d-plain')

env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}


def plan(*mods, template='definitive'):
    return catalog.plan(cat, {'template': template, 'enabled': list(mods)}, env)


def guest(p):
    return sorted(o for o in p['switches'] if o.startswith(('GUEST_CHAR_', 'CONTROL_')))


# the control items alone: control only
p = plan('control-melinda', 'control-domaric', 'control-rogan', 'control-domarics-guards')
assert guest(p) == ['CONTROL_DOMARIC', 'CONTROL_GUARDS', 'CONTROL_MELINDA', 'CONTROL_ROGAN'], guest(p)
# a mod adding Melinda, with her control item: she is a full member (her id + 1)
p = plan('control-melinda', 'd-melinda')
assert guest(p) == ['CONTROL_MELINDA', 'GUEST_CHAR_MELINDA=12'], guest(p)
# ... without it: nothing (the guest stays as the original has her)
p = plan('d-melinda')
assert guest(p) == [], guest(p)
# one guest's mod doesn't touch another guest's item
p = plan('control-melinda', 'd-domaric')
assert guest(p) == ['CONTROL_MELINDA'], guest(p)
p = plan('control-domaric', 'd-domaric', 'd-plain')
assert guest(p) == ['CONTROL_DOMARIC', 'GUEST_CHAR_DOMARIC=99'], guest(p)
# two mods adding Melinda: the first one's id, and a 'bad' issue on the item
p = plan('control-melinda', 'd-melinda', 'd-melinda2')
assert 'GUEST_CHAR_MELINDA=12' in guest(p), guest(p)
bad = [x for x in p['issues'] if x.get('item') == 'control-melinda' and x['level'] == 'bad']
assert bad and 'd-melinda' in bad[0]['text'] and 'd-melinda2' in bad[0]['text'], p['issues']

# the manifest check
def errs(gc):
    m = {'format': 2, 'id': 'x', 'kind': 'mod', 'name': 'x', 'guest_characters': gc}
    return [e for e in catalog.check_manifest(m) if e.startswith('guest_characters')]


assert not errs({'melinda': 11}) and not errs({'domaric': 0, 'rogan': 126})
for bad_gc in ({}, {'guards': 3}, {'melinda': 60}, {'melinda': 127}, {'melinda': -1}, {'melinda': '11'}, {'melinda': True}, ['melinda']):
    assert errs(bad_gc), bad_gc
print('OK')
