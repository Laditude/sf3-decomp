"""The cartridge code block's file, _CART.BIN (switch OPT_CART_CODE; decomp/include/cart_map.h "the code block"; cart1,
6 Dec 2026): decomp/s3/cart_code.c compiled as the modules are (hybrid.py's flags and the build's HYBRID_EXTRA_CFLAGS), linked at
CART_CODE_RUN (the cartridge's cached mirror, 0x02424000) with its header and jump table first, padded to whole sectors. x002_main
loads it into CART_CODE_ADDR (0x22424000) at each start. Nothing of the disc's is in it; the same file goes in every directory of an
image (a scenario bank switch does not reload it).

    python -I tools/decomp/cart_build.py [--out DIR] [--modules MODS]

--modules MODS: the image's relinked engine (its 1ST.BIN.map): every 1ST function the block calls must be pinned there (at its
address or a jump there). Checks: the header's magic, version and table (each entry a function of the block, in CART_FUNCS order),
no .data / .bss (the block keeps its state in the map's data ranges), the size within CART_CODE_BYTES, and the test function
cart_test_sum position-independent and no longer than CART_TEST_COPY (the test runs a copy of its bytes in work RAM).
DIR (default Work/decomp_build/S3/cart): _CART.BIN, cart.map, cart.txt (sizes), cflags.txt."""
import os, re, sys, shutil, struct, argparse, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu')]
import hybrid                                              # noqa: E402
from paths import WORK                                     # noqa: E402
from bprep_build import pinned_1st, calls_compiled         # noqa: E402  (the same check of the image's 1ST pins)

NAME = '_CART.BIN'
OUT = os.path.join(WORK, 'decomp_build', 'S3', 'cart')
SRC = os.path.join(ROOT, 'decomp', 's3', 'cart_code.c')
INC = os.path.join(ROOT, 'decomp', 'include')
SECTOR = 2048


def header():
    """the constants of cart_map.h / cart_test.h this tool shares with the C, and the CART_FUNCS order"""
    t = open(os.path.join(INC, 'cart_map.h'), encoding='utf-8').read() + open(os.path.join(INC, 'cart_test.h'), encoding='utf-8').read()
    h = {k: int(re.search(r'#define\s+' + k + r'\s+(0x[0-9A-Fa-f]+|\d+)', t).group(1), 0)
         for k in ('CART_CODE_ADDR', 'CART_CODE_BYTES', 'CART_SS_EXT_BYTES', 'CART_CODE_MAGIC', 'CART_CODE_VERSION', 'CART_CODE_HDR', 'CART_TEST_COPY')}
    body = re.search(r'#define\s+CART_FUNCS\(X\)((?:[^\n]*\\\n)*[^\n]*)', t).group(1)
    # (xit2, 22 Dec 2026) a switch's own entries (CART_FUNCS_<NAME>(X), defined under `#if OPT_<SWITCH>` (`&& !defined(PLATFORM_PC)`: the
    # PC has no code block) with an empty #else): in the list when the build's flags turn the switch on (hybrid.CFLAGS, HYBRID_EXTRA_CFLAGS included)
    on = {m.group(1) for m in (re.match(r'-D(OPT_\w+)(?:=(.*))?$', f) for f in hybrid.CFLAGS) if m and m.group(2) not in ('0',)}
    h['funcs'] = []
    for name, sub in re.findall(r'\bX\((\w+)\)|\b(CART_FUNCS_\w+)\(X\)', body):
        if name:
            h['funcs'].append(name)
            continue
        d = re.search(r'#if\s+(OPT_\w+)(?:\s*&&\s*!defined\(PLATFORM_PC\))?\s*\n#define\s+' + sub + r'\(X\)([^\n]*)\n#else\s*\n#define\s+' + sub + r'\(X\)\s*\n#endif', t)
        if not d: sys.exit(f'cart_map.h: {sub} is not `#if OPT_X` / #define / #else / empty #define / #endif')
        if d.group(1) in on: h['funcs'] += re.findall(r'\bX\((\w+)\)', d.group(2))
    h['CART_CODE_RUN'] = h['CART_CODE_ADDR'] & 0x0FFFFFFF
    h['CART_CODE_USABLE'] = h['CART_CODE_BYTES'] - h['CART_SS_EXT_BYTES']      # (the range's last bytes are Spell Slots' extension: cart_map.h)
    return h


H = header()


def pic_problems(code):
    """the instructions that tie a function to its address (big-endian halfwords): PC-relative loads (mov.w / mov.l @(disp,PC),
    mova), calls (bsr, bsrf, jsr) and far jumps (braf, jmp): [(offset, halfword)]"""
    bad = []
    for o in range(0, len(code) - 1, 2):
        w = struct.unpack_from('>H', code, o)[0]
        if (w & 0xF000) in (0x9000, 0xD000, 0xB000) or (w & 0xFF00) == 0xC700 or (w & 0xF0FF) in (0x0003, 0x0023, 0x400B, 0x402B):
            bad.append((o, w))
    return bad


def build(out, mods=None, spells=None, spell_pics=None):
    """the file into OUT -> its path. SPELLS: the Extended Spells' block (tools/data/spells_block.py, whole sectors), appended after the code,
    its offset in the header word +12 (cart_map.h). SPELL_PICS (phase 5): the new menu icons' pictures (spells_block.py's .pics), whole words,
    appended after the block; the block's icon table points at them (spells_block.relocate: the table's address is the file's offset + 0x22424000)"""
    if os.environ.get('SF3_DATA_ONLY') == '1': sys.exit('data-only: the cartridge code block (CART_CODE) has no stand-in yet')
    os.makedirs(out, exist_ok=True)
    calls = sorted({int(a, 16) for f in (SRC, os.path.join(INC, 'cart_test.h'), os.path.join(INC, 'skill_tab.h'), os.path.join(INC, 'skill_state.h'), os.path.join(INC, 'debug_room.h'),
                                         os.path.join(INC, 'ramcart_cache.h'),      # (rcc2, 16 Dec 2026: the read cache's GFS call)
                                         os.path.join(INC, 'weather.h'),            # (snow7, 17 Dec 2026: wx_set's random number)
                                         os.path.join(INC, 'item_block.h'))         # (xit2, 22 Dec 2026: the item block's read and clear)
                    for a in re.findall(r'FN1ST\((0x[0-9A-Fa-f]+)\)', open(f, encoding='utf-8').read())})
    pins = pinned_1st(mods) if mods else None
    if pins is not None: calls = calls_compiled(SRC, list(hybrid.CFLAGS), calls, INC)   # (18 Dec 2026) only the calls this compile keeps
    if pins is not None:
        lost = [a for a in calls if a not in pins]
        if lost: sys.exit('the code block calls 1ST functions the image\'s 1ST doesn\'t keep at their address: '
                          + ' '.join(f'{a:08X}' for a in lost))
    base = H['CART_CODE_RUN']
    tmp = os.path.join(WORK, 'tmp')
    os.makedirs(tmp, exist_ok=True)
    work = tempfile.mkdtemp(prefix='cart_', dir=tmp)
    try:
        obj, ld, elf, binf = (os.path.join(work, n) for n in ('cart.o', 'cart.ld', 'cart.elf', 'cart.bin'))
        hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-I', INC, '-c', SRC, '-o', obj])
        lds = [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()]
        lds += ['SECTIONS {', f'  . = 0x{base:08X};', '  .head : { KEEP(*(.head)) }', '  .text : { *(.text*) }',
                '  .rodata : { *(.rodata*) }', '  _cart_file_end = .;',
                '  .data : { _cart_data = .; *(.data*) _cart_data_end = .; }',
                '  .bss (NOLOAD) : { _cart_bss = .; *(.bss*) *(COMMON) _cart_bss_end = .; }',
                '  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }', '}']
        open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(lds) + '\n')
        hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, obj])
        nm = hybrid.run([hybrid.tool('nm'), '-n', '-S', elf])
        und = re.findall(r'^\s+U\s+(\S+)$', nm, re.M)
        if und: sys.exit(f'the code block names undefined symbols: {und}')
        hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.head', '-j', '.text', '-j', '.rodata', elf, binf])
        syms, sizes = {}, {}
        for ln in nm.splitlines():
            p = ln.split()
            if len(p) == 4: syms[p[3]] = int(p[0], 16); sizes[p[3]] = int(p[1], 16)
            elif len(p) == 3: syms[p[2]] = int(p[0], 16)
        open(os.path.join(out, 'cart.map'), 'w', encoding='utf-8', newline='\n').write(nm)
        data = bytearray(open(binf, 'rb').read())
    finally:
        shutil.rmtree(work, ignore_errors=True)
    if syms.get('_cart_code_head') != base: sys.exit('the header is not at the block\'s start')
    if syms['_cart_data_end'] != syms['_cart_data'] or syms['_cart_bss_end'] != syms['_cart_bss']:
        sys.exit('the code block has state of its own (.data / .bss): its state goes in cart_map.h\'s data ranges')
    used = syms['_cart_file_end'] - base
    if len(data) != used: sys.exit(f'the block is not its sections laid out ({len(data)} bytes, the sections end at +{used})')
    magic, ver, cnt = struct.unpack_from('>IHH', data, 0)
    if magic != H['CART_CODE_MAGIC'] or ver != H['CART_CODE_VERSION'] or cnt != len(H['funcs']):
        sys.exit(f'the header reads {magic:#x} v{ver} {cnt} entries: not cart_map.h\'s')
    hdr = H['CART_CODE_HDR']
    if any(data[16:hdr]): sys.exit('the header\'s log is not zero')
    table = struct.unpack_from(f'>{cnt}I', data, hdr)
    for k, (name, at) in enumerate(zip(H['funcs'], table)):
        if syms.get('_' + name) != at: sys.exit(f'table entry {k} is {at:#x}, not {name} ({syms.get("_" + name)})')
    t = syms['_cart_test_sum'] - base
    tsz = sizes.get('_cart_test_sum', 0)
    if not tsz or tsz > H['CART_TEST_COPY']: sys.exit(f'cart_test_sum is {tsz} bytes: the test copies {H["CART_TEST_COPY"]}')
    bad = pic_problems(bytes(data[t:t + tsz]))
    if bad: sys.exit('cart_test_sum is not position-independent: ' + ' '.join(f'+{o}: {w:04X}' for o, w in bad))
    if used > H['CART_CODE_USABLE']:
        sys.exit(f'the code block is {used} bytes: past CART_CODE_USABLE {H["CART_CODE_USABLE"]} (cart_map.h: the last {H["CART_SS_EXT_BYTES"]} bytes of the range are the Spell Slots extension)')
    struct.pack_into('>I', data, 8, used)
    data += bytes(-len(data) % SECTOR)
    if spells:
        rows = open(spells, 'rb').read()
        if len(rows) != SECTOR or rows[:4] != b'SPL1': sys.exit(f'{spells}: not the spell block, one sector')
        pics = open(spell_pics, 'rb').read() if spell_pics else b''
        if len(pics) % 4: sys.exit(f'{spell_pics}: not whole words')
        struct.pack_into('>I', data, 12, len(data))
        sys.path.insert(0, os.path.join(ROOT, 'tools', 'data'))
        import spells_block
        data += spells_block.relocate(rows, H['CART_CODE_ADDR'] + len(data) + SECTOR)
        data += pics
        data += bytes(-len(data) % SECTOR)
    if len(data) > H['CART_CODE_USABLE']: sys.exit('the padded block is past CART_CODE_USABLE')
    open(os.path.join(out, NAME), 'wb').write(data)
    line = (f'{NAME}: {used} of {H["CART_CODE_USABLE"]} bytes at {H["CART_CODE_ADDR"]:08X} (run at {base:08X}; '
            f'{H["CART_CODE_USABLE"] - used} free), {len(data) // SECTOR} sectors; {cnt} entries: '
            + ', '.join(f'{n} {a:08X} ({sizes.get("_" + n, 0)} bytes)' for n, a in zip(H['funcs'], table))
            + ('; 1ST calls ' + ' '.join(f'{a:08X}' for a in calls) if calls else '; no 1ST calls')
            + ('' if pins is None else ' (pinned in the image\'s 1ST)'))
    extra = os.environ.get('HYBRID_EXTRA_CFLAGS', '').split()
    open(os.path.join(out, 'cflags.txt'), 'w', encoding='utf-8', newline='\n').write(' '.join(extra) + '\n')
    open(os.path.join(out, 'cart.txt'), 'w', encoding='utf-8', newline='\n').write(line + '\n')
    print(line)
    return os.path.join(out, NAME)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--modules', help='the image\'s relinked engine (1ST.BIN.map: the pins)')
    ap.add_argument('--spell-icons', help='the new menu icons pictures (spells_block.py output .pics), appended after the block')
    ap.add_argument('--spells', help='the Extended Spells\' block (tools/data/spells_block.py), appended after the code')
    a = ap.parse_args()
    build(a.out, a.modules, a.spells, a.spell_icons)


if __name__ == '__main__':
    main()
