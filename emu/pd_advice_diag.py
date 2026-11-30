"""Diagnosis: from OUT/battle.state (written by pd_picker_play.py --final after the battle's intro) try the map menu
(A on a cell, shots every 20 frames) so the Advice navigation can be fixed.
    python -I emu/pd_advice_diag.py IMAGE.cue STATE OUT [seq ...]   (seq: e.g. A or RIGHT,A)"""
import os, sys, glob
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from libretro_host import Host, PAD, POKE_CORE
img, st, out = sys.argv[1:4]
os.makedirs(out, exist_ok=True)
if os.path.isdir(img): img = sorted(glob.glob(os.path.join(img, '*.cue')))[0]
h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'None'}); h.load_game(img)
h.load_state(open(st, 'rb').read()); h.run(2)
n = 0
def run(k, b=()):
    h.buttons = {PAD[x] for x in b}; h.run(k); h.buttons = set()
def shot(t):
    global n
    h.screenshot(os.path.join(out, f'{n:02d}_{t}.png')); n += 1
shot('start')
for step in sys.argv[4:]:
    for b in step.split(','):
        run(4, (b,)); run(10)
    for k in range(int(os.environ.get('DIAG_SHOTS', '4'))):
        run(int(os.environ.get('DIAG_EVERY', '25'))); shot(f'{step}_{k}')
