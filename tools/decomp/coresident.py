"""Which engine modules are in work RAM together, and where the free tail of one can serve another's code (22 Nov 2026).

The relinked Standalone builds leave each module's free space at the end of its region (tools/builder/data/codespace_relinked.json,
the relink logs Work/jobq/r20_*.log). Extra code or tables of a module A can live in that tail of a host module B when, whenever
A's code runs, B is loaded and nothing else touches those bytes. This tool gathers the evidence:

    python -I tools/decomp/coresident.py loads                  the load sites in the C (who loads which file where), as a table
    python -I tools/decomp/coresident.py slots                  the address ranges of every module (S3 engine layout) and which
                                                                modules can never be loaded together (overlapping ranges), plus
                                                                the scene files' reach over the modules
    python -I tools/decomp/coresident.py scan OUT.json STATE... per state: the modules resident (32-byte blocks equal to the disc
                                                                file, 90% or more) and each host's tail block still equal to the
                                                                file (untouched) -- the original game's layout, so a tail is the
                                                                original code there
    python -I tools/decomp/coresident.py report OUT.json [--md FILE]   pair verdicts from the scan, with the load sites

A host block's address range is the relinked layout's: [code end, region end - reserved) from the relink log of the S1/S2
Standalone builds (the S3 engine's addresses), its usable total from codespace_relinked.json (room - used, all switches on; where
that is more than the contiguous tail the rest is scattered gaps a layout pass can gather). Evidence only; the write watch
(Work/tmp/coresid/watch.py) and docs/RAM_SLACK.md's register stay the last word.
"""
import os, re, sys, json, glob, collections, multiprocessing as mp

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
WORK = os.environ.get('SF3_WORK', os.path.normpath(os.path.join(ROOT, '..', '..', 'Work')))     # (a worktree: SF3_WORK)
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'disc')]

DISC = os.environ.get('SF3_DISC', os.path.normpath(os.path.join(ROOT, '..', 'GS-9203_V1.001.bin')))   # the translated S3: the original engine's modules
RELINK_LOG = os.path.join(WORK, 'jobq', 'r20_s2_rerun.log')
CODESPACE = os.path.join(ROOT, 'tools', 'builder', 'data', 'codespace_relinked.json')
BLOCK = 32

# S3's engine layout (docs/MODULES.md "Load addresses in every scenario"): file id, base. The Standalone builds run this layout.
MODS = {
    'X001': (0x1C4, 0x060F6000), 'X002': (0x1C5, 0x0602A000), 'X003': (0x1C6, 0x06036800), 'X005': (0x1C8, 0x0603C900),
    'X006': (0x1C9, 0x06043D00), 'X007': (0x1CA, 0x06054500), 'X008': (0x1CB, 0x06054500), 'X011': (0x1CD, 0x06068000),
    'X012': (0x1CE, 0x06070000), 'X013': (0x1CF, 0x06080000), 'X014': (0x1D0, 0x06088000), 'X015': (0x1D1, 0x0609D800),
    'X016': (0x1D2, 0x06088000), 'X017': (0x1D3, 0x06088000), 'X018': (0x1D4, 0x06088000), 'X019': (0x1D5, 0x060A0000),
    'X021': (0x1D6, 0x06068000), 'X022': (0x1D7, 0x06070000), 'X023': (0x1D8, 0x06078000), 'X024': (0x1D9, 0x0028C000),
    'X025': (0x1DA, 0x06078000), 'X026': (0x1DB, 0x06078000), 'X027': (0x1DC, 0x06078000), 'X031': (0x1DD, 0x0604C800),
    'X032': (0x1DE, 0x06088000), 'X033': (0x1DF, 0x06078000), 'X035': (0x1E0, 0x06088000), 'X039': (0x1E1, 0x060C0100),
    'X044': (0x1E2, 0x06078000), 'X045': (0x1E3, 0x060A0000), 'X046': (0x1E4, 0x06040000), 'X048': (0x1E5, 0x06048D00),
    'X049': (0x1E6, 0x06048D00), 'X009': (0x1CC, 0x06037000),
}
ID2MOD = {v[0]: k for k, v in MODS.items()}
SCENE_BASE = 0x0605E000
RAM_LO = 0x06000000

# The needing modules to cover, then every module as a host candidate
NEEDS = ('X007', 'X013', 'X045', 'X003', 'X002', 'X001')


# ---------------------------------------------------------------- the host blocks (relink log + codespace json)

def relink_regions(log=RELINK_LOG):
    """{module: dict(lo, hi, code_end, free_end, free_all)} from a relink log's lines"""
    out = {}
    pat = re.compile(r'(X\d+): \d+ functions linked.*?\(the region ([0-9A-F]{8})-([0-9A-F]{8}), \d+ bytes; the code ends at '
                     r'([0-9A-F]{8}), (\d+) bytes free at the end, (\d+) free in all\)')
    for line in open(log, encoding='utf-8', errors='replace'):
        m = pat.search(line)
        if m:
            out[m.group(1)] = dict(lo=int(m.group(2), 16), hi=int(m.group(3), 16), code_end=int(m.group(4), 16),
                                   free_end=int(m.group(5)), free_all=int(m.group(6)))
    return out


def host_blocks():
    """{module: dict(lo, hi, code_end, reserved, tail=(a, b) the span from the code's end to the region's end less the
    reserved part, or None; parts: [(a, b)] the free pieces of that span, tail_bytes: their sum, largest: the biggest
    piece; free_json: room - used with every switch on, free_all)}. X039's span is not one block (23 Nov 2026,
    Work/analysis/x039_scrutiny_2026-11-23.md): its data islands, the pin x039_ts_show and the continuation record's
    reservation lie in it, so its pieces come from tools/decomp/x039_map.json; the other hosts' span is one piece"""
    reg, cs = relink_regions(), json.load(open(CODESPACE, encoding='utf-8'))['units']
    out = {}
    for m, r in reg.items():
        u = cs.get(m)
        res = u['reserved'] if u else 0
        end = r['hi'] - res                               # the reserved part (item rows, text, battle data) is the region's end
        tail = (r['code_end'], end) if end > r['code_end'] else None
        parts = [tail] if tail else []
        if m == 'X039' and tail:
            import x039_map
            parts = [(a, b) for a, b in x039_map.free_parts(r['code_end']) if b <= end]
        out[m] = dict(r, reserved=res, tail=tail, parts=parts, tail_bytes=sum(b - a for a, b in parts),
                      largest=max((b - a for a, b in parts), default=0),
                      free_json=(u['room'] - u['used']) if u else None)
    return out


# ---------------------------------------------------------------- the load sites in the C

LOAD = re.compile(r'\b(s1st_(?:load_file|queue_load|file_load_wait|file_load|load_cb_file|load_part|load_at))\(\s*(0x[0-9A-Fa-f]+|\d+)\s*,\s*(0x[0-9A-Fa-f]+)')


def load_sites():
    """[(source file, line, call, module, address)] for every load of an engine module file with a literal id"""
    out = []
    for path in sorted(glob.glob(os.path.join(ROOT, 'decomp', '**', '*.c'), recursive=True)):
        rel = os.path.relpath(path, os.path.join(ROOT, 'decomp')).replace('\\', '/')
        for n, line in enumerate(open(path, encoding='utf-8', errors='replace'), 1):
            for m in LOAD.finditer(line):
                fid = int(m.group(2), 0)
                if fid in ID2MOD:
                    out.append((rel, n, m.group(1), ID2MOD[fid], int(m.group(3), 16)))
    return out


# ---------------------------------------------------------------- the files

def disc_files():
    """{name: (size, data)} the module files and, for sizes, the scene files, from the translated S3 disc"""
    from iso import Iso
    iso, mods, scenes = Iso(DISC), {}, {}
    for e in iso.walk():
        if '/' in e['name']: continue
        n = e['name'].upper()
        if re.fullmatch(r'X0\d\d\.BIN', n):
            mods[n[:4]] = iso.read(e['lba'], e['size'])
        elif re.fullmatch(r'X1[A-Z0-9_]+\.BIN', n):
            scenes[n[:-4]] = e['size']
    return mods, scenes


def extent(m, size):
    b = MODS[m][1]
    return b, b + size


# ---------------------------------------------------------------- scan

G = {}


def _init(mods, tails):
    G['mods'], G['tails'] = mods, tails


def _frac(d, ram, at):
    n = (len(d) + BLOCK - 1) // BLOCK
    return sum(ram[at + i * BLOCK:at + i * BLOCK + BLOCK] == d[i * BLOCK:i * BLOCK + BLOCK] for i in range(n)) / n


def _scan(path):
    from beetle import sections, be16_words
    try:
        s = sections(path)['MAIN']
        ram = be16_words(s['WorkRAMH'])
    except Exception as ex:
        return path, None, f'{type(ex).__name__}: {ex}'
    gs = int.from_bytes(ram[0x0602A054 - RAM_LO:0x0602A058 - RAM_LO], 'big') - RAM_LO
    scene = int.from_bytes(ram[gs + 0x10:gs + 0x12], 'big') if 0 <= gs < len(ram) - 0x12 else None
    res = {}
    for m, d in G['mods'].items():
        base = MODS[m][1]
        if base < RAM_LO or base + len(d) > RAM_LO + len(ram): continue
        f = _frac(d, ram, base - RAM_LO)
        if f >= 0.9:
            t = G['tails'].get(m)
            tf = None
            if t:                                    # the host's tail: the file's bytes there, whole 32-byte blocks
                a, b = (t[0] - base) // BLOCK * BLOCK, (t[1] - base) // BLOCK * BLOCK
                if b > a: tf = _frac(d[a:b], ram, base - RAM_LO + a)
            res[m] = [round(f, 4), None if tf is None else round(tf, 4)]
    return path, dict(scene=scene, mods=res), None


def cmd_scan(out, paths):
    mods, _ = disc_files()
    mods = {m: d for m, d in mods.items() if m in MODS}
    hb = host_blocks()
    tails = {m: h['tail'] for m, h in hb.items() if h['tail'] and h['lo'] >= RAM_LO}
    files = []
    for p in paths:
        files += [f for f in (glob.glob(p) if any(c in p for c in '*?') else [p]) if f.endswith('.state')]
    files = sorted(set(files))
    print(f'{len(mods)} modules, {len(files)} states', flush=True)
    res, errs = {}, []
    with mp.Pool(max(1, (os.cpu_count() or 2) - 2), initializer=_init, initargs=(mods, tails)) as pool:
        for i, (p, r, e) in enumerate(pool.imap_unordered(_scan, files, chunksize=2)):
            if e: errs.append([os.path.basename(p), e]); continue
            res[os.path.basename(p)] = r
            if (i + 1) % 100 == 0: print(f'  {i + 1}/{len(files)}', flush=True)
    json.dump(dict(disc=os.path.basename(DISC), states=res, errors=errs), open(out, 'w', encoding='utf-8', newline='\n'), indent=0)
    print(f'{len(res)} states, {len(errs)} unreadable -> {out}')


# ---------------------------------------------------------------- slots, loads, report

def cmd_loads():
    sites = load_sites()
    by = collections.defaultdict(lambda: collections.defaultdict(set))
    for rel, n, call, mod, addr in sites:
        who = re.sub(r'^(s3|s1|s2|pd)/(scenes/)?', lambda m: m.group(1) + ('/scene ' if m.group(2) else '/'), rel).replace('.c', '')
        by[mod][addr].add(who)
    for mod in sorted(by):
        for addr in sorted(by[mod]):
            w = sorted(by[mod][addr])
            print(f'{mod} at {addr:08X}: ' + ', '.join(w[:8]) + (f' ... ({len(w)} places)' if len(w) > 8 else ''))


def overlap(a, b):
    return a[0] < b[1] and b[0] < a[1]


def cmd_slots():
    mods, scenes = disc_files()
    ext = {m: extent(m, len(d)) for m, d in mods.items() if m in MODS}
    print('module extents (S3 engine layout):')
    for m, (a, b) in sorted(ext.items(), key=lambda x: (x[1][0], x[0])):
        print(f'  {m} {a:08X}-{b:08X} {b - a:6d}')
    big = max(scenes.items(), key=lambda x: x[1])
    print(f'scene files: {len(scenes)}, from {SCENE_BASE:08X}; largest {big[0]} {big[1]} bytes -> ends {SCENE_BASE + big[1]:08X}')
    reach = collections.defaultdict(list)
    for n, sz in scenes.items():
        for m, e in ext.items():
            if overlap((SCENE_BASE, SCENE_BASE + sz), e): reach[m].append((n, sz))
    for m, v in sorted(reach.items()):
        print(f'  scene files reaching {m} ({ext[m][0]:08X}): {len(v)} (largest {max(v, key=lambda x: x[1])})')
    print('modules that overlap (never loaded together):')
    ms = sorted(ext)
    for i, a in enumerate(ms):
        print(f'  {a}: ' + ' '.join(b for b in ms if b != a and overlap(ext[a], ext[b])))


def load_states(path):
    d = json.load(open(path, encoding='utf-8'))
    return d['states']


def pair_table(states, hb, needs=NEEDS):
    """{(A, B): dict(nA, nAB, nTailOK, nTailKnown)}: states with A resident, those with B too, and B's tail untouched"""
    out = {}
    for A in needs:
        sa = [s for s in states.values() if A in s['mods']]
        for B in hb:
            if B == A: continue
            both = [s for s in sa if B in s['mods']]
            known = [s for s in both if s['mods'][B][1] is not None]
            out[A, B] = dict(nA=len(sa), nAB=len(both), nTail=len(known), nTailOK=sum(s['mods'][B][1] >= 0.999 for s in known))
    return out


# ---------------------------------------------------------------- the context model

CTX = ('boot', 'open', 'title', 'field', 'battle', 'menu', 'combat', 'cutscene', 'ending')
CTX_TEXT = {
    'boot': '1ST main has queued X002, X003, X005, X006, X033 and loaded X001; X001 runs, X039 is not loaded yet',
    'open': 'x002_main is running (X039 queued at its start) and the opening movie player X009 sits at 0x06037000 over X003/X005/X006',
    'title': 'X1OPMOV: reloads X003, X005, X006, X008, X013, X017, X021, X022 in one burst',
    'field': 'a town / room scene: X008 with X017, X021, X022, one of X023-X027/X033 at 0x06078000',
    'battle': 'the battle map: X007 with the battle set X011, X012, X013, X014, X015 (x002_main, x007 4081-4083)',
    'menu': "a battle menu: X007 loads X016/X017/X018/X032/X035 over X014's slot (0x06088000)",
    'combat': 'a combat scene: the heap laid over 0x06070000-0x06087FFF (X012, X013 lost, reloaded after); X014, X015, X031 for a level-up, X045 for voices over X019',
    'cutscene': 'a battle cutscene: X022 loaded over X012 (0x06070000), X033/X026 may sit at 0x06078000',
    'ending': 'X1ENDING: X049 movie player at 0x06048D00; after the movie X013, X017 and X039 are loaded again (sc3_end: X039 mostly overwritten)',
}
ALL = set(CTX)
# where a module is loaded and untouched (host side); the evidence is in the report's notes and measured sections
AVAIL = {
    'X002': ALL,
    'X039': ALL - {'boot', 'ending'},                             # the ending's movie runs over it; X1ENDING loads it again
    'X003': ALL - {'open'}, 'X005': ALL - {'open'}, 'X006': ALL - {'open'},
    'X013': {'title', 'field', 'battle', 'menu'},                 # lost under the heap of a combat scene (x007 4048), and the ending's movie
    'X015': {'battle', 'menu', 'combat', 'cutscene'},
    'X011': {'battle', 'menu', 'combat', 'cutscene'},
    'X012': {'battle', 'menu'},                                   # same heap; X022 in a cutscene
    'X014': {'battle', 'combat'},
    'X007': {'battle', 'menu', 'combat', 'cutscene'},
    'X001': {'boot'},
    'X008': {'field'},
}
# where a needing module's code runs
RUNS = {
    'X001': {'boot'},
    'X002': ALL - {'boot'},
    'X002 (boot init)': {'boot'},
    'X003': ALL - {'boot', 'open'},
    'X007': {'battle', 'menu', 'combat', 'cutscene'},
    'X013': {'battle', 'menu', 'ending'},
    'X045': {'combat'},
}


def verdict(A, B):
    need, have = RUNS[A], AVAIL.get(B)
    if have is None: return '-'
    miss = [c for c in CTX if c in need and c not in have]
    return 'SAFE' if not miss else 'NO: ' + ', '.join(miss)


def overlays_over(tail, host):
    """the modules (other than the host) whose file range covers any of the host's tail"""
    mods, _ = disc_files()
    return sorted(m for m, d in mods.items() if m in MODS and m != host and overlap(extent(m, len(d)), tail))


def literal_hits(tails):
    """numeric literals 0x06xxxxxx of the C that fall inside a host tail (code that names those bytes: BSS, buffers, tables)"""
    rx = re.compile(r'\b0[xX]6[0-9A-Fa-f]{6}\b')
    skip = re.compile(r'ORIG\(|FN\(|X0\d\d\(|CALLF|^\s*/?\*')
    hits = collections.defaultdict(list)
    for p in glob.glob(os.path.join(ROOT, 'decomp', '**', '*.[ch]'), recursive=True):
        for n, l in enumerate(open(p, encoding='utf-8', errors='replace'), 1):
            if skip.search(l): continue
            for m in rx.finditer(l):
                v = int(m.group(0), 16)
                for a, b, mod in tails:
                    if a <= v < b: hits[mod].append((os.path.relpath(p, ROOT).replace(os.sep, '/'), n, m.group(0)))
    return hits


def watch_summary():
    out = []
    for f in sorted(glob.glob(os.path.join(WORK, 'tmp', 'coresid', 'w_*.json'))):
        d = json.load(open(f, encoding='utf-8'))
        w = {m: v for m, v in d['writers'].items() if v}
        out.append(f"{os.path.basename(f)}: {d['frames']} frames, {d['fault'] or 'no fault'}, log overflow {d['log_overflow_frames']}, "
                   f"scenes {[s for _, s in d['scenes']][:10]}; tails with writes: "
                   + ('none' if not w else '; '.join(f"{m}: {list(v)[:3]}" for m, v in w.items())))
    return out


def cmd_report(path, md=None):
    states = load_states(path)
    hb = host_blocks()
    pt = pair_table(states, hb)
    n = len(states)
    seen = collections.Counter(m for s in states.values() for m in s['mods'])
    L = [f'# Co-resident modules and free tails (S3 engine layout, original modules), {n} states', '',
         'Modules resident (states): ' + ', '.join(f'{m} {c}' for m, c in sorted(seen.items())), '',
         '## Contexts (what is loaded when)', ''] + [f'- **{c}**: {CTX_TEXT[c]}' for c in CTX]
    L += ['', '## Verdicts: needing module (columns) against host tail (rows), by context rule', '']
    hosts = ('X039', 'X005', 'X006', 'X003', 'X013', 'X015', 'X011', 'X012', 'X014', 'X007', 'X002', 'X001', 'X008')
    L.append('| host | tail now | free (all) | overlays over the tail | ' + ' | '.join(RUNS) + ' |')
    L.append('|---|---|---|---|' + '---|' * len(RUNS))
    for B in hosts:
        h = hb[B]
        t = h['tail']
        ov = ', '.join(overlays_over(t, B)) if t else ''
        cells = ['self' if A.split()[0] == B else verdict(A, B) for A in RUNS]
        rng = f'{t[0]:08X}-{t[1]:08X} ({h["tail_bytes"]} B' + (f' in {len(h["parts"])} pieces, the largest {h["largest"]}'
               if len(h['parts']) > 1 else '') + ')' if t else f'none ({h["reserved"]} B reserved at the end)'
        L.append(f'| {B} | {rng} | {h["free_json"]} | {ov or "-"} | ' + ' | '.join(cells) + ' |')
    L += ['', "X001's tail (0x060F65FC) is inside SGL's draw-job queue room: valid only while the boot code runs.", '',
          '## Measured co-residency (states with the needing module resident)', '']
    for A in NEEDS:
        na = sum(A in s['mods'] for s in states.values())
        L.append(f'**{A}**: {na} states')
        for B in sorted(hb):
            if B == A or not pt[A, B]['nAB']: continue
            p, h = pt[A, B], hb[B]
            L.append(f'- host {B} (tail {h["tail_bytes"]} B): together {p["nAB"]}/{p["nA"]}'
                     + (f', tail untouched {p["nTailOK"]}/{p["nTail"]}' if p['nTail'] else ', no contiguous tail'))
        L.append('')
    tails = [(h['tail'][0], h['tail'][1], m) for m, h in hb.items() if h['tail'] and h['tail'][0] >= RAM_LO and h['tail_bytes'] >= 100]
    lh = literal_hits(tails)
    L += ['## C literals naming bytes inside a host tail', '']
    L += [f'- {m}: ' + ', '.join(f'{p}:{ln} {v}' for p, ln, v in lh[m][:4]) for m in sorted(lh)] or ['- none']
    L += ['', '## Write watches (original layout, tracing core)', ''] + [f'- {x}' for x in watch_summary()]
    text = '\n'.join(L)
    print(text)
    if md: open(md, 'w', encoding='utf-8', newline='\n').write(text + '\n')


def main():
    a = sys.argv[1:]
    if not a: print(__doc__); return
    if a[0] == 'loads': cmd_loads()
    elif a[0] == 'slots': cmd_slots()
    elif a[0] == 'scan': cmd_scan(a[1], a[2:])
    elif a[0] == 'report': cmd_report(a[1], a[a.index('--md') + 1] if '--md' in a else None)
    elif a[0] == 'hosts':
        for m, h in sorted(host_blocks().items()):
            t = h['tail']
            print(f'{m} region {h["lo"]:08X}-{h["hi"]:08X} code ends {h["code_end"]:08X} reserved {h["reserved"]} '
                  f'tail {"%08X-%08X" % t if t else "none"} ({h["tail_bytes"]} free in {len(h["parts"])} pieces, the largest '
                  f'{h["largest"]}) free_json {h["free_json"]} free_all {h["free_all"]}')
            if len(h['parts']) > 1:
                print('    pieces: ' + ' '.join(f'{a:08X}-{b:08X}' for a, b in h['parts']))
    else: print(__doc__)


if __name__ == '__main__':
    mp.freeze_support()
    main()
