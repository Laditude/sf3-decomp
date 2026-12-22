"""Tests for the Storage Extension (save stage h; catalog.storage_groups, storage_bytes, plan): python -I
tools/builder/test_storage_extension.py (prints OK). The user, 23 Nov 2026: "we might as well add an Extension for Storage
... Certain mods which affect those 'removed' areas of character storage would necessitate bringing them back", then "We
need to spit out resistances, and elemental damage bonuses, and weapon type also". No mod changes those fields yet (mods are
parked), so the manifests here are SYNTHETIC: copies of a real mod's manifest that say in keeps_fields which groups they
change. The unified save and the Extension are planned items, so the test lifts that for itself."""
import copy, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog

cat = catalog.load()
assert not cat.problems, cat.problems
sx = cat.items['storage-extension']
assert sx['extension'] and sx['core'] and sx['category'][:2] == ['System', 'Extensions'], sx['category']
for i in ('storage-extension', 'unified-save'):
    cat.items[i]['status'] = 'available'                    # (planned in the catalog: no template takes them yet)
base = cat.items['faster-auto-cursor']


def dummy(name, **kw):
    m = copy.deepcopy(base)
    m.update(id=name, name=name, switches=[], setting_switches={}, settings=[], category=['Mods'], section='Mods', core=False,
             optional_core=False, extension=False, adds=[], adds_battles=0, needs_extensions=[], requires=[], conflicts=[],
             limits=[], auto=None, steps=[], keeps_fields=[])
    m.update(kw)
    cat.items[name] = m
    return m


# SYNTHETIC manifests: one a group, and one that changes three
for g in catalog.KEEP_FIELDS:
    dummy('d-' + g, keeps_fields=[g])
dummy('d-story', keeps_fields=['names', 'resistances', 'weapon_types'])
dummy('d-plain')

assert catalog.storage_groups(cat, ['d-plain']) == {}
assert list(catalog.storage_groups(cat, ['d-story'])) == ['names', 'resistances', 'weapon_types']
assert catalog.storage_bytes([]) == 0
assert catalog.storage_bytes(list(catalog.KEEP_FIELDS)) == 4 + 3435, catalog.storage_bytes(list(catalog.KEEP_FIELDS))
assert catalog.storage_bytes(['resistances', 'element']) == 4 + 480 + 60

env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}}


def plan(*mods, template='definitive-s1', picks=None):
    sel = {'template': template, 'enabled': ['unified-save'] + list(mods)}
    if picks: sel['settings'] = {'storage-extension': picks}
    return catalog.plan(cat, sel, env)


def save(p):
    return next(x for x in p['limits'] if x['id'] == 'save')


def keep_switches(p):
    return sorted(o for o in p['switches'] if o.startswith('SAVE_KEEP_'))


p = plan('d-plain')
assert 'storage-extension' not in p['on'] and not keep_switches(p), keep_switches(p)
assert save(p)['value'] == 18876, save(p)        # the floor
for g, (sw, n) in catalog.KEEP_FIELDS.items():
    p = plan('d-' + g)
    assert 'storage-extension' in p['on'], (g, p['on'])
    assert keep_switches(p) == [sw + '=1'], (g, keep_switches(p))
    assert save(p)['value'] == 18876 + 4 + n, (g, save(p))
    assert 'Save storage' in save(p).get('by', []), save(p)
p = plan('d-story')
assert keep_switches(p) == ['SAVE_KEEP_NAMES=1', 'SAVE_KEEP_RESISTANCES=1', 'SAVE_KEEP_WEAPON_TYPES=1'], keep_switches(p)
assert save(p)['value'] == 18876 + 4 + 855 + 480 + 240
# the player's pick keeps a group no mod names
p = plan('d-story', picks={'element': 'on'})
assert 'SAVE_KEEP_ELEMENT=1' in keep_switches(p) and save(p)['value'] == 18876 + 4 + 855 + 480 + 240 + 60
# every group, a Standalone: 22,291 bytes, inside X032's buffer; the all-in-one template (the campaign block) passes the
# buffer and the 1,024 bytes behind it: the cost is shown
allg = ['d-' + g for g in catalog.KEEP_FIELDS]
p = plan(*allg)
assert save(p)['value'] == 22315 and not any('file menu' in (x.get('text') or '') for x in p['issues']), save(p)
p = plan(*allg, template='definitive')
# (22 Dec 2026, wfw1) the all-in-one template has the Synchronology on: its continuation block (3,204 bytes) is counted
SYNC = catalog.CONT_BLOCK if 'chronological-cut' in p['on'] else 0
assert save(p)['value'] == 22315 + 2652 + SYNC, save(p)
p = plan(*allg, 'd-plain', template='definitive')
assert save(p)['value'] <= catalog.X032_BUFFER or any('file menu' in (x.get('text') or '') for x in p['issues'])
big = dummy('d-big', keeps_fields=list(catalog.KEEP_FIELDS))
sv = 18876 + 2652 + SYNC + 4 + 3435
# (22 Dec 2026, wfw1: the owner's WX3 A) over X032's buffer (24,344) the build moves the file menu's lists and has room for 26,428:
# an info on the page; over that room a refusal ('bad')
iss = plan('d-big', template='definitive')['issues']
assert save(plan('d-big', template='definitive'))['value'] == sv
assert (catalog.X032_SAVE_BUF < sv <= catalog.X032_BUFFER) == any(x['level'] == 'info' and 'file menu' in (x.get('text') or '') for x in iss), iss
assert (sv > catalog.X032_BUFFER) == any(x['level'] == 'bad' and 'file menu' in (x.get('text') or '') for x in iss), iss
# the template alone (the Synchronology on, no storage): 18,876 + 2,652 + 3,204 = 24,732, over the buffer: the larger layout, built
p = plan(template='definitive')
if SYNC:
    assert save(p)['value'] == 18876 + 2652 + SYNC == 24732, save(p)
    assert any(x['level'] == 'info' and x['item'] == 'chronological-cut' and '26,428' in x['text'] for x in p['issues']), p['issues']
    assert not any(x['level'] == 'bad' and 'file menu' in (x.get('text') or '') for x in p['issues']), p['issues']
print('OK')
