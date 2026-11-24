"""The pad code B + X + Z in Gabriel's room (X1DREAM's task, lib_xdisc.c sc_dream_0605E3D8's copy) read on pad 1 with
OPT_DEBUG_PAD1 (the Tweak Retail debug mode; the user, 23 Nov 2026).

    python -I emu/debug_pad1_test.py CUE STATE FILE_OFF.BIN FILE_ON.BIN OUT_DIR

CUE: the original S3 disc (GS-9203_V1.001.cue); STATE: Work/runs/scenes/sc1_load.state (X1DREAM loaded, real play to the
file load); FILE_OFF / FILE_ON: the scene file built without and with -DOPT_DEBUG_PAD1=1 (tools/decomp/scenes.py build,
packed). Each case: the state loaded, the scene file written at 0x0605E000 (the hybrid, as funcdiff does), the "Secret File"
flag 0x06023A10 left clear (the original registers the task only when it is set; with OPT_DEBUG_PAD1 it does not need it), then 120 frames with the code held on one pad, then the debug byte 0x06023A1E, the load
display 0x06023AC2 and (by the sound command's trace) nothing else are read. Saturn B + X + Z is the RetroPad's A + Y + L
(ENGINE_NOTES, the Beetle button map). Cases: pad 1 with the off file (must not set the byte: the original), pad 1 with the
on file (must set it), pad 2 with the off file (flag clear: the task is not registered, must not set it) and with the on file (still sets it), no
buttons with the on file (must not set it). Exit status 0 when all five are as said."""
import os, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from libretro_host import Host, PAD, POKE_CORE

DEBUG, LOAD_DISPLAY, SECRET = 0x06023A1E, 0x06023AC2, 0x06023A10
CODE = {PAD['A'], PAD['Y'], PAD['L']}


def case(cue, state, blob, pad, out, name):
    h = Host(core=POKE_CORE, saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
    h.load_game(cue)
    h.load_state(state)
    h.write(0x0605E000, blob)
    was = h.read(SECRET, 1)[0]
    h.write(SECRET, bytes(1))       # as on a save list without the Secret File (the state's own value is printed)
    print('  state flag 0x06023A10 was', was, flush=True)
    h.write(DEBUG, bytes(1)); h.write(LOAD_DISPLAY, bytes(1))      # the state is from a debug-on session: debug mode off, as on a retail start
    h.run(30)
    before = (h.read(DEBUG, 1)[0], h.read(LOAD_DISPLAY, 1)[0])
    if pad == 1: h.buttons = set(CODE)
    elif pad == 2: h.buttons2 = set(CODE)
    h.run(120)
    after = (h.read(DEBUG, 1)[0], h.read(LOAD_DISPLAY, 1)[0])
    h.screenshot(os.path.join(out, name + '.png'))
    h.close()
    return before, after


def main():
    cue, state, off, on, out = sys.argv[1:6]
    os.makedirs(out, exist_ok=True)
    boff, bon = open(off, 'rb').read(), open(on, 'rb').read()
    cases = [('pad1_off', boff, 1, 0), ('pad1_on', bon, 1, 1), ('pad2_off', boff, 2, 0), ('pad2_on', bon, 2, 1), ('none_on', bon, 0, 0)]
    bad, lines = 0, []
    for name, blob, pad, want in cases:
        before, after = case(cue, state, blob, pad, out, name)
        ok = before == (0, 0) and after[0] == want and after[1] == want
        bad += not ok
        lines.append(f'{name}: byte {before[0]} -> {after[0]}, load display {before[1]} -> {after[1]} (want {want}): {"ok" if ok else "FAIL"}')
        print(lines[-1], flush=True)
    open(os.path.join(out, 'debug_pad1.txt'), 'w').write('\n'.join(lines) + '\n')
    sys.exit(1 if bad else 0)


main()
