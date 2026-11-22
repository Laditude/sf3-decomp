"""Boot check of the Extended specials list's cartridge steps (OPT_SPECIALS_CART; docs/EXTENDED_SPECIALS.md 3.8): an image built with the
step and its block file _SPBK.BIN is booted from power-on in Beetle with the 4 MB RAM cartridge, and the cartridge at 0x22410000 must hold the
file, byte for byte (X002's loader, 1ST's part load of the whole file into the A-bus RAM), while work RAM-H's block place stays untouched.

    python -I emu/specials_cart_boot.py IMAGE.cue SPBK.BIN [--frames 1500]
Exits 1 when the cartridge differs. The state is saved after FRAMES frames and read (emu/beetle.py: the cartridge RAM is mapped at
0x02400000, the same RAM as 0x22400000)."""
import os, sys, argparse, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host
import beetle
from bootstep import CORE

CART, RAM = 0x22410000, 0x060FC740


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('spbk'); ap.add_argument('--frames', type=int, default=1500)
    a = ap.parse_args()
    want = open(a.spbk, 'rb').read()
    h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'}, saves=tempfile.mkdtemp())
    h.load_game(a.cue)
    h.buttons = set()
    h.run(a.frames)
    st = os.path.join(tempfile.mkdtemp(), 'boot.state')
    h.save_state(st)
    c, _ = beetle.load(st)
    got = c.read_bytes(0x02410000, len(want))
    ram = c.read_bytes(RAM, 8)
    same = got == want
    n = sum(1 for x, y in zip(got, want) if x != y)
    print(f'cartridge {CART:#x}: {len(want)} bytes, {"identical to the file" if same else f"{n} bytes differ"}; magic {got[:4]!r}; work RAM-H {RAM:#x}: {ram.hex()}')
    sys.exit(0 if same else 1)


if __name__ == '__main__':
    main()
