"""The options pages (CONFIG_PAGE, decomp/include/config_page.h; the user's three pages since options1, 26 Nov 2026) in real
play on an image built with them.

    python -I emu/config_page_play.py IMAGE.cue OUT [--phase menu|battle|all|hum] [--layout full|definitive] [--save NAME]
                                      [--frames N] [--no-difficulty]

--layout: the rows the image has. full (default): every row of the three pages (an image built with the Definitive preset
   plus the planned rows' items and pd-battle-tints: menu-battle-skip, menu-smart-target, pd-battle-tints; build.py
   definitive --enable ... --force; nosort: that without sort-hq-by-level (the options2a image had no Sort row: its
   build line did not enable it); since options2a, 27 Nov 2026, the other new rows are on in the preset, Instant and Mute
   part of their rows' items). definitive: the Definitive preset's (the original's rows, Instant, Mute and phase 2a's rows,
   page 3 without the tints row).
menu (an image with SAVE_UNIFIED and the Campaign select): an empty internal memory, power-on, the list in Gabriel's room;
   SYNTHETIC: 0x060214D1 set as X032 sets it for a finished save (the difficulty row shown; --no-difficulty leaves it
   clear); Options: X018's page 1. Every row of page 1, R, page 2, R, page 3 changed by one step (right, or left at its
   last value), and after each change every options byte compared with the row model below (only the row's field
   changes, as x018_cfg_store writes it; Auto Camera Angle's flag 0x125 with it); R wraps to page 1 and L to page 3 with
   nothing written; B leaves: SF3GLOBAL (48 bytes, format 2) holds them all (+1-+10 the original's, +11-+15 the game-state
   page bytes, +16 the difficulty, +17-+19 flag bytes 0x38-0x3A); a power cycle (the memory out of the core, a new core) and
   a new game in Scenario 3: its game state and flags hold every value (sg_apply).
battle: the internal memory holding the user's real Scenario 3 save --save (default Ch1 SFORCE33_07); power-on, the
   title, Continue (the title input of emu/bootstep.py); the battle loads with the save's own game state (its page bytes 0:
   the build's defaults); a force member's move phase, Saturn B (the free cursor), Start (the options), L (page 3): the
   rows changed (cursor Normal, enemies 3x, palette white / red, Walcuray 75 %, tints Off, Friend Points Level), R (page 1),
   B; Saturn C on the turn unit (x007_map_look's C display): CB_RGB holds the white / red palette; then from the state
   before the options (defaults) and from the one after (the changes), each AI-led for N frames (every force member given
   the AI flag, confirm tapped, as lockstep --auto): the turn-start flights (MAP_OBJ +52 / +56 and their frames), the AI's
   target cursor (its marker's +52, the frames it rests at each candidate) and the enemies' walks (their object's +52 and
   frames a cell). Then the game saved from the battle map's menu (Save), a power cycle and Continue: the game state's page
   bytes as set.
hum (round 39; not in all): --save ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_11 (Walcuray's battle, his flag 0x301 clear): his hum at the default's
   level on Continue, then page 3's Walcuray row one step right, Save on the battle map, a power cycle and Continue: the hum
   at that level (phase_hum).
Writes OUT/report.txt and screenshots; exit 0 when every check passes. SYNTHETIC parts are labelled in the report."""
import os, sys, struct, argparse, tempfile, json, shutil
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
for _d in ('data', 'disc', 'text'): sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools', _d))
from paths import WORK
import save_unified as U
import save_stages_play as P

GSP, TABLE, S3_TABLE, SG_RAM = 0x0602A054, 0x06030260, 0x0602F7D0, 0x060FC444
FLAGS, OPTIONS_PLUS = 0x06030FA0, 0x060214D1
OPT = [0xFC, 0xF8, 0xF5, 0xF6, 0xF9, 0xFD, 0xFA, 0x11B, 0x11D, 0xFB]   # save_global.h SG_O_SPEED .. SG_O_MESSAGE
CFG = [0x112, 0x113, 0x11A, 0x118, 0xF7]                     # config_page.h CFG_B_A .. CFG_B_E (SG_O_CFG)
NEWB = [0x38, 0x39, 0x3A]                                     # config_page.h CFG_FB_A .. CFG_FB_C (flag bytes; SG_O_NEW)
X018_AT = 0x060895C8
MAP_OBJ, UNIT_OBJ, SND_CUR2 = 0x0605DC8C, 0x0605DCD0, 0x06023858
CB_STATE, CB_RGB, CB_SHOW = 0x060FC4B8, 0x060FC4BC, 0x43425331
OPTIONS_DOWNS = 5
WQ_LEVELS = [0, 95, 111, 120, 127]                           # config_page.h CFG_LEVELS: 0 %, 25 %, 50 %, 75 %, 100 % (round 39)
# the battle phase's page-3 changes: row -> (presses, button)
CHANGES = [('cursor', 1, 'LEFT'), ('enemy', 3, 'RIGHT'), ('palette', 1, 'RIGHT'), ('walcuray', 1, 'RIGHT'), ('tints', 1, 'LEFT'),
           ('friend', 1, 'RIGHT')]
checks, lines = [], []


def R_(k, p, at, last, sh=0, w=8, plus=False, d=0, lv=False, diff=False, new=False):
    return dict(k=k, p=p, at=at, last=last, sh=sh, w=w, plus=plus, d=d, lv=lv, diff=diff, new=new)


# the rows of the full layout as x018.c's x018_cfg has them: where the value lives (('gs', game-state offset) or ('fl',
# flag byte)), its last value, the field (shift, width), stored + 1 (plus, 0 the default d; lv: Walcuray's level), the
# difficulty's bit order (FIX_DIFFICULTY_ORDER, on in the Definitive), new: a planned row's item (not in the Definitive)
ROWS = [R_('speed', 1, ('gs', 0xFC), 4), R_('text_pause', 1, ('gs', 0x118), 2, 0, 4, True, 2, new=True),
        R_('shadow', 1, ('gs', 0xF8), 1), R_('colour', 1, ('gs', 0xF5), 23),
        R_('brightness', 1, ('gs', 0xF6), 15), R_('transparency', 1, ('gs', 0xF9), 15), R_('guide', 1, ('gs', 0x11D), 1),
        R_('message', 1, ('gs', 0xFB), 1),
        R_('skip', 1, ('fl', 0x39), 1, 5, 2, True, 0, new=True), R_('smart', 1, ('fl', 0x3A), 1, 0, 2, True, 0, new=True),
        R_('sky', 2, ('fl', 0x38), 10, 0, 4, True, 0, new=True), R_('strength', 2, ('fl', 0x39), 15, 0, 5, True, 10, new=True),
        R_('sound', 2, ('gs', 0xFD), 2),
        R_('battle_sounds', 2, ('fl', 0x3A), 1, 2, 2, True, 1, new=True),
        R_('menu_sounds', 2, ('fl', 0x3A), 1, 4, 2, True, 1, new=True),
        R_('map_sounds', 2, ('fl', 0x3A), 1, 6, 2, True, 1, new=True),
        R_('voices', 2, ('gs', 0xFA), 1), R_('zoom', 2, ('fl', 0x38), 2, 4, 2, True, 1, new=True),
        R_('camera', 2, ('gs', 0x11B), 1), R_('orientate', 2, ('fl', 0x38), 1, 6, 2, True, 0, new=True),
        R_('difficulty', 2, ('fl', 0x23), 3, 4, 2, diff=True),
        R_('cursor', 3, ('gs', 0x112), 1, 0, 4, True, 1), R_('enemy', 3, ('gs', 0x113), 4, 0, 4, True, 0),
        R_('palette', 3, ('gs', 0x113), 3, 4, 4, True, 0), R_('walcuray', 3, ('gs', 0x11A), 4, 0, 8, True, 2, lv=True),
        R_('tints', 3, ('gs', 0x112), 1, 4, 4, True, 1), R_('friend', 3, ('gs', 0xF7), 2, 0, 4, True, 0),
        R_('sort', 3, ('gs', 0xF7), 1, 4, 4, True, 0, new=True)]
WATCH = [('gs', o) for o in range(0xF5, 0x11E)] + [('fl', b) for b in (0x23, 0x24, 0x38, 0x39, 0x3A)]


# (options2a, 27 Nov 2026) the new rows whose effects are built: their items on in the Definitive preset; Instant and Mute part
# of Message Speed's and Sound Channel's items (round 39)
BUILT_2A = {'text_pause', 'sky', 'strength', 'battle_sounds', 'menu_sounds', 'map_sounds', 'zoom', 'orientate'}


def layout(name, difficulty=True):
    rows = []
    for r in ROWS:
        r = dict(r)
        if name == 'definitive':
            if (r['new'] and r['k'] not in BUILT_2A) or r['k'] == 'tints': continue
        if r['k'] == 'difficulty' and not difficulty: continue
        if name == 'nosort' and r['k'] == 'sort': continue
        rows.append(r)
    return rows


def field(r, snap):
    """row R's value in SNAP ({(where, offset): byte}) as x018_cfg_open reads it"""
    m = (1 << r['w']) - 1
    b = snap[r['at']] >> r['sh'] & m
    if r['plus']:
        b -= 1
        if r['lv']: b = WQ_LEVELS.index(b) if b in WQ_LEVELS else r['last'] + 1
        return b if 0 <= b <= r['last'] else r['d']
    if r['diff']: b = (b >> 1 | b << 1) & 3
    return min(b, r['last'])


def store(r, snap, v):
    """SNAP with row R's value V written as x018_cfg_store writes it, and Auto Camera's flag 0x125 (byte 0x24 bit 5)"""
    s = dict(snap)
    m = (1 << r['w']) - 1
    x = (WQ_LEVELS[v] if r['lv'] else v) + 1 if r['plus'] else ((v >> 1 | v << 1) & 3 if r['diff'] else v)
    s[r['at']] = (s[r['at']] & ~(m << r['sh']) & 0xFF) | (x << r['sh'])
    if r['k'] == 'camera': s[('fl', 0x24)] = (s[('fl', 0x24)] & 0xDF) | (0 if v else 0x20)
    return s


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, what):
    say(('ok    ' if ok else 'FAIL  ') + what)
    checks.append(bool(ok))


def cb_palette(n):
    """CB_RGB as x007_cb_make fills it for palette n (1 blue / orange, 2 white / red, 3 white / dark)"""
    pk = lambda r, g, b: (b & 0xFF) | (g & 0xFF) << 8 | (r & 0xFF) << 16
    pm = pk(1, 6, 15) if n == 1 else pk(12, 12, 12)
    pr = pk(15, 7, -5) if n == 1 else pk(15, -3, -3) if n == 2 else pk(-7, -7, -4)
    out = []
    for l in range(33):
        w, f, p = l, 5461, pm
        if l >= 16: w, f, p = (15 if l > 31 else l - 16), 4369, pr
        c = 0
        for _ in range(3):
            s8 = (p & 0xFF) - 256 if p & 0x80 else p & 0xFF
            v = 16 + ((s8 * w * f + 32768) >> 16)
            c = c << 5 | max(0, min(31, v)); p >>= 8
        out.append(c)
    return out




class Run:
    def __init__(self, cue, out, tag, files=(), raw=None):
        from libretro_host import Host, POKE_CORE
        self.cue, self.out, self.tag, self.k, self.frame = cue, out, tag, 0, 0
        self.saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
        self.bkr = os.path.join(self.saves, os.path.splitext(os.path.basename(cue))[0] + '.bkr')
        open(self.bkr, 'wb').write(raw if raw else P.bram_image(list(files)))
        self.h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'None'}, saves=self.saves)
        self.h.load_game(cue)
        self.files, self.raw = list(files), raw

    def fresh(self, state, tag=None):
        """a new core with the same memory image, STATE loaded, 60 frames run"""
        self.h.close()
        r = Run(self.cue, self.out, tag or self.tag, self.files, self.raw)
        r.k = self.k
        r.h.load_state(state)
        r.run(60)
        return r

    def run(self, n, b=()):
        from libretro_host import PAD
        for _ in range(n):
            self.h.buttons = {PAD[x] for x in b}
            self.h.run(1); self.frame += 1

    def tap(self, b, wait=12):
        self.run(4, (b,)); self.run(wait)

    def shot(self, name):
        try: self.h.screenshot(os.path.join(self.out, f'{self.tag}_{self.k:02d}_{name}.png'))
        except Exception: pass
        self.k += 1

    def gsb(self):
        return self.h.r32(GSP)

    def where(self):
        gs = self.gsb()
        if not 0x06000000 <= gs < 0x06100000: return None
        return self.h.r32(TABLE), self.h.r16(gs + 0x10), self.h.r16(gs + 0x12)

    def cfg(self):
        g = self.gsb()
        return [self.h.read(g + o, 1)[0] for o in CFG]

    def opts(self):
        g = self.gsb()
        return [self.h.read(g + o, 1)[0] for o in OPT]

    def newb(self):
        return list(self.h.read(FLAGS + NEWB[0], len(NEWB)))

    def snap(self):
        """the options bytes (WATCH): {(where, offset): byte}"""
        g, f = self.h.read(self.gsb() + 0xF5, 0x11E - 0xF5), self.h.read(FLAGS, 0x40)
        return {(w, o): (g[o - 0xF5] if w == 'gs' else f[o]) for w, o in WATCH}

    def bram_raw(self):
        import ctypes as C
        L = self.h.lib
        L.retro_get_memory_data.restype = C.c_void_p; L.retro_get_memory_size.restype = C.c_size_t
        return C.string_at(L.retro_get_memory_data(0), L.retro_get_memory_size(0))

    def bram(self):
        return {f['name']: f for f in U.bram_files(self.bram_raw())}

    def close(self):
        raw = self.bram_raw()
        self.h.close()
        return raw




def module_bytes(cue, name):
    import x5lib
    from iso import Iso
    iso = Iso(x5lib.track1(cue))
    f = {e['name']: e for e in iso.walk()}[name]
    return iso.read(f['lba'], f['size'])


def x018_bytes(cue):
    return module_bytes(cue, 'X018.BIN')


def wait_x018(r, x018, limit=1500):
    want = x018[X018_AT - 0x06088000:X018_AT - 0x06088000 + 64]
    for i in range(limit):
        r.run(1)
        if r.h.read(X018_AT, 64) == want: return i
    return None




def page3_battle(r, rows, label):
    """(the battle phase) L from page 1: page 3; each of its rows changed (CHANGES, the rows the image has); R wraps to page
    1, the bytes kept. Returns the page bytes after"""
    o1 = r.opts()
    c0 = r.cfg()
    r.tap('L2', 60); r.shot(f'{label}_page3')
    check(c0 == r.cfg(), f'{label}: L opens page 3; nothing written on opening (page bytes {[hex(x) for x in c0]})')
    have = [x['k'] for x in rows if x['p'] == 3]
    for i, (name, n, b) in enumerate([c for c in CHANGES if c[0] in have]):
        if i: r.tap('DOWN', 14)
        for _ in range(n): r.tap(b, 14)
        r.run(20)
    r.shot(f'{label}_page3_changed')
    c1 = r.cfg()
    tints = 'tints' in have
    exp_a = (c0[0] & 0xF0) | 1                                  # cursor normal: 0 + 1
    if tints: exp_a = (exp_a & 0x0F) | (1 << 4)                 # tints off: 0 + 1
    exp_b = (4) | (2 << 4)                                      # enemy 3x: 3 + 1; palette white / red: 1 + 1
    exp_c = WQ_LEVELS[3] + 1                                    # 75 %: level 120 + 1
    check(c1[0] == exp_a, f'{label}: cursor Normal{" and tints Off" if tints else ""}: +0x112 = {c1[0]:#04x} (expected {exp_a:#04x})')
    check(c1[1] == exp_b, f'{label}: enemies 3x and palette white / red: +0x113 = {c1[1]:#04x} (expected {exp_b:#04x})')
    check(c1[2] == exp_c, f'{label}: Walcuray 75 %: +0x11A = {c1[2]} (level 120 + 1)')
    check(c1[4] == (c0[4] & 0xF0) | 2, f'{label}: the Friendship Counter at Level: +0xF7 = {c1[4]:#04x} (bits 0-1: 2, qol_runtime.h)')
    check(c1[3] == c0[3], f'{label}: the Text Pause byte +0x118 unchanged ({c1[3]})')
    check(r.opts() == o1, f'{label}: the original\'s options unchanged by page 3')
    r.tap('R2', 60); r.shot(f'{label}_page1_again')
    check(r.cfg() == c1, f'{label}: R wraps to page 1, the page bytes kept')
    return c1


def walk_pages(r, rows, label):
    """every row of pages 1-3 changed by one step, each change checked against the row model; returns the snapshot after"""
    s = r.snap()
    say(f'{label}: the options bytes before: ' + ' '.join(f'{w}{o:X}={v:02X}' for (w, o), v in sorted(s.items()) if v))
    for page in (1, 2, 3):
        pr = [x for x in rows if x['p'] == page]
        if page > 1:
            r.tap('R2', 60)
            check(r.snap() == s, f'{label}: R opens page {page}; nothing written on opening')
        r.shot(f'{label}_page{page}')
        for i, x in enumerate(pr):
            if i: r.tap('DOWN', 14)
            v = field(x, s)
            nv, b = (v + 1, 'RIGHT') if v < x['last'] else (v - 1, 'LEFT')
            r.tap(b, 14); r.run(10)
            r.shot(f'{label}_p{page}_{x["k"]}')            # (the row's help line at the top)
            want, got = store(x, s, nv), r.snap()
            diff = {k: (want[k], got[k]) for k in want if want[k] != got[k]}
            where = f'{x["at"][0]}+{x["at"][1]:#x}'
            check(not diff, f'{label}: page {page} {x["k"]}: {v} -> {nv} ({b}): {where} = {got[x["at"]]:#04x}'
                  + ('' if not diff else f'; differs from the model at {[(f"{w}{o:X}", f"{a:#04x}", f"{c:#04x}") for (w, o), (a, c) in diff.items()]}'))
            s = got
        r.run(30); r.shot(f'{label}_page{page}_changed')
    r.tap('R2', 60); r.shot(f'{label}_page1_again')
    check(r.snap() == s, f'{label}: R on page 3 wraps to page 1; nothing written')
    r.tap('L2', 60); r.shot(f'{label}_page3_again')
    check(r.snap() == s, f'{label}: L on page 1 opens page 3; nothing written')
    return s


def boot_to_list(r, tag):
    from campsel_nav import list_open
    for f in range(15000):
        w = r.where()
        r.run(1, ('START',) if f > 900 and f % 120 in range(60, 64) and not (w and w[1:3] == (1, 1)) else ())
        if list_open(r.h): return f
    check(False, f'{tag}: the list is up')
    return None


def phase_menu(a, x018, rows):
    say('--- menu: the Campaign select\'s Options, the three pages, SF3GLOBAL, a new game')
    from campsel_nav import list_open
    r = Run(a.cue, a.out, 'm1')
    if boot_to_list(r, 'm1') is None: return None
    r.run(40); r.shot('list')
    check(r.cfg() == [0] * 5 and r.newb() == [0] * 3,
          f'at the list the page bytes are 0 (no SF3GLOBAL: the build\'s defaults): {r.cfg()}, flag bytes 0x38-0x3A {r.newb()}')
    for _ in range(OPTIONS_DOWNS): r.tap('DOWN')
    if not a.no_difficulty:
        r.h.write(OPTIONS_PLUS, b'\x01')
        say('SYNTHETIC: 0x060214D1 set to 1 (as X032 sets it for a finished save): the difficulty row shown')
    r.tap('B', 4)
    up = wait_x018(r, x018)
    check(up is not None, f'Options: X018 at 0x06088000 ({up} frames)')
    if up is None: return None
    r.run(120)
    s1 = walk_pages(r, rows, 'menu')
    r.tap('A', 4)
    for i in range(3000):
        r.run(1)
        if list_open(r.h): break
    r.run(30); r.shot('list_again')
    sg = r.bram().get('SF3GLOBAL')
    check(sg is not None, 'SF3GLOBAL written')
    if sg is None: return None
    d = sg['data']
    say('SF3GLOBAL: ' + d.hex())
    o = d[28:48]
    check(len(d) == 48 and d[24] == 2, f'48 bytes, format {d[24]}')
    check(list(o[1:11]) == [s1[('gs', x)] for x in OPT], f'its options block +1..+10 = the original\'s bytes {list(o[1:11])}')
    check(list(o[11:16]) == [s1[('gs', x)] for x in CFG], f'+11..+15 = the game-state page bytes {list(o[11:16])}')
    check(o[16] == s1[('fl', 0x23)] & 0x30, f'+16 = the difficulty flags {o[16]:#04x}')
    check(list(o[17:20]) == [s1[('fl', b)] for b in NEWB], f'+17..+19 = flag bytes 0x38-0x3A {[hex(x) for x in o[17:20]]}')
    check(r.h.read(SG_RAM, 4) == b'SG01' and r.h.read(SG_RAM + 4, 20) == o, 'the resident copy (28 bytes) the same')
    raw = r.close()
    say('--- power cycle; Scenario 3\'s new game')
    r = Run(a.cue, a.out, 'm2', raw=raw)
    if boot_to_list(r, 'm2') is None: r.close(); return raw
    check(r.h.read(SG_RAM, 4) == b'SG01', 'SF3GLOBAL read at boot')
    # (26 Nov 2026) the list takes no input in its first frames: DOWN taps at once were lost and Scenario 1 started
    # (x018_cfg_menu3). Wait as campsel_nav does (40 frames of the list), then the cursor from Scenario 1
    r.run(40); r.shot('list')
    for _ in range(2): r.tap('DOWN')                              # Scenario 3 (the list: Synchronology, 1, 2, 3)
    r.tap('B', 4)
    r.run(6)
    choice = r.h.read(0x060FC440, 1)[0]                           # campsel.h CAMPSEL_CHOICE: 0x10 + the bank (0 = S3)
    check(choice == 0x10, f'Scenario 3 chosen on the list: the choice byte {choice:#x} (expected 0x10)')
    got = None
    for i in range(30000):
        w = r.where()
        b = ('B',) if i % 20 in range(10, 13) else ()
        if w and w[1] in (1, 4) and i % 120 in range(80, 84): b = ('START',)
        r.run(1, b)
        w = r.where()
        if w and w[1] == 0x2B and w[0] == S3_TABLE and i > 300:
            r.run(60); got = i; break
    check(got is not None, f'Scenario 3\'s new game reached scene 0x2B ({got})')
    if got is None:
        w = r.where()
        say(f'  the last state: table {w[0]:08X}, scene {w[1]:#x}, entry {w[2]}' if w else '  the last state: no game state')
        r.shot('new_game_failed')
    else:
        r.shot('new_game')
        s2 = r.snap()
        keep = [('gs', x) for x in OPT + CFG] + [('fl', b) for b in NEWB]
        bad = [(f'{w}{x:X}', s1[(w, x)], s2[(w, x)]) for w, x in keep if s1[(w, x)] != s2[(w, x)]]
        check(not bad, f'the new game\'s game state and flags hold every value set (SF3GLOBAL\'s defaults): '
              + ('all equal' if not bad else f'differ {bad}'))
        check(s2[('fl', 0x23)] & 0x30 == s1[('fl', 0x23)] & 0x30 and s2[('fl', 0x24)] & 0x20 == s1[('fl', 0x24)] & 0x20,
              f'the difficulty flags ({s2[("fl", 0x23)] & 0x30:#04x}) and Auto Camera\'s flag 0x125 ({s2[("fl", 0x24)] & 0x20:#04x}) as set')
    r.close()
    return raw


def turn_unit(r):
    g = r.gsb()
    i = r.h.r16(g + 0x2A)
    return r.h.r16(g + 0x2C + 2 * i) if i < 64 else 0xFFFF


def to_move_phase(r, limit=20000):
    """confirm tapped until a force member's turn under the player's control (record +0x96 0, side 0 or 7) shows its move
    range (colour_blind_scope_test's rule)"""
    still = 0
    for f in range(limit):
        u = turn_unit(r)
        mv = sum(1 for v in r.h.read(0x060B9000, 4096) if v == 1) if f % 10 == 0 else 0
        if f % 10 == 0:
            rec = 0x06033BE0 + 0xB0 * u if u < 60 else 0
            win = any(r.h.r32(0x0603BEC0 + 56 * k + 4) for k in range(12))     # (an X003 window open: the unit's HUD;
            #  the saved range and turn index are there before the battle shows)
            if f >= 300 and win and u < 60 and mv and not r.h.read(rec + 0x96, 1)[0] and r.h.read(rec + 0x97, 1)[0] in (0, 7):
                still += 10
                if still >= 60: return f
            else: still = 0
        r.run(1, ('B',) if (f % 20 in range(10, 13) and not (u < 60 and still)) else ())
    return None


def walcuray_level(r, path):
    import beetle
    r.h.save_state(path)
    ram = beetle.be16_words(beetle.sections(path)['SCSP']['RAM'])
    return struct.unpack_from('>H', ram, 0x9900 + 2 * 96 + 0x48)[0]


def wait_hum(r, limit=6000):
    """confirm tapped (as the title input) until the hum is on slot 2. (r39v_hum3) boot_continue's test (the save's scene
    and the battle-save flag in the game state) already holds at Gabriel's "Select record to load", where X032 shows the
    record's game state: the confirm loads it, and X1BTL304's init starts the hum before the player has control"""
    for f in range(limit):
        r.run(1, ('B',) if f % 20 in range(10, 13) else ())
        if r.h.r32(SND_CUR2) == 0x284: return f
    return None


def measure(r, frames, tag):
    """AI-led play (lockstep --auto's input: confirm every 20 frames, every force member on the field given the AI flag every
    30): the turn-start flights (MAP_OBJ's +52 / +56 while flying: +56 = +52 / 4 fast, / 8 normal), the AI's target cursor
    (the marker at MAP_OBJ +108: its +52, and how many frames it rests between hops while +52 is the AI's) and the enemies'
    walks (the walking enemy's object +52 while it moves, and its frames a cell)"""
    flights, markers, rests, walks = [], {}, [], []
    fl = None; prev_pos = None; still = 0; hopped = False
    wk = {}
    for f in range(frames):
        if f % 30 == 0:
            for cid in range(60):
                rec = 0x06033BE0 + 0xB0 * cid
                if r.h.read(rec + 0x99, 1)[0] and r.h.read(rec + 0x97, 1)[0] == 0 and r.h.r16(rec + 0x82):
                    r.h.write(rec + 0x96, b'\x01')
        r.run(1, ('B',) if f % 20 in range(10, 13) else ())
        if f % 600 == 0: r.shot(f'{tag[:7]}_{f:05d}')
        m = r.h.r32(MAP_OBJ)
        if not 0x06000000 <= m < 0x06100000: continue
        sp, ac = r.h.r32(m + 52), r.h.r32(m + 56)
        kind = 'fast' if ac and sp == 4 * ac and sp >= 0x200000 else 'normal' if ac and sp == 8 * ac and sp >= 0x100000 else None
        if kind and fl is None: fl = [f, sp, kind]
        elif not kind and fl is not None:
            flights.append((fl[2], fl[1], f - fl[0])); fl = None
        g = r.h.r32(m + 108)
        if 0x06000000 <= g < 0x06100000 and g != m and r.h.r32(g + 56) * 2 == r.h.r32(g + 52) and r.h.r32(g + 52) >= 0x100000:
            gs = r.h.r32(g + 52)
            markers[gs] = markers.get(gs, 0) + 1
            pos = (r.h.r32(g + 12), r.h.r32(g + 20))
            if pos == prev_pos: still += 1
            else:
                if hopped and 2 <= still <= 40: rests.append((gs, still))
                hopped = True; still = 0
            prev_pos = pos
        else:
            prev_pos = None; still = 0; hopped = False
        gsb = r.gsb(); i = r.h.r16(gsb + 0x2A)
        u = r.h.r16(gsb + 0x2C + 2 * i) if i < 64 else 0xFFFF
        if 0x80 <= u < 0xC0:
            o = r.h.r32(UNIT_OBJ + 4 * u)
            if 0x06000000 <= o < 0x06100000:
                rec = 0x060312A0 + 0xB0 * (u - 0x80)
                cell = (r.h.read(rec + 0x7C, 1)[0], r.h.read(rec + 0x7E, 1)[0])
                pos = (r.h.r32(o + 12), r.h.r32(o + 20))
                w = wk.get(u)
                if w is None or w['done']: w = wk[u] = dict(cells=0, last=cell, pos=pos, first=None, lastmove=None, speed=None, done=False,
                                                            side=r.h.read(rec + 0x97, 1)[0])
                if cell != w['last']: w['cells'] += 1; w['last'] = cell
                if pos != w['pos']:
                    if w['first'] is None: w['first'] = f; w['speed'] = r.h.r32(o + 52)
                    w['lastmove'] = f; w['pos'] = pos
        for v, w in wk.items():
            if v != u and not w['done']:
                w['done'] = True
                if w['first'] is not None and w['cells']: walks.append((v, w['cells'], w['lastmove'] - w['first'] + 1, w['speed'], w['side']))
    say(f'{tag}: {len(flights)} turn-start flights: ' + ', '.join(f'{k} +52 {sp:#x} {n} frames' for k, sp, n in flights[:10]))
    say(f'{tag}: target markers (+52: frames seen) {", ".join(f"{k:#x}: {v}" for k, v in sorted(markers.items()))}; '
        f'rests between hops (marker +52, frames) {rests[:12]}')
    say(f'{tag}: {len(walks)} enemy walks: ' + ', '.join(f'unit {v:#x} side {sd} {c} cells in {n} frames (+52 {sp:#x})' for v, c, n, sp, sd in walks[:8]))
    return flights, markers, rests, walks


def boot_continue(r, scene, limit=20000):
    """the title input (emu/bootstep.py --title --auto: confirm every 20 frames, Start every 120 from 900) until the save's
    scene runs. (26 Nov 2026, round 39) On an all-in-one the Campaign select comes up after the title: Scenario 3 chosen
    there (emu/campsel_nav.py, 2 DOWNs from Scenario 1, as definitive_test.py's S3 Continue); without it the confirm taps
    take the cursor's entry, Scenario 1 (r39v_hum's first run, on the all-in-one, never reached the battle). A Standalone
    has no list: the navigator passes the buttons on. Each scene change is reported. The test holds already at Gabriel's
    record list (X032 shows the record's game state): the caller keeps confirming (to_move_phase, wait_hum)"""
    from libretro_host import PAD
    from campsel_nav import CampselNav
    nav, last = CampselNav(2), None
    for f in range(limit):
        b = ('B',) if f % 20 in range(10, 13) else ()
        if f > 900 and f % 120 in range(60, 64): b = ('START',)
        r.h.buttons = nav.buttons(r.h, {PAD[x] for x in b}); r.h.run(1); r.frame += 1
        w = r.where()
        if w and w[1:3] != (last or (0, None, None))[1:3]:
            last = w; say(f'   frame {f}: scene {w[1]} entry {w[2]}' + (f' (the Campaign select chose {nav.choice:#x})'
                                                                       if nav.choice is not None else ''))
        if f > 1200 and w and w[1] == scene and r.h.read(0x06030FA0 + (0x103 >> 3), 1)[0] & (1 << (0x103 & 7)):
            return f
    return None


def continue_battle(a, files, tag, scene, raw=None):
    r = Run(a.cue, a.out, tag, files=files, raw=raw)
    f = boot_continue(r, scene)
    check(f is not None, f'{tag}: Continue: the battle (scene {scene}) runs at frame {f}')
    if f is None: r.close(); return None
    r.shot('battle')
    return r


def phase_battle(a, x018, x032, rows, raw_bram=None):
    import game_lockstep as G
    fname, rec = a.save.split(':')
    stored, data = G.raw_records(os.path.join(WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    save = [f for f in U.bram_files(G.bkr(stored)) if f['name'].startswith('SFORCE33')][0]
    scene = struct.unpack_from('>H', save['data'], 0xC + 0x10)[0]
    say(f'--- battle: the user\'s {fname} {rec} (scene {scene}, battle {struct.unpack_from(">H", save["data"], 0xC + 0x18)[0]}), '
        f'its page bytes {[save["data"][0xC + o] for o in CFG]}')
    files = [(save['name'].encode(), save['comment'], save['date'], save['data'])]
    # core 1: the page in battle, the C display, the save, then AI-led with the changes
    r = continue_battle(a, files, 'b1', scene, raw_bram)
    if r is None: return
    check(r.cfg() == [0] * 5, f'the save\'s page bytes in the game state: {r.cfg()} (0: the build\'s defaults)')
    m = to_move_phase(r)
    check(m is not None, f'a force member\'s move phase (unit {turn_unit(r)}, frame +{m})')
    if m is None: return
    r.shot('move')
    r.tap('A', 30); r.shot('free_cursor')
    r.tap('START', 4)
    up = wait_x018(r, x018)
    check(up is not None, f'Start on the free cursor opens X018\'s options ({up} frames)')
    if up is None: return
    r.run(120); r.shot('battle_page1')
    c1 = page3_battle(r, rows, 'battle')
    r.tap('A', 4); r.run(120); r.shot('battle_back')
    check(r.cfg() == c1, 'B leaves the options; the page bytes kept')
    r.tap('R', 30); r.run(60); r.shot('c_display')
    cb = [r.h.r16(CB_RGB + 2 * k) for k in range(33)]
    check(r.h.r32(CB_STATE) == CB_SHOW and cb == cb_palette(2),
          f'Saturn C: the C display\'s colours are the white / red palette (CB_STATE {r.h.r32(CB_STATE):#x}; CB_RGB move 12 '
          f'{cb[12]:#06x}, attack 15 {cb[31]:#06x})')
    r.tap('A', 30); r.run(60)
    say('--- the game saved from the battle map\'s menu')
    before = {n: f_['data'] for n, f_ in r.bram().items()}
    saved = save_from_map_menu(r, before, x032)
    check(saved, 'the battle map menu\'s Save wrote the save file')
    raw_saved = r.bram_raw() if saved else None
    r.close()
    # core 2: the power cycle and Continue; then AI-led with the changes the save kept
    chg = ([], {}, [], [])
    if raw_saved:
        say('--- a power cycle (the memory out of the core, a new core) and Continue')
        r = continue_battle(a, [], 'b2', scene, raw_saved)
        if r is not None:
            check(r.cfg() == c1, f'the page bytes kept through the save: {r.cfg()} (set {c1})')
            m = to_move_phase(r)
            check(m is not None, f'b2: a force member\'s move phase (unit {turn_unit(r)})')
            chg = measure(r, a.frames, 'changed (cursor normal, enemies 3x)')
            r.close()
    # core 3: the defaults
    r = continue_battle(a, files, 'b3', scene, raw_bram)
    if r is None: return
    m = to_move_phase(r)
    check(m is not None, f'b3: a force member\'s move phase (unit {turn_unit(r)})')
    base = measure(r, a.frames, 'defaults (cursor fast, enemies 1x)')
    r.close()
    fb, fc = base[0], chg[0]
    check(fb and all(k == 'fast' for k, *_ in fb), f'defaults: every turn-start flight fast ({len(fb)} flights)')
    check(fc and all(k == 'normal' for k, *_ in fc), f'changed: every turn-start flight normal ({len(fc)} flights)')
    check(0x200000 in base[1], f'defaults: the AI\'s target marker at 0x200000 (fast) seen ({base[1].get(0x200000, 0)} frames)')
    check(chg[1] and 0x200000 not in chg[1], f'changed: no target marker at 0x200000 (normal cursor): {sorted(chg[1])}')
    rb = sorted(n for sp, n in base[2] if sp == 0x200000 and n >= 10); rc = sorted(n for sp, n in chg[2] if sp == 0x100000 and n >= 10)
    say(f'the AI marker\'s rests at a candidate (10 frames or more): defaults (fast) {rb}, changed (normal) {rc}')
    med = lambda v: v[len(v) // 2] if v else None
    check(rb and rc and med(rc) - med(rb) >= 4, f'the rest at each candidate {med(rc) - med(rb) if rb and rc else None} frames longer with the normal cursor (median {med(rb)} -> {med(rc)}; the pause 5 -> 10)')
    # an enemy by the item's rule (X007_ENEMY_SIDE: side +0x97 none of 0, 3, 6, 7, 8, 9); the others walk at 1x in both
    en = lambda sd: sd not in (0, 3, 6, 7, 8, 9)
    wb, wc = base[3], chg[3]
    say(f'enemy walks, frames a cell: defaults {[(hex(v), sd, round(n / c, 1)) for v, c, n, _, sd in wb]}, changed '
        f'{[(hex(v), sd, round(n / c, 1)) for v, c, n, _, sd in wc]}')
    check(wb and all(sp == 0x80000 for *_, sp, sd in wb), 'defaults: every monster walks at +52 0x80000 (1x)')
    check([w for w in wc if en(w[4])] and all(sp == 0x180000 for *_, sp, sd in wc if en(sd)),
          f'changed: the enemies (side not 0, 3, 6-9) walk at +52 0x180000 (3x): {[(hex(v), sd) for v, *_, sd in wc if en(sd)]}')
    check(all(sp == 0x80000 for *_, sp, sd in wc if not en(sd)),
          f'changed: the other monsters at 1x as the item\'s rule has it: {[(hex(v), sd) for v, *_, sd in wc if not en(sd)]}')


def phase_hum(a, x018, x032, rows, raw_bram=None):
    """(round 39, 26 Nov 2026) Walcuray's hum at the page's levels in real play: the user's save of his battle (--save,
    Ch1 SFORCE33_11: S3 battle 4, scene 7) continued: the hum (effect 0x284 on song player 2, SND_CUR2) at the default's
    level (the save's page bytes 0: the build's QUIET_WALCURAY, 50 % in the Definitive: CFG_LEVELS 111), read from a state
    (the driver's player 2 level, sound RAM 0x9A08); then on page 3 the Walcuray row one step right (75 %: +0x11A = 120 + 1),
    the game saved from the battle map's menu, a power cycle and Continue: the hum at 120"""
    import game_lockstep as G
    w = next(x for x in rows if x['k'] == 'walcuray')
    fname, rec = a.save.split(':')
    stored, data = G.raw_records(os.path.join(WORK, 'incoming', 'saves_2026-11-02', fname))[rec]
    save = [f for f in U.bram_files(G.bkr(stored)) if f['name'].startswith('SFORCE33')][0]
    scene = struct.unpack_from('>H', save['data'], 0xC + 0x10)[0]
    say(f'--- the hum: the user\'s {fname} {rec} (scene {scene}, battle {struct.unpack_from(">H", save["data"], 0xC + 0x18)[0]}), '
        f'its page bytes {[save["data"][0xC + o] for o in CFG]}')
    # X1BTL304's init (0x0605EB8C) starts the hum only with flag 0x301 clear (set while Walcuray is quiet: 0x0605E774 stops
    # it, 0xFB, and sets the flag); a save made then continues without it (r39v_hum2: Ch1 SFORCE33_13 has it set, _11 not)
    f301 = save['data'][0x1AC + (0x301 >> 3)] >> (0x301 & 7) & 1
    check(not f301, f'the save\'s flag 0x301 clear (X1BTL304 starts the hum on Continue): {f301}')
    if f301: return
    files = [(save['name'].encode(), save['comment'], save['date'], save['data'])]
    r = continue_battle(a, files, 'h1', scene, raw_bram)
    if r is None: return
    f = wait_hum(r)
    check(f is not None, f'h1: the hum (0x284 on player 2) started ({f} frames after the record scene showed, confirm tapped)')
    if f is None: r.close(); return
    r.run(60)
    lv = walcuray_level(r, os.path.join(a.out, 'h1_hum.state'))
    check(lv == WQ_LEVELS[w['d']], f'h1: the hum at the default\'s level: player 2 {lv} (CFG_LEVELS[{w["d"]}] = {WQ_LEVELS[w["d"]]})')
    m = to_move_phase(r)
    check(m is not None, f'h1: a force member\'s move phase (unit {turn_unit(r)}, frame +{m})')
    if m is None: r.close(); return
    r.tap('A', 30); r.tap('START', 4)
    up = wait_x018(r, x018)
    check(up is not None, f'h1: Start on the free cursor opens X018\'s options ({up} frames)')
    if up is None: r.close(); return
    r.run(120)
    r.tap('L2', 60)
    p3 = [x['k'] for x in rows if x['p'] == 3]
    for _ in range(p3.index('walcuray')): r.tap('DOWN', 14)
    r.tap('RIGHT', 14); r.run(20); r.shot('h1_walcuray_75')
    want = min(w['d'] + 1, w['last'])
    check(r.cfg()[2] == WQ_LEVELS[want] + 1, f'h1: Walcuray one step right ({want}): +0x11A = {r.cfg()[2]} (level {WQ_LEVELS[want]} + 1)')
    r.tap('A', 4); r.run(120)
    r.tap('A', 30); r.run(60)
    before = {n: f_['data'] for n, f_ in r.bram().items()}
    saved = save_from_map_menu(r, before, x032, over=True)   # (the all-in-one: no room for a new file)
    check(saved, 'h1: the battle map menu\'s Save wrote the save file')
    raw_saved = r.bram_raw() if saved else None
    r.close()
    if not raw_saved: return
    say('--- a power cycle (the memory out of the core, a new core) and Continue')
    r = continue_battle(a, [], 'h2', scene, raw_saved)
    if r is None: return
    f = wait_hum(r)
    check(f is not None, f'h2: the hum started ({f} frames after the record scene showed, confirm tapped)')
    if f is not None:
        r.run(60)
        lv = walcuray_level(r, os.path.join(a.out, 'h2_hum.state'))
        check(lv == WQ_LEVELS[want], f'h2: the hum at the page\'s level: player 2 {lv} (CFG_LEVELS[{want}] = {WQ_LEVELS[want]})')
    r.close()


def save_from_map_menu(r, before, x032, limit=6000, over=False):
    """the free cursor (Saturn B), walked with the D-pad until its marker (MAP_OBJ +108, the cell x007_map_look picks)
    stands on a cell no unit stands on; confirm: the battle map's menu (x007_map_menu); Down and confirm: Save (file
    0x1DE, X032, export 9); then confirm tapped until a save file of the memory changes. OVER (r39v_hum4, the all-in-one
    with SAVE_UNIFIED): a Continue of an original file gives no save slot (x032_load), so no "save here?": the file
    menu's icons come up on New (icon 0), and the internal memory, holding the user's 381-block S3 file, has no room
    for a new file. LEFT picks icon 1, Save over a file (x032_input: left 1), whose pick deletes the file and writes the
    game again (x032_fm_do save k 1), as a player with a full memory would"""
    from libretro_host import PAD
    r.tap('A', 40)
    used = set()
    for base, n in ((0x06033BE0, 60), (0x060312A0, 60)):
        for k in range(n):
            rec = base + 0xB0 * k
            if r.h.read(rec + 0x99, 1)[0]: used.add((r.h.read(rec + 0x7C, 1)[0], r.h.read(rec + 0x7E, 1)[0]))
    def cell():
        g = r.h.r32(r.h.r32(MAP_OBJ) + 108)
        return r.h.r32(g + 12) >> 21, r.h.r32(g + 20) >> 21
    c0 = cell(); got = None
    for d in ('LEFT', 'RIGHT', 'UP', 'DOWN'):
        for f in range(90):
            r.h.buttons = {PAD[d]}; r.h.run(1)
            if cell() not in used and cell() != c0: break
        r.h.buttons = set(); r.run(30)
        if cell() not in used: got = cell(); break
        for f in range(90):                      # (back where it was before the next direction)
            r.h.buttons = {PAD[{'LEFT': 'RIGHT', 'RIGHT': 'LEFT', 'UP': 'DOWN', 'DOWN': 'UP'}[d]]}; r.h.run(1)
            if cell() == c0: break
        r.h.buttons = set(); r.run(20)
    say(f'the free cursor walked from cell {c0} to {got} (no unit there)')
    r.shot('cursor_empty_cell')
    r.tap('B', 90); r.shot('map_menu')
    r.tap('DOWN', 30); r.shot('map_menu_down')
    r.tap('B', 4)
    up = None
    want = x032[0x100:0x140]
    for f in range(1500):
        r.run(1)
        if r.h.read(0x06088100, 64) == want: up = f; break
    check(up is not None, f'Save on the battle map\'s menu: X032 at 0x06088000 ({up} frames)')
    r.run(120); r.shot('save_screen')
    if over: r.tap('LEFT', 30); r.shot('save_over')
    for f in range(limit):
        r.run(1, ('B',) if f % 60 in range(30, 34) else ())
        if f % 60 == 0:
            now = {n: x_['data'] for n, x_ in r.bram().items()}
            if any(n.startswith(('SFORCE33', 'SF3DEF')) and now.get(n) != before.get(n) for n in now):
                r.run(120); r.shot('saved'); return True
            if f % 600 == 0: r.shot(f'saving_{f}')
    r.shot('not_saved')
    return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--phase', default='all')
    ap.add_argument('--save', default='ExternalBackupRAM-Sc3-Ch1.bin:SFORCE33_07')
    ap.add_argument('--frames', type=int, default=6000)
    ap.add_argument('--layout', default='full', choices=('full', 'definitive', 'nosort'), help='the rows the image has (see above)')
    ap.add_argument('--no-difficulty', action='store_true', help='leave 0x060214D1 as it is (no difficulty row)')
    a = ap.parse_args()
    a.cue = os.path.abspath(a.cue); a.out = os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    x018 = x018_bytes(a.cue)
    rows = layout(a.layout, not a.no_difficulty)
    say(f'layout {a.layout}: {len(rows)} rows (page 1 {sum(x["p"] == 1 for x in rows)}, page 2 {sum(x["p"] == 2 for x in rows)}, '
        f'page 3 {sum(x["p"] == 3 for x in rows)})')
    if a.phase in ('menu', 'all'): phase_menu(a, x018, rows)
    if a.phase in ('battle', 'all'): phase_battle(a, x018, module_bytes(a.cue, 'X032.BIN'), rows)
    if a.phase == 'hum': phase_hum(a, x018, module_bytes(a.cue, 'X032.BIN'), rows)
    say('PASS' if checks and all(checks) else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    sys.exit(0 if checks and all(checks) else 1)


if __name__ == '__main__':
    main()
