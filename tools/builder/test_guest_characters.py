"""Tests for the control Tweaks and the characters a mod adds for their guests (catalog.guest_blocks, check_manifest's
"guest_characters", plan): python -I tools/builder/test_guest_characters.py (prints OK). The user, 3 Dec 2026 (round 84, DK1):
"There should be an individual tweak for all of the mentioned characters. If the player also installs the relevant character
mod, that mod would need to prevent its related Tweak switch from turning on." (Round 37 stays: a mod's character is a full
member for the stint, the build sets GUEST_CHAR_<GUEST> = id + 1 whenever the mod is on; round 84 adds the conflict.) No mod adds those characters yet (mods are parked), so the
manifests here are SYNTHETIC: a plain mod's manifest saying in guest_characters which guest it adds as which engine id."""
import copy, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
base = cat.items['faster-auto-cursor']


def dummy(name, **kw):
    m = copy.deepcopy(base)
    m.update(id=name, name=name, switches=[], setting_switches={}, settings=[], category=['Mods'], section='Mods', core=False,
             optional_core=False, extension=False, adds=[], adds_battles=0, needs_extensions=[], requires=[], conflicts=[],
             limits=[], auto=None, steps=[], keeps_fields=[])
    m.update(kw)
    cat.items[name] = m
    return m


# SYNTHETIC manifests: Melinda as character 11, Domaric as 98, Donhort as 40, Kahn as 12, a second Melinda as 99, and a plain mod
dummy('d-melinda', guest_characters={'melinda': 11})
dummy('d-domaric', guest_characters={'domaric': 98})
dummy('d-donhort', guest_characters={'donhort': 40})
dummy('d-kahn', guest_characters={'kahn': 12})
dummy('d-melinda2', guest_characters={'melinda': 99})
dummy('d-plain')

env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}
CHARS = {'melinda': 'GUEST_CHAR_MELINDA=12', 'domaric': 'GUEST_CHAR_DOMARIC=99', 'donhort': 'GUEST_CHAR_DONHORT=41',
         'kahn': 'GUEST_CHAR_KAHN=13'}
TWEAKS = {'control-melinda': 'CONTROL_MELINDA', 'control-domaric': 'CONTROL_DOMARIC', 'control-rogan': 'CONTROL_ROGAN',
          'control-domarics-guards': 'CONTROL_GUARDS', 'control-donhort': 'CONTROL_DONHORT', 'control-kahn': 'CONTROL_KAHN'}


def plan(*mods, template='definitive'):
    return catalog.plan(cat, {'template': template, 'enabled': list(mods)}, env)


def guest(p):
    return sorted(o for o in p['switches'] if o.startswith(('GUEST_CHAR_', 'CONTROL_')))


def blocks(p, tweak):
    return [x for x in p['issues'] if x.get('item') == tweak and x['level'] == 'bad']


# six Tweaks, one per character (Domaric, his Guards, Rogan, Melinda, Donhort, Kahn), each with its own switch
for t, sw in TWEAKS.items():
    assert t in cat.items and cat.items[t]['status'] == 'available' and cat.items[t]['switches'] == [sw], (t, cat.items.get(t))
    p = plan(t)
    assert guest(p) == [sw] and not blocks(p, t), (t, guest(p), p['issues'])
assert cat.items['control-donhort']['applies_to'] == ['S2'] and cat.items['control-kahn']['applies_to'] == ['S1']
p = plan(*TWEAKS)
assert guest(p) == sorted(TWEAKS.values()), guest(p)
# a mod adding the guest, with its Tweak: the Tweak can't be on (a bad issue on it with a Turn off), and no GUEST_CHAR switch
for guest_name, mod, tweak in (('melinda', 'd-melinda', 'control-melinda'), ('domaric', 'd-domaric', 'control-domaric'),
                               ('donhort', 'd-donhort', 'control-donhort'), ('kahn', 'd-kahn', 'control-kahn')):
    p = plan(tweak, mod)
    bad = blocks(p, tweak)
    assert len(bad) == 1 and mod in bad[0]['text'] and cat.items[tweak]['name'] in bad[0]['text'], (tweak, p['issues'])
    assert bad[0]['fix'] == {'disable': tweak}, bad[0]
    assert bad[0]['text'] in p['reasons'], p['reasons']      # the build stops on it
    # ... the mod alone: no issue, and the character is the mod's (GUEST_CHAR_<GUEST> = its id + 1, round 37)
    assert not blocks(plan(mod), tweak) and guest(plan(mod)) == [CHARS[guest_name]], guest(plan(mod))
    assert CHARS[guest_name] in guest(p)        # also with the Tweak on (it is the Tweak that must go)
# one guest's mod doesn't touch another guest's Tweak
p = plan('control-melinda', 'd-domaric')
assert guest(p) == ['CONTROL_MELINDA', CHARS['domaric']] and not blocks(p, 'control-melinda'), p['issues']
p = plan('control-donhort', 'd-kahn', 'd-plain')
assert guest(p) == ['CONTROL_DONHORT', CHARS['kahn']] and not blocks(p, 'control-donhort'), p['issues']
p = plan('control-kahn', 'd-donhort')
assert guest(p) == ['CONTROL_KAHN', CHARS['donhort']] and not blocks(p, 'control-kahn'), p['issues']
# the Guards are no character: nothing a mod names stops them
p = plan('control-domarics-guards', 'd-domaric', 'd-melinda')
assert guest(p) == ['CONTROL_GUARDS', CHARS['domaric'], 'GUEST_CHAR_MELINDA=12'], guest(p)
# two mods adding Melinda: the clash issue names both (the first one's character is used); with her Tweak also the block
p = plan('d-melinda', 'd-melinda2')
bad = blocks(p, 'control-melinda')
assert len(bad) == 1 and 'd-melinda' in bad[0]['text'] and 'd-melinda2' in bad[0]['text'] and 'each add' in bad[0]['text'], p['issues']
assert CHARS['melinda'] in guest(p) and len([g for g in guest(p) if g.startswith('GUEST_CHAR_MELINDA')]) == 1
p = plan('control-melinda', 'd-melinda', 'd-melinda2')
assert len(blocks(p, 'control-melinda')) == 2, p['issues']

# the manifest check
def errs(gc):
    m = {'format': 2, 'id': 'x', 'kind': 'mod', 'name': 'x', 'guest_characters': gc}
    return [e for e in catalog.check_manifest(m) if e.startswith('guest_characters')]


assert not errs({'melinda': 11}) and not errs({'domaric': 0, 'rogan': 126}) and not errs({'donhort': 32, 'kahn': 10})
for bad_gc in ({}, {'guards': 3}, {'melinda': 60}, {'melinda': 127}, {'melinda': -1}, {'melinda': '11'}, {'melinda': True}, ['melinda']):
    assert errs(bad_gc), bad_gc
print('OK')
