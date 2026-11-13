"""Quick check (builder, for development): boot an image headless in the project's own Beetle host (emu/libretro_host.py,
the core and BIOS under Toolchain/libretro) and see whether it reaches the title screen.

    python -I tools/builder/boot_check.py IMAGE.cue [--frames 3600] [--debug-byte]

Start is tapped every 120 frames from frame 900, as emu/bootstep.py --title does. The title is scene 0, entry 1 (X1OPMOV);
the check passes when the game state's scene number gets there or further on. With --debug-byte it also reports whether
the debug byte (0x06023A1E) is on. Prints one line: PASS or FAIL, and why. Exit code 0 on pass.
"""
import os, sys, argparse, tempfile, shutil

REPO = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.path.insert(0, os.path.join(REPO, 'emu'))
GS_PTR, DEBUG_BYTE = 0x0602A054, 0x06023A1E


def check(cue, frames=3600, saves=None):
    """-> {passed, message, scene, entry, debug, frames}"""
    from libretro_host import Host, PAD
    d = saves or tempfile.mkdtemp(prefix='sf3boot')
    h = Host(saves=d)
    try:
        h.load_game(cue)
        title = None
        for f in range(frames):
            h.buttons = {PAD['START']} if f > 900 and f % 120 in range(60, 64) else set()
            h.run(1)
            if f > 300 and f % 30 == 0:
                gs = h.r32(GS_PTR)
                if 0x06000000 <= gs < 0x06100000:
                    scene, entry = h.r16(gs + 0x10), h.r16(gs + 0x12)
                    if scene == 0 and entry == 1 and title is None: title = f
                    if title is not None and f - title >= 60:
                        return {'passed': True, 'scene': scene, 'entry': entry, 'frames': f, 'debug': h.read(DEBUG_BYTE, 1)[0],
                                'message': f'Reached the title screen after about {f} frames.'}
                    if (scene, entry) not in ((0, 0), (0, 1)) and f > 600:
                        return {'passed': True, 'scene': scene, 'entry': entry, 'frames': f, 'debug': h.read(DEBUG_BYTE, 1)[0],
                                'message': f'Got past the title (scene {scene}) after about {f} frames.'}
        gs = h.r32(GS_PTR)
        sc = (h.r16(gs + 0x10), h.r16(gs + 0x12)) if 0x06000000 <= gs < 0x06100000 else (None, None)
        return {'passed': False, 'scene': sc[0], 'entry': sc[1], 'frames': frames, 'debug': h.read(DEBUG_BYTE, 1)[0],
                'message': f'Did not reach the title screen in {frames} frames (stopped in scene {sc[0]}, entry {sc[1]}).'}
    finally:
        try: h.close()
        except Exception: pass
        if not saves: shutil.rmtree(d, ignore_errors=True)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('--frames', type=int, default=3600); ap.add_argument('--debug-byte', action='store_true')
    a = ap.parse_args()
    try: r = check(a.cue, a.frames)
    except Exception as e: r = {'passed': False, 'message': f'The check could not run: {e}'}
    print(('PASS: ' if r['passed'] else 'FAIL: ') + r['message'] + (f' Debug byte {r.get("debug")}.' if a.debug_byte and 'debug' in r else ''))
    sys.exit(0 if r['passed'] else 1)


if __name__ == '__main__':
    main()
