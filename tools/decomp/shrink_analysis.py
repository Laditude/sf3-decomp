"""Shrink-lever analysis on a relinked build (22 Nov 2026; Work/analysis/shrink_levers_2026-11-22.md). Reads a relink made by
shrink_levers.py (no relaxation) and reports, per module:

  dup     functions with identical bytes inside one module (the bytes one copy would free, the rest could alias it)
  dead    functions no word names: a 4-aligned (and 2-mod-4) word of any file of the corpus, or of the module itself outside
          the functions that are alive (roots first, then each live function's pool words, so a function only a dead one
          names is dead too); export stubs count as references (strict), and are also listed apart
  orig    functions whose C is bigger than the original's slot, which no switch changed (the option-off C size is the same),
          the bytes the original would save, and whether its code can move (no branch out of its slot, no literal read
          past it)

    python -I tools/decomp/shrink_analysis.py RELINKED_DIR [--packed DIR] [--json OUT.json]
"""
import os, re, sys, json, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import shrink_levers
R = shrink_levers.R
WORK = R['WORK']
disasm = R['disasm']


def files(roots):
    out = []
    for r in roots:
        for d, _, fs in os.walk(os.path.join(WORK, r)):
            for f in fs:
                if f.endswith('.setup') or f.endswith('.txt') or f.endswith('.json') or f.endswith('.csv'): continue
                out.append(os.path.join(d, f))
    return out


S3_ROOTS = ['S3', 'S3SC', 'S3SC2']
ALL_ROOTS = S3_ROOTS + ['S1', 'S2', 'PD', 'S1SC2', 'S2SC2', 'PDSC2']


def corpus_hits(paths, targets, skip=()):
    """{target address: {files naming it}} over every even offset of the files (as big-endian u32); candidates are found
    by the first byte (0x06, or 0x00 0x28 for X024's RAM addresses)"""
    tg = {struct.pack('>I', t): t for t in targets}
    hits = {}
    pat = re.compile(re.escape(bytes([6])) + b'|' + re.escape(bytes([0, 0x28])), re.S)
    for p in paths:
        if os.path.basename(p) in skip: continue
        d = open(p, 'rb').read()
        for m in pat.finditer(d):
            i = m.start()
            if i % 2 or i + 4 > len(d): continue
            t = tg.get(d[i:i + 4])
            if t is not None: hits.setdefault(t, set()).add(os.path.relpath(p, WORK))
    return hits


def run(reldir, packed):
    man = {m['module']: m for m in json.load(open(os.path.join(reldir, 'manifest.json')))}
    R['mods'](packed)
    ms = R['MODS']
    res = {}
    # every module's function starts (old addresses) for the corpus scan
    allstarts = {}
    for u, m in man.items():
        for o, n, sz in m['map']: allstarts.setdefault(o, []).append(u)
    stub_targets = {}
    for u in man:
        for a, t in ms[u].stubs: stub_targets.setdefault(a, u)
    paths_s3, paths_all = files(S3_ROOTS), files(ALL_ROOTS)
    probe = set(allstarts) | set(stub_targets)
    hit_s3 = corpus_hits(paths_s3, probe)
    hit_all = corpus_hits(paths_all, probe)
    cnums = R['c_numbers']()
    for u, m in sorted(man.items()):
        x = ms[u]
        bin_ = open(os.path.join(reldir, u + '.BIN'), 'rb').read()
        base = x.base
        fn = {n: (o, sz) for o, n, sz in m['map']}              # new -> (old, size)
        old2new = {o: n for o, n, sz in m['map']}
        order = sorted(fn)
        # --- duplicates
        groups = {}
        for n in order:
            o, sz = fn[n]
            groups.setdefault(bin_[n - base:n - base + sz], []).append(n)
        dup = [(g, len(k)) for k, g in groups.items() if len(g) > 1 and len(k) >= 6]
        dup_bytes = sum((len(g) - 1) * sz for g, sz in dup)
        # --- reachability
        def func_of(a):
            return a if a in fn else None
        own = {n: set() for n in fn}
        roots = set()
        covered = bytearray(len(bin_))
        for n in order:
            for k in range(fn[n][1]): covered[n - base + k] = 1
        for off in range(0, len(bin_) - 3, 2):
            v = struct.unpack_from('>I', bin_, off)[0]
            if v not in fn: continue
            if covered[off] and covered[off + 3]:
                src = max(a for a in order if a <= base + off) if True else None
                own[src].add(v)
            else:
                roots.add(v)
        stubroots = set(roots)
        # export stub words: split into strict roots (all) and the stub-only list
        stub_words = {a + 8: t for a, t in x.stubs}
        stubs_by_target = {}
        for a, t in x.stubs: stubs_by_target.setdefault(old2new.get(t, t), []).append(a)
        res[u] = {'dup_groups': [[[f'{a:08X}' for a in g], sz] for g, sz in dup], 'dup_bytes': dup_bytes}
        for label, hits in (('s3', hit_s3), ('all', hit_all)):
            alive, work = set(), []
            ext = set()
            for o, n in old2new.items():
                names = [f for f in hits.get(o, ()) if os.path.basename(f) != u + '.BIN' or '/' in f.replace('\\', '/')[len('S3/'):]]
                names = [f for f in names if os.path.basename(f) != u + '.BIN']
                if names: ext.add(n)
            # numbers in any C source other than the module's own .c (other modules, scenes, headers: calls by address)
            for path, owners, nums in cnums:
                if os.path.normpath(path) == os.path.normpath(x.c_file): continue
                for o in nums & set(old2new): ext.add(old2new[o])
            # stubs named from outside
            stub_ext = set()
            for a, t in x.stubs:
                names = [f for f in hit_all.get(a, ()) if os.path.basename(f) != u + '.BIN'] if label == 'all' else \
                        [f for f in hit_s3.get(a, ()) if os.path.basename(f) != u + '.BIN']
                cn = any(a in nums for path, owners, nums in cnums if os.path.normpath(path) != os.path.normpath(x.c_file))
                if names or cn or a == min(s for s, _ in x.stubs): stub_ext.add(old2new.get(t, t))
            # strict: any stub counts; relaxed: only a stub something names
            for variant, base_roots in (('strict', roots | ext | {old2new.get(t, t) for _, t in x.stubs}),
                                        ('stubnamed', (roots - {old2new.get(t, t) for _, t in x.stubs}) | ext | stub_ext)):
                al = set(); st = [r for r in base_roots if r in fn]
                if variant == 'stubnamed':
                    st = [r for r in st if True]
                while st:
                    a = st.pop()
                    if a in al: continue
                    al.add(a); st += [b for b in own[a] if b not in al]
                dead = [a for a in order if a not in al]
                res[u][f'dead_{label}_{variant}'] = {'n': len(dead), 'bytes': sum(fn[a][1] for a in dead),
                                                     'funcs': [(f'{fn[a][0]:08X}', fn[a][1]) for a in dead]}
        # --- original kept where C is bigger (option-off C size equal to the switches-on size: no switch changed it)
        orig = []
        for a, c in sorted(x.c.items()):
            if a not in old2new: continue
            nxt = min([s for s in x.starts if s > a] + [x.end])
            slot_end = max(c['slot'], nxt) if nxt - a <= 2 * (c['slot'] - a) + 64 else c['slot']
            slot = slot_end - a              # (the packed build's slot ends early where a CKEEP/POOL cuts it: up to the next start)
            n = old2new[a]; sz = fn[n][1]
            if c.get('helper'): continue
            if sz <= slot: continue
            changed = (c['size'] != sz)
            code, lits, _ = x.dm.walk(a)
            out_br = []
            for pc in sorted(code):
                if not x.base <= pc < x.end - 1: continue
                ins = disasm.decode(x.dm.w(pc), pc)
                if ins.target is not None and ins.mn in ('bra', 'bsr', 'bt', 'bf', 'bt/s', 'bf/s', 'mova') and not a <= ins.target < slot_end:
                    out_br.append((pc, ins.mn, ins.target))
            orig.append({'addr': f'{a:08X}', 'slot': slot, 'c': sz, 'c_off': c['size'], 'switch_changed': changed,
                         'kept_in_packed': c['kept'], 'ext_branches': [(f'{p:08X}', mn, f'{t:08X}') for p, mn, t in out_br],
                         'save': sz - slot})
        res[u]['orig'] = orig
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('dir')
    ap.add_argument('--packed', default=R['PACKED'])
    ap.add_argument('--json')
    a = ap.parse_args()
    res = run(a.dir, a.packed)
    if a.json: json.dump(res, open(a.json, 'w'), indent=0)
    for u, r in sorted(res.items()):
        o = [f for f in r['orig'] if not f['switch_changed']]
        print(f"{u}: dup {r['dup_bytes']}  dead(all,strict) {r['dead_all_strict']['bytes']}  dead(all,stub-named) {r['dead_all_stubnamed']['bytes']} "
              f" dead(s3,strict) {r['dead_s3_strict']['bytes']}  orig-save {sum(f['save'] for f in o)} ({len(o)} fns)")


if __name__ == '__main__':
    main()
