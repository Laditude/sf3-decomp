"""CF1 (10 Dec 2026): the Config page's values are the image's starting values. A SYNTHETIC check: an image built with the Custom values below
(build.py definitive-s3 --developer --config ... ; not a configuration a player is given), booted from power-on with an empty internal memory
to a NEW GAME (Scenario 3's Gabriel's room, scene 0x2B), then the options read from the emulator's RAM (the game state's options bytes and
the event-flag bytes 0x38-0x3A) and compared with what the Config values say; a save state is written beside the report.

    python -I emu/cf1_newgame_play.py IMAGE.cue OUT [--defaults]

--defaults: the image was built with no Config choice (Base's values); the check is then the original's constants (a build with no choice).
The expected values (the build line in docs/BUILDER_GUIDE.md "The Config rows' starting values"):
  msg_speed 4 -> +0xFC 4; msg_shadow off -> +0xF8 0; win_colour 20 -> +0xF5 20; win_bright 3 -> +0xF6 3; win_trans 15 -> +0xF9 15;
  btl_guide off -> +0x11D 0; btl_msg off -> +0xFB 0; snd_voice off -> +0xFA 0; auto_angle off -> +0x11B 0 and flag 0x125 (byte 0x24 bit 5);
  snd_channel Mono -> +0xFD 0; text pause Off -> +0x118 low nibble 1; sky tint 7 -> byte 0x38 bits 0-3 = 8; auto zoom Far -> bits 4-5 = 3;
  auto orientate on -> bits 6-7 = 2; tint strength 15 -> byte 0x39 bits 0-4 = 16; smart target off -> byte 0x3A bits 0-1 = 1;
  battle / menu / map sounds off -> 0x3A bits 2-3, 4-5, 6-7 = 1."""
import os, sys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import config_page_play as C

CUSTOM = {('gs', 0xFC): 4, ('gs', 0xF8): 0, ('gs', 0xF5): 20, ('gs', 0xF6): 3, ('gs', 0xF9): 15, ('gs', 0x11D): 0, ('gs', 0xFB): 0, ('gs', 0xFA): 0,
          ('gs', 0x11B): 0, ('gs', 0xFD): 0, ('gs', 0x118): 0x01, ('fl', 0x38): 8 | 3 << 4 | 2 << 6, ('fl', 0x39): 16,
          ('fl', 0x3A): 1 | 1 << 2 | 1 << 4 | 1 << 6}
# what an image with no choice has: the original's constants (x033_new_game) and the cleared page fields (0, the build's default)
DEFAULT = {('gs', 0xFC): 2, ('gs', 0xF8): 1, ('gs', 0xF5): 12, ('gs', 0xF6): 8, ('gs', 0xF9): 8, ('gs', 0x11D): 1, ('gs', 0xFB): 1, ('gs', 0xFA): 1,
           ('gs', 0x11B): 1, ('gs', 0x118): 0, ('fl', 0x38): 0, ('fl', 0x39): 0, ('fl', 0x3A): 0}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--defaults', action='store_true')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    want = DEFAULT if a.defaults else CUSTOM
    C.say('SYNTHETIC: an image built with ' + ('no Config choice (the original values)' if a.defaults else 'Custom Config values (not a player\'s configuration)') + '; booted from an empty internal memory to a new game')
    r = C.Run(a.cue, a.out, 'cf1')
    got = None
    for i in range(40000):
        w = r.where()
        b = ('B',) if i % 20 in range(10, 13) else ()
        if w and w[1] in (1, 4) and i % 120 in range(80, 84): b = ('START',)
        r.run(1, b)
        w = r.where()
        if w and w[1] == 0x2B and w[0] == C.S3_TABLE and i > 300:
            r.run(60); got = i; break
    C.check(got is not None, f'a new game reached scene 0x2B ({got} frames)')
    if got is None:
        w = r.where()
        C.say(f'  the last state: {w}')
        r.shot('failed'); r.close(); return 1
    r.shot('new_game')
    s = r.snap()
    for (wh, off), v in sorted(want.items()):
        C.check(s[(wh, off)] == v, f'{wh} {off:#05x} = {s[(wh, off)]:#04x} (expected {v:#04x})')
    if not a.defaults:
        C.check(s[('fl', 0x24)] & 0x20 == 0x20, f'flag 0x125 set by Auto Camera off (byte 0x24 = {s[("fl", 0x24)]:#04x})')
    else:
        C.check(s[('fl', 0x24)] & 0x20 == 0, 'flag 0x125 clear')
    st = os.path.join(a.out, 'cf1_new_game.state')
    r.h.save_state(st)
    C.say(f'save state: {st}')
    r.close()
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(C.lines) + '\n')
    return 0 if all(C.checks) else 1


if __name__ == '__main__':
    sys.exit(main())
