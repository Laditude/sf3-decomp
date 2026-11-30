"""Combats from a battle state (15-30 Nov 2026 combat1): units AI-led, confirm tapped, scene changes logged; LT_SNAP=frame:name,... dumps work RAM, LT_POKE=addr=hex,... writes after the load.
Run under the CD-log wrapper (Work/tmp/load1/run/wrap.py OUT.jsonl combat_probe.py CUE STATE OUT_DIR [--frames N] [--kind s3|orig] [--cart none|4mb]); a user's RetroArch state needs --cart 4mb (the states were saved with the 4 MB cartridge; none: unserialize failed).
"""
import os, sys, struct, argparse, tempfile
SF = os.environ.get('LT_SF', os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, SF)
from libretro_host import Host, POKE_CORE, PAD
import banks_s1test as T
ap = argparse.ArgumentParser()
ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
ap.add_argument('--frames', type=int, default=6000); ap.add_argument('--kind', default='s3'); ap.add_argument('--cart', default='none')
a = ap.parse_args(); os.makedirs(a.out, exist_ok=True)
log = open(os.path.join(a.out, 'comb.log'), 'w', encoding='utf-8')
def say(t): log.write(t + '\n'); log.flush(); print(t, flush=True)
if a.kind == 'orig': GSP, CHARS, NC = 0x06028854, 0x06032030, 4
else: GSP, CHARS, NC = 0x0602A054, 0x06033BE0, 60
h = Host(core=POKE_CORE, options={'beetle_saturn_cart': T.CARTS[a.cart]}, saves=tempfile.mkdtemp(prefix='bram_'))
h.load_game(a.cue); h.load_state(open(a.state, 'rb').read())
POKES = [x.split('=') for x in os.environ.get('LT_POKE', '').split(',') if x]
for ad, v in POKES: h.write(int(ad, 0), bytes.fromhex(v))
fc = lambda: getattr(h, '_cd_f', None)
last = None
SNAP = {int(x.split(':')[0]): x.split(':')[1] for x in os.environ.get('LT_SNAP', '').split(',') if x}
for f in range(a.frames):
    if fc() in SNAP:
        open(os.path.join(a.out, 'ram_%s.bin' % SNAP[fc()]), 'wb').write(h.read(0x00200000, 0x100000)); open(os.path.join(a.out, 'hwr_%s.bin' % SNAP[fc()]), 'wb').write(h.read(0x06000000, 0x100000))
    gs = h.r32(GSP)
    sc = (h.r16(gs + 0x10), h.r16(gs + 0x12)) if 0x06000000 <= gs < 0x06100000 else None
    if sc != last: say(f'wrap frame {fc()} (play {f}): scene {sc}'); last = sc
    b = {PAD['B']} if f % 20 in range(10, 13) else set()
    if f % 60 == 0 and sc:
        for i in range(NC):
            r = CHARS + 0xB0 * i
            if a.kind == 'orig':
                if h.read(r, 1)[0] and h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0: h.write(r + 0x96, b'\x01')
            elif h.read(r, 1)[0] and h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0: h.write(r + 0x96, b'\x01')
    h.buttons = b; h.run(1)
say('done')
