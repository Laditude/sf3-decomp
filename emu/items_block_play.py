"""Extended items step 2 on a built image (xit2, 22 Dec 2026; decomp/include/item_block.h): SYNTHETIC. The image (built with the planned test
item tweaks/debug/extended-items-test: EXTENDED_ITEMS and EXTENDED_ITEMS_TEST, whose item block holds test rows, ids 318-511 copies of S3's rows
1-194) is booted in the project's Beetle host with the 4 MB cartridge, Start tapped to the title as tools/builder/boot_check.py does. Then:
 1. the cartridge (read from a serialized state; its high part's base found by the set-up's test words 0x12345678 at 0x227F0000 and 0x9ABCDEF0
    at 0x227FFFFC, as emu/char_ext_play.py's Cart) holds at 0x227F2000 the image's _XITEMS.BIN byte for byte: the game's own boot read it
    there (x002_main -> the code block's cart_item_block);
 2. the image's own x002_item_row (X002 export 41, at its relinked address from the image's X002.BIN.map, run from the state's work RAM-H in
    tools/sh2emu.py with the state's cartridge bytes) answers id 5 with S3's row (0x0602D54C + 5 x 24), id 305 with the layer's resident
    row (an image with the scenario layer: the block's first id 318) or the block's empty row (without it, the Definitive S3: first id 300),
    ids 318, 400, 511 (and 400 with the high bits 0xC000) with the block's rows (0x227F2000 + 32 + (id - first) x 24), and the 24 bytes
    there are the file's: id 400 = S3's row 83 as the state's X002 holds it.
The function call runs in the interpreter on the state's memory, not in the game's own play: SYNTHETIC test rows, a SYNTHETIC call.

    python -I emu/items_block_play.py IMAGE.cue ITEMS.BIN X002.BIN.map [--frames N] [--out DIR]

Exit 0 when every check passes; DIR/result.txt (default D:/SF3Sync/tmp/xit2/play)."""
import os, sys, re, struct, argparse, tempfile, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools')]
GS_PTR = 0x0602A054
BLOCK, S3_ROWS, RES_ROWS = 0x227F2000, 0x0602D54C, 0x0602D38C - 18 * 24
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, t):
    checks.append(bool(ok)); say(('PASS ' if ok else 'FAIL ') + t)


def cart_high(d):
    """(base, swap) of the cartridge's high part (0x22700000 up) in a serialized state, by the set-up's test words"""
    for swap in (False, True):
        a, b = ((bytes.fromhex('34127856'), bytes.fromhex('bc9af0de')) if swap else (bytes.fromhex('12345678'), bytes.fromhex('9abcdef0')))
        i = d.find(a)
        while i >= 0:
            if d[i + 0xFFFC:i + 0x10000] == b and i >= 0x3F0000: return i - 0x3F0000, swap
            i = d.find(a, i + 1)
    return None, None


def cart_read(d, base, swap, addr, n):
    rel = addr & 0x3FFFFF
    if not swap: return d[base + rel:base + rel + n]
    a, e = rel & ~1, (rel + n + 1) & ~1
    raw = bytearray(d[base + a:base + e]); raw[0::2], raw[1::2] = raw[1::2], raw[0::2]
    return bytes(raw[rel - a:rel - a + n])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('items'); ap.add_argument('map')
    ap.add_argument('--frames', type=int, default=3600)
    ap.add_argument('--out', default='D:/SF3Sync/tmp/xit2/play')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    f = open(a.items, 'rb').read()
    first = struct.unpack_from('>H', f, 8)[0]
    row = lambda i: BLOCK + 32 + (i - first) * 24
    m = re.search(r'^0602BC48 -> ([0-9A-F]{8})', open(a.map, encoding='utf-8').read(), re.M)
    fn = int(m.group(1), 16) if m else 0x0602BC48
    say(f'SYNTHETIC: {os.path.basename(a.cue)}; the item block {len(f)} bytes ({f[:4]!r}, first id {struct.unpack_from(">H", f, 8)[0]}, '
        f'{struct.unpack_from(">H", f, 10)[0]} rows); x002_item_row at {fn:#x} (the image\'s X002 map)')
    from libretro_host import Host, PAD
    d = tempfile.mkdtemp(prefix='xit2play', dir=a.out)
    h = Host(saves=d, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    try:
        h.load_game(a.cue)
        title = None
        for fr in range(a.frames):
            h.buttons = {PAD['START']} if fr > 900 and fr % 120 in range(60, 64) else set()
            h.run(1)
            if fr > 300 and fr % 30 == 0:
                gs = h.r32(GS_PTR)
                if 0x06000000 <= gs < 0x06100000 and (h.r16(gs + 0x10), h.r16(gs + 0x12)) == (0, 1) and title is None: title = fr
            if title is not None and fr - title >= 120: break
        check(title is not None, f'the title screen reached (frame {title}) with the 4 MB cartridge')
        st = h.state_bytes()
        ram = bytes(h.read(0x06000000, 0x100000))
    finally:
        try: h.close()
        except Exception: pass
        shutil.rmtree(d, ignore_errors=True)
    base, swap = cart_high(st)
    check(base is not None, f'the cartridge\'s high part found in the state (the set-up\'s test words; base {base}, swapped {swap})')
    if base is None: return finish(a)
    blk = cart_read(st, base, swap, BLOCK, len(f))
    check(blk == f, f'the cartridge holds the image\'s _XITEMS.BIN at {BLOCK:#x}, {len(f)} bytes' +
          ('' if blk == f else f' (header {blk[:16].hex()}, {sum(x != y for x, y in zip(blk, f))} bytes differ)'))
    # the image's own x002_item_row on the state's memory
    from sh2emu import SH2
    c = SH2()
    c.map(0x06000000, 0x100000, bytearray(ram))
    c.map(0x02400000, 0x400000)
    c.write_bytes(0x027F0000, cart_read(st, base, swap, 0x227F0000, 0x10000))
    c.r[15] = 0x060FF000
    seen = []
    c.read_hook = lambda ad, n, v: seen.append(ad) if 0x02400000 <= ad < 0x02800000 else None
    want = {5: S3_ROWS + 5 * 24, 305: RES_ROWS + 5 * 24 if first == 318 else row(305), 318: row(318), 400: row(400), 511: row(511),
            400 | 0xC000: row(400)}
    got = {k: c.call(fn, k) for k in want}
    check(got == want, 'x002_item_row: ' + ', '.join(f'{k:#x} -> {v:#010x}' + ('' if v == want[k] else f' (want {want[k]:#010x})') for k, v in got.items()))
    rows = {k: c.read_bytes(got[k], 24) for k in (318, 400, 511)}
    fr = lambda i: f[32 + (i - first) * 24:32 + (i - first + 1) * 24]
    s3 = lambda r: ram[S3_ROWS - 0x06000000 + r * 24:S3_ROWS - 0x06000000 + (r + 1) * 24]
    check(all(rows[k] == fr(k) for k in rows), 'the rows read through it are the file\'s (318, 400, 511)')
    if first == 300:
        check(c.read_bytes(got[305], 24) == bytes(24), 'without the layer id 305 is the block\'s empty row')
    check(rows[400] == s3(83) and rows[318] == s3(1) and rows[511] == s3(194) and any(rows[400]),
          f'and they are the test copies: id 400 = S3 row 83 of the state\'s X002 ({rows[400][:8].hex()}...), 318 = row 1, 511 = row 194')
    return finish(a)


def finish(a):
    ok = bool(checks) and all(checks)
    say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
