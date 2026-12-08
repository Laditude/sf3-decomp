"""F2b pilot (9 Nov 2026): a fully-C scene file linked normally - no ORIG slots, no original code bytes. Its
functions are laid out one after another from the start of the file's code region; the header (0x0605E000 up to
the first function), the data after the code, and the data islands between functions (strings and small tables the
C names through symbols at fixed addresses) keep the original's bytes at their addresses, so nothing that refers to
them changes. The header's code entries (jump trampolines: mov.l @(4,pc),r0; jmp @r0; nop; nop; .long ADDR) and
any other word outside the code that names a function's start get the function's new address. Work/runs/
f2b_pilot_plan.md has the plan; the file's C must name nothing inside the file by number (only through symbols).
Original code that no longer runs is dropped (9 Nov 2026): a TAIL() function (sf3.h; SHC's block move's 16-word
copy, entered only from sc_movmem and sc_movmem_tail, which are C) and a C function's instructions outside its slot;
nothing may name them (the C, a variable, a word outside the code).
The functions go in the original's order; where that doesn't fit the region, largest first into the lowest gap between
the islands each fits (first_fit(), 11 Nov 2026; the map's first line says "first-fit").

    python -I tools/decomp/relink.py FILE [--disc D] [--out PATH]

Reads the packed build's generated source and report (<build>/src/<FILE>.c, <build>/<FILE>.txt: the function list
and slots) and the original; writes PATH (default <build>/relink/<FILE>) and a map PATH.map (old -> new address).
"""
import os, re, sys, struct, argparse, tempfile, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'emu'))
import hybrid, scenes
BASE = 0x0605E000
TRAMPOLINE = bytes.fromhex('d001402b00090009')       # mov.l @(4,pc),r0; jmp @r0; nop; nop


def raw_refs(text, end):
    """the addresses inside the file [BASE, end) the C names as numbers (comments, #line and the ORIG/LIB/LIBSYM/ENTRY
    markers left out): each would stay where it was while the code moves"""
    body = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    body = re.sub(r'//[^\n]*', '', body)
    body = re.sub(r'^#line.*$', '', body, flags=re.M)
    body = re.sub(r'\b(ORIG|LIB|LIBSYM|LIBTAIL|ENTRY|TAIL|MIDDLE|KEEP|KEEPR0|ORIG_KEPT|FN|HELPER|NOT_CODE)\s*\([^)]*\)', '', body)
    return [int(x, 16) for x in re.findall(r'\b0x0*(6[0-9a-fA-F]{6})\b', body) if BASE <= int(x, 16) < end]


# GROW (relink(), 24 Nov 2026): a file whose C is larger than its whole region goes on after its end and its variables
# move up by VAR_ALIGN steps. They and anything the file names from its end up to VAR_LIMIT (X011's and X021's base, the
# battle modules after the scene area: the largest scene file, X1BTL328, ends at 0x06067894) count as its own; the last
# one named must stay VAR_MARGIN below the limit once moved
VAR_LIMIT, VAR_ALIGN, VAR_MARGIN = 0x06068000, 0x100, 0x400
NUM_TOKEN_RE = re.compile(r'(?<![\w.])0[xX]([0-9A-Fa-f]+)([uUlL]*)(?![\w.])')


def shift_numbers(text, lo, hi, d):
    """(the text with every number in [lo, hi) outside comments and the markers written d higher, [the old values]):
    the C's own numbers for the file's variables when GROW moves them"""
    blank = re.sub(r'/\*.*?\*/|//[^\n]*', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)
    blank = re.sub(r'^#line.*$', lambda m: ' ' * len(m.group(0)), blank, flags=re.M)
    blank = re.sub(r'\b(ORIG|LIB|LIBSYM|LIBTAIL|ENTRY|TAIL|MIDDLE|KEEP|KEEPR0|ORIG_KEPT|FN|HELPER|NOT_CODE)\s*\([^)]*\)',
                   lambda m: ' ' * len(m.group(0)), blank)
    out, last, old = [], 0, []
    for m in NUM_TOKEN_RE.finditer(blank):
        v = int(m.group(1), 16)
        if not lo <= v < hi: continue
        out.append(text[last:m.start()] + f'0x{v + d:08X}' + m.group(2))
        last = m.end()
        old.append(v)
    out.append(text[last:])
    return ''.join(out), old


def hidden_code(orig, slot_lines, text, named=()):
    """original code the scene scan doesn't count as a function, which a relink would leave where it is while the C
    it branches into moves (10 Nov 2026: S2 X1S_DECK's SHC block move 0x06062064, called through a register and
    without a prologue, ends with bf 0x06062004 into sc_movmem_tail, which is C there; relinked, that bf landed in
    other code and the scene fell behind from its start). Register call targets (jsr @rN with rN loaded from the
    literal pool a few instructions before) that are no C function's start and that the C still calls, by number or
    by a name the build gives that address (NAMED: 11 Nov 2026, the C calls sc_movmem by name, and where the file has
    no linked copy of it the name is the original's routine: S3 X1BUBBLE's debug camera, relinked and passed since
    its test never ran it; the number was matched only by chance, inside another file's LIBSYM name in X1ASBRK3), are
    walked; ['TARGET -> C START'] for each branch of theirs to a C function's start"""
    import disasm
    m = disasm.Module(bytes(orig), BASE)
    starts = {int(x.group(1), 16) for x in slot_lines}
    out = []
    targets = set()
    for pc in range(BASE, BASE + len(orig) - 1, 2):
        ins = disasm.decode(m.w(pc), pc)
        if ins.mn != 'jsr': continue
        reg = ins.ops.strip('@')
        for back in range(pc - 2, max(BASE, pc - 14) - 1, -2):
            j = disasm.decode(m.w(back), back)
            if j.lit is not None and j.litsize == 4 and j.ops.endswith(',' + reg):
                if m.inside(j.lit): targets.add(m.l(j.lit))
                break
            if j.ops.endswith(',' + reg): break           # rN set otherwise
    for t in sorted(targets):
        if t in starts or not m.inside(t) or t % 2: continue
        if t not in named and not re.search(r'\b0x0*%X\b' % t, text, re.I): continue
        code = m.walk(t)[0]
        for pc in sorted(code):
            ins = disasm.decode(m.w(pc), pc)
            if ins.target is not None and ins.target in starts and not ins.target == t:
                out.append(f'{t:08X} -> {ins.target:08X}')
    return out


def first_fit(funcs, lo, hi, islands):
    """funcs [(section, size)] placed largest first, each 4-aligned into the lowest gap of [lo, hi) between the
    islands it fits ({section: address}, the end of the highest byte used), or None; equal sizes by address"""
    gaps, cur = [], lo
    for s, e in sorted(islands):
        if s > cur: gaps.append([cur, s])
        cur = max(cur, e)
    if hi > cur: gaps.append([cur, hi])
    place, end = {}, lo
    for n, sz in sorted(funcs, key=lambda x: (-x[1], int(x[0].split('.')[2], 16))):
        for g in gaps:
            at = (g[0] + 3) & ~3
            if at + sz <= g[1]:
                place[n] = at; g[0] = at + sz; end = max(end, g[0]); break
        else:
            return None
    return place, end


_AN = {}


def analysis(disc):
    """the disc's Scenes and Library, loaded once per process (--all relinks every file: 24 Nov 2026, read-only after the load)"""
    if disc not in _AN or _AN[disc][2] is not scenes.OUT: _AN[disc] = (scenes.Scenes(), scenes.Library(), scenes.OUT)
    return _AN[disc][:2]


def _cache_key(bc, file, disc):
    """the key of relink()'s result (tools/decomp/buildcache.py): the packed build's source and report, the original, the
    symbols and function map of the analysis the link reads, what the compiler sees of the source, the tools; None when
    the file can't be relinked (relink() then says why)"""
    build = scenes.OUT
    src = os.path.join(build, 'src', file[:-4] + '.c')
    text = open(src, encoding='utf-8').read()
    rep = open(os.path.join(build, file + '.txt'), encoding='utf-8').read()
    orig = open(os.path.join(scenes.ORIGINALS, file), 'rb').read()
    sc, lib = analysis(disc)
    present, syms, problems, kept = scenes.resolve(sc, lib, file)
    if problems: return None
    funcs = [(a, f['end'], sorted(f['code'])) for a, f in sorted(sc.funcs[file].items())]
    with tempfile.TemporaryDirectory(prefix='relinkkey_') as d:
        fn_h = os.path.join(d, 'fn.h')
        open(fn_h, 'w').write(''.join(f'extern char _fn_0x{t}[];' + chr(10) for t in hybrid.fn_refs(text)))
        pre = bc.preprocess([*hybrid.CFLAGS, '-DFN_LINKED', '-include', fn_h, '-I', os.path.join(ROOT, 'decomp', 'include'),
                             '-I', os.path.dirname(src), '-I', scenes.SRC, src])
    if pre is None: return None
    return bc.digest('relink', bc.tools_sha('relink.py'), file, disc, bc.norm_text(text),
                     bc.norm_text(rep, os.path.join(build, file)), bc.digest(orig), sorted(syms.items()),
                     funcs, pre, hybrid.CFLAGS)


def relink(file, disc='S3', out=None):
    """the file relinked (_relink); the result is kept by what it is made from (tools/decomp/buildcache.py), so the same
    source, report, original and analysis write the same file without compiling"""
    if disc != 'S3': scenes.set_disc(disc)
    bc = hybrid._bc()
    key = None
    if bc:
        try: key = _cache_key(bc, file, disc)
        except (OSError, KeyError, SystemExit): key = None
    if not key: return _relink(file, disc, out)
    out = out or os.path.join(scenes.OUT, 'relink', file)
    hit = bc.get('relink', key)
    if hit:
        ent = hit[0]
        os.makedirs(os.path.dirname(out), exist_ok=True)
        if not (os.path.exists(out) and open(out, 'rb').read() == ent['out']):     # (written only when it changes, as below)
            open(out, 'wb').write(ent['out'])
        open(out + '.map', 'w', encoding='utf-8', newline=chr(10)).write(ent['map'].decode('utf-8'))
        sys.stdout.write(bc.unmark_out(ent['stdout'].decode('utf-8'), out))
        return out
    import io, time, contextlib
    t, buf = time.time(), io.StringIO()
    try:
        with contextlib.redirect_stdout(buf): _relink(file, disc, out)
    finally:
        sys.stdout.write(buf.getvalue())
    bc.put('relink', key, {'out': open(out, 'rb').read(), 'map': open(out + '.map', encoding='utf-8').read(),
                           'stdout': bc.mark_out(buf.getvalue(), out)}, time.time() - t)
    return out


def _relink(file, disc='S3', out=None):
    if disc != 'S3': scenes.set_disc(disc)
    build = scenes.OUT
    src = os.path.join(build, 'src', file[:-4] + '.c')
    rep = open(os.path.join(build, file + '.txt'), encoding='utf-8').read()
    # a function the packed build keeps original (its C found no place among the slots) is linked as C here: the
    # functions follow one another, so only the code region's total counts (9 Nov 2026)
    text = open(src, encoding='utf-8').read()
    entries = {int(x, 16) for x in re.findall(r'^\s*ENTRY\((0x[0-9A-Fa-f]+)\)', text, re.M)}
    dropped = {int(x, 16) for x in re.findall(r'^\s*TAIL\((0x[0-9A-Fa-f]+)\)', text, re.M)}   # sf3.h TAIL
    # NOT_CODE (sf3.h): the finder took data for a function start (ENTRY); the bytes stay as the file's data
    not_code = {int(x, 16) for x in re.findall(r'^\s*NOT_CODE\((0x[0-9A-Fa-f]+)\)', text, re.M)}
    if entries - dropped - not_code: sys.exit(f'{file}: functions not in C (ENTRY)')
    orig = bytearray(open(os.path.join(scenes.ORIGINALS, file), 'rb').read())
    slots = sorted((int(m.group(1), 16), int(m.group(2))) for m in re.finditer(r'^([0-9A-F]{8})\s+slot\s+(\d+)', rep, re.M))
    inslot = lambda x: any(a <= x < a + n for a, n in slots)
    # the symbols the C needs (the file's variables at their addresses), as scenes.build gives hybrid.py
    sc, lib = analysis(disc)
    present, syms, problems, kept = scenes.resolve(sc, lib, file)
    if problems: sys.exit(f'{file}: {problems}')
    hidden = hidden_code(orig, re.finditer(r'^([0-9A-F]{8})\s+slot', rep, re.M), text, set(syms.values()))
    if hidden: sys.exit(f'{file}: original code the scan missed branches into C that would move: {hidden[0]}')
    # original code no longer run: a TAIL function (entered only from inside its owners, which are C) and a C
    # function's instructions outside its slot (SHC put sc_movmem's computed jump before its start): freed
    funcs = sc.funcs[file]
    free = set()
    for t in dropped: free |= set(range(t, funcs[t]['end'], 2))
    for a, n in slots:
        free |= {pc for pc in funcs.get(a, {}).get('code', ()) if not a <= pc < a + n}
    free = {x for x in free if not inslot(x)}
    # a number naming a place in the code would point at the old layout; the header, the data and the islands stay
    # where they are, so numbers naming them still hold
    raw = [r for r in raw_refs(text, BASE + len(orig)) if inslot(r) or r & ~1 in free]
    if raw: sys.exit(f'{file}: the C names {len(raw)} places in the code by number ({raw[0]:08X} ...): symbols first')
    if any(v & ~1 in free for v in syms.values()): sys.exit(f'{file}: a variable inside code that is dropped')
    # a place in the code named as a variable plus an offset (&name + 0x70: the converter's way with an address
    # near a LIBSYM): the name moves with its own function, if any, not with the one at the offset (9 Nov 2026:
    # S1 X1INKA00's task sc_lists_frame was added 4 bytes in, and the scene stopped at once)
    for m in re.finditer(r'&\s*(\w+)\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\s*\)', text):
        t = syms.get(m.group(1), -1) + int(m.group(2), 0)
        if m.group(1) in syms and int(m.group(2), 0) and (inslot(t) or t in free):
            sys.exit(f'{file}: the C names code as {m.group(1)} + {m.group(2)} ({t:08X}): a LIBSYM at the function first')
    lo = min([a for a, n in slots] + list(dropped))
    hi = max([a + n for a, n in slots] + [funcs[t]['end'] for t in dropped])
    islands, cur = [], None                             # data between the functions: stays where it is
    for x in range(lo, hi, 2):
        if inslot(x) or x in free:
            if cur is not None: islands.append((cur, x)); cur = None
        elif cur is None: cur = x
    if cur is not None: islands.append((cur, hi))
    work = tempfile.mkdtemp(prefix='relink_')
    try:
        obj = os.path.join(work, 'c.o')
        # FN(0x...) (sf3.h) as symbols, each declared ahead of the C (file-scope tables can name them too)
        fn_h = os.path.join(work, 'fn.h')
        open(fn_h, 'w').write(''.join(f'extern char _fn_0x{t}[];\n' for t in hybrid.fn_refs(text)))
        hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-DFN_LINKED', '-include', fn_h,
                    '-I', os.path.join(ROOT, 'decomp', 'include'), '-I', os.path.dirname(src), '-I', scenes.SRC,
                    '-c', src, '-o', obj])
        secs = re.findall(r'^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s', hybrid.run([hybrid.tool('objdump'), '-h', obj]), re.M)
        funcs = [(n, int(sz, 16)) for n, sz in secs if n.startswith('.orig.')]
        # placement: in the original's order, each 4-aligned, around the islands
        place, at = {}, lo
        for n, sz in sorted(funcs, key=lambda x: int(x[0].split('.')[2], 16)):
            at = (at + 3) & ~3
            for s, e in islands:
                if at < e and s < at + sz: at = (e + 3) & ~3
            place[n] = at
            at += sz
        how, grow = '', None
        if at > hi:
            # the original's order leaves the gap before each island empty that the next function doesn't fit (11
            # Nov 2026: S1 X1BTL104 needs 8,612 bytes so, 7,592 placed largest first): only where that order fails,
            # so every file it fits keeps its layout
            fit = first_fit(funcs, lo, hi, islands)
            if fit is None:
                # GROW (24 Nov 2026, OPEN_ISSUES O17): the C is larger than the whole region (7 battle files, each with
                # one script function 25-45% bigger than the original's). What doesn't fit goes after the file's end;
                # the file's own variables, which start right there, move up by as much (VAR_SHIFT): their symbols,
                # the numbers the C names them by and the words of the file naming them. The data stays put
                E = BASE + len(orig)
                E_al = (E + 15) & ~15
                fit = first_fit(funcs, lo, E_al + 0x4000, islands + [(hi, E_al)])
                if fit is None: sys.exit(f'{file}: the code needs {at - lo} bytes, the region has {hi - lo} (nor first-fit)')
                ext = max([E_al] + [a + sz for n, sz in funcs for a in [fit[0][n]] if a >= E_al]) - E_al
                D = (E_al - E + ext + VAR_ALIGN - 1) // VAR_ALIGN * VAR_ALIGN
                vmax = max([v for v in syms.values() if E <= v < VAR_LIMIT], default=E)
                if vmax + D > VAR_LIMIT - VAR_MARGIN:
                    sys.exit(f'{file}: growing by {D} bytes would move its variables (the last at {vmax:08X}) past '
                             f'{VAR_LIMIT - VAR_MARGIN:08X}')
                text2, nums = shift_numbers(text, E, VAR_LIMIT, D)
                if nums:                               # the C's own numbers for its variables, moved: compiled again
                    src2 = os.path.join(work, os.path.basename(src))
                    open(src2, 'w', encoding='utf-8', newline='\n').write(text2)
                    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-DFN_LINKED', '-include', fn_h,
                                '-I', os.path.join(ROOT, 'decomp', 'include'), '-I', os.path.dirname(src), '-I', scenes.SRC,
                                '-c', src2, '-o', obj])
                    secs2 = re.findall(r'^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s', hybrid.run([hybrid.tool('objdump'), '-h', obj]), re.M)
                    if sorted((n, int(sz, 16)) for n, sz in secs2 if n.startswith('.orig.')) != sorted(funcs):
                        sys.exit(f'{file}: the sections\' sizes changed with the variables\' numbers moved')
                place, at = fit
                grow = dict(E=E, E_al=E_al, ext=ext, D=D, nums=nums, vmax=vmax)
                how = f' (first-fit, {ext} bytes after the file\'s end, its variables {D} bytes up)'
            else:
                place, at = fit
                how = ' (first-fit)'
        moved0 = {int(n.split('.')[2], 16): a for n, a in place.items()}
        # FN(0x...) (sf3.h): the function the original has at that address, where it now is (another file's or the
        # engine's: where it was)
        fns = {f'__fn_0x{t}': moved0.get(a, a) for t, a in hybrid.fn_refs(text).items()}
        if any(a in free for a in hybrid.fn_refs(text).values()): sys.exit(f'{file}: FN() names code that is dropped')
        # a variable at its address; a name for one of the file's functions (a LIBSYM the library calls, which the
        # file's C may define under another name) where that function now is
        shift = ((lambda v: v + grow['D'] if grow['E'] <= v < VAR_LIMIT else v) if grow else (lambda v: v))
        lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in {**hybrid.LIBGCC, **{'_' + k: moved0.get(v, shift(v)) for k, v in syms.items()},
                                                          **fns}.items()]
        lds += ['SECTIONS {'] + [f'  {n} 0x{a:08X} : {{ *({n}) }}' for n, a in sorted(place.items(), key=lambda x: x[1])]
        lds += ['  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
        ld = os.path.join(work, 'c.ld'); open(ld, 'w').write('\n'.join(lds) + '\n')
        elf = os.path.join(work, 'c.elf')
        hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, obj])
        data = bytearray(orig)
        if grow:                                        # the file goes on after its end: padding, then the code there
            data += bytes(grow['E_al'] - grow['E']) + b'\x00\x09' * (grow['ext'] // 2) + bytes(grow['ext'] % 2)
        for a in range(lo, hi, 2):                      # the code region: nop, but the islands keep their bytes
            if not any(s <= a < e for s, e in islands): data[a - BASE:a - BASE + 2] = b'\x00\x09'
        for n, a in place.items():
            b = os.path.join(work, n.strip('.') + '.bin')
            hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', n, elf, b])
            code = open(b, 'rb').read()
            data[a - BASE:a - BASE + len(code)] = code
        moved = {int(n.split('.')[2], 16): a for n, a in place.items()}
        # words outside the code that name a function's start: the header's trampolines and any pointer in data
        fixed = []
        outside = [(BASE, lo)] + islands + [(hi, BASE + len(orig))]
        for s, e in outside:
            for a in range((s + 3) & ~3, e - 3, 4):
                v = struct.unpack_from('>I', orig, a - BASE)[0]
                if v in free: sys.exit(f'{file}: the word at {a:08X} names {v:08X}, code that is dropped')
                if v in moved and moved[v] != v:
                    struct.pack_into('>I', data, a - BASE, moved[v]); fixed.append((a, v, moved[v]))
                elif grow and shift(v) != v:            # (GROW) a word naming one of the file's variables
                    struct.pack_into('>I', data, a - BASE, shift(v)); fixed.append((a, v, shift(v)))
        out = out or os.path.join(build, 'relink', file)
        os.makedirs(os.path.dirname(out), exist_ok=True)
        # written only when it changes: a lockstep log newer than the file is then a result for these bytes
        # (tools/decomp/decomp_image.py takes a relinked file only so)
        if not (os.path.exists(out) and open(out, 'rb').read() == bytes(data)):
            open(out, 'wb').write(data)
        with open(out + '.map', 'w', encoding='utf-8', newline='\n') as m:
            m.write(f'{file}: {len(place)} functions linked{how} from {lo:08X}, {at - lo} of {hi - lo} bytes; islands '
                    + ', '.join(f'{s:08X}-{e:08X}' for s, e in islands)
                    + (f'; dropped {2 * len(free)} bytes of original code (TAIL ' + ' '.join(f'{t:08X}' for t in sorted(dropped))
                       + ')' if free else '') + '\n')
            if grow: m.write(f'grown: {grow["ext"]} bytes of code at {grow["E_al"]:08X} after the end {grow["E"]:08X}; the '
                             f'variables {grow["E"]:08X}-{VAR_LIMIT:08X} {grow["D"]} bytes up (the last named at '
                             f'{grow["vmax"]:08X}); {len(grow["nums"])} numbers in the C moved: '
                             + ' '.join(f'{v:08X}' for v in sorted(set(grow['nums']))) + '\n')
            for o, a in sorted(moved.items()): m.write(f'{o:08X} -> {a:08X}\n')
            for a, v, w in fixed: m.write(f'pointer at {a:08X}: {v:08X} -> {w:08X}\n')
        print(f'{file}: {len(place)} functions linked{how} in {at - lo} of {hi - lo} bytes from {lo:08X} '
              f'({len(islands)} data islands kept); {len(fixed)} pointers outside the code updated -> {out}')
        return out
    finally:
        shutil.rmtree(work, ignore_errors=True)


def fully_c(disc):
    """the disc's scene files whose every function is C (a library block linked there or the file's own C), as
    scenes.py cover counts them"""
    if disc != 'S3': scenes.set_disc(disc)
    sc, lib = scenes.Scenes(), scenes.Library()
    out = []
    for file in sorted(sc.data):
        present, _, problems, _ = scenes.resolve(sc, lib, file)
        if problems or not sc.funcs[file]: continue
        linked = {a for v in present.values() for a in v} | scenes.tails(sc, lib, file, present)
        own = scenes.own_addresses(file, sc.disc)
        if all(a in linked or a in own for a in sc.funcs[file]): out.append(file)
    return out


_RDISC = None


def _worker_init(disc, state):
    """a pool worker (parjobs.py; also run in this process with one worker): the disc and the parent's settings"""
    global _RDISC
    for k, v in state.items(): setattr(scenes, k, v)
    _RDISC = disc


def _worker_relink(f):
    """one file's relink -> (None, or why it was not relinked: relink()'s exit message; the lines it printed)"""
    import io, contextlib
    out = io.StringIO()
    try:
        with contextlib.redirect_stdout(out):
            relink(f, _RDISC)
    except SystemExit as e:
        return str(e), out.getvalue()
    return None, out.getvalue()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('file', nargs='?'); ap.add_argument('--disc', default='S3'); ap.add_argument('--out')
    ap.add_argument('--all', action='store_true', help='every fully-C file of the disc; lists those that can\'t yet')
    a = ap.parse_args()
    disc = a.disc.upper()
    if not a.all:
        f = a.file.upper() if a.file.upper().endswith('.BIN') else a.file.upper() + '.BIN'
        relink(f, disc, a.out); return
    files, done, why = fully_c(disc), [], {}
    import parjobs
    state = {k: getattr(scenes, k) for k in scenes.STATE}
    import importlib
    me = importlib.import_module('relink')               # (run as a script, this file is __main__: the workers import it by name)
    results = parjobs.map_ordered(me._worker_relink, files, me._worker_init, (disc, state), what=f'{disc} relinks')
    for f, (err, text) in zip(files, results):
        print(text, end='', flush=True)
        if err is None: done.append(f); continue
        why[f] = err
        # an earlier relink of it must not stay (decomp_image takes a relinked file whose pre-load log passed:
        # X1SUWAN's and X1SWND's broken ones had, the block move not reached in the test)
        stale = os.path.join(scenes.OUT, 'relink', f)
        for p in (stale, stale + '.map', os.path.join(scenes.OUT, 'relink', 'lockstep_preload', f + '.txt')):
            if os.path.exists(p): os.remove(p)
    print(f'{disc}: {len(files)} fully-C files, {len(done)} relinked: {" ".join(done)}')
    for f, w in why.items(): print(f'  not relinked: {w}')


if __name__ == '__main__':
    main()
