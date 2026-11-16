"""Quick check (builder, for development): boot an image headless in the project's own Beetle host (emu/libretro_host.py,
the core and BIOS under Toolchain/libretro) and see whether it reaches the title screen.

    python -I tools/builder/boot_check.py IMAGE.cue [--frames 3600] [--debug-byte] [--scene N]

Start is tapped every 120 frames from frame 900, as emu/bootstep.py --title does. The title is scene 0, entry 1 (X1OPMOV);
the check passes when the game state's scene number gets there or further on. With --debug-byte it also reports whether
the debug byte (0x06023A1E) is on. Prints one line: PASS or FAIL, and why. Exit code 0 on pass.

--scene N (16 Nov 2026; the Definitive Standalone: Premium Disc, docs/PD_STANDALONE.md 1f): pass only when the game state
reaches scene N and is still there 60 frames later, with no input at all (the PD boots 0.0 -> 14.4 -> 27.1, its Mode
Select, by itself; a tap there could open a mode). The PD Standalone's gate is --scene 27.

--cart none|4mb (16 Nov 2026): the emulated Saturn without or with the 4 MB RAM cartridge. Until then the check always
ran with the cartridge in (the host's default options), so an image that needs it passed as well as one that doesn't.
Default: what the image's build record says (`needs_cart`, written by the Definitive Standalone S1 / S2 recipe: false
when GFS's directory table is in work RAM-L); an image without that field (older records, the Scenario 3 recipes, which
never use the cartridge) keeps the cartridge in, as before.
"""
import os, sys, json, argparse, tempfile, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wording

REPO = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.path.insert(0, os.path.join(REPO, 'emu'))
GS_PTR, DEBUG_BYTE = 0x0602A054, 0x06023A1E
CARTS = {'none': 'None', '4mb': 'Extended RAM (4MB)'}      # Beetle's beetle_saturn_cart values (emu/banks_s1test.py's)
RECORD_EXT = '.sf3sync.json'                                # recipes.RECORD_EXT


def record_cart(cue):
    """'none' or '4mb' from the image's build record (its needs_cart); '4mb' when it doesn't say"""
    try: rec = json.load(open(os.path.splitext(cue)[0] + RECORD_EXT, encoding='utf-8'))
    except (OSError, ValueError): rec = {}
    return 'none' if rec.get('needs_cart') is False else '4mb'


def check(cue, frames=3600, saves=None, scene=None, cart=None):
    """-> {passed, message, scene, entry, debug, frames, cart}; scene: wait for that scene instead of the title (no input);
    cart: 'none' or '4mb' (None: the build record's, record_cart)"""
    from libretro_host import Host, PAD
    cart = cart or record_cart(cue)
    d = saves or tempfile.mkdtemp(prefix='sf3boot')
    h = Host(saves=d, options={'beetle_saturn_cart': CARTS[cart]})
    try:
        h.load_game(cue)
        title = None
        for f in range(frames):
            h.buttons = {PAD['START']} if scene is None and f > 900 and f % 120 in range(60, 64) else set()
            h.run(1)
            if f > 300 and f % 30 == 0:
                gs = h.r32(GS_PTR)
                if 0x06000000 <= gs < 0x06100000:
                    sc, entry = h.r16(gs + 0x10), h.r16(gs + 0x12)
                    if scene is not None:
                        if sc != scene: title = None
                        elif title is None: title = f
                        elif f - title >= 60:
                            return {'passed': True, 'scene': sc, 'entry': entry, 'frames': title,
                                    'debug': h.read(DEBUG_BYTE, 1)[0],
                                    'message': wording.t('msg.check.reached_scene_after_about', scene=sc, entry=entry,
                                                         frames=title)}
                        continue
                    if sc == 0 and entry == 1 and title is None: title = f
                    if title is not None and f - title >= 60:
                        return {'passed': True, 'scene': sc, 'entry': entry, 'frames': f, 'debug': h.read(DEBUG_BYTE, 1)[0],
                                'message': wording.t('msg.check.reached_the_title_screen_after_about', frames=f)}
                    if (sc, entry) not in ((0, 0), (0, 1)) and f > 600:
                        return {'passed': True, 'scene': sc, 'entry': entry, 'frames': f, 'debug': h.read(DEBUG_BYTE, 1)[0],
                                'message': wording.t('msg.check.got_past_the_title_scene_scene', scene=sc, frames=f)}
        gs = h.r32(GS_PTR)
        sc = (h.r16(gs + 0x10), h.r16(gs + 0x12)) if 0x06000000 <= gs < 0x06100000 else (None, None)
        msg = (wording.t('msg.check.did_not_reach_scene', want=scene, frames=frames, scene=sc[0], entry=sc[1])
               if scene is not None else
               wording.t('msg.check.did_not_reach_the_title_screen', frames=frames, scene=sc[0], entry=sc[1]))
        return {'passed': False, 'scene': sc[0], 'entry': sc[1], 'frames': frames, 'debug': h.read(DEBUG_BYTE, 1)[0],
                'message': msg}
    finally:
        try: h.close()
        except Exception: pass
        if not saves: shutil.rmtree(d, ignore_errors=True)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('--frames', type=int, default=3600); ap.add_argument('--debug-byte', action='store_true')
    ap.add_argument('--scene', type=int, help='pass at this scene (held 60 frames, no input) instead of the title: '
                    '27 for the PD Standalone\'s Mode Select')
    ap.add_argument('--cart', choices=sorted(CARTS), help='the 4 MB RAM cartridge in (4mb) or not (none); default: '
                    'what the image\'s build record says (needs_cart), else in')
    a = ap.parse_args()
    cart = a.cart or record_cart(a.cue)
    try: r = check(a.cue, a.frames, scene=a.scene, cart=cart)
    except Exception as e: r = {'passed': False, 'message': wording.t('msg.check.the_check_could_not_run_e', e=e)}
    print(('PASS: ' if r['passed'] else 'FAIL: ') + r['message'] + ' ' + wording.t('msg.check.cart_none' if cart == 'none' else 'msg.check.cart_4mb')
          + ((' ' + wording.t('msg.check.debug_byte_debug', debug=r.get("debug"))) if a.debug_byte and 'debug' in r else ''))
    sys.exit(0 if r['passed'] else 1)


if __name__ == '__main__':
    main()
