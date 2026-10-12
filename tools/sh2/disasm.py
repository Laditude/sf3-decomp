"""SH-2 (big-endian) disassembler and function finder for SF3 code modules.

    python disasm.py MODULE.BIN BASE [START [END]]     # listing (BASE/START/END in hex)

Library use: decode(word, pc) -> Insn; Module(data, base) finds functions and gives
normalised per-function signatures for comparing builds of the same module.
"""
import struct, sys

def s8(v): return v - 0x100 if v & 0x80 else v
def s12(v): return v - 0x1000 if v & 0x800 else v

class Insn:
    __slots__ = ('pc', 'word', 'mn', 'ops', 'target', 'lit', 'litsize', 'kind')
    def __init__(self, pc, word, mn, ops='', target=None, lit=None, litsize=0, kind=''):
        self.pc, self.word, self.mn, self.ops = pc, word, mn, ops
        self.target, self.lit, self.litsize, self.kind = target, lit, litsize, kind
    def __str__(self):
        return f'{self.mn} {self.ops}'.strip()

R = lambda i: f'r{i}'
_ALU3 = {0x0: 'cmp/eq', 0x2: 'cmp/hs', 0x3: 'cmp/ge', 0x4: 'div1', 0x5: 'dmulu.l', 0x6: 'cmp/hi',
         0x7: 'cmp/gt', 0x8: 'sub', 0xA: 'subc', 0xB: 'subv', 0xC: 'add', 0xD: 'dmuls.l',
         0xE: 'addc', 0xF: 'addv'}
_ALU2 = {0x7: 'div0s', 0x8: 'tst', 0x9: 'and', 0xA: 'xor', 0xB: 'or', 0xC: 'cmp/str',
         0xD: 'xtrct', 0xE: 'mulu.w', 0xF: 'muls.w'}
_OP6 = {0x3: 'mov', 0x7: 'not', 0x8: 'swap.b', 0x9: 'swap.w', 0xA: 'negc', 0xB: 'neg',
        0xC: 'extu.b', 0xD: 'extu.w', 0xE: 'exts.b', 0xF: 'exts.w'}
_OP4 = {0x00: 'shll', 0x01: 'shlr', 0x04: 'rotl', 0x05: 'rotr', 0x08: 'shll2', 0x09: 'shlr2',
        0x10: 'dt', 0x11: 'cmp/pz', 0x15: 'cmp/pl', 0x18: 'shll8', 0x19: 'shlr8', 0x1B: 'tas.b',
        0x20: 'shal', 0x21: 'shar', 0x24: 'rotcl', 0x25: 'rotcr', 0x28: 'shll16', 0x29: 'shlr16'}
_SREG = {0: 'mach', 1: 'macl', 2: 'pr'}
_CREG = {0: 'sr', 1: 'gbr', 2: 'vbr'}
_C_IMM = {0x8: 'tst', 0x9: 'and', 0xA: 'xor', 0xB: 'or'}

def decode(w, pc):
    n, m, lo, d8 = (w >> 8) & 15, (w >> 4) & 15, w & 15, w & 0xFF
    t = w >> 12
    I = lambda mn, ops='', **k: Insn(pc, w, mn, ops, **k)
    if t == 0:
        if lo == 2 and m <= 2: return I('stc', f'{_CREG[m]},{R(n)}')
        if lo == 3 and m == 0: return I('bsrf', R(n), kind='callr')
        if lo == 3 and m == 2: return I('braf', R(n), kind='jumpr')
        if lo in (4, 5, 6): return I('mov.' + 'bwl'[lo - 4], f'{R(m)},@(r0,{R(n)})')
        if lo == 7: return I('mul.l', f'{R(m)},{R(n)}')
        if w == 0x0008: return I('clrt')
        if w == 0x0018: return I('sett')
        if w == 0x0028: return I('clrmac')
        if w == 0x0009: return I('nop')
        if lo == 9 and m == 2: return I('movt', R(n))
        if w == 0x0019: return I('div0u')
        if w == 0x000B: return I('rts', kind='ret')
        if w == 0x001B: return I('sleep')
        if w == 0x002B: return I('rte', kind='ret')
        if lo == 0xA and m <= 2: return I('sts', f'{_SREG[m]},{R(n)}')
        if lo in (0xC, 0xD, 0xE): return I('mov.' + 'bwl'[lo - 0xC], f'@(r0,{R(m)}),{R(n)}')
        if lo == 0xF: return I('mac.l', f'@{R(m)}+,@{R(n)}+')
    elif t == 1: return I('mov.l', f'{R(m)},@({lo * 4},{R(n)})')
    elif t == 2:
        if lo in (0, 1, 2): return I('mov.' + 'bwl'[lo], f'{R(m)},@{R(n)}')
        if lo in (4, 5, 6): return I('mov.' + 'bwl'[lo - 4], f'{R(m)},@-{R(n)}')
        if lo in _ALU2: return I(_ALU2[lo], f'{R(m)},{R(n)}')
    elif t == 3:
        if lo in _ALU3: return I(_ALU3[lo], f'{R(m)},{R(n)}')
    elif t == 4:
        k = w & 0xFF
        if k in _OP4: return I(_OP4[k], f'@{R(n)}' if k == 0x1B else R(n))
        if lo == 2 and m <= 2: return I('sts.l', f'{_SREG[m]},@-{R(n)}')
        if lo == 3 and m <= 2: return I('stc.l', f'{_CREG[m]},@-{R(n)}')
        if lo == 6 and m <= 2: return I('lds.l', f'@{R(n)}+,{_SREG[m]}')
        if lo == 7 and m <= 2: return I('ldc.l', f'@{R(n)}+,{_CREG[m]}')
        if lo == 0xA and m <= 2: return I('lds', f'{R(n)},{_SREG[m]}')
        if lo == 0xE and m <= 2: return I('ldc', f'{R(n)},{_CREG[m]}')
        if k == 0x0B: return I('jsr', f'@{R(n)}', kind='callr')
        if k == 0x2B: return I('jmp', f'@{R(n)}', kind='jumpr')
        if lo == 0xF: return I('mac.w', f'@{R(m)}+,@{R(n)}+')
    elif t == 5: return I('mov.l', f'@({lo * 4},{R(m)}),{R(n)}')
    elif t == 6:
        if lo in (0, 1, 2): return I('mov.' + 'bwl'[lo], f'@{R(m)},{R(n)}')
        if lo in (4, 5, 6): return I('mov.' + 'bwl'[lo - 4], f'@{R(m)}+,{R(n)}')
        return I(_OP6[lo], f'{R(m)},{R(n)}')
    elif t == 7: return I('add', f'#{s8(d8)},{R(n)}')
    elif t == 8:
        if n == 0: return I('mov.b', f'r0,@({lo},{R(m)})')
        if n == 1: return I('mov.w', f'r0,@({lo * 2},{R(m)})')
        if n == 4: return I('mov.b', f'@({lo},{R(m)}),r0')
        if n == 5: return I('mov.w', f'@({lo * 2},{R(m)}),r0')
        if n == 8: return I('cmp/eq', f'#{s8(d8)},r0')
        if n in (9, 0xB, 0xD, 0xF):
            tg = pc + 4 + s8(d8) * 2
            return I({9: 'bt', 0xB: 'bf', 0xD: 'bt/s', 0xF: 'bf/s'}[n], f'0x{tg:08X}', target=tg, kind='cbr')
    elif t == 9:
        a = pc + 4 + d8 * 2
        return I('mov.w', f'@(0x{a:08X}),{R(n)}', lit=a, litsize=2)
    elif t in (0xA, 0xB):
        tg = pc + 4 + s12(w & 0xFFF) * 2
        return I('bra' if t == 0xA else 'bsr', f'0x{tg:08X}', target=tg, kind='br' if t == 0xA else 'call')
    elif t == 0xC:
        if n <= 2: return I('mov.' + 'bwl'[n], f'r0,@({d8 << n},gbr)')
        if n == 3: return I('trapa', f'#{d8}')
        if 4 <= n <= 6: return I('mov.' + 'bwl'[n - 4], f'@({d8 << (n - 4)},gbr),r0')
        if n == 7:
            a = (pc & ~3) + 4 + d8 * 4
            return I('mova', f'@(0x{a:08X}),r0', target=a)
        if n in _C_IMM: return I(_C_IMM[n], f'#{d8},r0')
        return I(_C_IMM[n - 4] + '.b', f'#{d8},@(r0,gbr)')
    elif t == 0xD:
        a = (pc & ~3) + 4 + d8 * 4
        return I('mov.l', f'@(0x{a:08X}),{R(n)}', lit=a, litsize=4)
    elif t == 0xE: return I('mov', f'#{s8(d8)},{R(n)}')
    return I('.word', f'0x{w:04X}', kind='bad')


def is_ram(v):
    """Addresses that move between builds: work RAM-H, work RAM-L, cartridge, VDP areas."""
    return 0x06000000 <= v < 0x06100000 or 0x00200000 <= v < 0x00300000 or \
        0x22000000 <= v < 0x24000000 or 0x25C00000 <= v < 0x25F00000


class Module:
    PROLOGUES = (0x2FE6, 0x4F22, 0x2FD6, 0x2FC6, 0x2FB6, 0x2F86, 0x2F96, 0x2FA6)

    def __init__(self, data, base):
        self.d = data; self.base = base; self.end = base + len(data)
        self.funcs = {}          # entry -> dict(code=set(pc), lits=set(addr), calls=[...])

    def w(self, a): return struct.unpack_from('>H', self.d, a - self.base)[0]
    def l(self, a): return struct.unpack_from('>I', self.d, a - self.base)[0]
    def inside(self, a): return self.base <= a < self.end

    def walk(self, entry):
        """Recursive descent within one function; returns (code pcs, literal addrs, out-calls)."""
        code, lits, calls, todo = set(), {}, [], [entry]
        while todo:
            pc = todo.pop()
            while self.inside(pc) and pc not in code and pc not in lits:
                ins = decode(self.w(pc), pc); code.add(pc)
                if ins.kind == 'bad': break
                if ins.lit is not None and self.inside(ins.lit) and ins.lit + ins.litsize <= self.end:
                    lits[ins.lit] = ins.litsize
                if ins.kind == 'call' and self.inside(ins.target): calls.append(ins.target)
                if ins.kind == 'cbr':
                    todo.append(ins.target)
                    if ins.mn.endswith('/s'):  # delay slot then fall through
                        pass
                if ins.kind in ('br', 'ret', 'jumpr'):
                    if ins.kind == 'br': todo.append(ins.target)
                    if ins.mn == 'jmp' and ins.ops == '@r0':        # a switch: its cases are code too
                        for t, at in self.switch_table(pc):
                            todo.append(t); lits[at] = 2
                    if self.inside(pc + 2): code.add(pc + 2)  # delay slot
                    break
                pc += 2
        return code, lits, calls

    def switch_table(self, pc):
        """GCC's switch at a `jmp @r0` (pc): mova @(T),r0; mov.w @(r0,rN),rN; add rN,r0; jmp @r0, the
        index bounded before it by `mov #n,rA` ... `cmp/hi rA,rB` (n + 1 cases). -> [(case address,
        table entry address)], [] for anything else."""
        if not all(self.inside(pc - k) for k in (2, 4, 6)): return []
        mova, ld, add = (decode(self.w(pc - k), pc - k) for k in (6, 4, 2))
        if mova.mn != 'mova' or ld.mn != 'mov.w' or not ld.ops.startswith('@(r0,') or add.mn != 'add': return []
        rn = ld.ops.split(',')[-1]
        if add.ops != f'{rn},r0': return []
        n = None
        for k in range(8, 40, 2):                  # the bound: cmp/hi rA,rB with rA = #n
            x = decode(self.w(pc - k), pc - k) if self.inside(pc - k) else None
            if x is None or x.kind in ('ret', 'jumpr'): break   # (a bra to the default case is fine)
            if x.mn == 'cmp/hi':
                ra = x.ops.split(',')[0]
                for j in range(k + 2, k + 30, 2):
                    y = decode(self.w(pc - j), pc - j) if self.inside(pc - j) else None
                    if y is None: break
                    if y.mn == 'mov' and y.ops.endswith(',' + ra) and y.ops.startswith('#'):
                        n = int(y.ops[1:].split(',')[0], 0) + 1; break
                break
        if n is None or not 0 < n <= 256: return []
        t0 = mova.target; out = []
        for i in range(n):
            at = t0 + 2 * i
            if not self.inside(at): return []
            off = self.w(at); off -= 0x10000 if off & 0x8000 else 0
            if not self.inside(t0 + off) or (t0 + off) & 1: return []
            out.append((t0 + off, at))
        return out

    def find_functions(self, extra=()):
        seeds = set(extra) | {t for _, t in exports(self.d) if self.inside(t)}
        # literal pool words that point at a prologue inside the module are function pointers
        for off in range(0, len(self.d) - 3, 2):
            v = struct.unpack_from('>I', self.d, off)[0]
            if self.inside(v) and v % 2 == 0 and self.w(v) in self.PROLOGUES:
                seeds.add(v)
        done = set()
        while seeds:
            e = seeds.pop()
            if e in done or not self.inside(e): continue
            done.add(e)
            code, lits, calls = self.walk(e)
            self.funcs[e] = dict(code=code, lits=lits, calls=calls)
            seeds.update(c for c in calls if c not in done)
            for a, sz in lits.items():
                if sz == 4:
                    v = self.l(a)
                    if self.inside(v) and v % 2 == 0 and self.w(v) in self.PROLOGUES:
                        seeds.add(v)
        return self.funcs

    def signature(self, entry):
        """Tokens for one function: mnemonics + registers, with moving addresses masked."""
        f = self.funcs[entry]; toks = []
        for pc in sorted(f['code']):
            ins = decode(self.w(pc), pc)
            if ins.lit is not None and self.inside(ins.lit):
                v = self.l(ins.lit) if ins.litsize == 4 else self.w(ins.lit)
                reg = ins.ops.rsplit(',', 1)[1]
                if ins.litsize == 4 and self.inside(v): toks.append(f'{ins.mn} =SELF,{reg}')
                elif ins.litsize == 4 and is_ram(v): toks.append(f'{ins.mn} =RAM,{reg}')
                else: toks.append(f'{ins.mn} ={v:#x},{reg}')
            elif ins.target is not None:
                toks.append(ins.mn)
            else:
                toks.append(str(ins))
        return toks

    def external_refs(self, entry):
        """RAM addresses (outside this module) the function loads as 32-bit literals."""
        f = self.funcs[entry]; out = []
        for a, sz in sorted(f['lits'].items()):
            if sz == 4:
                v = self.l(a)
                if not self.inside(v) and is_ram(v): out.append(v)
        return out


def exports(data):
    """SF3 modules start with a jump table: d001 402b 0009 0009 <target>, 12 bytes per entry
    (X019 has a 12-byte data header first). Returns [(file offset of stub, target)]."""
    out = []
    for off in range(0, min(len(data) - 12, 0x400), 4):
        if data[off:off + 8] == bytes.fromhex('d001402b00090009'):
            out.append((off, struct.unpack_from('>I', data, off + 8)[0]))
    return out


def find_base(data):
    """Load address: the 0x100-aligned base that puts every exported target on a function prologue
    (ties broken by how many in-file literals point at prologues)."""
    ex = [t for _, t in exports(data)]
    if not ex:
        g = guess_base(data); return g[0][0] if g else None
    region = (0x00200000, 0x00300000) if ex[0] < 0x01000000 else (0x06000000, 0x06100000)
    pro = {off for off in range(0, len(data) - 1, 2)
           if struct.unpack_from('>H', data, off)[0] in Module.PROLOGUES}
    lo = max(region[0], max(ex) - len(data)) & ~0xFF
    best = None
    for b in range(lo, min(ex) + 1, 0x100):
        hits = sum((t - b) in pro for t in ex)
        if best is None or hits > best[0]: best = (hits, b)
    cands = [b for b in range(lo, min(ex) + 1, 0x100) if sum((t - b) in pro for t in ex) == best[0]]
    if len(cands) > 1:
        g = dict(guess_base(data, *region, top=50))
        cands.sort(key=lambda b: -g.get(b, 0))
    return cands[0]


def guess_base(data, lo=0x06000000, hi=0x06100000, top=3):
    """Pick the load address that makes the most in-file literals point at function prologues."""
    from collections import Counter
    n = len(data); c = Counter()
    words = [off for off in range(0, n - 1, 2) if struct.unpack_from('>H', data, off)[0] in Module.PROLOGUES]
    lits = [struct.unpack_from('>I', data, off)[0] for off in range(0, n - 3, 4)]
    lits = [v for v in lits if lo <= v < hi and v % 2 == 0]
    for v in lits:
        for p in words:
            b = v - p
            if b % 0x100 == 0 and lo <= b < hi: c[b] += 1
    return c.most_common(top)


if __name__ == '__main__':
    data = open(sys.argv[1], 'rb').read(); base = int(sys.argv[2], 16)
    start = int(sys.argv[3], 16) if len(sys.argv) > 3 else base
    end = int(sys.argv[4], 16) if len(sys.argv) > 4 else base + len(data)
    mod = Module(data, base); mod.find_functions()
    lits = {}
    for f in mod.funcs.values(): lits.update(f['lits'])
    pc = start
    while pc < end:
        if pc in mod.funcs: print(f'\n; ---- function {pc:08X}')
        if pc in lits and lits[pc] == 4:
            print(f'{pc:08X}  {mod.l(pc):08X}        .long 0x{mod.l(pc):08X}'); pc += 4; continue
        w = mod.w(pc); ins = decode(w, pc)
        note = ''
        if ins.lit is not None and mod.inside(ins.lit):
            v = mod.l(ins.lit) if ins.litsize == 4 else mod.w(ins.lit)
            note = f'   ; = 0x{v:X}'
        print(f'{pc:08X}  {w:04X}  {ins}{note}'); pc += 2
