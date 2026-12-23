"""The code space estimate (16 Nov 2026; the code space bars, docs/BUILDER_GUIDE.md "The bars"). Each engine module (1ST,
the X modules, the libraries) and each EFFECT.BIN block has fixed room for its C: the packed build (hybrid.py --pack
--pack-keep) puts every function in C in its own slot or a free part of another, and refuses when a function that carries
a switch's code finds no place. data/codespace.json (tools/decomp/codespace.py measures it, the builder ships it) holds each
unit's functions in the build with no switch on and what each switch on alone changes; estimate() adds up the changes of
the switches chosen and runs hybrid.py's own placement on the sizes, so a choice is judged as the build would judge it.

How far off it can be: switches that change the same function are added up and corrected by the pair built together
(three or more on one function: the pairs' corrections only added; (cs10, 16 Dec 2026) an item's switches built with those
of the items it requires are a pair or a group too, second_order); a function kept original is compiled again noipa in
the real build (its callers change by a few bytes). 16 Nov 2026, codespace.py --verify on nine choices (225 engine part
builds): every verdict the same, the free bytes exact but for three 4 bytes off. The real build stays the final word: the
plan names what to turn off, never turns anything off itself, and the build's own refusal is reported the same way
(recipes.py). Without the repo (no hybrid.py to place with) the verdict is the sum against the room.

    estimate(switches)            {unit: result} for every unit (see unit_result); (17 Nov 2026) the scene files whose C
                                  tests a switch the player chooses are units too, DISC/NAME (S3/X1ASPI_H): S3's packed as
                                  any unit, S1's and S2's with SCENARIO_BANKS as their base (they exist only in the
                                  scenario layer's builds, which pack them first: scene_unit)
    relinked_estimate(switches)   the same for the Definitive builds' relinked layout (below; 16 Nov 2026; cs7: TARGET,
                                  the build's own measured layout, and relink_modules' placement)
    advise(unit, fixed, optional) what to turn off when a unit is over-full: the optional sections' items, never Core's
                                  (its quality of life included: "QoL takes priority", the user, 16 Nov 2026)
    stale()                       the units whose measurement is out of date: from the sources beside the builder, a
                                  checkout or an export (15 Dec 2026, cs7: the file's measurement stamp; [] without them)

(15 Dec 2026, cs7) A switch that a unit's C tests but the file has no sizes for (the C tests it now and the unit was measured
before, a value not measured, a build that failed before packing) is not counted as 0 bytes: the unit's result says it
can't be judged (fits None, the switch in `unknown`) and the plan warns, naming the item.
"""
import os, sys, json, threading

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path: sys.path.insert(0, HERE)
import app_paths

DATA = os.path.join(app_paths.APP_DIR, 'data', 'codespace.json')
JUMP = 4                        # a moved function's jump (a bra; 12 bytes when far): what its slot keeps
_lock = threading.Lock()
_cache = {'sig': None, 'data': None, 'results': {}, 'stale_sig': None, 'stale': [], 'tests': None}
_packer = {}


def data():
    """the measured file ({format, made, units: {unit: record}}), read again when it changes; {} when there is none"""
    try: sig = (os.path.getmtime(DATA), os.path.getsize(DATA))
    except OSError: return {}
    with _lock:
        if _cache['sig'] != sig:
            try: _cache['data'] = json.load(open(DATA, encoding='utf-8'))
            except (OSError, ValueError): _cache['data'] = {}
            _cache['sig'], _cache['results'] = sig, {}
        return _cache['data']


def packer():
    """tools/decomp/hybrid.py (its pack_slots, pack_parts, PackError), or None when the app doesn't run from the repo"""
    if 'mod' not in _packer:
        _packer['mod'] = None
        d = app_paths.repo_path('tools', 'decomp')
        if d and os.path.isfile(os.path.join(d, 'hybrid.py')):
            try:
                import importlib.util
                spec = importlib.util.spec_from_file_location('sf3sync_hybrid', os.path.join(d, 'hybrid.py'))
                m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
                _packer['mod'] = m
            except Exception:
                _packer['mod'] = None
    return _packer['mod']


def keys_for(rec, switches, tested=None):
    """(the measured switch keys of SWITCHES that touch the unit, the ones that touch it but have no sizes): a plan's switch
    is NAME or NAME=N, as the file's keys. A switch touches the unit when the record has it (any value) or TESTED (the keys
    the unit's C tests now, stale()'s check; None: the record's alone) names it. (15 Dec 2026, cs7) Without sizes: not in the
    record (the C tests it now, or that value was never measured) or measured but its build failed before packing (no
    `funcs`): the unit can't be judged with it (unit_result), where it used to count as 0 bytes"""
    have = rec.get('switches') or {}
    switches = norm_keys(forced(switches), have)
    names = {k.split('=')[0] for k in have} | {k.split('=')[0] for k in (tested or ())}
    keys = sorted(k for k in switches if k in have and 'funcs' in have[k])
    unknown = sorted(k for k in switches if k.split('=')[0] in names and (k not in have or 'funcs' not in have[k]))
    return keys, unknown


# (r1st2, 23 Dec 2026) the switches options.h turns on with another (`#if OPT_A && !OPT_B`, `#undef OPT_B`, `#define OPT_B 1`), which
# the estimate counts as on with it. Select Weather brings Changing Weather's code (options.h), and a unit whose C tests
# CHANGING_WEATHER but not SELECT_WEATHER had none of it with Select Weather alone: 1ST's snow ground load (the pair
# CHANGING_WEATHER|SNOW_GROUND, 464 bytes), X006, X013 and X014 (r1st's plan, Work\runs\agents\2026-12-23_r1st_plan.md section 8). A
# unit that tests both (X002, X039) has their pair measured, as the two change the same functions, so the code is counted once.
# options.h's other such lines (CART_CODE's, FIX_STATUS_CASTERS') are left out of this list: not checked against real builds.
# test_codespace.py checks that each entry is one of options.h's
FORCES = {'SELECT_WEATHER': ('CHANGING_WEATHER',)}


def forced(switches):
    """SWITCHES with the switches options.h turns on with them (FORCES), each named once; NAME=0 is off"""
    out = list(switches)
    names = {k.split('=')[0] for k in out if k.split('=', 1)[1:] != ['0']}
    for a, bs in FORCES.items():
        if a in names:
            out += [b for b in bs if b not in names]
    return out


def norm_keys(switches, known):
    """(cs7) SWITCHES in KNOWN's form: a switch on is NAME (measured with -DOPT_NAME=1) unless it has measured values (NAME=N,
    codespace.py valued()); a plan writes a setting's "also" switch as NAME=1 (the Definitive's SPECIALS_RAM=1), which is the
    measured NAME"""
    out = []
    for k in switches:
        if k not in known:
            if k.endswith('=1') and k[:-2] in known: k = k[:-2]
            elif '=' not in k and k + '=1' in known: k = k + '=1'
        out.append(k)
    return out


def tested(unit):
    """the switch keys UNIT's C tests now (the last stale() check's), or None when no check ran (no sources beside the
    builder, or none yet in this process)"""
    t = _cache.get('tests')
    return None if t is None else t.get(unit, [])


def first_order(rec, keys):
    """(slot, size, errors): each function's slot and C bytes with the switch KEYS on, from each switch measured alone:
    the base build's, each switch's change added (a HELPER a switch adds takes the end of its host's slot; one two switches
    define is counted once, the larger). errors: the keys with no measurement to use"""
    base = {a: (s, c) for a, s, c in rec['funcs']}
    slot = {a: s for a, (s, c) in base.items()}
    size = {a: c for a, (s, c) in base.items()}
    new, gone, errors = {}, set(), []
    for k in keys:
        d = rec['switches'][k]
        if 'funcs' not in d:                                     # its build alone failed before packing (no sizes)
            errors.append(k); continue
        for a, s, c in d['funcs']:
            if a in base:
                slot[a] = min(slot[a], s)
                size[a] += c - base[a][1]
            else:
                o = new.get(a)
                new[a] = (s, c) if o is None else (min(o[0], s), max(o[1], c))
        gone |= set(d.get('gone') or ())
    for a, (s, c) in new.items(): slot[a], size[a] = s, c
    for a in gone:
        slot.pop(a, None); size.pop(a, None)
    return slot, size, errors


def _correct(rows, slot, size):
    for row in rows or ():
        a, ds, dc = row[:3]
        tag = row[3] if len(row) > 3 else 0
        if tag == 1: slot[a], size[a] = ds, dc
        elif tag == -1: slot.pop(a, None); size.pop(a, None)
        elif a in size: slot[a] += ds; size[a] += dc


def second_order(rec, keys, slot, size):
    """the pairs' corrections (in place): two switches that change the same function were built together too (codespace.py
    --pairs); [address, slot change, C change] against first_order, a function only the pair defines [address, slot, C, 1],
    one it no longer defines [address, 0, 0, -1]. (cs10, 16 Dec 2026) Then the requires groups (`groups`: three or more
    switches, an item's with those of the items it requires, tools/decomp/codespace.py requires_groups) whose switches are all
    in KEYS, the smaller first: each corrects what first_order, the pairs and the smaller groups give for its switches (the
    code under `#if A && B` no switch alone builds: debug-menu's hotkeys, CONFIG_PAGE && DEBUG_HOTKEYS). A requires group of
    two switches is one of the pairs"""
    pairs = rec.get('pairs') or {}
    for i, k1 in enumerate(keys):
        for k2 in keys[i + 1:]:
            _correct((pairs.get(f'{k1}|{k2}') or {}).get('funcs'), slot, size)
    groups = rec.get('groups')
    if groups:
        on = set(keys)
        for g in sorted(groups, key=lambda g: (g.count('|'), g)):
            if on.issuperset(g.split('|')): _correct(groups[g].get('funcs'), slot, size)


def simulate(rec, keys):
    """the packed build of the unit RECORD with the switch KEYS on, estimated: {fits, room, free, largest, stuck, need,
    kept, errors}. room: the bytes of the slots of its functions in C; free: what placement leaves; stuck: the functions
    that carry switch code and find no place (the build refuses: hybrid.py's --pack-keep check), a HELPER or its host
    among them; need: the bytes those would take beyond their own slots"""
    keys = sorted(keys)
    slot, size, errors = first_order(rec, keys)
    second_order(rec, keys, slot, size)
    room = sum(slot.values())
    opts = set(rec.get('options') or ())
    pk = packer()
    if pk is None:                                           # no placement to run: the sum against the room
        used = sum(size.values()) + JUMP * sum(size[a] > slot[a] for a in size)
        return {'fits': used <= room and not errors, 'room': room, 'free': max(0, room - used), 'largest': None,
                'stuck': [], 'need': max(0, used - room), 'kept': [], 'errors': errors, 'placed': False}
    sl = {a: a + s for a, s in slot.items()}
    keep_r0 = set(rec.get('keep_r0') or ())
    parts = pk.pack_parts(rec['base'], rec['size'])
    kept = {a for a in rec.get('pre_kept') or () if a in size}
    with _lock:                                              # pack_slots reads the module's ODD_OK
        pk.ODD_OK = set(rec.get('odd_ok') or ())
        free = []
        for _ in range(len(size) + 1):
            c_sizes = {a: c for a, c in size.items() if a not in kept}
            try:
                free = pk.pack_slots(sl, c_sizes, keep_r0, parts)[1]
                break
            except pk.PackError as e:                        # --pack-keep: the one that finds no place stays original
                if e.fn in c_sizes and e.fn not in kept:
                    kept.add(e.fn); continue
                errors.append(str(e)); break
    stuck = {a for a in kept if a in opts}
    for h in rec.get('helpers') or ():
        if h in size:
            host = max((x for x in sl if x < h), default=None)
            if host in kept or h in kept: stuck.add(h)
    nfree = sum(e - s for s, e in free)
    need = sum(max(0, size[a] - slot[a]) + JUMP for a in stuck if a in size)
    return {'fits': not stuck and not errors, 'room': room, 'free': nfree, 'largest': max([e - s for s, e in free], default=0),
            'stuck': sorted(stuck), 'need': need, 'kept': sorted(kept), 'errors': errors, 'placed': True}


def _simulated(unit, rec, keys):
    ck = (unit, tuple(keys))
    r = _cache['results'].get(ck)
    if r is None:
        r = _cache['results'][ck] = simulate(rec, keys)
    return r


def unit_result(unit, rec, switches, base=()):
    """{unit, kind, touched, switches (the keys on that touch it), unknown, room, spare (the free bytes with no switch on),
    free, largest, taken (what the switches take of the spare), fits, stuck, need, fill (taken / spare; over 1 when it won't
    fit)}. BASE (17 Nov 2026, the scene files of S1 and S2): switches every build of the unit has on, so the spare is what
    they leave and only the others touch it"""
    keys, unknown = keys_for(rec, switches, tested(unit))
    base_keys = keys_for(rec, list(base))[0] if base else []
    out = {'unit': unit, 'kind': rec.get('kind'), 'touched': bool(set(keys) - set(base_keys) or unknown),
           'switches': [k for k in keys if k not in base_keys], 'unknown': unknown}
    if 'error' in rec:
        return dict(out, fits=None, room=0, spare=0, free=0, largest=0, taken=0, stuck=[], need=0, fill=0, error=rec['error'])
    spare = rec['free'] if not base_keys else _simulated(unit, rec, sorted(base_keys))['free']
    if keys:
        r = _simulated(unit, rec, sorted(keys))
    else:
        r = {'fits': True, 'room': rec['room'], 'free': spare, 'largest': rec['largest'], 'stuck': [], 'need': 0, 'errors': []}
    taken = max(0, spare - r['free']) + r['need']
    fill = taken / spare if spare else (0 if not taken else 2)
    if not r['fits']: fill = max(fill, 1.0001)
    # (cs7) a switch with no sizes: the figures are the measured switches' alone, the verdict none (can't judge)
    return dict(out, fits=None if unknown else r['fits'], room=r['room'], spare=spare, free=r['free'], largest=r['largest'],
                taken=taken, stuck=r['stuck'], need=r['need'], fill=fill, errors=r['errors'])


def estimate(switches, d=None):
    """{unit: unit_result} for every measured unit, with the plan's switches SWITCHES (NAME or NAME=N) on"""
    d = d if d is not None else data()
    return {u: scene_unit(u, rec, switches) if rec.get('kind') == 'scene' else unit_result(u, rec, list(switches))
            for u, rec in (d.get('units') or {}).items()}


BANKS_ONLY = ('S1', 'S2', 'PD')     # the discs whose scene files only the scenario layer's builds carry (SCENARIO_BANKS on)


def scene_unit(u, rec, switches):
    """a scene file's result (17 Nov 2026): packed, as scenes.py builds it (the S3 recipes, and the scenario layer's builds
    before their relink); S1's, S2's and the PD's with SCENARIO_BANKS as the base every such build has"""
    if u.split('/')[0] in BANKS_ONLY:
        return unit_result(u, rec, sorted(set(switches) | {BANKS_SWITCH}), base=[BANKS_SWITCH])
    return unit_result(u, rec, list(switches))


# ---- the relinked layout (16 Nov 2026): the Definitive builds (tools/decomp/banks_build.py, the builder's banks_run and
# definitive_run) link 1ST and the X modules normally (tools/decomp/relink_modules.py): every function in C goes into the
# module's code region, which ends early where the scenario's own code and tables follow (banks_build's ROOM; X003's items'
# text is a hole in it). data/codespace_relinked.json (tools/decomp/codespace.py --relinked, from a real relink) holds per
# module that room, the bytes the relink used with its switches and (15 Dec 2026, cs7) the layout itself: the region, the
# pinned functions, the islands and holes, each function's relinked size. A choice's functions get the measured sizes plus
# the change of their C bytes from the measured switches to the choice's (this file's sizes, first_order and the pairs),
# and relink_modules' own layout functions place them as the relink does (the original's order, else biggest first into
# the free parts, else under ROOM the skipped parts filled; the pins that can't keep their C become jumps), so a module whose
# bytes add up but whose functions find no free part (1ST: a 12-byte function, 378 bytes left in 82 parts) has no room.
# (cs7) One measured layout per target: ALL (the all-in-one with the Synchronology), ALL_nosync, S1, S2 (the Standalones):
# their build flags differ beyond the switches (the Campaign select, the own titles). The other relinked recipes take ALL's.
# The EFFECT.BIN blocks and the scene files stay packed (effects.py, scenes.py). Where off: a relaxed size depends on where
# the function lands (bsr or jsr), so a verdict within a few dozen bytes of the edge can differ (`tight` warns of it); the
# build checks for itself.
RELINKED = os.path.join(app_paths.APP_DIR, 'data', 'codespace_relinked.json')
BANKS_SWITCH = 'SCENARIO_BANKS'
_rcache = {'sig': None, 'data': None}
# (cs7) the measured layout of each recipe's builds (recipes.RECIPES): the all-in-one's with the Synchronology on (its
# catalog item, recipes.SYNC_ITEM) or off; the recipes not named take ALL's
RELINK_TARGETS = {'definitive': 'ALL', 'definitive-s1': 'S1', 'definitive-s2': 'S2'}


def relink_target(recipe, sync=True):
    """the measured relinked layout RECIPE's builds have: 'ALL' (with the Synchronology; SYNC False: 'ALL_nosync'), 'S1',
    'S2'; None for the other relinked recipes (relinked_layout gives them ALL's)"""
    t = RELINK_TARGETS.get(recipe)
    return ('ALL' if sync else 'ALL_nosync') if t == 'ALL' else t


def relinked_data():
    """the relinked layout's measurement ({format, made, targets: {target: {switches, added, dropped, units}}}; format 1: one
    layout's switches and units); {} when none"""
    try: sig = (os.path.getmtime(RELINKED), os.path.getsize(RELINKED))
    except OSError: return {}
    with _lock:
        if _rcache['sig'] != sig:
            try: _rcache['data'] = json.load(open(RELINKED, encoding='utf-8'))
            except (OSError, ValueError): _rcache['data'] = {}
            _rcache['sig'] = sig
        return _rcache['data']


def relinked_layout(rd, target=None):
    """TARGET's measured layout in the file RD ({switches, added, dropped, units, made}): ALL's when TARGET is None or not
    measured; a format 1 file's one layout"""
    ts = (rd or {}).get('targets')
    if ts is None: return dict(rd, target='ALL') if (rd or {}).get('units') else {}
    name = target if ts.get(target) else 'ALL'              # (r1st: the layout's own name, for BUILT_ON)
    lay = ts.get(name) or {}
    return dict(lay, made=lay.get('made') or rd.get('made'), target=name)


def c_bytes(rec, keys):
    """(the unit's functions' C bytes added up with the switch KEYS on: first_order and the pairs, errors)"""
    keys = sorted(keys)
    slot, size, errors = first_order(rec, keys)
    second_order(rec, keys, slot, size)
    return sum(size.values()), errors


# (r1st, 23 Dec 2026) the defines the build sets itself from the plan (tools/decomp/codespace.py BUILT, measured as switch keys of
# their own): SNOW_GROUND, which banks_build.py set_opt_flags sets in the all-in-one (the layouts ALL and ALL_nosync) with Changing
# Weather or Select Weather on. It was in no estimate: 1ST's snow ground load (464 bytes, 508 with the read cache), X002's 12 and
# 1ST's 920-byte snow table (relinked_hole) were room, and the owner's plan + Changing Weather + the read cache was judged "fits, free
# 1,442" in 1ST, which the build refused 188 bytes short (lint13b_us, 23 Dec 2026)
BUILT_ON = {'SNOW_GROUND': {'with': ('CHANGING_WEATHER', 'SELECT_WEATHER'), 'targets': ('ALL', 'ALL_nosync')}}


def build_switches(switches, lay):
    """the switches a relinked build of the layout LAY compiles with for a plan's SWITCHES: the plan's, less those the
    build leaves out (`dropped`), with those it adds (`added`: the Campaign select, the Synchronology's split battles, the
    films' pick; codespace.py --relinked records them against the template's plan), SCENARIO_BANKS and (r1st) the BUILT_ON
    defines its plan brings in its layout; (r1st2) with the switches options.h turns on with the plan's (forced)"""
    drop = set(lay.get('dropped') or ())
    out = ({k for k in norm_keys(forced(switches), set(lay.get('switches') or ())) if k.split('=')[0] not in drop}
           | set(lay.get('added') or ()) | {BANKS_SWITCH})
    names = {k.split('=')[0] for k in out}
    out |= {b for b, r in BUILT_ON.items() if (lay.get('target') or 'ALL') in r['targets'] and names & set(r['with'])}
    return sorted(out)


# (xsfit3, 18 Dec 2026) the items' text hole a choice's layout keeps in X003: the measured one or the longest text a source disc
# gives, whichever is longer. The build keeps the text's own length (tools/decomp/banks_build.py item_text_hole: the names and
# descriptions of 12 items from the S1 disc and 6 from S2; 1,544 bytes with the translated discs, 1,600 with the original US
# Scenario 1; X003's room for it 1,696), and the layouts were measured with the fit seed's translated S1. The plan doesn't read the
# discs' text, so with the measured 1,544 the estimate was 56 bytes too generous for PC Native's build from the US S1 (xsfit2, 18
# Dec 2026: one of the four causes of its 320-byte miss). Now never too generous for the known discs; 56 bytes too careful with the
# translated S1 (Q-L1 in Work\runs\agents\2026-12-18_xsfit_handover.md: the plan could give the chosen discs' own length)
ITEM_TEXT_LONGEST = 1600


def relinked_hole(unit, rr, keys, longest=False):
    """the hole UNIT's relinked layout keeps with the build's switch KEYS (all of them, not the unit's alone): X003's items'
    text (the measured one; LONGEST: at least ITEM_TEXT_LONGEST, as a choice's layout is judged); 1ST's spell slots' RAM
    (banks_build.spell_slots_ext: SPELL_SLOTS on without the cartridge code block, the measurement's `ss_ext`); None"""
    lay = rr.get('layout') or {}
    ss, sn = lay.get('ss_ext'), lay.get('snow_tab')
    if ss is not None or sn is not None:
        # (r1st, 23 Dec 2026) and the snow ground's table (banks_build.first_hole: right below the spell slots' RAM, one
        # reservation with it when both are there), kept with SNOW_GROUND (BUILT_ON), unless a switch its record names moves it
        # out of 1ST (`unless`, as the spell slots' record has)
        names = {k.split('=')[0] for k in keys}
        a = (ss['at'], ss['bytes']) if ss is not None and ss['on'] in names and not names & set(ss['unless']) else None
        b = (sn['at'], sn['bytes']) if sn is not None and sn['on'] in names and not names & set(sn.get('unless') or ()) else None
        if a and b:
            lo, hi = min(a[0], b[0]), max(a[0] + a[1], b[0] + b[1])
            return (lo, hi - lo, 0)
        return (a or b) + (0,) if a or b else None
    if not lay.get('hole'): return None
    h = tuple(lay['hole'])
    if longest and unit == 'X003' and len(h) == 2: h = (h[0], max(h[1], ITEM_TEXT_LONGEST))
    return h


def relinked_result(unit, rr, rec, switches, lay=None):
    """unit_result's fields for a relinked module RR (its record in the layout LAY) with SWITCHES: the spare is its room less
    what it needs with the build's own switches alone (SCENARIO_BANKS and LAY's `added`); taken, what the choice adds to that.
    The verdict: the bytes against the room, then (cs7) the layout placed (placed()). (cs7) Can't be judged (fits None, the
    keys in `unknown`): a switch the unit's C tests with no sizes, on in the choice and not in the measured layout's build,
    or the other way round. (cs7) Every key in the unit record's form (norm_keys): a layout measured while a switch was
    measured as NAME, the record now NAME=1 and NAME=2 (a setting's "also" switch), compares as the same build.
    (xsfit2, 18 Dec 2026) A switch on in both with no sizes now is the same build only when the layout's measurement had
    none either (not in rr['keys']): one it measured (rr['c'] counts its bytes) whose sizes the record has since lost is
    can't judge too. The remeasures of 17 and 18 Dec ran without Work\\banks\\layer (banks_map.h): every module's
    SCENARIO_BANKS build failed, and each relinked module counted its SCENARIO_BANKS code as gone (X003 196 bytes, X002
    416): PC Native's choice with Retail debug mode was judged 308 bytes free in X003, which the build refused"""
    lay = lay or {}
    known = rec.get('switches') or {}
    rr = dict(rr, keys=norm_keys(rr['keys'], known))
    switches = norm_keys(build_switches(switches, lay), known)
    t = tested(unit)
    keys, unknown = keys_for(rec, switches, t)
    meas = set(norm_keys(lay.get('switches') or (), known) or rr['keys'])
    same = meas - set(rr['keys'])                  # (xsfit2) on in both, and no sizes in the layout's measurement either
    unknown = sorted((set(unknown) - same) | set(keys_for(rec, sorted(meas - set(switches)), t)[1]))
    base_keys = keys_for(rec, build_switches([], lay))[0]
    # (r1st) a 1ST layout measured before the snow table was recorded keeps none for it: can't judge with the snow ground on
    if unit == '1ST' and BUILT_ON and 'SNOW_GROUND' in {k.split('=')[0] for k in switches} and (rr.get('layout') or {}) \
            and 'snow_tab' not in rr['layout']:
        unknown = sorted(set(unknown) | {'SNOW_GROUND'})
    now, errors = c_bytes(rec, keys)
    base, _ = c_bytes(rec, base_keys)
    hole, hole0 = relinked_hole(unit, rr, switches, True), relinked_hole(unit, rr, lay.get('switches') or rr['keys'])   # (xsfit3: the longest text)
    room = rr['room'] + (hole0[1] if hole0 else 0) - (hole[1] if hole else 0)
    need, need0 = rr['used'] + now - rr['c'], rr['used'] + base - rr['c']
    spare, free = room - need0, room - need
    taken = max(0, need - need0)
    # (cs7) LOSS: a choice whose code, unrelaxed, doesn't fit the room (its free bytes under the measured relaxation) is laid
    # out by the relink from a scratch link's sizes and other orders (relink_modules.relink first_layout), and keeps less of
    # the relaxation (bsr for jsr) than the measured layout. Real relinks at 99a43342 (15 Dec 2026) against this estimate
    # without the loss: X013 168 bytes of its 692 lost (the retail debug mode's manifest, functions the choice doesn't
    # change), and where the relink failed, short by at least X008 80 of 260, X003 56 of 208, 1ST 118 to 150 of 604 to 648
    # (tfx1's gate set and owner set): 20 to 31 %. Such a choice is judged with RELAX_LOSS of the relaxation added to its
    # code, spread over its functions for the placement. The window is narrow: at 0.25 the owner set's X003 passes (the
    # relink fails), at 0.35 R6's seven items fail X002 (the relink fits); remeasure and recheck when the C moves
    changed = set(keys) != set(rr['keys']) or hole != hole0
    relax = rr.get('relax')
    if relax is None: relax = max(0, rr['c'] - rr['used'])
    loss = int(relax_share(unit)[0] * relax) if changed and free < relax else 0
    free -= loss
    fits_ = free >= 0 and not errors
    short = max(0, -free)
    placed_ = None
    if fits_ and rr.get('layout') and not unknown and changed:
        placed_ = placed(unit, rr, rec, keys, lay.get('made'), hole, loss)
        if placed_ and not placed_['ok']:
            fits_, short = False, placed_['short']
    fill = taken / spare if spare > 0 else (0 if not taken else 2)
    if not fits_: fill = max(fill, 1.0001)
    margin = relax_margin(rr, unit)
    # (x13r, 4 Dec 2026) TIGHT: the estimate fits, but only on the relaxation (bsr for jsr) the measured layout got. A choice
    # that changes the module's code from the measured set gets a layout of its own; when its code doesn't fit the room
    # unrelaxed, the relink lays out sizes from a scratch link and other orders, and keeps less of the relaxation (X013,
    # Retail debug mode + Enemy Levelling + Changing Weather: estimated 220 bytes free, the real relink 12 to 24 bytes of
    # slack and no layout). (cs7) The loss above is counted; tight: what is left is under RELAX_KEEP of the measured
    # relaxation (the margin), the spread of the loss seen. (Before cs7 "unrelaxed" was the packed C bytes against the room,
    # which left the islands out: 1ST's 42 KB of them)
    tight = bool(fits_ and changed and loss and free < margin)
    return {'unit': unit, 'kind': 'module', 'layout': 'relinked', 'touched': bool(set(keys) - set(base_keys) or unknown),
            'switches': sorted(set(keys) - set(base_keys)), 'unknown': unknown, 'room': room, 'spare': spare,
            'free': max(0, free), 'largest': max(0, free), 'taken': taken, 'fits': None if unknown else fits_, 'stuck': [],
            'need': short, 'fill': fill, 'errors': errors, 'tight': tight and not unknown, 'margin': margin, 'loss': loss,
            'placed': (placed_ or {}).get('why')}


RELAX_LOSS = 0.3        # (cs7) the share of the measured relaxation a choice whose code doesn't fit unrelaxed loses
RELAX_KEEP = 0.1        # (x13r; cs7 0.5 -> 0.1 with the loss counted) what is left under this share of the relaxation is tight
# (r1st, 23 Dec 2026) the shares of a module whose real relinks lose far less than RELAX_LOSS: (the loss, the tight margin).
# X002 (11,748 bytes of room: most of its calls stay within a bsr's 4 KB whatever the layout) lost 8 of its 344 bytes of
# relaxation in lint13_fitd (the owner's plan + Retail debug mode, ALL with the Synchronology: 56 free, estimated 64 before the
# loss) and about 24 in lint13b_us (+ Changing Weather and the read cache: 24 free, estimated 48 with the snow ground's 12):
# 2 to 7 %. At RELAX_LOSS (103 bytes) every choice of the owner's plan was judged 39 to 43 bytes over in ALL (PC Native's acc9c
# plan check on a9a58f42, est_cw.py on R9's measure), all of which built. 0.1 keeps 34 bytes for the loss (the most seen 24),
# 0.05 (17 bytes) the margin under which it is tight
RELAX_SHARE = {'X002': (0.1, 0.05)}


def relax_share(unit):
    """(the loss share, the tight share) of UNIT's measured relaxation (RELAX_SHARE, else RELAX_LOSS and RELAX_KEEP)"""
    return RELAX_SHARE.get(unit, (RELAX_LOSS, RELAX_KEEP))


def relax_margin(rr, unit=None):
    """the bytes a relinked module's estimate keeps free before it calls a choice tight (relinked_result): RELAX_KEEP (or
    the unit's RELAX_SHARE) of the relaxation the measured layout got. The measurement records it ('relax': unrelaxed minus
    relaxed code, from the relink's manifest, codespace.py --relinked); an older record has the packed C bytes less the bytes
    the relink used"""
    relax = rr.get('relax')
    if relax is None: relax = max(0, rr['c'] - rr['used'])
    return int(relax * relax_share(unit)[1])


# ---- (cs7, 15 Dec 2026) the relinked layout placed: relink_modules.py's layout functions run on a choice's sizes
_relinker = {}
_place_lock = threading.Lock()
SHUFFLES = 40            # relink_modules.layout_fit's seeded orders (SHUFFLE_TRIES), tried as the relink tries them


def relinker():
    """tools/decomp/relink_modules.py (its layout(), layout_fit_(), layout_backfill(), decide_jumps()), or None when the app
    doesn't run beside the sources. Loaded by path; the folders it puts first on sys.path are taken off again"""
    if 'mod' not in _relinker:
        _relinker['mod'] = None
        d = app_paths.repo_path('tools', 'decomp')
        if d and os.path.isfile(os.path.join(d, 'relink_modules.py')):
            saved = list(sys.path)
            try:
                import importlib.util
                spec = importlib.util.spec_from_file_location('sf3sync_relink_modules', os.path.join(d, 'relink_modules.py'))
                m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
                _relinker['mod'] = m
            except Exception:
                _relinker['mod'] = None
            finally:
                sys.path[:] = saved
    return _relinker['mod']


class _Module:
    """the part of relink_modules.Mod its layout functions read: base, data (its length), c ({start: {slot: end}}), marks"""
    def __init__(self, base, size, slots, keep_r0):
        self.base, self.data = base, bytes(size)
        self.c = {a: {'slot': e} for a, e in slots.items()}
        self.marks = {'KEEPR0': set(keep_r0), 'HELPER': set(), 'SAVEMAC': set()}


def relinked_sizes(rr, rec, keys):
    """({function: slot bytes}, {function: relinked bytes}) with the switch KEYS (placed())"""
    got = {}
    for name, ks in (('now', sorted(keys)), ('meas', sorted(rr['keys']))):
        sl, sz, _ = first_order(rec, ks)
        second_order(rec, ks, sl, sz)
        got[name] = (sl, sz)
    slot, now = got['now']
    meas = got['meas'][1]
    linked = {o: s for o, s in rr['layout']['map']}
    sizes = {a: (linked[a] + c - meas[a] if a in linked and a in meas else c) for a, c in now.items()}
    # the linked functions this file has no C bytes for (X039's library functions, a HELPER of 1ST or X007 the packed
    # builds don't report): their measured size, in their own slot
    for a, sz in linked.items():
        if a not in sizes and a not in meas:
            sizes[a] = sz
            slot.setdefault(a, sz)
    return slot, sizes


def placed(unit, rr, rec, keys, made=None, hole=None, extra=0):
    """{ok, short, why}: whether the relink lays out UNIT's functions with the switch KEYS (cached); None without
    relink_modules. Each function's size: its measured relinked size plus the change of its C bytes from the measured
    switches (rr['keys']) to KEYS; one the measurement didn't link (a HELPER of a switch it had off), its C bytes; one KEYS
    no longer define, gone. Its slot (what decides the files that overwrite it, and a pin's room): first_order's with KEYS.
    HOLE: the hole the layout keeps (relinked_hole); short: the bytes the functions still to place need beyond the free
    parts (0 when they would fit but the parts are too small)"""
    rm = relinker()
    if rm is None: return None
    ck = ('placed', unit, made, rr.get('used'), tuple(keys), tuple(hole or ()), extra)
    r = _cache['results'].get(ck)
    if r is not None: return r
    lay = rr['layout']
    slot, sizes = relinked_sizes(rr, rec, keys)
    if extra:                                     # (relinked_result's loss: spread over the functions by their size, even)
        total = sum(sizes.values()) or 1
        sizes = {a: sz + 2 * round(extra * sz / total / 2) for a, sz in sizes.items()}
    align = {o: al for o, al in lay.get('align') or ()}
    x = _Module(lay['base'], lay['size'], {a: a + slot[a] for a in sizes}, rec.get('keep_r0') or ())
    secs = {f'.orig.0x{a:08X}': (max(0, sz), align.get(a, 4)) for a, sz in sizes.items()}
    # (r1st) and the HELPERs other C names by address (the measurement's addr_pins): the relink pins each one it compiles, a
    # jump where its C is longer than its host's tail (1ST's s1st_snow_load)
    pins = (set(lay.get('pinned') or ()) | {p for p, k in lay.get('jumps') or ()} | set(lay.get('addr_pins') or ())) & set(sizes)
    islands = [(s, e, 'kept') for s, e in lay.get('islands') or ()]
    if hole: islands.append((hole[0], hole[0] + hole[1], 'hole (reserved, zeros)' if len(hole) > 2 else 'hole (filled by the banks step)'))
    islands.sort()
    lo, hi, hi_lay = lay['lo'], lay['hi'], lay['hi_lay']
    with _place_lock:
        rm.SOFT_PINS.clear()
        rm.FIT_STATS[0] = (0, 0)
        try:
            _arrange(rm, x, secs, pins, lo, hi, hi_lay, islands)
            r = {'ok': True, 'short': 0, 'why': None}
        except rm.RelinkError as e:
            ext = lay.get('ext')
            r, err, stats = None, e, rm.FIT_STATS[0]
            if ext:                               # (X018) its extension, taken when the region alone holds no layout
                try:
                    _arrange(rm, x, secs, pins, lo, hi, ext[1], sorted(islands + [(hi, ext[0], 'ext-gap')]))
                    r = {'ok': True, 'short': 0, 'why': None}
                except rm.RelinkError as e2:
                    err, stats = e2, rm.FIT_STATS[0]
            if r is None:
                r = {'ok': False, 'short': max(0, stats[0] - stats[1]), 'why': str(err)[:300]}
    _cache['results'][ck] = r
    return r


def _arrange(rm, x, secs, pins, lo, hi, hi_lay, islands):
    """relink_modules.relink()'s arrange(): the pins that can't keep their C become jumps (decide_jumps), then the
    original's order, else biggest first into the free parts (_fit), else under ROOM the skipped parts filled (layout_backfill,
    in order, then biggest first); RelinkError when none places every function"""
    parts = rm.hybrid.pack_parts(x.base, len(x.data))
    lab = lambda a, b: frozenset(w for s, e, w in parts if s < b and a < e)
    jumped = rm.decide_jumps(x, secs, pins, hi_lay, islands, lab)
    pins_j = pins - {a for a, r, nb in jumped.values()}
    isl_j = sorted(islands + [(a, a + r, 'jump') for a, r, nb in jumped.values()])
    near = {n: a for n, (a, r, nb) in jumped.items() if nb}
    try:
        place = rm.layout(x, secs, pins_j, lo, hi_lay, isl_j)
    except rm.RelinkError:
        try:
            place = _fit(rm, x, secs, pins_j, lo, hi_lay, isl_j)
        except rm.RelinkError:
            if hi_lay >= hi: raise
            try: place = rm.layout_backfill(x, secs, pins_j, lo, hi_lay, isl_j)
            except rm.RelinkError: place = rm.layout_backfill(x, secs, pins_j, lo, hi_lay, isl_j, by_size=True)
    if near and any(not rm.hybrid.near(a, place[n]) for n, a in near.items()):
        place = _fit(rm, x, secs, pins_j, lo, hi_lay, isl_j, near)
    return place


def _fit(rm, x, secs, pins, lo, hi, islands, near=None):
    """relink_modules.layout_fit() without its dump of a failed layout: the best fit, the overlay-specific order, the most
    constrained first, then SHUFFLES seeded orders (none when the functions need more than the free parts hold)"""
    first = None
    for mode in [False, True, 'class'] + [('shuffle', i) for i in range(1, SHUFFLES + 1)]:
        try:
            return rm.layout_fit_(x, secs, pins, lo, hi, islands, near, specific=mode)
        except rm.RelinkError as e:
            if 'finds no free part' not in str(e): raise
            if first is None: first = e
            if rm.FIT_STATS[0][0] > rm.FIT_STATS[0][1]: break
    raise first


def relinked_estimate(switches, d=None, rd=None, target=None):
    """{unit: result} of the relinked layout TARGET (relink_target; None: ALL's) with the plan's SWITCHES: the relinked
    modules (relinked_result), the EFFECT.BIN blocks and the scene files packed (unit_result); {} when there is no relinked
    measurement"""
    d = d if d is not None else data()
    rd = rd if rd is not None else relinked_data()
    lay = relinked_layout(rd, target)
    if not lay.get('units'): return {}
    out = {}
    for u in (d.get('units') or {}):
        r = relinked_unit(u, switches, d, lay)
        if r is not None: out[u] = r
    return out


def relinked_unit(u, switches, d, lay):
    """one unit's result in the relinked layout LAY (relinked_estimate); None for a unit the layout doesn't build"""
    rec = d['units'][u]
    if u in lay.get('units', {}) and 'error' not in rec: return relinked_result(u, lay['units'][u], rec, switches, lay)
    if u == '1ST': return unit_result(u, rec, sorted(set(switches) | {BANKS_SWITCH}))
    if rec.get('kind') == 'effect': return unit_result(u, rec, list(switches))
    if rec.get('kind') == 'scene': return relinked_scene(u, rec, switches)
    return None


# (r1st, 23 Dec 2026) the scene files of the discs whose every scene file is in C: a Definitive build relinks each of them
# (banks_build's scenario layer and S3's step, relink.py --all; lint13b_img, the owner's plan with the read cache: "S1: 159
# fully-C files, 159 relinked", S2 196 of 196, S3 169 of 169; the PD's are not relinked) and takes a file whose packed build
# refused (a function carrying switch code found no place: hybrid.py --pack-keep) as the relink made it ("X1BTL115.BIN,
# X1BTL124.BIN, X1OPMOV.BIN: not packable with the switches (relink builds them)"). Judged packed, such a file was over: PC
# Native's plan check on a9a58f42 (acc9c, a choice that built and booted) named S1 X1OPMOV's 0x0605E1A4 (FIX_TITLE_COLUMN)
SCENE_RELINK_DISCS = ('S1', 'S2', 'S3')


def relinked_scene(u, rec, switches):
    """a scene file's result in a relinked (Definitive) plan: scene_unit's, except that a packed refusal on a disc the
    Definitive relinks (SCENE_RELINK_DISCS: the functions that find no place, no build error) fits as the relink builds it
    (the relink lays the whole file out again and lets it grow past its end: relink.py GROW); `relinked` names those
    functions"""
    r = scene_unit(u, rec, switches)
    if r['fits'] is False and r.get('stuck') and not r.get('errors') and u.split('/')[0] in SCENE_RELINK_DISCS:
        taken = max(0, r['spare'] - r['free'])
        r = dict(r, fits=True, layout='relinked', relinked=r['stuck'], stuck=[], need=0, taken=taken,
                 fill=taken / r['spare'] if r['spare'] else (0 if not taken else 1))
    return r


def fits(unit, switches, d=None, layout=None, strict=False, target=None):
    """whether UNIT has room with SWITCHES (None: can't be judged, a switch has no sizes); LAYOUT 'relinked': as the
    Definitive builds lay it out (TARGET: relink_target's; STRICT: a tight verdict, relinked_result, counts as no room)"""
    d = d if d is not None else data()
    rec = (d.get('units') or {}).get(unit)
    if not rec or 'error' in rec: return True
    if layout == 'relinked':
        lay = relinked_layout(relinked_data(), target)
        r = relinked_unit(unit, switches, d, lay) if lay.get('units') else None
        if r is None: return True
        return r['fits'] and not (strict and r.get('tight')) if r['fits'] is not None else None
    if rec.get('kind') == 'scene': return scene_unit(unit, rec, switches)['fits']
    return unit_result(unit, rec, list(switches))['fits']


def cost(unit, keys, d=None, off_keys=()):
    """the bytes turning an item off frees in the unit, each switch measured alone (its free bytes against the build with
    none): what its switch KEYS take, and (cs7) what its OFF_KEYS (the switches it keeps off while on: the retail debug
    mode's STRIP_DEBUG) save"""
    d = d if d is not None else data()
    rec = (d.get('units') or {}).get(unit) or {}
    sw = rec.get('switches') or {}
    return (sum(max(0, rec.get('free', 0) - sw[k].get('free', 0)) for k in keys if k in sw and sw[k].get('ok'))
            + sum(max(0, sw[k].get('free', 0) - rec.get('free', 0)) for k in off_keys if k in sw and sw[k].get('ok')))


def advise(unit, fixed, optional, d=None, layout=None, strict=False, target=None):
    """what to turn off when UNIT is over-full. FIXED: the switches of what always keeps its place: Core (its bug fixes
    and its quality of life: the user, 16 Nov 2026, "QoL takes priority"), the Extensions, the template's own items;
    OPTIONAL: [(item id, [switches], [off switches])] of the optional sections' items the player chose (Gaiden, Sync,
    Characters, Packages, Mods, Tweaks), the only items ever named; an item's off switches (cs7: the retail debug mode's
    STRIP_DEBUG) come on when it is turned off. -> (kind, [item ids]):
    'fits' nothing to do; 'core' even with every optional item off it doesn't fit (the project's problem, not the
    player's); 'one' any one of the items, turned off, makes room (the largest first); 'all' these together make room;
    'unknown' (cs7) the unit can't be judged with these switches (a switch with no sizes): the items that touch it.
    LAYOUT 'relinked': judged as the Definitive builds lay the unit out (fits; TARGET: which build); STRICT: a tight verdict
    is no room"""
    d = d if d is not None else data()
    rec = (d.get('units') or {}).get(unit)
    if not rec or 'error' in rec: return 'fits', []
    optional = [(x[0], list(x[1]), list(x[2]) if len(x) > 2 else []) for x in optional]
    touches = lambda sw: bool(keys_for(rec, sw, tested(unit))[0] or keys_for(rec, sw, tested(unit))[1])
    rel = [(i, sw, off) for i, sw, off in optional if touches(sw) or touches(off)]
    def on_without(off):
        return (set(fixed) | {k for i, sw, o in optional if i not in off for k in sw}
                | {k for i, sw, o in optional if i in off for k in o})
    ok = lambda sw: fits(unit, sw, d, layout, strict, target)
    now = ok(on_without(set()))
    if now is None: return 'unknown', [i for i, sw, off in rel]
    if now: return 'fits', []
    least = ok(on_without({i for i, sw, off in optional}))
    if least is None: return 'unknown', [i for i, sw, off in rel]
    if not least: return 'core', []
    by_cost = sorted(rel, key=lambda x: (-cost(unit, keys_for(rec, x[1])[0], d, keys_for(rec, x[2])[0]), x[0]))
    one = [i for i, sw, off in by_cost if ok(on_without({i}))]
    if one: return 'one', one
    off = set()
    for i, sw, o in by_cost:                                         # the largest first
        off.add(i)
        if ok(on_without(off)): return 'all', [x[0] for x in by_cost if x[0] in off]
    return 'all', [x[0] for x in by_cost]


def _repo_sig():
    """the modified times of what the measurement's check reads (cheap): the check runs again only when one changes"""
    import glob
    root = app_paths.REPO
    files = (glob.glob(os.path.join(root, 'decomp', 'include', '*.h')) + glob.glob(os.path.join(root, 'decomp', 's3', '*.c'))
             + glob.glob(os.path.join(root, 'decomp', 's3', 'effect', '*.[ch]'))
             + glob.glob(os.path.join(root, 'decomp', '*', 'scenes', '*.c'))           # (the scene files' units, 17 Nov 2026)
             + glob.glob(os.path.join(root, 'decomp', '*', '*.c'))
             + glob.glob(os.path.join(root, 'tools', 'builder', 'catalog', '**', '*.json'), recursive=True)
             + [os.path.join(root, 'tools', 'decomp', f) for f in ('hybrid.py', 'codespace.py', 'build_modules.py', 'effects.py',
                                                                   'scenes.py', 'option_index.py')]
             + [os.path.join(root, 'tools', 'sh2', 'disasm.py'), DATA])
    return tuple((f, os.path.getmtime(f)) for f in sorted(set(files)) if os.path.isfile(f))


def stale(idx=None):
    """[unit] whose measurement is out of date (the C, a header or the build tools changed since it was measured, or the
    unit was never measured): tools/decomp/codespace.py check() on the sources beside the builder, a checkout or (15 Dec
    2026, cs7) an export: the file's measurement stamp says which units there were and what their C tested, so no git and
    (when the stamp matches) no reading of every C file is needed; [] without those sources. Also keeps the switches each
    unit's C tests now (tested()). IDX: option_index's index, or a function giving it (called only when the stamp doesn't
    match the sources)"""
    # (13 Dec 2026, the owner: the launcher said "Building" ~20 s with nothing changed) the export skipped this check: reading
    # every decomp C file took ~2 s of each fresh start's first plans. (cs7) The stamp's fast path costs a hash of the files
    # (about 0.2 s); a stale export reads the C once (option_index's cache under the work folder)
    d = app_paths.repo_path('tools', 'decomp') if app_paths.REPO else None
    if not d or not os.path.isfile(os.path.join(d, 'codespace.py')): return []
    sig = _repo_sig()
    if _cache['stale_sig'] == sig: return _cache['stale']
    try:
        if d not in sys.path: sys.path.append(d)
        import importlib.util                                # the dev tool, by path (it is codespace.py too)
        spec = importlib.util.spec_from_file_location('sf3sync_codespace_measure', os.path.join(d, 'codespace.py'))
        cs = importlib.util.module_from_spec(spec); spec.loader.exec_module(cs)
        if idx is None:
            def idx():
                import option_index
                return option_index.index(os.path.join(app_paths.WORK, 'builder', 'option_index.json') if app_paths.WORK else None)
        if hasattr(cs, 'check'):
            got = cs.check(cs.load(), idx)
            out, tests = sorted(u for u, _ in got['stale']), got['tests']
        else:                                                # (a tool from before the stamp)
            out, tests = sorted(u for u, _ in cs.out_of_date(cs.load(), idx() if callable(idx) else idx)), None
    except Exception:
        out, tests = [], None
    _cache['stale_sig'], _cache['stale'], _cache['tests'] = sig, out, tests
    return out
