"""Battle Scenes off (SF3X build 85, patches/sf3x/src/cart/skip.c): each action's outcome must be the same with and
without its combat scene.

    python -I emu/skip_test.py IMAGE BUILD STATE... [--frames 3000] [--scenes 6] [--battle 6000] [--shots DIR]

IMAGE: the test image prefix (IMAGE.cue, "IMAGE (Track 1).bin"); BUILD: its SF3X build folder (Work/build/sf3x),
installed into each state with emu/state_patch.upgrade. Battles play AI vs AI (the AI flag on the force's units,
confirm tapped every 20 frames, as emu/lockstep.py --auto).

Per action: the state is played with the scenes on (game state +0xFD = 1) and the start of every frame in which X007
calls the combat scene (0x0605A9AC) is kept, up to --scenes of them. Each is then played twice to the call's return
(0x0605A9B0): with the scene, and with +0xFD = 0 (skipped). The game-logic memory when the call returns (character
and monster records, the game state but its +0xFD, the flags) must be equal: the scene only shows what X013 decided,
and skip.c does what the scene's handlers do to the game. The random number generator isn't compared (the scene draws
from it for its effects), so the battle goes differently afterwards; for the same reason a level-up's random stat gains
may differ (reported as such when only the stats of a unit that reached the same new level in both runs differ).

Whole battle (--battle N): N frames with the scenes off from each state: it must not fault (1ST's error loops) and
turns must go on (no stretch of more than STALL frames without a turn starting) until the battle's scene changes. The owner's
plain battle-1 state 9 stayed black after the first skipped action until X007's read-ahead was left out (cart/skip.c
x007_scene_prep), and after the fourth until the skip ended as the scene does, with 1ST's load queue flushed: the
per-action check can't see either, as both hang on a later disc read.
"""
import os, sys, argparse, ctypes as C
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD
from state_patch import load_blob, upgrade

CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'
CALL, RET = 0x0605A9AC, 0x0605A9B0          # X007: the combat scene's call and its return
LOGIC = [('char', 0x06033BE0, 60 * 0xB0), ('mon', 0x060312A0, 60 * 0xB0), ('gs', 0x06030C50, 0x350),
         ('flags', 0x06030FA0, 0x200)]
SKIP_BYTE = 0x06030C50 + 0xFD               # game state +0xFD: Battle Scenes (1 On, 0 Off)
TURN = 0x06080F20                           # X013 export 4: a unit's turn starts (statuses, regeneration)
STALL = 2500                                # frames without a turn starting: the battle is stuck (one takes < 1200)


def where(name, off):
    if name == 'char': return f'character {off // 0xB0} +0x{off % 0xB0:02X}'
    if name == 'mon': return f'unit 0x{0x80 + off // 0xB0:02X} +0x{off % 0xB0:02X}'
    return f'{name} +0x{off:X}'


class Run:
    def __init__(self, cue):
        self.h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
        self.h.load_game(cue)
        self.L = self.h.lib; self.L.retro_sf3trace_captures.restype = C.c_size_t
        for w in (CALL, RET, TURN): self.L.retro_sf3trace_watch(w, 1)
        self.faults = set()                 # the image's own error handlers' entries (1 Dec 2026: from its vector table, set when a state is loaded)
        self.L.retro_sf3trace_set(4)

    def start(self, blob, scenes_on):
        self.h.load_state(blob)
        import crash_handlers
        for lo, _ in crash_handlers.fault_ranges(self.h.read):
            if lo not in self.faults: self.faults.add(lo); self.L.retro_sf3trace_watch(lo, 1)     # (a fault ends in one of them)
        self.h.write(SKIP_BYTE, bytes([1 if scenes_on else 0]))
        self.L.retro_sf3trace_captures(None, 0, 1)        # drop old captures
        self.f = 0

    def step(self):
        """one frame AI vs AI; the watched addresses it passed"""
        h = self.h
        h.buttons = {PAD['B']} if self.f % 20 in range(10, 13) else set()
        if self.f % 30 == 0:
            for cid in range(60):
                r = 0x06033BE0 + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'\x01')
        h.run(1); self.f += 1
        n = self.L.retro_sf3trace_captures(None, 0, 0)
        if not n: return []
        buf = (C.c_uint32 * (6 * n))(); self.L.retro_sf3trace_captures(buf, n, 1)
        return [(buf[6 * i] & 0x1FFFFFFF, buf[6 * i + 1], buf[6 * i + 2]) for i in range(n)]

    def logic(self):
        out = {n: bytearray(self.h.read(a, s)) for n, a, s in LOGIC}
        out['gs'][0xFD] = 0
        return out


def to_return(r, blob, scenes_on, limit):
    r.start(blob, scenes_on)
    for _ in range(limit):
        if any(pc == RET for pc, _, _ in r.step()): return r.logic(), r.f
    return None, r.f


GAINS = set(range(0x10, 0x13)) | set(range(0x14, 0x19)) | set(range(0x82, 0x8A))   # max HP/MP, AT..luck, current ones


def level_up_gains(before, la, lb, diff):
    """the differences that are a level-up's random stat gains: the unit's level (+0x13) went up to the same level in
    both runs and only its stats differ (the scene draws random numbers for its effects before the level-up)"""
    out = []
    for n, i, x, y in diff:
        if n not in ('char', 'mon') or i % 0xB0 not in GAINS: return None
        lv = i - i % 0xB0 + 0x13
        if not (la[n][lv] == lb[n][lv] != before[n][lv]): return None
        out.append(where(n, i - i % 0xB0).split(' +')[0])
    return sorted(set(out))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('build'); ap.add_argument('states', nargs='+')
    ap.add_argument('--frames', type=int, default=3000); ap.add_argument('--scenes', type=int, default=6)
    ap.add_argument('--battle', type=int, default=0)
    a = ap.parse_args()
    r = Run(a.image + '.cue')
    bad = total = 0
    for st in a.states:
        blob = upgrade(load_blob(st), a.build, image=a.image + ' (Track 1).bin', verbose=False)
        # the scene starts, from a play with the scenes on
        r.start(blob, True); starts = []
        for _ in range(a.frames):
            pre = r.h.state_bytes()
            hits = r.step()
            if any(pc == CALL for pc, _, _ in hits): starts.append((r.f - 1, pre))
            if len(starts) >= a.scenes: break
        print(f'{os.path.basename(st)}: {len(starts)} combat scenes in {r.f} frames', flush=True)
        for k, (f0, pre) in enumerate(starts):
            r.start(pre, True); before = r.logic()
            la, fa = to_return(r, pre, True, 3000)
            lb, fb = to_return(r, pre, False, 3000)
            total += 1
            if la is None or lb is None:
                bad += 1; print(f'    scene {k} (frame {f0}): no return (scene {fa}, skipped {fb} frames)', flush=True); continue
            diff = [(n, i, la[n][i], lb[n][i]) for n, _, s in LOGIC for i in range(s) if la[n][i] != lb[n][i]]
            gains = level_up_gains(before, la, lb, diff) if diff else None
            print(f'    scene {k} (frame {f0}): returned after {fa} frames with the scene, {fb} skipped: '
                  + ('same' if not diff else f'same apart from the random gains of the level-up of {", ".join(gains)} '
                     f'({len(diff)} bytes)' if gains else f'{len(diff)} bytes differ'), flush=True)
            if diff and not gains:
                bad += 1
                for n, i, x, y in diff[:12]: print(f'        {where(n, i)}: scene {x:02X}, skipped {y:02X}')
        if a.battle:
            r.start(blob, False); calls, units, fault, last, gap, ended = 0, set(), None, 0, 0, None
            scene = r.h.r16(0x06030C50 + 0x10)
            for _ in range(a.battle):
                hits = r.step()
                now = r.h.r16(0x06030C50 + 0x10)
                if not calls: scene = now                                   # (a state before the battle: its scene)
                elif now != scene: ended = r.f; break                       # the battle is over (the next scene)
                for pc, r4, _ in hits:
                    if pc == CALL: calls += 1; units.add(r.h.read(0x06087E84, 4))
                    if pc == TURN: gap = max(gap, r.f - last); last = r.f
                    if pc in r.faults and fault is None: fault = r.f
                if fault is not None: break
            gap = max(gap, r.f - last) if ended is None else gap
            stalled = gap > STALL
            bad += fault is not None or stalled
            print(f'    battle with the scenes off: {r.f} frames, {calls} actions skipped by {len(units)} units, '
                  f'longest stretch without a turn starting {gap} frames, scene {r.h.r16(0x06030C50 + 0x10)}'
                  + (f', the battle over at frame {ended}' if ended is not None else '')
                  + (f', FAULT at frame {fault}' if fault is not None else '') + (', STALLED' if stalled else ''),
                  flush=True)
    print(f'{total} scenes, {bad} with a difference')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
