"""Who reads or writes an address range (2 Dec 2026; the tool of the wide-ids review A's lessons, R1).

    python -I tools/decomp/range_readers.py LO-HI [LO-HI ...] [--stride N --count M] [--counts 64,80] [--ref REV]
                                            [--no-c] [--no-bin] [--discs S1,S2,S3,PD] [--self] [--json] [--files]
    python -I tools/decomp/range_readers.py 0x0604AD00-0x0604B480          the places and models of X006's block window
    python -I tools/decomp/range_readers.py 0x0609B0D0 --stride 2 --count 80    one table: LO .. LO + stride * count

A size survey, a table move or an id widening is committed only with this tool's output in its handover, every hit explained
(docs/PC_SIZES.md "Before moving or widening anything"). The 13 functions of branch x006-window-ptrs (2 Dec 2026) were
missed by searches that covered only the module's C and one spelling; this tool covers all of it:

C side. Every text file under decomp/ (modules, decomp/s3 LIB/LIBSYM, the per-scene C of S1/S2/S3/PD, EFFECT.BIN C, 1ST, drv68k,
include) and tools/port, tools/decomp (--no-tools to skip those). A hit is, in code or in a comment:
  - a hex literal in the range: 0x0604AD00, 0x604ad00 (any case, 5-8 digits), the cache-through mirror 0x2604AD00;
    a decimal literal of 65,536 or more;
  - a symbol (#define NAME ...; the file's own defines first, then a header's define that no other header redefines) whose value
    is in the range: QUADS, PC_SZ_*;
  - a chain "base + offset" ("0x06048960 + 0x24C0", "BASE + 8", "0x06000000 | 0x4AD00") whose running value reaches the range.
  Each hit names its enclosing function (and the ORIG address it replaces) or "file level" for a define/declaration/table.
  --counts N,N (and, with --stride/--count, the stride and the count and count-1 in decimal and hex) lists, under a function that has
  a hit, its lines that use those numbers as bounds, strides or masks ("count?": candidates to read, not findings).
Binary side. Every *.BIN of the discs (Work\\S1, S2, S3, PD; else Work\\builder\\from_disc\\<newest>\\<disc>), read at run time, nothing
  copied: each aligned 32-bit big-endian word in the range (cache or cache-through). The words are literal pools only: an address
  built from a halfword load or arithmetic is not seen (the C side's chain rule covers the C source of those). The unit's own
  words (a module's span, from its .setup BASE) are counted but not listed (--self lists them). Each listed hit says whether the
  site is C: a scene file by the build report Work\\decomp_build\\<disc>\\scenes\\<file>.txt (the slot is "C" or kept original), a
  module by its .setup function list against the ORIG() addresses of the module's C (S3 and PD; S1/S2 modules and 1ST of the
  other discs say "?"), EFFECT.BIN by the block (offset // 0x8000, base 0x06048D00) and the nearest ORIG of the block's C.
  "kept original" means the function runs from the disc's bytes: it keeps the Saturn address and count whatever the C says.
--ref REV reads the C side from a git revision (git cat-file) instead of the working tree, for a before/after or a test.
Exit 0; the output is the list (no verdict): read every line."""
import os, re, sys, json, bisect, subprocess, argparse, collections

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))


def work_root():
    w = os.environ.get('SF3_WORK')
    if w: return w
    d = ROOT
    while True:                                      # a worktree under Work/tmp/*/wt: the Work folder above it
        if os.path.basename(d).lower() == 'work' and os.path.isdir(os.path.join(d, 'S3')): return d
        p = os.path.dirname(d)
        if p == d: break
        d = p
    return os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))


WORK = work_root()
C_EXT = ('.c', '.h', '.s', '.S', '.inc', '.asm', '.ld', '.md', '.txt', '.cfg')
TOOL_EXT = ('.py', '.c', '.h')
DISC_DIR = {'S1': 'decomp/s1', 'S2': 'decomp/s2', 'S3': 'decomp/s3', 'PD': 'decomp/pd'}
SCENE_BASE = 0x0605E000
EFFECT_BASE, EFFECT_SLOT = 0x06048D00, 0x8000

HEXLIT = r'0[xX][0-9a-fA-F]+[uUlL]*'
OPERAND = r'(?:' + HEXLIT + r'|\d+[uUlL]*|[A-Za-z_]\w*)'
CHAIN = re.compile(r'(?<![\w.])(' + OPERAND + r')((?:\s*[-+|]\s*' + OPERAND + r')*)')
TOKEN = re.compile(OPERAND)
HEXRE = re.compile(r'(?<![\w])0[xX]([0-9a-fA-F]{5,8})(?![\w])')
MASK = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
DEFINE = re.compile(r'^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(?![\w(])[ \t]*(.*)$', re.M)
ORIG_RE = re.compile(r'(?:ORIG\(\s*|LIB\(\s*\w+\s*,\s*)(0[xX][0-9a-fA-F]+)\s*\)')      # ORIG(addr) and LIB(file, addr) headers


def norm(v):
    """the cache-through mirror 0x2xxxxxxx is the same RAM as 0x0xxxxxxx"""
    return v - 0x20000000 if 0x20000000 <= v < 0x30000000 else v


def parse_ranges(a):
    out = []
    for r in a.ranges:
        if '-' in r:
            lo, hi = r.split('-', 1)
            out.append((int(lo, 0), int(hi, 0)))
        else:
            lo = int(r, 0)
            if a.stride and a.count: out.append((lo, lo + a.stride * a.count))
            else: out.append((lo, lo + 4))
    return [(norm(lo), norm(hi)) for lo, hi in out]


def in_ranges(v, rngs):
    v = norm(v)
    for i, (lo, hi) in enumerate(rngs):
        if lo <= v < hi: return i
    return None


# ----------------------------------------------------------------------------------------------- sources

def git(*args):
    return subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True).stdout


def read_sources(ref, tools=True):
    """[(relpath, text)] of the text files the C side covers: the working tree, or git revision `ref`"""
    roots = [('decomp', C_EXT)] + ([('tools/port', TOOL_EXT), ('tools/decomp', TOOL_EXT)] if tools else [])
    names = []
    if ref:
        for root, ext in roots:
            for p in git('ls-tree', '-r', '--name-only', ref, '--', root).decode('utf-8', 'replace').split('\n'):
                if p.endswith(ext): names.append(p)
        proc = subprocess.Popen(['git', '-C', ROOT, 'cat-file', '--batch'], stdin=subprocess.PIPE, stdout=subprocess.PIPE)
        out = []
        for p in names:
            proc.stdin.write(f'{ref}:{p}\n'.encode()); proc.stdin.flush()
            hdr = proc.stdout.readline().split()
            if len(hdr) < 3 or hdr[1] != b'blob': continue
            n = int(hdr[2]); data = proc.stdout.read(n); proc.stdout.read(1)
            out.append((p, data.decode('utf-8', 'replace')))
        proc.stdin.close(); proc.wait()
        return out
    out = []
    for root, ext in roots:
        base = os.path.join(ROOT, *root.split('/'))
        for dp, dn, fn in os.walk(base):
            dn[:] = [d for d in dn if d not in ('__pycache__', '.git')]
            for f in fn:
                if f.endswith(ext):
                    p = os.path.join(dp, f)
                    try: out.append((os.path.relpath(p, ROOT).replace('\\', '/'), open(p, encoding='utf-8', errors='replace').read()))
                    except OSError: pass
    return out


# ----------------------------------------------------------------------------------------------- parsing

class Src:
    """one parsed file: masked code, comments, functions (scopes by line), defines"""
    def __init__(self, path, text):
        self.path, self.text = path, text
        self.is_py = path.endswith('.py')
        self.starts = [0] + [m.end() for m in re.finditer('\n', text)]
        self.comments = []                                   # (offset, text)
        if self.is_py:
            self.code = text
        else:
            def blank(m):
                s = m.group(0)
                if s[0] in '/' : self.comments.append((m.start(), s))
                return re.sub(r'[^\n]', ' ', s)
            self.code = MASK.sub(blank, text)
        self.scope_starts = []
        self.scopes = []                                     # (start_line, end_line, name, orig) 1-based lines
        self.defs = {}
        self.scope_starts = []
        self.macros = []                                     # (start_line, end_line, name) of every #define
        if not self.is_py: self.parse_scopes(); self.parse_defines()

    def line_of(self, off):
        return bisect.bisect_right(self.starts, off)         # 1-based

    def macro_at(self, line):
        for st, en, name in self.macros:
            if st <= line <= en: return name
        return None

    def parse_defines(self):
        for m in re.finditer(r'(?m)^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)((?:[^\n]*\\\n)*[^\n]*)', self.code):
            self.macros.append((self.line_of(m.start()), self.line_of(m.end()), m.group(1)))
        t =re.sub(r'\\\n', ' ', self.code)
        for m in DEFINE.finditer(t):
            self.defs[m.group(1)] = m.group(2).strip()

    def parse_scopes(self):
        pre = re.sub(r'(?m)^[ \t]*#(?:[^\n]*\\\n)*[^\n]*', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), self.code)
        pre = self.first_branches(pre)
        depth, last, start = 0, 0, 0
        cur = None
        for m in re.finditer(r'[{};]', pre):
            c = m.group(0)
            if c == '{':
                depth += 1
                if depth == 1:
                    cur = self.header(pre[last:m.start()]); start = self.line_of(m.start())
                    # the header's own lines belong to the function too (a hit in its signature)
                    hl = self.line_of(last + len(pre[last:m.start()]) - len(pre[last:m.start()].lstrip())) if pre[last:m.start()].strip() else start
                    start = min(start, hl)
            elif c == '}':
                depth = max(0, depth - 1)
                if depth == 0:
                    if cur: self.scopes.append((start, self.line_of(m.start()), cur[0], cur[1]))
                    cur = None; last = m.end()
            elif depth == 0:
                last = m.end()
        self.scope_starts = [s[0] for s in self.scopes]

    def first_branches(self, pre):
        """blank the #else / #elif branches (the directives themselves are already blanked in `pre`): both branches of an #if can
        hold braces that only balance one at a time (2 Dec: x008_item_equip's #if/#else around an `if (` header)"""
        lines, code = pre.split('\n'), self.code.split('\n')
        stack, out = [], []                                   # per open #if: are we in its #else / #elif branch
        for i, ln in enumerate(lines):
            d = re.match(r'[ \t]*#[ \t]*(\w+)', code[i]) if i < len(code) else None
            k = d.group(1) if d else ''
            if k in ('if', 'ifdef', 'ifndef'): stack.append(False)
            elif k in ('else', 'elif') and stack: stack[-1] = True
            elif k == 'endif' and stack: stack.pop()
            out.append(re.sub(r'[^\n]', ' ', ln) if any(stack) and not k else ln)
        return '\n'.join(out)

    @staticmethod
    def header(h):
        orig = ORIG_RE.search(h)
        orig = orig.group(1) if orig else None
        h2 = ORIG_RE.sub(' ', h)
        h2 = re.sub(r'__attribute__\s*\(\(.*?\)\)', ' ', h2, flags=re.S)
        if '=' in h2.split('(')[0] or re.match(r'\s*(?:typedef|struct|union|enum|static\s+const\s+\w+\s+\w+\s*\[)', h2) and '(' not in h2:
            ids = re.findall(r'[A-Za-z_]\w*', h2.split('=')[0])
            return ('data:' + (ids[-1] if ids else '?'), orig)
        m = re.search(r'([A-Za-z_]\w*)\s*\(', h2)
        if m and m.group(1) not in ('if', 'while', 'for', 'switch'): return (m.group(1), orig)
        ids = re.findall(r'[A-Za-z_]\w*', h2)
        return ('data:' + (ids[-1] if ids else '?'), orig)

    def scope_at(self, line):
        i = bisect.bisect_right(self.scope_starts, line) - 1
        if i >= 0 and self.scopes[i][0] <= line <= self.scopes[i][1]:
            return self.scopes[i]
        return None


def eval_expr(expr, env, glob, seen=()):
    """the value of a #define's text when it is a plain integer expression of literals and other such names, else None"""
    e = re.sub(r'\(\s*(?:unsigned|signed|volatile|const|u8|u16|u32|s8|s16|s32|int|long|short|char|void|\*|\s)+\)', ' ', expr)
    e = re.sub(r'\b(0[xX][0-9a-fA-F]+|\d+)[uUlL]+\b', r'\1', e)
    if not re.fullmatch(r'[\w\s+\-*()<>|&~^%/]*', e): return None

    def sub(m):
        n = m.group(0)
        if re.fullmatch(r'0[xX][0-9a-fA-F]+|\d+', n): return n
        if n in seen: raise ValueError
        x = env.get(n)
        v = eval_expr(x, env, glob, seen + (n,)) if x is not None else (glob.get(n) if n in glob else None)
        if v is None: raise ValueError
        return '(' + str(v) + ')'
    try:
        e = re.sub(r'[A-Za-z_]\w*|0[xX][0-9a-fA-F]+|\d+', sub, e).replace('/', '//')
        v = eval(e, {'__builtins__': {}}, {})
        return v if isinstance(v, int) else None
    except Exception:
        return None


def global_defs(srcs):
    """a header's define that no other header redefines differently: name -> value"""
    texts = collections.defaultdict(set)
    for s in srcs:
        if s.path.endswith('.h'):
            for k, v in s.defs.items(): texts[k].add(v)
    one = {k: next(iter(v)) for k, v in texts.items() if len(v) == 1}
    glob = {}
    for k, v in one.items():
        x = eval_expr(v, one, {})
        if x is not None: glob[k] = x
    return glob


# ----------------------------------------------------------------------------------------------- the C side

def count_words(a):
    nums = set()
    for x in (a.counts or '').split(','):
        if x.strip(): nums.add(int(x, 0))
    if a.stride: nums.add(a.stride)
    if a.count: nums |= {a.count, a.count - 1}
    nums = {n for n in nums if n > 1}
    toks = set()
    for n in nums: toks |= {str(n), '0x%X' % n, '0x%x' % n, '0x%02X' % n}
    return sorted(toks, key=len, reverse=True)


def scan_c(srcs, rngs, a):
    glob = global_defs(srcs)
    toks = count_words(a)
    cnt_re = None
    if toks:
        T = '(?:' + '|'.join(re.escape(t) for t in toks) + ')'
        cnt_re = re.compile(r'(?:[<>=!*/%&+\-]=?\s*' + T + r'(?![\w])|(?<![\w.])' + T + r'\s*[<>*/%&)\]]|\[\s*' + T + r'\s*\])')
    hits = []
    for s in srcs:
        if a.no_tools and s.path.startswith('tools/'): continue
        found = []                                           # (line, kind, spelling, value, range index)
        lines = s.code.split('\n')
        for ln, line in enumerate(lines, 1):
            if not line.strip(): continue
            line = ORIG_RE.sub(lambda m: ' ' * len(m.group(0)), line)         # a header's own address is the function, not a reader
            dm = re.match(r'\s*#\s*define\s+([A-Za-z_]\w*)', line)
            skip_to = dm.end() if dm else 0
            for m in CHAIN.finditer(line):
                if m.start() < skip_to: continue
                first, rest = m.group(1), m.group(2)
                ops = TOKEN.findall(m.group(0)); opers = re.findall(r'[-+|]', m.group(0))
                vals = []
                for t in ops:
                    if re.fullmatch(HEXLIT, t, re.I): v = int(t.rstrip('uUlL'), 16)
                    elif re.fullmatch(r'\d+[uUlL]*', t): v = int(t.rstrip('uUlL'))
                    else:
                        v = None
                        e = s.defs.get(t)
                        v = eval_expr(e, s.defs, glob, (t,)) if e is not None else glob.get(t)
                    vals.append(v)
                acc = vals[0]
                if acc is None: continue
                base_is_addr = acc >= 0x10000 or re.fullmatch(HEXLIT, first, re.I)
                ri = in_ranges(acc, rngs) if base_is_addr else None
                if ri is not None and (re.fullmatch(HEXLIT, first, re.I) or acc >= 0x10000):
                    kind = 'literal' if re.fullmatch(r'0[xX]\w+|\d+', first.rstrip('uUlL')) else 'symbol'
                    if kind == 'literal' and not re.fullmatch(HEXLIT, first, re.I) and acc < 0x10000: kind = None
                    if kind: found.append((ln, kind, first, acc, ri))
                for i, op in enumerate(opers):
                    nv = vals[i + 1]
                    if nv is None or acc is None: break
                    acc = acc + nv if op == '+' else (acc | nv if op == '|' else acc - nv)
                    if base_is_addr and in_ranges(acc, rngs) is not None and in_ranges(vals[0], rngs) is None:
                        found.append((ln, 'chain', re.sub(r'\s+', ' ', m.group(0)).strip(), acc, in_ranges(acc, rngs)))
                        break
        for off, ctext in s.comments:                       # a name or a spelling in a comment: documentation, and a lead
            for m in HEXRE.finditer(ctext):
                v = int(m.group(1), 16)
                ri = in_ranges(v, rngs)
                if ri is not None:
                    found.append((s.line_of(off + m.start()), 'comment', m.group(0), v, ri))
        if not found: continue
        for ln, kind, sp, v, ri in found:
            sc = s.scope_at(ln)
            mac = s.macro_at(ln) if not sc else None
            hits.append({'file': s.path, 'line': ln, 'kind': kind, 'spelling': sp, 'value': '0x%08X' % norm(v), 'range': ri,
                         'func': sc[2] if sc else ('#define ' + mac if mac else None),
                         'orig': sc[3] if sc else None})
        if cnt_re:                                           # the numbers near, inside the functions that have a hit
            for sc in {s.scope_at(h[0]) for h in found if s.scope_at(h[0])}:
                for ln in range(sc[0], sc[1] + 1):
                    if cnt_re.search(lines[ln - 1]) and not any(h[0] == ln for h in found):
                        hits.append({'file': s.path, 'line': ln, 'kind': 'count?', 'spelling': lines[ln - 1].strip()[:90],
                                     'value': '', 'range': None, 'func': sc[2], 'orig': sc[3]})
    macs = {h['func'][8:] for h in hits if h['func'] and h['func'].startswith('#define ') and h['kind'] != 'count?'}
    if macs:                                                 # a macro whose body holds the address: its uses are the readers
        have = {(h['file'], h['line'], h['spelling']) for h in hits}
        use = re.compile(r'(?<![\w])(' + '|'.join(re.escape(m) for m in sorted(macs)) + r')(?![\w])')
        for s in srcs:
            if s.is_py or (a.no_tools and s.path.startswith('tools/')): continue
            for ln, line in enumerate(s.code.split('\n'), 1):
                for m in use.finditer(line):
                    if (s.path, ln, m.group(1)) in have or s.macro_at(ln) == m.group(1) or re.match(r'\s*#\s*(?:define|undef)\s', line): continue
                    sc = s.scope_at(ln)
                    hits.append({'file': s.path, 'line': ln, 'kind': 'via macro', 'spelling': m.group(1), 'value': '', 'range': None,
                                 'func': sc[2] if sc else None, 'orig': sc[3] if sc else None})
    return hits


def orig_index(srcs):
    """ORIG address -> [(file, function)], and per file the address set"""
    by_addr, by_file = collections.defaultdict(list), collections.defaultdict(set)
    for s in srcs:
        if not s.path.endswith('.c'): continue
        for (st, en, name, orig) in s.scopes:
            if orig:
                v = int(orig, 16)
                by_addr[v].append((s.path, name)); by_file[s.path].add(v)
    return by_addr, by_file


# ----------------------------------------------------------------------------------------------- the binary side

def disc_dir(disc):
    d = os.path.join(WORK, disc)
    if os.path.isdir(d): return d
    root = os.path.join(WORK, 'builder', 'from_disc')
    if os.path.isdir(root):
        cand = sorted((os.path.getmtime(os.path.join(root, h)), h) for h in os.listdir(root) if os.path.isdir(os.path.join(root, h, disc)))
        if cand: return os.path.join(root, cand[-1][1], disc)
    return None


def parse_setup(path):
    base, funcs = None, []
    try:
        for ln in open(path):
            p = ln.split()
            if p and p[0] == 'BASE': base = int(p[1], 16)
            elif p and p[0] == 'FUNC': funcs.append(int(p[1], 16))
    except OSError: pass
    return base, sorted(funcs)


def report_slots(disc, fname):
    p = os.path.join(WORK, 'decomp_build', disc, 'scenes', fname + '.txt')
    out = []
    if not os.path.exists(p): return None
    for ln in open(p, errors='replace'):
        m = re.match(r'([0-9A-F]{8})\s+slot\s+(\d+)\s+(\S+)', ln)
        if m: out.append((int(m.group(1), 16), int(m.group(2)), m.group(3)))
    return out


def unit_dirs(disc):
    """[(folder, kind)]: the disc's module files (Work/<disc>) and its scene files (S3: Work/S3/scenes; S1/S2/PD: the untranslated copies in
    Work/decomp_build/<disc>/originals); else the same under the newest Work/builder/from_disc/<hash>"""
    roots = [WORK]
    fd = os.path.join(WORK, 'builder', 'from_disc')
    if os.path.isdir(fd):
        roots += [p for _, p in sorted((os.path.getmtime(os.path.join(fd, h)), os.path.join(fd, h)) for h in os.listdir(fd)
                                       if os.path.isdir(os.path.join(fd, h)))][::-1]
    out = []
    for kind, rel in (('module', [disc]), ('scene', ['S3', 'scenes'] if disc == 'S3' else ['decomp_build', disc, 'originals'])):
        for r in roots:
            d = os.path.join(r, *rel)
            if os.path.isdir(d): out.append((d, kind)); break
    return out


def scan_bin(rngs, a, by_addr, by_file):
    from array import array
    lo_all, hi_all = min(r[0] for r in rngs), max(r[1] for r in rngs)
    res = []
    for disc in a.discs.split(','):
        dirs = unit_dirs(disc)
        if not dirs: print(f'(no folder for {disc} under {WORK}: skipped)', file=sys.stderr); continue
        for d, kind in dirs:
            for f in sorted(os.listdir(d)):
                if not f.upper().endswith('.BIN'): continue
                p = os.path.join(d, f)
                data = open(p, 'rb').read()
                base, funcs = parse_setup(p + '.setup')
                if base is None and f.upper().startswith('X1'): base = SCENE_BASE
                n = len(data) & ~3
                arr = array('I', data[:n])
                if sys.byteorder == 'little': arr.byteswap()
                for i, v in enumerate(arr):
                    w = v & 0xDFFFFFFF                              # the cache-through mirror 0x2xxxxxxx is the same RAM
                    if not lo_all <= w < hi_all: continue
                    ri = in_ranges(w, rngs)
                    if ri is None: continue
                    o = i * 4
                    own = base is not None and f.upper() != 'EFFECT.BIN' and base <= w < base + len(data)
                    res.append(site(disc, f, data, o, w, ri, base, funcs, own, by_addr, by_file, a))
    return res


def site(disc, f, data, o, v, ri, base, funcs, own, by_addr, by_file, a):
    r = {'disc': disc, 'file': f, 'offset': o, 'value': '0x%08X' % norm(v), 'range': ri, 'self': own}
    fu = f.upper()
    if fu == 'EFFECT.BIN':
        blk, off = o // EFFECT_SLOT, o % EFFECT_SLOT
        addr = EFFECT_BASE + off
        r.update(addr='0x%08X' % addr, unit='E%02d' % blk)
        cf = os.path.join('decomp', 's3', 'effect')
        near = [(x, fl) for fl, s in by_file.items() if fl.startswith('decomp/s3/effect/') for x in s if x <= addr and x >= EFFECT_BASE]
        # the block's own C file names its block (/* EFFECT: E14 E15 */ or e<nn>.c): a function of it at or before the word
        near = [(x, fl) for x, fl in near if re.search(r'e%02d\.c$' % blk, fl) or fl.endswith('.c') and 'effect/e%02d' % blk in fl]
        if near:
            x, fl = max(near)
            r.update(status='C?', note=f'block E{blk:02d} has C ({os.path.basename(fl)}); nearest ORIG 0x{x:08X}: confirm in the C hits')
        else:
            r.update(status='orig?', note=f'no C file of block E{blk:02d} has a function at or before 0x{addr:08X}')
        return r
    if base is None:
        r.update(addr='', status='?', note='no base known'); return r
    addr = base + o
    r['addr'] = '0x%08X' % addr
    if fu.startswith('X1') and not funcs:
        slots = report_slots(disc, f)
        if slots is None:
            r.update(status='?', note='no build report'); return r
        for s0, n, kind in slots:
            if s0 <= addr < s0 + n:
                names = sorted({nm for fl, nm in by_addr.get(s0, []) if fl.startswith(DISC_DIR[disc] + '/')})[:3]
                r.update(unit='slot 0x%08X' % s0, status='C' if kind == 'C' else 'kept original',
                         note=(','.join(names) if names else '') + ('' if kind == 'C' else f' (slot kind {kind})'))
                return r
        r.update(status='data', note='outside every slot of the build report'); return r
    # a module or 1ST: the .setup's function list
    st = bisect.bisect_right(funcs, addr) - 1
    fn = funcs[st] if st >= 0 else None
    r['unit'] = ('func 0x%08X' % fn) if fn else ''
    mod = os.path.splitext(f)[0].lower()
    if disc in ('S3', 'PD'):
        cand = [by_file.get(f'{DISC_DIR[disc]}/{mod}.c', set())]
        if mod == '1st':
            cand = [set().union(*[s for fl, s in by_file.items() if re.match(DISC_DIR[disc] + r'/1st[\w]*\.c$', fl)])]
        have = set().union(*cand)
        if fn is None: r.update(status='data', note='before the first function')
        elif fn in have: r.update(status='C', note=','.join(sorted({nm for fl, nm in by_addr.get(fn, []) if fl.startswith(DISC_DIR[disc] + '/')})[:3]))
        else: r.update(status='kept original' if have else '?', note='no ORIG(0x%08X) in the module C' % fn if have else 'the module has no C file')
    else:
        r.update(status='?', note=f'{disc} modules: the C mapping is the disc build\'s; read the scene/module report')
    return r


# ----------------------------------------------------------------------------------------------- output

def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('ranges', nargs='+', help='LO-HI (hex) or LO (with --stride and --count)')
    ap.add_argument('--stride', type=lambda x: int(x, 0)); ap.add_argument('--count', type=lambda x: int(x, 0))
    ap.add_argument('--counts', help='more numbers to look for near the hits (bounds, strides, masks), comma separated')
    ap.add_argument('--ref', help='read the C side from this git revision')
    ap.add_argument('--no-c', action='store_true'); ap.add_argument('--no-bin', action='store_true')
    ap.add_argument('--no-tools', action='store_true', help='do not scan tools/port and tools/decomp')
    ap.add_argument('--discs', default='S1,S2,S3,PD'); ap.add_argument('--self', action='store_true', help='list the binaries\' own-span words')
    ap.add_argument('--json', action='store_true'); ap.add_argument('--files', action='store_true', help='C side: one line per file')
    a = ap.parse_args(argv)
    rngs = parse_ranges(a)
    srcs = [Src(p, t) for p, t in read_sources(a.ref, tools=not a.no_tools)]
    by_addr, by_file = orig_index(srcs)
    chits = [] if a.no_c else scan_c(srcs, rngs, a)
    bhits = [] if a.no_bin else scan_bin(rngs, a, by_addr, by_file)
    if a.json:
        print(json.dumps({'ranges': [['0x%08X' % lo, '0x%08X' % hi] for lo, hi in rngs], 'c': chits, 'bin': bhits}, indent=1)); return 0
    print('ranges: ' + ', '.join('0x%08X-0x%08X' % r for r in rngs) + (f'   (C side: git {a.ref})' if a.ref else '   (C side: working tree)'))
    if not a.no_c:
        real = [h for h in chits if h['kind'] != 'count?']
        print(f'\n== C side: {len(real)} hits in {len({h["file"] for h in real})} files (decomp/' + ('' if a.no_tools else ', tools/port, tools/decomp') + ')')
        fns = {(h['file'], h['func']) for h in real if h['func'] and not h['func'].startswith('#define ') and h['kind'] != 'comment'}
        print(f'   {len(fns)} functions/tables with a code hit; "file level" and "#define" hits are declarations: read their uses')
        byfile = collections.defaultdict(list)
        for h in chits: byfile[h['file']].append(h)
        for fl in sorted(byfile):
            hs = byfile[fl]
            kinds = collections.Counter(h['kind'] for h in hs if h['kind'] != 'count?')
            if a.files:
                print(f'  {sum(kinds.values()):4d}  {fl}  ' + ' '.join(f'{k}={n}' for k, n in sorted(kinds.items()))); continue
            print(f'  {fl}')
            for h in sorted(hs, key=lambda x: (x['line'], x['kind'])):
                where = (h['func'] + (f' [ORIG {h["orig"]}]' if h['orig'] else '')) if h['func'] else 'file level'
                if h['kind'] == 'count?': print(f'      {h["line"]:6d}  count?   {h["spelling"]}   in {where}')
                else: print(f'      {h["line"]:6d}  {h["kind"]:8s} {h["spelling"]} = {h["value"]}   in {where}')
    if not a.no_bin:
        shown = [h for h in bhits if a.self or not h['self']]
        print(f'\n== Original binaries: {len(shown)} words listed, {len(bhits) - len(shown)} in the unit\'s own span (not listed; --self)')
        grp = collections.defaultdict(list)
        for h in shown: grp[(h['disc'], h['file'])].append(h)
        for (disc, f), hs in sorted(grp.items()):
            c = collections.Counter(h['status'] for h in hs)
            print(f'  {disc} {f}: {len(hs)} (' + ', '.join(f'{k} {n}' for k, n in sorted(c.items())) + ')')
            if f.upper() == 'EFFECT.BIN':                    # one line a word: the same address in many blocks (the shared library part)
                g = collections.defaultdict(list)
                for h in hs: g[(h['addr'], h['value'])].append(h)
                for (ad, val), x in sorted(g.items()):
                    st = collections.Counter(h['status'] for h in x)
                    blocks = ','.join(h['unit'][1:] for h in x)
                    print(f'      @{ad}  -> {val}  blocks {blocks}  (' + ', '.join(f'{k} {n}' for k, n in sorted(st.items())) + ')')
                continue
            for h in hs:
                print(f'      @{h["addr"] or "off 0x%X" % h["offset"]}  -> {h["value"]}  {h["status"]:13s} {h.get("unit", "")}  {h.get("note", "")}')
        tot = collections.Counter(h['status'] for h in shown)
        print('  by status: ' + ', '.join(f'{k} {n}' for k, n in sorted(tot.items())))
        print('  (literal pools only; an address built in a register from halves is not seen)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
