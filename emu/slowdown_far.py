"""A battle state with the camera on its far mode (15 Nov 2026, the slowdown measurement of S1's waterfall battle with Garzel).

    python -I emu/slowdown_far.py IMAGE.cue STATE OUT.state

The Y button steps the battle camera's mode GS +0x11E through 0 (distance -512), 1 (-384) and 2 (-768, the far one: X005
x005_camera_mode): Y is tapped until the mode is 2, then 120 V-blanks run for the camera to ease out, and OUT.state and
OUT.png are written. emu/slowdown_probe.py run then measures from it (--spin turns the camera on top of the zoom).
"""
import sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD
from slowdown_probe import PROF_CORE

cue, src, dst = sys.argv[1:4]
h = Host(core=PROF_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
h.load_game(cue); h.load_state(src)
gs = h.r32(0x0602A054)                      # the game state: +0x11E the camera mode, +0x10A the mode button's mask (Y, 0x40)
h.run(40)
for _ in range(6):
    if h.read(gs + 0x11E, 1)[0] == 2: break
    h.buttons = {PAD['Y']}; h.run(15); h.buttons = set(); h.run(30)
h.run(120)
print('camera mode', h.read(gs + 0x11E, 1)[0])
h.save_state(dst); h.screenshot(os.path.splitext(dst)[0] + '.png')
h.close()
