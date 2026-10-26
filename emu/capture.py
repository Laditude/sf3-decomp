"""Real arguments of chosen functions during play, for emu/funcdiff.py: the tracing core records r4..r7 and the
return address at each watched function's first instruction; the state at the start of each frame with a call is kept.

    python -I emu/capture.py OUT_DIR CUE STATE ADDR[,ADDR...] [--frames 3000] [--cart "Extended RAM (4MB)"] [--auto]
                             [--max 200]

OUT_DIR/captures.json: [{pc, args: [r4..r7], pr, frame, state}] (at most --max per function), the states as
OUT_DIR/f<frame>.state. --auto: the AI flag on the player's units and confirm taps, as emu/lockstep.py.
"""
import os, sys, json, argparse, ctypes as C
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD
from sf3trace import blob_of

CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('addrs')
    ap.add_argument('--frames', type=int, default=3000); ap.add_argument('--cart', default='Extended RAM (4MB)')
    ap.add_argument('--auto', action='store_true'); ap.add_argument('--max', type=int, default=200)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    watch = [int(x, 16) for x in a.addrs.split(',')]
    h = Host(core=CORE, options={'beetle_saturn_cart': a.cart})
    L = h.lib; L.retro_sf3trace_captures.restype = C.c_size_t
    h.load_game(a.cue); h.load_state(blob_of(a.state))
    for w in watch: L.retro_sf3trace_watch(w, 1)
    L.retro_sf3trace_set(4)
    caps, per = [], {w: 0 for w in watch}
    for f in range(a.frames):
        start = h.state_bytes()
        h.buttons = {PAD['B']} if a.auto and f % 20 in range(10, 13) else set()
        if a.auto and f % 30 == 0:
            for cid in range(60):
                r = 0x06033BE0 + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'\x01')
        h.run(1)
        n = L.retro_sf3trace_captures(None, 0, 0)
        if not n: continue
        buf = (C.c_uint32 * (6 * n))(); L.retro_sf3trace_captures(buf, n, 1)
        kept = False
        for i in range(n):
            pc, r4, r5, r6, r7, pr = buf[6 * i:6 * i + 6]; pc &= 0x1FFFFFFF
            if per.get(pc, a.max) >= a.max: continue
            per[pc] += 1; kept = True
            caps.append(dict(pc=f'{pc:08X}', args=[r4, r5, r6, r7], pr=f'{pr:08X}', frame=f, state=f'f{f}.state'))
        if kept:
            open(os.path.join(a.out, f'f{f}.state'), 'wb').write(start)
        if all(v >= a.max for v in per.values()): break
    L.retro_sf3trace_set(0)
    json.dump(caps, open(os.path.join(a.out, 'captures.json'), 'w', encoding='utf-8'), indent=0)
    print(f'{len(caps)} calls captured: ' + ', '.join(f'{w:08X} x{per[w]}' for w in watch))


if __name__ == '__main__':
    main()
