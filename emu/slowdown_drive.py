"""Play a battle state forward with the confirm button tapped, saving states and screenshots on the way (15 Nov 2026,
the slowdown measurement's way to reach a battle that is under way: emu/slowdown_probe.py then measures from the states).

    python -I emu/slowdown_drive.py IMAGE.cue STATE OUT_PREFIX FRAMES [--every 1500] [--ai] [--tap B] [--period 20]
                                    [--cart "Extended RAM (4MB)"]

Each V-blank the confirm button (B, held 3 of every PERIOD V-blanks) is tapped, as emu/autobattle.py does: the game's
own battle code runs (dialogue goes on, a unit's turn takes confirm, confirm to attack), nothing is written to the
game's memory unless --ai is given (then, every 30 V-blanks, each character on the field gets the AI flag, record
+0x96, as emu/bootstep.py --auto). OUT_PREFIX_<n>.state and .png are written every EVERY V-blanks. The profile core
(emu/slowdown_probe.py PROF_CORE) is used with its profiling off, so this runs at the speed of the plain core.
"""
import sys, os, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD
from slowdown_probe import PROF_CORE, GAME_FRAME, VBLANK_CNT

ap = argparse.ArgumentParser()
ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out'); ap.add_argument('frames', type=int)
ap.add_argument('--ai', action='store_true'); ap.add_argument('--every', type=int, default=1500)
ap.add_argument('--tap', default='B'); ap.add_argument('--period', type=int, default=20)
ap.add_argument('--cart', default='Extended RAM (4MB)')
a = ap.parse_args()
h = Host(core=PROF_CORE, options={'beetle_saturn_cart': a.cart})
h.load_game(a.cue); h.load_state(a.state)
for f in range(a.frames):
    h.buttons = {PAD[a.tap]} if f % a.period in range(10, 13) else set()
    if a.ai and f % 30 == 0:
        for cid in range(60):
            r = 0x06033BE0 + 0xB0 * cid
            if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                h.write(r + 0x96, b'\x01')
    h.run(1)
    if f % 600 == 0:
        print(f, 'game frame', h.r32(GAME_FRAME), 'V-blank', h.r32(VBLANK_CNT), flush=True)
    if f % a.every == a.every - 1:
        h.save_state(f'{a.out}_{f + 1}.state'); h.screenshot(f'{a.out}_{f + 1}.png')
h.close()
