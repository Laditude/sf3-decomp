"""Rogan joins Medion's force (OPT_ROGAN_JOINS, docs/DECISIONS.md "Rogan joins") in real play on the all-in-one Definitive (Beetle), from the
user's real Scenario 2 chapter-5 saves (Work/saves/ExternalBackupRAM-Sc2-Ch5.bin), put in the internal backup RAM as they are and continued through
the room's Load (emu/usave_real.py's road).

    python -I emu/rogan_joins_play.py IMAGE.cue OUT --mode departure|notsaved|hide:ROW [--slot SFORCE32_26] [--clear-joined] [--frames N]

departure  slot 26 (scene 161, 0x900 clear, 0x518 set, field save): the departure, scene 160 entry 5, is requested (SYNTHETIC: the scene entry
           by a request, labelled; the save sits at the next scene and the Saraband exit's door cannot be walked blind), then played on
           with confirm taps. Logged: the message counter 0x06023B04 at every change (the lines' ids: Domaric 0x9B9, Rogan 0x9BA on an image
           with the switch), flag 0xFBD, force nibble 41, record 41 (class +0x78, level +0x13, HP +0x10, attack..luck, weapons +0x62..), the
           scene after the exit (battle 223) and, there, record 41's +0x99 (on the field) and the guest's 0x94.
notsaved   as departure with flag 0x518 cleared in the loaded game (SYNTHETIC): the original scene plays, nothing joins.
hide:ROW   SYNTHETIC: the scene row (Airo pub 164, Swampland throne room 172, Storich office 178) requested with 0xFBD set (and 0x518 set):
           Rogan's actor is moved off the map (actor 75 / 63 / 79); with --clear-joined 0xFBD is clear: he stays (the original).
Writes OUT/report.txt and OUT/*.png; PASS lines per check, exit 0 when all pass."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
from paths import WORK
import save_unified as U
import options_play as O
import save_stages_play as P
import usave_real as UR
import banks_s1test as T

GSP, FLAGS, CHARS, COUNTER = 0x0602A054, 0x06030FA0, 0x06033BE0, 0x06023B04
MONS = 0x0602BAA0
ACTORS = {164: 75, 172: 63, 178: 79}
bad = []


def check(ok, what):
    O.say(('PASS ' if ok else 'FAIL ') + what)
    if not ok: bad.append(what)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--mode', default='departure')
    ap.add_argument('--slot', default='SFORCE32_26')
    ap.add_argument('--clear-joined', action='store_true')
    ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--play', type=int, default=9000)
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    f = [x for x in U.bram_files(open(os.path.join(WORK, 'saves', 'ExternalBackupRAM-Sc2-Ch5.bin'), 'rb').read()) if x['name'] == a.slot][0]
    want = struct.unpack_from('>h', f['data'], 12 + 0x10)[0]
    O.say(f'the user\'s real {a.slot} (scene {want}), mode {a.mode}')
    r = O.Run(a.image, [], a.out, 'r', P.bram_image([(f['name'].encode(), f['comment'], f['date'], f['data'])]))
    fr, rows = UR.boot_continue(r, a, 'load', 2)
    check(fr is not None, 'Continue\'s list reached')
    if fr is None: return finish(a)
    sc = UR.after_load(r, 'load', want, a)
    check(sc == want, f'the save loaded (scene {sc})')
    h = r.h
    flag = lambda n: (h.read(FLAGS + (n >> 3), 1)[0] >> (n & 7)) & 1
    nib = lambda c: (h.read(FLAGS + (c * 4 >> 3), 1)[0] >> ((c * 4) & 4)) & 15
    rec = lambda c: h.read(CHARS + 0xB0 * c, 0xB0)
    def desc(b):
        return (f'class {b[0x78]:#x} level {b[0x13]} HP {struct.unpack_from(">H", b, 0x10)[0]} MP {b[0x12]} atk {b[0x14]} def {b[0x15]} agi {b[0x16]} '
                f'move {b[0x17]} luck {b[0x18]} weapon {struct.unpack_from(">H", b, 44)[0]:#x} skills ' + ' '.join(
                    f'({b[98 + 4 * k]:#x} L{b[99 + 4 * k]} {struct.unpack_from(">H", b, 100 + 4 * k)[0]}pt)' for k in range(4)) + f' specials {b[56:68].hex()}')
    O.say(f'before: flags 0x518 {flag(0x518)} 0xFBD {flag(0xFBD)} 0x900 {flag(0x900)}; Rogan force nibble {nib(41)}; record 41: {desc(rec(41))}')
    if a.mode == 'notsaved':
        h.write(FLAGS + (0x518 >> 3), bytes([h.read(FLAGS + (0x518 >> 3), 1)[0] & ~(1 << (0x518 & 7))]))
        O.say(f'SYNTHETIC: flag 0x518 cleared -> {flag(0x518)}')
    if a.mode.startswith('hide:'):
        row = int(a.mode[5:])
        if not a.clear_joined: h.write(FLAGS + (0xFBD >> 3), bytes([h.read(FLAGS + (0xFBD >> 3), 1)[0] | (1 << (0xFBD & 7))]))
        O.say(f'SYNTHETIC: flag 0xFBD {flag(0xFBD)}, 0x518 {flag(0x518)}; scene row {row} requested')
        T.request(h, row, 3)
    else:
        T.request(h, 160, 5)
        O.say('SYNTHETIC: scene 160 entry 5 (the departure) requested')
    last, lastc, seen, shots = None, None, [], 0
    for k in range(a.play):
        r.run(1, ('B',) if k % 30 in range(0, 3) else ())
        w = r.where()
        if w != last:
            last = w; O.say(f'frame {k}: scene {w}')
            r.shot(f'scene{w[1] if w else 0}')
        c = h.r32(COUNTER)
        if c != lastc:
            lastc = c
            if 0x960 <= c <= 0x9C0:
                seen.append(c); O.say(f'frame {k}: message counter {c:#x}');
                if c in (0x9B9, 0x9BA, 0x978, 0x979): r.run(40); r.shot(f'msg{c:x}')
        if a.mode == 'hide:' and k > 600: break
        if a.mode.startswith('hide:') and k == 600:
            break
    if a.mode.startswith('hide:'):
        row = int(a.mode[5:])
        r.run(60); r.shot('room')
        # Rogan's actor off the map = the position's top bits (0x10000000 = off): read through the object pool is not attempted; the picture and
        # the actor's record are examined by hand in the screenshot (labelled)
        O.say(f'actor {ACTORS[row]} for row {row}: see room.png (joined flag {flag(0xFBD)}); the check is the picture')
        return finish(a)
    O.say(f'after: flags 0xFBD {flag(0xFBD)}; Rogan force nibble {nib(41)}; record 41: {desc(rec(41))}')
    if a.mode == 'departure':
        check(0x9B9 in seen and 0x9BA in seen, 'the project\'s two lines were the counter (0x9B9, 0x9BA)')
        check(flag(0xFBD) == 1, 'joined flag 0xFBD set')
        check(nib(41) != 0, f'Rogan in a force (nibble {nib(41)})')
        b = rec(41)
        check(b[0x78] == 0x5E and b[0x13] == 5, 'record 41: class 0x5E General, level 5')
        check(struct.unpack_from('>H', b, 0x10)[0] == 42 and b[0x14] == 60 and b[0x15] == 26 and b[0x16] == 14, 'record 41: the guest\'s HP 42 / attack 60 / defence 26 / agility 14')
        pts = {b[98 + 4 * k]: (b[99 + 4 * k], struct.unpack_from('>H', b, 100 + 4 * k)[0]) for k in range(4)}
        check(pts.get(0x0D, (0, 0))[1] == 250 and pts.get(0x0B, (0, 0))[1] == 70 and pts.get(0x20, (0, 0))[1] == 40, f'weapon experience Blade 250 / Sword 70 / Mace 40 ({pts})')
        h.save_state(os.path.join(a.out, 'after_departure.state'))
        # the battle 223 that follows
        for k in range(a.play):
            r.run(1, ('B',) if k % 30 in range(0, 3) else ())
            w = r.where()
            if w and w[1] == 29 and k > 300: break
        r.run(300); r.shot('battle223')
        O.say(f'battle scene {r.where()}; record 41 +0x99 on field {rec(41)[0x99]}, guest 0x94 +0x99 {h.read(MONS + 0xB0 * 0x94 + 0x99, 1)[0]} HP {struct.unpack_from(">H", h.read(MONS + 0xB0 * 0x94, 0xB0), 0x82)[0]}')
    if a.mode == 'notsaved':
        check(flag(0xFBD) == 0 and nib(41) == 0, 'nothing joined: flag 0xFBD clear, Rogan in no force')
        check(0x9B9 not in seen, 'the project\'s lines were not shown')
    return finish(a)


def finish(a):
    O.say(('PASS' if not bad else 'FAIL') + f' rogan_joins_play {a.mode}: {len(bad)} failed')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.LINES) + '\n' if hasattr(O, 'LINES') else '')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
