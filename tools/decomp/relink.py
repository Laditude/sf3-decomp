"""F2b pilot (9 Nov 2026): a fully-C scene file linked normally - no ORIG slots, no original code bytes. Its
functions are laid out one after another from the start of the file's code region; the header (0x0605E000 up to
the first function), the data after the code, and the data islands between functions (strings and small tables the
C names through symbols at fixed addresses) keep the original's bytes at their addresses, so nothing that refers to
them changes. The header's code entries (jump trampolines: mov.l @(4,pc),r0; jmp @r0; nop; nop; .long ADDR) and
any other word outside the code that names a function's start get the function's new address. Work/runs/
f2b_pilot_plan.md has the plan; the file's C must name nothing inside the file by number (only through symbols).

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
    body = re.sub(r'\b(ORIG|LIB|LIBSYM|ENTRY|MIDDLE|KEEP|KEEPR0|ORIG_KEPT|FN)\s*\([^)]*\)', '', body)
    return [int(x, 16) for x in re.findall(r'\b0x0*(6[0-9a-fA-F]{6})\b', body) if BASE <= int(x, 16) < end]


def relink(file, disc='S3', out=None):
    if disc != 'S3': scenes.set_disc(disc)
    build = scenes.OUT
    src = os.path.join(build, 'src', file[:-4] + '.c')
    rep = open(os.path.join(build, file + '.txt'), encoding='utf-8').read()
    # a function the packed build keeps original (its C found no place among the slots) is linked as C here: the
    # functions follow one another, so only the code region's total counts (9 Nov 2026)
    text = open(src, encoding='utf-8').read()
    if re.search(r'^\s*ENTRY\(', text, re.M): sys.exit(f'{file}: functions not in C (ENTRY)')
    orig = bytearray(open(os.path.join(scenes.ORIGINALS, file), 'rb').read())
    slots = sorted((int(m.group(1), 16), int(m.group(2))) for m in re.finditer(r'^([0-9A-F]{8})\s+slot\s+(\d+)', rep, re.M))
    # a number naming a place in the code would point at the old layout; the header, the data and the islands stay
    # where they are, so numbers naming them still hold
    raw = [r for r in raw_refs(text, BASE + len(orig)) if any(a <= r < a + n for a, n in slots)]
    if raw: sys.exit(f'{file}: the C names {len(raw)} places in the code by number ({raw[0]:08X} ...): symbols first')
    lo, hi = slots[0][0], max(a + n for a, n in slots)
    islands, cur = [], lo                               # data between the functions' slots: stays where it is
    for a, n in slots:
        if a > cur: islands.append((cur, a))
        cur = max(cur, a + n)
    # the symbols the C needs (the file's variables at their addresses), as scenes.build gives hybrid.py
    sc, lib = scenes.Scenes(), scenes.Library()
    present, syms, problems, kept = scenes.resolve(sc, lib, file)
    if problems: sys.exit(f'{file}: {problems}')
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
        if at > hi: sys.exit(f'{file}: the code needs {at - lo} bytes, the region has {hi - lo}')
        moved0 = {int(n.split('.')[2], 16): a for n, a in place.items()}
        # FN(0x...) (sf3.h): the function the original has at that address, where it now is (another file's or the
        # engine's: where it was)
        fns = {f'__fn_0x{t}': moved0.get(a, a) for t, a in hybrid.fn_refs(text).items()}
        lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in {**hybrid.LIBGCC, **{'_' + k: v for k, v in syms.items()}, **fns}.items()]
        lds += ['SECTIONS {'] + [f'  {n} 0x{a:08X} : {{ *({n}) }}' for n, a in place.items()]
        lds += ['  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
        ld = os.path.join(work, 'c.ld'); open(ld, 'w').write('\n'.join(lds) + '\n')
        elf = os.path.join(work, 'c.elf')
        hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, obj])
        data = bytearray(orig)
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
                if v in moved and moved[v] != v:
                    struct.pack_into('>I', data, a - BASE, moved[v]); fixed.append((a, v, moved[v]))
        out = out or os.path.join(build, 'relink', file)
        os.makedirs(os.path.dirname(out), exist_ok=True)
        # written only when it changes: a lockstep log newer than the file is then a result for these bytes
        # (tools/decomp/decomp_image.py takes a relinked file only so)
        if not (os.path.exists(out) and open(out, 'rb').read() == bytes(data)):
            open(out, 'wb').write(data)
        with open(out + '.map', 'w', encoding='utf-8', newline='\n') as m:
            m.write(f'{file}: {len(place)} functions linked from {lo:08X}, {at - lo} of {hi - lo} bytes; islands '
                    + ', '.join(f'{s:08X}-{e:08X}' for s, e in islands) + '\n')
            for o, a in sorted(moved.items()): m.write(f'{o:08X} -> {a:08X}\n')
            for a, v, w in fixed: m.write(f'pointer at {a:08X}: {v:08X} -> {w:08X}\n')
        print(f'{file}: {len(place)} functions linked in {at - lo} of {hi - lo} bytes from {lo:08X} '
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
        linked = {a for v in present.values() for a in v}
        own = scenes.own_addresses(file, sc.disc)
        if all(a in linked or a in own for a in sc.funcs[file]): out.append(file)
    return out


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
    for f in files:
        try:
            relink(f, disc); done.append(f)
        except SystemExit as e:
            why[f] = str(e)
    print(f'{disc}: {len(files)} fully-C files, {len(done)} relinked: {" ".join(done)}')
    for f, w in why.items(): print(f'  not relinked: {w}')


if __name__ == '__main__':
    main()
