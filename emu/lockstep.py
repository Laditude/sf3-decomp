"""Lockstep test of a hybrid module (tools/decomp/hybrid.py) against the original, in the emulator: the same states
played with the same input, once with each.

    python -I emu/lockstep.py CUE ORIGINAL.BIN HYBRID.BIN BASE STATE... [--frames 4000] [--cart "Extended RAM (4MB)"]
                              [--auto]

Verdict (logic): the game-logic memory (character and monster records, game state, event flags) after every frame;
the sequence of its distinct states, in order, must be identical in both runs. Non-matching code takes a different
number of cycles, so interrupts land elsewhere and timing-driven presentation (the combat HUD's counting numbers,
timers in 1ST and SGL's work area) drifts by a frame or so; that changes when the logic moves on, not where to.
Also printed: the first frame where all work RAM (outside the module and the stacks) differs, for information.

The module is written into RAM at BASE when the state loads and whenever the game reloads it from the disc.
--auto: characters on the battlefield get the AI flag every 30 frames and confirm is tapped every 20 (as
emu/autobattle.py), so battles play themselves. Whether the decompiled functions ran at all: emu/capture.py.
"""
import os, sys, hashlib, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD
from sf3trace import blob_of

LOGIC = [(0x06033BE0, 60 * 0xB0), (0x060312A0, 60 * 0xB0), (0x06030C50, 0x350), (0x06030FA0, 0x200)]
SKIP = [(0x060FE000, 0x06100000), (0x06001000, 0x06002000)]   # master and slave stacks (ENGINE_NOTES "Stacks")


def play(h, blob, module, orig, base, frames, auto):
    h.load_state(blob)
    h.write(base, module)
    logic, full = [], []
    for f in range(frames):
        h.buttons = {PAD['B']} if auto and f % 20 in range(10, 13) else set()
        if auto and f % 30 == 0:
            for cid in range(60):
                r = 0x06033BE0 + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        if module != orig and h.read(base, len(orig)) == orig:
            h.write(base, module)                 # reloaded from the disc
        logic.append(hashlib.sha1(b''.join(h.read(a, n) for a, n in LOGIC)).digest())
        ram = h.read(0x06000000, 0x100000); parts, p = [], 0x06000000
        for lo, hi in sorted(SKIP + [(base, base + len(orig))]):
            parts.append(ram[p - 0x06000000:lo - 0x06000000]); p = hi
        parts.append(ram[p - 0x06000000:])
        full.append(hashlib.sha1(b''.join(parts)).digest())
    return logic, full


def changes(s):
    return [x for i, x in enumerate(s) if i == 0 or s[i - 1] != x]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('original'); ap.add_argument('hybrid')
    ap.add_argument('base', type=lambda v: int(v, 16)); ap.add_argument('states', nargs='+')
    ap.add_argument('--frames', type=int, default=4000); ap.add_argument('--cart', default='Extended RAM (4MB)')
    ap.add_argument('--auto', action='store_true')
    a = ap.parse_args()
    orig = open(a.original, 'rb').read(); hyb = open(a.hybrid, 'rb').read()
    h = Host(core='P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll', options={'beetle_saturn_cart': a.cart})
    h.load_game(a.cue)
    bad = 0
    for st in a.states:
        blob = blob_of(st)
        la, fa = play(h, blob, orig, orig, a.base, a.frames, a.auto)
        lb, fb = play(h, blob, hyb, orig, a.base, a.frames, a.auto)
        ca, cb = changes(la), changes(lb)
        same_frames = sum(x == y for x, y in zip(la, lb))
        drift = next((f for f, (x, y) in enumerate(zip(fa, fb)) if x != y), None)
        ok = ca == cb
        bad += not ok
        k = next((i for i, (x, y) in enumerate(zip(ca, cb)) if x != y), min(len(ca), len(cb)))
        print(f'{os.path.basename(st)}: logic {"identical" if ok else "DIFFERS"} ({len(ca)} states in order'
              + ('' if ok else f'; first difference at change {k} of {len(ca)}/{len(cb)}') + f'; equal on '
              f'{same_frames}/{a.frames} frames); all RAM ' + ('identical' if drift is None else f'drifts from frame {drift}'),
              flush=True)
    print(f'{len(a.states)} states, {bad} with different logic')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
