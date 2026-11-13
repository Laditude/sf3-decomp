"""Frames of an effect block playing, from a captured effect-test fire state (emu/effect_capture.py's
cap/E<nn>/s<spell>l<level>_f148.state.gz), with a chosen block image written over the code in RAM. One PNG per
vblank (60 a second); the game updates an effect every 2 vblanks, so every 2nd frame is a 30 fps clip.

    python -I emu/effect_clip.py STATE BLOCK.BIN OUT_DIR [--base 06048D00] [--frames 1500] [--orig ORIGINAL.BIN]
                                 [--no-end-stop]

The module is installed as lockstep.install does and written back when the game reloads the original there.
Stops 40 frames after the effect's end call (0x06048D18) or at --frames. OUT_DIR/log.txt lists the effect's
start and end calls (frame, r4), OUT_DIR/f<NNNN>.png the frames (0 = the state's own frame).
"""
import os, sys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ctypes as C
from libretro_host import Host, POKE_CORE, PAD
from sf3trace import blob_of
import lockstep
from PIL import Image


def grab(h):
    data, w, hh, pitch = h.frame
    if h.pixfmt == 1:
        im = Image.frombuffer('RGBX', (w, hh), data, 'raw', 'BGRX', pitch, 1).convert('RGB')
    else:
        raise RuntimeError('pixel format %d' % h.pixfmt)
    return im


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('state'); ap.add_argument('block'); ap.add_argument('out')
    ap.add_argument('--cue', default='P:/Projects/Modding - SF3 Project/SF3Sync/GS-9203_V1.001.cue')
    ap.add_argument('--base', default='06048D00'); ap.add_argument('--frames', type=int, default=2300)
    ap.add_argument('--orig', default='P:/Projects/Modding - SF3 Project/Work/S3/effect/E23.BIN')
    ap.add_argument('--tail', type=int, default=230)
    ap.add_argument('--stage', default='0604E3A0:10:20', help='ADDR:VALUE:DELAY: the effect test is opened again (Saturn A, as '
                    'effect_capture does to end an effect) DELAY frames after the 32-bit word at ADDR first equals VALUE '
                    '(Thor: the stage 10, which a battle ends by the script going on); empty: never')
    a = ap.parse_args()
    base = int(a.base, 16)
    orig = open(a.orig, 'rb').read(); module = open(a.block, 'rb').read()
    os.makedirs(a.out, exist_ok=True)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    h.load_game(a.cue)
    h.load_state(blob_of(a.state))
    if module != orig: lockstep.install(h, base, module, orig)
    L = h.lib
    L.retro_sf3trace_captures_ex.restype = C.c_size_t
    L.retro_sf3trace_reset()
    watch = {0x06048D00: 'start', 0x06048D18: 'end'}
    for w in watch: L.retro_sf3trace_watch(w, 1)
    L.retro_sf3trace_captures_ex(None, 0, 1)
    L.retro_sf3trace_set(4)
    log = open(os.path.join(a.out, 'log.txt'), 'w')
    grab(h) if h.frame else None
    ended = None
    stage = [int(x, 16 if i == 0 else 10) for i, x in enumerate(a.stage.split(':'))] if a.stage else None
    reach = press = None
    for f in range(a.frames):
        if press is not None:                      # Saturn A (PAD B): the effect test opens and ends the effect; Saturn B closes it
            k = f - press
            h.buttons = {PAD['B']} if 0 <= k < 20 else {PAD['A']} if 80 <= k < 86 else set()
        h.run(1)
        if stage and reach is None and h.r32(stage[0]) == stage[1]:
            reach = f + 1; press = reach + stage[2]
            log.write('frame %d stage word reaches %d; the end is asked for at frame %d\n' % (reach, stage[1], press + 1))
        n = L.retro_sf3trace_captures_ex(None, 0, 0)
        if n:
            buf = (C.c_uint32 * (14 * n))(); L.retro_sf3trace_captures_ex(buf, n, 1)
            for i in range(n):
                pc = buf[14 * i] & 0x1FFFFFFF
                if pc in watch:
                    log.write('frame %d %s r4=%08X\n' % (f + 1, watch[pc], buf[14 * i + 1])); log.flush()
                    if watch[pc] == 'end' and ended is None: ended = f
        if module != orig and h.read(base, len(orig)) == orig: h.write(base, module)
        grab(h).save(os.path.join(a.out, 'f%04d.png' % (f + 1)))
        if ended is not None and f >= ended + a.tail: break
    log.write('# %d frames\n' % (f + 1)); log.close()
    L.retro_sf3trace_set(0); L.retro_sf3trace_reset()
    h.close()
    print(open(os.path.join(a.out, 'log.txt')).read())


if __name__ == '__main__':
    main()
