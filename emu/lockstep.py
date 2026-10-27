"""Lockstep test of a hybrid module (tools/decomp/hybrid.py) against the original, in the emulator: the same states
played with the same input, once with each.

    python -I emu/lockstep.py CUE ORIGINAL.BIN HYBRID.BIN BASE STATE... [--frames 4000] [--cart "Extended RAM (4MB)"]
                              [--auto] [--show]

Verdict (logic): the game-logic memory (character and monster records, game state, event flags) after every frame;
the sequence of its distinct states, in order, must be identical in both runs. Non-matching code takes a different
number of cycles, so interrupts land elsewhere and timing-driven presentation (the combat HUD's counting numbers,
timers in 1ST and SGL's work area) drifts by a frame or so; that changes when the logic moves on, not where to.
When the sequences differ only because a state showed a frame or two early or late in one run (it equals the other
run's state of a neighbouring frame, and the runs agree again: `timing_lag`), the verdict is "identical apart from
timing" with those frames; anything else is DIFFERS. --show prints the bytes that differ on the first frames where
the runs disagree (keeps every frame's logic memory: about 90 MB a run).
Also printed: the first frame where all work RAM (outside the module and the stacks) differs, for information.

The module's replaced code is written into RAM at BASE when the state loads (where the state holds the original
there: a module partly overwritten keeps the other bytes), and the whole module whenever the game reloads it.
--auto: characters on the battlefield get the AI flag every 30 frames and confirm is tapped every 20 (as
emu/autobattle.py), so battles play themselves. Whether the decompiled functions ran at all: emu/capture.py.
"""
import os, sys, hashlib, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD
from sf3trace import blob_of
from funcdiff import overflow
import state_patch

LOGIC = [(0x06033BE0, 60 * 0xB0), (0x060312A0, 60 * 0xB0), (0x06030C50, 0x350), (0x06030FA0, 0x200)]
SKIP = [(0x060FE000, 0x06100000), (0x06001000, 0x06002000)]   # master and slave stacks (ENGINE_NOTES "Stacks")
STACK = (0x060FE000, 0x060FFC00)          # the master stack, below 1ST's GBR area


def install(h, base, module, orig):
    """write the module's replaced code (the ranges where it differs from the original, 64-byte gaps merged) where
    the state holds the original: a module partly overwritten in the state (X013's first 4 KB during combat in
    GS-9203_V1.001.state7, reloaded afterwards) keeps the bytes that aren't its own. A range that a word on the
    master stack points into stays the original: the state was saved inside that function (a message waiting for
    frames, GS-9203_V1.001.state6 inside X013 0x060810B8), and its return addresses only fit the original's code.
    Returns the ranges left out that way (the game runs their original until it reloads the module)."""
    ranges, p = [], None
    for i in range(len(orig)):
        if module[i] != orig[i]:
            if p is not None and i - ranges[-1][1] < 64: ranges[-1][1] = i + 1
            else: ranges.append([i, i + 1])
            p = i
    stack = h.read(STACK[0], STACK[1] - STACK[0])
    live = {int.from_bytes(stack[k:k + 4], 'big') for k in range(0, len(stack), 4)}
    left = []
    for lo, hi in ranges:
        if any(base + lo <= w < base + hi for w in live): left.append(base + lo)
        elif h.read(base + lo, hi - lo) == orig[lo:hi]: h.write(base + lo, module[lo:hi])
    return left


def play(h, blob, module, orig, base, frames, auto, keep=None):
    h.load_state(blob)
    left = install(h, base, module, orig) if module != orig else []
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
        mem = b''.join(h.read(a, n) for a, n in LOGIC)
        logic.append(hashlib.sha1(mem).digest())
        if keep is not None: keep.append(mem)
        ram = h.read(0x06000000, 0x100000); parts, p = [], 0x06000000
        for lo, hi in sorted(SKIP + [(base, base + len(orig))]):
            parts.append(ram[p - 0x06000000:lo - 0x06000000]); p = hi
        parts.append(ram[p - 0x06000000:])
        full.append(hashlib.sha1(b''.join(parts)).digest())
    return logic, full, left


def changes(s):
    return [x for i, x in enumerate(s) if i == 0 or s[i - 1] != x]


def timing_lag(la, lb, k=3):
    """When the two sequences of states differ: the frames where the runs disagree, if at each one either run's
    state is the other's of up to k frames before or after and the runs agree again by the end; else None. A C
    function taking more cycles can move a write across a frame boundary, so an intermediate state shows a frame
    late or merges with the next (X013 on battle 85: flag 0x246 cleared a frame later, 27 Oct 2026). A wrong value
    wouldn't match the other run's state of a neighbouring frame."""
    n = min(len(la), len(lb))
    off = [f for f in range(n) if la[f] != lb[f]]
    if not off or la[n - 1] != lb[n - 1]: return None
    near = lambda s, f, v: v in s[max(0, f - k):f + k + 1]
    if all(near(la, f, lb[f]) or near(lb, f, la[f]) for f in off):    # (a merged state appears in one run only)
        return ', '.join(str(f) for f in off[:8]) + (' ...' if len(off) > 8 else '')
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('original'); ap.add_argument('hybrid')
    ap.add_argument('base', type=lambda v: int(v, 16)); ap.add_argument('states', nargs='+')
    ap.add_argument('--frames', type=int, default=4000); ap.add_argument('--cart', default='Extended RAM (4MB)')
    ap.add_argument('--auto', action='store_true'); ap.add_argument('--show', action='store_true')
    a = ap.parse_args()
    orig = open(a.original, 'rb').read(); hyb = open(a.hybrid, 'rb').read()
    ovl = overflow(a.hybrid)                      # the hybrid's overflow code, written into both runs' states
    h = Host(core='P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll', options={'beetle_saturn_cart': a.cart})
    h.load_game(a.cue)
    bad = 0
    for st in a.states:
        blob = blob_of(st)
        if ovl:                                     # cartridge RAM: Host.write can't reach it
            if blob[:7] == b'RASTATE': blob = state_patch.load_blob(st)   # the core's own state inside
            blob = state_patch.patch(blob, ovl)
        ka, kb = ([], []) if a.show else (None, None)
        la, fa, _ = play(h, blob, orig, orig, a.base, a.frames, a.auto, ka)
        lb, fb, left = play(h, blob, hyb, orig, a.base, a.frames, a.auto, kb)
        ca, cb = changes(la), changes(lb)
        same_frames = sum(x == y for x, y in zip(la, lb))
        drift = next((f for f, (x, y) in enumerate(zip(fa, fb)) if x != y), None)
        ok = ca == cb
        lag = None if ok else timing_lag(la, lb)
        bad += not ok and lag is None
        k = next((i for i, (x, y) in enumerate(zip(ca, cb)) if x != y), min(len(ca), len(cb)))
        verdict = 'identical' if ok else (f'identical apart from timing (frames {lag}: one run shows the other\'s state '
                                          f'of a frame or two before or after)' if lag is not None else 'DIFFERS')
        print(f'{os.path.basename(st)}: logic {verdict} ({len(ca)} states in order'
              + ('' if ok else f'; first difference at change {k} of {len(ca)}/{len(cb)}') + f'; equal on '
              f'{same_frames}/{a.frames} frames); all RAM ' + ('identical' if drift is None else f'drifts from frame {drift}')
              + (f'; saved inside, so left original: {" ".join(f"{x:08X}" for x in left)}' if left else ''), flush=True)
        if a.show and not ok:
            addrs = [x for lo, n in LOGIC for x in range(lo, lo + n)]
            for f in [f for f in range(min(len(la), len(lb))) if la[f] != lb[f]][:5]:
                d = [(addrs[i], ka[f][i], kb[f][i]) for i in range(len(ka[f])) if ka[f][i] != kb[f][i]]
                print(f'    frame {f}: {len(d)} bytes (address original/hybrid): '
                      + ' '.join(f'{x:08X} {u:02X}/{v:02X}' for x, u, v in d[:16]), flush=True)
    print(f'{len(a.states)} states, {bad} with different logic')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
