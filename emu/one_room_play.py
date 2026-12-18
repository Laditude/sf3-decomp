"""The one Gabriel's room (28 Nov 2026, DECISIONS round 52; decomp/s3/scenes/x1dream.c, decomp/s3/campsel.c) in real play, on
an all-in-one Definitive image: from power-on, the title, Start, S3's Gabriel's room (scene 1.1) where S1's five wake-up lines
play, the Begin / Load / Erase / Copy menu, Begin opening the Campaign select, the chosen campaign's own lines in the same
room, the three name entries, the farewell and the fade into that campaign.

    python -I emu/one_room_play.py IMAGE.cue OUT --case s1|s2|s3|sync|cancel|lock|load2|load3|instant|q2|q3|q3imp|q3imp2|s2imp|
        begin1|begin2|begin3|beginno2|beginno3|cmpimp [--frames N] [--snaps NEW OLD]

  s1 s2 s3 sync   the campaign's whole opening; the message ids read from X003's open message (0x0603B6E0, the stream's
                  place in the room's text bank, mapped to ids through the image's X5DREAM) and the scene numbers from the
                  game state; the last scene must be the campaign's first (S3 0x2B on S3's table, S1 38 and S2 / the cut 46
                  on the bank's own table); the room must stay the one scene (1.1 on S3's table) until the fade
  cancel          B on the list: back to the menu (the list closed, scene 1.1 kept, the choice byte 0), Begin again: the list
                  opens again
  lock            the confirm held from the moment the list opens (CAMPSEL_LOCK, 40 game waits since 30 Nov 2026, round 57 IN12): the
                  list stays open and nothing is chosen during the lock; the button still held after it chooses
  q2 q3           S2 / S3 with no earlier save in the memory (30 Nov 2026, round 57 IN10): after the three names the yes / no prompt
                  0x96E, Yes, S3's questions (S2: the S1 part only, ids 0x96F-0x980 on an all-Yes path; S3 on to 0x990), S3's
                  no 'name everyone?' (0x99E, 0x9A0-0x9A3 never shown: dropped, round 61 RM1), then the farewell
  q3imp           S3 with the user's complete S1 save in the memory, Yes to the earlier-game prompt: no question is asked
  q3imp2 s2imp    (the per-campaign route, images before 18 Dec 2026 / b75bd1c9) q3imp with the complete S2 save; s2imp: S2 chosen with
                  the complete S1 save; both write OUT/snap_<case>.json at the first frame of the campaign's first scene
  begin1 begin2   (18 Dec 2026, IN5r A) the complete S1 / S2 save in the memory: Begin asks 0x96D before any list, Yes, the first
                  record: S2's import (its nine lines, S2's first scene 46, CAMPSEL_IMPORT 1) / S3's (0x9AA-0x9B2); no list, no
                  told lines; OUT/snap_<case>.json as q3imp2 / s2imp write theirs
  begin3          the complete S3 save alone: no question, the list opens at once
  beginno2 beginno3  the S1 save, No: the list opens; S2 / S3 chosen: its told lines, no earlier-game question after the list
  cmpimp          --snaps NEW OLD: begin1's snapshot against s2imp's on the base image (begin2's against q3imp2's)
  load2 load3     Load of the real Scenario 2 / Scenario 3 save from Work/saves (internal memory): S1's closing pair (0x9E2,
                  0x9E3, not S3's 0x9B3 / 0x9B4; since round 58 IN9 with the leader's name code {0010}, the leader of the save,
                  GS+0x100: Medion 0x14 / Julian 7 here) and the fade into the save's own scene
  s2 s3           (round 57 IN10) the yes / no prompt 0x96E answered No: no question, the farewell follows at once
  sync            (round 58 IN9) the farewell is S2's own line naming Medion ({0011}{0015}, unit 0x14)
  instant         Message Speed Instant (GS + 0xFC = 4) through the whole of --case-like s3 opening: the messages end at their own
                  pages (the textbug fix), the sequence of ids as with Normal
Writes OUT/report.txt and screenshots; exit 0 when every check passes."""
import os, sys, re, argparse, struct, bisect
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import config_page_play as C                       # noqa: E402
from campsel_nav import list_open, CHOICE          # noqa: E402
from campsel_shots import block                    # noqa: E402

GSP, TABLE, S3_TABLE, STREAM = 0x0602A054, 0x06030260, 0x0602F7D0, 0x0603B6E0
RL_S1, RL_S2, RL_SYNC = 0x9CE, 0x9E5, 0x9FF
# the ids each campaign's opening must show, in order (x1dream.c: wake-up, told, the three name entries, farewell)
WAKE = [RL_S1 + k for k in range(5)]
S1_OPEN = [RL_S1 + 5 + k for k in range(7)] + [RL_S1 + 12 + k for k in range(6)] + [RL_S1 + 18, RL_S1 + 19]
S2_OPEN = [RL_S2 + k for k in range(7)] + [RL_S2 + 8 + k for k in range(6)] + [RL_S2 + 14, RL_S2 + 15]
S3_OPEN = [0x991 + k for k in range(7)] + [0x998 + k for k in range(6)] + [0x9A8, 0x9A9]
SYNC_OPEN = [RL_SYNC + k for k in range(7)] + S2_OPEN[7:]   # 13 Dec 2026: the owner's told block 0x9FF-0xA05, then S2's names and farewell (round 58 IN9: S2's own farewell, naming Medion)
EXPECT = {'s1open': (S1_OPEN, 39, 'bank'), 's1': (S1_OPEN, 39, 'bank'), 's2': (S2_OPEN, 46, 'bank'), 's3': (S3_OPEN, 0x2B, 's3'), 'sync': (SYNC_OPEN, 46, 'bank')}
DOWNS = {'s1': 0, 's2': 1, 's3': 2}


def id_map(cue):
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', 'text'))
    import x5lib
    from iso import Iso
    iso = Iso(x5lib.track1(cue))
    f = [e for e in iso.walk() if e['name'] == 'X5DREAM.BIN' and '/' not in e['name']][0]
    x = x5lib.X5(iso.read(f['lba'], f['size']), 'X5DREAM')
    return [0x00200000 + o + 1 for o in x.str_offsets], len(x.strings)


def prompt_units(cue, ids):
    """the unit each of the room's 'is this name okay?' lines names: its name code 0x11 takes unit + 1 (S3's table: 0 Synbios,
    0x14 Medion, 7 Julian, 0x1F Gracia); the line S2's disc holds for its third man asks for 0x1F, which is Julian only on S2's table"""
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', 'text'))
    import x5lib
    from iso import Iso
    iso = Iso(x5lib.track1(cue))
    f = [e for e in iso.walk() if e['name'] == 'X5DREAM.BIN' and '/' not in e['name']][0]
    x = x5lib.X5(iso.read(f['lba'], f['size']), 'X5DREAM')
    out = []
    for i in ids:
        s = list(x.strings[i])
        s = s[:s.index(0)] if 0 in s else s
        out.append([s[k + 1] - 1 for k in range(len(s) - 1) if s[k] == 0x11])
    return out


def line_units(cue, i):
    """the name codes of one room line: ([units named by code 0x11 (param - 1)], whether it has the leader code 0x10)"""
    sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', 'text'))
    import x5lib
    from iso import Iso
    iso = Iso(x5lib.track1(cue))
    f = [e for e in iso.walk() if e['name'] == 'X5DREAM.BIN' and '/' not in e['name']][0]
    x = x5lib.X5(iso.read(f['lba'], f['size']), 'X5DREAM')
    s = list(x.strings[i]); s = s[:s.index(0)] if 0 in s else s
    return [s[k + 1] - 1 for k in range(len(s) - 1) if s[k] == 0x11], 0x10 in s


class Play:
    def __init__(self, a, tag, raw=None):
        self.a, self.tag = a, tag
        self.r = C.Run(a.cue, a.out, tag, raw=raw)
        self.h = self.r.h
        self.ids, self.n = id_map(a.cue)
        self.seq, self.last, self.scenes = [], None, []
        self.lastw = None
        self.entries = []                            # the name entries seen: (frame, the name the record held, units holding that name)
        self._ent_open = False
        from iso import Iso
        import x5lib
        iso = Iso(x5lib.track1(a.cue))
        f = [e for e in iso.walk() if e['name'] == 'X1DREAM.BIN' and '/' not in e['name']][0]
        self.room_code = iso.read(f['lba'], f['size'])[0x5D0:0x5D0 + 64]       # S3's room's first code at 0x0605E5D0 (the image's)

    def in_room(self):
        return self.h.read(0x0605E5D0, 64) == self.room_code

    def where(self):
        return self.r.where()

    def msg(self):
        v = self.h.r32(STREAM)                       # the stream's place moves while a line is read: the last string start before it
        if not 0x00200000 < v < 0x00210000: return None
        i = bisect.bisect_right(self.ids, v) - 1
        return i if i >= 0 and v - self.ids[i] < 300 else None

    def arm_names(self):
        """from here on, find which units reach X032's name entry (export 0, 0x06088000): every unit's record gets the name
        "Znn" (nn its id in decimal) now, and the entry, which copies the record's name into its work area padded with blanks
        (ENTRY_OLD), is read from RAM by that pattern; the entry's own place moves with the relink"""
        for u in range(60):
            self.h.write(0x06033BE0 + 0xB0 * u, b'Z%02d' % u + bytes(9))
        self.armed = True

    def name_entry(self):
        if not getattr(self, 'armed', False) or self.r.frame % 3: return
        m = re.search(rb'Z(\d\d) {9}', self.h.read(0x06080000, 0x30000))
        if m:
            u = int(m.group(1))
            if not self.entries or self.entries[-1][1] != u: self.entries.append((self.r.frame, u))

    def step(self, buttons=()):
        self.r.run(1, buttons)
        self.name_entry()
        m = self.msg()
        if m is not None and m != self.last:
            self.seq.append((self.r.frame, m))
            self.last = m
        w = self.where()
        if w and w != self.lastw:
            self.scenes.append((self.r.frame, w))
            self.lastw = w
            self.r.shot(f'scene_{w[1]:02X}_{w[2]}')

    def run(self, n, buttons=()):
        for _ in range(n): self.step(buttons)

    def tap(self, b, wait=12):
        self.run(4, (b,)); self.run(wait)

    def boot_to_room(self, limit=15000):
        for f in range(limit):
            w = self.where()
            self.step(('START',) if f > 900 and f % 120 in range(60, 64) and not (w and w[1:3] == (1, 1)) else ())
            if w and w[1:3] == (1, 1) and w[0] == S3_TABLE: return f
        return None

    def ids_seen(self):
        return [m for _, m in self.seq]

    def page_wait(self):
        """X003's first text stream (0x0603C160: window, x, y, code index, ...) is at a page's end waiting for the button
        (code 1 or 2 at TEXT_BUF 0x0603C660 + 2 index; x003.c x003_task)"""
        w, idx = self.h.r32(0x0603C160), self.h.r32(0x0603C16C)
        return bool(w) and self.h.r16(0x0603C660 + 2 * (idx & 0xFF)) in (1, 2)


NAMED = {0, 0x14, 7}


def check_entries(p, case, asks):
    """only Synbios, Medion and Julian (units 0, 0x14 and 7) are asked for: the name codes of the three 'is this name okay?' lines
    (the text names the unit whose name is entered), and any unit that reaches X032's name entry (export 0) while the run answers No"""
    pu = prompt_units(p.a.cue, asks)
    C.check(pu == [[0], [0x14], [7]], f'{case}: the three prompts {[hex(a) for a in asks]} name units {pu} (want [0], [0x14], [7]; 0x1F is Gracia)')
    seq = [u for _, u in p.entries]
    C.say(f'{case}: units that reached the name entry, in order: {[hex(u) for u in seq]} (frames {[f for f, _ in p.entries]})')
    C.check(seq == [0, 0x14, 7], f'{case}: units 0, 0x14 and 7 (and only they) reach the name entry, in order: {[hex(u) for u in seq]}')


def finish(a, ok):
    C.say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(C.lines) + '\n')
    return 0 if ok else 1


def to_menu(p, limit=6000):
    """confirm tapped through the wake-up lines; after the last one is up (typed: 60 frames) one more tap closes it and the
    menu follows (Begin / Load / Erase / Copy; the cursor where the build and the saves put it: menu_cursor reads it); nothing
    is pressed after that"""
    for f in range(limit):
        p.step(('B',) if f % 40 in range(20, 24) else ())
        if p.seq and p.seq[-1][1] == WAKE[-1]:
            p.run(80)
            p.tap('B', 4)
            p.run(120)
            return f
    return None


# (15 Dec 2026) the room's menu read from the game, not assumed: X032's file menu (x032.c x032_menu_file, export 3) keeps its
# record at 0x0609F860, whose words +0..+12 point to the four icons' sprite commands (x032_icon_cmds); icon 0 Begin, 1 Load
# (the all-in-one's Continue), 2 and 3 the others. While x032_menu_run waits for the pad, the chosen icon's scale (command
# +12) pulses by 0x1000 every frame (x032_icon_spin) and the other three stay at 0xFFFF (x032_icon_focus). The pad moves to
# the icon of the direction pressed (x032_input mode 0: up 0, left 1, right 2, down 3). Where the cursor starts depends on
# the build and the saves in the memory (bf162d4b: on Continue in the all-in-one when any save exists)
FILE_MENU = 0x0609F860
MENU_DIR = ('UP', 'LEFT', 'RIGHT', 'DOWN')
MENU_NAME = ('Begin', 'Load / Continue', 'icon 2', 'icon 3')


def menu_cursor(p):
    """the icon the room menu's cursor is on (0-3), read over one frame; None when no menu is waiting for the pad (no icon pulses)"""
    icons = [p.h.r32(FILE_MENU + 4 * k) for k in range(4)]
    ok = all(0x06000000 <= c < 0x060FFFF0 for c in icons)
    a = [p.h.r32(c + 12) for c in icons] if ok else None
    p.step()
    if not ok: return None
    b = [p.h.r32(c + 12) for c in icons]
    moving = [k for k in range(4) if a[k] != b[k]]
    return moving[0] if len(moving) == 1 and all(b[k] == 0xFFFF for k in range(4) if k != moving[0]) else None


def menu_choose(p, want, limit=3000):
    """the room menu's icon `want` confirmed where the cursor is read to be on it: on another icon, want's direction is pressed
    once and the cursor read again (presses of one direction 30 frames apart: two within 1/3 s would choose, OPT_DOUBLE_PRESS_SELECT).
    Returns the frame of the confirm, None when the menu never waited for the pad or the cursor never got there"""
    start, seen = p.r.frame, None
    while p.r.frame - start < limit:
        k = menu_cursor(p)
        if k is None: continue
        if seen is None:
            seen = k
            C.say(f'room menu: the cursor starts on {MENU_NAME[k]} (icon {k}) at frame {p.r.frame}')
        if k != want:
            p.tap(MENU_DIR[want], 30)
            continue
        p.tap('B', 4)
        C.say(f'room menu: {MENU_NAME[want]} confirmed at frame {p.r.frame}')
        return p.r.frame
    C.say(f'room menu: {MENU_NAME[want]} not reached in {limit} frames (cursor first seen on {seen})')
    return None


def begin_to_list(p, limit=3000):
    """Begin chosen on the room's menu (menu_choose: by where the cursor is), then the frames until the Campaign select's list is
    up; None when not. (13 Dec 2026, bf162d4b) in the all-in-one the cursor starts on Continue when any save exists"""
    if menu_choose(p, 0, limit) is None: return None
    for f in range(limit):
        if list_open(p.h): return f
        p.step()
    return None


def run_campaign(a, case, quest=0):
    want, last_scene, table = EXPECT[case]
    p = Play(a, ('q%d' % quest) if quest else case)
    if case == 's1open': p.sampler = Sampler(p.h)
    f = p.boot_to_room()
    C.check(f is not None, f'{case}: power-on, Start: S3\'s Gabriel\'s room (scene 1.1 on S3\'s table) at frame {f}')
    if f is None: return False
    if a.instant:
        p.h.write(p.r.gsb() + 0xFC, bytes([4]))
        C.say(f'{case}: Message Speed Instant set (GS + 0xFC = 4)')
    p.run(30); p.r.shot('room')
    f = to_menu(p)
    C.check(f is not None, f'{case}: the wake-up lines {[hex(m) for m in WAKE]} said, then the menu (frame {p.r.frame})')
    wk = [m for m in p.ids_seen() if m in WAKE]
    C.check(wk == WAKE, f'{case}: the wake-up ids in order: {[hex(m) for m in wk]} (S1\'s five, disc 0x833-0x837)')
    p.run(60); p.r.shot('menu')
    f = begin_to_list(p)
    C.check(f is not None, f'{case}: Begin opens the Campaign select (frame {p.r.frame}), scene {p.where()[1:3]}')
    if f is None: return False
    p.run(170); p.r.shot('list')
    blk = os.path.join(a.out, '_CAMPSEL.BIN')
    from iso import Iso
    import x5lib
    iso = Iso(x5lib.track1(a.cue))
    fl = {e['name']: e for e in iso.walk()}
    open(blk, 'wb').write(iso.read(fl['_CAMPSEL.BIN']['lba'], fl['_CAMPSEL.BIN']['size']))
    entries = block(blk)[0]
    names = [e[3] for e in entries]
    first = next(i for i, e in enumerate(entries) if e[0] and 0x10 <= e[1] < 0x20)
    target = {'s1open': 'Scenario 1', 's1': 'Scenario 1', 's2': 'Scenario 2', 's3': 'Scenario 3', 'sync': 'Synchronology'}[case]
    d = names.index(target) - first
    for _ in range(abs(d)): p.tap('DOWN' if d > 0 else 'UP', 12)
    p.run(10); p.r.shot('list_' + case)
    p.tap('B', 4)
    chosen_at = p.r.frame
    C.say(f'{case}: {target} chosen at frame {chosen_at}')
    p.run(8)
    choice = p.h.read(CHOICE, 1)[0]
    C.check(choice == {'s1open': 0x11, 's1': 0x11, 's2': 0x12, 's3': 0x10, 'sync': 0x30}[case], f'{case}: choice byte {choice:#x}')
    w = p.where()
    C.check(w[1:3] == (1, 1) and w[0] == S3_TABLE, f'{case}: the room stays: scene {w[1]}.{w[2]} on S3\'s table (no scene change after the choice)')
    # the campaign's own lines, the name entries (Start finishes one), the farewell
    started_names = False
    asks = [want[8], want[10], want[12]]            # the three 'is this name okay?' lines: No opens X032's name entry
    shot_f = False
    for t in range(a.frames):
        w = p.where()
        m = p.msg()
        if m is not None and m in want[7:]:
            if not started_names: p.arm_names()
            started_names = True
        b = ()
        if t % 40 in range(20, 24): b = ('B',)
        # 'is this name okay?' is X011's question too (right = no, its label 0x77 / 0x78 is the last id while it is up): key on the
        # last line id shown (labels are below 0x100); No opens X032's name entry
        lastq = next((m_ for _, m_ in reversed(p.seq) if m_ >= 0x100), None)
        owed = lastq in asks and len(p.entries) <= asks.index(lastq)    # that line's No (the name entry) not yet seen
        # the yes / no after a line (0x96E) is a window of its own (0x06068090): the stream no longer shows the line's
        # place while it is up, so the answer keys on the last id shown
        last = p.seq[-1][1] if p.seq else None
        # no questionnaire: No. X011's question (0x0606B15C) takes left = yes, right = no (PAD_REPEAT 0x4000 / 0x8000) and draws its
        # label (message 0x77 / 0x78) through the stream, so the last id shown is the label, not 0x96E: answer from 0x96E seen until
        # a question (0x96F on) or the farewell is shown, and no Start while it waits
        wait_no = (not quest and case in ('s2', 's3') and 0x96E in p.ids_seen()
                   and not any(0x96F <= m_ <= 0x990 or m_ in want[13:] for m_ in p.ids_seen()))
        # (16 Dec 2026, helper s3nm) a No keyed on the question itself, not on the line before it. The question opens by itself
        # when its line is typed (the line ends in code 30, no button), and takes the confirm from 1ST's edge word 0x060214B0
        # (x011.c x011_question_input). On a fixed 40-frame clock a right pressed while the line was still up was lost, and when
        # the question opened between that right and the clock's confirm, the confirm chose Yes (the cursor's start): R7's
        # check image, Julian's question up at frame 5068, right taken by the pad at 5066, the confirm at 5076. Now: no confirm
        # while the line is up (except at a page's end, code 1 / 2), right while label 0x77 (Yes) is shown, the confirm only
        # once label 0x78 (No) is shown
        if owed or wait_no:
            if last == 0x78: b = ('B',) if t % 40 in range(20, 24) else ()
            elif last == 0x77: b = ('RIGHT',) if t % 40 in range(10, 14) else ()
            elif not p.page_wait(): b = ()
        if started_names and not wait_no and not owed and t % 240 in range(160, 164): b = ('START',)
        n_ent = len(p.entries)
        p.step(b)
        if len(p.entries) > n_ent:                       # an entry opened: Start at once, so the run's B presses type nothing
            p.run(30); p.r.shot('entry'); p.tap('START', 30)   # (typed names can match: the game then says 'same name as ...')
        if started_names and t % 240 == 150: p.r.shot('entry')
        if p.msg() == want[13] and not shot_f:           # the farewell typed out: its picture (the name shown)
            p.run(150); p.r.shot('farewell'); shot_f = True
        if want[-1] in p.ids_seen() and t > 100 and not p.in_room() and p.where()[1] == last_scene: break
    p.run(60); p.r.shot('after')
    got = [m for m in p.ids_seen() if m not in WAKE]
    C.say(f'{case}: low ids shown (window labels etc.): {[(f_, hex(m_)) for f_, m_ in p.seq if m_ < 0x100][:12]}')
    ids = [m for m in got if m in want]
    ok_seq = []
    for m in got:
        if m in want and (not ok_seq or ok_seq[-1] != m): ok_seq.append(m)
    # the told and farewell lines in order; the name prompts only as far as the walk through them reached
    told = want[:7]
    C.check([m for m in ok_seq if m in told] == told, f'{case}: the campaign\'s told lines, in order: {[hex(m) for m in ok_seq if m in told]}')
    pr = [m for m in ok_seq if m in want[7:13]]
    C.check(len(pr) >= 2 and pr == sorted(pr), f'{case}: the name entries\' lines: {[hex(m) for m in pr]}')
    fw = [m for m in ok_seq if m in want[13:]]
    C.check(fw == want[13:], f'{case}: the farewell {[hex(m) for m in fw]} (want {[hex(m) for m in want[13:]]})')
    foreign = [m for m in got if (RL_S1 <= m < RL_S1 + 0x32 or 0x991 <= m <= 0x9B4) and m not in want and m not in WAKE
               ]
    C.check(not foreign, f'{case}: no other campaign\'s lines: {[hex(m) for m in sorted(set(foreign))]}')
    check_entries(p, case, [want[8], want[10], want[12]])
    qs = sorted({m for m in got if 0x96E <= m <= 0x990})
    if quest:                                        # IN10: after the names, before the farewell; an all-Yes path
        C.say(f'{case}: the questionnaire ids seen: {[hex(m) for m in qs]}')
        C.check(0x96E in qs and 0x96F in qs and 0x980 in qs, f'{case}: the prompt 0x96E, the first question 0x96F and the last S1 question 0x980 were asked')
        if quest == 2: C.check(max(qs) == 0x980, f'{case}: S2 asks S1\'s questions only (the last id {max(qs):#x}, want 0x980)')
        else: C.check(0x981 in qs and max(qs) > 0x980, f'{case}: S3 asks S2\'s questions too (ids on from 0x981: up to {max(qs):#x})')
        first_q = next(f_ for f_, m_ in p.seq if m_ == 0x96E)
        last_n = max(f_ for f_, m_ in p.seq if m_ in want[7:13])
        far = next((f_ for f_, m_ in p.seq if m_ == want[13]), None)
        C.check(far is not None and last_n < first_q < far, f'{case}: order: the third name line at frame {last_n}, the prompt {first_q}, the farewell {far}')
        C.check(not [m for m in got if m == 0x99E or 0x9A0 <= m <= 0x9A3], f'{case}: no name everyone (0x99E, 0x9A0-0x9A3 never shown)')
        if quest == 3: C.check(0x9A8 in got and 0x9A9 in got, f'{case}: the S3 farewell 0x9A8, 0x9A9 shown')
        flags = p.h.read(0x06030FA0, 0x200)
        C.say(f'{case}: flag bytes after the questions (0x06030FA0): {flags[:0x120].hex()}')
    else:
        if case in ('s2', 's3'):                    # round 57 IN10: only the yes / no prompt 0x96E, answered No here
            C.check(qs == [0x96E], f'{case}: only the prompt 0x96E is shown, no question: {[hex(m) for m in qs]}')
        else:
            C.check(not qs, f'{case}: no questionnaire line is shown: {[hex(m) for m in qs]}')
    if case == 'sync':                               # IN9: Medion's name
        un, lead = line_units(a.cue, want[13])
        C.check(un == [0x14] and not lead, f'{case}: the farewell 0x{want[13]:X} names unit {un} by {{0011}} (want [0x14] Medion), leader code {lead}')
    ws = p.scenes
    C.say(f'{case}: scenes: ' + '; '.join(f'frame {f}: {w[1]:#x}.{w[2]} table {w[0]:08X}' for f, w in ws))
    w = p.where()
    ok_scene = w[1] == last_scene and ((w[0] == S3_TABLE) == (table == 's3'))
    C.check(ok_scene, f'{case}: the fade into the campaign: scene {w[1]:#x}.{w[2]} on table {w[0]:08X} (want {last_scene:#x} on '
                     f'{"S3" if table == "s3" else "the bank"}\'s table)')
    room_only = all(w_[1:3] == (1, 1) and w_[0] == S3_TABLE for f_, w_ in ws if f_ <= p.r.frame and w_[1] not in (last_scene,) and w_[1] != 0 and w_[1] != 0x2B and w_[1] < 0x100 or False)
    gs = p.r.gsb()
    C.say(f'{case}: version word {p.h.r32(gs):#06x}')
    if case == 's1open': return s1open_after(a, p)
    return not C.checks or all(c for c in C.checks)


def run_cancel(a):
    p = Play(a, 'cancel')
    if p.boot_to_room() is None: return C.check(False, 'cancel: the room')
    p.h.write(p.r.gsb() + 0xFC, bytes([4])) if a.instant else None
    to_menu(p); p.run(60)
    f = begin_to_list(p)
    C.check(f is not None, 'cancel: Begin opens the list')
    p.run(170)
    p.tap('A', 4)                                   # Saturn B: cancel
    p.run(90); p.r.shot('after_cancel')
    w = p.where()
    C.check(not list_open(p.h) and p.h.read(CHOICE, 1)[0] == 0 and w[1:3] == (1, 1) and w[0] == S3_TABLE,
            f'cancel: the list closed, choice {p.h.read(CHOICE, 1)[0]:#x}, scene {w[1]}.{w[2]} on S3\'s table (the room\'s menu)')
    # the menu is back: Begin again opens the list again
    f = begin_to_list(p)
    C.check(f is not None, 'cancel: Begin again opens the list again (the menu is back)')
    p.run(170); p.r.shot('list_again')
    return all(c for c in C.checks)


def run_lock(a):
    from libretro_host import PAD
    p = Play(a, 'lock')
    if p.boot_to_room() is None: return C.check(False, 'lock: the room')
    to_menu(p); p.run(60)
    # Begin by a press, the confirm then held on from the list's opening
    for f in range(3000):
        p.step(('B',) if f < 4 and f >= 0 else ())
        if f == 4: break
    held = 0
    opened = None
    for f in range(900):
        if opened is None:
            p.step(('B',) if f % 45 in range(0, 4) else ())
            if list_open(p.h): opened = p.r.frame
        else:
            break
    C.check(opened is not None, 'lock: the list is up')
    if opened is None: return False
    chosen = None
    for t in range(400):
        p.step(('B',))                              # held from the moment the list is seen
        if t == 60:
            C.check(list_open(p.h) and p.h.read(CHOICE, 1)[0] == 0, f'lock: held A at +{t} frames: the list still up, no choice (choice {p.h.read(CHOICE, 1)[0]:#x})')
            p.r.shot('held')
        if chosen is None and p.h.read(CHOICE, 1)[0]:
            chosen = t
    C.say(f'lock: with the button held on, the first choice came at +{chosen} frames after the list was seen (the lock is 40 waits of the loop of the list, each two vsyncs; the pad word repeats a held button after it)')
    C.check(chosen is not None and 60 < chosen < 160, f'lock: the held button chose only after the lock ran out, and then did (+{chosen}; 129 with 60 waits)')
    # released inside a fresh list: a press after the lock chooses at once (cancel then reopen)
    return all(c for c in C.checks)


def run_load(a, case):
    p_raw = {'load2': 'mednafen_SFORCE32_01.bkr', 'load3': 'mednafen_SFORCE33_01.bkr'}[case]
    raw = open(os.path.join(C.WORK, 'saves', p_raw), 'rb').read()
    p = Play(a, case, raw=raw)
    if p.boot_to_room() is None: return C.check(False, f'{case}: the room')
    to_menu(p); p.run(60)
    # (15 Dec 2026) Load (the all-in-one's Continue) chosen where the cursor is read to be (menu_choose): it starts there when
    # any save is in the memory (bf162d4b), on Begin in builds that count only S3's files (load2's S2 save)
    f = menu_choose(p, 1)
    C.check(f is not None, f'{case}: Load / Continue chosen on the room menu (frame {p.r.frame})')
    if f is None: return False
    p.r.shot('menu_load')
    p.run(56)
    p.r.shot('files')
    lead = None
    # the file list: the first save, confirm until the closing lines show
    for t in range(a.frames):
        p.step(('B',) if t % 40 in range(20, 24) else ())
        ids = p.ids_seen()
        if 0x9E2 in ids and lead is None:
            lead = p.h.read(p.r.gsb() + 0x100, 1)[0]
            p.run(200); p.r.shot('closing')
        if 0x9E3 in ids or 0x9B4 in ids: break
    p.run(1500); p.r.shot('after')
    ids = [m for m in p.ids_seen() if m not in WAKE]
    C.check(0x9E2 in ids and 0x9E3 in ids and 0x9B3 not in ids and 0x9B4 not in ids,
            f'{case}: Load closes with S1\'s pair {[hex(m) for m in ids]} (S3\'s 0x9B3 / 0x9B4 not shown)')
    want_lead = {'load2': 0x14, 'load3': 7}[case]
    for i in (0x9E2, 0x9E3):
        un, ld = line_units(a.cue, i)
        C.check(ld and not un, f'{case}: line {i:#x} names the leader by {{0010}} (units by {{0011}}: {un}, leader code {ld})')
    C.check(lead == want_lead, f'{case}: the leader GS+0x100 when the closing line is up: {lead if lead is None else hex(lead)} (want {want_lead:#x}: {"Medion" if want_lead == 0x14 else "Julian"})')
    nm = p.h.read(0x06033BE0 + 0xB0 * (lead or 0), 15)
    C.say(f'{case}: that record\'s name: {nm.split(bytes(1))[0]!r}')
    w = p.where()
    C.say(f'{case}: scenes: ' + '; '.join(f'frame {f}: {w_[1]:#x}.{w_[2]} table {w_[0]:08X}' for f, w_ in p.scenes))
    C.check(w[1:3] != (1, 1) or w[0] != S3_TABLE, f'{case}: the room left for the save\'s own scene: {w[1]:#x}.{w[2]} table {w[0]:08X}')
    return all(c for c in C.checks)


def run_s2imp(a):
    """Scenario 2 chosen with a complete Scenario 1 record in the memory (Work/saves, the user's): the earlier-game prompt, Yes,
    the record picked, S2's carry (dream_carry_s2) and its nine welcome-back lines, the fade into S2's first scene, then the
    carried heroes' records (0-19) still there after bank_new_game"""
    raw = open(os.path.join(C.WORK, 'saves', 'mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr'), 'rb').read()
    p = Play(a, 's2imp', raw=raw)
    if p.boot_to_room() is None: return C.check(False, 's2imp: the room')
    # the memory holds S1's complete record: in the all-in-one the menu's cursor starts on Continue (bf162d4b); begin_to_list
    # reads where it is and moves it to Begin
    to_menu(p)
    f = begin_to_list(p)
    C.check(f is not None, 's2imp: Begin opens the list')
    if f is None: return False
    p.run(170)
    p.tap('DOWN', 12); p.run(10); p.tap('B', 4)
    for t in range(a.frames):
        p.step(('B',) if t % 40 in range(20, 24) else ())
        if 0x9FD in p.ids_seen() and t > 100 and not p.in_room() and p.where()[1] == 46: break
    leave_snapshot(a, p, 's2imp')                  # (18 Dec 2026, in5) against begin1's (cmpimp)
    p.run(120); p.r.shot('after')
    ids = [m for m in p.ids_seen() if m >= 0x9E5]
    C.check(0x9EC in ids, f's2imp: the earlier-game prompt 0x9EC shown: {[hex(m) for m in ids][:12]}')
    C.check(all(m in ids for m in range(0x9F5, 0x9FE)), 's2imp: the nine welcome-back lines 0x9F5-0x9FD')
    w = p.where()
    C.say('s2imp: scenes: ' + '; '.join(f'frame {f}: {w_[1]:#x}.{w_[2]} table {w_[0]:08X}' for f, w_ in p.scenes))
    C.check(w[1] == 46 and w[0] != S3_TABLE, f's2imp: the fade into S2: scene {w[1]}.{w[2]} on table {w[0]:08X}')
    hp = [p.h.r16(0x06033BE0 + 0xB0 * k + 0x82) for k in range(0, 20)]
    C.check(any(hp), f's2imp: the records of the carried heroes, 0-19 kept through the portal (HP words {hp})')
    return all(c for c in C.checks)


def run_q3imp(a, case='q3imp'):
    """Scenario 3 chosen with the user's complete Scenario 1 record in the memory (q3imp2: the complete Scenario 2 record): the
    earlier-game prompt 0x96D, Yes, the record picked: an imported game is the answer, so no question (0x96E-0x990, S3's 0x99E) is
    asked and the lines of the import (0x9AA-0x9B2) follow"""
    raw = open(os.path.join(C.WORK, 'saves', SAVES['s2' if case == 'q3imp2' else 's1']), 'rb').read()
    p = Play(a, case, raw=raw)
    if p.boot_to_room() is None: return C.check(False, f'{case}: the room')
    to_menu(p)
    f = begin_to_list(p)
    C.check(f is not None, f'{case}: Begin opens the list')
    if f is None: return False
    p.run(170)
    p.tap('DOWN', 12); p.tap('DOWN', 12); p.run(10); p.r.shot('list_s3'); p.tap('B', 4)
    for t in range(a.frames):
        p.step(('B',) if t % 40 in range(20, 24) else ())
        if 0x9B2 in p.ids_seen() and t > 100 and not p.in_room(): break
    for t in range(600):                            # (18 Dec 2026, in5) the first frame out of the room's scene, as run_begin's
        w = p.where()
        if w and w[1:3] != (1, 1): break
        p.step()
    leave_snapshot(a, p, case)
    p.run(120); p.r.shot('after')
    ids = sorted({m for m in p.ids_seen() if m not in WAKE})
    C.say(f'{case}: ids seen: {[hex(m) for m in ids]}')
    C.check(0x96D in ids, f'{case}: the earlier-game prompt 0x96D shown')
    C.check(not [m for m in ids if 0x96E <= m <= 0x990 or m == 0x99E], f'{case}: no questionnaire line (0x96E-0x990, 0x99E) shown')
    C.check(all(m in ids for m in range(0x9AA, 0x9B3)), f'{case}: the import\'s lines 0x9AA-0x9B2 shown')
    w = p.where()
    C.say(f'{case}: scenes: ' + '; '.join(f'frame {f}: {w_[1]:#x}.{w_[2]} table {w_[0]:08X}' for f, w_ in p.scenes))
    C.check(not p.in_room(), f'{case}: the room left for scene {w[1]:#x}.{w[2]} table {w[0]:08X}')
    return all(c for c in C.checks)


# ---- S1's opening in the all-in-one (28 Nov 2026, DECISIONS round 54): the fade from the room goes into the monk scene ----------
SND, FIELD_MENU = 0x06023850, 0x060304BB
REC_AT, REC_N, DEPOT_AT, CAMP = 0x06033BE0, 60, 0x060311A0, 0x0603CA80


class Sampler:
    """1ST's music queue (write index SND + 0x24, the 8 entries at SND + 0x30) and the current song of player 0 (SND), read every
    frame (as revised_soundtrack_play.py's sampler): events (frame, kind, id, scene)"""
    def __init__(self, h):
        self.h, self.ev, self.frame, self.w, self.cur = h, [], 0, None, None
        self.base_run = h.run
        h.run = self.run

    def _scene(self):
        gs = self.h.r32(GSP)
        return self.h.r16(gs + 0x10) if 0x06000000 <= gs < 0x06100000 else -1

    def run(self, n=1):
        for _ in range(n):
            self.base_run(1)
            self.frame += 1
            b = self.h.read(SND, 0x50)
            cur, w = struct.unpack_from('>i', b, 0)[0], struct.unpack_from('>I', b, 0x24)[0] & 7
            q = struct.unpack_from('>8I', b, 0x30)
            if self.w is None: self.w, self.cur = w, cur
            if w != self.w:
                for k in range((w - self.w) & 7): self.ev.append((self.frame, 'queued', q[(self.w + k) & 7], self._scene()))
                self.w = w
            if cur != self.cur:
                self.ev.append((self.frame, 'playing', cur, self._scene()))
                self.cur = cur


def snapshot(p):
    """the game state a later scene may depend on: the game state's first 0x180 bytes (scene, leader, scenario, force, gold,
    options, play time), the flags (force nibbles first, then the story flags), the 60 records (names, classes, stats,
    items), the depot (the items held in common), the song playing, the camera object"""
    h = p.h
    gs = h.r32(GSP)
    cam = h.r32(CAMP)
    return dict(gs=h.read(gs, 0x180).hex(), flags=h.read(0x06030FA0, 0x200).hex(), rec=h.read(REC_AT, 0xB0 * REC_N).hex(),
                depot=h.read(DEPOT_AT, 256).hex(), song=h.r32(SND), scene=h.r16(gs + 0x10), entry=h.r16(gs + 0x12),
                gold=h.r32(gs + 0x0C), leader=h.read(gs + 0x100, 1)[0], scenario=h.read(gs + 0x101, 1)[0], force=h.read(gs + 0x102, 1)[0],
                cam=h.read(cam, 0x60).hex() if 0x06000000 <= cam < 0x06100000 else '')


def s1open_after(a, p):
    """after the fade (run_campaign broke when scene 39 was seen, then ran 60 frames): the scenes S1's campaign passes (38 only
    in the original flow), the monk scene's pictures and snapshots of the game state, the story on to the player's control in
    scene 40 (the field menu opens on a confirm tap) and a snapshot there; the music events"""
    import json
    sc = [(f, w[1], w[2]) for f, w in p.scenes]
    seen38 = [f for f, s_, e in sc if s_ == 38]
    f39 = next((f for f, s_, e in sc if s_ == 39), None)
    C.check(f39 is not None, f's1open: scene 39 (X1OP102, the monk and the flower girl) reached at frame {f39}')
    C.say(f's1open: scene 38 (X1OP101, the camera\'s approach) first seen at frame {seen38[0] if seen38 else None}; scene 39 at {f39}'
          + (f' ({f39 - seen38[0]} frames later)' if seen38 and f39 else ''))
    snaps = {}
    snaps['+2'] = snapshot(p)                          # (60 frames after scene 39 was first seen: the fade-in's end)
    done = 0
    for n in (28, 70, 100, 200):
        p.run(n - done); done = n
        if n in (28, 70, 200): p.r.shot(f'monk_{n}')
        if n == 200: snaps['+200'] = snapshot(p)
    for t in range(40000):
        w = p.where()
        p.step(('B',) if t % 40 in range(20, 24) else ())
        if w and w[1] == 40 and p.h.read(FIELD_MENU, 1)[0]:
            p.run(30)
            break
    w = p.where()
    C.check(w and w[1] == 40 and p.h.read(FIELD_MENU, 1)[0] == 1, f's1open: the player has control in scene 40 (the field menu opens on a confirm tap) at frame {p.r.frame}, scene {w[1]}.{w[2]}')
    p.r.shot('control')
    snaps['control'] = snapshot(p)
    sc = [(f, w_[1], w_[2]) for f, w_ in p.scenes]
    C.say('s1open: scenes (decimal): ' + '; '.join(f'frame {f}: {s_}.{e}' for f, s_, e in sc if s_ < 0x100))
    C.say('s1open: music events [frame, kind, id, scene]: ' + ' '.join(f'[{f} {k[0]} {i:#x} s{s_}]' for f, k, i, s_ in p.sampler.ev))
    json.dump(dict(snaps=snaps, scenes=sc, music=p.sampler.ev, frames=p.r.frame), open(os.path.join(a.out, 'snap_s1open.json'), 'w'))
    return all(c for c in C.checks)


def compare(a):
    """the two snapshot files of s1open (original flow, new flow): each region's differing bytes, the song, the camera object"""
    import json
    A, B = (json.load(open(f, encoding='utf-8')) for f in a.snaps)
    for key in ('+200', 'control'):
        for reg in ('gs', 'flags', 'rec', 'depot'):
            x, y = bytes.fromhex(A['snaps'][key][reg]), bytes.fromhex(B['snaps'][key][reg])
            d = [i for i in range(min(len(x), len(y))) if x[i] != y[i]]
            C.say(f'compare {key} {reg}: {len(d)} differing bytes of {len(x)}' + (': ' + ', '.join(f'+{i:#x} {x[i]:#04x}->{y[i]:#04x}' for i in d[:40]) if d else ''))
        for k in ('song', 'gold', 'leader', 'scenario', 'force', 'scene', 'entry'):
            C.say(f'compare {key} {k}: {A["snaps"][key][k]:#x} vs {B["snaps"][key][k]:#x}')
    for k in ('+2', '+200'):
        x, y = bytes.fromhex(A['snaps'][k]['cam']), bytes.fromhex(B['snaps'][k]['cam'])
        d = [i for i in range(min(len(x), len(y))) if x[i] != y[i]]
        C.say(f'compare camera object {k}: {len(d)} differing bytes of {len(x)}: ' + ', '.join(f'+{i:#x} {x[i]:#04x}->{y[i]:#04x}' for i in d[:40]))
    ma = [(k, i) for f, k, i, s_ in A['music'] if k == 'playing']
    mb = [(k, i) for f, k, i, s_ in B['music'] if k == 'playing']
    C.say(f'compare music (songs playing, in order): original {[hex(i) for k, i in ma]}; new {[hex(i) for k, i in mb]}')
    return True


# ---- (18 Dec 2026, in5; IN5r A, the owner's answer "A" of 16 Dec) one previous-adventure check at Begin ---------------------------
# x1dream.c: Begin asks S3's own 0x96D ("Would you like to continue your previous adventure?") before the Campaign select opens,
# when the memory holds a complete Scenario 1 or Scenario 2 record; yes: X032's file menu (every complete record), a Scenario 1
# record goes on as Scenario 2's import (S2's nine lines 0x9F5-0x9FD, S2's first scene), a Scenario 2 record as Scenario 3's (S3's
# lines 0x9AA-0x9B2); no: the list, and no campaign asks again. The owner's real saves from Work/saves (read, never written).
SAVES = {'s1': 'mednafen_InternalBackupRAM - Sc1 COMPLETE.bkr', 's2': 'mednafen_SFORCE32_01.bkr', 's3': 'mednafen_SFORCE33_01.bkr'}
IMPORT_BYTE = 0x060FC441
BEGIN = {   # case: (save, the answer, the campaign chosen on the list after No)
    'begin1': ('s1', 'yes', None), 'begin2': ('s2', 'yes', None), 'begin3': ('s3', None, None),
    'beginno2': ('s1', 'no', 's2'), 'beginno3': ('s1', 'no', 's3'),
}


def leave_snapshot(a, p, tag):
    """the game state at the first frame of the campaign's first scene after the room (snapshot(): game state, flags, records,
    depot, gold, leader, scenario, force), to OUT/snap_<tag>.json, for --case cmpimp against the as-built route's"""
    import json
    s = snapshot(p)
    s['frame'] = p.r.frame
    json.dump(s, open(os.path.join(a.out, f'snap_{tag}.json'), 'w'))
    return s


def answer(p, want, limit=900, shot=None):
    """X011's yes / no (0x06068090; its label 0x77 Yes / 0x78 No through the stream, the cursor starting on Yes): right while
    label 0x77 is shown when No is wanted, the confirm once the wanted label is shown. Returns the frame of the confirm.
    shot: (18 Dec 2026, in5) a screenshot of that name 30 frames after label 0x77 is first seen, before any press (the question
    with its yes / no up, for the owner's picture)"""
    lab = 0x77 if want == 'yes' else 0x78
    for t in range(limit):
        last = p.seq[-1][1] if p.seq else None
        if shot and last == 0x77:
            p.run(30); p.r.shot(shot); shot = None
            continue
        b = ()
        if last == lab: b = ('B',) if t % 40 in range(20, 24) else ()
        elif last == 0x77: b = ('RIGHT',) if t % 40 in range(10, 14) else ()
        p.step(b)
        if b == ('B',) and t % 40 == 23: return p.r.frame
    return None


def run_begin(a, case):
    save, ans, pick = BEGIN[case]
    raw = open(os.path.join(C.WORK, 'saves', SAVES[save]), 'rb').read()
    C.say(f'{case}: the memory holds the owner\'s {SAVES[save]} (Work/saves, a copy)')
    p = Play(a, case, raw=raw)
    if p.boot_to_room() is None: return C.check(False, f'{case}: the room')
    to_menu(p)
    C.check(menu_choose(p, 0) is not None, f'{case}: Begin chosen on the room\'s menu')
    asked = listed = None
    for t in range(2500):
        p.step()
        if asked is None and 0x96D in p.ids_seen(): asked = p.r.frame
        if list_open(p.h): listed = p.r.frame; break
        if asked is not None and p.r.frame - asked > 120: break
    if save == 's3':
        C.check(asked is None and listed is not None,
                f'{case}: with only a complete Scenario 3 record, Begin opens the list at once (question at {asked}, list at {listed})')
        p.run(170); p.r.shot('list')
        return all(c for c in C.checks)
    C.check(asked is not None and listed is None and not list_open(p.h),
            f'{case}: Begin asks 0x96D ("Would you like to continue your previous adventure?") at frame {asked}, before any list (list at {listed})')
    if asked is None: return False
    p.run(60); p.r.shot('question')
    f = answer(p, ans, shot='question_yesno')
    C.check(f is not None, f'{case}: answered {ans} at frame {f}')
    if ans == 'no':
        for t in range(1500):
            p.step()
            if list_open(p.h): break
        C.check(list_open(p.h), f'{case}: No: the Campaign select opens (frame {p.r.frame})')
        n96d = p.ids_seen().count(0x96D)
        p.run(170)
        if pick == 's2': p.tap('DOWN', 12)
        else: p.tap('DOWN', 12); p.tap('DOWN', 12)
        p.run(10); p.r.shot('list_' + pick); p.tap('B', 4)
        told = RL_S2 if pick == 's2' else 0x991
        for t in range(4000):
            p.step(('B',) if t % 40 in range(20, 24) else ())
            if told + 1 in p.ids_seen(): break
        ids = p.ids_seen()
        C.say(f'{case}: ids after the list: {[hex(m) for m in ids[ids.index(0x96D) + 1:]][:20]}')
        C.check(p.h.read(CHOICE, 1)[0] == {'s2': 0x12, 's3': 0x10}[pick], f'{case}: {pick} chosen: choice byte {p.h.read(CHOICE, 1)[0]:#x}')
        C.check(told in ids and told + 1 in ids, f'{case}: the campaign\'s own told lines follow ({told:#x}, {told + 1:#x})')
        C.check(ids.count(0x96D) == n96d == 1 and 0x9EC not in ids,
                f'{case}: no earlier-game question after the list (0x96D shown {ids.count(0x96D)} time(s), S2\'s own 0x9EC {"shown" if 0x9EC in ids else "not shown"})')
        return all(c for c in C.checks)
    # yes: X032's file menu; the first complete record confirmed, then the import's lines and the fade into the campaign
    want_lines = list(range(0x9F5, 0x9FE)) if save == 's1' else list(range(0x9AA, 0x9B3))
    first_scene = None
    menu_shot = False
    for t in range(a.frames):
        p.step(('B',) if t % 40 in range(20, 24) else ())
        if not menu_shot and t == 200: p.r.shot('file_menu'); menu_shot = True
        w = p.where()
        if want_lines[-1] in p.ids_seen() and not p.in_room() and w and w[1:3] != (1, 1):
            if save == 's1' and w[1] != 46: continue
            first_scene = w
            break
    ids = p.ids_seen()
    C.say(f'{case}: ids after the question: {[hex(m) for m in ids[ids.index(0x96D) + 1:]][:30]}')
    C.check(all(m in ids for m in want_lines), f'{case}: the import\'s lines {want_lines[0]:#x}-{want_lines[-1]:#x} shown')
    C.check(0x9EC not in ids and not [m for m in ids if 0x96E <= m <= 0x990], f'{case}: no other earlier-game prompt (0x9EC) and no questionnaire (0x96E-0x990)')
    told = list(range(RL_S2, RL_S2 + 7)) + list(range(0x991, 0x998)) + list(range(RL_S1 + 5, RL_S1 + 12))
    C.check(not [m for m in ids if m in told], f'{case}: no campaign\'s told lines (the list and the new-game opening skipped)')
    choice = p.h.read(CHOICE, 1)[0]
    C.check(choice == (0x12 if save == 's1' else 0x10), f'{case}: choice byte {choice:#x} (want {0x12 if save == "s1" else 0x10:#x})')
    C.say(f'{case}: scenes: ' + '; '.join(f'frame {f}: {w_[1]:#x}.{w_[2]} table {w_[0]:08X}' for f, w_ in p.scenes))
    C.check(first_scene is not None, f'{case}: the room left for the campaign\'s first scene: {first_scene and f"{first_scene[1]:#x}.{first_scene[2]} table {first_scene[0]:08X}"}')
    if first_scene is None: return False
    if save == 's1':
        C.check(first_scene[0] != S3_TABLE and p.h.read(IMPORT_BYTE, 1)[0] == 1,
                f'{case}: Scenario 2\'s first scene on the bank\'s table, CAMPSEL_IMPORT {p.h.read(IMPORT_BYTE, 1)[0]}')
    s = leave_snapshot(a, p, case)
    rec = bytes.fromhex(s['rec'])
    names = [rec[0xB0 * k:0xB0 * k + 12].split(bytes(1))[0] for k in range(20)]
    C.say(f'{case}: records 0-19 names {names}; gold {s["gold"]}; leader {s["leader"]:#x}; force byte {s["force"]}')
    C.check(any(names[:10]), f'{case}: the carried heroes\' records hold names')
    p.run(120); p.r.shot('after')
    return all(c for c in C.checks)


def run_cmpimp(a):
    """the snapshot of the new route (OUT/snap_begin1.json or begin2) against the as-built route's on the base image
    (snap_s2imp.json / snap_q3imp2.json): each region's differing bytes (--snaps NEW OLD)"""
    import json
    A, B = (json.load(open(f, encoding='utf-8')) for f in a.snaps)
    same = True
    for reg in ('gs', 'flags', 'rec', 'depot'):
        x, y = bytes.fromhex(A[reg]), bytes.fromhex(B[reg])
        d = [i for i in range(min(len(x), len(y))) if x[i] != y[i]]
        C.say(f'cmpimp {reg}: {len(d)} differing bytes of {len(x)}' + (': ' + ', '.join(f'+{i:#x} {y[i]:#04x}->{x[i]:#04x}' for i in d[:40]) if d else ''))
        same = same and not d
    for k in ('gold', 'leader', 'scenario', 'force', 'scene', 'entry', 'song'):
        C.say(f'cmpimp {k}: new {A[k]:#x}, as built {B[k]:#x}')
    C.say(f'cmpimp: {"the same" if same else "differences listed above (game state +4 and +0x0C-ish are clocks: read them)"}')
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--case', required=True, choices=('s1open', 'compare', 's1', 's2', 's3', 'sync', 'cancel', 'lock', 'load2', 'load3', 'instant', 's2imp', 'q2', 'q3', 'q3imp', 'q3imp2')
                    + tuple(BEGIN) + ('cmpimp',))
    ap.add_argument('--frames', type=int, default=14000)
    ap.add_argument('--snaps', nargs=2, help='compare: the two snapshot files (OUT/snap_s1open.json of two s1open runs): original flow, new flow; cmpimp: snap_begin1.json (or begin2) and the base image\'s snap_s2imp.json (or snap_q3imp2.json)')
    a = ap.parse_args()
    a.cue, a.out = os.path.abspath(a.cue), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    a.instant = a.case == 'instant'
    C.OUT = a.out
    C.checks[:] = []
    C.lines[:] = []
    if a.case in ('s1', 's2', 's3', 'sync', 's1open'): ok = run_campaign(a, a.case)
    elif a.case == 'compare': ok = compare(a)
    elif a.case == 'instant': ok = run_campaign(a, 's3')
    elif a.case in ('q2', 'q3'): ok = run_campaign(a, 's' + a.case[1], quest=int(a.case[1]))
    elif a.case in ('q3imp', 'q3imp2'): ok = run_q3imp(a, a.case)
    elif a.case in BEGIN: ok = run_begin(a, a.case)
    elif a.case == 'cmpimp': ok = run_cmpimp(a)
    elif a.case == 'cancel': ok = run_cancel(a)
    elif a.case == 's2imp': ok = run_s2imp(a)
    elif a.case == 'lock': ok = run_lock(a)
    else: ok = run_load(a, a.case)
    return finish(a, ok and all(C.checks))


if __name__ == '__main__':
    sys.exit(main())
