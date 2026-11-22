"""The Campaign select's overlay (docs/BUILDER_GUIDE.md "Campaign select"; switch OPT_CAMPAIGN_SELECT; decomp/s3/campsel.c,
decomp/include/campsel.h): campsel.c compiled as the modules are (hybrid.py's flags), linked at 0x06078000 with its entry
first and the data block after the code. The block holds the entries' names and info lines, written here from
tools/builder/text/wording.xlsx (keys game.campaign.<entry>.name / .info / .info_off) and which entries are open on this
disc (`--open`). The file goes on the disc as an added file (decomp_image.py --add _CAMPSEL.BIN=...; the builder takes its
id, as the specials block's, and builds the title scene with -DCAMPSEL_FILE=id).

    python -I tools/decomp/campsel_build.py [--open scenario3,scenario1,...] [--out DIR]

--open names the entries a player can choose on the image being built: scenario1, scenario2, scenario3 (their banks'
new games), later synchronology, gaiden, challenge, options, extras; default scenario3 (the Scenario 3 image: one bank).
DIR defaults to Work/decomp_build/S3/campsel: _CAMPSEL.BIN, campsel.map, campsel.txt."""
import os, re, sys, shutil, struct, argparse, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'builder')]
import hybrid                                              # noqa: E402
from paths import WORK                                     # noqa: E402
import campsel_text                                        # noqa: E402

BASE = 0x06078000
END = 0x06080000                                           # X013's start: the overlay and its block end below it
OUT = os.path.join(WORK, 'decomp_build', 'S3', 'campsel')
SRC = os.path.join(ROOT, 'decomp', 's3', 'campsel.c')
INC = os.path.join(ROOT, 'decomp', 'include')
ACT_BANK, ACT_OPTIONS = 0x10, 0x20                         # campsel.h
# the list's order (the user, 20 Nov 2026: Synchronology at the top) and what each entry starts: the bank of a scenario's
# new game (0 S3, 1 S1, 2 S2), or nothing built yet (0)
ENTRIES = [('synchronology', 0), ('scenario1', ACT_BANK + 1), ('scenario2', ACT_BANK + 2), ('scenario3', ACT_BANK + 0),
           ('gaiden', 0), ('challenge', 0), ('options', ACT_OPTIONS), ('extras', 0)]


def text(entry, part):
    t = campsel_text.entry_text(entry)[part]
    if t == f'game.campaign.{entry}.{part}': sys.exit(f'campsel_build: no wording for game.campaign.{entry}.{part} (tools/builder/wording.py check)')
    if not all(32 <= ord(c) < 127 for c in t): sys.exit(f'campsel_build: game.campaign.{entry}.{part} is not plain ASCII (the engine font only)')
    return t


def block(open_):
    """the data block: magic, count, 8-byte rows (open, action, name, info, off), then the strings"""
    strs, at = bytearray(), {}
    head = 8 + 8 * len(ENTRIES)
    def put(s):
        if s not in at:
            at[s] = head + len(strs)
            strs.extend(s.encode('ascii') + b'\0')
        return at[s]
    rows = []
    for name, act in ENTRIES:
        rows.append((1 if name in open_ else 0, act, put(text(name, 'name')), put(text(name, 'info')), put(text(name, 'info_off'))))
    out = struct.pack('>II', 0x43534C31, len(ENTRIES)) + b''.join(struct.pack('>BBHHH', *r) for r in rows) + bytes(strs)
    return out + bytes(-len(out) % 4)


def build(open_, out):
    os.makedirs(out, exist_ok=True)
    tmp = os.path.join(WORK, 'tmp')
    os.makedirs(tmp, exist_ok=True)
    work = tempfile.mkdtemp(prefix='campsel_', dir=tmp)
    try:
        obj, so, s, ld, elf, binf = (os.path.join(work, n) for n in
                                     ('campsel.o', 'head.o', 'head.s', 'campsel.ld', 'campsel.elf', 'campsel.bin'))
        flags = list(hybrid.CFLAGS)
        if '-DOPT_CAMPAIGN_SELECT=1' not in flags: flags.append('-DOPT_CAMPAIGN_SELECT=1')
        hybrid.run([hybrid.tool('gcc'), *flags, '-I', INC, '-c', SRC, '-o', obj])
        open(os.path.join(work, 'block.bin'), 'wb').write(block(open_))
        open(s, 'w', encoding='utf-8', newline='\n').write('\n'.join([
            '\t.section .head,"ax"', '\t.align 2', '\t.global _cs_entry', '_cs_entry:',
            '\tmov.l\t1f,r0', '\tjmp\t@r0', '\tnop', '\t.align 2', '1:\t.long\t_cs_main',
            '\t.section .block,"a"', '\t.align 2', '\t.global _cs_block', '_cs_block:', '\t.incbin "block.bin"',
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
                '  _cs_file_end = .;', '  .bss (NOLOAD) : { _cs_bss = .; *(.bss*) *(COMMON) . = ALIGN(4); _cs_bss_end = .; }',
                '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
        open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(lds) + '\n')
        hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, so, obj])
        nm = hybrid.run([hybrid.tool('nm'), '-n', elf])
        und = re.findall(r'^\s+U\s+(\S+)$', nm, re.M)
        if und: sys.exit(f'the Campaign select names undefined symbols: {und}')
        hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-R', '.bss', elf, binf])
        syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in nm.splitlines()) if len(p) == 3}
        open(os.path.join(out, 'campsel.map'), 'w', encoding='utf-8', newline='\n').write(nm)
        data = open(binf, 'rb').read()
    finally:
        shutil.rmtree(work, ignore_errors=True)
    if syms.get('_cs_entry') != BASE: sys.exit('the entry is not at the overlay\'s start')
    if len(data) != syms['_cs_file_end'] - BASE: sys.exit('the file is not the sections laid out')
    if syms['_cs_bss_end'] > END or syms['_cs_file_end'] > END: sys.exit('the Campaign select does not fit below X013')
    if syms['_cs_bss_end'] != syms['_cs_bss']: sys.exit('the Campaign select has state: it keeps none')
    data += bytes(-len(data) % 2048)                       # whole sectors
    open(os.path.join(out, '_CAMPSEL.BIN'), 'wb').write(data)
    rep = (f'campsel: {len(data)} bytes at {BASE:08X} (entry {syms["_cs_entry"]:08X}, main {syms["_cs_main"]:08X}); '
           f'open: {", ".join(sorted(open_)) or "none"}')
    open(os.path.join(out, 'campsel.txt'), 'w', encoding='utf-8', newline='\n').write(rep + '\n')
    print(rep)
    return os.path.join(out, '_CAMPSEL.BIN')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--open', default='scenario3', help='NAME,NAME: the entries a player can choose')
    ap.add_argument('--out', default=OUT)
    o = ap.parse_args()
    names = {n for n, _ in ENTRIES}
    open_ = {x for x in o.open.split(',') if x}
    if open_ - names: sys.exit(f'--open: unknown {sorted(open_ - names)}; entries: {sorted(names)}')
    build(open_, o.out)


if __name__ == '__main__':
    main()
