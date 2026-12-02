"""The unified save in real play on the all-in-one Definitive built with SAVE_UNIFIED (tools/builder/build.py definitive --enable
unified-save), with the user's real original saves (Work/saves) in the internal backup RAM, through the one Gabriel's
room's Load (emu/one_room_play.py's flow: no Campaign select is visited).

    python -I emu/usave_real.py IMAGE.cue OUT --scenario 1|2|3 [--save] [--frames 30000]

For scenario N the memory holds the user's real original file of that scenario (SFORCE31_01 from the S1 COMPLETE save, SFORCE32_01,
SFORCE33_01) and SF3GLOBAL's absence (none: the first boot). The SAVE_UNIFIED build lists the original beside its own files:
 1. boot: the title, Start, Gabriel's room (the wake-up lines, the menu), Load, the first file confirmed (the original).
    Checked: X032's list holds the original (word 0xF3<N>x, its size), the game loads (the scene is the save's scene), and the logic in
    RAM against the model: the original's bytes (S3), the widened file (S1 / S2: tools/save_unified.py widen, the file's own characters
    and the game state, flags; depot and deals are rebuilt by X002's counts and not compared).
 2. --save (the save was made at a priest, the game resumes in his menu): Save, "make a record?" Yes, New, the Saturn's memory.
    Checked: X032's buffer holds the scenario's word, the mark "SF3D", the file SF3DEF<N>_nn on the memory; the original still there
    (an original file never gives a slot).
 3. a power cycle (retro_reset, the memory kept): the same road, Continue lists SF3DEF<N>_nn first; confirmed: the logic in RAM against
    the logic at the save (the character records, game state, flags).
Real play throughout, but for the labelled steps: nothing is SYNTHETIC here but the memory's content being the user's file put in the
memory by this script (the user's own save, byte for byte).
Writes OUT/report.txt and screenshots; exit 0 when every check passes."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
from paths import WORK
import save_unified as U
import options_play as O
import save_stages_play as P
import banks_s1test as T
import npc_visit

SYS, BUF_WORD = 0x0602D38C, 0x06097C54
RECS, FILES, FM_STATE, FM_SCEN = 0x06099CE0, 0x0609F9F0, 0x06090089, 0x0609008C
GS, FLAGS, CHARS = 0x06030C50, 0x06030FA0, 0x06033BE0
# the user's real saves, each made at a priest (the game resumes in his menu): S1's first save (scene 44), S2's Ch1 (scene 54), S3's Ch1 (scene 44)
SRC = {1: ('saves/ExternalBackupRAM - 1 - Beginning thru Battle 12.bin', 'SFORCE31_01'), 2: ('saves/ExternalBackupRAM-Sc2-Ch1.bin', 'SFORCE32_04'),
       3: ('incoming/saves_2026-11-02/ExternalBackupRAM-Sc3-Ch1.bin', 'SFORCE33_02')}
WORD = {1: 0xF310, 2: 0xF321, 3: 0xF331}
# compared regions (name, RAM, offset in the S3-layout file, bytes); the play time, +0xFD, the scene's words, flags 0x200-0x2FF and the
# loop's flag bytes are the scene's own (emu/save_unified_play.py's SKIP)
SKIP = set(range(GS + 4, GS + 8)) | {GS + 0xFD} | set(range(GS + 0x10, GS + 0x28)) | set(range(0x06030FE0, 0x06031000)) | {0x06030FC1}
MENU = 3660


def original(n):
    fn, nm = SRC[n]
    f = [x for x in U.bram_files(open(os.path.join(WORK, fn), 'rb').read()) if x['name'] == nm][0]
    return f


def model(n, f):
    """the logic the original's load should leave: S3's file as it is, S1 / S2's widened (the file's own characters)"""
    d = f['data']
    if n == 3: return d, 60
    x002 = open(os.path.join(WORK, 'S3', 'X002.BIN'), 'rb').read()
    return U.widen(d, bytes(U.CHAR_N * U.REC), U.rare_index(x002)), (21 if n == 1 else 40)


def logic(h, nchars=60):
    return {'game state': (GS, h.read(GS, 0x1A0 - 12 + 12)), 'flags': (FLAGS, h.read(FLAGS, 0x200)),
            'characters': (CHARS, h.read(CHARS, nchars * U.REC))}


def boot_continue(r, a, tag, N=None, nth=0, left=None):
    """power-on (or after retro_reset) to the room's Load list, the file `nth` of the list confirmed; returns (frame the confirm was
    tapped, the list's records [(name, word, class, level)]).
    The one Gabriel's room (28 Nov 2026, emu/one_room_play.py): Start on the title, the room's wake-up lines (S1's five, confirm
    tapped every 40 frames; the ids read from X003's message stream), one more confirm after the last and the menu follows
    (Begin / Load / Erase / Copy). The cursor starts on Load only when this scenario's (S3's, the room's digit) files exist
    (x032_load_menu: x032_files_count(1)), else on Begin: LEFT (left=True; default N != 3) reaches Load. Load lists every scenario's
    files (FM_SCEN 4: the all-in-one's one Continue). No frame numbers: the menu is waited for by the lines"""
    import bisect
    import one_room_play as R
    if left is None: left = N != 3
    ids, _ = R.id_map(a.image)
    h = r.h
    def msg():
        v = h.r32(R.STREAM)
        if not 0x00200000 < v < 0x00210000: return None
        i = bisect.bisect_right(ids, v) - 1
        return i if i >= 0 and v - ids[i] < 300 else None
    def in_room():
        w = r.where()
        return bool(w) and w[0] == R.S3_TABLE and w[1:3] == (1, 1)
    last_line = None
    for f in range(a.frames):
        w = r.where()
        if in_room():
            b = ('B',) if f % 40 in range(20, 24) else ()
            r.run(1, b)
            if msg() == R.WAKE[-1]: last_line = f; break
        else:
            r.run(1, ('START',) if f > 900 and f % 120 in range(60, 64) else ())
        if f % 600 == 0: O.say(f'{tag}: frame {f} where {w}')
    if last_line is None: O.say(f'{tag}: the last wake-up line (id {R.WAKE[-1]:#x}) never shown'); return None, []
    r.run(80); r.tap('B', 4); r.run(120)
    O.say(f'{tag}: the room menu at frame {r.frame} (the last wake-up line at {last_line}); cursor to Load: {"LEFT" if left else "none (on Load)"}')
    r.shot(tag + '_menu')
    if left: r.run(2, ('LEFT',))
    r.run(40); r.shot(tag + '_cursor')
    r.tap('B', 20)
    rows = []
    for k in range(900):
        r.run(1)
        n = h.read(FILES + 2, 1)[0]
        if h.read(FM_STATE, 1)[0] == 1 and n:
            r.run(90); r.shot(tag + '_list')
            recs = [h.read(RECS + 76 * i, 76) for i in range(min(n, 6))]
            rows = [(rec[:11].split(bytes(1))[0].decode(), struct.unpack('>H', rec[74:76])[0], rec[70], rec[71]) for rec in recs if rec[0]]
            O.say(f'{tag}: Load list (frame {r.frame}, FM_SCEN {h.read(FM_SCEN, 1)[0]}): {n} files: {rows}')
            for _ in range(nth): r.tap('DOWN', 12)
            r.tap('B', 8)
            return r.frame, rows
    O.say(f'{tag}: the list never opened (FM_STATE {h.read(FM_STATE, 1)[0]}, files {h.read(FILES + 2, 1)[0]}, where {r.where()})')
    r.shot(tag + '_nolist')
    return None, rows


def after_load(r, tag, want, a, limit=9000):
    """B taps for the first 600 frames (the file menu's "load this?"), then the frames until the game's scene stays the same for 400
    frames outside the title, the room and the bank portal (497); returns the scene (the save's own when the load went right)"""
    from libretro_host import PAD
    last, since = None, 0
    for f in range(limit):
        w = r.where()
        sc = w[1] if w else 0
        room = bool(w) and w[1:3] == (1, 1) and w[0] == 0x0602F7D0
        # (the one room: the closing lines after the confirm need the confirm too, every 40 frames while the room runs)
        r.h.buttons = {PAD['B']} if (f < 600 and f % 100 in range(0, 3)) or (room and f % 40 in range(20, 24)) else set(); r.h.run(1); r.frame += 1
        if f % 600 == 0: O.say(f'{tag}: after the confirm, frame {f}: where {w}')
        if sc in (0, 1, 2, 3, 4, 497) and sc != want or not w: since = 0; continue
        since = since + 1 if sc == last else 0
        last = sc
        if since >= 400:
            r.run(200); r.shot(tag + '_loaded'); w = r.where()
            return w[1] if w else None
    return None


def compare(label, got, want, nchars_only=None):
    bad = 0
    for k, (ram, g) in got.items():
        m = want[k]
        dif = [ram + i for i in range(min(len(g), len(m))) if g[i] != m[i] and ram + i not in SKIP]
        by = sorted({hex((x - CHARS) % U.REC) for x in dif}) if k == 'characters' else [hex(x) for x in dif[:6]]
        O.say(f'  {label} {k}: {len(dif)} bytes differ' + (f' ({by[:10]})' if dif else ''))
        bad += len(dif)
    return bad


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--scenario', type=int, required=True, choices=(1, 2, 3))
    ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--nostate', action='store_true', help='(a switch-off image: X032 menu variables are elsewhere)')
    ap.add_argument('--save', action='store_true', help='also save at the priest and Continue after a power cycle')
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    N = a.scenario
    f0 = original(N)
    want_lay, nch = model(N, f0)
    O.say(f'all-in-one, scenario {N}: the user\'s real {f0["name"]} ({len(f0["data"])} bytes, word {struct.unpack(">I", f0["data"][8:12])[0]:#x}) '
          f'in the internal memory; the original\'s scene {struct.unpack_from(">h", f0["data"], 12 + 0x10)[0]}')
    raw = P.bram_image([(f0['name'].encode(), f0['comment'], f0['date'], f0['data'])])
    r = O.Run(a.image, [], a.out, 'a', raw)
    fr, rows = boot_continue(r, a, 'orig', N)
    O.check(fr is not None, 'Continue\'s list reached')
    O.check(any(nm == f0['name'] and wd >> 4 == WORD[N] >> 4 for nm, wd, *_ in rows), f'the original {f0["name"]} listed (word {WORD[N]:#x} family)')
    if fr is None: return finish(a)
    want_scene = struct.unpack_from('>h', f0['data'], 12 + 0x10)[0]
    sc = after_load(r, 'orig', want_scene, a)
    O.check(sc is not None, f'the original loaded: scene {sc}')
    O.check(sc == want_scene, f'the scene is the save\'s ({sc} vs {want_scene})')
    W = {'game state': (GS, want_lay[12:12 + 0x1A0]), 'flags': (FLAGS, want_lay[0x1AC:0x1AC + 0x200]),
         'characters': (CHARS, want_lay[U.CHARS_AT:U.CHARS_AT + nch * U.REC])}
    got = {'game state': (GS, r.h.read(GS, 0x1A0)), 'flags': (FLAGS, r.h.read(FLAGS, 0x200)), 'characters': (CHARS, r.h.read(CHARS, nch * U.REC))}
    bad = compare('original', got, {k: v[1] for k, v in W.items()})
    word = struct.unpack('>I', r.gs(0, 4))[0]
    O.say(f'game state word after the load {word:#x}')
    O.check(bad == 0, 'the original\'s logic in RAM equals the model (S3: the file; S1 / S2: widened)')
    if not a.save: return finish(a)
    # 2. save at the priest (the game resumes in his menu)
    h = r.h
    def settle(limit=3000, idle=40):
        n = 0
        for k in range(limit):
            st = npc_visit.text_state(h)
            r.run(1, ('B',) if st else ())
            n = 0 if st else n + 1
            if n >= idle: return k
        return None
    settle(); r.shot('menu')
    r.tap('DOWN', 20); r.tap('B', 10)
    settle(); r.shot('records')
    saved = logic(h, 60)
    for t in range(40):
        r.run(3, ('B',)); r.run(90)
        bw = h.r32(BUF_WORD)
        if 0x06000000 <= bw < 0x06100000 and h.read(bw + U.MARK_AT, 4) == b'SF3D' and h.r32(bw + 4): break
    r.run(200); r.shot('saving'); settle(); r.shot('saved')
    buf = h.r32(BUF_WORD)
    ok = 0x06000000 <= buf < 0x06100000
    bw = h.r32(buf + 8) if ok else None
    mark = h.read(buf + U.MARK_AT, 4) if ok else None
    size = h.r32(buf) + 8 if ok else None
    name = h.read(SYS, 13)[:11].split(bytes(1))[0]
    O.say(f'saved: buffer word {bw if bw is None else hex(bw)}, mark {mark!r}, size {size} (unified {U.size()}), slot {name!r}')
    place = h.read(buf + U.PLACE_AT, U.PLACE).split(bytes(1))[0] if ok else None
    O.say(f'the saved place name: {place!r}')
    if N in (1, 2): O.check(place == b'Saraband Church', f'the place name is the S2 bank text ({place!r})')
    O.check(ok and bw == WORD[N] and mark == b'SF3D', f'the save is a unified file with the scenario\'s word {WORD[N]:#x}')
    O.check(name.startswith(f'SF3DEF{N}_'.encode()), f'the save is named SF3DEF{N}_nn ({name!r})')
    raw2, fs = r.bram_files()
    O.say('backup RAM: ' + ', '.join(f'{k} ({v["size"]} bytes)' for k, v in sorted(fs.items())))
    O.check(f0['name'] in fs and name.decode() in fs, 'the memory holds the original and the new file')
    O.check(fs.get(f0['name'], {}).get('data') == f0['data'], 'the original file is unchanged')
    # 3. power cycle (the memory kept), Continue: the newest file first
    h.lib.retro_reset()
    r.frame = 0
    fr, rows = boot_continue(r, a, 'cycle', N)
    O.check(fr is not None and rows and rows[0][0] == name.decode(), f'after the power cycle Continue lists {name.decode()} first ({rows[:2]})')
    sc = after_load(r, 'cycle', want_scene, a)
    O.check(sc == want_scene, f'the unified file loaded into the same scene ({sc})')
    now = logic(h, 60)
    bad = compare('cycle', now, {k: v[1] for k, v in saved.items()})
    O.check(bad == 0, 'the logic after the power cycle equals the logic at the save')
    return finish(a)


def finish(a):
    ok = bool(O.checks) and all(O.checks)
    O.say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
