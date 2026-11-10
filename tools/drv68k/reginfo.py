"""The sound driver's register interfaces, inferred: for every routine, the registers it reads before writing them
(its inputs), the ones its callers read after it returns before writing them (its results: registers or the
condition codes), and the rest it changes (clobbered). Hand-written 68000 code passes values in whatever registers
each routine chose; Ghidra's drafts show them as in_D0, in_A0, so the C can't be written until each interface is
known. 10 Nov 2026.

    python -I tools/drv68k/reginfo.py LISTING FUNCTIONS REFS [--out FILE]

LISTING, FUNCTIONS: tools/ghidra/DriverListing.java's and DriverList.java's output (tools/drv68k/survey.py); REFS: the
computed jumps (jumptables.py). Per routine: entry, name, inputs, results, clobbered, calls, and the callers.

The data flow: each routine's body is what its entry reaches without following calls (branches, the jump tables'
targets); a call reads the callee's inputs and writes what the callee writes on every path (must-write) for liveness,
what it may write for the clobber list. Backward liveness gives the inputs (live at the entry); liveness after each
call site, met with the callee's may-write set, gives its results. Iterated over all routines until nothing changes.
A byte or word write to a data register keeps its upper bits, so it counts as a read too. SP (A7) is left out; CC
is the condition codes (set by most instructions, read by Bcc, Scc, DBcc, addx/subx, roxl/roxr). A5 and A6 are
listed apart as bases: the driver keeps the sound chip (0x100000) and its work area (0x7000) in them.

The inputs are what *some* path reads before writing, so they over-approximate: an interrupt handler (no caller can
pass it anything) listing inputs means a path that reads a register it hasn't set (through a callee), and each such
case is checked by hand (the original may really read a leftover there, which the C then has to reproduce).
"""
import re, sys, argparse
from collections import defaultdict

REGS = [f'D{i}' for i in range(8)] + [f'A{i}' for i in range(7)] + ['CC']
INS = re.compile(r'^([0-9A-F]{8})  ([0-9A-F]+)\s+(\S+)\s*(.*)$')
REG = re.compile(r'\b(D[0-7]|A[0-7]|SP)([bw])?\b')

NO_CC = {'movea', 'lea', 'pea', 'bra', 'bsr', 'jmp', 'jsr', 'rts', 'rte', 'nop', 'adda', 'suba', 'movem', 'exg',
         'cmpa_never', 'dbf', 'dbra', 'link', 'unlk'}
READ_ONLY_DEST = {'cmp', 'cmpi', 'cmpa', 'tst', 'btst', 'cmpm'}
WRITE_ONLY_DEST = {'move', 'movea', 'moveq', 'lea', 'clr', 'st', 'sf', 'shi', 'sls', 'scc', 'scs', 'sne', 'seq', 'svc',
                   'svs', 'spl', 'smi', 'sge', 'slt', 'sgt', 'sle'}
COND_BRANCH = re.compile(r'^(b(hi|ls|cc|cs|ne|eq|vc|vs|pl|mi|ge|lt|gt|le)|db\w+)$')


def regs_in(text):
    """registers named in an operand: [(reg, partial)] with SP as A7"""
    out = []
    for m in REG.finditer(text):
        r = 'A7' if m.group(1) == 'SP' else m.group(1)
        out.append((r, m.group(2) is not None))
    return out


def split_ops(ops):
    """operands at top-level commas (not inside parentheses or braces)"""
    parts, depth, cur = [], 0, ''
    for ch in ops:
        if ch in '({': depth += 1
        if ch in ')}': depth -= 1
        if ch == ',' and depth == 0: parts.append(cur); cur = ''
        else: cur += ch
    if cur: parts.append(cur)
    return [p.strip() for p in parts]


def effect(mn, ops):
    """(reads, writes) of one instruction, registers and CC, calls aside"""
    base = mn.split('.')[0]
    size = mn.split('.')[1] if '.' in mn else ''
    rd, wr = set(), set()
    parts = split_ops(ops)
    def addr_regs(p, write_back):
        for r, _ in regs_in(p):
            rd.add(r)
            if write_back and (p.startswith('-(') or p.endswith(')+')): wr.add(r)
    if base == 'movem':
        a, b = parts
        if a.startswith('{'):                                   # registers to memory
            if b != '-(SP)':                                    # (a push to the stack is a save: not a use)
                for r, _ in regs_in(a): rd.add(r)
            addr_regs(b, True)
        else:
            addr_regs(a, True)
            for r, _ in regs_in(b): wr.add(r)
        return rd, wr
    if base == 'exg':
        for r, _ in regs_in(ops): rd.add(r); wr.add(r)
        return rd, wr
    if COND_BRANCH.match(base) or base.startswith('s') and base in WRITE_ONLY_DEST - {'st', 'sf'}:
        rd.add('CC')
    if base in ('addx', 'subx', 'negx', 'roxl', 'roxr'): rd.add('CC')
    if base.startswith('db'):                                  # dbcc Dn,target
        r = regs_in(parts[0])[0][0]; rd.add(r); wr.add(r)
        return rd, wr
    if not parts:
        return rd, wr
    dest = parts[-1]
    srcs = parts[:-1]
    for s in srcs:
        addr_regs(s, True)
    dregs = regs_in(dest)
    is_reg = bool(re.fullmatch(r'(D[0-7]|A[0-7]|SP)[bw]?', dest))
    if is_reg:
        r, partial = dregs[0]
        if base in READ_ONLY_DEST: rd.add(r)
        elif base in WRITE_ONLY_DEST and not (partial and r.startswith('D')):
            wr.add(r)
        else:
            rd.add(r); wr.add(r)
    else:
        addr_regs(dest, True)
    if base not in NO_CC and not base.startswith(('b', 'j')): wr.add('CC')
    if base in ('btst',) : wr.add('CC')
    return rd, wr


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('listing'); ap.add_argument('functions'); ap.add_argument('refs')
    ap.add_argument('--out')
    a = ap.parse_args()
    ins = {}
    order = []
    for ln in open(a.listing, encoding='utf-8'):
        m = INS.match(ln.rstrip('\n'))
        if not m or m.group(3) in ('ushort', 'undefined', 'dw', 'db', 'ddw', '??', 'addr', 'ds'): continue
        if m.group(3).startswith(('undefined', 'ushort')): continue
        addr = int(m.group(1), 16)
        ins[addr] = (len(m.group(2)) // 2, m.group(3).lower(), m.group(4))
        order.append(addr)
    names = {}
    for ln in open(a.functions):
        if ln.startswith('#'): continue
        p = ln.split()
        names[int(p[0], 16)] = p[-1]
    table = defaultdict(list)                                  # computed jumps/calls: from -> targets
    for ln in open(a.refs):
        f, t, k = ln.split()
        table[int(f, 16)].append((int(t, 16), k))

    def flow(addr):
        """(successors within the routine, called routines) of one instruction"""
        n, mn, ops = ins[addr]
        base = mn.split('.')[0]
        nxt = addr + n
        tgt = [int(x, 16) for x in re.findall(r'0x([0-9a-f]+)', ops)] if base.startswith(('b', 'db')) else []
        if base in ('rts', 'rte', 'rtr'): return [], []
        if base == 'bra': return [tgt[-1]], []
        if base == 'bsr': return [nxt], [tgt[-1]]
        if base == 'jsr':
            calls = [t for t, k in table.get(addr, [])]
            m = re.fullmatch(r'0x([0-9a-f]+)', ops.strip())
            if m: calls.append(int(m.group(1), 16))
            return [nxt], calls
        if base == 'jmp':
            m = re.fullmatch(r'0x([0-9a-f]+)', ops.strip())
            if m:
                t = int(m.group(1), 16)
                return ([], [t]) if t in names else ([t], [])  # a tail call to a routine, or a jump inside
            return [t for t, k in table.get(addr, [])], []
        if COND_BRANCH.match(base): return [nxt, tgt[-1]], []
        return [nxt], []

    bodies, calls_of = {}, {}
    for e in names:
        if e not in ins: continue
        seen, todo, cl = set(), [e], set()
        while todo:
            x = todo.pop()
            if x in seen or x not in ins: continue
            if x != e and x in names and x not in seen:        # running into another routine: a fall-through call
                cl.add(x); continue
            seen.add(x)
            s, c = flow(x)
            todo += s; cl |= set(c)
        bodies[e], calls_of[e] = seen, cl
    use = {e: set() for e in bodies}
    may = {e: set() for e in bodies}
    must = {e: set(REGS) for e in bodies}
    for it in range(30):
        changed = False
        for e in bodies:
            body = bodies[e]
            # per instruction: reads, may-writes, must-writes (calls included)
            eff = {}
            for x in body:
                rd, wr = effect(ins[x][1], ins[x][2])
                s, c = flow(x)
                mw = set(wr)
                for t in c:
                    if t in use: rd |= use[t]; wr |= may[t]; mw |= must[t]
                eff[x] = (rd, wr, mw, s, c)
            # backward liveness to a fixed point
            live = {x: set() for x in body}
            for _ in range(len(body) + 2):
                ch = False
                for x in sorted(body, reverse=True):
                    rd, wr, mw, s, c = eff[x]
                    out = set()
                    for y in s:
                        if y in live: out |= live[y]
                    for t in c:                                 # a tail call / fall-through into another routine
                        if t in use and not s: out |= use[t]
                    new = rd | (out - mw)
                    if new != live[x]: live[x] = new; ch = True
                if not ch: break
            u = live.get(e, set()) - {'A7'}
            m = set().union(*(eff[x][1] for x in body)) - {'A7'} if body else set()
            saved, restored = set(), set()
            for x in body:
                mn, ops = ins[x][1], ins[x][2]
                if mn.startswith('movem'):
                    p2 = split_ops(ops)
                    if p2[-1] == '-(SP)': saved |= {r for r, _ in regs_in(p2[0])}
                    if p2[0] == '(SP)+': restored |= {r for r, _ in regs_in(p2[-1])}
            keep = saved & restored
            # a register the routine saves and restores is not clobbered (its push isn't a use either: effect())
            m -= keep
            preserved[e] = keep
            # must-write: forward, the intersection over paths to each return
            mw_in = {e: set()}
            work = [e]
            while work:
                x = work.pop()
                rd, wr, mwx, s, c = eff[x]
                o = mw_in[x] | mwx
                for y in s:
                    if y not in body: continue
                    if y not in mw_in: mw_in[y] = set(o); work.append(y)
                    elif not mw_in[y] <= o: mw_in[y] &= o; work.append(y)
            rets = [mw_in[x] | eff[x][2] for x in body if x in mw_in and not eff[x][3]]
            mu = (set.intersection(*rets) if rets else set()) - keep
            if u != use[e] or m != may[e] or mu != must[e]:
                use[e], may[e], must[e] = u, m, mu; changed = True
            # results: what is live right after each call this routine makes, met with the callee's may-write set
            for x in body:
                rd, wr, mwx, s, c = eff[x]
                if not c or not s: continue
                after = set()
                for y in s:
                    if y in live: after |= live[y]
                for t in c:
                    if t in use: results_at[t] = results_at.get(t, set()) | (after & may[t])
        if not changed: break
    callers = defaultdict(set)
    for e, cl in calls_of.items():
        for t in cl: callers[t].add(e)
    lines = []
    for e in sorted(bodies):
        res = sorted(results_at.get(e, set()) - {'A7'}, key=REGS.index)
        inp = sorted(use[e], key=REGS.index)
        clob = sorted(may[e] - set(res), key=REGS.index)
        bases = [r for r in ('A5', 'A6') if r in inp]
        inp = [r for r in inp if r not in bases]
        lines.append(f'{e:06X} {names[e]:24s} in: {" ".join(inp) or "-":24s} bases: {" ".join(bases) or "-":6s} '
                     f'out: {" ".join(res) or "-":16s} '
                     f'clobbers: {" ".join(clob) or "-":30s} calls: {" ".join(f"{t:04X}" for t in sorted(calls_of[e])) or "-"}'
                     f'  callers: {len(callers[e])}')
    txt = '\n'.join(lines) + '\n'
    if a.out: open(a.out, 'w', newline='\n').write(txt)
    print(txt if not a.out else f'{len(lines)} routines -> {a.out}')


results_at = {}
preserved = {}

if __name__ == '__main__':
    main()
