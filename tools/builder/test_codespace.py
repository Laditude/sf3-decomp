"""Tests for the code space advice (codespace.advise, catalog.space_groups): python -I tools/builder/test_codespace.py
(prints OK). The user, 16 Nov 2026: "QoL takes priority": when a part has no room, Core's quality-of-life items keep their
place like the bug fixes and the Extensions; only the optional sections' items are named for turning off."""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import codespace, catalog

codespace._packer['mod'] = None            # the sum against the room (no placement): the figures below are exact


def unit(name, base, room, changes):
    """a measured unit with one function (BASE bytes of C in a ROOM-byte slot) and switches that each add CHANGES[k]"""
    return {name: {'kind': 'module', 'funcs': [[0x1000, room, base]], 'room': room, 'free': room - base, 'largest': room - base,
                   'switches': {k: {'funcs': [[0x1000, room, base + c]], 'free': room - base - c, 'ok': True}
                                for k, c in changes.items()}}}


def advise(name, d, fixed, optional):
    return codespace.advise(name, fixed, optional, d={'units': d})


# QoL alone would make room, the optional items only together: the optional ones are named, QoL never (before 16 Nov it was)
d = unit('T1', 85, 100, {'CORE': 0, 'QOL': 12, 'A': 5, 'B': 5})
assert advise('T1', d, ['CORE', 'QOL'], [('a', ['A']), ('b', ['B'])]) == ('all', ['a', 'b'])
# one optional item is enough: it is named, the largest first
d = unit('T2', 87, 100, {'QOL': 6, 'BIG': 8, 'SMALL': 1})
assert advise('T2', d, ['QOL'], [('small', ['SMALL']), ('big', ['BIG'])]) == ('one', ['big'])
d = unit('T3', 80, 100, {'QOL': 6, 'BIG': 8, 'SMALL': 7})
assert advise('T3', d, ['QOL'], [('small', ['SMALL']), ('big', ['BIG'])]) == ('one', ['big', 'small'])
# Core with its QoL doesn't fit by itself: the project's problem, nothing named (QoL is not offered)
d = unit('T4', 85, 100, {'CORE': 0, 'QOL': 20, 'A': 1})
assert advise('T4', d, ['CORE', 'QOL'], [('a', ['A'])]) == ('core', [])
# it fits: nothing to do; an optional item that doesn't touch the unit is never named
d = unit('T5', 85, 100, {'QOL': 5, 'A': 5})
assert advise('T5', d, ['QOL'], [('a', ['A']), ('other', ['ELSEWHERE'])]) == ('fits', [])
d = unit('T6', 85, 100, {'QOL': 10, 'A': 10})
assert advise('T6', d, ['QOL'], [('a', ['A']), ('other', ['ELSEWHERE'])]) == ('one', ['a'])

# the catalog's groups: Core's quality of life (on by default, and Ease of use, off by default) is fixed with Core; a
# Tweak is optional
cat = catalog.load()
core = {n for n, _ in cat.sections()[:2]}       # (10 Dec 2026) System and Features: the sections that keep their place
qol = [i for i, m in cat.items.items() if m['kind'] == 'mod' and m['optional_core'] and m['switches']]
ease = [i for i, m in cat.items.items() if m['kind'] == 'mod' and m['section'] in core and not m['core']
        and not m['optional_core'] and m['switches']]
tweak = [i for i, m in cat.items.items() if m['kind'] == 'mod' and m['section'] not in core and m['switches'] and i != 'retail-debug-mode']      # (it has DEBUG_PAD1 and STRIP_DEBUG's off switch: tested below)
assert qol and tweak, (qol, tweak)
on = qol[:2] + ease[:1] + tweak[:2]
fixed, optional = catalog.space_groups(cat, on, [], {})
named = [x[0] for x in optional]
assert named == tweak[:2], named
for i in qol[:2] + ease[:1]:
    assert set(catalog.item_switches(cat.items[i])) <= set(fixed), i
# (23 Nov 2026) and the off switches of the items not on (the retail debug mode's STRIP_DEBUG)
offs = {o for i, m in cat.items.items() if m['kind'] == 'mod' and i not in on for o in m['off_switches']}
assert 'STRIP_DEBUG' in offs, offs
assert fixed == sorted({o for i in qol[:2] + ease[:1] for o in catalog.item_switches(cat.items[i])} | offs), fixed
assert 'STRIP_DEBUG' not in catalog.space_groups(cat, on + ['retail-debug-mode'], [], {})[0]
# (15 Dec 2026, cs7) an item on with off switches is optional with them: turning the retail debug mode off brings
# STRIP_DEBUG back, so it is what makes room (X003 with the debug mode was blamed on the project, 'core')
assert ('retail-debug-mode', catalog.item_switches(cat.items['retail-debug-mode']), ['STRIP_DEBUG']) in \
    catalog.space_groups(cat, on + ['retail-debug-mode'], [], {})[1]
d = unit('T7', 98, 100, {'STRIP_DEBUG': -10, 'DEBUG_PAD1': 0, 'CORE': 5})
assert advise('T7', d, ['CORE'], [('rdm', ['DEBUG_PAD1'], ['STRIP_DEBUG'])]) == ('one', ['rdm'])
assert advise('T7', d, ['CORE'], [('rdm', ['DEBUG_PAD1'])]) == ('core', [])      # (as before: no off switches given)
d = unit('T7b', 98, 100, {'STRIP_DEBUG': -10, 'A': 3})
assert advise('T7b', d, [], [('a', ['A'], []), ('rdm', [], ['STRIP_DEBUG'])]) == ('one', ['rdm', 'a'])     # (the largest first)
# (cs7) a switch the unit's C tests with no sizes (not measured, or its build failed) can't be judged: not 0 bytes
d = unit('T8', 85, 100, {'A': 5})
d['T8']['switches']['C'] = {'ok': False, 'error': 'failed'}
codespace._cache['tests'] = {'T8': ['A', 'B', 'C']}
try:
    assert codespace.estimate(['A'], {'units': d})['T8']['fits'] is True
    r = codespace.estimate(['A', 'B'], {'units': d})['T8']
    assert r['fits'] is None and r['unknown'] == ['B'], r
    assert codespace.estimate(['C'], {'units': d})['T8']['unknown'] == ['C']
    assert advise('T8', d, [], [('b', ['B'], [])]) == ('unknown', ['b'])
finally:
    codespace._cache['tests'] = None
assert codespace.estimate(['A', 'B'], {'units': d})['T8']['fits'] is True       # (no check ran: the record's switches alone)
# the build's switches: the off switch while its item is off, in a template that takes mods; never in Base
assert 'STRIP_DEBUG' in catalog.template_switches(cat, 'definitive-s1') and not catalog.template_switches(cat, 'base')
t1 = cat.items['definitive-s1']
assert 'STRIP_DEBUG' not in catalog.build_switches(cat, t1, catalog.default_on(cat, t1) + ['retail-debug-mode'])

# (17 Nov 2026) scene files: a unit DISC/NAME. S3's is judged as any unit; S1's and S2's have SCENARIO_BANKS as their base
# (the scenario builds always have it on): the spare is what it leaves, and it alone touches nothing
def scene(name, base, room, changes):
    return {name: dict(unit(name, base, room, changes)[name], kind='scene')}
d = {**scene('S3/X1T', 80, 100, {'HQ_BESTIARY': 6}), **scene('S2/X1T', 80, 100, {'SCENARIO_BANKS': 4, 'HQ_BESTIARY': 6})}
est = codespace.estimate([], {'units': d})
assert not est['S3/X1T']['touched'] and not est['S2/X1T']['touched'] and est['S2/X1T']['spare'] == 16, est
est = codespace.estimate(['HQ_BESTIARY'], {'units': d})
assert est['S3/X1T']['taken'] == 6 and est['S3/X1T']['spare'] == 20 and est['S3/X1T']['switches'] == ['HQ_BESTIARY'], est['S3/X1T']
assert est['S2/X1T']['taken'] == 6 and est['S2/X1T']['spare'] == 16 and est['S2/X1T']['switches'] == ['HQ_BESTIARY'], est['S2/X1T']
d = scene('S2/X1U', 90, 100, {'SCENARIO_BANKS': 4, 'FIX': 8})               # 4 + 8 > the 10 free: no room
assert codespace.estimate(['FIX'], {'units': d})['S2/X1U']['fits'] is False
assert codespace.fits('S2/X1U', ['FIX'], {'units': d}) is False and codespace.fits('S2/X1U', [], {'units': d}) is True

# (cs7, 15 Dec 2026) a relinked module: the bytes against its room, and a choice whose code doesn't fit unrelaxed (its free
# bytes under the measured relaxation) counted with RELAX_LOSS of that relaxation lost (no placement here: no layout)
rec = unit('R1', 900, 1000, {'SB': 0, 'A': 40, 'B': 100, 'C': 400})['R1']
rr = {'room': 1000, 'used': 950, 'c': 900, 'keys': ['SB'], 'relax': 200}
lay = {'switches': ['SB'], 'added': ['SB']}
r = codespace.relinked_result('R1', rr, rec, [], lay)
assert r['fits'] is True and r['loss'] == 0 and r['spare'] == 50 and not r['touched'], r
r = codespace.relinked_result('R1', rr, rec, ['A'], lay)                           # 10 free, under 200: 60 lost
assert r['fits'] is False and r['loss'] == int(codespace.RELAX_LOSS * 200) and r['need'] == r['loss'] - 10, r
r = codespace.relinked_result('R1', dict(rr, room=1400), rec, ['A'], lay)          # 410 free: no loss
assert r['fits'] is True and r['loss'] == 0 and not r['tight'], r
r = codespace.relinked_result('R1', dict(rr, room=1190), rec, ['B'], lay)          # 140 free, 80 after the loss: fits
assert r['fits'] is True and r['loss'] == 60 and r['free'] == 80 and not r['tight'], r
r = codespace.relinked_result('R1', dict(rr, room=1120), rec, ['B'], lay)          # 10 left after the loss: tight
assert r['fits'] is True and r['free'] == 10 and r['tight'], r
codespace._cache['tests'] = {'R1': ['SB', 'A', 'B', 'C', 'D']}
try:                                                                              # a tested switch with no sizes: can't judge
    r = codespace.relinked_result('R1', dict(rr, room=1400), rec, ['A', 'D'], lay)
    assert r['fits'] is None and r['unknown'] == ['D'] and r['touched'], r
finally:
    codespace._cache['tests'] = None
# a layout measured while a switch was NAME, the record now NAME=1 and NAME=2 (a setting's "also" switch): the same build at =1
rec2 = unit('R1', 900, 1000, {'SB': 0, 'A=1': 40, 'A=2': 40, 'B': 100})['R1']
r = codespace.relinked_result('R1', dict(rr, keys=['SB', 'A']), rec2, ['A=1'], {'switches': ['SB', 'A'], 'added': ['SB']})
assert r['fits'] is True and r['loss'] == 0 and r['free'] == 10 and not r['unknown'], r       # not 'changed': no loss

# (xsfit2, 18 Dec 2026) a switch the layout's measurement had sizes for (in rr['keys']: rr['c'] counts its bytes) and the
# record has lost since (its build failed in a later remeasure: SCENARIO_BANKS without Work\banks\layer, 17 and 18 Dec) is
# can't judge, not the same code in both: before, its bytes counted as gone (X003 judged 308 bytes free with PC Native's
# choice + Retail debug mode, which the build refused 12 bytes short)
rec3 = unit('R2', 900, 1000, {'SB': 40, 'A': 40})['R2']
rec3['switches']['SB'] = {'ok': False, 'error': 'compilation terminated.'}
rr3 = {'room': 1000, 'used': 950, 'c': 940, 'keys': ['SB'], 'relax': 0}        # measured with SB's 40 bytes: 50 free
lay3 = {'switches': ['SB'], 'added': ['SB']}
for ch in ([], ['A']):
    r = codespace.relinked_result('R2', rr3, rec3, ch, lay3)
    assert r['fits'] is None and r['unknown'] == ['SB'], (ch, r)
r = codespace.relinked_result('R2', rr3, unit('R2', 900, 1000, {'SB': 40, 'A': 40})['R2'], ['A'], lay3)
assert r['fits'] is True and r['free'] == 10 and not r['unknown'], r                  # (with its sizes: 50 - 40)
codespace._cache['tests'] = {'R2': ['SB', 'A', 'D']}
try:                    # D: tested, no sizes now nor when the layout was measured, on in both: the same build (judged)
    r = codespace.relinked_result('R2', dict(rr3, keys=[], c=900, used=910), dict(rec3, switches={'A': rec3['switches']['A']}),
                                  ['A', 'D'], {'switches': ['D'], 'added': []})
    assert r['fits'] is True and not r['unknown'] and r['free'] == 50, r
finally:
    codespace._cache['tests'] = None
# (xsfit3, 18 Dec 2026) X003's items' text hole: a choice's layout is judged with the longest known text (1,600 bytes, the
# original US Scenario 1), the measured layout keeps its own (1,544, the fit seed's translated S1): 56 bytes less room, never
# more; a layout measured with the longest text loses nothing. Only X003's hole (a 2-tuple, filled by the banks step) grows
saved_rl = codespace._relinker.get('mod', None)
codespace._relinker['mod'] = None                                                 # (no placement: the bytes alone)
try:
    rec4 = unit('X003', 900, 1000, {'SB': 0, 'A': 40, 'B': 60})['X003']
    rr4 = {'room': 1000, 'used': 900, 'c': 900, 'keys': ['SB'], 'relax': 0, 'layout': {'hole': [0x0603A604, 1544]}}
    lay4 = {'switches': ['SB'], 'added': ['SB']}
    short = codespace.ITEM_TEXT_LONGEST - 1544
    assert short == 56, short
    r = codespace.relinked_result('X003', rr4, rec4, [], lay4)
    assert r['fits'] is True and r['room'] == 1000 - short and r['free'] == 100 - short, r
    r = codespace.relinked_result('X003', rr4, rec4, ['A'], lay4)               # 100 - 40 - 56: 4 left
    assert r['fits'] is True and r['free'] == 4, r
    r = codespace.relinked_result('X003', rr4, rec4, ['B'], lay4)               # 100 - 60 - 56: 16 short (the US S1's build)
    assert r['fits'] is False and r['need'] == 16, r
    r = codespace.relinked_result('X003', dict(rr4, layout={'hole': [0x0603A604, 1600]}), rec4, ['B'], lay4)
    assert r['fits'] is True and r['room'] == 1000 and r['free'] == 40, r
    assert codespace.relinked_hole('X003', rr4, [], True) == (0x0603A604, 1600)
    assert codespace.relinked_hole('X003', rr4, []) == (0x0603A604, 1544)
    assert codespace.relinked_hole('1ST', {'layout': {'hole': [0x0602076C, 920, 0]}}, [], True) == (0x0602076C, 920, 0)
finally:
    codespace._relinker['mod'] = saved_rl
    if saved_rl is None: codespace._relinker.pop('mod', None)

# the shipped measurement: no relinked module is judged with a measured switch whose sizes its record has lost
real = codespace.data()
rd = codespace.relinked_data()
for tg in ((rd.get('targets') or {}) if rd else {}):
    lay = codespace.relinked_layout(rd, tg)
    for u, rr in (lay.get('units') or {}).items():
        rec = (real.get('units') or {}).get(u)
        if not rec or 'error' in rec: continue
        sw = rec.get('switches') or {}
        lost = [k for k in codespace.norm_keys(rr['keys'], sw) if 'funcs' not in (sw.get(k) or {})]
        if lost:
            r = codespace.relinked_unit(u, list(lay.get('switches') or ()), real, lay)
            assert r['fits'] is None and set(lost) <= set(r['unknown']), (tg, u, lost, r['fits'], r['unknown'])

# (xsfit2) the measure builds as a pair two switches one #if, #elif or #define line names together (code under `#if A && B`
# neither changes alone: R8's x003_debug_menu, 48 bytes with DEBUG_ROOM && CART_CODE, 12 with DEBUG_ROOM alone, the whole menu
# with CART_CODE alone), only of switches measured alone; the estimate then adds the pair's correction
import importlib.util
_d = os.path.join(os.path.dirname(os.path.dirname(HERE)), 'tools', 'decomp')
if os.path.isfile(os.path.join(_d, 'codespace.py')):
    if _d not in sys.path: sys.path.append(_d)
    _s = importlib.util.spec_from_file_location('codespace_measure_test', os.path.join(_d, 'codespace.py'))
    measure = importlib.util.module_from_spec(_s); _s.loader.exec_module(measure)
    src = ('#if !OPT_STRIP_DEBUG\n#if OPT_DEBUG_ROOM && OPT_CART_CODE\n#elif OPT_DEBUG_ROOM\n#endif\n#endif\n'
           '#if OPT_A == 1 || \\\n    OPT_B\n#define BOTH (OPT_C && OPT_D)\nif (OPT_E && OPT_F) { }\n')
    cp = measure.cond_pairs(src, ['STRIP_DEBUG', 'DEBUG_ROOM', 'CART_CODE', 'A=1', 'A=2', 'B', 'C', 'D', 'E', 'F'])
    assert cp == ['A=1|B', 'A=2|B', 'CART_CODE|DEBUG_ROOM', 'C|D'], cp           # (not C code's `if`: the compiler's own)
    rec = unit('P1', 50, 100, {'CART_CODE': 0, 'DEBUG_ROOM': 0, 'C': 0})['P1']
    rec['switches']['CART_CODE']['funcs'] = []                                   # (alone it changes no function)
    rec['switches']['D'] = {'ok': False, 'error': 'failed'}
    rec['cond_pairs'] = ['C|D', 'CART_CODE|DEBUG_ROOM']
    assert measure.pairs_to_build(rec) == ['C|DEBUG_ROOM', 'CART_CODE|DEBUG_ROOM'], measure.pairs_to_build(rec)
    rec['pairs'] = {'CART_CODE|DEBUG_ROOM': {'ok': True, 'funcs': [[0x1000, 0, 36]]}}
    assert codespace.estimate(['DEBUG_ROOM', 'CART_CODE'], {'units': {'P1': rec}})['P1']['taken'] == 36
    # --relinked-check's real free bytes: the manifest's free less the end another file takes; X003's hole is not in `free`
    # (the fit of PC Native's choice on xspells-room: X003 112 free, X002 624 with 432 of them X002's item rows, 1ST 754)
    assert measure.real_free({'free': 112}, {'reserved': 1544, 'layout': {'hole': [0x0603A604, 1544]}}) == 112
    assert measure.real_free({'free': 624}, {'reserved': 432, 'layout': {'hole': None}}) == 192
    assert measure.real_free({'free': 754, 'hole': [0x0602076C, 920, 0]}, {'reserved': 0, 'layout': {}}) == 754

# (cs7) the can't-judge warning names the chosen items whose switches have no sizes, never a switch: one no item sets (the
# build's own, SCENARIO_BANKS) leaves the item list, and with no item at all the text names the part alone
de = cat.items['damage-estimate']
dsw = catalog.item_switches(de, None)
fake = unit('X007', 80, 100, {'A': 5})
saved = codespace.data, codespace.stale
codespace.data, codespace.stale = (lambda: {'units': fake, 'made': 'test'}), (lambda idx=None: [])
codespace._cache['tests'] = {'X007': ['A', 'SB_ONLY'] + dsw}
try:
    out = catalog.code_space(cat, [], [], {}, ['SB_ONLY'])
    t = [i['text'] for i in out['issues'] if i.get('codespace') == 'X007']
    assert len(t) == 1 and 'SB_ONLY' not in t[0] and t[0] == catalog.wording.t('msg.codespace.cant_judge_part', unit='X007',
                                                                                 name=catalog.unit_name('X007')), t
    out = catalog.code_space(cat, ['damage-estimate'], [], {}, ['SB_ONLY'] + dsw)
    i = [i for i in out['issues'] if i.get('codespace') == 'X007']
    assert len(i) == 1 and 'SB_ONLY' not in i[0]['text'] and de['name'] in i[0]['text'], i
    assert 'SB_ONLY' in i[0]['tech']                                            # (the switches stay in the details)
finally:
    codespace.data, codespace.stale = saved
    codespace._cache['tests'] = None

# (cs10, 16 Dec 2026) requires groups: code under `#if A && B` (debug-menu's hotkeys: config_page.h CFG_HAS_DK = CONFIG_PAGE &&
# DEBUG_HOTKEYS && !STRIP_DEBUG) that no switch alone changes. The measure builds an item's switches with those of the items it
# requires (tools/decomp/codespace.py requires_groups); a group of three or more corrects the sum only with all its switches on
d = unit('G1', 50, 100, {'P': 4, 'Q': 0, 'H': 0})
d['G1']['groups'] = {'H|P|Q': {'ok': True, 'funcs': [[0x1000, 0, 20]]}}
assert codespace.estimate(['H', 'P', 'Q'], {'units': d})['G1']['taken'] == 24
assert codespace.estimate(['P', 'Q'], {'units': d})['G1']['taken'] == 4
assert codespace.estimate(['H', 'P'], {'units': d})['G1']['taken'] == 4
d = {'G2': dict(d['G1'], pairs={'H|P': {'ok': True, 'funcs': [[0x1000, 0, 6]]}})}    # (a pair inside the group: added first)
assert codespace.estimate(['H', 'P'], {'units': d})['G2']['taken'] == 10
assert codespace.estimate(['H', 'P', 'Q'], {'units': d})['G2']['taken'] == 30
# the shipped measurement: debug-menu (with config-page and the retail debug mode it requires) costs X018 bytes, measured
# 638 in the lead's real fits (Work/jobq/r7m_fit.log against r7m_fitdk.log); before cs10 the estimate counted 0
real = codespace.data()
rec = (real.get('units') or {}).get('X018')
if rec and 'DEBUG_HOTKEYS' in (rec.get('switches') or {}):
    t = cat.items['definitive']
    on = list(dict.fromkeys(catalog.default_on(cat, t) + ['config-page', 'retail-debug-mode']))
    sw0, sw1 = catalog.build_switches(cat, t, on), catalog.build_switches(cat, t, on + ['debug-menu'])
    assert 'DEBUG_HOTKEYS' in sw1 and 'CONFIG_PAGE' in sw0 and 'STRIP_DEBUG' not in sw1, sw1
    k0, k1 = codespace.keys_for(rec, sw0)[0], codespace.keys_for(rec, sw1)[0]
    grown = codespace.c_bytes(rec, k1)[0] - codespace.c_bytes(rec, k0)[0]
    assert grown > 0, ('debug-menu adds no C bytes to X018 in the estimate', grown)
    assert any('DEBUG_HOTKEYS' in g.split('|') for g in rec.get('requires') or ()), rec.get('requires')
    if codespace.relinked_layout(codespace.relinked_data(), 'ALL').get('units', {}).get('X018'):
        e0 = codespace.relinked_estimate(sw0, real, target='ALL')['X018']
        e1 = codespace.relinked_estimate(sw1, real, target='ALL')['X018']
        assert e1['free'] - e1['need'] < e0['free'] - e0['need'], (e0, e1)

# (17 Nov 2026) Core's unlocked items whose requirement isn't chosen are off by themselves (unmet_optional), with no
# problem: Bestiary Trackers without the HQ Bestiary in every template's default plan
for tid in [i for i, m in cat.items.items() if m['kind'] == 'template']:
    on = catalog.default_on(cat, cat.items[tid])
    for i in on:
        assert all(r in on for r in cat.items[i]['requires'] if r in cat.items), (tid, i)
if 'bestiary-trackers' in cat.items and 'hq-bestiary' in cat.items:
    # (ag2b, the R7 merge: the built item needs the unified save as well, for its save block 5)
    req = [r for r in cat.items['bestiary-trackers']['requires'] if r in cat.items]
    assert 'hq-bestiary' in req, req
    assert catalog.unmet_optional(cat, ['bestiary-trackers'], ['bestiary-trackers']) == {'bestiary-trackers': req}
    assert catalog.unmet_optional(cat, ['bestiary-trackers'] + req, ['bestiary-trackers']) == {}

# (r1st, 23 Dec 2026) the snow ground (SNOW_GROUND, the define banks_build.py adds in the all-in-one with Changing Weather or Select
# Weather): in the all-in-one's layouts it comes in with either switch, never in the Standalones'; 1ST's hole is the spell slots' RAM
# and the table right below it as one reservation, the table alone when Spell Slots' RAM is on the cartridge or off
assert 'SNOW_GROUND' in codespace.build_switches(['CHANGING_WEATHER'], {'target': 'ALL'})
assert 'SNOW_GROUND' in codespace.build_switches(['SELECT_WEATHER=2'], {'target': 'ALL_nosync'})
assert 'SNOW_GROUND' not in codespace.build_switches(['CHANGING_WEATHER'], {'target': 'S1'})
assert 'SNOW_GROUND' not in codespace.build_switches([], {'target': 'ALL'})
lay1 = {'layout': {'ss_ext': {'at': 0x06020B04, 'bytes': 360, 'on': 'SPELL_SLOTS', 'unless': ['CART_CODE']},
                   'snow_tab': {'at': 0x0602076C, 'bytes': 920, 'on': 'SNOW_GROUND'}}}
assert codespace.relinked_hole('1ST', lay1, ['SNOW_GROUND', 'SPELL_SLOTS']) == (0x0602076C, 1280, 0)
assert codespace.relinked_hole('1ST', lay1, ['CART_CODE', 'SNOW_GROUND', 'SPELL_SLOTS']) == (0x0602076C, 920, 0)
assert codespace.relinked_hole('1ST', lay1, ['SPELL_SLOTS']) == (0x06020B04, 360, 0)
assert codespace.relinked_hole('1ST', lay1, ['CHANGING_WEATHER']) is None
# X002's own relaxation shares (its real relinks lose 2 to 7 % of the measured relaxation); the others RELAX_LOSS and RELAX_KEEP
assert codespace.relax_share('X002') == (0.1, 0.05) and codespace.relax_share('1ST') == (codespace.RELAX_LOSS, codespace.RELAX_KEEP)
assert codespace.relax_margin({'relax': 344}, 'X002') == 17 and codespace.relax_margin({'relax': 608}, '1ST') == 60
# a scene file of a disc the Definitive relinks whose packed build refuses (a function with switch code finds no place) fits as the
# relink builds it; the PD's scene files are not relinked
_su = codespace.scene_unit
codespace.scene_unit = lambda u, rec, sw: {'unit': u, 'fits': False, 'stuck': [0x0605E1A4], 'errors': [], 'spare': 572, 'free': 568,
                                           'need': 40, 'fill': 1.0001, 'taken': 44}
r = codespace.relinked_scene('S1/X1T', {}, ['FIX'])
assert r['fits'] is True and r['relinked'] == [0x0605E1A4] and r['taken'] == 4 and r['layout'] == 'relinked' and not r['stuck'], r
assert codespace.relinked_scene('PD/X1T', {}, ['FIX'])['fits'] is False
codespace.scene_unit = _su

# (r1st2, 23 Dec 2026) the switches options.h turns on with another count as on with it (FORCES): Select Weather brings Changing
# Weather's code, so a unit that tests only CHANGING_WEATHER (1ST's snow ground load) counts it with Select Weather alone; each entry
# is one of options.h's `#if OPT_A && !OPT_B` / `#undef OPT_B` / `#define OPT_B 1`
import re
_oh = open(os.path.join(HERE, '..', '..', 'decomp', 'include', 'options.h'), encoding='utf-8').read()
_forces = set(re.findall(r'^#if OPT_(\w+) && !OPT_(\w+)\b[^\n]*\n#undef OPT_\2\b[^\n]*\n#define OPT_\2 1\b', _oh, re.M))
assert ('SELECT_WEATHER', 'CHANGING_WEATHER') in _forces, _forces
for a, bs in codespace.FORCES.items():
    for b in bs: assert (a, b) in _forces, (a, b)
assert codespace.forced(['SELECT_WEATHER=4']) == ['SELECT_WEATHER=4', 'CHANGING_WEATHER']
assert codespace.forced(['SELECT_WEATHER=0']) == ['SELECT_WEATHER=0'] and codespace.forced(['X']) == ['X']
assert codespace.forced(['SELECT_WEATHER=2', 'CHANGING_WEATHER']) == ['SELECT_WEATHER=2', 'CHANGING_WEATHER']
assert {'CHANGING_WEATHER', 'SNOW_GROUND'} <= set(codespace.build_switches(['SELECT_WEATHER=2'], {'target': 'ALL'}))
_rec = {'switches': {'CHANGING_WEATHER': {'funcs': []}, 'SNOW_GROUND': {'funcs': []}}}
assert codespace.keys_for(_rec, ['SELECT_WEATHER=4', 'SNOW_GROUND']) == (['CHANGING_WEATHER', 'SNOW_GROUND'], [])
print('OK')
