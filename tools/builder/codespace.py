"""The code space estimate (16 Nov 2026; the code space bars, docs/BUILDER_GUIDE.md "The bars"). Each engine module (1ST,
the X modules, the libraries) and each EFFECT.BIN block has fixed room for its C: the packed build (hybrid.py --pack
--pack-keep) puts every function in C in its own slot or a free part of another, and refuses when a function that carries
a switch's code finds no place. data/codespace.json (tools/decomp/codespace.py measures it, the builder ships it) holds each
unit's functions in the build with no switch on and what each switch on alone changes; estimate() adds up the changes of
the switches chosen and runs hybrid.py's own placement on the sizes, so a choice is judged as the build would judge it.

How far off it can be: switches that change the same function are added up and corrected by the pair built together
(three or more on one function: the pairs' corrections only added); a function kept original is compiled again noipa in
the real build (its callers change by a few bytes). 16 Nov 2026, codespace.py --verify on nine choices (225 engine part
builds): every verdict the same, the free bytes exact but for three 4 bytes off. The real build stays the final word: the
plan names what to turn off, never turns anything off itself, and the build's own refusal is reported the same way
(recipes.py). Without the repo (no hybrid.py to place with) the verdict is the sum against the room.

    estimate(switches)            {unit: result} for every unit (see unit_result); (17 Nov 2026) the scene files whose C
                                  tests a switch the player chooses are units too, DISC/NAME (S3/X1ASPI_H): S3's packed as
                                  any unit, S1's and S2's with SCENARIO_BANKS as their base (they exist only in the
                                  scenario layer's builds, which pack them first: scene_unit)
    relinked_estimate(switches)   the same for the Definitive S1 / S2 builds' relinked layout (below; 16 Nov 2026)
    advise(unit, fixed, optional) what to turn off when a unit is over-full: the optional sections' items, never Core's
                                  (its quality of life included: "QoL takes priority", the user, 16 Nov 2026)
    stale()                       the units whose measurement is out of date (from the repo only; else [])
"""
import os, sys, json, threading

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path: sys.path.insert(0, HERE)
import app_paths

DATA = os.path.join(app_paths.APP_DIR, 'data', 'codespace.json')
JUMP = 4                        # a moved function's jump (a bra; 12 bytes when far): what its slot keeps
_lock = threading.Lock()
_cache = {'sig': None, 'data': None, 'results': {}, 'stale_sig': None, 'stale': []}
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


def keys_for(rec, switches):
    """(the measured switch keys of SWITCHES that touch the unit, the ones that touch it but weren't measured): a plan's
    switch is NAME or NAME=N, as the file's keys"""
    have = rec.get('switches') or {}
    names = {k.split('=')[0] for k in have}
    keys = sorted(k for k in switches if k in have)
    unknown = sorted(k for k in switches if k not in have and k.split('=')[0] in names)
    return keys, unknown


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


def second_order(rec, keys, slot, size):
    """the pairs' corrections (in place): two switches that change the same function were built together too (codespace.py
    --pairs); [address, slot change, C change] against first_order, a function only the pair defines [address, slot, C, 1],
    one it no longer defines [address, 0, 0, -1]"""
    pairs = rec.get('pairs') or {}
    for i, k1 in enumerate(keys):
        for k2 in keys[i + 1:]:
            for row in (pairs.get(f'{k1}|{k2}') or {}).get('funcs') or ():
                a, ds, dc = row[:3]
                tag = row[3] if len(row) > 3 else 0
                if tag == 1: slot[a], size[a] = ds, dc
                elif tag == -1: slot.pop(a, None); size.pop(a, None)
                elif a in size: slot[a] += ds; size[a] += dc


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
    keys, unknown = keys_for(rec, switches)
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
    return dict(out, fits=r['fits'], room=r['room'], spare=spare, free=r['free'], largest=r['largest'], taken=taken,
                stuck=r['stuck'], need=r['need'], fill=fill, errors=r['errors'])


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


# ---- the relinked layout (16 Nov 2026): the Definitive Standalone S1 / S2 builds (tools/decomp/banks_build.py, the
# builder's banks_run) link the X modules normally (tools/decomp/relink_modules.py): every function in C goes one after the
# other into the module's code region, which ends early where the scenario's own code and tables follow (banks_build's
# ROOM). A module has room when its functions and islands fit what is left. data/codespace_relinked.json (tools/decomp/
# codespace.py --relinked, from a real relink) holds per module that room and the bytes the relink used with its
# switches; a choice's need is that plus the change of its functions' C bytes from those switches to the choice's (this
# file's measured sizes, first_order and the pairs). SCENARIO_BANKS is on in every such build. 1ST and the EFFECT.BIN
# blocks stay packed (the image takes the packed 1ST; effects.py): the packed estimate, 1ST with SCENARIO_BANKS. Where
# off: the layout leaves a gap before an island or at an overwrite boundary that a function doesn't fit (the relink then
# tries biggest first and filling the skipped parts), so a verdict within a few dozen bytes of the edge can differ; the
# build checks for itself.
RELINKED = os.path.join(app_paths.APP_DIR, 'data', 'codespace_relinked.json')
BANKS_SWITCH = 'SCENARIO_BANKS'
_rcache = {'sig': None, 'data': None}


def relinked_data():
    """the relinked layout's measurement ({format, made, switches, units: {module: {room, used, c, keys}}}); {} when none"""
    try: sig = (os.path.getmtime(RELINKED), os.path.getsize(RELINKED))
    except OSError: return {}
    with _lock:
        if _rcache['sig'] != sig:
            try: _rcache['data'] = json.load(open(RELINKED, encoding='utf-8'))
            except (OSError, ValueError): _rcache['data'] = {}
            _rcache['sig'] = sig
        return _rcache['data']


def c_bytes(rec, keys):
    """(the unit's functions' C bytes added up with the switch KEYS on: first_order and the pairs, errors)"""
    keys = sorted(keys)
    slot, size, errors = first_order(rec, keys)
    second_order(rec, keys, slot, size)
    return sum(size.values()), errors


def relinked_result(unit, rr, rec, switches):
    """unit_result's fields for a relinked module RR (its relinked_data record) with SWITCHES (SCENARIO_BANKS added): the
    spare is its room less what it needs with SCENARIO_BANKS alone; taken, what the switches add to that"""
    switches = sorted(set(switches) | {BANKS_SWITCH})
    keys, unknown = keys_for(rec, switches)
    base_keys = keys_for(rec, [BANKS_SWITCH])[0]
    now, errors = c_bytes(rec, keys)
    base, _ = c_bytes(rec, base_keys)
    need, need0 = rr['used'] + now - rr['c'], rr['used'] + base - rr['c']
    spare, free = rr['room'] - need0, rr['room'] - need
    taken = max(0, need - need0)
    fits_ = free >= 0 and not errors
    fill = taken / spare if spare > 0 else (0 if not taken else 2)
    if not fits_: fill = max(fill, 1.0001)
    margin = relax_margin(rr)
    # (x13r, 4 Dec 2026) TIGHT: the estimate fits, but only on the relaxation (bsr for jsr) the measured layout got. A choice
    # that changes the module's code from the measured set gets a layout of its own; when its code doesn't fit the room
    # unrelaxed (now > room), the relink lays out sizes from a scratch link and other orders, and keeps less of the
    # relaxation (X013, Retail debug mode + Enemy Levelling + Changing Weather: estimated 220 bytes free, the real relink
    # 12 to 24 bytes of slack and no layout). So a choice is tight when its free bytes are under RELAX_KEEP of the measured
    # relaxation (the margin) in that case. Any number of switches, any relinked module: one test on the summed estimate
    tight = bool(fits_ and now != rr['c'] and now > rr['room'] and free < margin)
    return {'unit': unit, 'kind': 'module', 'layout': 'relinked', 'touched': bool(set(keys) - set(base_keys) or unknown),
            'switches': sorted(set(keys) - set(base_keys)), 'unknown': unknown, 'room': rr['room'], 'spare': spare,
            'free': max(0, free), 'largest': max(0, free), 'taken': taken, 'fits': fits_, 'stuck': [], 'need': max(0, -free),
            'fill': fill, 'errors': errors, 'tight': tight, 'margin': margin}


RELAX_KEEP = 0.5        # (x13r) the share of the measured relaxation a new layout is counted on to lose at most


def relax_margin(rr):
    """the bytes a relinked module's estimate keeps free before it calls a choice tight (relinked_result): RELAX_KEEP of the
    relaxation the measured layout got. The measurement records it ('relax': unrelaxed minus relaxed code, from the relink's
    manifest, codespace.py --relinked); an older record has the packed C bytes less the bytes the relink used"""
    relax = rr.get('relax')
    if relax is None: relax = max(0, rr['c'] - rr['used'])
    return int(relax * RELAX_KEEP)


def relinked_estimate(switches, d=None, rd=None):
    """{unit: result} of the relinked layout with the plan's SWITCHES: the relinked modules (relinked_result), 1ST packed
    with SCENARIO_BANKS, the EFFECT.BIN blocks packed (unit_result); {} when there is no relinked measurement"""
    d = d if d is not None else data()
    rd = rd if rd is not None else relinked_data()
    if not rd.get('units'): return {}
    out = {}
    for u in (d.get('units') or {}):
        r = relinked_unit(u, switches, d, rd)
        if r is not None: out[u] = r
    return out


def relinked_unit(u, switches, d, rd):
    """one unit's result in the relinked layout (relinked_estimate); None for a unit the layout doesn't build"""
    rec = d['units'][u]
    if u in rd.get('units', {}) and 'error' not in rec: return relinked_result(u, rd['units'][u], rec, switches)
    if u == '1ST': return unit_result(u, rec, sorted(set(switches) | {BANKS_SWITCH}))
    if rec.get('kind') == 'effect': return unit_result(u, rec, list(switches))
    if rec.get('kind') == 'scene': return scene_unit(u, rec, switches)       # (packed, then relinked where relink.py can)
    return None


def fits(unit, switches, d=None, layout=None, strict=False):
    """whether UNIT has room with SWITCHES; LAYOUT 'relinked': as the Definitive S1 / S2 builds lay it out (STRICT: a tight
    verdict, relinked_result, counts as no room)"""
    d = d if d is not None else data()
    rec = (d.get('units') or {}).get(unit)
    if not rec or 'error' in rec: return True
    if layout == 'relinked':
        rd = relinked_data()
        r = relinked_unit(unit, switches, d, rd) if rd.get('units') else None
        return True if r is None else r['fits'] and not (strict and r.get('tight'))
    if rec.get('kind') == 'scene': return scene_unit(unit, rec, switches)['fits']
    return unit_result(unit, rec, list(switches))['fits']


def cost(unit, keys, d=None):
    """the bytes the switch KEYS take in the unit, each measured alone (its free bytes against the build with none)"""
    d = d if d is not None else data()
    rec = (d.get('units') or {}).get(unit) or {}
    sw = rec.get('switches') or {}
    return sum(max(0, rec.get('free', 0) - sw[k].get('free', 0)) for k in keys if k in sw and sw[k].get('ok'))


def advise(unit, fixed, optional, d=None, layout=None, strict=False):
    """what to turn off when UNIT is over-full. FIXED: the switches of what always keeps its place: Core (its bug fixes
    and its quality of life: the user, 16 Nov 2026, "QoL takes priority"), the Extensions, the template's own items;
    OPTIONAL: [(item id, [switches])] of the optional sections' items the player chose (Gaiden, Sync, Characters,
    Packages, Mods, Tweaks), the only items ever named. -> (kind, [item ids]):
    'fits' nothing to do; 'core' the fixed switches alone don't fit (the project's problem, not the player's);
    'one' any one of the items, turned off, makes room (the largest first); 'all' these together make room.
    LAYOUT 'relinked': judged as the Definitive S1 / S2 builds lay the unit out (fits); STRICT: a tight verdict is no room"""
    d = d if d is not None else data()
    rec = (d.get('units') or {}).get(unit)
    if not rec or 'error' in rec: return 'fits', []
    touches = lambda sw: bool(keys_for(rec, sw)[0] or keys_for(rec, sw)[1])
    rel = [(i, sw) for i, sw in optional if touches(sw)]
    def on_without(off):
        return set(fixed) | {k for i, sw in optional if i not in off for k in sw}
    ok = lambda sw: fits(unit, sw, d, layout, strict)
    if ok(on_without(set())): return 'fits', []
    if not ok(set(fixed)): return 'core', []
    by_cost = sorted(rel, key=lambda x: (-cost(unit, keys_for(rec, x[1])[0], d), x[0]))
    one = [i for i, sw in by_cost if ok(on_without({i}))]
    if one: return 'one', one
    off = set()
    for i, sw in by_cost:                                            # the largest first
        off.add(i)
        if ok(on_without(off)): return 'all', [x[0] for x in by_cost if x[0] in off]
    return 'all', [x[0] for x in by_cost]


def _repo_sig():
    """the modified times of what the measurement reads (cheap): the stale check runs again only when one changes"""
    import glob
    root = app_paths.REPO
    files = (glob.glob(os.path.join(root, 'decomp', 'include', '*.h')) + glob.glob(os.path.join(root, 'decomp', 's3', '*.c'))
             + glob.glob(os.path.join(root, 'decomp', 's3', 'effect', '*.[ch]'))
             + glob.glob(os.path.join(root, 'decomp', '*', 'scenes', '*.c'))           # (the scene files' units, 17 Nov 2026)
             + [os.path.join(root, 'tools', 'decomp', f) for f in ('hybrid.py', 'codespace.py', 'build_modules.py', 'effects.py', 'scenes.py')]
             + [os.path.join(root, 'tools', 'sh2', 'disasm.py'), DATA])
    return tuple((f, os.path.getmtime(f)) for f in sorted(files) if os.path.isfile(f))


def stale(idx=None):
    """[unit] whose measurement is out of date (the C, a header or the build tools changed since it was measured), from the
    repo only (tools/decomp/codespace.py out_of_date); [] without the repo. IDX: option_index's index, or a function giving
    it (called only when a file changed since the last check)"""
    # (13 Dec 2026, the owner: the launcher said "Building" ~20 s with nothing changed) an export (the PC setup's sf3sync_src:
    # decomp/ but no git checkout) ships its measurement: nothing to measure again, and reading every decomp C file took ~2 s of
    # each fresh start's first plans (both of the page's, at once)
    if not app_paths.REPO or not os.path.exists(os.path.join(app_paths.REPO, '.git')): return []
    sig = _repo_sig()
    if _cache['stale_sig'] == sig: return _cache['stale']
    try:
        d = app_paths.repo_path('tools', 'decomp')
        if d not in sys.path: sys.path.append(d)
        import importlib.util                                # the dev tool, by path (it is codespace.py too)
        spec = importlib.util.spec_from_file_location('sf3sync_codespace_measure', os.path.join(d, 'codespace.py'))
        cs = importlib.util.module_from_spec(spec); spec.loader.exec_module(cs)
        if callable(idx): idx = idx()
        if idx is None:
            import option_index
            idx = option_index.index(os.path.join(app_paths.WORK, 'builder', 'option_index.json') if app_paths.WORK else None)
        out = sorted(u for u, _ in cs.out_of_date(cs.load(), idx))
    except Exception:
        out = []
    _cache['stale_sig'], _cache['stale'] = sig, out
    return out
