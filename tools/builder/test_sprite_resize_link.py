"""(22 Dec 2026, j12e; the owner's EF1 "A": "Sprite portraits turns this fix on with it") Sprite Portraits turns Sprite Resize Fix
on with it (with_mods, catalog.py auto_belongs): in the Base edition, where both start off, ticking Sprite Portraits switches the fix on,
fixes it and gives the reason; ticked alone the fix is an ordinary choice; the Definitive keeps it as Core. The Menu rows' own reason
("belongs to") is unchanged. python -I tools/builder/test_sprite_resize_link.py (prints OK)"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import catalog, wording

cat = catalog.load()
it = cat.items
env = {'discs': {}, 'patch': {}, 'recipes': {}, 'layouts': {}, 'include_planned': True}
FIX, SP = 'sprite-resize-fix', 'sprite-portraits'
assert it[FIX]['with_mods'] == [SP] and not it[FIX].get('hidden'), it[FIX].get('with_mods')
base = it['base-edition']
assert FIX in base['starts_off'] and SP in base['starts_off'], 'the Base edition starts both off'


def plan(template, enabled):
    return catalog.plan(cat, {'template': template, 'enabled': enabled}, env)


# Base, nothing ticked: both off
p = plan('base-edition', [])
assert FIX not in p['on'] and SP not in p['on'] and 'FIX_SPRITE_RESIZE' not in p['switches']
# Base, Sprite Portraits ticked: the fix on and fixed, with the reason the page shows ("Automatic: on because Sprite Portraits needs it")
p = plan('base-edition', [SP])
reason = wording.t('msg.plan.on_because_why', why=wording.t('msg.plan.names_needs_it_one', names=it[SP]['name']))
assert SP in p['on'] and FIX in p['on'] and FIX in p['locked'], (p['on'], p['locked'])
assert p['auto'].get(FIX) == reason, p['auto'].get(FIX)
assert {'SPRITE_PORTRAITS', 'FIX_SPRITE_RESIZE'} <= set(p['switches']), p['switches']
assert not [i for i in p['issues'] if i.get('item') == FIX or i.get('other') == FIX], p['issues']
# Base, the fix ticked alone: on, an ordinary choice (not fixed, no reason)
p = plan('base-edition', [FIX])
assert FIX in p['on'] and FIX not in p['locked'] and FIX not in p['auto'] and SP not in p['on']
# Base, both ticked: the fix fixed on while Sprite Portraits is on
p = plan('base-edition', [FIX, SP])
assert FIX in p['locked'] and p['auto'].get(FIX) == reason
# the Definitive: both on by default; the fix is Core (Core's lock, no automatic reason)
p = plan('definitive', [])
assert SP in p['on'] and FIX in p['on'] and FIX in p['locked'] and FIX not in p['auto'], p['auto'].get(FIX)
# the Menu rows keep their reason: they belong to their mod
p = plan('definitive', ['pd-battle-tints'])
assert p['auto'].get('menu-sky-tint') == wording.t('msg.plan.on_because_why', why=wording.t('msg.plan.belongs_to_one', names=it['pd-battle-tints']['name']))
print('OK')
