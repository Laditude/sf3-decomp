"""The HQ Bestiary's overlay (docs/BESTIARY.md; switch OPT_HQ_BESTIARY): decomp/s3/bestiary.c compiled as the modules are
(hybrid.py's flags) with the switch on, linked at 0x06078000 (the HQ's overlay slot: X025, X026), its entry first, the
data block from tools/data/bestiary.py after the code, its state (.bss) after that, outside the file. The file goes on
the disc in place of X004.BIN (dead: nothing loads file 0x1C7) and so is padded to X004's size; it must fit there,
and the state must end below the buffers bestiary.h places from BST_BUFFERS.

    python -I tools/decomp/bestiary_build.py [--data BLOCK] [--out DIR] [--modules MODS]

BLOCK defaults to Work/decomp_build/S3/bestiary/bestiary_data.bin (tools/data/bestiary.py makes it, --scenario for S2's),
DIR to that folder: X004.BIN, bestiary.map (the symbols), bestiary.elf, bestiary.txt (the sizes). HYBRID_EXTRA_CFLAGS adds
the build's other switches (the builder's choices), as for the modules. The code is the same for every scenario: only
the block differs (Definitive S2's goes on its disc as its own file, which its bank swaps in for file 0x1C7).

MODS: the image's engine module builds, packed (their manifest.json: build_modules.py) or relinked (their <module>.map:
relink_modules.py, the scenario builds), so that the two functions the overlay calls that no export reaches (X003's
glyph maker 0x06038CA8, X017's icon 0x0608A28C, INTERNAL) are called where those builds put them; without it the
original's places (16 Nov 2026: Definitive S2's relinked X003 has the glyph maker at 0x060385E4, and the original's
place there crashed it)."""
import os, re, sys, json, shutil, argparse, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu')]
import hybrid                                              # noqa: E402
from paths import WORK                                     # noqa: E402

BASE = 0x06078000
FILE_BYTES = 12464                                         # X004.BIN on the S3 disc
OUT = os.path.join(WORK, 'decomp_build', 'S3', 'bestiary')
SRC = os.path.join(ROOT, 'decomp', 's3', 'bestiary.c')
INC = os.path.join(ROOT, 'decomp', 'include')


def buffers():
    """BST_BUFFERS from bestiary.h: where the state must end"""
    t = open(os.path.join(INC, 'bestiary.h'), encoding='utf-8').read()
    v = re.search(r'#define\s+BST_BUFFERS\s+(\w+)', t).group(1)
    if not v.startswith('0x'): v = re.search(r'#define\s+' + v + r'\s+(0x[0-9A-Fa-f]+)', t).group(1)
    return int(v, 16)


# the functions the overlay calls that no export reaches: {module: {its define (bestiary.c): the original's address}}
INTERNAL = {'X003': {'BST_X003_GLYPH': 0x06038CA8}, 'X017': {'BST_X017_ICON': 0x0608A28C}}


def internal_addresses(mods):
    """{define: address} of INTERNAL in the module builds in MODS: their manifest.json (a packed set's functions: [the
    original's address, end, its address, size]; a relinked set's map: [the original's address, its address, size]),
    else a relinked set's <module>.BIN.map ("ORIGINAL -> ADDRESS ..." lines); a module MODS doesn't have, or a function
    its build doesn't list (kept original), keeps the original's place"""
    out = {}
    man = os.path.join(mods, 'manifest.json')
    if os.path.isfile(man):
        for m in json.load(open(man, encoding='utf-8')):
            for name, a in INTERNAL.get(m['module'], {}).items():
                for f in m.get('funcs', []):
                    if f[0] == a: out[name] = f[2]
                for f in m.get('map', []):
                    if f[0] == a: out[name] = f[1]
        return out
    for mod, names in INTERNAL.items():
        p = os.path.join(mods, mod + '.BIN.map')
        if not os.path.isfile(p): continue
        t = open(p, encoding='utf-8').read()
        for name, a in names.items():
            m = re.search(r'^%08X -> ([0-9A-F]{8})\b' % a, t, re.M)
            if not m: sys.exit(f'{p}: no place for {a:08X}')
            out[name] = int(m.group(1), 16)
    return out


def record_text(out, name):
    """(data-only) the layout record's text of OUT/NAME (dataonly.py: SF3_LAYOUT; OUT relative to BANKS_DIR)"""
    import json, gzip
    p = os.environ.get('SF3_LAYOUT')
    rel = os.path.relpath(os.path.abspath(out), os.path.abspath(os.environ['BANKS_DIR'])).replace(os.sep, '/') + '/' + name
    with (gzip.open if p.endswith('.gz') else open)(p, 'rt', encoding='utf-8') as f: rec = json.load(f)
    if rel not in rec['files']: sys.exit(f'data-only: the layout record has no {rel}')
    return rec['files'][rel]


def build(block, out, mods=None):
    os.makedirs(out, exist_ok=True)
    places = internal_addresses(mods) if mods else {}
    if os.environ.get('SF3_DATA_ONLY') == '1':             # (dataonly.py) no compile: zeros for the code, the block at the recorded place
        nm = record_text(out, 'bestiary.map')
        syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in nm.splitlines()) if len(p) == 3}
        data = bytearray(syms['_bst_file_end'] - BASE)
        blk = open(block, 'rb').read()
        data[syms['_bst_block'] - BASE:syms['_bst_block'] - BASE + len(blk)] = blk
        open(os.path.join(out, 'bestiary.map'), 'w', encoding='utf-8', newline=chr(10)).write(nm)
        return _finish(out, bytes(data), syms, {}, places)
    tmp = os.path.join(WORK, 'tmp')
    os.makedirs(tmp, exist_ok=True)
    work = tempfile.mkdtemp(prefix='bestiary_', dir=tmp)
    try:
        obj, so, s, ld, elf, binf = (os.path.join(work, n) for n in
                                     ('bestiary.o', 'head.o', 'head.s', 'bestiary.ld', 'bestiary.elf', 'bestiary.bin'))
        flags = list(hybrid.CFLAGS)
        if '-DOPT_HQ_BESTIARY=1' not in flags: flags.append('-DOPT_HQ_BESTIARY=1')
        flags += [f'-D{k}=0x{v:08X}' for k, v in sorted(places.items())]
        hybrid.run([hybrid.tool('gcc'), *flags, '-I', INC, '-c', SRC, '-o', obj])
        blk = os.path.join(work, 'block.bin')
        shutil.copyfile(block, blk)
        open(s, 'w', encoding='utf-8', newline='\n').write('\n'.join([
            '\t.section .head,"ax"', '\t.align 2', '\t.global _bst_entry', '_bst_entry:',
            '\tmov.l\t1f,r0', '\tjmp\t@r0', '\tnop', '\t.align 2', '1:\t.long\t_bst_main',
            '\t.section .block,"a"', '\t.align 2', '\t.global _bst_block', '_bst_block:', '\t.incbin "block.bin"',
            '\t.align 2', '']))
        cwd = os.getcwd()
        os.chdir(work)                                     # .incbin finds block.bin here (the paths have spaces)
        try:
            hybrid.run([hybrid.tool('as'), '-big', '-o', so, s])
        finally:
            os.chdir(cwd)
        lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
        lds += ['SECTIONS {', f'  . = 0x{BASE:08X};', '  .head : { KEEP(*(.head)) }', '  .text : { *(.text*) }',
                '  .rodata : { *(.rodata*) }', '  .data : { *(.data*) }', '  .block : { KEEP(*(.block)) }',
                '  _bst_file_end = .;', '  .bss (NOLOAD) : { _bst_bss = .; *(.bss*) *(COMMON) . = ALIGN(4); _bst_bss_end = .; }',
                '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
        open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(lds) + '\n')
        hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, so, obj])
        nm = hybrid.run([hybrid.tool('nm'), '-n', elf])
        und = re.findall(r'^\s+U\s+(\S+)$', nm, re.M)
        if und: sys.exit(f'the Bestiary names undefined symbols: {und}')
        hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-R', '.bss', elf, binf])
        heads = hybrid.run([hybrid.tool('objdump'), '-h', elf])
        sizes = {n: int(sz, 16) for n, sz in re.findall(r'^\s*\d+\s+(\.\w+)\s+([0-9a-f]+)', heads, re.M)}
        syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in nm.splitlines()) if len(p) == 3}
        open(os.path.join(out, 'bestiary.map'), 'w', encoding='utf-8', newline='\n').write(nm)
        shutil.copyfile(elf, os.path.join(out, 'bestiary.elf'))
        data = open(binf, 'rb').read()
    finally:
        shutil.rmtree(work, ignore_errors=True)
    return _finish(out, data, syms, sizes, places)


def _finish(out, data, syms, sizes, places):
    if syms.get('_bst_entry') != BASE: sys.exit('the entry is not at the overlay\'s start')
    if len(data) != syms['_bst_file_end'] - BASE: sys.exit('the file is not the sections laid out')
    if len(data) > FILE_BYTES:
        sys.exit(f'the Bestiary is {len(data)} bytes: more than X004.BIN\'s {FILE_BYTES} (over by {len(data) - FILE_BYTES})')
    if syms['_bst_bss_end'] > buffers():
        sys.exit(f'the Bestiary\'s state ends at {syms["_bst_bss_end"]:08X}, past its buffers at {buffers():08X}')
    open(os.path.join(out, 'X004.BIN'), 'wb').write(data + bytes(FILE_BYTES - len(data)))
    code = sizes.get('.head', 0) + sizes.get('.text', 0)
    rep = (f'bestiary: {len(data)} of {FILE_BYTES} bytes ({FILE_BYTES - len(data)} free) at {BASE:08X}: code {code}, '
           f'constants {sizes.get(".rodata", 0) + sizes.get(".data", 0)}, data block {sizes.get(".block", 0)}; state '
           f'{sizes.get(".bss", 0)} bytes to {syms["_bst_bss_end"]:08X} (buffers from {buffers():08X})'
           + ''.join(f'; {k} {v:08X}' for k, v in sorted(places.items())))
    open(os.path.join(out, 'bestiary.txt'), 'w', encoding='utf-8', newline='\n').write(rep + '\n')
    # (26 Nov 2026, the build record: SF3PC's request 21) the flags on top of hybrid.py's own, as the scenario layer's
    # stages keep them (banks_build.write_cflags): the build's switches, the overlay's own, the two places
    extra = os.environ.get('HYBRID_EXTRA_CFLAGS', '').split()
    own = ([] if '-DOPT_HQ_BESTIARY=1' in extra else ['-DOPT_HQ_BESTIARY=1']) + [f'-D{k}=0x{v:08X}' for k, v in sorted(places.items())]
    open(os.path.join(out, 'cflags.txt'), 'w', encoding='utf-8', newline='\n').write(' '.join(extra + own) + '\n')
    print(rep)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--data', default=os.path.join(OUT, 'bestiary_data.bin'))
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--modules', help='the image\'s module builds (packed: manifest.json; relinked: <module>.BIN.map)')
    o = ap.parse_args()
    if not os.path.isfile(o.data): sys.exit(f'{o.data}: no data block (python -I tools/data/bestiary.py)')
    build(o.data, o.out, o.modules)


if __name__ == '__main__':
    main()
