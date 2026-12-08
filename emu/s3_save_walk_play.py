"""The owner's real Scenario 3 save SFORCE33_03 of Work/incoming/saves_2026-11-02/ExternalBackupRAM-Sc3-Ch4.bin (the church,
scene 87) played on an all-in-one Definitive image (dcp10, 8 Dec 2026: the S3 scene files relinked): the internal backup RAM
holds that one file (putting it there is the only aid, as emu/cart_play.py); power-on, the title, Start, Gabriel's room,
Load, the file; the church (text settled, screenshot); walked out (the directions held in turn, confirm tapped for text), then
on (confirm and the walk route) until a battle starts; there SYNTHETIC aid as emu/cart_play.py: every 30 frames each force
member on the field gets the AI flag (record +0x96) and confirm is tapped, so both sides act. A combat is counted when the
command script X013 writes for X014 (0x060C8000) changes. Every scene (row, entry) change is logged with its frame.

    python -I emu/s3_save_walk_play.py IMAGE.cue OUT [--route DOWN:240,LEFT:120,...] [--walk 6000] [--battle 9000]

Writes OUT/report.txt, screenshots OUT/p_*.png and OUT/end.state. Exit 0 when the save loaded into scene 87, the church was left
and a combat scene played."""
import os, sys, struct, argparse, hashlib
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
import options_play as O
import cart_play as CP

CP.SAVES = 'incoming/saves_2026-11-02/ExternalBackupRAM-Sc3-Ch4.bin'
FILE = 'SFORCE33_03'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--route', default='DOWN:240,RIGHT:240,DOWN:240,LEFT:240,UP:240',
                    help='the directions held in turn (NAME:frames), repeated until the church is left')
    ap.add_argument('--talk', action='store_true', help='tap confirm while walking (talks to whoever is in reach)')
    ap.add_argument('--walk', type=int, default=6000, help='frames to walk before giving up on a battle')
    ap.add_argument('--battle', type=int, default=9000)
    ap.add_argument('--frames', type=int, default=30000)
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    f = CP.owner_file(FILE)
    want = CP.scene_of(f)
    O.say(f'the owner\'s real save {CP.SAVES}: {FILE} scene {want} (battle word {struct.unpack_from(">h", f["data"], 12 + 0x18)[0]})')
    r = O.Run(a.image, [], a.out, 'p', CP.memory(f))
    sc = CP.load(r, a, 'church', f)
    if sc is None: return finish(a, r)
    CP.settle(r); r.run(300); r.shot('church')
    scenes = [(r.frame, r.where())]
    def watch():
        w = r.where()
        if w and w != scenes[-1][1]:
            scenes.append((r.frame, w)); O.say(f'frame {r.frame}: scene {w[1]} entry {w[2]} table {w[0]:08X}')
    # walk out of the church
    route = [(d.split(':')[0], int(d.split(':')[1])) for d in a.route.split(',')]
    left_at, i, n = None, 0, 0
    while n < a.walk:
        d, k = route[i % len(route)]; i += 1
        for t in range(k):
            r.run(1, (d,) if t % 60 < 56 or not a.talk else ('B',))
            watch(); n += 1
        if i <= 40: r.shot(f'walk_{i:02d}_{d}')
        if left_at is None and r.where() and r.where()[1] != want:
            left_at = r.frame; O.say(f'the church left at frame {left_at}: scene {r.where()[1]}'); r.run(200); r.shot('outside'); break
    O.check(left_at is not None, f'walked out of the church (scene {want}) after {n} frames')
    if left_at is None: return finish(a, r)
    # on: confirm taps, then the route again, until a battle (combat script written) or the budget ends
    last, combats, shots = None, 0, 0
    for k in range(a.battle):
        if k % 30 == 0: CP.ai_force(r.h)
        d = route[(k // 120) % len(route)][0] if k < a.walk else None
        b = ('B',) if k % 20 in range(10, 13) else ((d,) if d and k % 120 < 100 else ())
        r.run(1, b)
        watch()
        if k % 10 == 0:
            hsh = hashlib.sha1(r.h.read(CP.SCRIPT, 64)).hexdigest()
            if last is not None and hsh != last and any(r.h.read(CP.SCRIPT, 64)):
                combats += 1
                O.say(f'frame {r.frame}: a command script written at {CP.SCRIPT:#x} (combat {combats}), scene {r.where()}')
                if shots < 3: r.run(150); r.shot(f'combat_{combats}'); shots += 1
            last = hsh
        if combats >= 2: break
        if k % 3000 == 0: r.shot(f'on_{k}')
    r.shot('end')
    O.say(f'{len(scenes)} scene changes; combats {combats}; where {r.where()}')
    O.check(combats > 0, 'a combat scene played')
    r.h.save_state(os.path.join(a.out, 'end.state'))
    return finish(a, r)


def finish(a, r):
    ok = bool(O.checks) and all(O.checks)
    O.say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
