"""Every S3 engine module's hybrid (and 1ST's game code) built at once, for running them together (the whole-system
lockstep, emu/system_lockstep.py), with a manifest and a check that no two overflow areas overlap: modules sharing a
base (X012/X022, X007/X008, the overlays at 0x06078000 and 0x06088000) are resident by turns, but their overflow
code all sits in cartridge RAM at once.

    python -I tools/decomp/build_modules.py [--out Work/decomp_build/S3/modules] [--preset FILE] [--opt NAME] [--pack] [MODULE ...]

Writes OUT/<MODULE>.BIN (+ .ovl, .txt) and OUT/manifest.json [{module, base, size, ovl: [lo, hi] or null}].
--pack (5 Nov 2026): hybrid.py --pack, no overflow area (default OUT Work/decomp_build/S3/modules_packed); the check
is then that no module has an overflow file. Each manifest entry adds moved, free (bytes of its slots left) and
funcs, [start, slot end, address of its code, C bytes] per function (emu/system_lockstep.py installs a packed module
function by function from it).
"""
import os, re, sys, json, struct, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'emu'))
sys.path.insert(0, HERE)
from paths import WORK

# base and overflow area (None: hybrid.py's default for the base) per module, as decomp/README.md's rows build them;
# X022, X031 and X033 had hybrid.py's default area of their base, which X012 and X026 use (5 Nov 2026: found by
# the first build of all modules together): their own areas now
MODULES = {
    '1ST': (0x06004000, 0x025B0000), 'X001': (0x060F6000, 0x025A9000), 'X002': (0x0602A000, None),
    'X003': (0x06036800, None), 'X005': (0x0603C900, None), 'X006': (0x06043D00, None), 'X007': (0x06054500, None),
    'X008': (0x06054500, 0x02708000), 'X011': (0x06068000, None), 'X012': (0x06070000, None),
    'X013': (0x06080000, None), 'X014': (0x06088000, 0x02702000), 'X015': (0x0609D800, None),
    'X016': (0x06088000, 0x025AA000), 'X017': (0x06088000, None), 'X018': (0x06088000, 0x025A6000),
    'X019': (0x060A0000, 0x025A7000), 'X021': (0x06068000, 0x026FF000), 'X022': (0x06070000, 0x025AF000),
    'X023': (0x06078000, 0x025A2000), 'X024': (0x0028C000, 0x025A3000), 'X025': (0x06078000, 0x025A4000),
    'X026': (0x06078000, None), 'X027': (0x06078000, 0x025A5000), 'X031': (0x0604C800, 0x0270F000),
    'X032': (0x06088000, 0x025A1000), 'X033': (0x06078000, 0x0270F400), 'X035': (0x06088000, 0x025A8000),
    'X044': (0x06078000, 0x025AD000), 'X045': (0x060A0000, 0x025AC000), 'X046': (0x06040000, 0x025AE000),
    'X048': (0x06048D00, 0x025AB000),
    # the libraries (10 Nov 2026): the opening and ending movie players (X049 shares X048's base, by turns) and the
    # PCM voice library
    'X009': (0x06037000, 0x025B4000), 'X049': (0x06048D00, 0x025B5000), 'X039': (0x060C0100, 0x025B8000)}


# functions left the original's code in a module's build (hybrid.py's HYBRID_KEEP), with why. 1ST (9 Nov 2026): the
# twelve game functions the packed build kept original for want of room until the sound library's C freed it; placed,
# they turn a power-on run (emu/bootstep.py --title --auto, 12,000 frames) away from the original's logic from state
# 36 on for good, with the random seed frozen too (the old placement and the library alone come back to it). Bisected
# to 0x060130F0 alone (s1st_decompress2): its C makes the same output on all 200 calls captured through a new game
# and on 600 random streams (once the stack is filled alike: the original reads dictionary entries 0-124 it never
# wrote, i.e. stack leftovers, on streams that use them), so it is its speed: the character stats rolled at the new
# game come out otherwise (other random draws within a frame), the AI battles' timing class. Kept original as in the
# images so far; the other eleven not yet tried without it
# 10 Nov 2026: emptied. The user made the base version equivalent rather than frame-lockstep (docs/STRUCTURE.md):
# the stats drawn a few frames apart by s1st_decompress2's speed are equivalent, so the twelve go back to C
# 27 Nov 2026 (pc-item6): SGL's slave dispatcher and its handlers (decomp/s3/1st_sgl7.c, with the three ramp-base
# functions in their block) stay original in the packed 1ST, all together: the original dispatcher calls its handlers
# with its own registers (the argument in r0, the stream pointer in and out in r4), the C ones with C's, so a packed
# 1ST that placed some of them as C (the small setters fit a moved slot's jump) would mix the two. The relinked engine
# links them all as C
KEEP_ORIGINAL = {
    '1ST': [
            0x0600E984, 0x0600EAC4, 0x0600EB22, 0x0600EB88, 0x0600EC1C, 0x0600EE24, 0x060157E4, 0x0601589C,
            0x060158A0, 0x060158CC, 0x060158DE, 0x06015934, 0x06015948, 0x0601595A, 0x06015966, 0x0601596A,
            0x0601596E, 0x06015972, 0x06015A7E, 0x06015AF2, 0x06015B10, 0x06015B80, 0x06015C8C, 0x06015D58,
            0x06015FCC, 0x06015FD0, 0x06015FDC, 0x06015FE4, 0x06016018, 0x0601605E, 0x060160AC, 0x060160FA,
            0x06016120, 0x0601616E, 0x060161C4, 0x06016220, 0x0601624A, 0x06016A70, 0x06016A7C, 0x06016A84,
            0x06016A92, 0x06016B88, 0x06016C4C, 0x06016C84, 0x06016CE6, 0x06016CF4, 0x06016D00, 0x06016D84,
            0x06016DD0,
    ],
}


def originals():
    """the folder of the original files the builds start from: S3's (Work/S3), or BUILD_ORIGINALS (15 Nov 2026: the
    Premium Disc Standalone's S3-layout files made from the PD disc, tools/decomp/pd_base.py, docs/PD_STANDALONE.md)"""
    return os.environ.get('BUILD_ORIGINALS') or os.path.join(WORK, 'S3')


def ovl_range(path):
    """[lo, hi) of a hybrid's overflow file ('OVL1', u32 address, bytes), or None"""
    if not os.path.exists(path): return None
    d = open(path, 'rb').read()
    if len(d) < 8 or d[:4] != b'OVL1': return None
    lo = struct.unpack_from('>I', d, 4)[0]
    return [lo, lo + len(d) - 8] if len(d) > 8 else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('modules', nargs='*')
    ap.add_argument('--out', default=os.path.join(WORK, 'decomp_build', 'S3', 'modules'))
    ap.add_argument('--preset', '--profile', dest='preset', help='a preset file (decomp/presets/<name>.txt): the switches it turns on '
                    '(--profile is the old name)')
    ap.add_argument('--opt', '--switch', action='append', default=[], help='a build switch to turn on (NAME[,NAME...])')
    ap.add_argument('--pack', action='store_true', help='no overflow area (hybrid.py --pack)')
    ap.add_argument('--pack-keep', action='store_true', help='with --pack: a function finding no place stays the '
                                                             'original code (hybrid.py --pack-keep, KEPT)')
    a = ap.parse_args()
    if a.pack and a.out == ap.get_default('out'): a.out = os.path.join(WORK, 'decomp_build', 'S3', 'modules_packed')
    os.makedirs(a.out, exist_ok=True)
    want = [m.upper() for m in a.modules] or sorted(MODULES)
    man, bad = [], 0
    # the modules compile in SF3_BUILD_JOBS threads (each a hybrid.py process of its own, with its own temporary folder
    # and its own output files: parjobs.py, 24 Nov 2026); the results are handled in module order, as one at a time
    def compile_one(m):
        base, ovl = MODULES[m]
        orig = os.path.join(originals(), m + '.BIN')
        out = os.path.join(a.out, m + '.BIN')
        cmd = [sys.executable, '-I', os.path.join(HERE, 'hybrid.py'), orig, f'{base:08X}',
               os.path.join(ROOT, 'decomp', 's3', m.lower() + '.c'), out, '--report', out + '.txt']
        if ovl and not a.pack: cmd += ['--ovl', f'{ovl:08X}']
        if a.preset: cmd += ['--preset', a.preset]
        for o in a.opt: cmd += ['--opt', o]
        if a.pack: cmd += ['--pack'] + (['--pack-keep'] if a.pack_keep else [])
        env = dict(os.environ, HYBRID_KEEP=','.join(f'{x:08X}' for x in KEEP_ORIGINAL.get(m, [])))
        return subprocess.run(cmd, capture_output=True, text=True, env=env)
    import parjobs
    results = parjobs.threads_map_ordered(compile_one, want, what='modules')
    for m, r in zip(want, results):
        base, ovl = MODULES[m]
        out = os.path.join(a.out, m + '.BIN')
        if r.returncode:
            msg = (r.stdout + r.stderr).strip()
            bad += 1; print(f'{m}: FAILED {msg.split(": --pack: ", 1)[-1] if a.pack else msg[-300:]}'); continue
        rng = ovl_range(out + '.ovl')
        man.append(dict(module=m, base=base, size=os.path.getsize(out), ovl=rng))
        if a.pack:
            rep = open(out + '.txt', encoding='utf-8').read().splitlines()
            funcs, kept = [], 0
            for ln in rep[1:]:
                if '-> kept original' in ln: kept += 1; continue          # the original's code: nothing to install
                f = re.match(r'([0-9A-F]{8})\s+slot\s+(\d+)\s+C\s+(\d+)\s+\S+(?:\s+-> moved ([0-9A-F]{8}))?', ln)
                if f: funcs.append([int(f.group(1), 16), int(f.group(1), 16) + int(f.group(2)),
                                    int(f.group(4) or f.group(1), 16), int(f.group(3))])
            free = re.search(r'(\d+) bytes of the slots free \(the largest part (\d+)\)', rep[0])
            man[-1].update(moved=sum(f[2] != f[0] for f in funcs), free=int(free.group(1)), largest=int(free.group(2)),
                           funcs=funcs, kept=kept)
            if rng: bad += 1
            print(f'{m}: built, {man[-1]["moved"]} of {len(funcs)} functions moved, {man[-1]["free"]} bytes free '
                  f'(the largest part {man[-1]["largest"]})' + (f', {kept} kept original' if kept else '')
                  + (f', OVERFLOW FILE {out}.ovl' if rng else ''), flush=True)
            continue
        print(f'{m}: built' + (f', overflow {rng[0]:08X}-{rng[1]:08X} ({rng[1] - rng[0]} bytes)' if rng else ''), flush=True)
    # overflow areas of modules that can be resident together, or that share a base, must not overlap (all of
    # them sit in cartridge RAM at once); the scene files' area starts at 0x025C0000
    rs = sorted((x['ovl'][0], x['ovl'][1], x['module']) for x in man if x['ovl'])
    for (lo1, hi1, m1), (lo2, hi2, m2) in zip(rs, rs[1:]):
        if lo2 < hi1:
            bad += 1; print(f'OVERLAP: {m1} {lo1:08X}-{hi1:08X} and {m2} {lo2:08X}-{hi2:08X}')
    for lo, hi, m in rs:
        if lo < 0x025C0000 + 0x40000 and hi > 0x025C0000:
            bad += 1; print(f'OVERLAP with the scenes\' area: {m} {lo:08X}-{hi:08X}')
    json.dump(man, open(os.path.join(a.out, 'manifest.json'), 'w'), indent=1)
    print(f'{len(man)} modules built, {bad} problems -> {a.out}')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
