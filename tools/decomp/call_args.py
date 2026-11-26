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


def trace(code, start, end, pcs=False, pushes=None):
    """[(target or None, {reg: value or None} of r4-r7 set for the call)] for each jsr/bsr reachable from start in
    [start, end), in address order. A data flow over the function's branches (9 Nov 2026; before, one straight pass
    that forgot everything at a branch, and decoded literal pools as code: S1 X1BTL112's actor_turn_to got r5 =
    -0x8000 before a branch, and data words made calls the C doesn't have): each instruction's state is the join of
    the paths reaching it, a register's value kept where every path agrees, a register "set for the call" where every
    path set it since its last call; only code reachable from the start is read. pushes ({}): each call's count of
    words pushed (mov.l Rm,@-r15) since the previous call on every path to it (its stack arguments; the prologue's
    saves not counted), where the paths agree."""
    rd16 = lambda a: int.from_bytes(code[a - BASE:a - BASE + 2], 'big')
    body0 = start                                                    # after the prologue's saves of r8-r14 and pr
    while rd16(body0) & 0xFF0F == 0x2F06 and 8 <= rd16(body0) >> 4 & 15 <= 14 or rd16(body0) == 0x4F22: body0 += 2
    states, work, calls = {start: ({'push': 0, 'entry': 1}, frozenset())}, [start], {}
    mod = Module(code, BASE)

    def step(pc, w, regs, fresh):
        if w & 0xFF0F == 0x2F06 and pc >= body0 and 'push' in regs: regs['push'] += 1
        exec_one(pc, w, regs, fresh, rd16, code)

    def merge(pc, regs, fresh):
        if not (start <= pc < end - 1): return                       # a jump out of the function: not followed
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
        if w & 0xF0FF == 0x400B or w & 0xF000 == 0xB000:             # jsr @Rn / bsr: a call
            tgt = regs.get(w >> 8 & 15) if w & 0xF000 == 0x4000 else pc + 4 + sx(w & 0xFFF, 12) * 2
            step(pc + 2, rd16(pc + 2), regs, fresh)                  # the delay slot
            via = w >> 8 & 15 if w & 0xF000 == 0x4000 else None      # the register jumped through: not an argument
            args = {r: regs.get(r) for r in range(4, 8) if r in fresh and r != via}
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
            if pushes is not None: pushes[pc] = k
            for r in range(8): regs.pop(r, None)
            regs.pop('entry', None)
            regs['push'] = 0 if full else pend
            merge(pc + 4, regs, ())
        elif w == 0x402B:                                            # jmp @r0: a switch goes on in its cases
            for t, _ in mod.switch_table(pc):                        # (9 Nov 2026: S1 X1BTL128 0x0605FD4C's calls
                merge(t, {r: v for r, v in regs.items() if r not in (0, 1, 2, 3)},     # all sit in a switch's cases)
                      fresh - {0, 1, 2, 3})
        elif w == 0x000B or w & 0xF0FF in (0x402B, 0x0023):          # rts / jmp / braf: the path ends
            continue
        elif w & 0xF000 == 0xA000:                                   # bra (delayed)
            step(pc + 2, rd16(pc + 2), regs, fresh)
            merge(pc + 4 + sx(w & 0xFFF, 12) * 2, regs, fresh)
        elif w & 0xFF00 in (0x8900, 0x8B00):                         # bt / bf
            merge(pc + 2, regs, fresh); merge(pc + 4 + sx(w & 0xFF, 8) * 2, regs, fresh)
        elif w & 0xFF00 in (0x8D00, 0x8F00):                         # bt/s / bf/s: the delay slot on both paths
            step(pc + 2, rd16(pc + 2), regs, fresh)
            merge(pc + 4, regs, fresh); merge(pc + 4 + sx(w & 0xFF, 8) * 2, regs, fresh)
        else:
            step(pc, w, regs, fresh)
            merge(pc + 2, regs, fresh)
    return [((pc,) + calls[pc] if pcs else calls[pc]) for pc in sorted(calls)]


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
        if i.mn not in PURE_WRITES or len(parts) == 1: rd.add(int(m.group(1)))      # add, shifts ... read it too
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
            regs[n] = None if regs.get(n) is None else (regs[n] + sx(w & 0xFF, 8)) & 0xFFFFFFFF; fresh.add(n)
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
    a = ap.parse_args()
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
