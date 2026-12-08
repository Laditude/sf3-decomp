"""The Extended Spells' rows in the cartridge (xs4, 7 Dec 2026; docs/EXTENDED_SPELLS.md section 13): an image built with the item
extended-spells booted in Beetle with the 4 MB cartridge to the title screen, then the saved state read:
- the cartridge's SPELL_ROWS range (0x22420000, read at the cached mirror 0x02420000) equals the sector the image's _CART.BIN carries
  after its code (the header word +12 says where), magic 'SPL1', N rows, and the rows of the owner's complete spells are in it;
- the code block 'CRTC' is at 0x22424000 as before.
No input beyond Start; no battle. Real play of the spells themselves is phase 4 (they cannot be cast yet).

    python -I emu/spell_rows_check.py IMAGE.cue OUT [--frames 2400]

Writes OUT/result.txt and OUT/title.state; exit 0 when every check passes."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'builder'), os.path.join(ROOT, 'tools', 'disc'), os.path.join(ROOT, 'tools', 'data')]
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, t):
    checks.append(bool(ok)); say(('PASS ' if ok else 'FAIL ') + t)


def image_file(cue, name):
    from iso import Iso
    track = next(ln.split('"')[1] for ln in open(cue, encoding='utf-8', errors='replace') if ln.strip().upper().startswith('FILE'))
    iso = Iso(os.path.join(os.path.dirname(os.path.abspath(cue)), track))
    e = next(x for x in iso.walk() if x['name'] == name)
    return iso.read(e['lba'], e['size'])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=2400)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    import boot_check, beetle
    from libretro_host import Host, PAD
    cart = image_file(a.image, '_CART.BIN')
    off = struct.unpack_from('>I', cart, 12)[0]
    check(off and off + 2048 <= len(cart) and cart[off:off + 4] == b'SPL1', f'_CART.BIN carries the spell block at +{off:#x} ({len(cart)} bytes)')
    want = cart[off:off + 2048]
    n = struct.unpack_from('>H', want, 6)[0]
    h = Host(saves=os.path.join(a.out, 'saves'), options={'beetle_saturn_cart': boot_check.CARTS['4mb']})
    os.makedirs(os.path.join(a.out, 'saves'), exist_ok=True)
    state = os.path.join(a.out, 'title.state')
    try:
        h.load_game(a.image)
        for f in range(a.frames):
            h.buttons = {PAD['START']} if f > 900 and f % 120 in range(60, 64) else set()
            h.run(1)
        h.save_state(state)
    finally:
        h.close()
    c, _ = beetle.load(state)
    got = c.read_bytes(0x02420000, 2048)
    check(got[:4] == b'SPL1', f'the cartridge holds the block at 0x22420000 (magic {got[:4]!r})')
    check(got == want, f'its {n} rows (ids 74 to {73 + n}) equal the image\'s file, all 2,048 bytes')
    check(c.read_bytes(0x02424000, 4) == b'CRTC', 'the code block is at 0x22424000')
    rows = [i for i in range(74, 74 + n) if any(got[16 + 20 * (i - 74):36 + 20 * (i - 74)])]
    say(f'rows with data: {len(rows)} ({rows[0] if rows else "-"} to {rows[-1] if rows else "-"})')
    open(os.path.join(a.out, 'result.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    sys.exit(0 if all(checks) else 1)


if __name__ == '__main__':
    main()
