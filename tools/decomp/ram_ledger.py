"""The work RAM ledger (ledg1, 10 Dec 2026): what each catalog item costs the game modules' code, for the owner's room-priority review.

    python -I tools/decomp/ram_ledger.py measure --fit DIR [--jobs 2] [--out FILE.json] [ITEM ...]
    python -I tools/decomp/ram_ledger.py book --measure FILE.json --fit-rdm DIR --fit-dev DIR [--fit-plain DIR] [--xlsx FILE]
    python -I tools/decomp/ram_ledger.py check --measure FILE.json --fit-rdm DIR        the sum against the packer (two modules)

What it measures. The base is the Definitive's switch set (fitcheck.plan_switches('definitive', ['retail-debug-mode']): the template's
defaults and the retail debug mode, as the fit checks in the rules run it). For each catalog item with switches (the user's own items,
Work/builder/mods, are not in it) the plan is made twice through the builder's own make_plan: the base ids, and the base ids with the
item toggled (on: with the items it requires that are off; off: the item removed); the switches whose value differs are the item's. A
switch the item names that the plan leaves at 0 (a setting_switches value that is 0 by default) is added at its highest value. The C
units that test a switch are option_index.index()'s: decomp/s3/x<nn>.c and 1st.c, with the part files and header macros followed. Each
such unit is compiled twice with hybrid.py's own compiler and flags (sh2eb-elf-gcc 14.2, hybrid.CFLAGS) plus the build's switch flags
(the fit check's cflags.txt, the base) and the item's change; the item's cost in that module is the change in the bytes of every
allocated section of the object file (the ORIG() sections: .text and .rodata hold nothing outside them, hybrid.py refuses stray
sections). Nothing is linked or packed: an object's size is the module's C before the packer places it, so the sum is an estimate (the
check subcommand says how far off).

Per item the book also marks: the tier (its catalog folder; TIERS), whether it needs the cartridge (its own cart_only / switches in
catalog.CART_USER_SWITCHES, or the plan's needs_cart, or a switch options.h turns CART_CODE on for), and whether its code runs every
frame (FRAME_UNITS: drawing, VBlank and per-frame callbacks; a best effort, "likely" from the module and the sites' function names,
"checked" for the few read by hand in CHECKED).
Output on P: (never C:): the work files in D:/SF3Sync/runs/ledg1 while a run needs them, the ledger in Work/incoming/ram_ledger_<date>.
"""
import os, re, sys, json, time, argparse, subprocess, threading, tempfile, shutil
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
for p in (os.path.join(ROOT, 'tools', 'builder'), HERE, os.path.join(ROOT, 'emu')):
    if p not in sys.path: sys.path.insert(0, p)
import app_paths
import hybrid, option_index

TEMPLATE, ENABLE = 'definitive', ['retail-debug-mode']
DEV_SET = {'RAMCART_CACHE', 'CART_CODE', 'CART_CODE_TEST', 'SPECIALS_CART', 'EXTENDED_SPELLS', 'SKILL_TREE'}    # the developer cartridge set
SRC = os.path.join(ROOT, 'decomp', 's3')
INC = os.path.join(ROOT, 'decomp', 'include')

# the owner's priority (10 Dec 2026): 1 System, Unification and Sync; 2 Core QoL; 3 Tweaks, Packages and Mods (cartridge-only when a
# module runs out of room). Bug fixes, Port fixes and Framework rank 1 (RP1 answered 10 Dec); Core Menu ranks 2 (still the assumption).
# folder -> (tier, basis): "named" = the owner's own words, "assumed" = the brief's assumption (RP1), "guess" = not named by anyone
TIERS = {
    'core/unification': (1, 'named'), 'sync': (1, 'named'),
    # RP1 (answered 10 Dec): Framework ranks with System (1), Port fixes go into Unification (1), Bug fixes rank 1
    'core/bug-fixes': (1, 'named'), 'core/port-fixes': (1, 'named'), 'core/framework': (1, 'named'),
    'core/extensions': (1, 'guess'),
    'core/quality-of-life': (2, 'named'), 'core/menu': (2, 'assumed'),
    'core/films': (2, 'guess'), 'core/campaigns': (2, 'guess'), 'core/translation': (2, 'guess'),
    'tweaks': (3, 'named'), 'packages': (3, 'named'), 'mods': (3, 'named'),
    'characters': (3, 'guess'), 'gaiden': (3, 'guess'),
}


def tier_of(folder):
    for k in sorted(TIERS, key=len, reverse=True):
        if folder == k or folder.startswith(k + '/'): return TIERS[k]
    return (0, 'none')


# per-frame code. The units whose code is in the drawing / VBlank / per-frame callback paths as a whole (their sites sit in loops
# the game runs every frame), and the modules that are battle-turn or menu code only. Best effort: "likely" unless CHECKED names it.
FRAME_MODULES = {
    'X014': 'battle and combat drawing', 'X013': 'the battle engine (a frame at a time while a battle runs)',
    'X002': 'the main loop and the town / map drawing', '1ST': 'the system code: VBlank, drawing, sound drivers',
    'X009': 'the sound library (called each frame)', 'X039': 'the voice library (called each frame)',
    'X001': 'the title / map frame loop',
}
CHECKED = {}          # item id -> ('yes'|'no', why): read by hand; nothing yet (all marks are "likely")


# ---------------------------------------------------------------- the catalog and the plans

def env():
    import server, catalog, wording
    return server, catalog, wording, server.get_catalog(), app_paths.load_settings()


def plan_of(server, cat, settings, ids):
    return server.make_plan({'template': TEMPLATE, 'enabled': sorted(ids), 'disabled': []}, settings)


def sw_dict(names):
    d = {}
    for n in names:
        k, _, v = n.partition('=')
        d[k] = v or '1'
    return d


def req_closure(cat, x, have):
    out, todo = [], [x]
    while todo:
        i = todo.pop()
        if i in out or i in have or i not in cat.items: continue
        out.append(i)
        todo += list(cat.items[i].get('requires') or [])
    return out


def folder_of(m):
    d = m['_dir'].replace('\\', '/')
    return d.split('/catalog/', 1)[1] if '/catalog/' in d else None


def declared(m):
    """{switch: value} the item names: its switches at 1, its setting_switches' switch and "also" switches at the highest value"""
    out = {s: '1' for s in m.get('switches') or []}
    for spec in (m.get('setting_switches') or {}).values():
        for sw in [spec] + list(spec.get('also') or []):
            vals = [int(v) for v in (sw.get('values') or {}).values() if isinstance(v, int)]
            if sw.get('switch') and vals and max(vals) > 0 and not sw.get('seed') and not spec.get('seed'):
                out.setdefault(sw['switch'], str(max(vals)))
            elif sw.get('switch') and spec.get('seed'): out.setdefault(sw['switch'], '1')
    return out


def item_plans(only=()):
    """[{id, folder, tier, basis, base_sw, sw2, on_in_base, cart_now, cart_with, ...}] for every item that changes a switch"""
    server, catalog, wording, cat, settings = env()
    t = cat.items[TEMPLATE]
    base = set(catalog.default_on(cat, t)) | set(ENABLE)
    bp = plan_of(server, cat, settings, base)
    base_sw = sw_dict(bp['switches'])
    rows = []
    for iid, m in sorted(cat.items.items()):
        if m['kind'] != 'mod' or m.get('_user') or (only and iid not in only): continue
        folder = folder_of(m)
        if folder is None: continue
        decl = declared(m)
        on_base = iid in base
        if on_base:
            ids2 = base - {iid}
        else:
            ids2 = base | set(req_closure(cat, iid, base)) | {iid}
        if on_base:
            # the plan keeps locked / default items on whatever is asked, so the item's off state is the base without its own switches
            # (those no other item on in the base also names)
            mine = set(decl) | set(m.get('switches') or [])
            others = set()
            for j in base - {iid}:
                others |= set(declared(cat.items[j])) | set(cat.items[j].get('switches') or [])
            sw2 = {k: v for k, v in base_sw.items() if k not in mine or k in others}
            p2 = bp
        else:
            p2 = plan_of(server, cat, settings, ids2)
            sw2 = sw_dict(p2['switches'])
        if not on_base:
            for k, v in decl.items(): sw2.setdefault(k, v)              # the item's own switch the plan left out (unavailable here, or 0)
        changed = {k for k in set(base_sw) | set(sw2) if base_sw.get(k) != sw2.get(k)}
        if not changed and not decl: continue
        tier, basis = tier_of(folder)
        rows.append(dict(id=iid, folder=folder, tier=tier, basis=basis, section=m.get('section'), name=wording.t(f'item.{iid}.name'),
                         on_in_base=on_base, base_sw=base_sw, sw2=sw2, changed=sorted(changed),
                         with_ids=sorted(set(ids2) - base) if not on_base else [],
                         not_in_plan=(not on_base and iid not in (p2.get('on') or [])),
                         cart_only=bool(m.get('cart_only')), declared=sorted(decl),
                         cart_base=bool(bp.get('needs_cart')), cart_plan=bool(p2.get('needs_cart'))))
    return rows, base_sw


def cart_turn_on():
    """the switches options.h turns CART_CODE on for ('#if OPT_X && !OPT_CART_CODE' blocks)"""
    txt = open(os.path.join(INC, 'options.h'), encoding='utf-8').read()
    out = set()
    for m in re.finditer(r'^#if\s+(.*?)&&\s*!\s*OPT_CART_CODE\b', txt, re.M):
        out |= set(re.findall(r'OPT_([A-Z0-9_]+)', m.group(1)))
    return out - {'CART_CODE'}


def units_of(idx, names):
    u = set()
    for n in names:
        u |= set((idx.get(n) or {}).get('modules') or [])
    return sorted(u)


def other_units(idx, names):
    """the scene files / effect blocks / other C files that test the switches: not game-module code, listed in the notes"""
    o = set()
    for n in names:
        e = idx.get(n) or {}
        for d, l in (e.get('scenes') or {}).items(): o |= {f'{d}/{x}' for x in l}
        o |= set(e.get('effects') or []) | set(e.get('other') or [])
    return sorted(o)


# ---------------------------------------------------------------- compiling

def read_cflags(path):
    return open(path, encoding='utf-8').read().split()


def flags_with(base_flags, sw_base, sw2):
    """the base flag list with the item's change: a switch off (in the base, not in sw2) leaves its -DOPT_ flag out (options.h's
    default is 0); a changed or new one is set"""
    fl = list(base_flags)
    for k in set(sw_base) | set(sw2):
        if sw_base.get(k) == sw2.get(k): continue
        fl = [f for f in fl if not f.startswith(f'-DOPT_{k}=')]
        if k in sw2: fl.append(f'-DOPT_{k}={sw2[k]}')
    return fl


def sections(obj_text):
    """{name: size} of the allocated sections of `objdump -h` output (the ORIG sections; .bss, comments and notes are not code)"""
    out = {}
    lines = obj_text.splitlines()
    for i, ln in enumerate(lines):
        m = re.match(r'^\s*\d+\s+(\S+)\s+([0-9a-f]{8})\s', ln)
        if m and i + 1 < len(lines) and 'ALLOC' in lines[i + 1] and 'LOAD' in lines[i + 1]:
            out[m.group(1)] = int(m.group(2), 16)
    return out


class Compiler:
    def __init__(self, cpath, work):
        self.cpath, self.work = cpath, work
        self.cache = {}
        self.lock = threading.Lock()
        self.n = 0

    def run(self, unit, flags):
        key = (unit, tuple(sorted(flags)))
        with self.lock:
            if key in self.cache: return self.cache[key]
        c = os.path.join(SRC, unit.lower() + '.c')
        with self.lock:
            self.n += 1; k = self.n
        obj = os.path.join(self.work, f'{unit}_{k}.o')
        e = dict(os.environ, TMP=self.work, TEMP=self.work, CPATH=self.cpath,
                 PATH=os.pathsep.join([hybrid.TC, os.path.join(hybrid.TC, '..', '..', 'msys2', 'usr', 'bin'), os.environ.get('PATH', '')]))
        e.pop('HYBRID_EXTRA_CFLAGS', None)
        cmd = [hybrid.tool('gcc'), *hybrid.CFLAGS, *flags, '-I', INC, '-I', SRC, '-c', c, '-o', obj]
        r = subprocess.run(cmd, capture_output=True, text=True, env=e)
        if r.returncode:
            res = {'error': (r.stderr or r.stdout).strip()[-400:]}
        else:
            h = subprocess.run([hybrid.tool('objdump'), '-h', obj], capture_output=True, text=True, env=e).stdout
            sec = sections(h)
            res = {'bytes': sum(sec.values()), 'sections': len(sec), 'secs': sec}
            os.remove(obj)
        with self.lock: self.cache[key] = res
        return res


def cmd_measure(a):
    rows, base_sw = item_plans(set(a.items))
    idx = option_index.index()
    # the base flags: the plan's switches as -DOPT_ flags, plus what the build derives and the plan does not hold (the scenario layer's
    # flag, the film and cartridge file ids, campaign select ...) from a fit check's cflags.txt (a.fit: its ALL/on folder, any run:
    # those do not depend on the item toggled); the developer cartridge set's own switches are not taken from it
    ref = read_cflags(os.path.join(a.fit, 'banks', 'new_opt', 'relinked', 'cflags.txt'))
    base_flags = [f'-DOPT_{k}={v}' for k, v in sorted(base_sw.items())]
    for f in ref:
        m = re.match(r'-DOPT_([A-Z0-9_]+)=', f)
        if m and m.group(1) in DEV_SET | {'DEBUG_HOTKEYS'}: continue
        if f not in base_flags and (not m or m.group(1) not in base_sw): base_flags.append(f)
    miss = [k for k, v in base_sw.items() if f'-DOPT_{k}={v}' not in base_flags]
    if '-DOPT_SCENARIO_BANKS=1' not in base_flags: sys.exit(f'{a.fit}: no -DOPT_SCENARIO_BANKS=1 in its cflags.txt')
    gen = os.path.join(a.work, 'gen')
    os.makedirs(gen, exist_ok=True)
    cpath = os.pathsep.join([os.path.join(a.fit, 'banks', 'layer'), gen])
    if a.gen_from:
        for f in os.listdir(a.gen_from): shutil.copy2(os.path.join(a.gen_from, f), gen)
    else:
        import fitcheck
        names = list(base_sw) + ['PD_FRIENDSHIP_RATES', 'WEAPON_COLOURS', 'RESTORED_FRIENDSHIPS']
        cp, err = fitcheck.gen_headers(names, a.work)
        if err: sys.exit(err)
        if cp: cpath = os.pathsep.join([cpath, cp])
    comp = Compiler(cpath, a.work)
    cart_on = cart_turn_on()
    jobs = []                                       # (unit, flags, tag)
    plan = []
    for r in rows:
        names = [k for k in r['changed']] + [k for k in r['declared']]
        us = units_of(idx, names)
        r['units'] = us
        r['other'] = other_units(idx, names)
        r['cart_by_switch'] = bool(set(names) & (cart_on | {'CART_CODE', 'CART_CODE_TEST', 'SPECIALS_CART', 'BANK_DIR_ON_CART'}))
        if not us: continue
        for u in us:
            plan.append((r['id'], u))
    units = sorted({u for _, u in plan})
    print(f'{len(rows)} items with switches, {len(plan)} item/unit builds + {len(units)} base builds, {len(miss)} base switches not in the fit flags {miss[:5]}', flush=True)
    t0 = time.time()
    base_res = {}
    with ThreadPoolExecutor(a.jobs) as ex:
        for u, res in zip(units, ex.map(lambda u: comp.run(u, base_flags), units)): base_res[u] = res
        print(f'base builds {time.time() - t0:.0f} s', flush=True)
        byid = {r['id']: r for r in rows}
        def one(p):
            iid, u = p
            r = byid[iid]
            return comp.run(u, flags_with(base_flags, r['base_sw'], r['sw2']))
        results = list(ex.map(one, plan))
    for r in rows: r['bytes'] = {}; r['errors'] = {}
    for (iid, u), res in zip(plan, results):
        r, b = byid[iid], base_res[u]
        if 'error' in res or 'error' in b: r['errors'][u] = (res.get('error') or b.get('error'))[-200:]
        else:
            # an item that is on in the base is measured as its removal: the cost is what the base has more
            r['bytes'][u] = (b['bytes'] - res['bytes']) if r['on_in_base'] else (res['bytes'] - b['bytes'])
    out = dict(made=time.strftime('%Y-%m-%d %H:%M'), base_units={u: v.get('bytes') for u, v in base_res.items()},
               compiles=comp.n, secs=round(time.time() - t0), items=rows, base_missing=miss, base_flags=base_flags,
               cart_turn_on=sorted(cart_on), cpath=cpath)
    json.dump(out, open(a.out, 'w', encoding='utf-8'), indent=1)
    bad = sum(len(r['errors']) for r in rows)
    print(f'{comp.n} compiles in {time.time() - t0:.0f} s, {bad} item/unit builds failed -> {a.out}')


# ---------------------------------------------------------------- shared code and cartridge stubs (extend)

STUB_BYTES = 40      # estimate: a CART_CALL site = the CART_CODE_READY() test (cartridge ID byte and magic), the table read and the call


def cooccur():
    """{frozenset({A, B})} of switches that one #if / #elif condition joins with || (code that either one needs: it stays while either is
    on); decomp/s3/*.c and decomp/include/*.h, comments stripped"""
    pairs = set()
    files = [os.path.join(SRC, f) for f in os.listdir(SRC) if f.endswith(('.c', '.h'))] + \
            [os.path.join(INC, f) for f in os.listdir(INC) if f.endswith('.h')]
    for f in files:
        txt = option_index.COMMENT_RE.sub(' ', open(f, encoding='utf-8', errors='replace').read())
        txt = re.sub(r'\\\n', ' ', txt)
        for ln in txt.split('\n'):
            m = re.match(r'\s*#\s*(?:el)?if\b(.*)', ln)
            if not m or '||' not in m.group(1): continue
            ops = [set(option_index.OPT_RE.findall(re.sub(r'OPT\(\s*([A-Z0-9_]+)\s*\)', r'OPT_\1', o))) for o in m.group(1).split('||')]
            for i, x in enumerate(ops):
                for y in ops[i + 1:]:
                    for a_ in x:
                        for b_ in y:
                            if a_ != b_: pairs.add(frozenset((a_, b_)))
    return pairs


def changed_funcs(b, r):
    """how many functions (ORIG sections) differ in size, or are new / gone, between two builds"""
    sb, sr = b.get('secs') or {}, r.get('secs') or {}
    return sum(1 for k in set(sb) | set(sr) if sb.get(k) != sr.get(k))


def cmd_extend(a):
    """adds to measure.json, for the tier 3 items: the higher-tier items whose code they share (the same switch, or switches joined by || in
    one condition) with the bytes the item adds on top of them, and, for the items that need the cartridge already, the functions it
    changes (a stub each, STUB_BYTES)"""
    d = json.load(open(a.measure, encoding='utf-8'))
    server, catalog, wording, cat, settings = env()
    meta = {}
    for iid, m in cat.items.items():
        f = folder_of(m) if m['kind'] == 'mod' and not m.get('_user') else None
        if f: meta[iid] = (tier_of(f)[0], wording.t(f'item.{iid}.name'))
    items = {r['id']: r for r in d['items']}
    names = {i: set(r['changed']) | set(r['declared']) for i, r in items.items()}
    co = cooccur()
    base_sw = next(iter(items.values()))['base_sw']
    base_flags = d['base_flags']
    gen = os.path.join(a.work, 'gen'); os.makedirs(gen, exist_ok=True)
    import fitcheck
    cp, err = fitcheck.gen_headers(list(base_sw) + ['PD_FRIENDSHIP_RATES', 'WEAPON_COLOURS', 'RESTORED_FRIENDSHIPS'], a.work)
    if err: sys.exit(err)
    comp = Compiler(os.pathsep.join([d['cpath'].split(os.pathsep)[0], gen] + ([cp] if cp else [])), a.work)
    todo = []                                         # (item, unit, flags before, flags after, key)
    for r in d['items']:
        r['shared'], r['bytes_incr'], r['funcs'] = [], {}, {}
        if r['tier'] != 3 or not r['bytes'] or r['on_in_base']: continue
        mine = names[r['id']]
        hi = {}
        for b, nb in names.items():
            if b == r['id'] or meta.get(b, (9,))[0] >= 3: continue
            if mine & nb or any(frozenset((x, y)) in co for x in mine for y in nb): hi[b] = (meta[b][0], meta[b][1])
        r['shared'] = [dict(id=b, tier=t, name=n) for b, (t, n) in sorted(hi.items())]
        cart = r['cart_only'] or r['cart_by_switch'] or r['cart_plan']
        if not hi and not cart: continue
        sw0 = dict(base_sw)                           # the base with the higher-tier items on (those not on in it already)
        for b in hi:
            if items[b]['on_in_base']: continue
            for k in items[b]['changed']:
                if k in items[b]['sw2']: sw0[k] = items[b]['sw2'][k]
                else: sw0.pop(k, None)
        sw1 = dict(sw0)
        for k in r['changed']:
            if k in r['sw2']: sw1[k] = r['sw2'][k]
            else: sw1.pop(k, None)
        for k in r['declared']: sw1.setdefault(k, r['sw2'].get(k, '1'))
        for u in r['bytes']:
            todo.append((r['id'], u, flags_with(base_flags, base_sw, sw0), flags_with(base_flags, base_sw, sw1)))
    print(f'{len(todo)} extra build pairs', flush=True)
    t0 = time.time()
    with ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(lambda t: (comp.run(t[1], t[2]), comp.run(t[1], t[3])), todo))
    byid = {r['id']: r for r in d['items']}
    for (iid, u, _, _), (b, x) in zip(todo, res):
        r = byid[iid]
        if 'bytes' not in b or 'bytes' not in x: r['errors'][u] = 'extend build failed'; continue
        r['bytes_incr'][u] = x['bytes'] - b['bytes']
        r['funcs'][u] = changed_funcs(b, x)
    d['extended'] = time.strftime('%Y-%m-%d %H:%M')
    json.dump(d, open(a.measure, 'w', encoding='utf-8'), indent=1)
    print(f'{comp.n} compiles in {time.time() - t0:.0f} s -> {a.measure}')


# ---------------------------------------------------------------- the book

def spare_table(fit):
    """{target: {module: spare bytes}} from a fitcheck output folder (DIR/<target>/on/banks/new_opt/relinked/manifest.json), the
    same spare the fit check prints (fitcheck.report: free less the reserved room, plus an unused extension)"""
    import relink_modules
    out = {}
    for tgt in ('ALL', 'S1', 'S2'):
        mf = os.path.join(fit, tgt, 'on', 'banks', 'new_opt', 'relinked', 'manifest.json')
        if not os.path.isfile(mf): continue
        man = json.load(open(mf))
        exts = relink_modules.EXT
        spare = lambda m: m['free'] - m.get('room', 0) + (0 if m.get('ext') or m['module'] not in exts else exts[m['module']][1] - exts[m['module']][0])
        out[tgt] = {m['module']: spare(m) for m in man}
    return out


def module_roles():
    """{module: a few words} from docs/MODULES.md's role table (the first clause of each role, rows naming several modules each)"""
    out = {}
    for ln in open(os.path.join(ROOT, 'docs', 'MODULES.md'), encoding='utf-8'):
        m = re.match(r'^\|\s*((?:X\d+|1ST)(?:,\s*(?:X\d+|1ST))*)\s*\|\s*(.*?)\s*\|', ln)
        if not m: continue
        role = re.split(r'[.;(:]', m.group(2).replace('**', ''), maxsplit=1)[0].strip()
        for k in re.split(r',\s*', m.group(1)): out[k] = role[:90]
    return out


def frame_mark(r):
    if r['id'] in CHECKED: return CHECKED[r['id']][0] + ' (checked)', CHECKED[r['id']][1]
    hit = [u for u in r['units'] if u in FRAME_MODULES]
    if hit: return 'likely', 'code in ' + '; '.join(f'{FRAME_MODULES[u]}' for u in hit)
    return 'likely not', 'only menu, town or battle-turn code'


def cmd_book(a):
    from openpyxl import Workbook
    from openpyxl.styles import Font, PatternFill, Alignment
    from openpyxl.utils import get_column_letter
    d = json.load(open(a.measure, encoding='utf-8'))
    roles = module_roles()
    fits = {k: (spare_table(v) if v and os.path.isdir(v) else {}) for k, v in (('plain', a.fit_plain), ('rdm', a.fit_rdm), ('dev', a.fit_dev))}
    mods = sorted({m for t in fits.values() for tg in t.values() for m in tg} | set(d['base_units']))
    def tight(fit):                                 # the least spare over the scenarios built
        return {m: min((tg[m] for tg in fit.values() if m in tg), default=None) for m in mods}
    tp = tight(fits['plain'] or fits['rdm'])
    td = tight(fits['dev'])
    dev_all = {m: fits['dev'].get('ALL', {}).get(m) for m in mods}
    plain_all = {m: (fits['plain'] or fits['rdm']).get('ALL', {}).get(m) for m in mods}
    LIMIT = 512
    wb = Workbook()
    bold = Font(bold=True)
    hi = PatternFill('solid', fgColor='FFE08A')
    def head(ws, cols):
        ws.append(cols)
        for c in ws[1]: c.font = bold; c.alignment = Alignment(wrap_text=True, vertical='top')
        ws.freeze_panes = 'A2'
    # ---- Read me
    ws = wb.active; ws.title = 'Read me'
    for ln in [
        'Work RAM ledger for the mod priority review (' + d['made'] + ').',
        'Your order: 1 System, Unification and Sync; 2 Core quality of life; 3 Tweaks, Packages and Mods, which go cartridge-only when a module runs out of room.',
        'RP1 is answered: Framework ranks with System (1), Port fixes go into Unification (1), Bug fixes rank 1; Core Menu stays 2 (assumed). The "basis" column says where each tier comes from (named = your words, assumed = an assumption, guess = nobody named it).',
        'Modules sheet: the spare room in each game module, in bytes, with the Definitive defaults and with the Definitive defaults plus the developer cartridge set.',
        'Items sheet: what turning each item on costs each module, in bytes of its code, measured by compiling the module with and without the item (nothing linked or packed, so it is an estimate; the check against the packer is in the hand-over). Items already on in the Definitive are measured as what removing them saves.',
        'Highlighted rows: tier 3 items that use room in a module with under ' + str(LIMIT) + ' bytes spare, in two grades. 1st: the item already needs the cartridge, so moving its code to the cartridge code block costs no player anything (a player without the cartridge never gets it). 2nd: other tier 3 items. Moving frees the item\'s bytes in the module less the call stub left behind.',
        'A switch set by a tier 1 or 2 item as well (the same switch, or switches one #if joins with ||) keeps that code resident: only what the tier 3 item adds on top of those items counts (the Shared with column names them).',
        'Cartridge sheet: how much of the cartridge code block is used today and what moving the highlighted items would add (an upper bound). Stub cost is an estimate of about ' + str(STUB_BYTES) + ' bytes for each function that changes (the cartridge test, the table read and the call), given where the functions are counted.',
        'An item that needs other items off by default is measured together with them (named in its notes), so their cost is counted in its row too.',
        'Spare bytes come from the fit checks: Definitive defaults ' + str(a.fit_plain) + ', developer cartridge set ' + str(a.fit_dev) + '.',
        'Scene files and effect blocks load into other memory than the module room; they are named in the notes, not counted.',
    ]: ws.append([ln])
    ws.column_dimensions['A'].width = 160
    # ---- Modules
    ws = wb.create_sheet('Modules')
    head(ws, ['Module', 'What it does', 'Spare bytes, Definitive defaults (all-in-one)', 'Spare, Definitive defaults (tightest scenario)',
              'Spare, + developer cartridge set (all-in-one)', 'Spare, + developer cartridge set (tightest scenario)', 'Under %d spare?' % LIMIT])
    for m in sorted(mods, key=lambda x: (tp[x] if tp[x] is not None else 10**9)):
        ws.append([m, roles.get(m, ''), plain_all[m], tp[m], dev_all[m], td[m], 'yes' if (tp[m] is not None and tp[m] < LIMIT) else ''])
        if tp[m] is not None and tp[m] < LIMIT:
            for c in ws[ws.max_row]: c.fill = hi
    for i, w in enumerate((9, 70, 18, 18, 18, 18, 12), 1): ws.column_dimensions[get_column_letter(i)].width = w
    # ---- Items
    rows = [r for r in d['items'] if r['bytes'] or r['other'] or r['units']]
    cols = sorted({u for r in rows for u in r['bytes']})
    def eff(r):
        """the bytes moving the item frees per module: what it adds on top of the higher-tier items it shares code with (extend), else all"""
        hi_shared = [x for x in r.get('shared') or [] if x['tier'] <= 2]
        return {u: (r['bytes_incr'].get(u, v) if hi_shared else v) for u, v in r['bytes'].items()}
    for r in rows:
        r['total'] = sum(v for v in r['bytes'].values())
    rows.sort(key=lambda r: (r['tier'], -r['total'], r['name']))
    G1, G2 = '1st: already needs the cartridge', '2nd: other tier 3'
    ws = wb.create_sheet('Items')
    head(ws, ['Tier', 'Tier basis', 'Section', 'Item', 'On by default in the Definitive', 'Needs the cartridge already']
             + [f'{c} bytes' for c in cols] + ['Total bytes', 'Runs every frame', 'Shared with', 'Stub cost if moved (estimate)', 'Net freed in tight modules',
                                                'First to move', 'Why / notes'])
    first = {}
    for r in rows:
        sec = (r['section'] or '') + ' > ' + r['folder'].split('/')[-1].replace('-', ' ')
        cart = r['cart_only'] or r['cart_by_switch'] or r['cart_plan']
        fm, why = frame_mark(r)
        notes = []
        if r['with_ids']: notes.append('measured with: ' + ', '.join(r['with_ids']))
        if r['not_in_plan']: notes.append('not available in the Definitive: measured by forcing its switches on')
        if r['other'] and not r['bytes']: notes.append('code only in scene files / effect blocks: ' + ', '.join(r['other'][:6]))
        elif r['other']: notes.append('also in scene files / other: ' + ', '.join(r['other'][:4]) + (' ...' if len(r['other']) > 4 else ''))
        if r['errors']: notes.append('did not measure in: ' + ', '.join(r['errors']))
        if r['on_in_base']: notes.append('on in the Definitive: bytes are what removing it saves')
        e = eff(r)
        sh = r.get('shared') or []
        shared = '; '.join(f"{x['name']} (tier {x['tier']})" for x in sh)
        if any(x['tier'] <= 2 for x in sh):
            notes.append('code shared with a tier 1 or 2 item stays: only what this item adds on top (' + ', '.join(f'{u} {v}' for u, v in e.items() if v) + ') counts')
        tightmods = [u for u, v in e.items() if v > 0 and tp.get(u) is not None and tp[u] < LIMIT]
        grade = ''
        stub = net = None
        if r['tier'] == 3 and tightmods:
            grade = G1 if cart else G2
            fn = r.get('funcs') or {}
            if all(u in fn for u in tightmods):
                stub = sum(STUB_BYTES * fn[u] for u in tightmods)
                net = sum(e[u] for u in tightmods) - stub
            first[r['id']] = (r, tightmods, grade, e, stub)
        ws.append([r['tier'], r['basis'], sec, r['name'], 'yes' if r['on_in_base'] else 'no', 'yes' if cart else 'no']
                  + [r['bytes'].get(c) for c in cols] + [r['total'], fm + ': ' + why, shared, stub, net, grade, '; '.join(notes)])
        if grade:
            for c in ws[ws.max_row]: c.fill = hi if grade == G1 else PatternFill('solid', fgColor='FFF2CC')
    for i, w in enumerate([6, 9, 28, 38, 12, 12] + [9] * len(cols) + [10, 40, 40, 14, 14, 30, 60], 1): ws.column_dimensions[get_column_letter(i)].width = w
    # ---- Cartridge
    ws = wb.create_sheet('Cartridge')
    head(ws, ['What', 'Bytes', 'Note'])
    cart_txt = os.path.join(a.cart, 'cart.txt') if a.cart else ''
    used = room = None
    if cart_txt and os.path.isfile(cart_txt):
        m = re.match(r'_CART\.BIN: (\d+) of (\d+) bytes', open(cart_txt).read())
        used, room = int(m.group(1)), int(m.group(2))
    ws.append(['Code block room (the cartridge range less the Spell Slots record)', room, 'cart_map.h CART_CODE_BYTES less CART_SS_EXT_BYTES'])
    ws.append(['Code block used today (developer cartridge set)', used, 'cart_build.py on the set; the spell block for Extended Spells sits after it, not counted'])
    for g in (G1, G2):
        add = {}
        for r, ms, gr, e, stub in first.values():
            if gr != g: continue
            for u in ms: add[u] = add.get(u, 0) + e[u]
        ws.append([f'Moving every highlighted "{g}" item adds to the block (upper bound)', sum(add.values()),
                   'their bytes in the tight modules (what they add on top of shared higher-tier code); each needs call stubs in the module, estimated per item in the Items sheet'
                   + ('' if g == G1 else ' (not estimated for these: no function count)')])
    allb = sum(e[u] for r, ms, gr, e, stub in first.values() for u in ms)
    ws.append(['Block used after moving all highlighted items (upper bound)', (used or 0) + allb, 'of the room above'])
    ws.append([])
    ws.append(['Per tight module', 'Bytes moved', 'Spare today'])
    mt = {}
    for r, ms, gr, e, stub in first.values():
        for u in ms: mt[u] = mt.get(u, 0) + e[u]
    for u, v in sorted(mt.items(), key=lambda x: -x[1]): ws.append([u, v, tp.get(u)])
    ws.append([])
    ws.append(['Per highlighted item', 'Bytes freed', 'Grade / where / stub estimate'])
    for r, ms, gr, e, stub in sorted(first.values(), key=lambda x: (x[2], -sum(x[3][u] for u in x[1]))):
        ws.append([r['name'], sum(e[u] for u in ms), f"{gr}; " + ', '.join(f"{u} {e[u]}" for u in ms) + (f'; stubs about {stub}' if stub is not None else '')])
    for i, w in enumerate((70, 14, 110), 1): ws.column_dimensions[get_column_letter(i)].width = w
    os.makedirs(os.path.dirname(a.xlsx), exist_ok=True)
    wb.save(a.xlsx)
    print(f'{a.xlsx}: {len(rows)} items, {len(first)} highlighted, {len(mods)} modules')
    # per module, the top 3 tier-3 users (for the hand-over)
    for u in mods:
        us = sorted(((r['bytes'][u], r['name']) for r in rows if r['tier'] == 3 and r['bytes'].get(u, 0) > 0), reverse=True)[:3]
        print(f'  {u} (spare {tp[u]}): ' + ('; '.join(f'{n} {b}' for b, n in us) or '-'))


def cmd_check(a):
    """the sum against the packer: the developer cartridge set on over the base (the fit checks' --with set), per module: what the packer's
    spare lost between the two fit runs (--fit-rdm, --fit-dev: ALL), what one compile of the module with the whole set on grows by, and
    the sum of the items' own bytes (skill-tree, extended-spells, the cartridge items: they share the cartridge switch, counted in each)"""
    d = json.load(open(a.measure, encoding='utf-8'))
    s0, s1 = spare_table(a.fit_rdm).get('ALL', {}), spare_table(a.fit_dev).get('ALL', {})
    fl = [f for f in d['base_flags'] if not f.startswith('-DOPT_SPECIALS_RAM=')]
    fl += [f'-DOPT_{k}=1' for k in sorted(DEV_SET) if f'-DOPT_{k}=1' not in fl]
    comp = Compiler(d['cpath'], a.work)
    mods = [m for m in sorted(d['base_units']) if m in s0 and m in s1]
    with ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(lambda m: comp.run(m, fl), mods))
    items = [r for r in d['items'] if set(r['declared']) & DEV_SET or r['id'] in ('skill-tree', 'extended-spells')]
    print('module  packer_growth  one_compile_growth  sum_of_items  (items: ' + ', '.join(r['id'] for r in items) + ')')
    for m, r in zip(mods, res):
        if 'bytes' not in r: print(m, 'did not compile', r.get('error', '')[:100]); continue
        print(f"{m:6} {s0[m] - s1[m]:8} {r['bytes'] - d['base_units'][m]:8} {sum(i['bytes'].get(m, 0) for i in items):8}")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    m = sub.add_parser('measure')
    m.add_argument('--fit', required=True, help="a fit check's ALL/on folder (its cflags.txt and layer map)")
    m.add_argument('--jobs', type=int, default=2)
    m.add_argument('--work', default=os.path.join('D:/SF3Sync/tmp/ledg1', 'objs'))
    m.add_argument('--gen-from', help='a folder of generated headers to reuse (else fitcheck.gen_headers makes them)')
    m.add_argument('--out', default='D:/SF3Sync/runs/ledg1/measure.json')
    m.add_argument('items', nargs='*', help='only these item ids')
    e = sub.add_parser('extend')
    e.add_argument('--measure', required=True); e.add_argument('--jobs', type=int, default=2)
    e.add_argument('--work', default='D:/SF3Sync/tmp/ledg1/objs')
    c = sub.add_parser('check')
    c.add_argument('--measure', required=True); c.add_argument('--fit-rdm', required=True); c.add_argument('--fit-dev', required=True)
    c.add_argument('--jobs', type=int, default=2); c.add_argument('--work', default='D:/SF3Sync/tmp/ledg1/objs')
    b = sub.add_parser('book')
    b.add_argument('--measure', required=True)
    b.add_argument('--fit-rdm'), b.add_argument('--fit-dev'), b.add_argument('--fit-plain'), b.add_argument('--cart')
    b.add_argument('--xlsx', default=r'P:\Projects\Modding - SF3 Project\Work\incoming\ram_ledger_2026-12-10\ram_ledger.xlsx')
    a = ap.parse_args(argv)
    if a.cmd == 'measure':
        os.makedirs(a.work, exist_ok=True); os.makedirs(os.path.dirname(a.out), exist_ok=True)
        cmd_measure(a)
    elif a.cmd == 'extend':
        os.makedirs(a.work, exist_ok=True); cmd_extend(a)
    elif a.cmd == 'check':
        cmd_check(a)
    else:
        cmd_book(a)


if __name__ == '__main__':
    main()
