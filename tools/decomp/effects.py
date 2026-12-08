"""S3's EFFECT.BIN in C: the 69 spell and special effect blocks (32 KB each, loaded to 0x06048D00 by 1ST 0x060124DC
for X014, slot x 0x8000; docs/ENGINE_NOTES.md "EFFECT.BIN"), each built as a hybrid at the base from a shared
library and the block's own C, and EFFECT.BIN rebuilt from the built blocks.

    python -I tools/decomp/effects.py scan                    functions and shared clusters -> OUT/scan.txt
    python -I tools/decomp/effects.py dis BLOCK [ADDR|LO-HI]  annotated disassembly (engine names from the decomp's C)
    python -I tools/decomp/effects.py where BLOCK:ADDR|NAME   every copy of a function
    python -I tools/decomp/effects.py build [BLOCK...]        hybrids -> OUT/E<nn>.BIN (+ .txt), OUT/src/E<nn>.c
    python -I tools/decomp/effects.py links [BLOCK...]        every built library copy's words against its model's
    python -I tools/decomp/effects.py audit [BLOCK...] [--data]  the built C's function words against the original's (wrong binds)
    python -I tools/decomp/effects.py cover [BLOCK...]        how much of each block is C -> OUT/cover.txt
    python -I tools/decomp/effects.py image [--out FILE]      EFFECT.BIN from the built blocks (the others original)

BLOCK: a slot number (6, E06). OUT is Work/decomp_build/S3/effect; the originals are Work/S3/effect/E<nn>.BIN, the
player's S3 disc's EFFECT.BIN cut at every 0x8000 (written from the disc when missing).

**The blocks** (12 Nov 2026 scan): every block starts with three jump stubs (0x06048D00 the effect's start, X014
0x0608B108; 0x06048D0C; 0x06048D18 its clean-up) and, but for block 2, the string "EFC-ERR"; then the effect
library, the effect's own code, its data and variables. 5,709 functions, 717 signatures: the library's 69 functions
(7,206 bytes of code) are in every block (block 2's 0x4C8 further on, 21 and 57 with a few variants), at the same
addresses in 68 blocks, but each block's copy names that block's own variables (laid out after its code), so the
copies differ in their literals: the scene files' case, and the C follows it (decomp/README.md "Scene files"):

- **The library** (decomp/s3/effect/lib*.c): each shared function once, `LIB(E00, 0x06048D2C)` (the block and address
  of the copy it was written from; the block runs to the next line that is "}"), linked into every block holding a
  copy of the same signature (instructions; literals inside the block area masked; other values exact). A variable
  or block function it names is `LIBSYM(E00, 0x0604BF78) extern s16 ef_x;`; its address in another block comes from
  lining up the literal pools of the two copies (a literal at a declared address or up to 0x100 above it, a field).
  Code shared by a few blocks only (a summon's model swap, a particle routine) is a library block as well.
- **A block's own code** (decomp/s3/effect/e<nn>.c, or one file for a group of near-identical blocks that names
  each block's copy with LIB): ORIG(0x...) functions of that block.
- **The header** decomp/s3/effect/effect.h: types and the engine (1ST, X014, X002, X013) the blocks call.

The build writes OUT/src/E<nn>.c (the library's text and present blocks as ORIG at the copy's address, the block's
own C, ENTRY() for every other function start, MIDDLE() for false starts) and runs tools/decomp/hybrid.py --pack
--pack-keep at 0x06048D00 on the 32 KB block: no overflow area (EFFECT.BIN goes on the disc as it is). The
blocks' variables after the code stay original bytes (initial values), so a rebuilt EFFECT.BIN is the original
with the replaced code: `image` puts every built block at its slot (slot x 0x8000) and the original's bytes
elsewhere, and checks that the blocks not built are byte-identical.
"""
import os, re, io, sys, json, struct, hashlib, argparse, contextlib, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
for p in (os.path.join(ROOT, 'tools', 'sh2'), os.path.join(ROOT, 'tools', 'disc'), os.path.join(ROOT, 'tools', 'text'),
          HERE):
    if p not in sys.path: sys.path.insert(0, p)
import disasm
import scenes as _sc                              # the scene files' finder and signatures, at this tool's base

BASE, SLOT, NBLOCKS = 0x06048D00, 0x8000, 69
AREA_END = BASE + SLOT
_sc.BASE, _sc.AREA_END = BASE, AREA_END           # (module globals the finder and signature read when called)
# (23 Nov 2026) the Work folder is SF3_WORK when it is set (emu/paths.py's rule): a builder run's own folder, made from the
# player's discs, never the developer's (the from-disc build read Work/tmp/Work/S3/EFFECT.BIN, a path made from the
# repository's place). A run with its own output (EFFECT_OUT, the builders) keeps the original blocks there too, so
# nothing is written into the work folder; EFFECT.BIN itself comes from it when it is there, else from the player's
# Scenario 3 disc (SF3_DISCS, tools/text/x5lib.py)
WORK = os.environ.get('SF3_WORK') or os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))
ORIGINAL = os.path.join(WORK, 'S3', 'EFFECT.BIN')
ORIGINALS = (os.path.join(os.environ['EFFECT_OUT'], 'originals') if os.environ.get('EFFECT_OUT')
             else os.path.join(WORK, 'S3', 'effect'))
OUT = os.environ.get('EFFECT_OUT') or os.path.join(WORK, 'decomp_build', 'S3', 'effect')
CACHE = os.path.join(OUT, 'cache')
SRC = os.path.join(ROOT, 'decomp', 's3', 'effect')
VERSION = 2                                       # of the analysis below (the cache is redone when it changes)


def _uses(m, code):
    """scenes._uses with the register values forgotten where a path ends (bra, rts, jmp, rte: 13 Nov 2026). The scene
    version follows the registers in address order across every branch, so a pointer loaded on one path and a
    register of the same number read through on another (block 68 0x0604BDF8 `mov.l @(lit),r8` for the ramp function
    0x0604B5FC, `mov.l @r8,r1` after a switch's jump) made the function look read as a table and left it out of
    the function list"""
    called, read, regs, clear = set(), set(), {}, False
    for pc in sorted(code):
        if clear == 'now': regs.clear(); clear = False
        elif clear: clear = 'now'
        ins = disasm.decode(m.w(pc), pc)
        if ins.target is not None: called.add(ins.target)
        if ins.mn in ('jsr', 'jmp') and ins.ops.strip('@') in regs: called.add(regs[ins.ops.strip('@')])
        r = _sc._READ_RE.match(ins.ops or '')
        if r and r.group(1) in regs and ins.mn.startswith('mov'): read.add(regs[r.group(1)])
        dst = (ins.ops or '').rsplit(',', 1)[-1]
        if re.fullmatch(r'r\d+', dst): regs.pop(dst, None)
        if ins.lit is not None and ins.litsize == 4 and m.inside(ins.lit) and ins.lit + 4 <= m.end:
            regs[dst] = m.l(ins.lit)
        if ins.mn in ('bra', 'rts', 'jmp', 'rte'): clear = 'next'    # forgotten after the delay slot
    return called, read


_sc._uses = _uses


def bname(x):
    """'6', '06', 'E06', 'E06.BIN' -> 'E06'"""
    x = str(x).upper().replace('.BIN', '')
    return 'E%02d' % int(x[1:] if x.startswith('E') else x)


def original_bytes():
    """the player's disc's EFFECT.BIN: Work/S3/EFFECT.BIN (SF3_WORK's), else read from the Scenario 3 disc (kept as
    Work/S3/EFFECT.BIN only in the developer's Work folder, SF3_WORK unset)"""
    if os.path.exists(ORIGINAL): return open(ORIGINAL, 'rb').read()
    import x5lib, iso
    d = iso.Iso(x5lib.DISCS['S3'])
    try:
        f = next(x for x in d.walk() if x['name'] == 'EFFECT.BIN')
        data = d.read(f['lba'], f['size'])
    finally:
        d.f.close()
    if not os.environ.get('SF3_WORK'):
        os.makedirs(os.path.dirname(ORIGINAL), exist_ok=True)
        open(ORIGINAL, 'wb').write(data)
    return data


def originals():
    """{'E00': 32 KB, ...}: the blocks of the player's disc's EFFECT.BIN (original_bytes), each also as ORIGINALS/E<nn>.BIN
    (the builds' base)"""
    data = original_bytes()
    os.makedirs(ORIGINALS, exist_ok=True)
    out = {}
    for s in range(len(data) // SLOT):
        n, b = 'E%02d' % s, data[s * SLOT:(s + 1) * SLOT]
        p = os.path.join(ORIGINALS, n + '.BIN')
        if not os.path.exists(p) or open(p, 'rb').read() != b: open(p, 'wb').write(b)
        out[n] = b
    return out


def used(b):
    """the bytes of a block in use (to the last non-zero byte, 4-aligned)"""
    return (len(b.rstrip(b'\0')) + 3) & ~3


class Blocks:
    """the blocks' functions ({start: dict(end, sig, size, code, selfs)}), cached in OUT/cache"""

    def __init__(self):
        self.data = originals()
        self.funcs = {}
        os.makedirs(CACHE, exist_ok=True)
        for n, d in self.data.items():
            u = d[:used(d)]
            h = hashlib.md5(u).hexdigest()[:16]
            p = os.path.join(CACHE, n + '.json')
            js = json.load(open(p)) if os.path.exists(p) else None
            if not js or js.get('hash') != h or js.get('version') != VERSION or js.get('scenes') != _sc.VERSION:
                m = _sc.find_functions(u)
                fs = {}
                for e, f in m.funcs.items():
                    end = max([pc + 2 for pc in f['code']] + [a + s for a, s in f['lits'].items()])
                    fs[e] = dict(end=end, sig=_sc.signature(m, f['code']), size=2 * len(f['code']),
                                 code=sorted(f['code']), selfs=_sc.self_literals(m, f['code']))
                js = dict(hash=h, version=VERSION, scenes=_sc.VERSION, funcs={f'{e:08X}': v for e, v in fs.items()})
                tmp = p + f'.{os.getpid()}.tmp'
                with open(tmp, 'w') as fh: json.dump(js, fh)
                os.replace(tmp, p)
            self.funcs[n] = {int(e, 16): v for e, v in js['funcs'].items()}
        self.by_sig = collections.defaultdict(list)          # sig -> [(block, start)]
        for n, fs in self.funcs.items():
            for e, f in sorted(fs.items()): self.by_sig[f['sig']].append((n, e))

    def nblocks(self, sig):
        return len({n for n, _ in self.by_sig[sig]})

    def copies(self, block, addr):
        f = self.funcs[block].get(addr)
        if not f: sys.exit(f'{block}: no function found at {addr:08X}')
        return self.by_sig[f['sig']]


# ---- names, for the disassembly ----------------------------------------------------------------------------------
# modules resident during a combat scene (their C's names); X014's base is shared with X016-X018, X032, X035: X014's
NAMED = ['1st*.c', 'x002.c', 'x003.c', 'x005.c', 'x006.c', 'x007.c', 'x011.c', 'x012.c', 'x013.c', 'x014.c', 'x045.c']


def engine_names():
    """{address: name} from the decomp's C: ORIG definitions, CALLF macros, MEM variables; and the effect C's own"""
    import glob
    out = {}
    files = [f for g in NAMED for f in sorted(glob.glob(os.path.join(ROOT, 'decomp', 's3', g)))]
    files += sorted(glob.glob(os.path.join(SRC, '*.[ch]')))
    for f in files:
        t = open(f, encoding='utf-8').read()
        for m in re.finditer(r'^ORIG\((0x[0-9A-Fa-f]+)\)[^\n(]*?(\w+)\s*\(', t, re.M):
            out.setdefault(int(m.group(1), 16), m.group(2))
        for m in re.finditer(r'^#define\s+(\w+)\s+CALLF\((?:FN1ST\()?(0x[0-9A-Fa-f]+)', t, re.M):
            out.setdefault(int(m.group(2), 16), m.group(1))
        for m in re.finditer(r'^#define\s+(\w+)\s+\(?MEM\w*\((0x[0-9A-Fa-f]+)\)', t, re.M):
            out.setdefault(int(m.group(2), 16), m.group(1))
        for m in re.finditer(r'^LIB(?:SYM)?\(\s*E(\d\d)\s*,\s*(0x[0-9A-Fa-f]+)\s*\)\s?(.*)$', t, re.M):
            nm = _sc._decl_name(m.group(3)) if 'extern' in m.group(3) else re.search(r'(\w+)\s*\(', m.group(3) or 'x(')
            nm = nm if isinstance(nm, str) or nm is None else nm.group(1)
            if nm: out.setdefault(('E' + m.group(1), int(m.group(2), 16)), nm)
    return out


def dis(block, rng=None):
    bl = Blocks()
    n = bname(block)
    d, fs = bl.data[n], bl.funcs[n]
    m = disasm.Module(d[:used(d)], BASE)
    names = engine_names()
    lits = {}
    for f in fs.values():
        for pc in f['code']:
            ins = disasm.decode(m.w(pc), pc)
            if ins.lit is not None and m.inside(ins.lit): lits[ins.lit] = ins.litsize
    starts = sorted(fs)
    if rng and '-' in rng:
        lo, hi = (int(x, 16) for x in rng.split('-'))
    elif rng:
        lo = int(rng, 16); hi = fs[lo]['end'] if lo in fs else lo + 0x100
    else:
        lo, hi = BASE, BASE + used(d)

    def nm(v):
        if (n, v) in names: return names[(n, v)]
        if v in names and not BASE <= v < AREA_END: return names[v]
        if BASE <= v < AREA_END:
            if v in fs:
                cs = bl.by_sig[fs[v]['sig']]
                return f'f_{v:08X}' + (f' [{bl.nblocks(fs[v]["sig"])} blocks]' if len(cs) > 1 else '')
            return 'var'
        return None
    pc = lo
    while pc < hi:
        if pc in fs:
            cs = bl.by_sig[fs[pc]['sig']]
            k = bl.nblocks(fs[pc]['sig'])
            print(f'\n; ---- {pc:08X} size {fs[pc]["size"]}' + (f'  shared: {k} blocks, {len(cs)} copies' if k > 1 else ''))
        if pc in lits and lits[pc] == 4 and pc % 4 == 0:
            v = m.l(pc); t = nm(v)
            print(f'{pc:08X}  .long {v:08X}' + (f'   ; {t}' if t else '')); pc += 4; continue
        if pc in lits and lits[pc] == 2:
            print(f'{pc:08X}  .word {m.w(pc):04X}'); pc += 2; continue
        w = m.w(pc); ins = disasm.decode(w, pc)
        note = ''
        if ins.lit is not None and m.inside(ins.lit):
            v = m.l(ins.lit) if ins.litsize == 4 else m.w(ins.lit)
            if ins.litsize == 2 and v & 0x8000: v -= 0x10000
            t = nm(v) if ins.litsize == 4 else None
            note = f'   ; ={v:#x}' + (f' {t}' if t else '')
        elif ins.target is not None:
            t = nm(ins.target)
            note = f'   ; {t}' if t and not t.startswith('var') else ''
        print(f'{pc:08X}  {w:04X}  {ins}{note}'); pc += 2


def scan():
    bl = Blocks()
    lib = Library()
    covered = block_sigs(bl, lib)
    rows = sorted(((bl.nblocks(s), s, L) for s, L in bl.by_sig.items() if bl.nblocks(s) > 1),
                  key=lambda r: (-r[0], r[2][0]))
    nf = sum(len(f) for f in bl.funcs.values())
    out = [f'{len(bl.data)} blocks, {nf} functions ({sum(f["size"] for v in bl.funcs.values() for f in v.values())} code '
           f'bytes), {len(bl.by_sig)} signatures; {sum(1 for s in bl.by_sig if bl.nblocks(s) > 1)} shared by 2+ blocks', '',
           'blocks  size  copies  in C  signature     first copy']
    for k, s, L in rows:
        f, e = L[0]
        out.append(f'{k:6d} {bl.funcs[f][e]["size"]:5d} {len(L):7d}  {"yes" if s in covered else "   "}  {s}  {f}:{e:08X}  '
                   + ' '.join(sorted({x[1:] for x, _ in L}))[:150])
    out += ['', 'per block: functions, code bytes; own (1 block): functions, bytes']
    for n in sorted(bl.funcs):
        fs = bl.funcs[n]
        own = [f for f in fs.values() if bl.nblocks(f['sig']) == 1]
        out.append(f'{n}  {len(fs):4d} {sum(f["size"] for f in fs.values()):6d}   own {len(own):3d} '
                   f'{sum(f["size"] for f in own):6d}   used {used(bl.data[n]):#06x}')
    os.makedirs(OUT, exist_ok=True)
    open(os.path.join(OUT, 'scan.txt'), 'w', newline='\n').write('\n'.join(out) + '\n')
    print('\n'.join(out[:1]), f'\n-> {os.path.join(OUT, "scan.txt")}')


# ---- the C sources ----------------------------------------------------------------------------------------------
LIB_RE = re.compile(r'^LIB\(\s*(E\d\d)\s*,\s*(0x[0-9A-Fa-f]+)\s*\)\s?(.*)$')
SYM_RE = re.compile(r'^LIBSYM\(\s*(E\d\d)\s*,\s*(0x[0-9A-Fa-f]+)\s*\)\s?(.*)$')
ORIG_RE = re.compile(r'^\s*ORIG\(\s*(0x[0-9A-Fa-f]+)\s*\)', re.M)


class Library:
    """decomp/s3/effect/lib*.c: prelude text, LIB blocks and LIBSYM declarations (EFFECT_LIBS: the files to take)"""

    def __init__(self):
        self.parts, self.blocks, self.syms = [], [], []
        only = [x.strip() for x in os.environ.get('EFFECT_LIBS', '').split(',') if x.strip()]
        files = sorted(f for f in os.listdir(SRC) if f.startswith('lib') and f.endswith('.c')) if os.path.isdir(SRC) else []
        for fn in files:
            if only and fn not in only: continue
            path = os.path.join(SRC, fn)
            lines = open(path, encoding='utf-8').read().split('\n')
            i, text, start = 0, [], 1
            while i < len(lines):
                ln = lines[i]
                m, s = LIB_RE.match(ln), SYM_RE.match(ln)
                if m:
                    if text: self.parts.append(('text', path, start, text)); text = []
                    j = i
                    while j < len(lines) and lines[j].rstrip() != '}': j += 1
                    if j == len(lines): sys.exit(f'{path}:{i + 1}: LIB block without a closing "}}" line')
                    body = [m.group(3)] + lines[i + 1:j + 1]
                    name = re.search(r'(\w+)\s*\(', _sc.strip_attributes(m.group(3) or lines[i + 1]))
                    self.blocks.append(dict(file=m.group(1), addr=int(m.group(2), 16), path=path, line=i + 1, body=body,
                                            name=name.group(1) if name else None))
                    self.parts.append(('block', len(self.blocks) - 1))
                    i = j + 1; start = i + 1
                    continue
                if s:
                    name = _sc._decl_name(s.group(3))
                    if not name: sys.exit(f'{path}:{i + 1}: LIBSYM without a declared name')
                    self.syms.append(dict(file=s.group(1), addr=int(s.group(2), 16), name=name, path=path, line=i + 1,
                                          decl=s.group(3)))
                    ln = s.group(3)
                text.append(ln); i += 1
            if text: self.parts.append(('text', path, start, text))


def own_source(block):
    """decomp/s3/effect/e<nn>.c, or the group file that names the block in its first line
    (`/* EFFECT: E14 E15 */`), unless EFFECT_OWN names the files to take (comma-separated, or none)"""
    cands = [os.path.join(SRC, block.lower() + '.c')]
    if os.path.isdir(SRC):
        for f in sorted(os.listdir(SRC)):
            if f.endswith('.c') and not f.startswith('lib'):
                p = os.path.join(SRC, f)
                head = open(p, encoding='utf-8').readline()
                if re.match(r'/\*\s*EFFECT:', head) and block in head.split(':', 1)[1].split(): cands.append(p)
    only = os.environ.get('EFFECT_OWN')
    for p in cands:
        if not os.path.exists(p): continue
        if only is not None and os.path.basename(p) not in [x.strip() for x in only.split(',')]: continue
        return p
    return None


def opt_flags():
    """{OPT_NAME: value} of the switches this build compiles with (HYBRID_EXTRA_CFLAGS' -DOPT_NAME[=V]); every other is 0"""
    out = {}
    for f in os.environ.get('HYBRID_EXTRA_CFLAGS', '').split():
        m = re.fullmatch(r'-D(OPT_\w+)(?:=(\S+))?', f)
        if m:
            try: out[m.group(1)] = int(m.group(2) or '1', 0)
            except ValueError: out[m.group(1)] = 1
    return out


def _opt_eval(cond, flags):
    """the value of an #if condition made only of OPT_ names (options.h defines every one), else None (not decided here)"""
    c = re.sub(r'/\*.*?\*/|//.*', '', cond).strip()
    names = set(re.findall(r'[A-Za-z_]\w*', c)) - {'defined'}
    if not names or any(not n.startswith('OPT_') for n in names): return None
    e = re.sub(r'defined\s*\(?\s*OPT_\w+\s*\)?', '1', c).replace('&&', ' and ').replace('||', ' or ')
    e = re.sub(r'!(?!=)', ' not ', e)
    e = re.sub(r'OPT_\w+', lambda m: str(flags.get(m.group(0), 0)), e)
    try: return bool(eval(e, {'__builtins__': {}}))
    except Exception: return None


def opt_text(text, flags=None):
    """text with the branches of #if blocks that test switches only and are not taken in this build (opt_flags) blanked; other
    conditions keep every branch, as before. (6 Dec 2026, spell looks) A block's own ORIG under `#if OPT_X` at the address of a
    library copy takes that copy's place only when X is on: with X off the copy is built as it always was"""
    flags = opt_flags() if flags is None else flags
    out, stack = [], []                         # per #if: [state (True kept, False dropped, None undecided), a branch taken]
    for ln in text.split('\n'):
        m = re.match(r'\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)', ln)
        if m:
            k, rest = m.group(1), m.group(2)
            if k in ('if', 'ifdef', 'ifndef'):
                v = _opt_eval(rest if k == 'if' else ('' if k == 'ifdef' else '!') + f'defined({rest.strip()})', flags)
                stack.append([v, v is True])
            elif k == 'elif' and stack and stack[-1][0] is not None:
                s = stack[-1]
                v = _opt_eval(rest, flags)
                s[0] = False if s[1] else v
                s[1] = s[1] or v is True
            elif k == 'else' and stack and stack[-1][0] is not None:
                s = stack[-1]
                s[0], s[1] = not s[1], True
            elif k == 'endif' and stack:
                stack.pop()
            out.append(ln)
            continue
        out.append('' if any(s[0] is False for s in stack) else ln)
    return '\n'.join(out)


def own_addresses(block, flags=None):
    p = own_source(block)
    if not p: return set()
    t = opt_text(open(p, encoding='utf-8').read(), flags)
    grp = re.match(r'/\*\s*EFFECT:', t)
    if grp:                                     # a group file: only the block's own section (#if EFFECT_BLOCK == n)
        t = group_text(t, block)
    return {int(x, 16) for x in ORIG_RE.findall(t)}


def switch_new(block):
    """the block's own functions that only a switch of this build defines (new code at the address of a library copy the
    block never calls: the spell looks' engine): not the original's function, so the audit leaves them out"""
    return own_addresses(block) - own_addresses(block, {})


def group_text(text, block):
    """a group file's text for one block: its sections `#if EFFECT_BLOCK == nn` ... `#endif` for other blocks taken
    out (the build compiles with -DEFFECT_BLOCK=nn; this only decides which ORIG lines are the block's)"""
    n = int(block[1:])
    out, skip = [], []
    for ln in text.split('\n'):
        m = re.match(r'\s*#if\s+EFFECT_BLOCK\s*==\s*(\d+)', ln)
        if m: skip.append(int(m.group(1)) != n); continue
        if skip and re.match(r'\s*#endif', ln): skip.pop(); continue
        if not any(skip): out.append(ln)
    return '\n'.join(out)


def resolve(bl, lib, block):
    """for one block: {LIB index: [addresses of its copies here]}, {symbol: address}, [problems], [copies left
    original]. A copy whose literals don't line up with its model's (another function called where the library
    calls one of its own, a variable that would be at two places) stays original and is reported"""
    lib_at = {(b['file'], b['addr']): i for i, b in enumerate(lib.blocks)}
    lib_name = {b['name']: i for i, b in enumerate(lib.blocks)}
    sym_at = collections.defaultdict(list)
    for s in lib.syms: sym_at[s['file']].append(s)
    copies, problems = {}, []
    for i, b in enumerate(lib.blocks):
        rf = bl.funcs.get(b['file'], {}).get(b['addr'])
        if not rf: problems.append(f'LIB {b["name"]}: no function at {b["file"]}:{b["addr"]:08X}'); continue
        mine = [e for n, e in bl.by_sig[rf['sig']] if n == block]
        if mine: copies[i] = set(mine)
    own = own_addresses(block)
    present = {i: set(v) - own for i, v in copies.items() if set(v) - own}
    # each candidate copy's names: the library's variables and functions its literals give, lined up with the
    # model copy's (why: a reason it can't be this block's copy of that LIB function)
    cand, probs = {}, []
    for i in sorted(present):
        b = lib.blocks[i]
        rsel = bl.funcs[b['file']][b['addr']]['selfs']
        for a in sorted(present[i]):
            names, why = {}, None
            for (_, vr), (_, vf) in zip(rsel, bl.funcs[block][a]['selfs']):
                j = lib_at.get((b['file'], vr))
                if j is not None:                           # a library function: its copy here
                    if j in copies and vf not in copies[j]:
                        why = f'calls {vf:08X} where the library calls {lib.blocks[j]["name"]}'
                    names.setdefault(lib.blocks[j]['name'], set()).add(vf)
                    continue
                best = None
                for s in sym_at[b['file']]:
                    if 0 <= vr - s['addr'] < 0x100 and (best is None or s['addr'] > best['addr']): best = s
                if best is None:
                    probs.append(f'{b["name"]} at {a:08X}: literal {vr:08X} in {b["file"]} has no LIB or LIBSYM'); continue
                at_here = vf - (vr - best['addr'])
                names.setdefault(best['name'], set()).add(at_here)
                j = lib_name.get(best['name'])
                if j is not None and vr == best['addr']:          # a library FUNCTION named through a LIBSYM (13 Nov
                    if j not in copies:                           # 2026, fa2eb89): the pool word here must be this
                        why = why or f'WRONG BIND: names {best["name"]}, which the block has no copy of ({at_here:08X} is another function)'
                    elif at_here not in copies[j]:                # block's own copy of that function, not whatever
                        why = why or (f'WRONG BIND: binds {best["name"]} to {at_here:08X} where the copy here is at '
                                      + ' '.join(f'{x:08X}' for x in sorted(copies[j])))
            for k, vs in names.items():
                if len(vs) > 1: why = why or f'{k} would be {" and ".join(f"{v:08X}" for v in sorted(vs))}'
            cand[(i, a)] = ({k: min(vs) for k, vs in names.items()}, why)
    # twins (12 Nov 2026: the four 3-word copies, ef_centre_save/load, ef_mid_save/load, one signature): every LIB
    # block of the signature has all of them as candidates. Each name's address is the one most candidates agree on
    # (a candidate at the address the block's library layout puts the LIB function, the model's plus the block's
    # usual shift, breaks a tie); candidates that disagree are dropped, again until none does
    shifts = collections.Counter(next(iter(v)) - lib.blocks[i]['addr'] for i, v in present.items() if len(v) == 1)
    shift = shifts.most_common(1)[0][0] if shifts else 0
    kept = []
    live = {k: v for k, v in cand.items() if not v[1]}
    for (i, a), (names, why) in cand.items():
        if why: kept.append(f'{lib.blocks[i]["name"]} at {a:08X} left original: {why}')
    while True:
        votes = collections.defaultdict(collections.Counter)
        for (i, a), (names, _) in live.items():
            w = 1 + (0.5 if a == lib.blocks[i]['addr'] + shift else 0) + (1 if len(present[i]) == 1 else 0)
            for k, v in names.items(): votes[k][v] += w
        win = {k: c.most_common(1)[0][0] for k, c in votes.items()}
        bad = {(i, a) for (i, a), (names, _) in live.items() if any(win[k] != v for k, v in names.items())}
        if not bad: break
        for i, a in bad:
            names = live.pop((i, a))[0]
            other = next(k for k, v in names.items() if win[k] != v)
            if not any(x == i for x, _ in live):           # the only copy: a real disagreement
                kept.append(f'{lib.blocks[i]["name"]} at {a:08X} left original: {other} would be {names[other]:08X}, '
                            f'not {win[other]:08X}')
    present = collections.defaultdict(set)
    for i, a in live: present[i].add(a)
    claimed = collections.defaultdict(list)                 # a copy two LIB blocks could take (the same code and
    for i in sorted(present):                               # names): the first takes it
        for a in sorted(present[i]): claimed[a].append(i)
    for a, bs in claimed.items():
        for i in bs[1:]: present[i].discard(a)
    present = {i: v for i, v in present.items() if v}
    syms = {}
    for (i, a), (names, _) in live.items():
        if i in present and a in present[i]: syms.update(names)
    for i in copies:                                # a copy left original: calls by name go to it
        if i not in present: syms.setdefault(lib.blocks[i]['name'], min(copies[i]))
    for i, v in present.items():                    # the library's own functions by name: the (first) copy here
        syms.pop(lib.blocks[i]['name'], None)
    return {i: sorted(v) for i, v in present.items()}, syms, problems + sorted(set(probs)), kept


def source(bl, lib, block, present):
    """the generated C of one block: the library prelude and present blocks (LIB -> ORIG), the block's own C, ENTRY()
    for its other function starts, MIDDLE() for the hybrid finder's false starts inside functions"""
    out = [f'/* {block}: generated by tools/decomp/effects.py from decomp/s3/effect; do not edit */',
           f'#define EFFECT_BLOCK {int(block[1:])}']
    for p in lib.parts:
        if p[0] == 'text':
            _, path, line, text = p
            out.append(f'#line {line} "{path}"'.replace('\\', '/')); out += text
        elif p[1] not in present:
            b = lib.blocks[p[1]]
            proto = ' '.join(b['body']).split('{')[0].strip()
            out.append(f'#line {b["line"]} "{b["path"]}"'.replace('\\', '/'))
            out.append(f'extern {proto};')
        else:
            b = lib.blocks[p[1]]
            for k, a in enumerate(sorted(present[p[1]])):
                body = list(b['body'])
                if k: body[0] = re.sub(r'\b%s\s*\(' % re.escape(b['name']), f'{b["name"]}__{a:08X}(', body[0], count=1)
                out.append(f'#line {b["line"]} "{b["path"]}"'.replace('\\', '/'))
                out.append(f'ORIG(0x{a:08X}) ' + body[0]); out += body[1:]
    own = own_source(block)
    if own:
        out.append(f'#line 1 "{own}"'.replace('\\', '/'))
        out += open(own, encoding='utf-8').read().split('\n')
    text = '\n'.join(out)
    orig = {int(x, 16) for x in re.findall(r'ORIG\((0x[0-9A-Fa-f]+)\)', group_text(text, block))}
    mine = bl.funcs[block]
    out.append('/* the block\'s other functions, so that slots end where they start */')
    out += [f'ENTRY(0x{e:08X})' for e in sorted(mine) if e not in orig and e - 2 not in orig]   # (e - 2: a start with a push word before the finder's, E13's main task)
    d = bl.data[block]
    m = disasm.Module(d[:used(d)], BASE); found = m.find_functions()
    inside = {}
    for e, f in mine.items():
        for pc in f['code']:
            if pc != e: inside[pc] = e
    out += [f'MIDDLE(0x{a:08X})' for a in sorted(found) if a not in mine and a in inside]
    return '\n'.join(out) + '\n'


def build(blocks, report=True):
    import hybrid
    bl, lib = Blocks(), Library()
    os.makedirs(os.path.join(OUT, 'src'), exist_ok=True)
    bad = n = done = moved = 0
    held = []
    for block in blocks or sorted(bl.data):
        present, syms, problems, kept = resolve(bl, lib, block)
        for k in kept: print(f'{block}: {k}')
        own = own_source(block)
        if problems:
            bad += 1
            print(f'{block}: not built:\n  ' + '\n  '.join(problems)); continue
        if not present and not own:
            continue
        c = os.path.join(OUT, 'src', block + '.c')
        open(c, 'w', encoding='utf-8', newline='\n').write(_sc.aligned_syms(source(bl, lib, block, present), syms))
        log = io.StringIO()
        with contextlib.redirect_stdout(log):
            hybrid.build(os.path.join(ORIGINALS, block + '.BIN'), BASE, c, os.path.join(OUT, block + '.BIN'),
                         os.path.join(OUT, block + '.txt') if report else None, None, includes=[SRC],
                         syms={'_' + k: v for k, v in syms.items()}, pack=True, pack_keep=True)
        rep = log.getvalue().splitlines()
        n += 1; done += sum('-> kept original' not in r for r in rep[1:] if re.match(r'[0-9A-F]{8}\s+slot', r))
        held += [f'{block} {r.split()[0]} C {r.split()[4]} slot {r.split()[2]}' for r in rep[1:] if '-> kept original' in r]
        moved += sum('-> moved' in r for r in rep[1:])
        print(rep[0])
        if block in DEAD:                                          # the dead range zeroed (DEAD above)
            lo, hi = DEAD[block]
            pth = os.path.join(OUT, block + '.BIN')
            data = bytearray(open(pth, 'rb').read())
            keep = [(at, at + len(c)) for c, at in built_copies(block).values() if lo <= at < hi]   # (6 Dec 2026) but C the
            for x in range(lo, hi):                                # build placed there (a switch's new code: spell looks)
                if not any(a <= x < b for a, b in keep): data[x - BASE] = 0
            open(pth, 'wb').write(data)
    print(f'{n} blocks built, {done} functions in C, {moved} moved within their block, {len(held)} kept original'
          + (':' if held else ''))
    for o in held[:40]: print('  ' + o)
    if bad: sys.exit(f'{bad} blocks not built')


def built_copies(block):
    """{address: (C bytes, where they are)} of a built block's replaced functions, from its report"""
    hyb = open(os.path.join(OUT, block + '.BIN'), 'rb').read()
    res = {}
    for ln in open(os.path.join(OUT, block + '.txt'), encoding='utf-8').read().splitlines()[1:]:
        m = re.match(r'([0-9A-F]{8})\s+slot\s+(\d+)\s+C\s+(\d+)\s+\S+(?:\s+-> moved ([0-9A-F]{8}))?', ln)
        if not m: continue
        a, k = int(m.group(1), 16), int(m.group(3))
        at = int(m.group(4), 16) if m.group(4) else a
        res[a] = (hyb[at - BASE:at - BASE + k], at)
    return res


def links(blocks):
    """every library copy's C against the copy it was written from, word by word (scenes.py links' rule): each 32-bit
    word inside the block area must be the same object in both blocks, as the originals' literals line up, or a
    library copy's own address; a copy GCC compiled to another size is listed and left to the tests"""
    bl, lib = Blocks(), Library()
    spans = collections.defaultdict(list)
    copies = collections.defaultdict(list)
    for block in blocks or sorted(bl.data):
        if not os.path.exists(os.path.join(OUT, block + '.txt')): continue
        present = resolve(bl, lib, block)[0]
        built = built_copies(block)
        for i, addrs in present.items():
            for a in addrs:
                if a not in built: continue
                c, at = built[a]
                copies[i].append((block, a, c, at))
                spans[block].append((a, bl.funcs[block][a]['end'], i))
                if at != a: spans[block].append((at, at + len(c), i))
    obj = lambda f, v: next(((i, v - s) for s, e, i in spans[f] if s <= v < e), None)
    word = lambda c, o: struct.unpack_from('>I', c, o)[0] if o + 4 <= len(c) else None
    bad, other, n = [], [], 0
    for i, cs in sorted(copies.items()):
        b = lib.blocks[i]
        ref = next((c for c in cs if c[:2] == (b['file'], b['addr'])), cs[0])
        rf, ra, rc, rat = ref
        rsel = bl.funcs[rf][ra]['selfs']
        for f, a, c, at in cs:
            if (f, a) == (rf, ra): continue
            n += 1
            if len(c) != len(rc) or (at - rat) % 4:
                other.append(f'{b["name"]}: {f}:{a:08X} C is {len(c)} bytes at {at:08X}, {rf}:{ra:08X} {len(rc)} at {rat:08X}')
                continue
            pairs = list(zip((v for _, v in rsel), (v for _, v in bl.funcs[f][a]['selfs'])))
            inarea = lambda v: BASE <= v < AREA_END
            odd = next((o for o in range((-rat) % 4, len(rc) - 3, 4) if word(rc, o) != word(c, o)
                        and not inarea(word(rc, o)) and not inarea(word(c, o))), None)
            if odd is not None:
                other.append(f'{b["name"]}: {f}:{a:08X} C has other instructions than {rf}:{ra:08X} (+{odd:X})')
                continue
            for o in range((-rat) % 4, len(rc) - 3, 4):
                x, y = word(rc, o), word(c, o)
                if x == y and not inarea(x): continue
                if inarea(x) and obj(rf, x) is not None and obj(rf, x) == obj(f, y): continue
                below = [(vr, vf) for vr, vf in pairs if vr <= x]
                top = max((vr for vr, _ in below), default=None)
                above = [(vr, vf) for vr, vf in pairs if x < vr < x + 0x100]
                low = min((vr for vr, _ in above), default=None)
                if inarea(x) and any(L and all(x - vr == y - vf for vr, vf in L if vr == k)
                                     for L, k in ((below, top), (above, low))): continue
                bad.append(f'{b["name"]}: {f}:{a:08X} +{o:X}: {y:08X} where {rf}:{ra:08X} has {x:08X}')
    for x in bad + other: print(x)
    print(f'{n} library copies checked against the copy they were written from ({len(copies)} functions), '
          f'{len(bad)} problems, {len(other)} compiled otherwise (left to the tests)')
    return bad


def lit_words(m, code):
    """every 32-bit literal (pool word) the instructions load: [(instruction pc, value)]"""
    out = []
    for pc in sorted(code):
        ins = disasm.decode(m.w(pc), pc)
        if ins.lit is not None and ins.litsize == 4 and m.inside(ins.lit) and ins.lit + 4 <= m.end:
            out.append((pc, m.l(ins.lit)))
    return out


def span_words(m, lo, hi):
    """the aligned 32-bit words of lo..hi (a function's code and pool: the pool words are the ones of interest; a
    word of two instructions that looks like an address of the block is not met in practice)"""
    return [m.l(x) for x in range((lo + 3) & ~3, hi - 3, 4) if m.inside(x) and x + 4 <= m.end]


def audit(blocks, data=False):
    """the static bind audit (13 Nov 2026, after fa2eb89: a library copy's call bound by NAME to a function that is
    another address in that block, ef_end_fade2 for the original's ef_end_fade): every function the build replaced
    with C (a library copy, or the block's own), compared with the block's ORIGINAL copy at the same address.
    A block's own functions and variables sit at the same addresses in the hybrid as in the original (the build
    moves only code, and a moved function is reached by its old address), so a correct bind gives the SAME address.
    FUNCTIONS (strict, every function): the set of the block's own function starts its pool words name (the words the instructions load and the aligned words of its extent: either finder alone misses a pool after the function's end or a case behind a jump table) (calls, tasks and callbacks handed on). GCC loads a pointer
    fewer times and in another order than the original's compiler, so sets, not sequences. DATA (data=True; library
    copies only, informational): the set of in-area literal words that are not call targets; the C may reach a
    variable as base + field where the original loads each, so a word counts as matched when the other side has one
    within 0x400 of it. A swap of two variables inside one function is left to the tests.
    -> the list of problems (empty: the binds agree)"""
    bl, lib = Blocks(), Library()
    bad, dat, miss = [], [], []
    nb = nc = nown = ncall = ndata = 0
    for block in blocks or sorted(bl.data):
        if not os.path.exists(os.path.join(OUT, block + '.txt')): continue
        present = resolve(bl, lib, block)[0]
        linked = {a: lib.blocks[i]['name'] for i, v in present.items() for a in v}
        built = built_copies(block)
        hyb = open(os.path.join(OUT, block + '.BIN'), 'rb').read()
        mh = disasm.Module(hyb[:used(hyb)], BASE)
        mo = disasm.Module(bl.data[block][:used(bl.data[block])], BASE)
        nb += 1
        entries = set(bl.funcs[block]) | {BASE, BASE + 12, BASE + 24}
        new = switch_new(block)                     # (6 Dec 2026) a switch's new functions: not compared, nor named by others
        for a, (c, at) in sorted(built.items()):
            if a in new: continue
            kind = linked.get(a)
            if a not in bl.funcs[block] and a + 2 in bl.funcs[block]: continue          # (ORIG two bytes before the finder start, a push word: E13 main task; not compared)
            if a not in bl.funcs[block]: miss.append(f'{block}:{a:08X}: not a function of the original'); continue
            nc, nown = nc + bool(kind), nown + (not kind)
            wo = span_words(mo, a, min(min((x for x in bl.funcs[block] if x > a), default=AREA_END), bl.funcs[block][a]['end'] + 0x40)) + [v for _, v in lit_words(mo, set(bl.funcs[block][a]['code']) | mo.walk(a)[0])]
            wh = span_words(mh, at, at + len(c)) + [v for _, v in lit_words(mh, mh.walk(at)[0])]
            so, sh = {v for v in wo if v in entries}, {v for v in wh if v in entries} - new
            ncall += len(so)
            who = f'{block}:{a:08X} {kind or "own"}'
            if so != sh:
                bad.append(f'{who}: names {" ".join(f"{v:08X}" for v in sorted(so - sh)) or "-"} in the original, '
                           f'{" ".join(f"{v:08X}" for v in sorted(sh - so)) or "-"} in the C instead')
            if data and kind:
                do = {v for v in wo if BASE <= v < AREA_END and v not in entries}
                dh = {v for v in wh if BASE <= v < AREA_END and v not in entries}
                ndata += len(do)
                lo = sorted(v for v in do if not any(abs(v - w) < 0x400 for w in dh))
                lh = sorted(v for v in dh if not any(abs(v - w) < 0x400 for w in do))
                if lo or lh:
                    dat.append(f'{who}: data {" ".join(f"{v:08X}" for v in lo) or "-"} in the original only, '
                               f'{" ".join(f"{v:08X}" for v in lh) or "-"} in the C only')
    for x in bad + dat + miss: print(x)
    print(f'audit: {nb} blocks, {nc} library copies and {nown} own functions checked, {ncall} function words'
          + (f', {ndata} data words (library copies)' if data else '') + f', {len(bad)} function mismatches'
          + (f', {len(dat)} data mismatches' if data else '') + f', {len(miss)} not found')
    return bad + dat + miss


# the compiler's runtime linked into every block, left as it is (as 1ST's helpers are): SHC's logical shift right
# (r4 >> r5, a computed jump into a chain of shifts), lib_effect.c's ef_lshr. cover counts its copies apart ('rt')
RUNTIME = []                        # (22 Nov 2026: ef_lshr is C now, lib_effect.c)
# Sega's library code left binary the same way (no Sega library code in C): block 2's SGL Gouraud extension
# (hand-written SH-2 with its data inside the code, 0x06048D68-0x06049033; e02.c calls 0x06048E28 by address)
RUNTIME += []
# Block 27's software floating point (GCC's fp-bit and dp-bit with the 64-bit and multiply helpers: pack_d, unpack_d,
# _fpadd_parts, __adddf3, __muldf3, __floatsidf, __fixdfsi, ..., 47 functions, 0x0604C6B8-0x0604E37E) is DEAD in the C build:
# the Geyser's throw (0x0604BB80, in C) was the only caller, with constants whose result the C writes as one number
# (e27.c E27_FLY_V); no other word of the block points into the range (22 Nov 2026: every 4-aligned word of the used area
# searched). The toolchain's libgcc is not a drop-in (emu/softfloat_test.py: other zero signs, NaN bits, denormal rounding,
# infinity to int), so the range is left out of the built block (zeros) instead of being kept as the disc's machine code or
# rewritten for no caller. cover counts it as 'dead'.
DEAD = {'E27': (0x0604C6B8, 0x0604E380)}


def block_sigs(bl, lib):
    return {bl.funcs[b['file']][b['addr']]['sig'] for b in lib.blocks
            if b['file'] in bl.funcs and b['addr'] in bl.funcs[b['file']]}


def cover(blocks):
    """per block and in all: functions and code bytes linked to the library, the block's own C, library copies left
    original, the rest -> OUT/cover.txt"""
    bl, lib = Blocks(), Library()
    kinds = ('lib', 'own', 'rt', 'dead', 'kept', 'none')
    total = {k: [0, 0] for k in kinds}
    rows = []
    sigs = block_sigs(bl, lib)
    rt = {bl.funcs[f][a]['sig'] for f, a in RUNTIME}
    for block in blocks or sorted(bl.data):
        present, _, problems, _ = resolve(bl, lib, block)
        linked = {a for v in present.values() for a in v}
        own = own_addresses(block)
        per = {k: [0, 0] for k in kinds}
        for a, f in bl.funcs[block].items():
            dead = DEAD.get(block)
            k = ('lib' if a in linked else 'own' if a in own or a - 2 in own else 'dead' if dead and dead[0] <= a < dead[1]
                 else 'rt' if f['sig'] in rt else 'kept' if f['sig'] in sigs else 'none')
            per[k][0] += 1; per[k][1] += f['size']
        for k in kinds:
            total[k][0] += per[k][0]; total[k][1] += per[k][1]
        rows.append((block, per, len(problems)))
    fmt = lambda per: '  '.join(f'{k} {per[k][0]:4d} {per[k][1]:6d}' for k in kinds)
    nf, nb = sum(v[0] for v in total.values()), sum(v[1] for v in total.values())
    inc = total['lib'][1] + total['own'][1]
    done = [b for b, per, p in rows if not per['kept'][0] and not per['none'][0]]
    summary = (f'EFFECT.BIN: {len(rows)} blocks, {nf} functions ({nb} code bytes); in C {total["lib"][0] + total["own"][0]} '
               f'({inc} bytes, {100 * inc / max(nb, 1):.1f}%): library {total["lib"][0]}, own {total["own"][0]}; the '
               f'compiler runtime (the shift helper) {total["rt"][0]} ({total["rt"][1]} bytes); dead code left out (block '
               f'27\'s soft float) {total["dead"][0]} ({total["dead"][1]} bytes); left original: '
               f'library copies {total["kept"][0]}, the rest {total["none"][0]} ({total["none"][1]} bytes); '
               f'blocks wholly in C (but those): {len(done)} ({" ".join(done)})')
    out = [summary, ''] + [f'{b}  {fmt(per)}' + (f'  ({p} problems)' if p else '') for b, per, p in rows]
    os.makedirs(OUT, exist_ok=True)
    open(os.path.join(OUT, 'cover.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
    print(summary, f'\n-> {os.path.join(OUT, "cover.txt")}')


def image(out=None, only=None):
    """EFFECT.BIN with every built block (OUT/E<nn>.BIN) at its slot and the original's bytes elsewhere; the blocks
    not built must come out byte-identical (checked). only: the blocks to take (default every one built)"""
    data = original_bytes()
    res = bytearray(data)
    took = []
    for s in range(len(data) // SLOT):
        n = 'E%02d' % s
        p = os.path.join(OUT, n + '.BIN')
        if (only is None or n in only) and os.path.exists(p):
            b = open(p, 'rb').read()
            if len(b) != SLOT: sys.exit(f'{p}: {len(b)} bytes, not {SLOT}')
            res[s * SLOT:(s + 1) * SLOT] = b
            took.append(n)
    out = out or os.path.join(OUT, 'EFFECT.BIN')
    for s in range(len(data) // SLOT):
        if 'E%02d' % s not in took and res[s * SLOT:(s + 1) * SLOT] != data[s * SLOT:(s + 1) * SLOT]:
            sys.exit(f'E{s:02d}: not built, yet not the original')
    open(out, 'wb').write(res)
    diff = sum(1 for i in range(len(data)) if res[i] != data[i])
    print(f'{out}: {len(res)} bytes, {len(took)} built blocks ({" ".join(took) or "none"}), {diff} bytes differ from the '
          f'original' + ('' if took else ' (byte-identical)' if not diff else ''))
    return out


def where(arg):
    bl, lib = Blocks(), Library()
    if ':' in arg:
        f, a = arg.split(':'); f, a = bname(f), int(a, 16)
        L = bl.copies(f, a)
    else:
        b = next((b for b in lib.blocks if b['name'] == arg), None)
        if not b: sys.exit(f'no LIB function {arg}')
        f, a = b['file'], b['addr']
        L = bl.copies(f, a)
    print(f'{f}:{a:08X}: {len(L)} copies in {len({n for n, _ in L})} blocks')
    for n, e in L: print(f'  {n} {e:08X}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=['scan', 'dis', 'where', 'build', 'links', 'audit', 'cover', 'image'])
    ap.add_argument('args', nargs='*')
    ap.add_argument('--data', action='store_true', help='audit: also the library copies data words (informational)')
    ap.add_argument('--out', help='image: the file to write (default OUT/EFFECT.BIN)')
    a = ap.parse_args()
    if a.cmd == 'scan': scan()
    elif a.cmd == 'dis': dis(a.args[0], a.args[1] if len(a.args) > 1 else None)
    elif a.cmd == 'where': where(a.args[0])
    elif a.cmd == 'build': build([bname(x) for x in a.args])
    elif a.cmd == 'links': sys.exit(1 if links([bname(x) for x in a.args]) else 0)
    elif a.cmd == 'audit': sys.exit(1 if audit([bname(x) for x in a.args], a.data) else 0)
    elif a.cmd == 'cover': cover([bname(x) for x in a.args])
    else: image(a.out, [bname(x) for x in a.args] or None)


if __name__ == '__main__':
    main()
