"""Reserves always accessible in play (OPT_RESERVES_ALWAYS; the user, 26 Nov 2026, round 41: docs/DECISIONS.md) on the
all-in-one Definitive built with the switch, in Beetle: one of the user's real saves continued, the HQ's party screen opened
by talking to the HQ's person, and what the screen and the force hold read from RAM and checked against a model of the rule.

    python -I emu/reserves_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--hq ROW[:ENTRY]] [--stand-ins]
                                   [--scroll N] [--swap] [--lock] [--battle [--fresh-battle] [--activate G:ID,..]]
                                   [--sort high|low] [--grid 3|4] [--frames N]

The file (an original SFORCE31/32/33 file of Work/saves or Work/incoming/saves_2026-11-02, SF3X's compressed S3 files
decoded to the game's own) is the only one in the internal backup RAM; the image boots as emu/sync_save_play.py's
second part does: the title, the Campaign select's Scenario 3 (emu/campsel_nav.py; Scenario 1's and 2's entries open their own
title flow, X1DREAM's lines, which this driver doesn't answer), S3's Gabriel's room, the file menu's Continue, the list (FM_SCEN 4:
every scenario's games), the file, which loads in its own bank.
--hq ROW: the bank's scene row ROW asked for from the loaded field (SYNTHETIC: a scene request, as bestiary_test.py
  --scene), for a save made away from an HQ.
--stand-ins [A-B]: SYNTHETIC: every character 0-59 (or A-B: 40-59 are the S3 recruits FACE32C has faces for, with 7, 31,
  32) not in the controlled force put in its reserve, standing in for a character
  mod's recruits (ids 61-126 need the Character extension's engine part, not built yet): a reserve far over 21. The other
  forces' heroes (0, 7, 0x14) stay out: a mod's recruits are none of them, and the screen keeps one hero cell (LEAD_CELLS).
--join ID,..: SYNTHETIC: recruits who join later put in the active force (a force over the next battle's limit).
--level ID=LV,..: SYNTHETIC: levels set (e.g. the leader the lowest, so the rule's "never the leader" shows).
--grid 3|4 (27 Nov 2026, round 42 RA4): the reserve window's width the image was built with: 3 (main), 4 (the RA4 variant
  for the user's comparison, branch reserves-3-grid4: 3 rows of 4, its variables moved, its x026.c RA4_AT; it scrolls a row
  at a time: use --scroll there with PAGE 1).
--pages N (round 43, RA5 a): with the cursor on the party, Saturn R (Beetle's RetroPad R2) N times then L (L2) back: a page (9) at a time, the cursor kept.
--sort high|low: an image built with Sort HQ by Level too: the order X steps on the party screen (game state +0xF7's high nibble,
  config_page.h CFG_SORT) set to it as the screen opens (SYNTHETIC: a poke standing in for the page's row); the party's
  cells and RES_ALL are then expected in effective-level order (highest or lowest first, equal levels in id order).
Then each talk target of the room in turn (emu/npc_visit.py: placed beside it, the talk button) until the HQ's menu is up
(X026 export 1's record 0x0607F200: messages 0x42-0x45), its fourth icon (bottom: the party screen) chosen; when the
reserve is empty after the HQ's fit, the scene says its line instead (as the original) and the force is checked alone.
Checked on the screen (X026's variables, decomp/s3/x026.c):
- the active force (X002 nibbles) against the model: the limit of the next battle (reserve_limits.h's run of the save's
  bank, the first battle whose won flag is clear; 12 when none) and x002_force_fit's rule from the force before the
  HQ (the lowest effective levels to the reserve, never the leader or Gracia; the reserve's highest levels into empty
  places);
- the grid: the party's cells the active members in id order, the reserve's the first nine of RES_ALL, RES_ALL the whole
  reserve in id order, the arrows (ARROW_UP / ARROW_DN) as the rows above and below;
- --lock: confirm on every hero's (0, 0x14, 7), the leader's and Gracia's party cell picks nothing (the second cursor not
  made; round 41 R5, O127: two heroes in the force, e.g. --join 0, both locked);
- --scroll N: the cursor into the reserve and down past its bottom row N times: each the next page (RES_TOP 3 rows on; round 43
  RA5 a: pages as the PD's Battle Mode), the cursor on the page's top row, the window's cells RES_ALL's page, the arrows;
- --swap: a reserve member of the scrolled window swapped with the party's second cell: their nibbles, RES_ALL in place;
- cancel closes the screen and the HQ's menu; the force afterwards.
--battle: no HQ: confirm tapped until the battle's deployment (x012_battle_deploy: the characters' +0x99 set): the
  deployed characters against the model's trim to the battle table's usable slots (the save made in a battle's field).
--fresh-battle (with --battle; 27 Nov 2026, round 42 RA3): a save made during a battle (flag 0x109 set: the battle
  resumes, no deployment) started over: flag 0x109 cleared the moment the loaded game state shows the save's scene, before
  X007 sets the battle up (SYNTHETIC). Every force a table of the battle deploys (S3's 0x6C, X1BTL328: tables 1-3 of 12)
  is checked: its active members after the deployment against the model's fit of that force to its table's 12 by level,
  its own hero kept (0, 0x14, 7 in it; game state +0x100 for the controlled force).
--activate G:ID,..[;G:ID,..]: SYNTHETIC (with --fresh-battle, poked with it): those members put in force G as active ones
  (a force over its table's slots).
Writes OUT/report.txt and screenshots. Exit 1 when a check fails."""
import os, sys, struct, argparse, tempfile
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
for d_ in (HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'decomp')):
    if d_ not in sys.path: sys.path.insert(0, d_)
import save_unified as U                                   # noqa: E402
import save_stages_play as P                               # noqa: E402
import banks_s1test as T                                   # noqa: E402
import npc_visit as NV                                     # noqa: E402
from sf3save import decode                                 # noqa: E402
from campsel_nav import CampselNav                         # noqa: E402
from sync_save_play import RECS, FILES, FM_STATE, FM_SCEN, MENU_REC   # noqa: E402,F401
import gen_reserve_limits as RL                            # noqa: E402

GSP, FLAGS, CHARS = 0x0602A054, 0x06030FA0, 0x06033BE0
# X026 (decomp/s3/x026.c): its variables after the module
GRID, ACTIVE_N, RESERVE_N, CUR, LEAD = 0x0607F1D0, 0x0607F1FC, 0x0607EC80, 0x0607EDA0, 0x0607ECD0
WIN_ACTIVE, WIN_RESERVE, RES_ALL, RES_ALLN, RES_TOP = 0x0607ECE0, 0x0607EC7C, 0x0607F370, 0x0607F490, 0x0607F494
RW = 3                                                     # the reserve's columns (--grid; layout())
PAGE = 3                                                   # RES_TOP's step a page (round 43, RA5 a: 3 rows a page)
# the 4-wide reserve (round 42, RA4; x026.c RA4_AT): GRID [3][8], the variables after FACES moved into DEPOT_KINDS
GRID4, RESERVE_N4, LEAD4, WIN_ACTIVE4, WIN_RESERVE4 = 0x0607F750, 0x0607F874, 0x0607F880, 0x0607F87C, 0x0607F870
HEROES = (0, 0x14, 7)
ARROW_UP, ARROW_DN, CURSOR2, HQ_REC = 0x0607DC74, 0x0607DC78, 0x0607F1C4, 0x0607F200
BANK_OF_WORD = {1: 1, 2: 2, 3: 0}                          # the save word's scenario digit -> the bank (0 S3)
SCEN_OF_BANK = {0: 'S3', 1: 'S1', 2: 'S2'}


def s16(v): return v - 0x10000 if v & 0x8000 else v


def layout(rw):
    """the X026 variables' places for a reserve rw wide (3: the original's; 4: RA4's)"""
    global GRID, RESERVE_N, LEAD, WIN_ACTIVE, WIN_RESERVE, RW
    RW = rw
    if rw == 4: GRID, RESERVE_N, LEAD, WIN_ACTIVE, WIN_RESERVE = GRID4, RESERVE_N4, LEAD4, WIN_ACTIVE4, WIN_RESERVE4


def level_order(ids, lv, sort):
    """x026_lists' order: id order, or Sort HQ by Level's (effective level, highest or lowest first; ties in id order)"""
    if sort == 'high': return sorted(ids, key=lambda i: -lv[i])
    if sort == 'low': return sorted(ids, key=lambda i: lv[i])
    return list(ids)


def force_hero(nib, g, lead):
    """the hero x012_battle_deploy keeps in force g's fit: the leader when it is in g, else 0, 0x14, 7 in g"""
    if nib[lead] & 7 == g: return lead
    return next((x for x in HEROES if nib[x] & 7 == g), lead)


class Run:
    def __init__(self, a):
        from libretro_host import Host, PAD, POKE_CORE
        self.PAD, self.a, self.lines, self.fails, self.k = PAD, a, [], 0, 0
        os.makedirs(a.out, exist_ok=True)
        saves = tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP'))
        f = next((f for f in U.bram_files(open(a.bram, 'rb').read()) if f['name'] == a.file), None)
        if not f: sys.exit(f'{a.file}: not in {a.bram}')
        data, _ = decode(f['data'])
        self.save = data
        self.word = struct.unpack_from('>I', data, 8)[0]
        self.bank = BANK_OF_WORD.get((self.word >> 4) & 15, 0)
        self.say(f'real-play save: the user\'s {a.file} from {os.path.basename(a.bram)} (word {self.word:#x}, scene '
                 f'{struct.unpack_from(">h", data, 12 + 0x10)[0]}, {len(data)} bytes{", SF3X compression undone" if data != f["data"] else ""}), '
                 f'the only file in the internal backup RAM')
        open(os.path.join(saves, os.path.splitext(os.path.basename(a.image))[0] + '.bkr'), 'wb').write(
            P.bram_image([(f['name'].encode(), f['comment'], f['date'], data)]))
        self.h = Host(core=POKE_CORE, options={'beetle_saturn_cart': T.CARTS[a.cart]}, saves=saves)
        self.h.load_game(a.image)

    def say(self, t):
        self.lines.append(t); print(t, flush=True)

    def check(self, ok, t):
        self.say(('PASS ' if ok else 'FAIL ') + t)
        if not ok: self.fails += 1

    def shot(self, n):
        try: self.h.screenshot(os.path.join(self.a.out, f'{self.k:02d}_{n}.png'))
        except Exception: pass
        self.k += 1

    def run(self, n, b=()):
        for _ in range(n):
            self.h.buttons = {self.PAD[x] for x in b}; self.h.run(1)

    def tap(self, b, rest=14):
        self.run(3, (b,)); self.run(rest)

    # ---- the force in RAM ------------------------------------------------------------------------------------------
    def gs(self): return self.h.r32(GSP)

    def force(self):
        """(group, leader, {id: nibble}, {id: effective level}, won battle ids)"""
        h, gs = self.h, self.gs()
        grp, lead = h.read(gs + 0x102, 1)[0], h.read(gs + 0x100, 1)[0]
        fl = h.read(FLAGS, 0x200)
        nib = {i: (fl[i >> 1] >> (4 * (i & 1))) & 15 for i in range(60)}
        lv = {}
        for i in range(60):
            r = h.read(CHARS + 0xB0 * i, 0xB0)
            v = r[0x13] + (10 if r[0x78] > 31 else 0) + (20 if r[0x78] > 71 else 0)
            lv[i] = v
        won = [b for b in range(128) if fl[0x70 + (b >> 3)] >> (b & 7) & 1]
        return grp, lead, nib, lv, won

    def names(self, ids):
        return ', '.join(f'{i} ' + ''.join(chr(c) if 32 <= c < 127 else '?' for c in self.h.read(CHARS + 0xB0 * i, 12).split(bytes(1))[0])
                         for i in ids)              # (printable ASCII: a record not yet set up holds other bytes)

    # ---- the model ---------------------------------------------------------------------------------------------------
    def limit(self, grp, won):
        scen = SCEN_OF_BANK.get(self.bank)
        if not scen: return 12, 'the bank has no run: 12'
        group = {'S1': 1, 'S2': 2, 'S3': 3}[scen]
        first, lim = RL.run(scen, group)
        if grp != group: return 12, f'the controlled force {grp} is not {scen}\'s group {group}: 12'
        for k, v in enumerate(lim):
            if first + k not in won: return v, f'{scen}\'s next battle {first + k:#04x} (won flag clear), its table {group}: {v}'
        return 12, f'every battle of {scen}\'s run {first:#04x}-{first + len(lim) - 1:#04x} won: 12'

    @staticmethod
    def fit(nib, lv, grp, lead, want):
        """x002_force_fit (0x0602A840) on a copy of the nibbles: (the active list, the reserve list) after"""
        nib = dict(nib)
        for _ in range(21):
            act = [i for i in range(60) if nib[i] & 15 == grp]
            if want == len(act): break
            add = want >= len(act)
            ids = [i for i in range(60) if nib[i] & 15 == grp | 8] if add else act
            if add and not ids: break
            best, bl = -1, 0 if add else 100
            for i in ids:
                if not add and i in (lead, 31): continue
                if (lv[i] < bl) if add else (lv[i] > bl): continue
                best, bl = i, lv[i]
            if best < 0: continue
            nib[best] = nib[best] & 7 if add else nib[best] | 8
        return ([i for i in range(60) if nib[i] & 15 == grp], [i for i in range(60) if nib[i] & 15 == grp | 8])

    # ---- the boot: the file continued --------------------------------------------------------------------------------
    def boot(self, at_load=None):
        """at_load(f): called once, the first frame the loaded game state shows the file's scene (before it sets up)"""
        h, PAD = self.h, self.PAD
        nav = CampselNav(2)          # Scenario 3: its Gabriel's room lists every scenario's files (S1's, S2's own rooms don't)
        menu, listed, cleared, tries = None, None, False, 0
        dirs = ['LEFT', 'RIGHT', 'UP']
        scene = struct.unpack_from('>h', self.save, 12 + 0x10)[0]
        for f in range(self.a.frames):
            w = T.where(h)
            sc = (w[1], w[2]) if w else None
            b = set()
            if sc and sc[0] == 0 and not cleared:
                h.write(MENU_REC + 0xF4, bytes(8)); cleared = True
            if listed is not None:
                if at_load and sc and sc[0] == scene:
                    at_load(f); at_load = None
                if f > listed + 100 and sc and sc[0] == scene and f > listed + 400:
                    self.say(f'frame {f}: the file\'s scene {scene} (entry {sc[1]})'); return True
                b = {PAD['B']} if f % 60 in range(30, 33) else set()
            elif sc == (1, 2): b = {PAD['B']} if f % 120 in range(60, 63) else set()
            elif sc and sc[0] == 0 and nav.chosen is None: b = {PAD['START']} if f % 120 in range(60, 63) else set()
            elif sc == (1, 1) and nav.chosen is not None:
                if menu is None and cleared and h.r32(MENU_REC + 0xF4) == 0x1D and h.r32(MENU_REC + 0xF8) == 0x1E:
                    menu = f
                if menu is not None:
                    t = f - menu
                    d = dirs[tries % len(dirs)]
                    b = {PAD[d]} if t in range(60, 64) else {PAD['B']} if t in range(130, 133) else set()
                    if t in range(420, 424) or t in range(480, 484): b = {PAD['A']}
                    if t == 600: menu, tries = f - 30, tries + 1
                else:
                    b = {PAD['B']} if f % 150 in range(100, 103) else set()
            h.buttons = nav.buttons(h, b); h.run(1)
            if menu is not None and listed is None and h.read(FM_STATE, 1)[0] == 1 and h.read(FM_SCEN, 1)[0] == 4 \
                    and h.read(FILES + 2, 1)[0]:
                listed = f
                self.run(90); self.shot('continue_list')
                self.run(4, ('B',)); self.run(10)
        self.say(f'NOT LOADED: the file\'s scene {scene} was not reached in {self.a.frames} frames'); self.shot('not_loaded')
        return False

    def settle(self, frames=6000):
        """until the field loop idles 30 frames: talk taps for 600 frames (they turn a cutscene's pages: SFORCE33_14's HQ
        plays a long one after the load), then cancel taps for 300 (they leave a menu: a church save continues in the
        priest's menu, where the talk button chose its first icon again and again, SFORCE33_12), in turn"""
        talk, back = NV.buttons(self.h)
        idle = 0
        for f in range(frames):
            if NV.is_idle(self.h):
                idle += 1
                if idle >= 30: return True
                self.run(1)
            else:
                idle = 0
                b = talk if f % 900 < 600 else back
                self.run(1, (b,) if f % 20 in range(10, 13) else ())
        return False

    def request(self, row, entry):
        """the scene row asked for as a warp does (bestiary_test.request_scene)"""
        h = self.h
        for _ in range(0, 12000, 40):
            cand = h.state_bytes()
            gs = self.gs()
            h.write(gs + 0x10, struct.pack('>HH', row, entry))
            h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
            h.buttons = set(); h.run(3)
            if h.r32(h.r32(0x0602A06C) + 4) != 999:
                h.run(600)
                return h.r16(self.gs() + 0x10), h.r16(self.gs() + 0x12)
            h.load_state(cand)
            self.run(3, (NV.buttons(h)[1],)); self.run(37)          # (cancel: talk would start a talk beside someone)
        return None

    # ---- the HQ's person -----------------------------------------------------------------------------------------------
    def hq_menu_up(self):
        return [self.h.r32(HQ_REC + 0xF4 + 4 * k) for k in range(4)] == [0x42, 0x43, 0x44, 0x45]

    def find_hq(self):
        h = self.h
        talk, back = NV.buttons(h)
        tried = set()
        for rnd in range(3):
            for t in NV.targets(h):
                key = (t['kind'], t['id'])
                if key in tried: continue
                tried.add(key)
                h.write(HQ_REC + 0xF4, bytes(16))
                if not NV.place(h, t): continue
                self.run(2); self.tap(talk, 5)
                for f in range(1500):
                    if self.hq_menu_up():
                        self.say(f'the HQ\'s menu: {NV.name(t)} (talk row {t["row"]:08X}, action {t["action"]:08X}), after {f} frames')
                        return t
                    st = NV.text_state(h)
                    if st == 'typing': self.run(1, (talk,))
                    elif st == 'wait': self.tap(talk, 5)
                    elif NV.is_idle(h) and f > 60: break
                    elif f % 90 == 89: self.tap(back, 5)
                    else: self.run(1)
                self.settle(600)
        return None

    # ---- the party screen ------------------------------------------------------------------------------------------------
    def screen(self):
        h = self.h
        gw = 4 + RW
        g = [[s16(h.r16(GRID + 2 * gw * r + 2 * c)) for c in range(gw)] for r in range(3)]
        party = [g[r][c] for r in range(3) for c in range(4)]
        res = [g[r][c] for r in range(3) for c in range(4, gw)]
        n_all = struct.unpack('>i', h.read(RES_ALLN, 4))[0]
        all_ = [s16(h.r16(RES_ALL + 2 * k)) for k in range(max(0, min(n_all, 143)))]
        cur = h.read(CUR, 6)
        return dict(party=party, res=res, all=all_, n_all=n_all, top=struct.unpack('>i', h.read(RES_TOP, 4))[0],
                    up=h.r32(ARROW_UP), dn=h.r32(ARROW_DN), list=cur[0], mode=cur[1], col=s16(int.from_bytes(cur[2:4], 'big')),
                    row=s16(int.from_bytes(cur[4:6], 'big')), lead=[struct.unpack('>i', h.read(LEAD + 4 * k, 4))[0] for k in range(4)])

    def move_to(self, col, row):
        for _ in range(20):
            s = self.screen()
            if (s['col'], s['row']) == (col, row): return True
            d = 'RIGHT' if s['col'] < col else 'LEFT' if s['col'] > col else 'DOWN' if s['row'] < row else 'UP'
            self.tap(d)
        return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--hq'); ap.add_argument('--stand-ins', nargs='?', const='0-59', default=None,
                                             help='SYNTHETIC stand-ins, from the ids A-B (default 0-59)')
    ap.add_argument('--join', default='', help='SYNTHETIC: ids joined to the controlled force as active members (recruits who join later)')
    ap.add_argument('--level', default='', help='SYNTHETIC: ID=LV,...: levels set (record +0x13)')
    ap.add_argument('--scroll', type=int, default=0); ap.add_argument('--swap', action='store_true')
    ap.add_argument('--lock', action='store_true'); ap.add_argument('--battle', action='store_true')
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    ap.add_argument('--grid', type=int, default=3, choices=(3, 4))
    ap.add_argument('--pages', type=int, default=0)
    ap.add_argument('--sort', choices=('high', 'low'))
    ap.add_argument('--fresh-battle', action='store_true'); ap.add_argument('--activate', default='')
    a = ap.parse_args()
    layout(a.grid)
    R = Run(a)
    h = R.h
    def done():
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
        h.close()
        return 1 if R.fails else 0
    pre = {}

    def at_load(f):
        """--fresh-battle: flag 0x109 cleared and --activate's members made active, the moment the game state is the save's"""
        fl = bytearray(h.read(FLAGS, 0x40))
        fl[0x109 >> 3] &= ~(1 << (0x109 & 7)) & 0xFF
        moved = []
        for part in filter(None, a.activate.split(';')):
            g, _, ids = part.partition(':')
            for i in (int(x, 0) for x in ids.split(',')):
                fl[i >> 1] = (fl[i >> 1] & (0x0F if i & 1 else 0xF0)) | (int(g) << (4 * (i & 1)))
                moved.append(f'{i} to force {g}')
        h.write(FLAGS, bytes(fl))
        R.say(f'frame {f}: SYNTHETIC: the save\'s battle started over (flag 0x109 cleared as the game state became the '
              f'save\'s, before X007 sets the battle up)' + (f'; made active: {", ".join(moved)}' if moved else ''))
        if a.level:
            for kv in a.level.split(','):
                i, v = (int(x, 0) for x in kv.split('='))
                h.write(CHARS + 0xB0 * i + 0x13, bytes([v]))
            R.say(f'SYNTHETIC: levels set: {a.level}')
        for i in range(60): h.write(CHARS + 0xB0 * i + 0x99, bytes(1))     # (the deployment sets them again)
        pre['force'] = R.force()
    if not R.boot(at_load if a.fresh_battle else None): R.fails += 1; return done()
    if a.fresh_battle and 'force' not in pre: R.check(False, 'the save\'s scene never showed'); return done()
    if not a.fresh_battle: R.settle()                     # (a battle: no field to idle in)
    R.shot('loaded')
    open(os.path.join(a.out, 'loaded.state'), 'wb').write(h.state_bytes())
    if a.stand_ins:
        lo, _, hi = a.stand_ins.partition('-'); lo, hi = int(lo, 0), int(hi or lo, 0)
        gs = R.gs()
        grp = h.read(gs + 0x102, 1)[0]
        fl = bytearray(h.read(FLAGS, 30))
        moved = []
        for i in range(60):
            v = (fl[i >> 1] >> (4 * (i & 1))) & 15
            if v & 7 == grp or i in (0, 7, 0x14) or not lo <= i <= hi: continue
            nv = grp | 8
            fl[i >> 1] = (fl[i >> 1] & (0x0F if i & 1 else 0xF0)) | (nv << (4 * (i & 1)))
            moved.append(i)
        h.write(FLAGS, bytes(fl))
        R.say(f'SYNTHETIC: {len(moved)} characters not in force {grp} put in its reserve (nibble {grp | 8}) as stand-ins for a '
              f'character mod\'s recruits: {R.names(moved)}')
    if a.join:
        gs = R.gs()
        grp = h.read(gs + 0x102, 1)[0]
        ids = [int(x, 0) for x in a.join.split(',')]
        fl = bytearray(h.read(FLAGS, 30))
        for i in ids: fl[i >> 1] = (fl[i >> 1] & (0x0F if i & 1 else 0xF0)) | (grp << (4 * (i & 1)))
        h.write(FLAGS, bytes(fl))
        R.say(f'SYNTHETIC: recruits who join later put in the active force {grp}: {R.names(ids)}')
    if a.level and not a.fresh_battle:
        for kv in a.level.split(','):
            i, v = (int(x, 0) for x in kv.split('='))
            h.write(CHARS + 0xB0 * i + 0x13, bytes([v]))
        R.say(f'SYNTHETIC: levels set: {a.level}')
    grp, lead, nib, lv, won = pre['force'] if a.fresh_battle else R.force()
    act0 = [i for i in range(60) if nib[i] == grp]
    res0 = [i for i in range(60) if nib[i] == grp | 8]
    R.say(f'the force at the load: group {grp}, leader {lead}; active {len(act0)} ({R.names(act0)}); reserve {len(res0)}')
    R.say('  levels (effective): ' + ', '.join(f'{i}:{lv[i]}' for i in act0 + res0))
    lim, why = R.limit(grp, won)
    R.say(f'the model\'s limit: {lim} ({why})')
    want_act, want_res = R.fit(nib, lv, grp, lead, lim)
    R.say(f'the model\'s force at the HQ: active {len(want_act)} ({R.names(want_act)}); reserve {len(want_res)}')

    if a.battle:
        R.say('no HQ: on to the battle')
        for f in range(a.frames):
            on = [i for i in range(60) if h.read(CHARS + 0xB0 * i + 0x99, 1)[0]]
            if on and h.read(R.gs() + 0x18, 2) != b'\0\0':
                R.run(120); R.shot('deployed')
                on = [i for i in range(60) if h.read(CHARS + 0xB0 * i + 0x99, 1)[0]]
                bid = h.r16(R.gs() + 0x18)
                g2, l2, nib2, _, _ = R.force()
                R.say(f'frame {f}: battle {bid:#04x} deployed: {R.names(on)}')
                R.say(f'  the force after: active {R.names([i for i in range(60) if nib2[i] == g2])}; reserve '
                      f'{R.names([i for i in range(60) if nib2[i] == g2 | 8])}')
                if a.fresh_battle:
                    # every force with members (the three-force battle: a table of 12 each): its active members by the
                    # model, by level with its own hero kept; the old rule (x012_deploy_members: the first 12 by id)
                    for g in (1, 2, 3):
                        act_g = [i for i in range(60) if nib[i] == g]
                        if not act_g: continue
                        hero = force_hero(nib, g, lead)
                        want = R.fit(nib, lv, g, hero, 12)[0] if len(act_g) > 12 else act_g
                        old = act_g[:12]
                        got = [i for i in range(60) if nib2[i] == g]
                        R.say(f'  force {g}: {len(act_g)} active before; levels ' + ', '.join(f'{i}:{lv[i]}' for i in act_g))
                        R.say(f'  force {g}: deployed {R.names([i for i in on if nib2[i] & 7 == g])}')
                        R.check(got == want, f'force {g}{" (controlled)" if g == grp else ""}: active after the deployment '
                                f'{R.names(got)} = the model\'s fit to 12 by level, hero {hero} kept'
                                + (f' (the old id-order rule keeps {R.names(old)})' if len(act_g) > 12 and old != want else ''))
                        R.check(hero in got, f'force {g}: its hero {hero} active')
                    return done()
                exp = [i for i in R.fit(nib, lv, grp, lead, min(lim, len(act0)))[0]] if len(act0) > lim else act0
                R.check(sorted(on) == sorted(exp), f'the deployed members are the model\'s trim to {lim} by level '
                        f'({R.names(exp)}), the leader {lead} among them')
                R.check(lead in on, f'the leader {lead} deployed')
                return done()
            R.run(1, ('R',) if f % 20 in range(10, 13) else ())
        R.check(False, 'no deployment seen'); return done()

    if a.hq:
        row, _, entry = a.hq.partition(':')
        at = R.request(int(row, 0), int(entry or '0', 0))
        R.say(f'SYNTHETIC: scene row {row} asked for from the field (now {at})')
        R.settle(); R.shot('hq_room')
    t = R.find_hq()
    if not t:
        R.check(False, 'no talk target of the room opened the HQ\'s menu'); R.shot('no_hq'); return done()
    R.run(30); R.shot('hq_menu')
    # the model from the force as the menu opens: the room's own events while its people were talked to may have changed
    # it (SFORCE31_30's HQ: S1's id 7 left the force (its nibble cleared) before the menu, the scene's resize after)
    g1, l1, n1, lv1, won1 = R.force()
    if (g1, l1, n1, won1) != (grp, lead, nib, won):
        R.say('the force changed in the room before the menu (its own events): ' +
              ', '.join(f'{i} {R.names([i]).split(" ", 1)[1]} nibble {nib[i]:#x} -> {n1[i]:#x}' for i in range(60) if n1[i] != nib[i]) +
              (f'; won flags {sorted(set(won1) ^ set(won))} changed' if won1 != won else ''))
        grp, lead, nib, lv, won = g1, l1, n1, lv1, won1
        lim, why = R.limit(grp, won)
        want_act, want_res = R.fit(nib, lv, grp, lead, lim)
        R.say(f'the model again: limit {lim} ({why}); the force at the HQ: active {len(want_act)} ({R.names(want_act)}); '
              f'reserve {len(want_res)}')
    h.write(WIN_ACTIVE, bytes(4)); h.write(WIN_RESERVE, bytes(4))
    if a.sort:
        gs = R.gs()
        b = h.read(gs + 0xF7, 1)[0]
        h.write(gs + 0xF7, bytes([(b & 0x0F) | ((1 if a.sort == 'high' else 2) << 4)]))
        R.say(f'SYNTHETIC: Sort HQ by Level\'s order set to {a.sort}est first (game state +0xF7\'s high nibble '
              f'{1 if a.sort == "high" else 2}, as X on the party screen sets it)')
    # the party screen is the menu's fourth icon, the bottom one (the scene library's sc_hq_menu, lib_town2.c 0x0605E580:
    # 1 deposit (left), 2 withdraw (right), 3 the party screen). It trims or fills the force first (X002 export 26 with
    # 12: the next battle's limit) and, as the original, says its line (msg + 18) instead when the reserve is then empty
    # (the user, round 41, R1 A: "At the HQ only, as now, but with the new rules")
    R.tap('DOWN', 20); R.tap('B', 10)
    for f in range(600):
        if h.r32(WIN_ACTIVE) and h.r32(WIN_RESERVE): break
        R.run(1)
    else:
        grp2, lead2, nib2, _, _ = R.force()
        act = [i for i in range(60) if nib2[i] == grp2]
        res = [i for i in range(60) if nib2[i] == grp2 | 8]
        R.shot('no_screen')
        R.say(f'the party icon chosen, no screen: active {len(act)} ({R.names(act)}); reserve {len(res)}')
        R.check(act == want_act and res == want_res, f'the active force is the model\'s: {lim} by level, leader kept')
        R.check(not want_res, 'no screen because the reserve is empty after the HQ\'s fit (the scene\'s line, as the original)')
        if a.lock or a.scroll or a.swap: R.say('(--lock, --scroll, --swap: no screen to check them on)')
        for k in range(6):
            R.tap('A', 30)
            if not R.hq_menu_up() and NV.is_idle(h): break
        R.settle(1200); R.shot('closed')
        R.check(NV.is_idle(h), 'back in the field, the player in control')
        return done()
    R.run(40); R.shot('opened')
    grp2, lead2, nib2, lv2, _ = R.force()
    act = [i for i in range(60) if nib2[i] == grp2]
    res = [i for i in range(60) if nib2[i] == grp2 | 8]
    R.say(f'the screen open: active {len(act)} ({R.names(act)}); reserve {len(res)}')
    R.check(act == want_act and res == want_res, f'the active force is the model\'s: {lim} by level, leader kept')
    R.check(lead2 in act, f'the leader {lead2} is active')
    s = R.screen()
    order = 'id order' if not a.sort else f'{a.sort}est level first'
    act_o, res_o, win = level_order(act, lv2, a.sort), level_order(res, lv2, a.sort), 3 * RW
    R.check([x for x in s['party'] if x >= 0] == act_o and all(x == -1 for x in s['party'][len(act):]),
            f'the party cells hold the active members in {order}: {s["party"]}')
    R.check(s['n_all'] == len(res) and s['all'] == res_o, f'RES_ALL is the whole reserve in {order} ({s["n_all"]}: {s["all"]})')
    R.check([x for x in s['res'] if x >= 0] == res_o[:win], f'the reserve window ({RW} wide) shows its first {win}: {s["res"]}')
    R.check(bool(s['dn']) == (len(res) > win) and not s['up'], f'arrows: down {bool(s["dn"])}, up {bool(s["up"])}')
    if a.sort:
        R.say('  levels (effective): party ' + ', '.join(f'{i}:{lv2[i]}' for i in s['party'] if i >= 0) +
              '; reserve ' + ', '.join(f'{i}:{lv2[i]}' for i in s['all']))
    if a.lock:
        locked = [(x, 'the hero' if x in HEROES else 'the leader' if x == lead2 else 'Gracia') for x in s['party']
                  if x in HEROES or x == lead2 or x == 0x1F]
        R.say('locked cells to try: ' + ', '.join(f'{x} ({w})' for x, w in locked))
        for wid, who in locked:
            if wid not in s['party']: R.say(f'{who}: not in the party'); continue
            c, r = s['party'].index(wid) % 4, s['party'].index(wid) // 4
            R.move_to(c, r)
            h.write(CURSOR2, bytes(4))
            R.tap('B', 20)
            s2 = R.screen()
            R.check(s2['mode'] == 0 and h.r32(CURSOR2) == 0, f'{who}\'s cell ({c}, {r}) can\'t be picked (CUR_MODE {s2["mode"]})')
        R.move_to(0, 0)
    if a.pages:
        # L / R (round 43, RA5 a): with the cursor in the party, R turns the reserve's page on and L back; the cursor stays
        R.move_to(1, 0)
        tops = [R.screen()['top']]
        for k in range(a.pages):
            R.tap('R2', 30); tops.append(R.screen()['top'])
        R.shot('pages_r')
        s = R.screen()
        R.check(all(b - a_ == (PAGE if (a_ + 3) * RW < s['n_all'] else 0) for a_, b in zip(tops, tops[1:])) and
                [x for x in s['res'] if x >= 0] == s['all'][RW * s['top']:RW * s['top'] + 3 * RW] and (s['col'], s['row']) == (1, 0),
                f'R turns the reserve a page on ({RW * 3} a page; RES_TOP {tops}), the window {s["res"]}, the cursor kept on the party (1, 0)')
        back = [s['top']]
        while back[-1] > 0 and len(back) < a.pages + 3:
            R.tap('L2', 30); back.append(R.screen()['top'])
        R.check(back[-1] == 0 and all(a_ - b == PAGE for a_, b in zip(back, back[1:])), f'L back a page at a time: RES_TOP {back}')
        R.tap('L2', 30)
        R.check(R.screen()['top'] == 0, 'L on the first page: nothing')
    if a.scroll:
        R.move_to(3, 0); R.tap('RIGHT')
        R.tap('DOWN'); R.tap('DOWN')
        for k in range(a.scroll):
            before = R.screen()['top']
            R.tap('DOWN', 30)
            s = R.screen()
            more = (before + 3) * RW < s['n_all']
            R.shot(f'page_{k + 1}')
            want = s['all'][RW * s['top']:RW * s['top'] + 3 * RW]
            R.check(s['top'] == before + (PAGE if more else 0) and [x for x in s['res'] if x >= 0] == want and
                    (not more or (s['row'] == 0 and s['res'][RW * s['row'] + s['col'] - 4] >= 0)),
                    f'down past the bottom row: the next page (RES_TOP {before} -> {s["top"]}), the window {s["res"]}, the '
                    f'cursor on its top row ({s["col"]}, {s["row"]})')
            R.check(bool(s['up']) == (s['top'] > 0) and bool(s['dn']) == ((s['top'] + 3) * RW < s['n_all']),
                    f'arrows: up {bool(s["up"])}, down {bool(s["dn"])}')
        if a.swap:
            s = R.screen()
            pick = s['res'][RW * s['row'] + s['col'] - 4]
            R.tap('B', 20)
            # the party member it takes the place of: the first that is no hero (0, 7, 0x14), Gracia or the leader (their
            # cells refuse, R5)
            k = next(k for k, x in enumerate(s['party']) if x >= 0 and x not in (0, 7, 0x14, 0x1F, lead2))
            R.move_to(k % 4, k // 4)
            s1 = R.screen()
            other = s['party'][4 * s1['row'] + s1['col']]
            R.tap('B', 40)
            g3, _, nib3, _, _ = R.force()
            s3 = R.screen()
            R.shot('swapped')
            R.check(nib3[pick] == g3 and nib3[other] == g3 | 8, f'swap: {pick} active, {other} to the reserve')
            R.check(other in s3['all'] and pick not in s3['all'] and pick in s['all'] and s3['all'].index(other) == s['all'].index(pick),   # (13 Dec 2026, review: was a value against itself)
                    f'RES_ALL holds {other} in {pick}\'s place: {s3["all"]}')
            # up: the cursor to the window's top row first (the swap leaves it on its row), then a row a press
            tops = [R.screen()['top']]
            for k in range(3 * a.scroll + 6):
                R.tap('UP', 30)
                tops.append(R.screen()['top'])
                if tops[-1] == 0 and R.screen()['row'] == 0: break
            s4 = R.screen()
            R.shot('paged_back')
            R.check(s4['top'] == 0 and not s4['up'] and all(b - a_ in (0, PAGE) for a_, b in zip(tops[1:], tops)) and
                    [x for x in s4['res'] if x >= 0] == s4['all'][:3 * RW],
                    f'back up: up past the top row a page back each time (RES_TOP {tops}), the window RES_ALL\'s first {3 * RW}')
    for k in range(4):
        R.tap('A', 30)
        if not R.hq_menu_up() and NV.is_idle(h): break
    R.settle(1200); R.shot('closed')
    g5, _, nib5, _, _ = R.force()
    R.say(f'after the screen: active {R.names([i for i in range(60) if nib5[i] == g5])}; reserve '
          f'{len([i for i in range(60) if nib5[i] == g5 | 8])}')
    R.check(NV.is_idle(h), 'back in the field, the player in control')
    return done()


if __name__ == '__main__':
    sys.exit(main())
