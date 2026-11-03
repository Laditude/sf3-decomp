"""S3's scene files (X1*.BIN, 169 files loaded at 0x0605E000) in C: one library for the code most files share, one C
file for each scene's own code, a hybrid of each file built from them.

    python -I tools/decomp/scenes.py scan                  functions and shared clusters -> OUT/scan.txt
    python -I tools/decomp/scenes.py build [FILE...]        hybrids -> OUT/<FILE> (+ .ovl), OUT/src/<FILE>.c
    python -I tools/decomp/scenes.py where FILE:ADDR|NAME   every copy of one function, with each file's address
    python -I tools/decomp/scenes.py links [FILE...]        every built library copy's addresses against its model's

OUT is Work/decomp_build/S3/scenes; the originals come from the player's S3 disc (copied to Work/S3/scenes).

**The library** (decomp/s3/scenes/lib*.c): Sega linked the same object files (scene objects, the debug screens, the
battle helpers...) into most scenes, each copy at another address. A library function is written once, marked

    LIB(X1AHIRU, 0x0605E3C0) void sc_objs_spawn(...)

with the file and address of the copy it was written from; the block runs to the next line that is "}". The build
finds the function's copies in every file by signature (its instructions, the literals inside the scene area
masked, every other value exact) and links each at its own address (ORIG). Variables and scene functions a library
function uses are declared

    LIBSYM(X1AHIRU, 0x06062260) extern SceneObj *sc_objs;

with their address in that file. Their address in another file comes from lining up the literal pools of the
function's two copies (a literal at a declared address or up to 0x100 above it, a field); every literal inside the
scene area must resolve to a library function or a LIBSYM, so no address of one file is left in another's code.
Everything else in a library file (types, macros, prototypes, comments) goes into every file's source.

**A scene's own code** (decomp/s3/scenes/x1<name>.c): ordinary ORIG(0x...) functions for that file only, compiled
after the library.

The build adds ENTRY() for every function start this tool finds (its finder also scans the gaps between functions:
debug code after strings, functions reached only through tables) and MIDDLE() for false starts inside them, then runs
tools/decomp/hybrid.py with the overflow area OVL (one scene is loaded at a time, so every file uses the same area).
"""
import os, re, io, sys, json, struct, hashlib, argparse, contextlib, collections
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
sys.path.insert(0, HERE)
import disasm

BASE, AREA_END = 0x0605E000, 0x06068000        # scene files load at BASE; X011/X021 start at 0x06068000
OVL = 0x025C0000                               # cart RAM free in SF3X's map (ENGINE_NOTES, cartridge map)
WORK = os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))
ORIGINALS = os.path.join(WORK, 'S3', 'scenes')
OUT = os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', 'S3', 'scenes')
CACHE = os.path.join(WORK, 'decomp_build', 'S3', 'scenes', 'cache')
SRC = os.path.join(ROOT, 'decomp', 's3', 'scenes')
PROLOGUES = {0x2F86, 0x2F96, 0x2FA6, 0x2FB6, 0x2FC6, 0x2FD6, 0x2FE6, 0x4F22}
VERSION = 3                                    # of the analysis below (the cache is redone when it changes)


def originals():
    """{name: bytes} of every X1*.BIN, copied from the player's disc to Work/S3/scenes the first time"""
    if not os.path.isdir(ORIGINALS) or not any(f.startswith('X1') for f in os.listdir(ORIGINALS)):
        import x5lib
        from iso import Iso
        os.makedirs(ORIGINALS, exist_ok=True)
        iso = Iso(x5lib.DISCS['S3'])
        for e in iso.walk():
            n = e['name'].split('/')[-1]
            if n.startswith('X1') and n.endswith('.BIN'):
                open(os.path.join(ORIGINALS, n), 'wb').write(iso.read(e['lba'], e['size']))
    return {n: open(os.path.join(ORIGINALS, n), 'rb').read() for n in sorted(os.listdir(ORIGINALS))
            if n.startswith('X1') and n.endswith('.BIN')}


DELAYED = {'bt/s', 'bf/s', 'bra', 'braf', 'bsr', 'bsrf', 'jmp', 'jsr', 'rts', 'rte'}


def _in_delay_slot(m, a, pools):
    """a is the delay slot of the instruction before it (SHC puts a prologue's `sts.l pr,@-r15` there: X1AHIRU
    0x0605F136 is inside 0x0605F130's function); not when that word belongs to a literal pool (its low half can
    read as a branch: 0x0602A33C, 0x0602A0A8 drop the real start after them; found by the library batches)"""
    return a - 2 not in pools and m.inside(a - 2) and disasm.decode(m.w(a - 2), a - 2).mn in DELAYED


def _pools(m, d):
    """every word a PC-relative load in the file refers to (a linear sweep: functions not found yet count too)"""
    out = set()
    for pc in range(BASE, BASE + len(d) - 1, 2):
        ins = disasm.decode(m.w(pc), pc)
        if ins.lit is not None and m.inside(ins.lit): out.update(range(ins.lit, ins.lit + ins.litsize, 2))
    return out


def _clean(m, code, lits):
    for pc in code:
        if disasm.decode(m.w(pc), pc).kind == 'bad': return False
    if any(not m.inside(a) or a + sz > m.end for a, sz in lits.items()): return False
    return any(disasm.decode(m.w(pc), pc).mn in ('rts', 'jmp', 'rte', 'bra') for pc in code)


def find_functions(d):
    """{start: (code pcs, {literal address: size})}: disasm.Module's functions (header stubs, calls, pointers to
    prologues), then, until nothing new turns up, candidates in the gaps no code or pool covers (a prologue word, an
    address some word in the file points at, the first word after an rts/bra, its delay slot and padding) whose walk
    is clean (no bad opcode, an rts/jmp/bra, literals inside the file) and touches no known code"""
    m = disasm.Module(d, BASE)
    m.find_functions()
    k, stubs = 0, set()
    while 12 * k + 12 <= len(d):
        w = struct.unpack_from('>III', d, 12 * k)
        if w[0] == 0xD001402B:
            stubs.add(w[2])
            if m.inside(w[2]) and w[2] not in m.funcs:
                c, l, ca = m.walk(w[2]); m.funcs[w[2]] = dict(code=c, lits=l, calls=ca)
        elif not BASE <= w[0] < BASE + len(d): break
        k += 1
    pools = _pools(m, d)
    for e in [e for e in m.funcs if _in_delay_slot(m, e, pools) and e not in stubs]:
        del m.funcs[e]
    for _ in range(8):
        cov = set()
        for f in m.funcs.values():
            cov |= f['code']
            for a, sz in f['lits'].items(): cov.update(range(a, a + sz, 2))
        cands = {a for a in range(BASE + 0x6C, m.end - 1, 2) if a not in cov and m.w(a) in PROLOGUES}
        for f in list(m.funcs.values()):
            for pc in f['code']:
                if disasm.decode(m.w(pc), pc).mn in ('rts', 'bra', 'jmp', 'rte'):
                    b = pc + 4
                    while m.inside(b) and b not in f['code'] and (b in cov or m.w(b) in (0, 9)) and b not in m.funcs:
                        b += 2
                    if m.inside(b) and b not in cov: cands.add(b)
        for off in range(0, len(d) - 3, 2):
            v = struct.unpack_from('>I', d, off)[0]
            if m.inside(v) and v % 2 == 0 and v not in cov and v >= BASE + 0x6C: cands.add(v)
        added = 0
        for a in sorted(cands):
            if a in m.funcs or a in cov or _in_delay_slot(m, a, pools): continue
            c, l, ca = m.walk(a)
            if not _clean(m, c, l) or c & cov: continue
            m.funcs[a] = dict(code=c, lits=l, calls=ca); added += 1
            cov |= c
            for x, sz in l.items(): cov.update(range(x, x + sz, 2))
        if not added: break
    return m


def signature(m, code):
    """a function's instructions, literals inside the scene area masked (=SELF), other values and branch distances
    exact: equal signatures = the same code, apart from the addresses of the file's own functions and variables"""
    toks = []
    for pc in sorted(code):
        ins = disasm.decode(m.w(pc), pc)
        if ins.lit is not None and m.inside(ins.lit):
            v = m.l(ins.lit) if ins.litsize == 4 else m.w(ins.lit)
            reg = ins.ops.rsplit(',', 1)[1]
            toks.append(f'{ins.mn} =SELF,{reg}' if ins.litsize == 4 and BASE <= v < AREA_END else f'{ins.mn} ={v:#x},{reg}')
        elif ins.target is not None: toks.append(f'{ins.mn} {ins.target - pc:+d}')
        else: toks.append(str(ins))
    return hashlib.md5(' '.join(toks).encode()).hexdigest()[:12]


def self_literals(m, code):
    """[(instruction pc, value)] of the 32-bit literals inside the scene area, in instruction order (the order lines
    two copies of one function up)"""
    out = []
    for pc in sorted(code):
        ins = disasm.decode(m.w(pc), pc)
        if ins.lit is not None and ins.litsize == 4 and m.inside(ins.lit):
            v = m.l(ins.lit)
            if BASE <= v < AREA_END: out.append((pc, v))
    return out


class Scenes:
    """every scene file's functions ({start: dict(end, sig, code, selfs)}), cached in OUT/cache"""

    def __init__(self):
        self.data = originals()
        self.funcs, self.mods = {}, {}
        cache = CACHE; os.makedirs(cache, exist_ok=True)
        for n, d in self.data.items():
            h = hashlib.md5(d).hexdigest()[:16]
            p = os.path.join(cache, f'{n}.json')
            js = json.load(open(p)) if os.path.exists(p) else None
            if not js or js.get('hash') != h or js.get('version') != VERSION:
                m = find_functions(d)
                fs = {}
                for e, f in m.funcs.items():
                    end = max([pc + 2 for pc in f['code']] + [a + s for a, s in f['lits'].items()])
                    fs[e] = dict(end=end, sig=signature(m, f['code']), size=2 * len(f['code']),
                                 code=sorted(f['code']), selfs=self_literals(m, f['code']))
                js = dict(hash=h, version=VERSION, funcs={f'{e:08X}': v for e, v in fs.items()})
                json.dump(js, open(p, 'w'))
            self.funcs[n] = {int(e, 16): v for e, v in js['funcs'].items()}
        self.by_sig = collections.defaultdict(list)          # sig -> [(file, start)]
        for n, fs in self.funcs.items():
            for e, f in sorted(fs.items()): self.by_sig[f['sig']].append((n, e))

    def copies(self, file, addr):
        f = self.funcs[file].get(addr)
        if not f: sys.exit(f'{file}: no function found at {addr:08X}')
        return self.by_sig[f['sig']]


# ---- the C sources ----------------------------------------------------------------------------------------------
LIB_RE = re.compile(r'^LIB\(\s*(X1\w+)\s*,\s*(0x[0-9A-Fa-f]+)\s*\)\s?(.*)$')
SYM_RE = re.compile(r'^LIBSYM\(\s*(X1\w+)\s*,\s*(0x[0-9A-Fa-f]+)\s*\)\s?(.*)$')


def _decl_name(text):
    """the declared name in `extern T *name;`, `extern T name[N];`, `extern void name(void);`"""
    t = re.sub(r'/\*.*?\*/|//.*', '', text).split('=')[0]
    t = re.split(r'[(\[;]', t.replace('(*', ' '))[0] if '(*' not in t else t.split('(*')[1].split(')')[0]
    ids = re.findall(r'[A-Za-z_]\w*', t)
    return ids[-1] if ids else None


def strip_attributes(text):
    """text without its __attribute__((...)) groups (a LIB line may carry one before the function's name)"""
    while '__attribute__' in text:
        k = text.index('__attribute__'); j = text.find('(', k)
        if j < 0: break
        depth, e = 0, j
        while e < len(text):
            depth += (text[e] == '(') - (text[e] == ')'); e += 1
            if not depth: break
        text = text[:k] + text[e:]
    return text


class Library:
    """lib*.c: prelude lines, LIB blocks and LIBSYM declarations"""

    def __init__(self):
        self.parts, self.blocks, self.syms = [], [], []      # parts: ('text', file, line no, lines) / ('block', i)
        only = [x.strip() for x in os.environ.get('SCENES_LIBS', '').split(',') if x.strip()]
        for fn in sorted(f for f in os.listdir(SRC) if f.startswith('lib') and f.endswith('.c')
                         and (not only or f in only)) if os.path.isdir(SRC) else []:
            path = os.path.join(SRC, fn)
            lines = open(path, encoding='utf-8').read().split('\n')
            i, text, start = 0, [], 1
            while i < len(lines):
                ln = lines[i]
                m = LIB_RE.match(ln)
                s = SYM_RE.match(ln)
                if m:
                    if text: self.parts.append(('text', path, start, text)); text = []
                    j = i
                    while j < len(lines) and lines[j].rstrip() != '}': j += 1
                    if j == len(lines): sys.exit(f'{path}:{i + 1}: LIB block without a closing "}}" line')
                    body = [m.group(3)] + lines[i + 1:j + 1]
                    name = re.search(r'(\w+)\s*\(', strip_attributes(m.group(3) or lines[i + 1]))
                    self.blocks.append(dict(file=m.group(1) + '.BIN', addr=int(m.group(2), 16), path=path, line=i + 1,
                                            body=body, name=name.group(1) if name else None))
                    self.parts.append(('block', len(self.blocks) - 1))
                    i = j + 1; start = i + 1
                    continue
                if s:
                    name = _decl_name(s.group(3))
                    if not name: sys.exit(f'{path}:{i + 1}: LIBSYM without a declared name')
                    self.syms.append(dict(file=s.group(1) + '.BIN', addr=int(s.group(2), 16), name=name, path=path, line=i + 1))
                    ln = s.group(3)
                text.append(ln); i += 1
            if text: self.parts.append(('text', path, start, text))


def resolve(sc, lib, file):
    """for one scene file: {block index: [addresses of the copies compiled]}, {symbol: address}, [problems], [copies
    left original]. A copy that calls a function of another signature where the library calls one of its own (the
    file's variant of a shared caller) stays original: the C would call the wrong function there."""
    lib_at = {(b['file'], b['addr']): i for i, b in enumerate(lib.blocks)}
    lib_name = {b['name']: i for i, b in enumerate(lib.blocks)}
    sym_at = collections.defaultdict(list)
    for s in lib.syms: sym_at[s['file']].append(s)
    copies, problems = {}, []                                   # block -> every copy in this file
    for i, b in enumerate(lib.blocks):
        if b['file'] not in sc.funcs: problems.append(f'LIB {b["name"]}: no file {b["file"]}'); continue
        rf = sc.funcs[b['file']].get(b['addr'])
        if not rf: problems.append(f'LIB {b["name"]}: no function at {b["file"]}:{b["addr"]:08X}'); continue
        mine = [e for n, e in sc.by_sig[rf['sig']] if n == file]
        if mine: copies[i] = set(mine)
    present = {i: set(v) for i, v in copies.items()}
    kept = []
    while True:
        syms, probs, drop = {}, [], set()
        for i in sorted(present):
            b = lib.blocks[i]
            rsel = sc.funcs[b['file']][b['addr']]['selfs']
            for a in sorted(present[i]):
                local, calls, why = {}, {}, None
                for (_, vr), (_, vf) in zip(rsel, sc.funcs[file][a]['selfs']):
                    j = lib_at.get((b['file'], vr))
                    if j is not None:                           # a library function: one of its copies, or the
                        if j in copies:                         # file's own variant (no copy here) at that address
                            if vf not in copies[j]:
                                why = f'it calls {vf:08X} where {lib.blocks[j]["name"]} would be'; break
                        else:
                            calls.setdefault(lib.blocks[j]['name'], set()).add(vf)
                        continue
                    best = None
                    for s in sym_at[b['file']]:
                        if 0 <= vr - s['addr'] < 0x100 and (best is None or s['addr'] > best['addr']): best = s
                    if best is None:
                        probs.append(f'{b["name"]} at {a:08X}: literal {vr:08X} in {b["file"]} has no LIB or LIBSYM'); continue
                    v = vf - (vr - best['addr'])
                    j = lib_name.get(best['name'])
                    if j is not None and vr == best['addr']:    # a LIBSYM naming a library function (written from
                        if j in copies:                         # another file): as a call to it above
                            if v not in copies[j]:
                                why = f'it calls {v:08X} where {best["name"]} would be'; break
                        else:
                            calls.setdefault(best['name'], set()).add(v)
                        continue
                    local.setdefault(best['name'], set()).add(v)
                for k, vs in calls.items():                     # the file's own variant of a library function:
                    for v in vs:                                # two copies calling two (twins) can't both use its
                        if k in syms and syms[k] != v or len(vs) > 1:    # name: this one stays original
                            why = why or f'it calls its own {k} at {v:08X}, another copy calls another'
                if why:
                    drop.add((i, a, why)); continue
                for k, vs in calls.items():
                    syms.setdefault(k, min(vs))
                for k, vs in local.items():
                    for v in vs:
                        if syms.setdefault(k, v) != v:
                            probs.append(f'{k}: {syms[k]:08X} and {v:08X} ({b["name"]} at {a:08X})')
        if not drop: break
        for i, a, why in drop:
            present[i].discard(a)
            kept.append(f'{lib.blocks[i]["name"]} at {a:08X} left original: {why}')
            if not present[i]: del present[i]
    # two blocks of one signature, told apart only by an address they use (sc_unit_figure_add and _remove, which call
    # two scene functions): where the loop above couldn't tell them apart (a file with one copy, X1KANSHO), the copy
    # is linked once, as the first block; the other's name goes to the same address below (there both line up to the
    # same literals, so they do the same)
    claimed = {}
    for i in sorted(present):
        for a in sorted(present[i]):
            if claimed.setdefault(a, i) != i: present[i].discard(a)
    present = {i: v for i, v in present.items() if v}
    for i in copies:                                            # every copy left original: calls by name go to one
        if i not in present: syms.setdefault(lib.blocks[i]['name'], min(copies[i]))
    linked = {a for v in present.values() for a in v}           # twins: another block links the copy after all
    kept = [k for k in kept if int(k.split(' at ')[1][:8], 16) not in linked]
    return {i: sorted(v) for i, v in present.items()}, syms, problems + sorted(set(probs)), kept


def own_source(file):
    """decomp/s3/scenes/x1<name>.c, unless SCENES_OWN names the files to take (comma-separated, or none)"""
    p = os.path.join(SRC, file[:-4].lower() + '.c')
    only = os.environ.get('SCENES_OWN')
    if only is not None and os.path.basename(p) not in [x.strip() for x in only.split(',')]: return None
    return p if os.path.exists(p) else None


def source(sc, lib, file, present):
    """the generated C of one file: the library prelude and present blocks (LIB -> ORIG), the scene's own C, ENTRY()
    for the other function starts, MIDDLE() for the hybrid finder's false starts inside functions"""
    out = [f'/* {file}: generated by tools/decomp/scenes.py from decomp/s3/scenes; do not edit */']
    for p in lib.parts:
        if p[0] == 'text':
            _, path, line, text = p
            out.append(f'#line {line} "{path}"'.replace('\\', '/')); out += text
        elif p[1] not in present:                          # its prototype: a present block may call it (the
            b = lib.blocks[p[1]]                            # file's own variant then, at the address resolve() gave)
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
    own = own_source(file)
    if own:
        out.append(f'#line 1 "{own}"'.replace('\\', '/'))
        out += open(own, encoding='utf-8').read().split('\n')
    text = '\n'.join(out)
    orig = {int(x, 16) for x in re.findall(r'ORIG\((0x[0-9A-Fa-f]+)\)', text)}
    mine = sc.funcs[file]
    out.append('/* the file\'s other functions, so that slots end where they start */')
    out += [f'ENTRY(0x{e:08X})' for e in sorted(mine) if e not in orig]
    m = disasm.Module(sc.data[file], BASE); found = m.find_functions()
    inside = {}
    for e, f in mine.items():
        for pc in f['code']:
            if pc != e: inside[pc] = e
    false = sorted(a for a in found if a not in mine and a in inside)
    if false: out += [f'MIDDLE(0x{a:08X})' for a in false]
    return '\n'.join(out) + '\n'


def build(files, report=True):
    import hybrid
    sc, lib = Scenes(), Library()
    os.makedirs(os.path.join(OUT, 'src'), exist_ok=True)
    bad = n = done = 0
    over = []
    for file in files or sorted(sc.data):
        present, syms, problems, kept = resolve(sc, lib, file)
        for k in kept: print(f'{file}: {k}')
        own = own_source(file)
        if problems:
            bad += 1
            print(f'{file}: not built:\n  ' + '\n  '.join(problems)); continue
        if not present and not own:
            continue
        c = os.path.join(OUT, 'src', file[:-4] + '.c')
        open(c, 'w', encoding='utf-8', newline='\n').write(source(sc, lib, file, present))
        log = io.StringIO()
        with contextlib.redirect_stdout(log):
            hybrid.build(os.path.join(ORIGINALS, file), BASE, c, os.path.join(OUT, file),
                         os.path.join(OUT, file + '.txt') if report else None, OVL, includes=[SRC],
                         syms={'_' + k: v for k, v in syms.items()})      # sh-elf C names carry a leading _
        rep = log.getvalue().splitlines()
        n += 1; done += len(rep) - 1
        over += [f'{file} {r.split()[0]} {r.split()[-3]}' for r in rep[1:] if 'overflow' in r]
    print(f'{n} files built, {done} functions in C, {len(over)} in the overflow area' + (':' if over else ''))
    for o in over[:40]: print('  ' + o)
    if bad: sys.exit(f'{bad} files not built')


def scan():
    sc = Scenes()
    lib = Library()
    covered = {sc.funcs[b['file']][b['addr']]['sig'] for b in lib.blocks
               if b['file'] in sc.funcs and b['addr'] in sc.funcs[b['file']]}
    nfiles = {s: len({n for n, _ in L}) for s, L in sc.by_sig.items()}
    rows = sorted(((nfiles[s], s, L) for s, L in sc.by_sig.items() if nfiles[s] > 1), key=lambda r: (-r[0], r[2][0]))
    out = [f'{len(sc.data)} files, {sum(len(f) for f in sc.funcs.values())} functions, {len(sc.by_sig)} signatures; '
           f'{sum(1 for s in sc.by_sig if nfiles[s] > 1)} shared by 2+ files', '',
           'files  size  copies  in C  signature     first copy']
    for n, s, L in rows:
        f, e = L[0]
        out.append(f'{n:5d} {sc.funcs[f][e]["size"]:5d} {len(L):7d}  {"yes" if s in covered else "   "}  {s}  {f}:{e:08X}')
    os.makedirs(OUT, exist_ok=True)
    open(os.path.join(OUT, 'scan.txt'), 'w', newline='\n').write('\n'.join(out) + '\n')
    print('\n'.join(out[:3]), f'\n-> {os.path.join(OUT, "scan.txt")}')


def built_copies(file):
    """{address: (C bytes, where they are)} of a built hybrid's replaced functions, from its report (OUT/<FILE>.txt):
    in the slot, or in the overflow area"""
    hyb = open(os.path.join(OUT, file), 'rb').read()
    p = os.path.join(OUT, file + '.ovl')
    ovl = open(p, 'rb').read()[8:] if os.path.exists(p) else b''            # 'OVL1', its address (OVL), the code
    out = {}
    for ln in open(os.path.join(OUT, file + '.txt'), encoding='utf-8').read().splitlines()[1:]:
        m = re.match(r'([0-9A-F]{8})\s+slot\s+(\d+)\s+C\s+(\d+)\s+\S+(?:\s+-> overflow ([0-9A-F]{8}))?', ln)
        if not m: continue
        a, n = int(m.group(1), 16), int(m.group(3))
        at = int(m.group(4), 16) if m.group(4) else a
        out[a] = (ovl[at - OVL:at - OVL + n] if m.group(4) else hyb[a - BASE:a - BASE + n], at)
    return out


def links(files):
    """every library copy's C against the copy it was written from, word by word: each 32-bit word inside the scene
    area must be the same object in both files, as the two originals' literals line up (that symbol's address in
    each file, plus the same offset), or the copy's own address. Catches what the tests can miss: a LIBSYM resolved
    to the wrong variable in one file, or an address of one file written into the C as a number."""
    sc, lib = Scenes(), Library()
    copies = collections.defaultdict(list)                   # block -> [(file, addr, C bytes, at)]
    for file in files or sorted(sc.data):
        if not os.path.exists(os.path.join(OUT, file + '.txt')): continue
        present = resolve(sc, lib, file)[0]
        built = built_copies(file)
        for i, addrs in present.items():
            for a in addrs:
                if a in built: copies[i].append((file, a) + built[a])
    spans = collections.defaultdict(list)                    # file -> [(start, end, block)]: slots and overflow code
    for i, cs in copies.items():
        for f, a, c, at in cs:
            spans[f].append((a, sc.funcs[f][a]['end'], i))
            if at != a: spans[f].append((at, at + len(c), i))
    def obj(f, v):                                           # (block, offset) of an address inside a library copy
        return next(((i, v - s) for s, e, i in spans[f] if s <= v < e), None)
    word = lambda c, o: struct.unpack_from('>I', c, o)[0] if o + 4 <= len(c) else None
    bad, other, n = [], [], 0
    for i, cs in sorted(copies.items()):
        b = lib.blocks[i]
        ref = next((c for c in cs if c[:2] == (b['file'], b['addr'])), cs[0])
        rf, ra, rc, rat = ref
        rsel = sc.funcs[rf][ra]['selfs']
        for f, a, c, at in cs:
            if (f, a) == (rf, ra): continue
            n += 1
            if len(c) != len(rc) or (at - rat) % 4:              # compiled otherwise (a callee inlined in one file):
                other.append(f'{b["name"]}: {f}:{a:08X} C is {len(c)} bytes at {at:08X}, '   # left to the tests
                             f'{rf}:{ra:08X} {len(rc)} at {rat:08X}')
                continue
            pairs = list(zip((v for _, v in rsel), (v for _, v in sc.funcs[f][a]['selfs'])))
            for o in range((-rat) % 4, len(rc) - 3, 4):
                x, y = word(rc, o), word(c, o)
                inside = BASE <= x < AREA_END or x != y and OVL <= x < OVL + 0x100000   # (code can look like one)
                if x == y and not inside: continue
                # a library function, in its slot or overflow code (itself; another; one of twins called by name)
                if inside and obj(rf, x) is not None and obj(rf, x) == obj(f, y): continue
                # a variable: where the originals' closest literal below it lines up, at the same offset (an array's
                # end, a field), or one just above (the C loads an array, the original its element: sc_prop_ang + 2)
                below = [(vr, vf) for vr, vf in pairs if vr <= x]
                top = max((vr for vr, _ in below), default=None)
                above = [(vr, vf) for vr, vf in pairs if x < vr < x + 0x10]
                low = min((vr for vr, _ in above), default=None)
                if BASE <= x < AREA_END and any(L and all(x - vr == y - vf for vr, vf in L if vr == k)
                                                for L, k in ((below, top), (above, low))): continue
                near = [(vr, vf) for vr, vf in below if x - vr < 0x100]
                bad.append(f'{b["name"]}: {f}:{a:08X} +{o:X}: {y:08X} where {rf}:{ra:08X} has {x:08X}'
                           + (f' (originals: {", ".join(f"{vr:08X}->{vf:08X}" for vr, vf in near)})' if near else ''))
    for x in bad: print(x)
    for x in other: print(x)
    print(f'{n} library copies checked against the copy they were written from ({len(copies)} functions), '
          f'{len(bad)} problems, {len(other)} compiled to another size (left to the tests)')
    return bad


def where(arg):
    sc, lib = Scenes(), Library()
    if ':' in arg:
        f, a = arg.split(':'); f = f if f.endswith('.BIN') else f + '.BIN'; a = int(a, 16)
    else:
        b = next((b for b in lib.blocks if b['name'] == arg), None)
        if not b: sys.exit(f'no LIB function {arg}')
        f, a = b['file'], b['addr']
    L = sc.copies(f, a)
    print(f'{f}:{a:08X}: {len(L)} copies in {len({n for n, _ in L})} files')
    for n, e in L: print(f'  {n:14s} {e:08X}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=['scan', 'build', 'where', 'links'])
    ap.add_argument('args', nargs='*')
    a = ap.parse_args()
    if a.cmd == 'scan': scan()
    elif a.cmd == 'build': build([x if x.endswith('.BIN') else x + '.BIN' for x in a.args])
    elif a.cmd == 'links': sys.exit(1 if links([x if x.endswith('.BIN') else x + '.BIN' for x in a.args]) else 0)
    else: where(a.args[0])


if __name__ == '__main__':
    main()
