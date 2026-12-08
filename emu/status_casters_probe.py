"""A probe for emu/status_casters_play.py's rows (5 Dec 2026): the scene request taken, then the game state's battle fields and every monster record.

    python -I emu/status_casters_probe.py IMAGE.cue START.state ROW [--frames N] [--cart none|4mb]

Prints GS +0x10 (row, entry), +0x18 (battle id), +0x103 (mode) after the request, and after N frames each live monster's unit, id (+0x78),
HP, side, cell, MP, action slots (+0x54..+0x59), weights row (+0x53) and status bytes."""
import os, sys, struct, argparse, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
GS, CHARS, MONS = 0x0602A054, 0x06033BE0, 0x0602BAA0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('row', type=int)
    ap.add_argument('--frames', type=int, default=1500); ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    a = ap.parse_args()
    from libretro_host import Host, POKE_CORE
    import banks_s1test as T
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': T.CARTS[a.cart]}, saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
    h.load_game(a.cue)
    h.load_state(open(a.state, 'rb').read()); h.run(1)
    gs = h.r32(GS)
    print(f'before: GS +0x10 {h.r16(gs + 0x10)}:{h.r16(gs + 0x12)} battle id (+0x18) {h.r16(gs + 0x18)} mode (+0x103) {h.read(gs + 0x103, 1)[0]}')
    T.request(h, a.row); h.run(3)
    print(f'requested {a.row}: taken {T.taken(h)}')
    for f in (60, 300, a.frames):
        h.run(f - (0 if f == 60 else 60 if f == 300 else 300))
        gs = h.r32(GS)
        print(f'frame {f}: GS +0x10 {h.r16(gs + 0x10)}:{h.r16(gs + 0x12)} battle id (+0x18) {h.r16(gs + 0x18)} mode (+0x103) {h.read(gs + 0x103, 1)[0]} where {T.where(h)}')
    for u in range(0x80, 0xC0):
        b = h.read(MONS + 0xB0 * (u - 0x80) if False else (MONS + 0xB0 * u), 0xB0)
        if not b[0x99]: continue
        print(f'unit {u:#x} id {b[0x78]:#04x} hp {struct.unpack_from(">H", b, 0x82)[0]} side {b[0x97]} cell {b[0x7C]},{b[0x7E]} mp {b[0x84]} '
              f'weights {b[0x53]:#x} slots {list(b[0x54:0x5A])} status {[b[o] for o in (0x9D, 0x9E, 0x9F, 0xA1, 0xA4)]}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
