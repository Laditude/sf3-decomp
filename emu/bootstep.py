"""Boot lockstep: a module resident from boot tested from power-on, the original disc image against a copy with the
hybrid module written in (tools/disc/quick_patch.py). X002's main loop (export 0) is on the stack in every saved
state, so emu/lockstep.py leaves it original there; booting runs it from its start.

    python -I emu/bootstep.py ORIGINAL.cue HYBRID_IMAGE.cue [--ovl HYBRID.BIN] [--frames 6000] [--auto] [--show]
    python -I emu/bootstep.py IMAGE.cue --save FRAME OUT.state [--auto]      (a state from power-on, for captures)
    --title: Start tapped every 120 frames from frame 900 as well (emu/story_run.py's boot input), through the title
    into Gabriel's room, X032's file menu (Begin on an empty backup RAM) and the name entry (B types, Start: Done)
    --saves DIR: the backup RAM from DIR (IMAGE.bkr, named as the image), each run on its own copy; else an empty one
    --quiet N: no input in the first N frames (the original Japanese discs: 600, else the JP BIOS opens its CD player)
    The taps (--title's Start, --auto's B) are counted in game frames (9 Nov 2026), lockstep.py --monkey's clock: 1ST's
    game-frame counter, and where it stands for 8 V-blanks one every 2 (by V-blank, code of another speed meets the
    menus on other frames); --vblank-input counts V-blanks as before. The verdict has lockstep.behind() too: the
    hybrid falling behind and staying behind is a difference.

Each image boots in its own process (one core per process) with the same input. --ovl writes the hybrid's overflow
code (HYBRID.BIN.ovl, tools/decomp/hybrid.py) into cartridge RAM after the first frame, in both runs as lockstep.py
does, and checks at the end that it is still there. --auto as lockstep.py's: confirm tapped every 20 frames (through
the logos, title and menus), characters on the battlefield given the AI flag. Verdict as lockstep.py's: the
sequences of game-logic states must be identical, or identical apart from timing.
"""
import os, sys, hashlib, argparse, subprocess, tempfile, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD
from lockstep import LOGIC, RNG_SEED, GAME_FRAME, changes, timing_lag, speed_only, behind, ahead_words
import json
from funcdiff import overflow
import state_patch

CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_poke_libretro.dll'   # Host.write through the CPUs' caches


def one(cue, out, frames, auto, ovl_from, cart, show, save=None, freeze=None, title=False, saves=None, vblank=False,
        quiet=0):
    """one image from power-on: the per-frame logic hashes to OUT, each logic byte's sequence of values to OUT.traj
    (lockstep.speed_only), with --show the logic bytes to OUT.mem; save (frame, path): the state before that frame to
    path, then stop; freeze: from that frame on the random seed is written back after every frame (lockstep.py
    --freeze-rng; not from power-on, where the BIOS and the game's boot seed it)"""
    h = Host(core=CORE, options={'beetle_saturn_cart': cart}, saves=saves or tempfile.mkdtemp())
    h.load_game(cue)
    ovl = overflow(ovl_from) if ovl_from else []
    hashes, mem_out = [], open(out + '.mem', 'wb') if show else None
    traj, prev, seed = None, None, None
    g, raw, stall = 0, None, 0                   # game frames so far (lockstep.py --monkey's clock)
    for f in range(frames):
        if save and f == save[0]:
            h.save_state(save[1]); return
        if f == 1 and ovl:
            h.load_state(state_patch.patch(h.state_bytes(), ovl))
        t = f if vblank else g
        h.buttons = {PAD['B']} if auto and t % 20 in range(10, 13) else set()
        if title and t > 900 and t % 120 in range(60, 64): h.buttons = h.buttons | {PAD['START']}
        if f < quiet: h.buttons = set()
        if auto and f % 30 == 0:
            for cid in range(60):
                r = 0x06033BE0 + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        if freeze is not None and f == freeze: seed = h.read(RNG_SEED, 4)
        h.run(1)
        if seed: h.write(RNG_SEED, seed)
        cur = h.r32(GAME_FRAME)                  # the clock: 1ST's game-frame counter; a jump (boot, a reset) counts
        d = 0 if raw is None else (cur - raw) & 0xFFFFFFFF   # one; 8 V-blanks without one, then one every 2
        raw = cur
        g += d if d <= 8 else 1
        stall = 0 if d else stall + 1
        if stall >= 8 and stall % 2 == 0: g += 1
        mem = b''.join(h.read(a, n) for a, n in LOGIC)
        hashes.append(hashlib.sha1(mem).hexdigest())
        if mem_out: mem_out.write(mem)
        if traj is None: traj = [[v] for v in mem]
        elif mem != prev:
            for i in range(len(mem)):
                if mem[i] != prev[i]: traj[i].append(mem[i])
        prev = mem
    lost = []
    if ovl:
        blob = h.state_bytes()
        lost = [f'{a:08X}' for a, d in ovl if state_patch.read(blob, a, len(d)) != d]
    with open(out, 'w') as f:
        f.write('\n'.join(hashes) + '\n')
        if lost: f.write('LOST ' + ' '.join(lost) + '\n')
    if traj is not None:
        json.dump(traj, open(out + '.traj', 'w'))


def copy_saves(src):
    """a new directory with src's files (the backup RAM a run boots with and may write); src None: empty"""
    d = tempfile.mkdtemp(prefix='bram_')
    for n in os.listdir(src) if src else []:
        shutil.copy(os.path.join(src, n), d)
    return d


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('original'); ap.add_argument('hybrid', nargs='?')
    ap.add_argument('--ovl'); ap.add_argument('--frames', type=int, default=6000)
    ap.add_argument('--auto', action='store_true'); ap.add_argument('--show', action='store_true')
    ap.add_argument('--cart', default='Extended RAM (4MB)'); ap.add_argument('--one')
    ap.add_argument('--save', nargs=2, metavar=('FRAME', 'OUT')); ap.add_argument('--freeze-rng', type=int, metavar='FRAME')
    ap.add_argument('--title', action='store_true'); ap.add_argument('--saves')
    ap.add_argument('--vblank-input', action='store_true', help='the taps by V-blank, as before 9 Nov 2026')
    ap.add_argument('--quiet', type=int, default=0, help='no input in the first N frames: the original Japanese discs '
                    'boot with the JP BIOS, whose intro opens its CD player on a press (600 is enough; 12 Nov 2026)')
    a = ap.parse_args()
    if a.save:
        one(a.original, None, int(a.save[0]) + 1, a.auto, a.ovl, a.cart, False, (int(a.save[0]), a.save[1]), None, a.title,
            copy_saves(a.saves), a.vblank_input, a.quiet)
        return
    if a.one:
        one(a.original, a.one, a.frames, a.auto, a.ovl, a.cart, a.show, None, a.freeze_rng, a.title, a.saves,
            a.vblank_input, a.quiet); return
    tmp = tempfile.mkdtemp()
    runs = []
    for k, cue in enumerate((a.original, a.hybrid)):
        out = os.path.join(tmp, f'run{k}.txt')
        cmd = [sys.executable, '-I', os.path.abspath(__file__), cue, '--one', out, '--frames', str(a.frames),
               '--cart', a.cart] + (['--auto'] if a.auto else []) + (['--show'] if a.show else [])               + (['--title'] if a.title else []) + (['--vblank-input'] if a.vblank_input else []) + ['--saves', copy_saves(a.saves)] + ['--quiet', str(a.quiet)] \
              + (['--ovl', a.ovl] if a.ovl else []) + (['--freeze-rng', str(a.freeze_rng)] if a.freeze_rng is not None else [])
        runs.append((subprocess.Popen(cmd), out))
    res = []
    for p, out in runs:
        if p.wait(): sys.exit(f'{out}: the run failed')
        lines = open(out).read().split()
        lost = lines[lines.index('LOST') + 1:] if 'LOST' in lines else []
        res.append(([x for x in lines if len(x) == 40], lost))
    (la, _), (lb, lost) = res
    ca, cb = changes(la), changes(lb)
    ok = ca == cb
    lag = None if ok else timing_lag(la, lb)
    ta, tb = (json.load(open(os.path.join(tmp, f'run{k}.txt.traj'))) for k in (0, 1))
    odd = None if ok or lag is not None else speed_only(ta, tb)
    stop = None if ok or lag is not None else behind(la, lb)   # the hybrid behind for good (9 Nov 2026; in frames, 11 Nov)
    far = None if ok or lag is not None else ahead_words(la, lb)
    moved = sum(x != y for x, y in zip(ta, tb))
    addrs = [x for lo, m in LOGIC for x in range(lo, lo + m)]
    same = sum(x == y for x, y in zip(la, lb))
    k = next((i for i, (x, y) in enumerate(zip(ca, cb)) if x != y), min(len(ca), len(cb)))
    verdict = ('identical' if ok else f'identical apart from timing (frames {lag})' if lag is not None else
               f'DIFFERS (the hybrid falls behind and stays behind: {stop})' if stop and not odd else
               f'the same values apart from speed ({moved} logic bytes change at other times; each one\'s sequence of '
               f'values is part of the other run\'s' + (f'; the hybrid far ahead: {far}' if far else '') + ')'
               if not odd else
               f'DIFFERS ({len(odd)} logic bytes take values the other run never does: '
               + ' '.join(f'{addrs[i]:08X} {bytes(x[:6]).hex()}/{bytes(y[:6]).hex()}' for i, x, y in odd[:6]) + ')')
    print(f'boot: logic {verdict} ({len(ca)} states in order' + ('' if ok else f'; first difference at change {k} of '
          f'{len(ca)}/{len(cb)}') + f'; equal on {same}/{a.frames} frames)'
          + (f'; overflow code overwritten at {" ".join(lost)}' if lost else ''), flush=True)
    if a.show and not ok:
        n = sum(n for _, n in LOGIC)
        ma, mb = (open(os.path.join(tmp, f'run{k}.txt.mem'), 'rb').read() for k in (0, 1))
        addrs = [x for lo, m in LOGIC for x in range(lo, lo + m)]
        for f in [f for f in range(min(len(la), len(lb))) if la[f] != lb[f]][:5]:
            fa, fb = ma[f * n:(f + 1) * n], mb[f * n:(f + 1) * n]
            d = [(addrs[i], fa[i], fb[i]) for i in range(n) if fa[i] != fb[i]]
            print(f'    frame {f}: {len(d)} bytes (address original/hybrid): '
                  + ' '.join(f'{x:08X} {u:02X}/{v:02X}' for x, u, v in d[:16]), flush=True)
    sys.exit(0 if ok or lag is not None or not (odd or stop) else 1)


if __name__ == '__main__':
    main()
