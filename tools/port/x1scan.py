"""Find the engine references in an SF3 scene file (X1*.BIN, loaded at 0x0605E000 in S2/S3).

    python -I x1scan.py SCENE.BIN [--json out.json]

Scene files are part data, part compiled code. References into the engine are found two ways:

code literals  The scene's code is found by recursive descent (tools/sh2/disasm.Module) from the
               12-byte jump stubs in the file header (d001 402b 0009 0009 <target>), bsr targets and
               any word in the file that points at a function prologue. Every 32-bit literal a decoded
               `mov.l @(disp,PC),Rn` loads is a code literal. How the loaded register is used decides
               its role: 'call' (jsr/jmp @Rn), 'arg' (copied to r4-r7, or stored, before a call: a
               callback or buffer pointer), 'deref' (@Rn, @(d,Rn) memory access), 'value'.
data words     Aligned 32-bit words outside code and literal pools whose value falls in engine RAM.
               They are only candidates: a word that is exactly a jump-table slot or function entry, or
               an address the engine's own code uses as a literal, is a likely pointer; anything else
               is reported as a look-alike and left alone.
Also collected: 16-bit literals and immediates passed as r4 to the file loaders (GFS file ids), and
which modules the scene loads itself.
"""
import os, sys, struct, json, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
for p in ('tools/sh2',): sys.path.insert(0, os.path.join(ROOT, p))
from disasm import Module, decode, exports, is_ram

BASE = 0x0605E000
SCENE_HI = 0x06068000           # scene file + work area; nothing else lives below X011/X021
# X1BTL99 (debug test battle) loads at 0x06060000 (SF3Tools) and is byte-identical on S2 and S3: a
# leftover built against an older engine. It is left out of every survey and vote.
SKIP = {'X1BTL99.BIN'}


def scene_files(folder):
    """(name, path) of the scene files in folder, minus SKIP."""
    for fn in sorted(os.listdir(folder)):
        if fn.upper().endswith('.BIN') and fn.upper() not in SKIP: yield fn, os.path.join(folder, fn)


def reg_of(ops):
    return ops.rsplit(',', 1)[-1].strip()


class Scene:
    def __init__(self, data, base=BASE, name=''):
        self.name, self.d, self.base = name, data, base
        self.m = m = Module(data, base)
        m.find_functions()
        self.swept = set()
        self._collect()
        self._sweep()
        self.stubs = [(base + off, t) for off, t in exports(data)]
        self.kind = self._kind()

    def _collect(self):
        self.code = set(); self.lits = {}
        for e, f in self.m.funcs.items():
            self.code |= f['code']; self.lits.update(f['lits'])

    def _sweep(self):
        """Functions nothing in the file points at (called through tables the descent can't read, or
        dead): every prologue word outside known code and literal pools whose walk decodes cleanly
        to a return, without running into known code, literal pools or bad opcodes."""
        m = self.m
        while True:
            taken = set(self.code)
            for a, sz in self.lits.items(): taken.update(range(a, a + sz))
            new = []
            for off in range(0, len(self.d) - 1, 2):
                a = self.base + off
                if a in taken or m.w(a) not in Module.PROLOGUES: continue
                code, lits, calls = m.walk(a)
                if any(decode(m.w(pc), pc).kind == 'bad' for pc in code): continue
                if not any(decode(m.w(pc), pc).kind == 'ret' for pc in code): continue
                if any(pc in taken for pc in code) or any(l in self.code for l in lits): continue
                if any(l in code for l in lits): continue
                new.append(a); taken.update(code)
                for l, sz in lits.items(): taken.update(range(l, l + sz))
            if not new: break
            for a in new:
                code, lits, calls = m.walk(a)
                m.funcs[a] = dict(code=code, lits=lits, calls=calls); self.swept.add(a)
                for c in calls:
                    if c not in m.funcs and m.inside(c):
                        cc, ll, ca = m.walk(c); m.funcs[c] = dict(code=cc, lits=ll, calls=ca); self.swept.add(c)
            self._collect()

    def _kind(self):
        """'battle' when header +0x24 points at a battle pointer table (SF3Tools' rule), else 'town'."""
        d = self.d
        if len(d) < 0x28: return 'other'
        p = struct.unpack_from('>I', d, 0x24)[0]
        if not self.base <= p < self.base + len(d) - 4: return 'town'
        q = struct.unpack_from('>I', d, p - self.base)[0]
        return 'battle' if q > self.base and q < self.base + len(d) else 'town'

    def end(self): return self.base + len(self.d)

    def internal(self, v): return self.base <= v < SCENE_HI

    # ---- code literals ---------------------------------------------------------------------
    def literal_uses(self):
        """{literal address: [(pc of load, function, role)]} for 32-bit literals."""
        out = collections.defaultdict(list)
        m = self.m
        for e, f in m.funcs.items():
            pcs = sorted(f['code'])
            for i, pc in enumerate(pcs):
                ins = decode(m.w(pc), pc)
                if ins.litsize != 4 or not m.inside(ins.lit): continue
                out[ins.lit].append((pc, e, self._role(pcs, i, reg_of(ins.ops))))
        return out

    def _role(self, pcs, i, reg):
        m = self.m; regs = {reg}; arg = False
        for k in range(i + 1, min(i + 16, len(pcs))):
            if pcs[k] != pcs[k - 1] + 2: break           # left the straight-line block
            x = decode(m.w(pcs[k]), pcs[k]); ops = x.ops
            if x.mn in ('jsr', 'jmp') and ops[1:] in regs: return 'call'
            if x.mn in ('jsr', 'jmp', 'bsr', 'bsrf'): return 'arg' if arg else 'value'
            if any(f'@{r}' in ops or f',{r})' in ops for r in regs): return 'deref'
            src, _, dst = ops.partition(',')
            if x.mn == 'mov' and src in regs:
                if dst in ('r4', 'r5', 'r6', 'r7'): arg = True
                regs.add(dst); continue
            if x.mn.startswith('mov') and src in regs and '@' in dst: return 'arg'   # stored somewhere
            if dst in regs and x.mn not in ('cmp/eq', 'cmp/hs', 'cmp/ge', 'cmp/hi', 'cmp/gt', 'tst'):
                if x.mn in ('add', 'sub') and src not in regs: continue          # pointer + offset
                regs.discard(dst)
                if not regs: break
            if x.kind in ('br', 'ret', 'jumpr', 'cbr'): break
        return 'arg' if arg else 'value'

    def code_refs(self):
        """[dict(lit=offset in file, value, uses=[...])] for 32-bit code literals outside the scene."""
        out = []
        for lit, uses in sorted(self.literal_uses().items()):
            v = self.m.l(lit)
            if not is_ram(v) or self.internal(v): continue
            out.append(dict(lit=lit, value=v, roles=sorted({r for _, _, r in uses}),
                            funcs=sorted({e for _, e, _ in uses}), loads=[pc for pc, _, _ in uses]))
        return out

    # ---- data words -----------------------------------------------------------------------
    def covered(self):
        cov = set()
        for pc in self.code: cov.add(pc); cov.add(pc + 1)
        for a, sz in self.lits.items():
            for k in range(sz): cov.add(a + k)
        return cov

    def data_refs(self):
        cov = self.covered(); out = []
        for off in range(0, len(self.d) - 3, 2):
            a = self.base + off
            if a in cov or a + 3 in cov: continue
            v = struct.unpack_from('>I', self.d, off)[0]
            if (v >> 24) != 0x06 or self.internal(v) or not is_ram(v): continue
            out.append(dict(at=a, value=v, aligned=(off % 4 == 0)))
        return out

    # ---- immediates and 16-bit literals ----------------------------------------------------
    def calls_with_r4(self):
        """[(pc, call target literal value, r4 value or None)] for jsr through a literal register."""
        m = self.m; out = []
        for e, f in m.funcs.items():
            pcs = sorted(f['code']); regs = {}
            for i, pc in enumerate(pcs):
                if i and pcs[i - 1] != pc - 2: regs = {}
                x = decode(m.w(pc), pc)
                if x.mn == 'mov' and x.ops.startswith('#'):
                    v, r = x.ops[1:].split(','); regs[r] = int(v)
                elif x.lit is not None and m.inside(x.lit):
                    regs[reg_of(x.ops)] = m.l(x.lit) if x.litsize == 4 else m.w(x.lit)
                elif x.mn in ('jsr',):
                    nxt = decode(m.w(pc + 2), pc + 2) if pc + 2 in f['code'] else None
                    r4 = regs.get('r4')
                    if nxt is not None and nxt.mn == 'mov' and nxt.ops.endswith(',r4'):
                        s = nxt.ops.split(',')[0]
                        r4 = int(s[1:]) if s.startswith('#') else regs.get(s)
                    elif nxt is not None and nxt.lit is not None and reg_of(nxt.ops) == 'r4' and m.inside(nxt.lit):
                        r4 = m.l(nxt.lit) if nxt.litsize == 4 else m.w(nxt.lit)
                    out.append((pc, regs.get(x.ops[1:]), r4))
                    for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'): regs.pop(r, None)
                else:
                    dst = reg_of(x.ops)
                    if dst in regs and not x.mn.startswith('cmp') and x.mn != 'tst': regs.pop(dst, None)
        return out


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('scene'); ap.add_argument('--json')
    o = ap.parse_args()
    s = Scene(open(o.scene, 'rb').read(), name=os.path.basename(o.scene))
    cr, dr = s.code_refs(), s.data_refs()
    print(f'{s.name}: {s.kind}, {len(s.m.funcs)} functions, {len(s.code) * 2} code bytes of {len(s.d)}, '
          f'{len(cr)} engine code literals, {len(dr)} engine-looking data words')
    for r in cr: print(f"  lit {r['lit']:08X} = {r['value']:08X}  {'/'.join(r['roles'])}  x{len(r['loads'])}")
    for r in dr: print(f"  data {r['at']:08X} = {r['value']:08X}{'' if r['aligned'] else '  (unaligned)'}")
    if o.json:
        json.dump(dict(code=cr, data=dr), open(o.json, 'w', encoding='utf-8'), indent=0)


if __name__ == '__main__':
    main()
