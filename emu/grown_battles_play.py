"""The six grown battle scene files (relink.py GROW: S3 X1BTL91, S1 X1BTL101 / 103 / 107 / 109, S2 X1BTL209; S1 X1BTL02 as the
passing control) in real play on an all-in-one Definitive image (dcp10b, 8 Dec 2026).

One of the owner's real saves that lies INSIDE the battle (an S1 / S2 file whose scene is the battle's row: Work/saves
ExternalBackupRAM - 1 / 2 and Sc2-Ch2) is put in the internal memory (the only aid, as emu/cart_play.py); power-on, the title,
Start, Gabriel's room, Load, the file: the battle's scene file is read from the disc and the battle resumes. Then the
scene file in work RAM (0x0605E000) is compared with the file on the image, the grown code after the old end included, and
the battle played with SYNTHETIC aid (as emu/cart_play.py: every 30 frames each force member on the field gets the AI flag,
confirm tapped), until two combat scenes were seen (the command script X013 writes at 0x060C8000 changes) or --battle frames.
--request ROW (S3 X1BTL91, row 135: no save of the owner lies in it) instead plays the S3 save SFORCE33_03 to a field and asks
for the row through the game's own scene request: SYNTHETIC, labelled so.

    python -I emu/grown_battles_play.py IMAGE.cue OUT --save "ExternalBackupRAM - 1 - Beginning thru Battle 12.bin" --name SFORCE31_02
            --scenario 1 --iso-file S1/_SS0183.BIN [--request ROW] [--battle 9000]

Writes OUT/report.txt and screenshots. Exit 0 when the battle's file is whole in RAM and two combats played."""
import os, sys, struct, argparse, hashlib
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
import options_play as O
import cart_play as CP
import usave_real as US
import save_unified as U
from paths import WORK
from iso import Iso

BASE = 0x0605E000


def disc_file(cue, name):
    """(the file's bytes on the image, its directory size)"""
    img = os.path.splitext(cue)[0] + ' (Track 1).bin'
    for e in Iso(img).walk():
        if e['name'] == name: return Iso(img).read(e['lba'], e['size']), e['size']
    raise SystemExit(f'{name} is not on {img}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--save'); ap.add_argument('--name')
    ap.add_argument('--saves-dir', default=os.path.join(WORK, 'saves'))
    ap.add_argument('--scenario', type=int, default=1)
    ap.add_argument('--iso-file', required=True, help="the battle file's name on the image (e.g. S1/_SS0183.BIN)")
    ap.add_argument('--request', type=int, help='SYNTHETIC: ask the field for this scene row (S3: plays SFORCE33_03 first)')
    ap.add_argument('--route', default='DOWN:240,RIGHT:240,DOWN:240,LEFT:240,UP:240')
    ap.add_argument('--battle', type=int, default=9000)
    ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--combats', type=int, default=2)
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    data, dsize = disc_file(a.image, a.iso_file)
    O.say(f'{a.iso_file} on the image: directory size {dsize}, {len(data)} bytes read')
    if a.request is not None:
        CP.SAVES = 'incoming/saves_2026-11-02/ExternalBackupRAM-Sc3-Ch4.bin'; a.name = a.name or 'SFORCE33_03'; a.scenario = 3
        want = None
    else:
        CP.SAVES = os.path.relpath(os.path.join(a.saves_dir, a.save), WORK).replace('\\', '/')
    f = CP.owner_file(a.name)
    want = CP.scene_of(f)
    O.say(f'the owner\'s real save {a.save or CP.SAVES}: {a.name} scene {want} entry {struct.unpack_from(">h", f["data"], 12 + 0x12)[0]}')
    r = O.Run(a.image, [], a.out, 'p', CP.memory(f))
    fr, rows = US.boot_continue(r, a, 'load', 3 if a.scenario == 3 else 1)
    O.check(fr is not None, f'the Load list reached ({rows[:2]})')
    if fr is None: return finish(a, r)
    sc = US.after_load(r, 'load', want, a)
    O.check(sc == want, f'{a.name} loaded into its scene ({sc} vs {want})')
    if sc is None: return finish(a, r)
    scenes = [(r.frame, r.where())]
    def watch():
        w = r.where()
        if w and w != scenes[-1][1]:
            scenes.append((r.frame, w)); O.say(f'frame {r.frame}: scene {w[1]} entry {w[2]} table {w[0]:08X}')
    if a.request is not None:                          # S3: walk out of the church, then SYNTHETIC request
        CP.settle(r); r.run(300)
        route = [(d.split(':')[0], int(d.split(':')[1])) for d in a.route.split(',')]
        left_at, i, n = None, 0, 0
        while n < 6000 and left_at is None:
            d, k = route[i % len(route)]; i += 1
            for t in range(k):
                r.run(1, (d,)); watch(); n += 1
            if r.where() and r.where()[1] != want: left_at = r.frame; O.say(f'the church left at frame {left_at}')
        O.check(left_at is not None, 'walked out of the church')
        r.run(200)
        import banks_s1test as T
        for _ in range(3): r.tap('A', 30)
        r.run(120)
        T.request(r.h, a.request); r.h.buttons = set(); r.run(3)
        O.say(f'SYNTHETIC: scene row {a.request} asked for from the field (the game takes it: {T.taken(r.h)})')
        O.check(T.taken(r.h), 'the request was taken')
        for k in range(3000):
            r.run(1); watch()
            w = r.where()
            if w and w[1] == a.request: break
        O.check(r.where() and r.where()[1] == a.request, f'scene {a.request} reached ({r.where()})')
    # the scene file whole in work RAM: checked once the battle runs (the file is read when the battle starts, not at the load)
    o = len(data) - 256
    def in_ram():
        ram = r.h.read(BASE, len(data))
        return ram[o:] == data[o:] and ram[:0x200] == data[:0x200], sum(1 for x, y in zip(ram, data) if x != y)
    in_at = None
    r.shot('battle')
    last, combats, shots, stuck, lastpic = None, 0, 0, 0, None
    for k in range(a.battle):
        if k % 30 == 0: CP.ai_force(r.h)
        r.run(1, ('B',) if k % 20 in range(10, 13) else ())
        watch()
        if k % 10 == 0:
            hsh = hashlib.sha1(r.h.read(CP.SCRIPT, 64)).hexdigest()
            if last is not None and hsh != last and any(r.h.read(CP.SCRIPT, 64)):
                combats += 1
                O.say(f'frame {r.frame}: a command script written at {CP.SCRIPT:#x} (combat {combats}), scene {r.where()}')
                if shots < 3: r.run(150); r.shot(f'combat_{combats}'); shots += 1
            last = hsh
        if k % 600 == 0 and k:
            pic = hashlib.sha1(bytes(r.h.frame[0])).digest() if getattr(r.h, 'frame', None) else None
            stuck = stuck + 1 if pic == lastpic else 0
            lastpic = pic
            O.say(f'frame {r.frame}: where {r.where()}, combats {combats}, same picture for {stuck * 600} frames')
            r.shot(f'on_{k}')
        if in_at is None and k % 30 == 0:
            ok_, nd = in_ram()
            if ok_: in_at = r.frame; O.say(f'frame {r.frame}: the file first 512 and last 256 bytes (the grown code) are in RAM as on the image ({nd} of {len(data)} bytes differ: variables and runtime writes)')
        if combats >= a.combats: break
    O.check(in_at is not None, 'the battle file (the grown code after the old end included) was whole in work RAM at 0x0605E000 during the battle')
    r.shot('end')
    O.say(f'{len(scenes)} scene changes; combats {combats}; where {r.where()}')
    O.check(combats >= a.combats, f'{a.combats} combat scenes played ({combats})')
    r.h.save_state(os.path.join(a.out, 'end.state'))
    return finish(a, r)


def finish(a, r):
    ok = bool(O.checks) and all(O.checks)
    O.say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
