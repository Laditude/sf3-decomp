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
import battle_prep_play as BP

SYS, BUF_WORD = 0x0602D38C, 0x06097C54
RECS, FILES, FM_STATE, FM_SCEN = 0x06099CE0, 0x0609F9F0, 0x06090089, 0x0609008C
GS, FLAGS, CHARS = 0x06030C50, 0x06030FA0, 0x06033BE0
# the user's real saves, each made at a priest (the game resumes in his menu): S1's first save (scene 44), S2's Ch1 (scene 54), S3's Ch1 (scene 44)
SRC = {1: ('saves/ExternalBackupRAM - 1 - Beginning thru Battle 12.bin', 'SFORCE31_01'), 2: ('saves/ExternalBackupRAM-Sc2-Ch1.bin', 'SFORCE32_04'),
       3: ('incoming/saves_2026-11-02/ExternalBackupRAM-Sc3-Ch1.bin', 'SFORCE33_02')}
WORD = {1: 0xF310, 2: 0xF321, 3: 0xF331}
# compared regions (name, RAM, offset in the S3-layout file, bytes); the play time, +0xFD, the scene's words, flags 0x200-0x2FF and the
# loop's flag bytes are the scene's own (emu/save_unified_play.py's SKIP); flags 0x100-0x11F (0x06030FC0-3) are the scene's run flags (a white fade, its sound, ENGINE_NOTES 2539):
# the scene sets and clears them as it starts, so the file's and the resumed scene's differ by bytes in S1 (FC0), S2 (FC0 bit 7), S3 (FC0, FC2)
SKIP = set(range(GS + 4, GS + 8)) | {GS + 0xFD} | set(range(GS + 0x10, GS + 0x28)) | set(range(0x06030FE0, 0x06031000)) | set(range(0x06030FC0, 0x06030FC4))
MENU = 3660
ORIG_CUT = 4500          # bytes kept of each stand-in original (--originals 2 / 3): 4500 + 32 -> 79 blocks of 58 (the Definitive unified file is 23,120 bytes = 400 blocks: 3 stand-ins take 2 rounds, 2 take 1)


def original(n):
    fn, nm = SRC[n]
    f = [x for x in U.bram_files(open(os.path.join(WORK, fn), 'rb').read()) if x['name'] == nm][0]
    return f


# the owner's three lines (3 Dec 2026, US6 B), as wording.xlsx game.save.replace.*
LINES = ('Not enough room in storage.', 'Which save do you want to overwrite?', 'This save will be permanently lost')
_TXT = []


def win_lines(r, cx, cy):
    """the text of X003's window at (cx, cy) decoded from its elements' glyph textures in VDP1 memory (not the screenshot): [(y, text)]
    top to bottom, a space where the gap between two characters is a space wide; None when no such window is open. Also the window's
    width and the right edge of the text (x of its last character + its width, window-relative as the elements are placed)"""
    h = r.h
    w = BP.find_window(h, cx, cy)
    if not w: return None
    if not _TXT: _TXT.append(BP.Text(h))
    txt = _TXT[0]
    vram = BP.beetle_vram1(BP.state_sections(h.state_bytes()))
    rows = {}
    for e in BP.elems(h, w):
        if e['type'] != 1: continue
        code = txt.by_tex.get(BP.tex_rows(vram, e['tex'] * 8))
        rows.setdefault(e['y'], []).append((e['x'], code))
    out, right = [], 0
    for y in sorted(rows):
        s, px = '', None
        for x, c in sorted(rows[y]):
            if px is not None and x - px >= txt.width(32): s += ' ' * max(1, (x - px) // txt.width(32))
            s += chr(c) if c else '?'
            px = x + txt.width(c) if c else x
        out.append((y, s)); right = max(right, px - min(x for x, _ in rows[y]))
    return out, h.r16(w + 8), right


def rows_ok(lw, names):
    """the list window as the game's Load list draws it (x032_fm_rows; 4 Dec 2026: the offer's list in a_08_offer_shown.png and the
    Load list in a_02_orig_list.png look alike): two lines a row, the leader's name, then the play time 'h: mm'; names = the records'"""
    import re
    if lw is None: return False
    t = [s for _, s in lw[0]]
    return bool(t) and t[0::2] == names[:4] and len(t[1::2]) == len(t[0::2]) and all(re.fullmatch(r'\d+: \d\d', s) for s in t[1::2])


def oblocks(d):
    """an original's blocks in the internal memory, as P.bram_image lays it (58 * k >= len + 32)"""
    return -(-(len(d) + 32) // 58)


def ublocks(n):
    """the unified file's blocks, as the game asks for them (save_unified.h SU_BLOCKS: a 30-byte entry, 58 of each 64 bytes)"""
    return (n + 30 + 57) // 58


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


def left_out(x):
    """True when RAM address X (a character record's byte) is in a field group the unified file leaves out unless a mod keeps it
    (save_unified.KEEP_GROUPS: the names of non-heroes, specials, turns / regeneration, resistances, element, weapon and accessory types,
    the class row's rest): load rebuilds them from the class row / the text (docs/SAVE_FORMAT.md 11.8 (1)), so a record built from an
    S1 / S2 original's own values may differ there after the file round trip; also X002's stat recompute's bytes (U.RECOMPUTE: +0x2A, +0x2B,
    +0x85-+0x94, +0xA6, +0xAA, +0xAB, +0xAE), which su_rebuild writes again on every load (save_unified.h: 'rebuilt on load')"""
    c, o = divmod(x - CHARS, U.REC)
    if o in U.RECOMPUTE: return True
    return any(a <= o < a + n and (who == 'all' or c not in U.HEROES) for _, _, runs, who in U.KEEP_GROUPS for a, n in runs)


def compare(label, got, want, skip_left_out=False):
    bad = 0
    for k, (ram, g) in got.items():
        m = want[k]
        dif = [ram + i for i in range(min(len(g), len(m))) if g[i] != m[i] and ram + i not in SKIP]
        lo = [x for x in dif if skip_left_out and k == 'characters' and left_out(x)]
        dif = [x for x in dif if x not in lo]
        by = sorted({hex((x - CHARS) % U.REC) for x in dif}) if k == 'characters' else [hex(x) for x in dif[:6]]
        vals = [f'{x:#x}: {g[x - ram]:#04x} vs {m[x - ram]:#04x}' for x in dif[:6]] if k != 'characters' else []
        O.say(f'  {label} {k}: {len(dif)} bytes differ' + (f' ({by[:10]}; got vs want {vals})' if dif else '')
              + (f' (not counted: {len(lo)} bytes the load rebuilds: the left-out class-row groups and the stat recompute)' if lo else ''))
        bad += len(dif)
    return bad


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--scenario', type=int, required=True, choices=(1, 2, 3))
    ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--nostate', action='store_true', help='(a switch-off image: X032 menu variables are elsewhere)')
    ap.add_argument('--save', action='store_true', help='also save at the priest and Continue after a power cycle')
    ap.add_argument('--replace', choices=('yes', 'no'), help='(US3 B) the memory has no room beside the original: the game offers to write the unified save over '
                    'the original; answer yes (the unified file is written, the original removed) or no (nothing written, nothing deleted). Needs --save')
    ap.add_argument('--dummy', type=int, default=0, metavar='BLOCKS', help='another file of this many blocks in the memory (SYNTHETIC content: zeros; its '
                    'size is what counts), to test the block arithmetic: the offer is made only when the free blocks plus the original blocks reach the '
                    'unified file blocks, 326')
    ap.add_argument('--originals', type=int, default=1, choices=(1, 2, 3), help='(US5 B) how many original saves are in the memory when the save is made. 1: the '
                    'real original of the scenario. 2 / 3: SYNTHETIC stand-ins (each real original, its bytes cut to %d, 79 blocks: two real originals never leave room for the unified file '
                    'by deleting one of them; SYNTHETIC memory put in place after the real one was loaded), one per scenario, newest first in the order scenario N, then the '
                    'next ones' % ORIG_CUT)
    ap.add_argument('--pair', action='store_true', help='(US7 B) the memory holds the REAL originals of this scenario and the next one whole (S1 224 + S2 281 = 505 of 510 blocks: '
                    'neither alone makes room, both do): the list holds both; the first pick is deleted and the list comes again with the other, which is picked (row 0) and deleted. '
                    'SYNTHETIC only in that the memory is put in place after the real original was loaded (a swap of the same two real files). Needs --replace yes')
    ap.add_argument('--pick', type=int, default=0, help='the list row (0 = the first, newest) the player picks')
    ap.add_argument('--expect', choices=('offer', 'none'), help='with --dummy: whether the offer must appear (default: offer when --replace, else none)')
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    N = a.scenario
    f0 = original(N)
    want_lay, nch = model(N, f0)
    O.say(f'all-in-one, scenario {N}: the user\'s real {f0["name"]} ({len(f0["data"])} bytes, word {struct.unpack(">I", f0["data"][8:12])[0]:#x}) '
          f'in the internal memory; the original\'s scene {struct.unpack_from(">h", f0["data"], 12 + 0x10)[0]}')
    files = [(f0['name'].encode(), f0['comment'], f0['date'], f0['data'])]
    if a.dummy: files.append((b'DUMMYFILE', b'DUMMY', f0['date'], bytes(a.dummy * 58 - 32)))      # blocks: 58 * k >= len + 32 (bram_image)
    raw = P.bram_image(files)
    O.say(f'the memory: {len(files)} file(s), {sum(-(-(len(d) + 32) // 58) for _, _, _, d in files)} of 510 blocks used')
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
    # 2. save at the priest. The real saves were made at a priest: the load resumes in his conversation (the lines run out, the screen fades
    # in on the church, the leader beside him; 2 Dec 2026, x1-x6 explorations), so the road is: the lines, the fade, talk (R), his menu, Save
    # (DOWN, B), "make a record?" Yes (B), New (B), System (B), the memory.
    h = r.h
    import ctypes as C
    def settle(limit=3000, idle=40):
        n = 0
        for k in range(limit):
            st = npc_visit.text_state(h)
            r.run(1, ('B',) if st else ())
            n = 0 if st else n + 1
            if n >= idle: return k
        return None
    settle(); r.run(500); r.shot('church')
    r.tap('R', 20); settle(); r.shot('menu')
    r.tap('DOWN', 20); r.tap('B', 10)
    settle(); r.shot('records')
    saved = logic(h, 60)
    synth = []
    if a.pair:
        for i in range(2):
            n_ = (N - 1 + i) % 3 + 1
            f_ = f0 if n_ == N else original(n_)
            synth.append((f_['name'].encode(), f_['comment'], f0['date'] - 1000 * i, f_['data']))
        L_ = h.lib; L_.retro_get_memory_data.restype = C.c_void_p
        C.memmove(L_.retro_get_memory_data(0), P.bram_image(synth), 0x8000)
        files = synth
        O.say(f'the memory now holds the real originals {[x[0].decode() for x in files]} whole ({sum(-(-(len(x[3]) + 32) // 58) for x in files)} of 510 blocks; the second file is a REAL original put in by a swap)')
    if a.originals > 1:
        # SYNTHETIC: the memory with 2 or 3 stand-in originals (the scenarios' real files cut short), newest first, in place of the real one
        for i in range(a.originals):
            n_ = (N - 1 + i) % 3 + 1
            f_ = f0 if n_ == N else original(n_)
            synth.append((f_['name'].encode(), f_['comment'], f0['date'] - 1000 * i, f_['data'][:ORIG_CUT]))
        L_ = h.lib; L_.retro_get_memory_data.restype = C.c_void_p
        C.memmove(L_.retro_get_memory_data(0), P.bram_image(synth), 0x8000)
        files = synth
        O.say(f'SYNTHETIC: the memory now holds {a.originals} stand-in originals {[x[0].decode() for x in files]} ({ORIG_CUT} bytes of each real file), newest first')
    def marked():
        bw = h.r32(BUF_WORD)
        return 0x06000000 <= bw < 0x06100000 and h.read(bw + U.MARK_AT, 4) == b'SF3D' and h.r32(bw + 4)
    # (a) with the original in the internal memory the Saturn has no room (the original S1 224 / S2 281 / S3 421 blocks + the unified file's
    # 326 > 510: one Definitive save per memory, docs/SAVE_FORMAT.md 11.6 (2)): the game's own "Insufficient memory to save record" is the
    # expected answer; the memory stays as it was.
    refused, offer = True, False
    free_at, deleted, free_left = [], [], None
    want_offer = (a.expect or ('offer' if a.replace else 'none')) == 'offer'
    def offered():                          # the offer's help window (the first two lines) is open: its text decoded from VDP1
        w_ = win_lines(r, 0xA0, 0xCA)
        return bool(w_) and w_[0] and w_[0][0][1] == LINES[0]
    for t in range(40 if a.replace or a.dummy or a.originals > 1 or a.pair else 8):
        r.run(3, ('B',)); r.run(90)
        if marked(): refused = False; break
        if offered(): offer = True; break
    r.shot('offer' if offer else 'refused')
    raw1, fs1 = r.bram_files()
    O.say(f'with the original in the memory: the offer is {"shown" if offer else "not shown"}; the save is {"written" if not refused else "not written"}; files {sorted(fs1)}')
    if a.replace or a.dummy:
        O.check(offer == want_offer, f'the offer {"appears" if want_offer else "does not appear"} (free blocks + the original blocks {"reach" if want_offer else "fall short of"} the unified file\'s)')
    if offer:
        r.run(30); r.shot('offer_shown')
        hw = win_lines(r, 0xA0, 0xCA)
        O.say(f'the help window (VDP1 characters decoded): {hw}')
        O.check(hw is not None and [t for _, t in hw[0]] == [LINES[0], LINES[1]], f'the help window reads the lines 1 and 2 as worded: {LINES[0]!r} / {LINES[1]!r}')
        O.check(hw is not None and hw[2] <= hw[1], f'the longest line ({hw[2]} px) fits the window ({hw[1]} px wide, sized to the text)')
        n_files = len(files)
        def list_check(tag, left):
            lw = win_lines(r, 51, 92)
            recs = h.r32(0x060900AC)
            names = [h.read(h.r32(recs + 4 * i) + 12, 14).split(bytes(1))[0].decode('latin-1') for i in range(len(left))]
            O.say(f'{tag}the list window (VDP1 characters): {lw}; the list records name the leaders {names}; FILES[2] = {h.read(FILES + 2, 1)[0]}')
            O.check(h.read(FILES + 2, 1)[0] == len(left), f'{tag}the list holds {len(left)} original(s) (FILES[2])')
            shown[:] = [row_file(i) for i in range(len(left))]
            O.check(rows_ok(lw, names), f'{tag}the list window shows the leader names as the game lists saves (the Load list rows: a name line, then its play time line)')
        def row_file(i):
            # the file a list row stands for, from the game's own record (+0 its file name; the rows of broken stand-ins all read
            # UNKNOWN, and the game orders them its own way, not as the memory was laid out: 4 Dec 2026, usv7_three_s2_p1)
            # (read while the list is up: the record's first 11 bytes; kept in shown[] for the answer, when the list is closed)
            return h.read(h.r32(h.r32(0x060900AC) + 4 * i), 11).split(bytes(1))[0].decode('latin-1')
        shown = []
        list_check('', files)
        O.say(f'the list rows are the files {shown}')
        dn = [(f_[0].decode(), f_[3]) for f_ in files]
        O.check(all(nm in fs1 and fs1[nm]['data'] == d for nm, d in dn), 'before the answer every original is still in the memory, unchanged')
        for _ in range(a.pick): r.tap('DOWN', 12)
        # (the list takes no input while the newly highlighted file's details and faces load, as on the Load list: wait them out;
        # 20 frames lost the confirm of a pick of a real file's row in us8_pair_s1_p1, 4 Dec 2026, a_09_picked.png without faces)
        r.run(150); r.shot('picked')
        O.check(h.read(FILES + 4, 1)[0] == a.pick, f'the cursor is on list row {a.pick} (FILES[4])')
        pn = shown[a.pick]
        r.tap('B', 8); r.run(60); r.shot('lost_line')
        lb = win_lines(r, 0xA0, 0xB6)
        O.say(f'the label window: {lb}')
        O.check(lb is not None and [t for _, t in lb[0]] == [LINES[2]] and lb[2] <= lb[1], f'the picked save asks line 3 as worded: {LINES[2]!r}')
        O.check(win_lines(r, 0xA0, 0xCA) is None, 'the help window is closed when the label is up')
        if a.replace == 'no':
            r.tap('RIGHT', 4); r.run(10); r.shot('offer_no_cursor'); r.tap('B', 4); r.run(400); r.shot('offer_no')
            O.check(win_lines(r, 0xA0, 0xB6) is None and win_lines(r, 51, 92) is None, 'No: the label and the list are closed (back in the save menu)')
            raw3, fs3 = r.bram_files()
            O.check(sorted(fs3) == sorted(fs1) and all(fs3[k]['data'] == fs1[k]['data'] for k in fs3), 'No: nothing written, nothing deleted (every file as before)')
            O.check(not marked(), 'No: the buffer holds no unified save')
            return finish(a)
        if a.replace == 'yes':
            # (US7 B) each Yes deletes the pick; while the memory is still short the game offers the list again (the rest), row 0
            # picked from round 2 on. How many rounds follows from the blocks: checked after the save, when the file's size is known
            left, pick, rnd = list(files), a.pick, 1
            while True:
                free_at.append(510 - sum(oblocks(x[3]) for x in left))
                pn_ = shown[pick]
                r.run(3, ('B',)); r.run(90)
                O.check(pn_ not in r.bram_files()[1], f'round {rnd}: the picked original {pn_} is deleted')
                deleted.append(pn_); left = [x for x in left if x[0].decode() != pn_]
                again = False
                for t in range(40):
                    if marked(): break
                    if offered(): again = True; break
                    r.run(30)
                if not again or not left: break
                rnd += 1; pick = 0
                r.run(30); r.shot(f'offer_again_{rnd}')
                O.say(f'round {rnd}: the list comes again')
                list_check(f'round {rnd}: ', left)
                r.tap('B', 8); r.run(60); r.shot(f'lost_line_{rnd}')
                lb2 = win_lines(r, 0xA0, 0xB6)
                O.check(lb2 is not None and [t for _, t in lb2[0]] == [LINES[2]], f'round {rnd}: the third line asks again')
            free_left = 510 - sum(oblocks(x[3]) for x in left)
            for t in range(40):
                r.run(3, ('B',)); r.run(90)
                if marked(): refused = False; break
            O.check(not refused, 'Yes: the game was saved into the buffer (the unified file)')
        else:
            return finish(a)
    elif a.replace or a.dummy:
        raw3, fs3 = r.bram_files()
        O.check(sorted(fs3) == sorted(fs1) and all(fs3[k]['data'] == fs1[k]['data'] for k in fs3), 'no offer: the memory as it was (the refusal stands)')
        return finish(a)
    if refused:
        O.check(sorted(fs1) == sorted(x[0].decode() for x in files) and fs1[f0['name']]['data'] == f0['data'], 'the refused save left the memory as it was (the original only, unchanged)')
        # (b) the player erases the original (or moves it to a cartridge): SYNTHETIC step, the file removed from the core's memory
        L = h.lib; L.retro_get_memory_data.restype = C.c_void_p
        blank = bytearray(0x8000); blank[:64] = b'BackUpRam Format' * 4
        C.memmove(L.retro_get_memory_data(0), bytes(blank), 0x8000)
        O.say('SYNTHETIC: the original erased from the internal memory (the memory as an erase leaves it), the save tried again')
        for t in range(40):
            r.run(3, ('B',)); r.run(90)
            if marked(): break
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
    O.check(ok and bw == WORD[N] and mark == b'SF3D', f'the save is a unified file with the scenario word {WORD[N]:#x}')
    O.check(name.startswith(f'SF3DEF{N}_'.encode()), f'the save is named SF3DEF{N}_nn ({name!r})')
    raw2, fs = r.bram_files()
    O.say('backup RAM: ' + ', '.join(f'{k} ({v["size"]} bytes)' for k, v in sorted(fs.items())))
    replaced = a.replace == 'yes'
    pn = (deleted[0] if deleted else files[a.pick][0].decode()) if replaced else f0['name']
    if replaced and name.decode() in fs:
        need = ublocks(fs[name.decode()]['size'])
        O.say(f'US7 B rounds: the unified file {fs[name.decode()]["size"]} bytes = {need} blocks; deleted in order {deleted}; free blocks before each '
              f'deletion {free_at}, after the last {free_left}')
        O.check(bool(free_at) and free_at[0] + sum(oblocks(f_[3]) for f_ in files) >= need, 'the offer was due: the free blocks with every original reach the file\'s')
        O.check(bool(free_at) and all(f_ < need for f_ in free_at) and free_left is not None and free_left >= need,
                'the list came again exactly while the memory was short (free < the file\'s blocks before each deletion, enough after the last)')
        O.check(all(d_ not in fs for d_ in deleted), f'every confirmed pick is deleted ({deleted})')
        O.check(all(f_[0].decode() in fs and fs[f_[0].decode()]['data'] == f_[3] for f_ in files if f_[0].decode() not in deleted),
                f'every original not picked ({[f_[0].decode() for f_ in files if f_[0].decode() not in deleted]}) is still there, byte for byte')
    if a.pair:
        O.check(name.decode() in fs and all(f_[0].decode() not in fs for f_ in files), f'US7 B: both originals {[f_[0].decode() for f_ in files]} are deleted, the new file {name.decode()} is there')
        replaced = False; refused = True
        O.check(len(fs) == 1, f'the memory holds only the unified file ({sorted(fs)})')
    else:
      O.check(name.decode() in fs and (refused or (pn not in fs if replaced else f0['name'] in fs)),
            'the memory holds the new file' + (f' and not the picked original {pn} (replaced)' if replaced else ('' if refused else ' and the original')))
    if a.dummy: O.check('DUMMYFILE' in fs, 'the other file is still there')
    # 3. power cycle (the memory kept), Continue: the newest file first
    h.lib.retro_reset()
    r.frame = 0
    fr, rows = boot_continue(r, a, 'cycle', N)
    O.check(fr is not None and rows and rows[0][0] == name.decode(), f'after the power cycle Continue lists {name.decode()} first ({rows[:2]})')
    sc = after_load(r, 'cycle', want_scene, a)
    O.check(sc == want_scene, f'the unified file loaded into the same scene ({sc})')
    now = logic(h, 60)
    bad = compare('cycle', now, {k: v[1] for k, v in saved.items()}, skip_left_out=True)
    O.check(bad == 0, 'the logic after the power cycle equals the logic at the save')
    return finish(a)


def finish(a):
    ok = bool(O.checks) and all(O.checks)
    O.say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(O.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
