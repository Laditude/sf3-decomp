"""Static checks on scene functions, before any emulator test (seconds per file): the fault classes the tests let
through (5 Nov 2026).

    python -I tools/decomp/scene_lint.py [--disc D] [FILE ...]     the functions in C (decomp/<d>/scenes)
    python -I tools/decomp/scene_lint.py [--disc D] --todo          the batches' to-do lines: data and inner entries
    Lint(sc, flow).check(file, addr, text=None) -> [(check, message)]   one function (a draft, a fixer's packet)

Checks
  data   the 'function' looks like data: nothing calls it, and its bytes look like a table: an invalid instruction;
         an instruction scene code doesn't use (sett, sleep, trapa, ldtlb, rte, mac, tas.b); two file addresses in
         its instruction stream; nearly all halfwords below 0x100 with two that aren't nop or rts; or one halfword
         making up half of 8 bytes or more. Calibrated on the 29 known DATA lines (S3 X1BTL99's 22 header tables,
         X1BTL305/310/316/327, S1 X1BTL105 twice, X1BTL122): all flagged; over every function of the four discs 24
         more (S3 6, S1 11, S2 6, PD 1), all small tables of small numbers, none in C. The finder takes them for
         functions because a pointer to them is passed like a callback's, or (5 of them) they follow such a table.
  inner  the function starts inside another function's code: a second entry that runs in that function's stack
         frame, its locals set by the outer part (S3 X1DREAM 0x060603D4: the draft read them uninitialized, scene
         row 163 stalled)
  entries  the other way round: other code enters the function's code past its start (another start, a call's
         target, a word holding the address): its C, compiled over those bytes, would replace the entries (PD X1ILLUST
         0x0605E084 runs on into 0x0605E08C, which X1ILLUST's 0x0605E9E0 calls)
  sign   a global compared (<, >, <=, >=) or shifted right in the C with the other signedness than the code gives it
         (scene_pipe's Flow: cmp/gt, cmp/ge, cmp/pl, cmp/pz signed, cmp/hi, cmp/hs unsigned; a byte or halfword
         sign-extended unless extu follows). 64 compares of C written before the converter typed globals were wrong
         and passed every S3 test; S2 X1HNEND's counters, wrapping to -300, showed it (849238c). --fix (or fix())
         changes those casts.
"""
import os, re, sys, struct, collections, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
for p in (HERE, os.path.join(HERE, '..', 'sh2')):
    if p not in sys.path: sys.path.insert(0, p)
import scenes, disasm

RARE = {'sett', 'sleep', 'trapa', 'ldtlb', 'rte', 'mac.l', 'mac.w', 'tas.b'}
FATAL = ('data', 'inner', 'entries', 'sign')
CAST_RE = re.compile(r'\(\*\(volatile ([us])(8|16|32) \*\)')
REL = r'(<=|>=|<(?![<=])|>(?![>=]))'


def close(t, i):
    """the index after the parenthesis that closes t[i] == '('"""
    d = 0
    for k in range(i, len(t)):
        if t[k] == '(': d += 1
        elif t[k] == ')':
            d -= 1
            if d == 0: return k + 1
    return None


class Facts:
    """one scene file: who calls each start, the words holding addresses, which starts lie in another's code"""

    def __init__(self, sc, file, flow):
        self.d, self.fs = sc.data[file], sc.funcs[file]
        self.m = disasm.Module(self.d, scenes.BASE)
        self.flow = lambda a: flow(self.m, set(self.fs[a]['code']))
        self.calls = collections.Counter(t for a in self.fs for t in self.flow(a).targets.values())
        self.words = collections.Counter(struct.unpack_from('>I', self.d, o)[0] for o in range(0, len(self.d) - 3, 2))
        code = {pc for f in self.fs.values() for pc in f['code']}
        # a switch table's halfwords are no pointers either (S3 X1BTL309's `0606 0606` in 0x06060604's table, which
        # made its second push look entered; 10 Nov 2026, as scenes.py's inner_words())
        code |= {a for s in self.fs for a, sz in self.m.walk(s)[1].items() if sz == 2}
        self.pointers = collections.Counter(          # aligned words outside the code: tables, literal pools
            struct.unpack_from('>I', self.d, o)[0] for o in range(0, len(self.d) - 3, 4)
            if scenes.BASE + o not in code and scenes.BASE + o + 2 not in code)
        self.owners = collections.defaultdict(list)
        for a, f in self.fs.items():
            for pc in f['code']: self.owners[pc].append(a)

    def data(self, a):
        """the reasons a start looks like a table, or []. An address the analysis no longer takes for a start (scenes.py
        leaves tables out since 10 Nov 2026: S1 X1BOCHIM 0x0605FDD2) is judged by its walk, as it was as a start"""
        if self.calls[a]: return []
        f = self.fs.get(a)
        code = sorted(f['code']) if f else sorted(self.m.walk(a)[0])
        m, cs = self.m, set(code)
        ins = [disasm.decode(m.w(pc), pc) for pc in code]
        ws = [m.w(pc) for pc in code]
        why = []
        bad = sum(1 for i in ins if i.kind == 'bad')
        if bad: why.append(f'{bad} invalid instructions')
        rare = sorted({i.mn for i in ins if i.mn in RARE})
        if rare: why.append('instructions scene code does not use: ' + ', '.join(rare))
        ptrs = sum(1 for pc in code if pc + 2 in cs and scenes.BASE <= m.l(pc) < scenes.BASE + len(self.d))
        if ptrs >= 2: why.append(f'{ptrs} file addresses in its instructions')
        small = [w for w in ws if w < 0x100]
        if ws and len(small) >= 0.8 * len(ws) and sum(1 for w in small if w not in (0x0009, 0x000B)) >= 2:
            why.append(f'{len(small)} of {len(ws)} halfwords below 0x100')
        top = collections.Counter(ws).most_common(1)[0][1] if ws else 0
        if 2 * len(code) >= 8 and top >= 0.5 * len(ws): why.append(f'one halfword {top} of {len(ws)} times')
        return why

    def inner(self, a):
        """the functions whose code holds a's first instruction"""
        return [b for b in self.owners.get(a, []) if b != a]

    def entries(self, a):
        """addresses inside a's code, not its start, that something enters: another start, a call's target, or an
        aligned word outside the code (a table, a literal) that points at a prologue there (sts.l pr / mov.l rN,@-r15).
        Words alone were coincidences in every case of 5 Nov (coordinates, pixels, return addresses left in data)"""
        f = self.fs.get(a)
        if not f: return []
        code = set(f['code'])
        hits = {b for b in self.fs if b != a and b in code}
        hits |= {x for x in self.calls if x != a and x in code}
        hits |= {x for x in self.pointers if x != a and x in code and x & 1 == 0
                 and (self.m.w(x) == 0x4F22 or self.m.w(x) & 0xFF0F == 0x2F06)}
        return sorted(hits)


def code_sign(fl, g, size):
    """'s' or 'u' as the code treats global g in compares and extensions, None where it doesn't say"""
    mk = fl.marks.get(('g', g), set())
    if size == 4:
        if 's' in mk and 'u' not in mk: return 's'
        if 'u' in mk and 's' not in mk: return 'u'
        return None
    if g not in fl.loaded: return None
    if 'z' in mk: return 'u'
    return 's' if 's' in mk and 'u' not in mk else None


class Lint:
    def __init__(self, sc, flow, lib=None):
        self.sc, self.flow, self.facts = sc, flow, {}
        self.syms = collections.defaultdict(dict)                     # name -> {model file: address}
        for s in (lib.syms if lib else []):
            if s['disc'] == sc.disc: self.syms[s['name']][s['file']] = s['addr']

    def of(self, file):
        if file not in self.facts:
            if len(self.facts) > 8: self.facts.clear()
            self.facts[file] = Facts(self.sc, file, self.flow)
        return self.facts[file]

    def casts(self, file, addr, text):
        """[(start, end, sign in the C, size, global, sign in the code)] for each compared or shifted global"""
        fa = self.of(file)
        if addr not in fa.fs: return []
        fl = fa.flow(addr)
        out = []
        for mo in CAST_RE.finditer(text):
            j = close(text, mo.start())
            if j is None: continue
            expr = text[mo.end():j - 1].strip()
            before, after = text[:mo.start()].rstrip(), text[j:].lstrip()
            # an unsigned byte or halfword compared equal to a negative constant never is: the original's mov.b /
            # mov.w sign-extends before cmp/eq #-1 (8 Nov 2026: S3 X1IWAOKA's "played" marker 0xFF read as u8 never
            # equalled -1, and a stop sound repeated 95 times; X1REMOTE, X1DAIDAI, X1TODI00 the same)
            neg = mo.group(1) == 'u' and mo.group(2) != '32' and (re.match(r'(==|!=)\s*-\d', after)
                                                                   or re.search(r'-\d+\s*(==|!=)$', before))
            if not (neg or re.search(REL + r'$', before) or re.match(REL, after) or re.match(r'>>(?!=)', after)): continue
            recast = re.search(r'\(\s*(signed |unsigned )?(char|short|[us]8|[us]16|uchar|ushort|byte|word)\s*\)\s*\(?\s*$',
                               before)                 # (short)(*(volatile u16 *)g) < x: the cast decides
            if recast and mo.group(2) != '32': continue
            m1 = re.fullmatch(r'(0x[0-9A-Fa-f]{8})', expr)
            m2 = re.fullmatch(r'\(?\s*\(?\s*(?:\([\w ]+\*\s*\)\s*)?&\s*(\w+)\s*\)?\s*(?:\+\s*(0x[0-9A-Fa-f]+|\d+))?\s*\)?', expr)
            if m1: g = int(m1.group(1), 16)
            elif m2 and file in self.syms.get(m2.group(1), {}):
                g = self.syms[m2.group(1)][file] + (int(m2.group(2), 0) if m2.group(2) else 0)
            else: continue
            size = int(mo.group(2)) // 8
            want = 's' if neg else code_sign(fl, g, size)
            out.append((mo.start(), mo.end(), mo.group(1), size, g, want))
        return out

    def check(self, file, addr, text=None):
        fa = self.of(file)
        found = []
        why = fa.data(addr)
        if why: found.append(('data', 'looks like data, not code: ' + '; '.join(why)))
        inside = fa.entries(addr)
        if inside:
            found.append(('entries', 'other code enters it at ' + ', '.join(f'0x{x:08X}' for x in inside) + ': its C would '
                          'replace those entries; leave it original (HELD), or split it there (each entry its own '
                          'function)'))
        outer = fa.inner(addr)
        if outer:
            found.append(('inner', 'starts inside ' + ', '.join(f'0x{b:08X}' for b in outer) + ': a second entry, '
                          'running in that function\'s stack frame; leave it original (HELD) unless the C sets up '
                          'the same frame'))
        for s, e, have, size, g, want in self.casts(file, addr, text or '') if text else []:
            if want and want != have:
                found.append(('sign', f'0x{g:08X} is {have}{8 * size} in the C, but the code treats it as '
                                      f'{want}{8 * size} (compares or extends it so)'))
        return found

    def fix(self, file, addr, text):
        """the text with each wrongly signed compared global's cast changed, and how many"""
        n = 0
        for s, e, have, size, g, want in sorted(self.casts(file, addr, text), reverse=True):
            if want and want != have:
                text = text[:s] + f'(*(volatile {want}{8 * size} *)' + text[e:]; n += 1
        return text, n


def units(disc):
    """(source path, line, model file, address, text) of every function in C on the disc: its LIB blocks (the
    disc's own lib files; S3's on S3) and its x1 files' ORIG functions"""
    src = scenes.disc_src(disc)
    lib = scenes.Library(disc)
    for b in lib.blocks:
        if b['disc'] == disc: yield b['path'], b['line'], b['file'], b['addr'], '\n'.join(b['body'])
    for fn in sorted(os.listdir(src)):
        if not (fn.startswith('x1') and fn.endswith('.c')): continue
        path, file = os.path.join(src, fn), fn[:-2].upper() + '.BIN'
        lines = open(path, encoding='utf-8').read().split('\n')
        i = 0
        while i < len(lines):
            mo = re.match(r'\s*ORIG\(\s*(0x[0-9A-Fa-f]+)\s*\)', lines[i])
            if mo:
                j = i
                while j < len(lines) and lines[j].rstrip() != '}': j += 1
                yield path, i + 1, file, int(mo.group(1), 16), '\n'.join(lines[i:j + 1])
                i = j + 1; continue
            i += 1


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('files', nargs='*')
    ap.add_argument('--disc', default=os.environ.get('SCENES_DISC', 'S3'))
    ap.add_argument('--todo', action='store_true', help='check the batches\' to-do lines (data, inner) instead')
    ap.add_argument('--fix', action='store_true', help='change the wrongly signed casts in the sources')
    ap.add_argument('--packet', nargs='+', help='packets\' drafts (todo/<FILE>_<ADDR>.c): check them (--fix: fix them)')
    a = ap.parse_args()
    disc = a.disc.upper()
    scenes.set_disc(disc)
    Scenes = scenes.Scenes
    import scene_pipe as sp                            # Flow (it wraps scenes.Scenes for itself)
    sp.set_disc(disc)
    sc = Scenes(disc)
    lint = Lint(sc, sp.flow, scenes.Library(disc))
    only = {f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files}
    bad = 0
    if a.packet:
        for p in a.packet:
            mo = re.match(r'(X1\w+?)_([0-9A-Fa-f]{8})\.c$', os.path.basename(p), re.I)
            if not mo: print(f'{p}: not a packet draft (<FILE>_<ADDR>.c)'); bad += 1; continue
            file, addr = mo.group(1).upper() + '.BIN', int(mo.group(2), 16)
            text = open(p, encoding='utf-8').read()
            found = lint.check(file, addr, text)
            for k, msg in found: print(f'{os.path.basename(p)}: {k}: {msg}')
            bad += len(found)
            if a.fix:
                new, n = lint.fix(file, addr, text)
                if n: open(p, 'w', encoding='utf-8', newline='\n').write(new); print(f'{os.path.basename(p)}: {n} casts fixed')
        print(f'{len(a.packet)} packets, {bad} findings')
        sys.exit(1 if bad else 0)
    if a.todo:
        rows = [(f, r) for f, rs in sp.batch_rows().items() for r in rs if not only or f in only]
        for f, r in sorted(rows, key=lambda x: (x[0], x[1]['addr'])):
            if f not in sc.funcs: continue
            for k, msg in lint.check(f, r['addr']):
                bad += 1
                print(f'{f} {r["addr"]:08X} ({r["kind"]}, batch {r["batch"]}): {k}: {msg}')
        print(f'{disc}: {len(rows)} to-do lines, {bad} findings')
        sys.exit(1 if bad else 0)
    n, fixes = 0, collections.defaultdict(list)
    for path, line, file, addr, text in units(disc):
        if only and file not in only or file not in sc.funcs: continue
        n += 1
        for k, msg in lint.check(file, addr, text):
            bad += 1
            print(f'{os.path.basename(path)}:{line} {file} {addr:08X}: {k}: {msg}')
            if k == 'sign': fixes[path].append((line, file, addr))
    if a.fix:
        for path, L in fixes.items():
            t = open(path, encoding='utf-8').read()
            lines = t.split('\n')
            for line, file, addr in sorted(set(L), reverse=True):
                j = line - 1
                while lines[j].rstrip() != '}': j += 1
                body, k = lint.fix(file, addr, '\n'.join(lines[line - 1:j + 1]))
                lines[line - 1:j + 1] = body.split('\n')
            open(path, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines))
            print('fixed', os.path.basename(path))
    print(f'{disc}: {n} functions in C checked, {bad} findings')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
