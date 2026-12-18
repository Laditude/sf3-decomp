"""Battle Skip's file, _BSKIP.BIN (the Options row Battle Skip, switch MENU_BATTLE_SKIP; decomp/include/battle_skip.h): the overlay
(decomp/s3/bskip.c compiled as the modules are, hybrid.py's flags and the build's HYBRID_EXTRA_CFLAGS, linked at 0x06080000 =
X013's place, its entry first), padded to BSKIP_CODE_BYTES. Nothing of the disc's is in it; one is made for each scenario's
directory (the same code with each build's flags, as _BPREP.BIN).

    python -I tools/decomp/bskip_build.py --scenario S1|S2|S3|PD [--out DIR] [--modules MODS]

--modules MODS: the image's relinked engine (its 1ST.BIN.map): every 1ST function the overlay calls must be pinned there (at its
address or a jump there). DIR (default Work/decomp_build/S3/bskip): _BSKIP.BIN, bskip.map, bskip.txt (sizes), cflags.txt."""
import os, re, sys, shutil, argparse, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu')]
import hybrid                                              # noqa: E402
from paths import WORK                                     # noqa: E402
from bprep_build import pinned_1st, calls_compiled         # noqa: E402  (the same check of the image's 1ST pins)

NAME = '_BSKIP.BIN'
OUT = os.path.join(WORK, 'decomp_build', 'S3', 'bskip')
SRC = os.path.join(ROOT, 'decomp', 's3', 'bskip.c')
INC = os.path.join(ROOT, 'decomp', 'include')
SECTOR = 2048
SCENARIOS = ('S1', 'S2', 'S3', 'PD')


def header():
    """the constants of battle_skip.h this tool shares with the C"""
    t = open(os.path.join(INC, 'battle_skip.h'), encoding='utf-8').read()
    return {k: int(re.search(r'#define\s+' + k + r'\s+(0x[0-9A-Fa-f]+|\d+)', t).group(1), 0)
            for k in ('BSKIP_BASE', 'BSKIP_CODE_BYTES', 'BSKIP_X031_FILE', 'BSKIP_X031_SCRATCH')}


H = header()


def build(scenario, out, mods=None):
    """the file into OUT -> its path"""
    if os.environ.get('SF3_DATA_ONLY') == '1': sys.exit('data-only: Battle Skip (MENU_BATTLE_SKIP) has no stand-in yet')
    os.makedirs(out, exist_ok=True)
    calls = sorted({int(a, 16) for a in re.findall(r'FN1ST\((0x[0-9A-Fa-f]+)\)', open(SRC, encoding='utf-8').read())})
    flags = list(hybrid.CFLAGS)
    if os.environ.get('BSKIP_ONE_WINDOW', '0') == '1': flags.append('-DBSKIP_ONE_WINDOW=1')    # phase 4: the scrolling three-line window
    pins = pinned_1st(mods) if mods else None
    if pins is not None: calls = calls_compiled(SRC, flags, calls, INC)    # (18 Dec 2026) only the calls this compile keeps (bprep's snow fault)
    if pins is not None:
        lost = [a for a in calls if a not in pins]
        if lost: sys.exit('the overlay calls 1ST functions the image\'s 1ST doesn\'t keep at their address: '
                          + ' '.join(f'{a:08X}' for a in lost))
    if mods:                                               # the exchange covers X031's file as the header sizes it: the built one must match
        x31 = os.path.join(mods, 'X031.BIN')
        if os.path.isfile(x31) and os.path.getsize(x31) != H['BSKIP_X031_FILE']:
            sys.exit(f'X031.BIN is {os.path.getsize(x31)} bytes, battle_skip.h BSKIP_X031_FILE says {H["BSKIP_X031_FILE"]}: the swap would cut it')
    if H['BSKIP_X031_SCRATCH'] < H['BSKIP_BASE'] + H['BSKIP_CODE_BYTES']: sys.exit('the X031 scratch overlaps the overlay')
    base = H['BSKIP_BASE']
    tmp = os.path.join(WORK, 'tmp')
    os.makedirs(tmp, exist_ok=True)
    work = tempfile.mkdtemp(prefix='bskip_', dir=tmp)
    try:
        obj, so, s, ld, elf, binf = (os.path.join(work, n) for n in ('bskip.o', 'head.o', 'head.s', 'bskip.ld', 'bskip.elf', 'bskip.bin'))
        hybrid.run([hybrid.tool('gcc'), *flags, '-I', INC, '-c', SRC, '-o', obj])
        open(s, 'w', encoding='utf-8', newline='\n').write('\n'.join([
            '\t.section .head,"ax"', '\t.align 2', '\t.global _bskip_entry', '_bskip_entry:',
            '\tmov.l\t1f,r0', '\tjmp\t@r0', '\tnop', '\t.align 2', '1:\t.long\t_bskip_main', '']))
        hybrid.run([hybrid.tool('as'), '-big', '-o', so, s])
        lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
        lds += ['SECTIONS {', f'  . = 0x{base:08X};', '  .head : { KEEP(*(.head)) }', '  .text : { *(.text*) }',
                '  .rodata : { *(.rodata*) }', '  .data : { *(.data*) }', '  _bskip_file_end = .;',
                '  .bss (NOLOAD) : { _bskip_bss = .; *(.bss*) *(COMMON) . = ALIGN(4); _bskip_bss_end = .; }',
                '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
        open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(lds) + '\n')
        hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, so, obj])
        nm = hybrid.run([hybrid.tool('nm'), '-n', elf])
        und = re.findall(r'^\s+U\s+(\S+)$', nm, re.M)
        if und: sys.exit(f'the overlay names undefined symbols: {und}')
        hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-R', '.bss', elf, binf])
        syms = {p[2]: int(p[0], 16) for p in (ln.split() for ln in nm.splitlines()) if len(p) == 3}
        open(os.path.join(out, 'bskip.map'), 'w', encoding='utf-8', newline='\n').write(nm)
        data = open(binf, 'rb').read()
    finally:
        shutil.rmtree(work, ignore_errors=True)
    if syms.get('_bskip_entry') != base: sys.exit('the entry is not at the overlay\'s start')
    if len(data) != syms['_bskip_file_end'] - base: sys.exit('the overlay is not its sections laid out')
    if syms['_bskip_bss_end'] - syms['_bskip_bss'] > 3: sys.exit('the overlay has state of its own (its lines live on the host\'s stack)')
    if len(data) > H['BSKIP_CODE_BYTES']:
        sys.exit(f'the overlay is {len(data)} bytes: past BSKIP_CODE_BYTES {H["BSKIP_CODE_BYTES"]} (raise it in battle_skip.h)')
    if H['BSKIP_CODE_BYTES'] % SECTOR: sys.exit('BSKIP_CODE_BYTES is not a whole number of sectors')
    data += bytes(H['BSKIP_CODE_BYTES'] - len(data))
    open(os.path.join(out, NAME), 'wb').write(data)
    code = syms['_bskip_file_end'] - base
    line = (f'{NAME}: {code} of {H["BSKIP_CODE_BYTES"]} bytes at {base:08X} ({H["BSKIP_CODE_BYTES"] - code} free), '
            f'{len(data) // SECTOR} sectors; 1ST calls ' + ' '.join(f'{a:08X}' for a in calls)
            + ('' if pins is None else ' (pinned in the image\'s 1ST)'))
    extra = os.environ.get('HYBRID_EXTRA_CFLAGS', '').split()
    open(os.path.join(out, 'cflags.txt'), 'w', encoding='utf-8', newline='\n').write(' '.join(extra) + '\n')
    open(os.path.join(out, 'bskip.txt'), 'w', encoding='utf-8', newline='\n').write(line + '\n')
    print(line)
    return os.path.join(out, NAME)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--scenario', required=True, choices=SCENARIOS)
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--modules', help='the image\'s relinked engine (1ST.BIN.map: the pins)')
    a = ap.parse_args()
    build(a.scenario, a.out, a.modules)


if __name__ == '__main__':
    main()
