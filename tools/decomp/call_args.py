"""Calls in the scene C that pass fewer arguments than the engine function reads, checked against the original's code
at the same call (8 Nov 2026). The scene C calls engine functions through unprototyped pointers (scene.h's
`((s32 (*)())0x...)`), so a call Ghidra gave too few arguments compiles, and the callee reads whatever the C left in
the register. That often happens to be the right value (the register held it already), until a change elsewhere in
the function moves GCC's registers: the S2 turn_to fixes left 19 files with a function that differs, every one a
call missing an argument the original sets just before it (X1BTL203 0x0605EAB8: actor_turn_to(0x14) with r5 = 3, the
original 0x2000).

How many registers each engine function reads: its C's parameters (decomp/s3/<module>.c, 1st.c; capped at the four
argument registers), at the export slots 0x06070000-0x0607047C the larger of X012's and X022's counts (both load
there; tools: emu/scene_test.py export_slots()), at every other module's export slots (26 Nov 2026) its target's
count, where several modules load at the base the file's own (its .setup's) or, at an overlay's (0x06078000,
0x06088000, ...), the largest. The original's argument registers at each call: traced through the
function (mov #imm, mov.w/mov.l from the pool, mov Rm,Rn, add #imm; after a call r0-r7 unknown, r8-r14 kept), and a
register counts as set for the call only when written since the previous call (the delay slot included) with no
branch between: the original's compiler takes r4-r7 as lost across calls, so an argument it passes is set there.
The C's calls to an address pair with the original's calls to it in the same function in order; a function where
the counts differ is listed, not changed. A call gets the missing arguments (up to the callee's count, or the last
register the original sets, the smaller) only where the original sets each of them to a constant; otherwise it is
listed with what is known.

Scans the generated sources of a build (<build>/src/X1*.c: every function compiled, library copies included);
--apply edits the scene's own C (decomp/<disc>/scenes/x1*.c) at those calls. A call inside a library block (lib_*.c)
is listed with its copies' values: one edit there changes every copy.

    python -I tools/decomp/call_args.py [--disc S3|S1|S2|PD ...] [--apply] [FILE ...]

--own (13 Nov 2026) lists the same fault for calls to the scene file's own functions (its C, a library copy, or code
kept as the original's through FN()): the callee's count is its C's parameters capped by the argument registers its
original code reads before writing them; nothing is changed (the missing values are mostly the caller's variables).

--effects (26 Nov 2026, O106) compares EFFECT.BIN's built blocks (effects.py build: EFFECT_OUT/E<nn>.BIN) with the
originals call by call, in every function the build replaced with C, and lists the declarations (decomp/s3/effect's
CALLF macros) shorter than the callee's C (effect_scan below); nothing is changed.

    EFFECT_OUT=<build> python -I tools/decomp/call_args.py --effects [BLOCK ...] [--all] [--json FILE]
"""
import os, re, sys, glob, json, struct, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'emu'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
from paths import WORK
from disasm import Module
BASE = 0x0605E000
SLOTS = (0x06070000, 0x06070480)             # the export tables at 0x06070000 (X012 or X022)
ORIG_RE = re.compile(r'^ORIG\(0x([0-9A-Fa-f]{8})\)', re.M)
SIG_RE = re.compile(r'^ORIG\(0x([0-9A-Fa-f]{8})\)\s+([^;{]*?)\b(\w+)\s*\(([^)]*)\)', re.M)


def nparams(ps):
    ps = ps.strip()
    return 0 if ps in ('', 'void') else ps.count(',') + 1


X22_COUNTS = {}                              # slot -> X022's own count (a call named x022_ is counted by it)


SHARED = {}                                  # export slot -> {module: count} where several modules load at its base
SLOT_BASE = {}                               # export slot -> its module's base
OVERLAYS = (0x06078000, 0x06088000, 0x060A0000, 0x0028C000)   # scene_pipe.OVERLAY_BASES: the module differs per scene


def module_slots():
    """{slot: {module: registers read}} of every engine module's export table (12-byte thunks at the module's base,
    the base from Work/S3/<module>.BIN.setup, each target's count from the module's C, capped at 4); 0x06070000's
    (X012/X022) are export_slots()'s. 26 Nov 2026: before this only the engine functions' own addresses and the
    0x06070000 slots were counted, so a call through any other export slot was never checked: X027's blacksmith
    (export 0 at 0x06078000, the message in r4) and X026's deposit (export 3, the label in r5) had lost an argument in
    22 S3 scenes, drafted as X033's x033_new_game() / x033_apply_pending_exp(msg) (the Ghidra import maps X033 at
    0x06078000 for every scene)"""
    from disasm import exports
    out = {}
    for p in sorted(glob.glob(os.path.join(ROOT, 'decomp', 's3', 'x0[0-9][0-9]*.c'))):
        mod = os.path.basename(p)[:4].upper()
        setup = os.path.join(WORK, 'S3', mod + '.BIN.setup')
        if mod in {m for ms in out.values() for m in ms} or not os.path.exists(setup): continue
        base = next((int(ln.split()[1], 16) for ln in open(setup) if ln.startswith('BASE')), None)
        if base is None or base == 0x06070000: continue
        own = {}
        for q in glob.glob(os.path.join(ROOT, 'decomp', 's3', mod.lower() + '*.c')):
            for m in SIG_RE.finditer(open(q, encoding='utf-8').read()):
                own[int(m.group(1), 16)] = min(nparams(m.group(4)), 4)
        for off, tgt in exports(open(os.path.join(WORK, 'S3', mod + '.BIN'), 'rb').read()):
            if tgt in own:
                out.setdefault(base + off, {})[mod] = own[tgt]
                SLOT_BASE[base + off] = base
    return out


def engine_counts():
    """{address: registers read} for the engine functions with C (capped at 4), the export slots by X012/X022, every
    other module's export slots (module_slots()) by the larger count of the modules loading there (a file's own module
    at a base that isn't an overlay's: file_counts())"""
    out = {}
    for p in glob.glob(os.path.join(ROOT, 'decomp', 's3', '*.c')):
        for m in SIG_RE.finditer(open(p, encoding='utf-8').read()):
            out[int(m.group(1), 16)] = min(nparams(m.group(4)), 4)
    import scene_test
    x22, x12, _ = scene_test.export_slots()
    for slot in set(x22) | set(x12):
        out[slot] = min(max(x22.get(slot, ('', 0))[1], x12.get(slot, ('', 0))[1]), 4)
        if slot in x22: X22_COUNTS[slot] = min(x22[slot][1], 4)
    for slot, per in module_slots().items():
        if slot in out: continue
        out[slot] = max(per.values())
        if len(per) > 1: SHARED[slot] = per
    return out


def file_counts(disc, file, counts):
    """counts with the shared export slots of a base that isn't an overlay's (0x06054500: X007 in battles, X008 in the
    field; 0x06068000: X011, X021) taken from the module the file's Ghidra .setup maps there (S1/S2 battle files'
    0x060545C0 is X007's one-argument unit_vanish, not X008's two-argument export 16)"""
    p = os.path.join(WORK, disc + 'SC2', file + '.setup')
    mods = {}
    for ln in open(p) if os.path.exists(p) else []:
        q = ln.split()
        if len(q) >= 4 and q[0] == 'BLOCK': mods[q[1]] = int(q[3], 16)
    ch = {}
    for slot, per in SHARED.items():
        if SLOT_BASE[slot] in OVERLAYS: continue
        m = [k for k in per if mods.get(k) == SLOT_BASE[slot]]
        if len(m) == 1: ch[slot] = per[m[0]]
    return dict(counts, **ch) if ch else counts


def engine_params():
    """{address: parameters} of the engine functions with C, not capped, by their own address and by their modules'
    export thunks (a scene calls X003's export 32 at 0x06036980, which jumps to 0x0603A854); the shared slots at
    0x06070000 by the larger of X012's and X022's counts"""
    from disasm import exports, find_base
    sys.path.insert(0, os.path.join(ROOT, 'emu'))
    out = {}
    for p in glob.glob(os.path.join(ROOT, 'decomp', 's3', '*.c')):
        own = {int(m.group(1), 16): nparams(m.group(4)) for m in SIG_RE.finditer(open(p, encoding='utf-8').read())}
        out.update(own)
        b = os.path.join(WORK, 'S3', os.path.basename(p)[:-2].upper() + '.BIN')
        if not os.path.exists(b) or os.path.basename(p).startswith('1st'): continue
        d = open(b, 'rb').read()
        base = find_base(d)
        if base is None or base == 0x06070000: continue
        for off, tgt in exports(d):
            if tgt in own: out[base + off] = own[tgt]
    import scene_test
    x22, x12, _ = scene_test.export_slots()
    for slot in set(x22) | set(x12):
        out[slot] = max(x22.get(slot, ('', 0))[1], x12.get(slot, ('', 0))[1])
    return out


def call_count(body, s, tgt, counts):
    """the registers the callee of the call at body[s:] reads: a call the C names x022_... by X022's count at a shared
    export slot (the converter's judgement that X022 is loaded there; 9 Nov 2026: X022's actor_get reads r4 alone,
    X012's slot reads four), any other by the larger of the two"""
    name = body[s:body.index('(', s)].strip()
    if name.startswith('x022_') and tgt in X22_COUNTS: return X22_COUNTS[tgt]
    return counts.get(tgt, 0)


def names_of(text):
    """{name: address} of the unprototyped engine pointers the source defines (scene.h, and #defines in the text)"""
    h = open(os.path.join(ROOT, 'decomp', 's3', 'scenes', 'scene.h'), encoding='utf-8').read()
    out = {}
    for t in (h, text):
        for m in re.finditer(r'#define\s+(\w+)\s+\(\(\w+ \(\*\)\(\)\)\s*0x([0-9A-Fa-f]{8})\)', t):
            out[m.group(1)] = int(m.group(2), 16)
    return out


def sx(v, bits):
    return v - (1 << bits) if v >> (bits - 1) & 1 else v


RT_SHIFTS = {0x06020C6C: (0, 5), 0x06020D3C: (0, 5)}     # 1ST's variable shifts (r4 << / >> r5 in r0; r0, r5 changed)
RT_R4 = (0x06020DC0, 0x06020E0E)                         # its fixed shifts of r4 (GCC's ___ashiftrt_r4_N: r4 alone)
RT_DIV = (0x06020E14, 0x06021024)                        # its divides (r4 / r5 in r0; only r0-r3 changed)
PARAM = 1 << 40                                          # trace(incoming=True): PARAM + n, the incoming rn's value


def trace(code, start, end, pcs=False, pushes=None, tails=None, rt=False, incoming=False, multi=None):
    """[(target or None, {reg: value or None} of r4-r7 set for the call)] for each jsr/bsr reachable from start in
    [start, end), in address order. A data flow over the function's branches (9 Nov 2026; before, one straight pass
    that forgot everything at a branch, and decoded literal pools as code: S1 X1BTL112's actor_turn_to got r5 =
    -0x8000 before a branch, and data words made calls the C doesn't have): each instruction's state is the join of
    the paths reaching it, a register's value kept where every path agrees, a register "set for the call" where every
    path set it since its last call; only code reachable from the start is read. pushes ({}): each call's count of
    words pushed (mov.l Rm,@-r15) since the previous call on every path to it (its stack arguments; the prologue's
    saves not counted), where the paths agree. tails (a set, 26 Nov 2026, for GCC's code): a jmp @Rn to a known
    address (not a switch) or a bra out of [start, end) is a call too (a sibling call), its address added to tails,
    and GCC's switches (braf) go on in their cases. rt: a call to 1ST's shift helpers is no call, only the registers
    they change (RT_SHIFTS, RT_R4: both compilers keep r4-r7 across them), and a call to its divides (RT_DIV) leaves
    r4-r7 as they were (SHC calls it twice through r7 with r5 set once: ef_view). incoming: an argument register still
    holding the function's own incoming value at a call counts as passed (value PARAM + n): one compiler moves a
    parameter on to a call where the other leaves it in place (GCC's sibling calls). multi ({}): a jsr whose register
    is known on every path into it but not the same (SHC's tail merging: ef_end_fade's x014_fade(1) or
    sgl_word416_f2(3) through one jsr @r1) -> multi[pc] = the targets"""
    rd16 = lambda a: int.from_bytes(code[a - BASE:a - BASE + 2], 'big')
    body0 = start                                                    # after the prologue's saves of r8-r14 and pr
    while rd16(body0) & 0xFF0F == 0x2F06 and 8 <= rd16(body0) >> 4 & 15 <= 14 or rd16(body0) == 0x4F22: body0 += 2
    regs0 = {'push': 0, 'entry': 1}
    if incoming: regs0.update((r, PARAM + r) for r in range(4, 8))
    states, work, calls = {start: (regs0, frozenset())}, [start], {}
    passed = lambda regs, fresh, via: {r: regs.get(r) for r in range(4, 8)
                                       if r != via and (r in fresh or incoming and regs.get(r) == PARAM + r)}
    mod = Module(code, BASE)

    def step(pc, w, regs, fresh):
        if w & 0xFF0F == 0x2F06 and pc >= body0 and 'push' in regs: regs['push'] += 1
        exec_one(pc, w, regs, fresh, rd16, code)
        if tails is not None and pc >= body0:                       # GCC's frame words (r15 fixed after its
            if w & 0xFF00 == 0x1F00 or w & 0xFF0F == 0x2F02:         # prologue): a helper's address spilled there
                regs[('s', (w & 15) * 4 if w >> 12 == 1 else 0)] = regs.get(w >> 4 & 15)   # and called from it
            elif w & 0xF0F0 == 0x50F0 or w & 0xF0FF == 0x60F2:
                v = regs.get(('s', (w & 15) * 4 if w >> 12 == 5 else 0))
                if v is not None: regs[w >> 8 & 15] = v
            elif w >> 8 == 0x7F or w & 0xFF0F in (0x2F04, 0x2F05, 0x2F06) or w & 0xF0FF == 0x60F6:
                for key in [x for x in regs if isinstance(x, tuple)]: del regs[key]

    joins = {}

    def targets(pc, rn):
        """multi[pc]: rn's values on the paths joining at the jump or just before it (no write to rn between)"""
        if multi is None: return
        from disasm import decode
        q, c = pc, set()                                             # (the topmost join: below it the joined None
        while True:                                                  # flows on with the values)
            if len(joins.get((q, rn), ())) > 1: c = joins[(q, rn)]
            q -= 2
            if q < max(start, pc - 16) or rn in reads_writes(decode(rd16(q), q))[1]: break
        multi.pop(pc, None)
        if 1 < len(c) <= 4 and None not in c and all(v < PARAM for v in c): multi[pc] = c

    def merge(pc, regs, fresh):
        if not (start <= pc < end - 1): return                       # a jump out of the function: not followed
        if multi is not None:
            for r in range(15): joins.setdefault((pc, r), set()).add(regs.get(r))
        old = states.get(pc)
        fresh = frozenset(fresh)
        if old is None:
            states[pc] = (dict(regs), fresh); work.append(pc); return
        oregs, ofresh = old
        nregs = {r: v for r, v in oregs.items() if r in regs and regs[r] == v}
        nfresh = ofresh & fresh
        if nregs != oregs or nfresh != ofresh:
            states[pc] = (nregs, nfresh); work.append(pc)

    while work:
        pc = work.pop()
        regs, fresh = dict(states[pc][0]), set(states[pc][1])
        w = rd16(pc)
        rtk = None
        if rt and (w & 0xF0FF == 0x400B or w & 0xF000 == 0xB000):
            t = regs.get(w >> 8 & 15) if w & 0xF000 == 0x4000 else pc + 4 + sx(w & 0xFFF, 12) * 2
            rtk = RT_SHIFTS.get(t) or ((4,) if t is not None and RT_R4[0] <= t <= RT_R4[1] else None)
        if rtk:                                                      # a shift helper: its registers written
            step(pc + 2, rd16(pc + 2), regs, fresh)
            for r in rtk: regs[r] = None; fresh.add(r)
            merge(pc + 4, regs, fresh)
        elif w & 0xF0FF == 0x400B or w & 0xF000 == 0xB000:           # jsr @Rn / bsr: a call
            tgt = regs.get(w >> 8 & 15) if w & 0xF000 == 0x4000 else pc + 4 + sx(w & 0xFFF, 12) * 2
            if tgt is None and w & 0xF000 == 0x4000: targets(pc, w >> 8 & 15)
            step(pc + 2, rd16(pc + 2), regs, fresh)                  # the delay slot
            via = w >> 8 & 15 if w & 0xF000 == 0x4000 else None      # the register jumped through: not an argument
            args = passed(regs, fresh, via)
            # the pushed words are this call's stack arguments only when it gets all four register arguments too;
            # otherwise they wait for a later call (an outer call's arguments pushed before an inner call is made:
            # S1 X1BTL115's 0x02718480(..., x002_get_unit_record(a0), ...))
            pend = regs.get('push')
            full = regs.get('entry') or all(r in fresh for r in range(4, 8))   # (before the first call: the
                                                                                 # incoming parameters)
            k = pend if full else 0
            if pc in calls:                                          # reached again by another path: the join
                t0, a0 = calls[pc]
                args = {r: (v if a0[r] == v else None) for r, v in args.items() if r in a0}
                tgt = tgt if t0 == tgt else None
                if pushes is not None and pushes.get(pc) != k: k = None
            calls[pc] = (tgt, args)
            if rt and tgt in RT_DIV:                                 # 1ST's divides: r0-r3 alone changed
                for r in range(4): regs.pop(r, None)
                merge(pc + 4, regs, fresh - {0, 1, 2, 3})
                continue
            if pushes is not None: pushes[pc] = k
            for r in range(8): regs.pop(r, None)
            regs.pop('entry', None)
            regs['push'] = 0 if full else pend
            merge(pc + 4, regs, ())
        elif tails is not None and (w & 0xF0FF == 0x402B and not (w == 0x402B and mod.switch_table(pc))
                                    or w & 0xF000 == 0xA000 and not start <= pc + 4 + sx(w & 0xFFF, 12) * 2 < end):
            tgt = regs.get(w >> 8 & 15) if w & 0xF000 == 0x4000 else pc + 4 + sx(w & 0xFFF, 12) * 2
            if tgt is None and w & 0xF000 == 0x4000: targets(pc, w >> 8 & 15)
            step(pc + 2, rd16(pc + 2), regs, fresh)                  # a sibling call: the path ends in the callee
            via = w >> 8 & 15 if w & 0xF000 == 0x4000 else None
            args = passed(regs, fresh, via)
            if pc in calls:
                t0, a0 = calls[pc]
                args = {r: (v if a0[r] == v else None) for r, v in args.items() if r in a0}
                tgt = tgt if t0 == tgt else None
            calls[pc] = (tgt, args)
            tails.add(pc)
        elif tails is not None and w & 0xF0FF == 0x0023:            # braf: GCC's switch goes on in its cases
            step(pc + 2, rd16(pc + 2), regs, fresh)
            ks = (w >> 8 & 15,)                                      # (the distance; r0 may be reloaded after the
            for t in gcc_switch(rd16, pc, regs):                     # table's read: E59's x014_cam_point)
                merge(t, {r: v for r, v in regs.items() if r not in ks}, fresh - set(ks))
        elif w == 0x402B:                                            # jmp @r0: a switch goes on in its cases
            cases = mod.switch_table(pc) or (shc_switch(mod, pc, regs) if rt else [])
            for t, _ in cases:                                       # (9 Nov 2026: S1 X1BTL128 0x0605FD4C's calls
                merge(t, {r: v for r, v in regs.items() if r not in (0, 1, 2, 3)},     # all sit in a switch's cases)
                      fresh - {0, 1, 2, 3})
        elif w == 0x000B or w & 0xF0FF in (0x402B, 0x0023):          # rts / jmp / braf: the path ends
            continue
        elif w & 0xF000 == 0xA000:                                   # bra (delayed)
            step(pc + 2, rd16(pc + 2), regs, fresh)
            t = pc + 4 + sx(w & 0xFFF, 12) * 2
            cs = rt and BASE <= t < BASE + len(code) - 1 and rd16(t) == 0x402B and not mod.switch_table(t) \
                and mod.switch_table(pc)                             # (rt: SHC's switch split by a pool, its
            if cs:                                                   # jmp @r0 reached by this bra: E21 0x0604D218)
                for c, _ in cs: merge(c, {r: v for r, v in regs.items() if r not in (0, 1, 2, 3)}, fresh - {0, 1, 2, 3})
            else:
                merge(t, regs, fresh)
        elif w & 0xFF00 in (0x8900, 0x8B00):                         # bt / bf
            merge(pc + 2, regs, fresh); merge(pc + 4 + sx(w & 0xFF, 8) * 2, regs, fresh)
        elif w & 0xFF00 in (0x8D00, 0x8F00):                         # bt/s / bf/s: the delay slot on both paths
            step(pc + 2, rd16(pc + 2), regs, fresh)
            merge(pc + 4, regs, fresh); merge(pc + 4 + sx(w & 0xFF, 8) * 2, regs, fresh)
        else:
            step(pc, w, regs, fresh)
            merge(pc + 2, regs, fresh)
    return [((pc,) + calls[pc] if pcs else calls[pc]) for pc in sorted(calls)]


def shc_switch(mod, pc, regs):
    """disasm's switch_table (mova; mov.w @(r0,rN),rN; add rN,r0; jmp @r0) where the bound's register holds a value
    kept from before (cmp/hi r10,r1 with r10 = 3 set before a loop: E51 0x0604BA26), from the state at the jmp ->
    [(case address, table entry)]"""
    from disasm import decode
    if not all(mod.inside(pc - k) for k in (2, 4, 6)): return []
    mova, ld, add = (decode(mod.w(pc - k), pc - k) for k in (6, 4, 2))
    if mova.mn != 'mova' or ld.mn != 'mov.w' or not ld.ops.startswith('@(r0,') or add.mn != 'add': return []
    for k in range(8, 40, 2):
        x = decode(mod.w(pc - k), pc - k) if mod.inside(pc - k) else None
        if x is None or x.kind in ('ret', 'jumpr'): return []
        if x.mn == 'cmp/hi':
            ra = int(x.ops.split(',')[0][1:])
            if any(ra in reads_writes(decode(mod.w(c), c))[1] for c in range(pc - k + 2, pc, 2)): return []
            n = regs.get(ra)
            if not isinstance(n, int) or not 0 <= n < 255: return []
            out = []
            for i in range(n + 1):
                off = sx(mod.w(mova.target + 2 * i), 16)
                if not mod.inside(mova.target + off): return []
                out.append((mova.target + off, mova.target + 2 * i))
            return out
    return []


def gcc_switch(rd16, pc, regs=None):
    """the cases of GCC's switch at a braf (pc; 26 Nov 2026): mova @(T),r0; mov.b/mov.w @(r0,rI),rK; [extu.b/.w rK,rK;]
    [add rK,rK / shll rK;] braf rK, the index bounded before the mova by cmp/hi rA,rI with rA = n (n + 1 entries, each
    the distance from pc + 4): n is rA's value in REGS (the state at the braf) or the mov #n,rA before the cmp/hi in
    the same straight code -> [case address], [] for anything else"""
    q = pc - 2
    while q > pc - 30 and rd16(q) >> 8 != 0xC7: q -= 2
    if rd16(q) >> 8 != 0xC7: return []
    tab = ((q + 4) & ~3) + (rd16(q) & 0xFF) * 4
    k = rd16(pc) >> 8 & 15                                           # (other instructions scheduled between are passed)
    p, size, signed, scale = q + 2, 0, True, 1
    while p < pc:
        w = rd16(p)
        if w & 0xF00F in (0x000C, 0x000D) and w >> 8 & 15 == k: size = 1 + (w & 1)
        elif size and w & 0xF00F in (0x600C, 0x600D) and w >> 8 & 15 == k: signed = False
        elif size and (w & 0xF00F == 0x300C and w >> 8 & 15 == w >> 4 & 15 == k or w & 0xF0FF == 0x4000 | k << 8):
            scale *= 2                                               # (an add before the load scales the index)
        p += 2
    if not size: return []
    n = None
    from disasm import decode
    for b in range(q - 2, q - 34, -2):                               # the bound: cmp/hi rA,rI after mov #n,rA
        w = rd16(b)
        if w & 0xF00F == 0x3006:
            ra = w >> 4 & 15
            if regs and isinstance(regs.get(ra), int) and regs[ra] < 256 and \
                    not any(ra in reads_writes(decode(rd16(c), c))[1] for c in range(b + 2, pc, 2)):
                n = regs[ra] + 1; break
            for c in range(b - 2, b - 80, -2):                       # (the last write to rA, in straight code:
                if any(decode(rd16(x), x).mn in ('bra', 'braf', 'jmp', 'rts') for x in (c, c - 2)): break   # not
                if rd16(c) >> 12 == 0xE and rd16(c) >> 8 & 15 == ra: n = (rd16(c) & 0xFF) + 1; break   # past a
                if ra in reads_writes(decode(rd16(c), c))[1]: break                                   # jump)
            break
    if not n: return []
    out = []
    for i in range(n):
        v = rd16(tab + 2 * i) if size == 2 else rd16((tab + i) & ~1) >> (0 if (tab + i) & 1 else 8) & 0xFF
        if signed: v = sx(v, 8 * size)
        out.append(pc + 4 + v * scale)
    return out


CAST_CALL = re.compile(r'\(\s*\*\s*\(\s*\w+\s*\*\s*\)\s*0x([0-9A-Fa-f]{7,8})\s*\)\s*\(')   # (*(gh_code *)0x2431200)(


NAME_CAST_CALL = re.compile(r'\(\(\s*\w+\s*\(\*\)\(\)\s*\)\s*(\w+)\s*\)\s*\(')


def own_names(text):
    """{name: address} of the functions a source defines (ORIG(0x...) and LIB(FILE, 0x...) lines)"""
    out = {}
    for m in re.finditer(r'(?:ORIG\(0x([0-9A-Fa-f]{8})\)|LIB\(\w+,\s*0x([0-9A-Fa-f]{8})\))[^(;{]*?\b(\w+)\s*\(', text):
        out[m.group(3)] = int(m.group(1) or m.group(2), 16)
    return out


def stack_short(disc, files):
    """calls in the scene C passing fewer arguments than the original pushes for them: a call's stack arguments (fifth
    on) are the words pushed since the previous call on every path to it (trace()'s pushes), capped by the callee's
    parameter count where it has C (its own file's, or the engine's by address or export thunk); the C's calls pair
    with the original's to the same address in order, per function (9 Nov 2026: S2's temples stopped because the C
    passed four arguments to SF3X's cart loader 0x02431200, which takes six, the last two on the stack; S1 X1BTL128's
    f_0605FD4C passed four to its own seven-argument f_060611C0). [dict(file, func, src, line, call, tgt, n, k)]"""
    srcd, origd, cache = folders(disc)
    out = []
    params = engine_params()                    # a callee with C reads only its parameters: the original's extra
    for p in sorted(glob.glob(os.path.join(srcd, 'X1*.c'))):   # pushed words are unused (9 Nov 2026: scenes push a
        file = os.path.basename(p)[:-2].upper() + '.BIN'        # fifth word for X003's 4-parameter cursor_new)
        if files and file not in files: continue
        op = os.path.join(origd, file)
        if not os.path.exists(op): continue
        code = open(op, 'rb').read()
        text = open(p, encoding='utf-8').read()
        names = names_of(text)
        names.update(own_names(text))           # the file's own functions by name too (9 Nov 2026: S1 X1BTL128's
        starts = starts_of(cache, file, code)   # f_0605FD4C called its 7-argument f_060611C0 with 4)
        own = {int(m.group(1), 16): nparams(m.group(4)) for m in SIG_RE.finditer(text)}
        marks = [(m.start(), int(m.group(1), 16)) for m in ORIG_RE.finditer(text)]
        for i, (pos, a) in enumerate(marks):
            stop = marks[i + 1][0] if i + 1 < len(marks) else len(text)
            body = text[pos:stop]
            cs = calls_in(body, names)
            for m in NAME_CAST_CALL.finditer(body):    # ((s32 (*)())f_060611C0)(...)
                if m.group(1) not in names: continue
                j, d = m.end(), 1
                while d and j < len(body):
                    d += (body[j] == '(') - (body[j] == ')'); j += 1
                cs.append((m.start(), j, names[m.group(1)], body[m.end():j - 1]))
            for m in CAST_CALL.finditer(body):
                j, d = m.end(), 1
                while d and j < len(body):
                    d += (body[j] == '(') - (body[j] == ')'); j += 1
                cs.append((m.start(), j, int(m.group(1), 16), body[m.end():j - 1]))
            cs.sort()
            if not cs: continue
            fend = min([s for s in starts if s > a] + [BASE + len(code)])
            # stack arguments: the words pushed since the previous call on every path to the call (the delay slot
            # included; 9 Nov 2026, before: pushed in address order and popped right after, which missed a switch's
            # cases and the original's pops gathered after several calls, S1 X1BTL128 0x0605FD4C)
            oc, pushed = [], {}
            for pc, tgt, _ in trace(code, a, fend, pcs=True, pushes=pushed):
                oc.append((tgt, pushed.get(pc) or 0))
            for tgt in {c[2] for c in cs}:
                mine = [c for c in cs if c[2] == tgt]
                theirs = [k for t, k in oc if t == tgt]
                if len(mine) != len(theirs): continue                       # unpaired: the register scan lists those
                want = own.get(tgt, params.get(tgt))
                for (s, e, _, args), k in zip(mine, theirs):
                    if k and want is not None: k = max(0, min(k, want - 4))
                    if k and nargs(args) < 4 + k:
                        src, ln = where(text, pos)
                        out.append(dict(file=file, func=a, src=src, line=ln + body[:s].count('\n'), call=body[s:e],
                                        tgt=tgt, n=nargs(args), k=k))
    return out


FN_DEF = re.compile(r'#define\s+(\w+)\s+\(\(\w+ \(\*\)\(\)\)\s*FN\(0x([0-9A-Fa-f]{8})\)\)')   # a file's own address
REG_RE = re.compile(r'\br(\d+)\b')
PURE_WRITES = {'mov', 'mov.b', 'mov.w', 'mov.l', 'mova', 'movt', 'extu.b', 'extu.w', 'exts.b', 'exts.w', 'neg', 'not',
               'swap.b', 'swap.w', 'sts', 'stc', 'negc'}
READ_ONLY = {'cmp/eq', 'cmp/hs', 'cmp/ge', 'cmp/hi', 'cmp/gt', 'tst', 'cmp/str', 'cmp/pz', 'cmp/pl', 'div0s', 'mul.l',
             'mulu.w', 'muls.w', 'dmulu.l', 'dmuls.l', 'lds', 'ldc', 'jmp', 'jsr', 'braf', 'bsrf'}


def reads_writes(i):
    """(registers read, registers written) by an instruction (disasm.decode's Insn), from its operands"""
    ops = str(i.ops)
    parts = [p.strip() for p in re.split(r',(?![^(]*\))', ops)] if ops else []
    rd, wr = set(), set()
    if not parts: return rd, wr
    for p in parts[:-1]:
        rd.update(int(x) for x in REG_RE.findall(p))
        if '@' in p and '+' in p: wr.update(int(x) for x in REG_RE.findall(p))      # @Rm+
    last = parts[-1]
    m = re.fullmatch(r'r(\d+)', last)
    if m:
        wr.add(int(m.group(1)))
        if i.mn not in PURE_WRITES or len(parts) == 1 and i.mn != 'movt':           # add, shifts ... read it too
            rd.add(int(m.group(1)))                                  # (movt Rn only writes: ef_handle_new, 26 Nov)
    else:
        rd.update(int(x) for x in REG_RE.findall(last))                            # a store's address register
        if '@-' in last: wr.update(int(x) for x in REG_RE.findall(last))
    if i.mn in READ_ONLY or i.mn in ('lds.l', 'ldc.l', 'mac.w', 'mac.l', 'tas.b'):
        rd.update(int(x) for x in REG_RE.findall(ops))
        if i.mn in READ_ONLY: wr.clear()
    return rd, wr


def args_read(code, start, end):
    """the argument registers (r4-r7) the original function at start reads before writing them on some path (a call
    reads none and leaves r0-r7 unknown; only code reachable from start, up to end): its register-argument count is the
    highest of them - 3 (13 Nov 2026)"""
    from disasm import decode
    rd16 = lambda a: int.from_bytes(code[a - BASE:a - BASE + 2], 'big')
    states, work, found, n = {start: frozenset()}, [start], set(), 0

    def merge(pc, written):
        if not (start <= pc < end - 1): return
        old = states.get(pc)
        if old is None: states[pc] = frozenset(written); work.append(pc); return
        new = old & written
        if new != old: states[pc] = new; work.append(pc)

    def eff(pc, written):
        r, w = reads_writes(decode(rd16(pc), pc))
        found.update(x for x in r if 4 <= x <= 7 and x not in written)
        return set(written) | w

    while work and n < 20000:
        n += 1
        pc = work.pop()
        written = set(states[pc])
        w = rd16(pc)
        if w & 0xF0FF == 0x400B or w & 0xF000 == 0xB000 or w & 0xF0FF == 0x0003:     # jsr / bsr / bsrf
            if w & 0xF000 == 0x4000 and 4 <= w >> 8 & 15 <= 7 and w >> 8 & 15 not in written: found.add(w >> 8 & 15)
            merge(pc + 4, eff(pc + 2, written) | set(range(8)))
        elif w == 0x000B or w & 0xF0FF in (0x402B, 0x0023):                           # rts / jmp / braf
            if w != 0x000B: eff(pc, written)
            eff(pc + 2, written)
        elif w & 0xF000 == 0xA000:                                                    # bra
            merge(pc + 4 + sx(w & 0xFFF, 12) * 2, eff(pc + 2, written))
        elif w & 0xFF00 in (0x8900, 0x8B00):                                          # bt / bf
            merge(pc + 2, written); merge(pc + 4 + sx(w & 0xFF, 8) * 2, written)
        elif w & 0xFF00 in (0x8D00, 0x8F00):                                          # bt/s / bf/s
            written = eff(pc + 2, written)
            merge(pc + 4, written); merge(pc + 4 + sx(w & 0xFF, 8) * 2, written)
        else:
            merge(pc + 2, eff(pc, written))
    return max(found) - 3 if found else 0


def own_short(disc, files):
    """calls in the scene C to the file's OWN functions (C in the file or a library copy, or code kept as the original's
    through FN()) passing fewer register arguments than the callee reads - its C parameters, capped by the registers
    its original code reads before writing them (args_read) - where the original sets the missing registers for the
    call (13 Nov 2026: S1 X1BTL118's f_06060C48(iVar12) dropped sc_unit_home's two out-pointers; the C left
    0x060415A8, X005's END script word, in r5 and the unit's x was written there: Complete S1's battle 0x12 ended in an
    undefined instruction. The register scan above only knows the engine's functions). Listed, not changed: the values
    are mostly the caller's variables. [dict(file, func, src, line, call, tgt, n, want, regs)]"""
    srcd, origd, cache = folders(disc)
    out = []
    for p in sorted(glob.glob(os.path.join(srcd, 'X1*.c'))):
        file = os.path.basename(p)[:-2].upper() + '.BIN'
        if files and file not in files: continue
        op = os.path.join(origd, file)
        if not os.path.exists(op): continue
        code = open(op, 'rb').read()
        text = open(p, encoding='utf-8').read()
        names = own_names(text)
        names.update({m.group(1): int(m.group(2), 16) for m in FN_DEF.finditer(text)})
        own = {int(m.group(1), 16): min(nparams(m.group(4)), 4) for m in SIG_RE.finditer(text)}
        starts = starts_of(cache, file, code)
        marks = [(m.start(), int(m.group(1), 16)) for m in ORIG_RE.finditer(text)]
        reads = {}
        for k, (pos, a) in enumerate(marks):
            body = text[pos:marks[k + 1][0] if k + 1 < len(marks) else len(text)]
            cs = [c for c in calls_in(body, names) if BASE <= c[2] < BASE + len(code)]
            if not cs: continue
            fend = min([s for s in starts if s > a] + [BASE + len(code)])
            oc = trace(code, a, fend)
            for tgt in sorted({c[2] for c in cs}):
                if tgt not in reads:
                    reads[tgt] = args_read(code, tgt, min([s for s in starts if s > tgt] + [BASE + len(code)]))
                want = min(own.get(tgt, 4), reads[tgt])
                mine = [c for c in cs if c[2] == tgt]
                theirs = [r for t, r in oc if t == tgt]
                if len(mine) != len(theirs): continue                # unpaired: not judged
                for (s, e, _, args), regs in zip(mine, theirs):
                    have = nargs(args)
                    run = 0
                    while 4 + run in regs: run += 1
                    if have >= min(want, run): continue
                    src, ln = where(text, pos)
                    out.append(dict(file=file, func=a, src=src, line=ln + body[:s].count('\n'), call=body[s:e],
                                    tgt=tgt, n=have, want=min(want, run),
                                    regs={r: regs[r] for r in range(4 + have, 4 + min(want, run))}))
    return out


def exec_one(pc, w, regs, fresh, rd16, code):
    """one instruction's effect on the tracked registers: a constant loaded or moved, or written with an unknown value"""
    rd32 = lambda a: int.from_bytes(code[a - BASE:a - BASE + 4], 'big')
    if True:
        n, m = w >> 8 & 15, w >> 4 & 15
        top = w >> 12
        if top == 0xE: regs[n] = sx(w & 0xFF, 8) & 0xFFFFFFFF; fresh.add(n)
        elif top == 0x9: regs[n] = sx(rd16(pc + 4 + (w & 0xFF) * 2), 16) & 0xFFFFFFFF; fresh.add(n)
        elif top == 0xD: regs[n] = rd32(((pc + 4) & ~3) + (w & 0xFF) * 4); fresh.add(n)
        elif w & 0xF00F == 0x6003:                                   # mov Rm,Rn
            regs[n] = regs.get(m); fresh.add(n)
        elif top == 0x7:                                             # add #imm,Rn
            regs[n] = None if regs.get(n) is None or regs[n] >> 32 else (regs[n] + sx(w & 0xFF, 8)) & 0xFFFFFFFF
            fresh.add(n)                                             # (>> 32: trace's PARAM marks)
        elif top == 0x6 or top == 0x5 or (top == 0x3 and w & 15 not in (0, 2, 3, 6, 7)) \
                or (top == 0x2 and w & 15 in (0x9, 0xA, 0xB, 0xD, 0xE, 0xF)) \
                or (top == 0x0 and w & 15 in (0x2, 0x7, 0xA, 0xC, 0xD, 0xE)) \
                or (top == 0x4 and (w & 0xFF) in (0x00, 0x01, 0x04, 0x05, 0x08, 0x09, 0x18, 0x19, 0x28, 0x29, 0x20,
                                                  0x21, 0x24, 0x25, 0x10, 0x11, 0x15, 0x0A, 0x1A, 0x2A, 0x06, 0x16,
                                                  0x26, 0x02, 0x12, 0x22)):
            regs[n] = None; fresh.add(n)                             # written, value unknown
        elif top == 0x4 and (w & 0xFF) in (0x0C, 0x0D, 0x0E, 0x0F, 0x1C, 0x2C, 0x3C, 0x4C, 0x0E, 0x1E, 0x2E, 0x07, 0x17, 0x27):
            pass
        elif w >> 8 in (0xC4, 0xC5, 0xC6, 0xC7, 0xC9, 0xCA, 0xCB, 0xCD, 0xCE, 0xCF, 0x84, 0x85) or w >> 8 == 0xC9:
            regs[0] = None; fresh.add(0)
        elif top == 0x0 and w & 0xFF in (0x29,):                     # movt Rn
            regs[n] = None; fresh.add(n)


def calls_in(body, names):
    """[(start, end, address, args text)] of the body's calls through the names (or a raw pointer cast)"""
    pat = re.compile(r'(?<![\w.])(?:(' + '|'.join(map(re.escape, sorted(names, key=len, reverse=True))) +
                     r')|\(\(\w+ \(\*\)\(\)\)\s*0x([0-9A-Fa-f]{8})\))\s*\(') if names else None
    out = []
    for m in (pat.finditer(body) if pat else ()):
        ls = body.rfind(chr(10), 0, m.start()) + 1
        if body[ls:m.start()].lstrip().startswith('#'): continue       # a #define naming the pointer
        i, d = m.end(), 1
        while d and i < len(body):
            d += (body[i] == '(') - (body[i] == ')'); i += 1
        a = names[m.group(1)] if m.group(1) else int(m.group(2), 16)
        out.append((m.start(), i, a, body[m.end():i - 1]))
    return out


def nargs(a):
    d, n, any_ = 0, 0, False
    for ch in a:
        d += (ch == '(') - (ch == ')')
        if ch == ',' and d == 0: n += 1
        if not ch.isspace(): any_ = True
    return n + 1 if any_ else 0


def cval(v):
    v = sx(v, 32)
    return f'-0x{-v:X}' if v < 0 else f'0x{v:X}'


def folders(disc):
    """(generated sources, originals, analysis cache) of a disc's scene build"""
    import scenes
    # SCENES_OUT on any disc (9 Nov 2026: fixers building in their own folder on S1/S2/PD saw the main build's sources)
    build = os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', disc, 'scenes')
    orig, cache = scenes.folders(disc)
    return os.path.join(build, 'src'), orig, cache


def starts_of(cache, file, code):
    try:
        return sorted(int(e, 16) for e in json.load(open(os.path.join(cache, file + '.json')))['funcs'])
    except (OSError, ValueError, KeyError):
        import scenes
        return sorted(scenes.find_functions(code).funcs)


def scan(disc, files, counts):
    """[(file, function, call index, source path, line, call text, address, C args, callee count, original's regs,
    verdict, new call text or None)]"""
    srcd, origd, cache = folders(disc)
    out = []
    for p in sorted(glob.glob(os.path.join(srcd, 'X1*.c'))):
        file = os.path.basename(p)[:-2].upper() + '.BIN'
        if files and file not in files: continue
        op = os.path.join(origd, file)
        if not os.path.exists(op): continue
        code = open(op, 'rb').read()
        text = open(p, encoding='utf-8').read()
        fc = file_counts(disc, file, counts)
        names = {n: a for n, a in names_of(text).items() if a in fc}
        starts = starts_of(cache, file, code)
        marks = [(m.start(), int(m.group(1), 16)) for m in ORIG_RE.finditer(text)]
        lines = [0] + [m.start() for m in re.finditer(r'\n', text)]
        for i, (pos, a) in enumerate(marks):
            stop = marks[i + 1][0] if i + 1 < len(marks) else len(text)
            body = text[pos:stop]
            cs = calls_in(body, names)
            short = [c for c in cs if nargs(c[3]) < call_count(body, c[0], c[2], fc)]
            if not short: continue
            fend = min([s for s in starts if s > a] + [BASE + len(code)])
            oc = trace(code, a, fend)
            src, ln = where(text, pos)
            for k, (s, e, tgt, args) in enumerate(cs):
                if (s, e, tgt, args) not in short: continue
                mine = [c for c in cs if c[2] == tgt]
                theirs = [r for t, r in oc if t == tgt]
                idx = mine.index((s, e, tgt, args))
                call = body[s:e]
                cl = ln + body[:s].count('\n')
                rec = dict(file=file, func=a, k=idx, src=src, line=cl, call=call, tgt=tgt, n=nargs(args),
                           want=call_count(body, s, tgt, fc), regs=None, verdict='', new=None)
                if len(mine) != len(theirs):
                    rec['verdict'] = f'unpaired: {len(mine)} C calls to {tgt:08X}, {len(theirs)} in the original'
                    out.append(rec); continue
                regs = theirs[idx]; rec['regs'] = regs
                have = nargs(args)
                # the arguments the original passes: the run of registers it sets from r4 up (r4.. -> 1..); one set
                # above a register it leaves alone is scratch, not an argument (9 Nov 2026: X022's actor_get(32) with
                # r7 set and r5 not, counted by X012's four parameters at the shared slot)
                run = 0
                while 4 + run in regs: run += 1
                top = max(run, have)
                need = min(rec['want'], top)
                if need <= have:
                    rec['verdict'] = 'the original sets no more registers for it'
                    out.append(rec); continue
                miss = [r for r in range(4 + have, 4 + need)]
                if any(regs.get(r) is None for r in miss):
                    rec['verdict'] = 'not constants: ' + ', '.join(f'r{r}' + ('' if r in regs else ' (not set)') for r in miss
                                                                  if regs.get(r) is None)
                    out.append(rec); continue
                extra = ', '.join(cval(regs[r]) for r in miss)
                head = call[:len(call) - len(args) - 1]                     # up to the call's own '(' (a cast's
                rec['new'] = head + (args + ', ' if args.strip() else '') + extra + ')'   # parentheses come first)
                rec['verdict'] = 'fix'
                out.append(rec)
    return out


def pushes_args(code, start, end):
    """the original function could pass a stack argument: it has a frame (add #-n,r15 in the prologue), or after the
    prologue pushes a word (mov.l Rm,@-r15, SHC's usual way, popped after the call by add #4n,r15) or stores anything
    through r15 (a frame's outgoing area: mov.x Rm,@r15 / @(disp,r15), mov.x R0,@(disp,r15)). Only a function with
    none of these passes no argument past the fourth (8 Nov 2026: pushes alone missed X003 print_number's fifth,
    stored at @r15)"""
    prologue = True
    for pc in range(start, end - 1, 2):
        w = int.from_bytes(code[pc - BASE:pc - BASE + 2], 'big')
        if prologue and (w & 0xFF0F == 0x2F06 and 8 <= w >> 4 & 15 <= 14 or w == 0x4F22): continue   # saves of r8-r14, pr
        prologue = False
        if w >> 8 == 0x7F and w & 0x80: return True                              # a frame (add #-n,r15)
        if w & 0xFF0F in (0x2F06, 0x2F05, 0x2F04, 0x2F02, 0x2F01, 0x2F00): return True   # pushes, @r15 stores
        if w >> 8 == 0x1F or w >> 4 in (0x81F, 0x80F): return True                # @(disp,r15) stores
    return False


SIMPLE = re.compile(r'\s*-?\w+\s*')


def trims(disc, files):
    """[(file, function, source, line, call text, new text)]: engine calls passing more than four arguments in a
    function whose original pushes none (pushes_args()): the arguments from the fifth on dropped where each is a plain
    name or number (the drafts' in_pr, unaff_r14, param_N). The original passed nothing there, so a callee reading a
    fifth argument reads the caller's frame in both builds; in C each such argument costs a push and the frame's
    adjustment (8 Nov 2026: PD's shared 0x0606000C, 752 bytes of C for a 664-byte slot in 9 files, passes in_pr and
    unaff_r11 to seven calls)."""
    srcd, origd, cache = folders(disc)
    out = []
    for p in sorted(glob.glob(os.path.join(srcd, 'X1*.c'))):
        file = os.path.basename(p)[:-2].upper() + '.BIN'
        if files and file not in files: continue
        op = os.path.join(origd, file)
        if not os.path.exists(op): continue
        code = open(op, 'rb').read()
        text = open(p, encoding='utf-8').read()
        names = names_of(text)
        names.update(own_names(text))           # the file's own functions by name too (9 Nov 2026: S1 X1BTL128's
        starts = starts_of(cache, file, code)   # f_0605FD4C called its 7-argument f_060611C0 with 4)
        marks = [(m.start(), int(m.group(1), 16)) for m in ORIG_RE.finditer(text)]
        for i, (pos, a) in enumerate(marks):
            stop = marks[i + 1][0] if i + 1 < len(marks) else len(text)
            body = text[pos:stop]
            cs = [c for c in calls_in(body, names) if nargs(c[3]) > 4]
            if not cs: continue
            fend = min([s for s in starts if s > a] + [BASE + len(code)])
            if pushes_args(code, a, fend): continue
            src, ln = where(text, pos)
            for s, e, tgt, args in cs:
                parts, d, cur = [], 0, ''
                for ch in args:
                    d += (ch == '(') - (ch == ')')
                    if ch == ',' and d == 0: parts.append(cur); cur = ''
                    else: cur += ch
                parts.append(cur)
                if not all(SIMPLE.fullmatch(x) for x in parts[4:]): continue
                call = body[s:e]
                new = call[:call.index('(') + 1] + ','.join(parts[:4]) + ')'
                out.append(dict(disc=disc, file=file, func=a, src=src, line=ln + body[:s].count('\n'), call=call, new=new))
    return out


PLACEHOLDER = re.compile(r'\b(extraout_\w+|unaff_\w+|in_(?:pr|gbr|mach|macl|r\d+|stack_\w+))\b')


def placeholders(disc, files, counts):
    """reads of Ghidra's register placeholders (extraout_rN: a register after a call, unaff_rN / in_rN / in_pr: one
    the function never set; in C an unset local, so whatever GCC's register holds): [(file, function, source, line,
    text, how)]. Not counted: declarations, assignments to them, and arguments past the count an engine function
    reads (the drafts pass in_pr, unaff_r14 there: never read). Such a read is right only by luck, until a change moves
    GCC's registers (8 Nov 2026: S2 X1SO_1FA 0x0605E52C read extraout_r3 as a pointer after the shift helper 0x06020DF4)."""
    srcd, origd, cache = folders(disc)
    out = []
    for p in sorted(glob.glob(os.path.join(srcd, 'X1*.c'))):
        file = os.path.basename(p)[:-2].upper() + '.BIN'
        if files and file not in files: continue
        text = open(p, encoding='utf-8').read()
        names = {n: a for n, a in names_of(text).items() if a in counts}
        marks = [(m.start(), int(m.group(1), 16)) for m in ORIG_RE.finditer(text)]
        for i, (pos, a) in enumerate(marks):
            stop = marks[i + 1][0] if i + 1 < len(marks) else len(text)
            body = text[pos:stop]
            if not PLACEHOLDER.search(body): continue
            harmless = []                            # [start, end) of call arguments past the callee's count
            for s, e, tgt, args in calls_in(body, names):
                cnt = counts.get(tgt, 4)                 # a pointer of no known count: the four registers
                lo = body.index('(', s) + 1
                d, k, at = 0, 0, lo
                for j in range(lo, e - 1):
                    ch = body[j]
                    d += (ch == '(') - (ch == ')')
                    if ch == ',' and d == 0:
                        k += 1
                        if k == cnt: at = j; break
                if k >= cnt: harmless.append((at, e))
            for m in PLACEHOLDER.finditer(body):
                ls = body.rfind(chr(10), 0, m.start()) + 1
                le = body.find(chr(10), m.end()); le = len(body) if le < 0 else le
                line = body[ls:le]
                if re.match(r'\s*[\w ]+?\**\s*' + re.escape(m.group(1)) + r'\s*(;|=(?!=))', line) \
                        and re.match(r'\s*[A-Za-z_]\w*[\s*]', line) and not line.lstrip().startswith('return'):
                    continue                                 # declared (with an initializer too)
                if re.match(r'\s*=(?!=)', body[m.end():]) and not re.search(r'[\w)\]]\s*$', body[ls:m.start()].strip()[-1:] or ''):
                    if body[ls:m.start()].strip() == '': continue                                        # assigned
                if any(lo <= m.start() < hi for lo, hi in harmless): continue
                src, ln = where(text, pos)
                out.append(dict(disc=disc, file=file, func=a, src=src, line=ln + body[:m.start()].count('\n'),
                                name=m.group(1), text=line.strip()[:120]))
    return out


def where(text, pos):
    """(source path, line) of a position in a generated source, by its #line markers"""
    best = None
    for m in re.finditer(r'^#line (\d+) "([^"]+)"', text[:pos], re.M):
        best = m
    if not best: return None, None
    return best.group(2), int(best.group(1)) + text[best.end():pos].count('\n') - 1


# ---- EFFECT.BIN's blocks (26 Nov 2026, O106) ------------------------------------------------------------------------
# The blocks' C (decomp/s3/effect) calls 1ST, X014 and X002 through prototyped CALLF declarations (effect.h, a block's
# own #defines), not scene.h's unprototyped pointers: a call can't pass fewer arguments than its declaration, but the
# declaration can be shorter than what the callee reads, and the scene scan above never read these files. Block 66's
# x014_exp49(0, 48, 0xC3FF) to X014 export 49 (x014_hit_flash(side, a, b, c)) left r7, the original's 11, to whatever
# the register held. --effects compares each built block (effects.py build: EFFECT_OUT/E<nn>.BIN) with the original
# call by call, in every function the build replaced with C: both traced (trace(); GCC's sibling calls counted as
# calls), the calls paired by callee in address order after those with the same registers and values are set aside.
# Listed: a register the original sets and the C's code doesn't (below the callee's count: a missing argument; at or
# above it: the original's leftover, not read), a constant that differs, a callee called a different number of
# times; and every declaration with fewer parameters than the callee's C, or than the original's stack words.
EF_DECL = re.compile(r'^#define\s+(\w+)\s+CALLF\((?:FN1ST\()?0x([0-9A-Fa-f]{8})\)?\s*,\s*([^,]+?)\s*,\s*\(([^()]*)\)\)',
                     re.M)


def effect_decls():
    """{address: {(name, parameters, file)}} of the effect C's CALLF declarations"""
    out = collections.defaultdict(set)
    for p in sorted(glob.glob(os.path.join(ROOT, 'decomp', 's3', 'effect', '*.[ch]'))):
        for m in EF_DECL.finditer(open(p, encoding='utf-8').read()):
            out[int(m.group(2), 16)].add((m.group(1), nparams(m.group(4)), os.path.basename(p)))
    return out


def export_table(data, base, limit=0x800):
    """{slot address: target} of a module's export thunks (d001 402b 0009 0009 <target>) in its first LIMIT bytes
    (disasm.exports reads 0x400: X014's 133-entry table runs to 0x63C, its exports 86-91 past 0x400)"""
    return {base + o: struct.unpack_from('>I', data, o + 8)[0] for o in range(0, min(len(data) - 12, limit), 4)
            if data[o:o + 8] == b'\xd0\x01\x40\x2b\x00\x09\x00\x09'}


def effect_counts():
    """{address: parameters (not capped)} of the engine functions with C the blocks can call: 1ST's by address; each
    module's functions and export slots (each slot by its target's C) where the module's base is its own, and X014's
    at 0x06088000 (the overlay base it shares with X016-X018, X032, X035: during a combat scene it is X014)"""
    mods = collections.defaultdict(dict)
    for p in glob.glob(os.path.join(ROOT, 'decomp', 's3', '*.c')):
        f = os.path.basename(p)
        if not re.match(r'(1st|x\d\d\d)', f): continue
        mods['1ST' if f.startswith('1st') else f[:4].upper()].update(
            (int(m.group(1), 16), nparams(m.group(4))) for m in SIG_RE.finditer(open(p, encoding='utf-8').read()))
    out = dict(mods.pop('1ST'))
    base, at = {}, collections.defaultdict(list)
    for mod in mods:
        setup = os.path.join(WORK, 'S3', mod + '.BIN.setup')
        b = next((int(ln.split()[1], 16) for ln in open(setup) if ln.startswith('BASE')), None) \
            if os.path.exists(setup) else None
        if b is not None: base[mod] = b; at[b].append(mod)
    for mod, b in base.items():
        if len(at[b]) > 1 and mod != 'X014': continue
        own = mods[mod]
        out.update(own)
        for slot, tgt in export_table(open(os.path.join(WORK, 'S3', mod + '.BIN'), 'rb').read(), b).items():
            if tgt in own: out[slot] = own[tgt]
    return out


def pv(v):
    """a traced value for the listing: ?, the function's incoming rn (trace's PARAM), or the constant"""
    return '?' if v is None else f'incoming r{v - PARAM}' if v >> 32 else cval(v)


def ef_helper(t):
    """1ST's compiler runtime shifts (decomp/s3/1st_rt.c, conventions of their own): SHC's code calls them where GCC's
    has its own instructions, so they aren't paired"""
    return t is not None and 0x06020C6C <= t < 0x06020E14


def effect_scan(blocks=None):
    """[dict(block, func, name, src, line, kind, pc, tgt, note)] for the built blocks (EFFECT_OUT), as above. kind:
    'missing' (a register below the callee's count the original sets, the C's code not), 'value' (a constant that
    differs), 'unpaired' (a different number of calls to the callee), 'unread' (the original sets a register at or
    past the callee's count: its leftover), 'extra' (the C's code sets one the original doesn't), 'leftover' (a
    register the callee reads that neither sets: the original's own oddity, junk on the PC), 'decl' (a declaration
    shorter than the callee's C or the original's stack words)"""
    global BASE
    import effects
    bl = effects.Blocks()
    names = effects.engine_names()
    counts = effect_counts()
    decls = effect_decls()
    out, ndone, ncalls, stk = [], 0, 0, collections.defaultdict(set)
    first, lib = open(os.path.join(WORK, 'S3', '1ST.BIN'), 'rb').read(), {}
    keep, BASE = BASE, effects.BASE
    try:
        for n in [effects.bname(b) for b in blocks] if blocks else sorted(bl.data):
            p = os.path.join(effects.OUT, n + '.BIN')
            if not (os.path.exists(p) and os.path.exists(os.path.join(effects.OUT, n + '.txt'))): continue
            hyb, org, fs = open(p, 'rb').read(), bl.data[n], bl.funcs[n]
            built = effects.built_copies(n)
            back = {at: a for a, (c, at) in built.items() if at != a}
            sp = os.path.join(effects.OUT, 'src', n + '.c')
            text = open(sp, encoding='utf-8').read() if os.path.exists(sp) else ''
            defs = {int(m.group(1), 16): (m.start(), m.group(2)) for m in
                    re.finditer(r'^ORIG\(0x([0-9A-Fa-f]{8})\)(?:\s*__attribute__\(\(.*?\)\))*[^(;{]*?(\w+)\s*\(', text,
                                re.M)}
            own = {}

            def want(t):
                """the callee's register count: (the block's own) what its original code reads, or passes on to a
                call of its own untouched; else its C's; else (1ST's library, no C) what its code reads"""
                if t is not None and t not in counts and 0x06004000 <= t < 0x06004000 + len(first) and t not in lib:
                    global BASE
                    BASE = 0x06004000
                    lib[t] = args_read(first, t, t + 0x800)
                    BASE = effects.BASE
                if t in lib: return lib[t]
                if t is not None and effects.BASE <= t < effects.AREA_END:
                    if t not in fs: return None
                    if t not in own:                                 # (passed on: to a callee that reads it)
                        on = [r for _, t2, g in trace(org, t, fs[t]['end'], pcs=True, rt=True, incoming=True)
                              for r, v in g.items() if v == PARAM + r and r - 4 < (
                                  args_read(org, t2, fs[t2]['end']) if t2 in fs else counts.get(t2, 0))]
                        own[t] = max([args_read(org, t, fs[t]['end'])] + [r - 3 for r in on])
                    return own[t]
                return counts.get(t)

            def nm(t):
                if t is None: return '(through a register)'
                return names.get((n, t)) or names.get(t) or f'{t:08X}'

            for a, (c, at) in sorted(built.items()):
                if a not in fs: continue
                ndone += 1
                pos, fname = defs.get(a, (None, f'f_{a:08X}'))
                src, line = where(text, pos) if pos is not None else (None, None)
                rec = dict(block=n, func=a, name=fname, src=src and os.path.basename(src), line=line)
                pushes, tails, multi = {}, set(), {}
                oc = trace(org, a, fs[a]['end'], pcs=True, pushes=pushes, rt=True, incoming=True, multi=multi)
                oc = [(pc, t2, g) for pc, t, g in oc for t2 in (sorted(multi[pc]) if t is None and pc in multi else [t])]
                hm = {}
                hc = [(pc, back.get(t2, t2), {r: back.get(v, v) for r, v in g.items()})
                      for pc, t, g in trace(hyb, at, at + len(c), pcs=True, tails=tails, rt=True, incoming=True, multi=hm)
                      for t2 in (sorted(hm[pc]) if t is None and pc in hm else [t])]
                ncalls += len(oc)
                for pc, t, g in oc:
                    if pushes.get(pc): stk[t].add(pushes[pc])
                by_o, by_h = collections.defaultdict(list), collections.defaultdict(list)
                for x in oc:
                    if not ef_helper(x[1]): by_o[x[1]].append(x)
                for x in hc:
                    if not ef_helper(x[1]): by_h[x[1]].append(x)
                for t in sorted(set(by_o) | set(by_h), key=lambda v: -1 if v is None else v):
                    L, H = list(by_o[t]), list(by_h[t])
                    k = want(t)
                    sib = ' (a sibling call)' if any(x[0] in tails for x in H) else ''
                    if len(L) != len(H):
                        # (GCC merges or splits calls: an argument is still missing where a register the original
                        # sets for one of its calls, below the callee's count, isn't set for every call of the C's)
                        need = {r for x in L for r in x[2] if k is None or r - 4 < k}
                        have = set.intersection(*[set(y[2]) for y in H]) if H else set()
                        lost = sorted(need - have)
                        out.append(dict(rec, kind='unpaired' if lost or not H or not L else 'unpaired-ok',
                                        pc=L[0][0] if L else None, tgt=t,
                                        note=f'{nm(t)}: {len(L)} calls in the original, {len(H)} in the C{sib}'
                                             + (f'; the original sets {" ".join(f"r{r}" for r in lost)}, not every C call'
                                                if lost and H else '')))
                        continue
                    exact = []
                    for x in list(L):
                        y = next((y for y in H if y[2] == x[2]), None)
                        if y: L.remove(x); H.remove(y); exact.append((x, y))
                    pairs = []                                       # then by the most constants agreeing (GCC
                    for x in L:                                      # orders two calls the other way round)
                        sc = lambda y: sum((1 if x[2][r] == y[2][r] else -2) for r in x[2] if r in y[2]
                                           and x[2][r] is not None and y[2][r] is not None)
                        y = max(H, key=sc)
                        H.remove(y); pairs.append((x, y))
                    for x, y in exact + pairs:                      # a register the callee reads that neither sets:
                        for r in range(4, 4 + min(k or 0, 4)):     # the original's own leftover (on the PC: junk)
                            if r not in x[2] and r not in y[2]:
                                out.append(dict(rec, kind='leftover', pc=x[0], tgt=t, note=f'{nm(t)} (reads {k}): '
                                                f'r{r} set by neither (the original passes what the register holds)'))
                    for x, y in pairs:
                        go, gh = x[2], y[2]
                        sib = ' (a sibling call)' if y[0] in tails else ''
                        for r in sorted(set(go) - set(gh)):
                            kind = 'unread' if k is not None and r - 4 >= k else 'missing'
                            out.append(dict(rec, kind=kind, pc=x[0], tgt=t, note=f'{nm(t)} (reads {k if k is not None else "?"}):'
                                            f' the original sets r{r} = {pv(go[r])}, the C doesn\'t{sib}'))
                        for r in sorted(set(go) & set(gh)):
                            if go[r] is not None and gh[r] is not None and go[r] != gh[r] and (k is None or r - 4 < k):
                                out.append(dict(rec, kind='value', pc=x[0], tgt=t, note=f'{nm(t)}: r{r} = '
                                                f'{pv(go[r])} in the original, {pv(gh[r])} in the C{sib}'))
                        for r in sorted(set(gh) - set(go)):
                            out.append(dict(rec, kind='extra', pc=x[0], tgt=t, note=f'{nm(t)} (reads '
                                            f'{k if k is not None else "?"}): the C sets r{r} = {pv(gh[r])}, the '
                                            f'original doesn\'t{sib}'))
        for t, ds in sorted(decls.items()):
            for name, k, f in sorted(ds):
                need = [f'its C has {counts[t]}'] if t in counts and counts[t] > k else []
                ws = sorted(w for w in stk.get(t, ()) if w is not None and 4 + w > k)
                if ws: need.append(f'the original pushes {"/".join(map(str, ws))} stack words')
                if need:
                    out.append(dict(block='', func=t, name=name, src=f, line=None, kind='decl', pc=None, tgt=t,
                                    note=f'{name} declared with {k} parameters; ' + ', '.join(need)))
    finally:
        BASE = keep
    print(f'effects: {ndone} functions in C compared, {ncalls} calls in the originals')
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*')
    ap.add_argument('--disc', action='append')
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--json', help='every call found, as JSON')
    ap.add_argument('--placeholders', action='store_true', help='list reads of Ghidra\'s register placeholders instead')
    ap.add_argument('--trim', action='store_true', help='drop spurious stack arguments (fifth on) where the original '
                                                        'pushes none (with --apply: write it)')
    ap.add_argument('--stack', action='store_true', help='list calls passing fewer arguments than the original pushes '
                    'on the stack for them (fifth on)')
    ap.add_argument('--own', action='store_true', help='list calls to the file\'s own functions passing fewer register '
                    'arguments than the callee reads while the original sets them (own_short)')
    ap.add_argument('--effects', action='store_true', help='EFFECT.BIN\'s built blocks (EFFECT_OUT) against the '
                    'originals, call by call (FILE: blocks, e.g. 66 or E66); --all also lists the original\'s leftovers '
                    'and the C\'s extra registers')
    ap.add_argument('--all', action='store_true')
    a = ap.parse_args()
    if a.effects:
        rs = effect_scan(a.files)
        quiet = ('unread', 'extra', 'unpaired-ok')
        for kind in ('decl', 'missing', 'value', 'unpaired', 'leftover') + (quiet if a.all else ()):
            ks = [r for r in rs if r['kind'] == kind]
            groups = collections.defaultdict(list)                   # a library function's copies: one line
            for r in ks: groups[(r['src'] or '', r['line'] or 0, r['name'], r['note'])].append(r)
            print(f'{kind}: {len(ks)} ({len(groups)} lines)')
            for (src, line, name, note), g in sorted(groups.items(), key=lambda x: x[0][:2]):
                r = g[0]
                bs = sorted({x['block'] for x in g if x['block']})
                print(f'    {name} ({src}{":" + str(line) if line else ""})'
                      + (f' at {r["pc"]:08X}' if r['pc'] else '') + f': {note}'
                      + (f'  [{bs[0]}]' if len(bs) == 1 else f'  [{len(bs)} blocks: {bs[0]}..{bs[-1]}]' if bs else ''))
        print('not listed (--all): ' + ', '.join(f'{k} {sum(r["kind"] == k for r in rs)}' for k in quiet))
        if a.json: json.dump(rs, open(a.json, 'w'), indent=1)
        return
    files = {f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files}
    if a.own:
        allr = []
        for disc in [d.upper() for d in (a.disc or ['S3', 'S1', 'S2', 'PD'])]:
            rs = own_short(disc, files)
            for r in rs: r['disc'] = disc
            allr += rs
            print(f'{disc}: {len(rs)} calls to the file\'s own functions short of what the callee reads')
            for r in rs:
                print(f'    {os.path.basename(r["src"] or "?")}:{r["line"]}  {r["tgt"]:08X} C {r["n"]}, reads {r["want"]}; '
                      f'the original sets ' + ' '.join(f'r{k}=' + ('?' if v is None else cval(v)) for k, v in r['regs'].items())
                      + f'  {r["call"][:70]}')
        if a.json: json.dump([dict(r, regs={str(k): v for k, v in r['regs'].items()}) for r in allr], open(a.json, 'w'),
                             indent=1)
        return
    if a.stack:
        allr = []
        for disc in [d.upper() for d in (a.disc or ['S3', 'S1', 'S2', 'PD'])]:
            rs = stack_short(disc, files)
            for r in rs: r['disc'] = disc
            allr += rs
            sites = {(r['src'], r['line'], r['call']) for r in rs}
            print(f'{disc}: {len(rs)} calls short of the original\'s stack arguments ({len(sites)} source sites)')
            for src, ln, call in sorted(sites, key=lambda x: (str(x[0]), x[1])):
                r = next(r for r in rs if (r['src'], r['line'], r['call']) == (src, ln, call))
                n = sum(1 for x in rs if (x['src'], x['line'], x['call']) == (src, ln, call))
                print(f'    {os.path.basename(src or "?")}:{ln}  {r["tgt"]:08X} C {r["n"]} args, original 4 + {r["k"]} '
                      f'({n} copies)  {call[:90]}')
        if a.json: json.dump(allr, open(a.json, 'w'), indent=1)
        return
    counts = engine_counts()
    if a.trim:
        for disc in [d.upper() for d in (a.disc or ['S3', 'S1', 'S2', 'PD'])]:
            ts = trims(disc, files)
            sites = {(t['src'], t['line'], t['call']): t['new'] for t in ts if t['src']}
            print(f'{disc}: {len(ts)} calls with spurious stack arguments ({len(sites)} source sites, '
                  f'{len({(t["file"], t["func"]) for t in ts})} functions)')
            if not a.apply: continue
            done = 0
            for src in sorted({s for s, _, _ in sites}):
                L = open(src, encoding='utf-8').read().split('\n')
                for (s2, ln, old), new in sites.items():
                    if s2 != src: continue
                    if ln > len(L): print(f'  {src}:{ln}: past the end (the build\'s source is older)'); continue
                    if L[ln - 1].count(old) == 1: L[ln - 1] = L[ln - 1].replace(old, new); done += 1
                    elif new not in L[ln - 1]: print(f'  {src}:{ln}: not found as scanned: {old[:70]}')
                open(src, 'w', encoding='utf-8', newline='\n').write('\n'.join(L))
            print(f'  applied {done}')
        return
    if a.placeholders:
        allp = []
        for disc in [d.upper() for d in (a.disc or ['S3', 'S1', 'S2', 'PD'])]:
            ps = placeholders(disc, files, counts)
            allp += ps
            fns = {(p['file'], p['func']) for p in ps}
            print(f'{disc}: {len(ps)} placeholder reads in {len(fns)} functions')
            for n, c in collections.Counter(re.sub(r'\d+$', 'N', p['name']) for p in ps).most_common(8):
                print(f'    {c:5d} {n}')
        if a.json: json.dump(allp, open(a.json, 'w'), indent=1)
        return
    allrecs = []
    for disc in [d.upper() for d in (a.disc or ['S3', 'S1', 'S2', 'PD'])]:
        recs = scan(disc, files, counts)
        for r in recs: r['disc'] = disc
        allrecs += recs
        fix = [r for r in recs if r['new']]
        lib = [r for r in fix if r['src'] and os.path.basename(r['src']).startswith('lib_')]
        print(f'{disc}: {len(recs)} calls short of the callee\'s count; {len(fix)} fixable from the original '
              f'({len(lib)} in library blocks), {len(recs) - len(fix)} listed')
        why = collections.Counter(r['verdict'].split(':')[0] for r in recs if not r['new'])
        for w, n in why.most_common(): print(f'    {n:5d} {w}')
        if a.apply:
            edits = collections.defaultdict(dict)                    # source -> {(line, old): new}
            libs = collections.defaultdict(set)                      # a library call: every copy's new text
            for r in recs:
                if r['src'] and os.path.basename(r['src']).startswith('lib_'):
                    libs[(r['src'], r['line'], r['call'])].add(r['new'])
            for r in fix:
                if not r['src']: continue
                if os.path.basename(r['src']).startswith('lib_'):
                    news = libs[(r['src'], r['line'], r['call'])]
                    if len(news) != 1: continue                      # copies that disagree, or one not fixable
                edits[r['src']][(r['line'], r['call'])] = r['new']
            lib = [k for k, v in libs.items() if len(v) != 1 or None in v]
            done = 0
            for src, es in edits.items():
                L = open(src, encoding='utf-8').read().split('\n')
                for (ln, old), new in es.items():
                    if old in L[ln - 1] and L[ln - 1].count(old) == 1:
                        L[ln - 1] = L[ln - 1].replace(old, new); done += 1
                    else: print(f'  {src}:{ln}: not found as scanned: {old}')
                open(src, 'w', encoding='utf-8', newline='\n').write('\n'.join(L))
            print(f'  applied {done} in {len(edits)} files (library blocks left: {len(lib)})')
    if a.json:
        json.dump([dict(r, regs={str(k): v for k, v in (r['regs'] or {}).items()}) for r in allrecs],
                  open(a.json, 'w'), indent=1)


if __name__ == '__main__':
    main()
