"""Scene-file analyzer (Scenario 3 X1*.BIN, loaded at 0x0605E000): functions, calls with known
argument values, and which header entries reach each function."""
import re, struct, subprocess, os
B = 0x0605E000
DISC = os.environ.get('SF3_S3_FILES', '/home/claude/sf3/discs/s3/').rstrip('/\\') + '/'   # S3's files (X022, X1BTL*)
X022_EXPORTS = {}          # export address -> target
def _x022():
    d = open(DISC + 'X022.BIN', 'rb').read(); o = 0
    while d[o:o + 4] == b'\xd0\x01\x40\x2b':
        X022_EXPORTS[0x06070000 + o] = struct.unpack('>I', d[o + 8:o + 12])[0]; o += 12
_x022()
EVENT_NAMES = {0x08: 'init', 0x38: 'start', 0x44: 'pre_battle', 0x50: 'turn', 0x5C: 'after_combat', 0x68: 'death',
               0x74: 'victory', 0x80: 'defeat'}
LOOKUP, ADDR_OF, ALLOC, CUTSCENE_PLACE, ALLOC_PLACE = 0x0605450C, 0x0605453C, 0x06054530, 0x06070060, 0x0607006C

def disasm(path, base):
    out = subprocess.run([os.environ.get('SH_CROSS', 'sh-elf-') + 'objdump', '-D', '-b', 'binary', '-m', 'sh2', f'--adjust-vma={base:#x}', '-EB', path],
                         capture_output=True, text=True).stdout.splitlines()
    ins = []
    for l in out:
        m = re.match(r'\s*([0-9a-f]+):\t([0-9a-f]{2} [0-9a-f]{2})\s*\t(\S+)\s*(.*)$', l)
        if not m: continue
        a = int(m.group(1), 16); op = m.group(3); rest = m.group(4)
        lit = None
        mm = re.search(r'! ([0-9a-f]+)$', rest)
        if mm: lit = int(mm.group(1), 16); rest = rest[:mm.start()].strip()
        ins.append((a, op, rest, lit))
    return ins

class Scene:
    def __init__(self, name):
        self.name = name
        self.data = open(DISC + name, 'rb').read()
        self.ins = disasm(DISC + name, B)
        self.at = {a: k for k, (a, *_r) in enumerate(self.ins)}
        self.end = B + len(self.data)
        self.entries = {}       # function addr -> [entry names]
        d = self.data
        for o in list(range(0x08, 0x30, 4)) + list(range(0x38, 0x180, 4)):
            if o + 4 > len(d): break
            v = struct.unpack('>I', d[o:o + 4])[0]
            if B <= v < self.end and v & 1 == 0 and (d[o - 8:o - 4] == b'\xd0\x01\x40\x2b' or o == 0x08):
                self.entries.setdefault(v, []).append(EVENT_NAMES.get(o, f'entry{o:03x}'))
        self.funcs = set(self.entries)
        # call targets and data pointers into code that look like function starts (sts.l pr or mov.l rN,@-r15)
        code_like = lambda a: a in self.at and (self.ins[self.at[a]][1] in ('sts.l', 'mov.l') and '@-r15' in self.ins[self.at[a]][2])
        for a, op, rest, lit in self.ins:
            if lit and B <= lit < self.end and code_like(lit): self.funcs.add(lit)
            if op in ('bsr',):
                t = int(rest, 16)
                self.funcs.add(t)
        self.funcs = sorted(f for f in self.funcs if f in self.at)
        self._calls()
    def _calls(self):
        """per function: [(site, target, {reg: value})]; value int, ('ret', target) or None"""
        self.calls = {}
        starts = self.funcs + [self.end]
        for k, f in enumerate(self.funcs):
            i, stop = self.at[f], starts[k + 1]
            regs = {}; out = []
            while i < len(self.ins) and self.ins[i][0] < stop:
                a, op, rest, lit = self.ins[i]
                m = re.match(r'#(-?\d+),(r\d+)$', rest)
                if op == 'mov' and m: regs[m.group(2)] = int(m.group(1)) & 0xFFFFFFFF
                elif op == 'mov.l' and lit is not None and re.match(r'0x[0-9a-f]+,(r\d+)$', rest):
                    regs[rest.split(',')[1]] = lit
                elif op == 'mov.w' and lit is not None and re.match(r'0x[0-9a-f]+,(r\d+)$', rest):
                    v = lit if lit < 0x8000 else lit - 0x10000
                    regs[rest.split(',')[1]] = v & 0xFFFFFFFF
                elif op == 'mov' and re.match(r'r\d+,r\d+$', rest):
                    s, dd = rest.split(','); regs[dd] = regs.get(s)
                elif op == 'add' and re.match(r'#-?\d+,r\d+$', rest):
                    n, r = rest[1:].split(','); v = regs.get(r)
                    regs[r] = (v + int(n)) & 0xFFFFFFFF if isinstance(v, int) else (('ret+', v, int(n)) if isinstance(v, tuple) else None)
                elif op in ('exts.w', 'exts.b', 'extu.b', 'extu.w') and re.match(r'r\d+,r\d+$', rest):
                    s, dd = rest.split(','); regs[dd] = regs.get(s)
                elif op in ('jsr', 'bsr'):
                    # delay slot first
                    if i + 1 < len(self.ins):
                        a2, op2, rest2, lit2 = self.ins[i + 1]
                        m2 = re.match(r'#(-?\d+),(r\d+)$', rest2)
                        if op2 == 'mov' and m2: regs[m2.group(2)] = int(m2.group(1)) & 0xFFFFFFFF
                        elif op2 == 'mov' and re.match(r'r\d+,r\d+$', rest2):
                            s, dd = rest2.split(','); regs[dd] = regs.get(s)
                    t = regs.get(rest[1:]) if op == 'jsr' else int(rest, 16)
                    out.append((a, t, {r: regs.get(r) for r in ('r4', 'r5', 'r6', 'r7')}))
                    for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'): regs.pop(r, None)
                    regs['r0'] = ('ret', t)
                    i += 2; continue
                else:
                    m3 = re.search(r',(r\d+)$', rest)
                    if m3 and op not in ('cmp/eq', 'cmp/gt', 'cmp/ge', 'cmp/hi', 'cmp/hs', 'cmp/pl', 'cmp/pz', 'tst') and not rest.startswith('r') or (m3 and op.startswith('mov') and '@' in rest.split(',')[0]):
                        regs[m3.group(1)] = None
                    elif m3 and op not in ('cmp/eq', 'cmp/gt', 'cmp/ge', 'cmp/hi', 'cmp/hs', 'tst', 'mov.l', 'mov.w', 'mov.b') :
                        regs[m3.group(1)] = None
                i += 1
            self.calls[f] = out
        # call graph and reachability from entries
        self.callees = {f: {t for _, t, _ in c if isinstance(t, int) and t in self.calls} for f, c in self.calls.items()}
        # code pointers loaded as literals (tasks, callback tables) count as references
        starts = self.funcs + [self.end]
        for k, f in enumerate(self.funcs):
            i = self.at[f]
            while i < len(self.ins) and self.ins[i][0] < starts[k + 1]:
                lit = self.ins[i][3]
                if lit in self.calls and lit != f: self.callees[f].add(lit)
                i += 1
        # data tables holding code pointers: whoever loads an address up to 0x200 bytes before one
        # references it (over-approximation)
        ptrs = []
        for o in range(0, len(self.data) - 3, 2):
            v = struct.unpack('>I', self.data[o:o + 4])[0]
            if v in self.calls: ptrs.append((B + o, v))
        for k, f in enumerate(self.funcs):
            i = self.at[f]
            while i < len(self.ins) and self.ins[i][0] < starts[k + 1]:
                lit = self.ins[i][3]
                if lit and B <= lit < self.end and lit not in self.calls:
                    for pa, v in ptrs:
                        if lit <= pa < lit + 0x200: self.callees[f].add(v)
                i += 1
        self.reach = {f: set() for f in self.funcs}
        for e, names in self.entries.items():
            seen, stack = set(), [e]
            while stack:
                f = stack.pop()
                if f in seen or f not in self.calls: continue
                seen.add(f); stack.extend(self.callees[f])
            for f in seen: self.reach[f].update(names)
        # functions that place cutscene actors, and their callers
        self.places_actors = {f for f, c in self.calls.items() if any(t == CUTSCENE_PLACE for _, t, _ in c)}
        # functions reachable from an actor-placing function (cutscene context)
        self.in_cutscene = set()
        for p in self.places_actors:
            stack = [p]
            while stack:
                f = stack.pop()
                if f in self.in_cutscene: continue
                self.in_cutscene.add(f); stack.extend(self.callees.get(f, ()))
        self.callers = {}
        for f, cs in self.callees.items():
            for t in cs: self.callers.setdefault(t, set()).add(f)
    def func_of(self, a):
        best = None
        for f in self.funcs:
            if f <= a: best = f
            else: break
        return best
    def static_objects(self, scenario=3):
        d = self.data
        p = struct.unpack('>I', d[0x180:0x184])[0]
        if not B <= p < self.end: return []
        q = struct.unpack('>I', d[p - B + 4 * ((scenario - 1) & 3):][:4])[0]
        if not B <= q < self.end: return []
        o = q - B; ids = []
        while o + 2 <= len(d) and struct.unpack('>h', d[o:o + 2])[0] != -1:
            ids.append(struct.unpack('>H', d[o:o + 2])[0]); o += 24
        return ids
