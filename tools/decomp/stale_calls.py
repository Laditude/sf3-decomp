"""Stale calls: code that calls into the middle of a decompiled engine module's function (an entry of an older build of
that module). The game runs the module's code from there as it is; a module's C replaces those bytes, so such an
entry needs the original's bytes kept there (KEEP() in the module's C, at the first address the entered code reaches).
Found 9 Nov 2026: X1RYUTA's start calls 0x06044550, inside X006's x006_gouraud_set, and returns through the stack
the wrong way (ENGINE_NOTES); the packed X006 had a return there.

    python -I tools/decomp/stale_calls.py [SCENE_DIR [PATTERN]]

Scans S3's original scene files (Work/S3/scenes, or SCENE_DIR's files matching PATTERN, default X1*.BIN: a port's
shipped bank files are Work/port/S1bank/mod with _SS*.BIN, S2bank _2S*.BIN, PDbank _PS*.BIN) and, without
SCENE_DIR, the engine modules themselves. A call: jsr/jmp @rN where rN was last set from a 4-byte literal in
the same function (by address order: a load on another path can pair wrongly, so check each line). An entry: the
disassembler's function starts, export-table targets, export stubs (mov.l @(d,pc),rN; jmp @rN) and the decomp's
ORIG/ENTRY addresses. Only targets inside the decompiled modules (build_modules.MODULES but 1ST) are judged; 1ST's
compiler helpers are entered mid-way by design. Results 9 Nov 2026: S3 scene files X1RYUTA (2) and X1KANSHO (4),
kept by KEEP(); modules: X008's four 0x0602A054 lines are the game-state pointer loaded on another path, X014's
0x06048D18 is an effect file's export stub (effects load at 0x06048D00). Also 1ST's C parts (game code and sound
library): only X1RYUTA and X1KANSHO (debug-only test scenes, ENGINE_NOTES) and the dead X004 call into them. Ports:
the shipped bank files have none (S1 159, S2 190, PD 28 scene files). The retarget stage (Work/port/S1) still holds
S1 addresses of export slots S3 lacks (193 calls: X005 slot 5, X008 slots 15/18/20/21, X024 slot 5); port_scenes.py
maps or transplants each before a bank file is written (docs/PORT_S1.md §3), so scan the bank files, not those.
"""
import os, re, sys, glob, struct, collections
HERE = os.path.dirname(os.path.abspath(__file__))
R = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(R, 'tools', 'sh2')); sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(R, 'emu'))
from disasm import Module, decode, exports, find_base
from paths import WORK
import build_modules

HELPERS = (0x06020D3C, 0x06021362)             # 1ST's compiler helpers (the shift chains are entered mid-way)


def load_modules():
    """{name: (base, bytes)} of S3's engine modules, {name: set of entries}"""
    mods = {m: (base, open(os.path.join(WORK, 'S3', m + '.BIN'), 'rb').read()) for m, (base, _) in build_modules.MODULES.items()}
    for p in sorted(glob.glob(os.path.join(WORK, 'S3', 'X0*.BIN'))):
        m = os.path.basename(p)[:-4]
        if m in mods: continue
        d = open(p, 'rb').read()
        b = find_base(d)
        if b: mods[m] = (b, d)
    starts = collections.defaultdict(set)
    for m, (base, d) in mods.items():
        starts[m] |= set(Module(d, base).find_functions())
        try: starts[m] |= {t for t in exports(d) if base <= t < base + len(d)}
        except Exception: pass
        srcs = [os.path.join(R, 'decomp', 's3', m.lower() + '.c')] + ([os.path.join(R, 'decomp', 's3', '1st_sound.c')] if m == '1ST' else [])
        for c in srcs:
            if os.path.exists(c):
                starts[m] |= {int(x, 16) for x in re.findall(r'(?:ORIG|ENTRY)\((0x[0-9A-Fa-f]+)\)', open(c, encoding='utf-8').read())}
    return mods, starts


def stub(mods, m, t):
    """an export stub at t: mov.l @(d,pc),rN then jmp @rN"""
    base, d = mods[m]
    if not (base <= t < base + len(d) - 4): return False
    a, b = decode(struct.unpack_from('>H', d, t - base)[0], t), decode(struct.unpack_from('>H', d, t + 2 - base)[0], t + 2)
    return str(a).startswith('mov.l @(') and str(b).startswith('jmp @r')


def calls_of(data, base):
    """(pc, target, jsr|jmp) of the calls through a register set from a 4-byte literal in the same function"""
    mm = Module(data, base); out = []
    for f in sorted(mm.find_functions()):
        code, lits, _ = mm.walk(f)
        reg = {}
        for pc in sorted(code):
            ins = decode(mm.w(pc), pc); s = str(ins)
            mo = re.match(r'mov\.l @\(0x[0-9A-F]+\),r(\d+)$', s)
            if mo and ins.lit is not None and mm.inside(ins.lit) and ins.litsize == 4:
                reg[int(mo.group(1))] = mm.l(ins.lit); continue
            mo = re.match(r'(jsr|jmp) @r(\d+)$', s)
            if mo and int(mo.group(2)) in reg: out.append((pc, reg[int(mo.group(2))], mo.group(1)))
            if mo or ins.mn in ('bsr', 'bsrf'):
                for k in range(8): reg.pop(k, None)              # a call: r0-r7 the callee's
                continue
            w = re.search(r',r(\d+)$', s)                         # any other write of rN ends what it held
            if w and not ins.mn.startswith(('cmp', 'tst')): reg.pop(int(w.group(1)), None)
            inc = re.search(r'@r(\d+)\+|@-r(\d+)', s)             # post-increment / pre-decrement change it too
            if inc: reg.pop(int(inc.group(1) or inc.group(2)), None)
    return out


def check(mods, starts, data, base):
    bad = []
    for pc, t, op in calls_of(data, base):
        if base <= t < base + len(data) or not (0x06000000 <= t < 0x06100000) or HELPERS[0] <= t < HELPERS[1]: continue
        owners = [m for m, (b, d) in mods.items() if b <= t < b + len(d)]
        if not any(m in build_modules.MODULES and m != '1ST' for m in owners): continue
        if any(stub(mods, m, t) for m in owners) or any(t in starts[m] for m in owners): continue
        near = []
        for m in owners:
            s = max((x for x in starts[m] if x < t), default=None)
            if s is not None: near.append(f'{m} {s:08X}+0x{t - s:X}')
        bad.append((pc, t, op, ', '.join(near)))
    return bad


def main():
    mods, starts = load_modules()
    scn = sys.argv[1] if len(sys.argv) > 1 else os.path.join(WORK, 'S3', 'scenes')
    total = 0
    pat = sys.argv[2] if len(sys.argv) > 2 else 'X1*.BIN'
    for p in sorted(glob.glob(os.path.join(scn, pat))):
        for pc, t, op, why in check(mods, starts, open(p, 'rb').read(), 0x0605E000):
            print(f'{os.path.basename(p):14s} {pc:08X} {op} {t:08X}: {why}'); total += 1
    for m, (base, d) in (sorted(mods.items()) if len(sys.argv) < 2 else []):
        for pc, t, op, why in check(mods, starts, d, base):
            print(f'{m:14s} {pc:08X} {op} {t:08X}: {why}'); total += 1
    print(total, 'calls into no entry')


if __name__ == '__main__':
    main()
