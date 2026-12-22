"""Extended items step 2 in the SH-2 interpreter (xit2, 22 Dec 2026; decomp/include/item_block.h, OPT_EXTENDED_ITEMS): the engine's own
X002 C (x002_item_row, export 41: x002.c compiled with the modules' flags, the function linked alone) with the switch off and on, with the
scenario layer and without it, and the REAL cartridge code block (_CART.BIN built by tools/decomp/cart_build.py with the switch on: its entry
30, cart_item_block) reading the REAL item file (tools/data/items_block.py), run in tools/sh2emu.py with work RAM-H and the 4 MB cartridge
mapped (the interpreter folds the cache-through mirror 0x22400000 onto it) and 1ST's whole-file load and word clear stubbed.

    python -I emu/items_block_sh2test.py [--out DIR] [--layer DIR]

All rows are SYNTHETIC (a test's own bytes in S3's table at 0x0602D54C and in the layer's resident rows, never the disc's; the block's rows
are items_block.py's test rows, ids 318-511 copies of the synthetic S3 rows 1-194). --layer DIR: a folder with the scenario layer's
banks_map.h (default D:/SF3Sync/tmp/xit2/layer). Checks, without the layer (the Definitive S3 single) and with it (S1, S2, the all-in-one):
 1. the code block: cart_item_block asks 1ST's loader for file ITEM_BLOCK_FILE (1211) at 0x227F2000 and leaves the file's bytes there;
 2. x002_item_row with the switch on gives the same address as the switch-off build for every id 0-299 (and 300-317 with the layer), the
    item word's high bits (0xFE00) ignored: the original rows and the resident rows unchanged;
 3. ids 318-511 (300-511 without the layer) are the block's rows, 0x227F2000 + 32 + (id - first) x 24, cache-through, and the bytes read
    there are the file's (id 400: S3's row 83);
 4. a header that is not the build's (another magic, version or step, the rows' offset) or no file: the file's room (6,144 bytes) is
    cleared, so every block row reads as an empty row (all 0).
Exit 0 when every check passes. Writes DIR/result.txt (default D:/SF3Sync/tmp/xit2/sh2test)."""
import os, sys, shutil, argparse, tempfile, subprocess, struct
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp'), os.path.join(ROOT, 'tools', 'data')]
import hybrid
import items_block
from sh2emu import SH2

CODE_AT = 0x06090000
S3_ROWS = 0x0602D54C
RES_ROWS = 0x0602D38C - 18 * 24          # banks.h BANK_ITEM_ROWS (the resident 18)
BLOCK = 0x227F2000
FILE_ID = 1211
LOAD, CLEAR = 0x060124F4, 0x0601706C
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, t):
    checks.append(bool(ok)); say(('PASS ' if ok else 'FAIL ') + t)


def build_row_fn(work, flags, layer):
    """x002.c with FLAGS, x002_item_row (0x0602BC48) linked at CODE_AT -> (bytes, its address, its size)"""
    o, ld, elf, b = (os.path.join(work, n) for n in ('x.o', 'x.ld', 'x.elf', 'x.bin'))
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, *flags, '-I', os.path.join(ROOT, 'decomp', 'include'), '-I', layer,
                '-c', os.path.join(ROOT, 'decomp', 's3', 'x002.c'), '-o', o])
    open(ld, 'w', encoding='utf-8', newline='\n').write('\n'.join(
        [f'PROVIDE({k} = 0x{v:08X});' for k, v in hybrid.LIBGCC.items()] + ['SECTIONS {', f'  .s0 0x{CODE_AT:08X} : {{ *(.orig.0x0602BC48) }}',
         '  /DISCARD/ : { *(.text*) *(.data*) *(.bss*) *(.rodata*) *(.comment) *(.note*) *(.eh_frame*) *(.orig.*) }', '}']) + '\n')
    hybrid.run([hybrid.tool('ld'), '-EB', '-T', ld, '-o', elf, o])
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', elf, b])
    code = open(b, 'rb').read()
    return code, CODE_AT, len(code)


def synthetic_x002():
    """a SYNTHETIC X002 image (loaded at 0x0602A000) whose S3 table at 0x0602D54C holds 300 distinct test rows"""
    x = bytearray(S3_ROWS - 0x0602A000 + 300 * 24)
    for i in range(300):
        for k in range(24): x[S3_ROWS - 0x0602A000 + i * 24 + k] = (i * 13 + k * 7 + 1) & 0xFF
    return bytes(x)


class World:
    def __init__(self, x002, resident, item_file):
        self.cpu = cpu = SH2()
        cpu.map(0x06000000, 0x100000)
        cpu.map(0x02400000, 0x400000)
        cpu.r[15] = 0x060F0000
        cpu.write_bytes(S3_ROWS, x002[S3_ROWS - 0x0602A000:])
        if resident: cpu.write_bytes(RES_ROWS, resident)
        self.file, self.loads, self.clears = item_file, [], []

        def load(c):                                     # 1ST's whole-file load (id, address): the file's bytes, or none (no such file)
            self.loads.append((c.r[4], c.r[5]))
            if self.file is not None and c.r[4] == FILE_ID: c.write_bytes(c.r[5], self.file)
            c.r[0] = 0

        def clear(c):                                    # 1ST's word clear (address, words)
            self.clears.append((c.r[4], c.r[5]))
            c.write_bytes(c.r[4], bytes(4 * c.r[5]))
            c.r[0] = 0
        cpu.stubs[LOAD] = load
        cpu.stubs[CLEAR] = clear


def cart_block(work, flags):
    out = os.path.join(work, 'cart')
    src = f'import sys; sys.path.insert(0, {os.path.join(ROOT, "tools", "decomp")!r}); import cart_build; cart_build.build({out!r})'
    r = subprocess.run([sys.executable, '-I', '-c', src], env=dict(os.environ, HYBRID_EXTRA_CFLAGS=' '.join(flags)), capture_output=True, text=True)
    if r.returncode: return None, (r.stdout + r.stderr)[-600:]
    return open(os.path.join(out, '_CART.BIN'), 'rb').read(), open(os.path.join(out, 'cart.txt'), encoding='utf-8').read().split(';')[0]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='D:/SF3Sync/tmp/xit2/sh2test')
    ap.add_argument('--layer', default='D:/SF3Sync/tmp/xit2/layer')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    x002 = synthetic_x002()
    resident = bytes((0xC0 + k * 5) & 0xFF for k in range(18 * 24))
    say('SYNTHETIC: S3\'s rows, the resident rows and the block\'s test rows are this test\'s own bytes')
    for layer in (False, True):
        tag = 'with the layer' if layer else 'without the layer'
        lf = ['-DOPT_SCENARIO_BANKS=1'] if layer else []
        first = 318 if layer else 300
        work = tempfile.mkdtemp(prefix='l1_' if layer else 'l0_', dir=a.out)
        try:
            off, _, n_off = build_row_fn(work, lf, a.layer)
            on, at, n_on = build_row_fn(work, lf + ['-DOPT_EXTENDED_ITEMS=1'], a.layer)
            cart, line = cart_block(work, ['-DOPT_EXTENDED_ITEMS=1', f'-DITEM_BLOCK_FILE={FILE_ID}'])
        finally:
            shutil.rmtree(work, ignore_errors=True)
        check(cart is not None, f'{tag}: _CART.BIN builds with the switch on' + (f' ({line})' if cart else ': ' + line))
        if cart is None: continue
        say(f'{tag}: x002_item_row {n_off} bytes off, {n_on} on (+{n_on - n_off})')
        cnt = struct.unpack_from('>H', cart, 6)[0]
        ent = struct.unpack_from('>I', cart, 64 + 4 * 30)[0] if cnt == 31 else None
        check(cnt == 31 and ent, f'{tag}: the code block has 31 entries, entry 30 (cart_item_block) at {ent or 0:#x}')
        f = items_block.build(first, x002)
        # 1. the read
        W = World(x002, resident if layer else None, f)
        c = W.cpu
        c.write_bytes(0x02424000, cart)
        c.write_bytes(BLOCK, bytes((0xA5 ^ k) & 0xFF for k in range(0xD800)))     # a power-on pattern in the whole range
        c.call(ent)
        check(W.loads == [(FILE_ID, BLOCK)] and not W.clears, f'{tag}: cart_item_block loads file {FILE_ID} to {BLOCK:#x} ({W.loads}), clears nothing')
        check(c.read_bytes(BLOCK, len(f)) == f, f'{tag}: the cartridge holds the file\'s {len(f)} bytes at {BLOCK:#x}')
        # 2. the original and resident ids: the same address as the switch-off build
        W0 = World(x002, resident if layer else None, None)
        W0.cpu.write_bytes(CODE_AT, off)
        c.write_bytes(CODE_AT, on)
        keep = 318 if layer else 300
        diff = [(i, hi) for i in range(keep) for hi in (0, 0x200, 0xFE00)
                if c.call(at, i | hi) != W0.cpu.call(CODE_AT, i | hi)]
        check(not diff, f'{tag}: ids 0-{keep - 1} (with the high bits 0, 0x200, 0xFE00): the same address as the switch-off build' + (f': {diff[:5]}' if diff else ''))
        check(c.call(at, 5) == S3_ROWS + 5 * 24 and (not layer or c.call(at, 305) == RES_ROWS + 5 * 24),
              f'{tag}: id 5 {c.call(at, 5):#x}' + (f', id 305 {c.call(at, 305):#x} (the resident rows {RES_ROWS:#x})' if layer else ''))
        # 3. the block's ids
        want = {i: BLOCK + 32 + (i - first) * 24 for i in range(first, 512)}
        got = {i: c.call(at, i) for i in range(first, 512)}
        check(got == want and c.call(at, 400 | 0xFE00) == want[400], f'{tag}: ids {first}-511 are the block\'s rows ({first} {got[first]:#x}, 511 {got[511]:#x}), the high bits ignored')
        rd = lambda i: c.read_bytes(c.call(at, i), 24)
        check(rd(400) == x002[S3_ROWS - 0x0602A000 + 83 * 24:][:24] and all(rd(318 + k) == x002[S3_ROWS - 0x0602A000 + (1 + k) * 24:][:24] for k in range(194)),
              f'{tag}: the rows read through x002_item_row are the file\'s: id 400 = S3 row 83 ({rd(400)[:8].hex()}...), 318-511 = rows 1-194')
        if not layer:
            check(all(rd(i) == bytes(24) for i in range(300, 318)), f'{tag}: ids 300-317 are empty rows (no S1 / S2 items without the layer)')
        # 4. a header not the build's, or no file
        bad = {'magic': bytearray(f), 'version': bytearray(f), 'step': bytearray(f), 'rows offset': bytearray(f)}
        bad['magic'][0:4] = b'XIT0'; bad['version'][4:6] = b'\x00\x02'; bad['step'][6:8] = b'\x00\x02'; bad['rows offset'][12:16] = b'\x00\x00\x00\x40'
        for why, b in list(bad.items()) + [('no file', None)]:
            W.file = b; W.loads.clear(); W.clears.clear()
            c.write_bytes(BLOCK, bytes((0x5A ^ k) & 0xFF for k in range(0xD800)))
            c.call(ent)
            check(W.clears == [(BLOCK, 6144 // 4)] and c.read_bytes(BLOCK, 6144) == bytes(6144) and rd(400) == bytes(24)
                  and c.read_bytes(BLOCK + 6144, 16) == bytes((0x5A ^ k) & 0xFF for k in range(6144, 6160)),
                  f'{tag}: {why}: the file\'s room (6,144 bytes) cleared, id 400 an empty row, the range past it left alone')
    ok = all(checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
