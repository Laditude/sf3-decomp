"""Revised Soundtrack in play (28 Nov 2026; tools/music/revised_soundtrack.py, data/music/battle_music.csv), on an all-in-one or a
Standalone image built with the item on, in Beetle: one of the user's real saves made inside a battle continued, and the music the
game queues read from 1ST's queue in RAM (not from pictures or sound), against the CSV's `revised` column.

    python -I emu/revised_soundtrack_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--frames 30000] [--play 9000]
                                               [--ai] [--cart none|4mb] [--poke-front FRONT=ID] [--poke-flag N] [--poke-row ID]

The boot is emu/reserves_play.py's (the title, the Campaign select, Gabriel's room's Continue, the file, which loads in its own bank:
a REAL-PLAY state). From the first frame of the boot the sampler reads, every frame, 1ST's music queue (write index 0x06023874,
the 8 entries at 0x06023880, decomp/s3/1st.c s1st_sound) and the current song of player 0 (0x06023850), the game state's scene
(+0x10) and front (+0x101): every id put on the queue, its frame, scene, front, and each change of the song playing. The battle then
plays on for --play frames with confirm (B) tapped every 20 frames; --ai (a harness aid, not the user's play): the units of the
player's side marked AI-led (record +0x96) every 60 frames, so the rounds end and the battle changes front on its own.
The expectation comes from the CSV's rows of the save's scene (the scenario from the save's word): each front's `revised` song. A
front's check is PASS when the first song id (0x01-0x47) queued while the game state shows that front is the revised one, and the
original's (when it differs) is queued on no front of the battle outside a cutscene that asks for it.
SYNTHETIC options (labelled in the report): --poke-front FRONT=ID: the front table's music byte of the battle's entry changed in RAM
before the first front change (S3's table 0x06030264, 40-byte entries: u32 scene, u8 music[4]; the bank's table in S1/S2) to see a
code site follow the table; --poke-flag N: a game flag set once the battle is up (S2 B28's 0x290: Mad Garvin has arrived);
--poke-row ID: the scene row's music halfword in RAM.
Writes OUT/report.txt (one line each PASS / FAIL / info, the events) and OUT/events.tsv. Exit status 0 when nothing failed."""
import os, sys, struct, argparse, types
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
for d_ in (HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp'), os.path.join(ROOT, 'tools', 'music')):
    if d_ not in sys.path: sys.path.insert(0, d_)
import reserves_play as RP                                  # noqa: E402
import revised_soundtrack as RS                             # noqa: E402

SND = 0x06023850                    # SND_CUR(0) (1ST's current song of player 0); +0x24 the music queue's write index, +0x30 its 8 entries
GSP, FLAGS, CHARS = 0x0602A054, 0x06030FA0, 0x06033BE0
SCEN_OF_BANK = {0: 'S3', 1: 'S1', 2: 'S2'}


class Sampler:
    def __init__(self, h):
        self.h, self.ev, self.frame, self.w, self.cur = h, [], 0, None, None
        self.base_run = h.run
        h.run = self.run

    def run(self, n=1):
        for _ in range(n):
            self.base_run(1)
            self.frame += 1
            b = self.h.read(SND, 0x50)
            cur, w = struct.unpack_from('>i', b, 0)[0], struct.unpack_from('>I', b, 0x24)[0] & 7
            q = struct.unpack_from('>8I', b, 0x30)
            if self.w is None: self.w, self.cur = w, cur
            if w != self.w:
                gs = self.h.r32(GSP)
                try: sc, fr = self.h.r16(gs + 0x10), self.h.read(gs + 0x101, 1)[0]
                except Exception: sc = fr = -1
                for k in range((w - self.w) & 7):
                    self.ev.append((self.frame, 'queued', q[(self.w + k) & 7], sc, fr))
                self.w = w
            if cur != self.cur:
                gs = self.h.r32(GSP)
                try: sc, fr = self.h.r16(gs + 0x10), self.h.read(gs + 0x101, 1)[0]
                except Exception: sc = fr = -1
                self.ev.append((self.frame, 'playing', cur, sc, fr))
                self.cur = cur


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--frames', type=int, default=30000); ap.add_argument('--play', type=int, default=9000)
    ap.add_argument('--ai', action='store_true'); ap.add_argument('--cart', default=None, choices=('none', '4mb'))
    ap.add_argument('--poke-front', default=''); ap.add_argument('--poke-flag', default=''); ap.add_argument('--poke-row', default='')
    ap.add_argument('--scenario', help='S1, S2 or S3 (default: from the save)')
    a = ap.parse_args()
    import json
    try: rec = json.load(open(os.path.splitext(a.image)[0] + '.sf3sync.json', encoding='utf-8'))
    except (OSError, ValueError): rec = {}
    a.cart = a.cart or ('none' if rec.get('needs_cart') is False else '4mb')
    R = RP.Run(a)
    h = R.h
    S = Sampler(h)
    scen = a.scenario or SCEN_OF_BANK[R.bank]
    scene = struct.unpack_from('>h', R.save, 12 + 0x10)[0]
    rows = [r for r in RS.rows() if r['scenario'] == scen and r['scene_row'] == scene]
    if not rows:
        R.say(f'the save\'s scene {scene} is not a battle row of {scen} in the CSV'); sys.exit(2)
    R.say(f'{scen} battle {rows[0]["battle"]} ({rows[0]["place"]}), scene row {scene}: CSV rows ' + '; '.join(
        f'front {r["front"] or "-"} {r["area"]}: {r["original"]:#04x} -> {r["revised"]:#04x} ({r["source"]})' for r in rows))
    poked = {'done': False}

    def at_load(f):
        R.say(f'frame {f}: the file\'s scene is loaded (the sampler has watched the music queue since power-on)')
    ok = R.boot(at_load)
    if not ok:
        R.say('FAIL the save was not reached'); open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(R.lines) + '\n'); return 1
    gs = h.r32(GSP)
    if a.poke_front:
        fr, _, v = a.poke_front.partition('=')
        table = 0x06030264               # S3's front table (a bank's is the layer's: not poked here)
        for k in range(9):
            if h.r32(table + 40 * k) == scene:
                h.write(table + 40 * k + 4 + int(fr) - 1, bytes([int(v, 0)]))
                R.say(f'SYNTHETIC: front table entry {k} (scene {scene}): music[{int(fr) - 1}] set to {int(v, 0):#04x} in RAM')
                break
        else:
            R.say('SYNTHETIC poke: no entry of the scene in S3\'s table at 0x06030264 (the bank\'s table is not poked by this option)')
    if a.poke_row:
        row = h.r32(0x06030260) + 16 * scene
        h.write(row + 8, struct.pack('>h', int(a.poke_row, 0)))
        R.say(f'SYNTHETIC: scene row {scene}\'s music halfword set to {int(a.poke_row, 0):#04x} in RAM')
    if a.poke_flag:
        n = int(a.poke_flag, 0)
        fl = bytearray(h.read(FLAGS + (n >> 3), 1)); fl[0] |= 1 << (n & 7); h.write(FLAGS + (n >> 3), bytes(fl))
        R.say(f'SYNTHETIC: game flag {n:#x} set')
    for f in range(a.play):
        b = {R.PAD['B']} if f % 20 in range(10, 13) else set()
        if a.ai and f % 60 == 0:
            for i in range(60):
                r = h.read(CHARS + 0xB0 * i, 0xB0)
                if r[0x99] and r[0x96] == 0 and r[0x97] in (0, 7) and struct.unpack_from('>H', r, 0x82)[0] > 0:
                    h.write(CHARS + 0xB0 * i + 0x96, b'\x01')
        h.buttons = b; h.run(1)
    # ---- the report --------------------------------------------------------------------------------------------------
    songs = [e for e in S.ev if e[1] == 'queued' and 1 <= e[2] <= 0x47]
    with open(os.path.join(a.out, 'events.tsv'), 'w', encoding='utf-8') as f:
        f.write('frame\tkind\tid\tscene\tfront\n')
        for e in S.ev: f.write('\t'.join(str(x) for x in (e[0], e[1], f'{e[2]:#x}' if e[2] >= 0 else e[2], e[3], e[4])) + '\n')
    R.say('music ids queued (0x01-0x47) in order [frame, id, scene, front]: ' + ' '.join(f'[{e[0]} {e[2]:#04x} s{e[3]} f{e[4]}]' for e in songs[:60]))
    R.say('other requests (fades, stops, jingles, effects are not music): ' + ' '.join(sorted({f'{e[2]:#x}' for e in S.ev if e[1] == 'queued' and not 1 <= e[2] <= 0x47})))
    in_scene = [e for e in songs if e[3] == scene]
    fronts = sorted({r['front'] for r in rows})
    for r in sorted(rows, key=lambda r: r['front']):
        if r['source'] == 'code':
            continue
        got = [e for e in in_scene if (e[4] == r['front'] or not r['front'])]
        if not got:
            R.say(f'info front {r["front"] or "-"} ({r["area"]}): no music queued while the game state showed it (the battle did not reach it)')
            continue
        first = got[0][2]
        okf = first == r['revised'] and (r['original'] == r['revised'] or r['original'] not in [e[2] for e in got])
        R.check(okf, f'front {r["front"] or "-"} ({r["area"]}): first queued {first:#04x}, expected {r["revised"]:#04x} (original {r["original"]:#04x}); '
                     f'queued there: {" ".join(f"{e[2]:#04x}" for e in got[:12])}')
    R.say(f'frames played after the load: {a.play}; the sampler saw {len(S.ev)} events')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
    h.close()
    return 1 if R.fails else 0


if __name__ == '__main__':
    sys.exit(main())
