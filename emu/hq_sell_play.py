"""Sell from HQ storage (OPT_HQ_SELL; X026 x026_depot_pick / x026_withdraw, the pending total and X002's leave window, hq_sell.h) in
real play: the owner's save continued on an image built with the item (emu/blacksmith_play.py's boot: the save is the only file in the
internal backup RAM, Gabriel's room's Load). Every value is read from RAM; the pictures only show the moments. The doors are walked to
with the pad (the leader steered along npc_visit's walkable grid; the game takes the exit). The HQ's person and the priest are talked to
from beside them (SYNTHETIC placement, npc_visit.place: where the game itself picks the person).

Cases (--case):
  ch4       the owner's S3 save made at the Ohra church (SFORCE33_03 of the Ch4 memory, scene 87, X1OHRA_C), walked out to the town (84)
            and into its HQ (88, X1OHRA_J). The HQ's person, Take, the item list:
            1. X on an item worth something, the question, No: nothing changes;
            2. X again, Yes: one copy out of the depot, the deals + 1 for a rare item, the sale sound 0x276, the gold NOT changed, the
               pending total (event flag bytes 0x3D / 0x3F) = the shop's price (3/4 of item row +0);
            3. X on an item worth nothing (the depot's own, else one put in first by a real Deposit): the refusal line, nothing changes;
            4. a second sale: the total adds up; a save made now (x002_save in sh2emu on a copy of the state: SYNTHETIC, the game has no
               save inside the HQ) holds the total;
            5. out through the door, walked: the leave window (X003's window table: 224 x 16 at (160, 112); the number X003 printed; the
               plane NBG1 alone), the gold unchanged and the total 0 while it is up, Down and Up leave it up (one line), A closes it and
               pays;
            6. walked back in: no window, the gold unchanged;
            7. a sale, then the HQ's inner door and back (exits 2 / 10: the HQ scene to itself; the owner's HQI1 A): no window, the
               gold unchanged, the total still waiting (the scene to go to = the scene that ran); then the leader put beside the HQ's
               person again (SYNTHETIC placement, as for a sale: hqs8_play2's walk from the inner door's spot in Ohra's HQ stuck) and
               the HQ's own door: the window with the whole total, A pays; walked back in;
            8. a sale, then the HQ left by a scene request (SYNTHETIC: as a story event's scene change): the window, paid;
            9. walked to the church, the priest's menu, Save; a power cycle (the memory kept), Load: the gold, the depot and the total as
               saved;
           10. walked back to the HQ, a sale, a soft reset (A+B+C+Start) before leaving, Load: the item back, the gold as saved, total 0.
  s2        the same on an S2 save (SFORCE32_02 of the S2 Ch4 memory, Elbesem church 132; the village 129, the HQ 133 X1ELBEJI; S2's
            numbering) on the Definitive (the S2 bank).
  big       the Ch4 save, on foot into the HQ: sales until the total would pass 65,535; that sale pays the waiting total into the gold at
            once and the price waits alone. When the depot is worth less (or it would take over 40 sales), the total is first set just
            below the limit (SYNTHETIC, said). Then the door: the window, paid.
  ch2       the owner's S3 save made in the Destonia HQ at chapter 2's start (SFORCE33_14 of the Ch1 memory, scene 53): a sale, the door
            walked: the window, paid; what the game does next is reported.
  pendload  that HQ save with a total written into its flag bytes (SYNTHETIC: the debug menu's Save inside the HQ is the only way to
            save one, and the owner's image has none): what the load shows (the window at the load) and pays.

    python -I emu/hq_sell_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME --case ch4|s2|big|ch2|pendload [--frames N]
Writes OUT/report.txt and pictures. Exit 1 when a check fails."""
import os, sys, struct, argparse, math
from collections import deque
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import blacksmith_play2 as BP2                             # noqa: E402
import npc_visit as NV                                     # noqa: E402

HQ_REC = 0x0607F200                                        # X026's HQ menu record (X021 export 17), labels at +0xF4
HQ_WORDS = [0x42, 0x43, 0x44, 0x45]
WIN_DC68 = 0x0607DC68                                      # X026: the item list's name window
DEPOT_KINDS = 0x0607F750
ITEMS = 0x0602D54C
EFFECT_Q, EFFECT_W = 0x060238A0, 0x0602387C
SALE_SOUND = 0x276
FLAGS = 0x06030FA0
WINDOWS = 0x0603BEC0                                       # X003: 12 windows x 56 bytes (+4 not 0 when in use, +8 w, +10 h, +12 x, +14 y)
X002_SAVE = 0x0602A168                                     # X002 export 30's entry (x002_save; the relinked X002 moves the function itself)
NUM_STR = 0x0603B6B4                                       # X003's x003_number_str: the last number printed, as text
BGON = 0x060FFCE0                                          # SGL's copy of VDP2's BGON
SYS = 0x0602D38C                                           # the save slot's name
SPIN_T = 0x0606A5D4                                        # X021: the icon menu's blink timer (moves every frame the menu waits)
SCENE_TABLE = 0x06030260                                   # X002: the scene table's pointer (16-byte rows, +2 the scene file)
LOADED_X1 = 0x0603664C                                     # X002: the scene file x002_scene_files mode 3 loaded last
HQS_MAX = 65535
# the town cases' places (Work/data/S3 and S2 warps.csv): the church the owner saved in, the town, the HQ; the exits between them
PLACES = {
    'ch4': dict(church=87, town=84, hq=88, h2t_entry=4),       # X1OHRA_C, X1OHRAL, X1OHRA_J (the HQ's door: the town's entry 4)
    's2': dict(church=132, town=129, hq=133, h2t_entry=2),     # S2's X1ELBECH, X1ELT, X1ELBEJI (the town's entry 2)
}


def s32(v): return v - (1 << 32) if v & 0x80000000 else v


class H(BP2.B2):
    cur = 0                                                # the list cursor's place (x026_depot_pick keeps it; min(place, n - 1) after a sale)
    _p0 = 0

    def check(self, ok, t):
        super().check(ok, t)
        return ok

    def shot(self, n):
        super().shot(n.replace(':', '_'))                  # (a ':' in a Windows file name writes an alternate data stream: the 'step:N' tags)

    # ---- boot ------------------------------------------------------------------------------------------------------
    def boot(self, at_load=None, stop=None):
        """blacksmith_play's boot (the Load list's first file confirmed), the menu's cursor moved to Load first for an S2 file (it starts on
        Begin with no S3 save: bookcase_s2_play.Def); stop(): checked every frame, the boot ends when it holds"""
        p = self.p
        if p.boot_to_room() is None: self.say('NOT LOADED: no Gabriel room'); return False
        BP2.B.OR.to_menu(p); p.run(60)
        if self.a.case == 's2': p.run(2, ('LEFT',))
        p.run(40)
        p.r.shot('menu_load')
        p.tap('B', 60)
        p.r.shot('files')
        for t in range(self.a.frames_):
            if stop and stop():
                self.say(f'frame {t} of the load: stopped ({stop.__doc__})'); return True
            p.step(('B',) if t % 40 in range(20, 24) else ())
            w = p.where()
            if w and w[1] == self.scene and not p.in_room() and t > 200:
                self.say(f'frame {t}: the file\'s scene {self.scene} (entry {w[2]})')
                for _ in range(300):
                    if stop and stop(): break
                    p.step()
                return True
        self.say(f'NOT LOADED: scene {self.scene} not reached'); self.shot('not_loaded')
        return False

    # ---- RAM ---------------------------------------------------------------------------------------------------------
    def picker_up(self): return self.h.r32(WIN_DC68) != 0
    def row(self, k): return self.h.read(ITEMS + 24 * k, 24)
    def price(self, k): return struct.unpack_from('>H', self.row(k), 0)[0]
    def sale(self, k): return self.price(k) * 3 // 4
    def rare(self, k): return bool(self.row(k)[3] & 0x10)
    def pending(self): return self.h.read(FLAGS + 0x3D, 1)[0] | self.h.read(FLAGS + 0x3F, 1)[0] << 8
    def set_pending(self, v): self.h.write(FLAGS + 0x3D, bytes([v & 0xFF])); self.h.write(FLAGS + 0x3F, bytes([v >> 8 & 0xFF]))
    def scene_at(self): gs = self.gs(); return (self.h.r16(gs + 0x10), self.h.r16(gs + 0x12))

    def files(self):
        """(the scene file of the scene game state +0x10 names: its scene table row +2, X002's table at *0x06030260; the scene file
        x002_scene_files mode 3 loaded last, 0x0603664C): shown only. hq_sell.h HQS_SAME_PLACE (HQI1 A) is the scene to go to being
        the scene that ran; its first form compared these two, but the HQ's back room sets 0x0603664C to -1 (X002 export 82)"""
        h, sc = self.h, self.scene_at()[0]
        return s32(h.r16(h.r32(SCENE_TABLE) + 16 * sc + 2) << 16) >> 16, s32(h.r32(LOADED_X1))

    def kinds(self):
        out, p = [], DEPOT_KINDS
        for _ in range(320):
            k = self.h.r32(p)
            if not k: break
            out.append(k); p += 4
        return out

    def counts(self, kinds):
        """{kind: (depot count, deals count)} through X002 exports 74 / 51 in sh2emu on a copy of the state"""
        from beetle import load
        f = os.path.join(self.a.out, 'counts.state')
        open(f, 'wb').write(self.h.state_bytes())
        c = load(f); c = c[0] if isinstance(c, tuple) else c
        return {k: (c.call(0x0602A378, k, 0), c.call(0x0602A264, k, 0)) for k in kinds}

    def leave_win(self):
        """X003's window the leave routine opened: (x, y, w, h) of an open window 224 wide at (160, 112), else None. In use: +4 not 0
        (x003_window_open sets it to the window itself, each frame part attached moves it to that element, x003_window_free clears
        it: a window with its frame never holds its own address there)"""
        raw = self.h.read(WINDOWS, 12 * 56)
        for k in range(12):
            b = raw[56 * k:56 * k + 56]
            if not struct.unpack_from('>I', b, 4)[0]: continue
            w, hh, x, y = struct.unpack_from('>hhhh', b, 8)
            if (w, x, y) == (224, 160, 112): return x, y, w, hh
        return None

    def open_wins(self):
        """every open X003 window: [(x, y, w, h)]"""
        raw = self.h.read(WINDOWS, 12 * 56)
        return [struct.unpack_from('>hhhh', raw, 56 * k + 12)[:2] + struct.unpack_from('>hh', raw, 56 * k + 8)
                for k in range(12) if struct.unpack_from('>I', raw, 56 * k + 4)[0]]

    def num_str(self):
        s = self.h.read(NUM_STR, 14).split(bytes(1))[0].decode('ascii', 'replace').strip()
        return int(s) if s.lstrip('-').isdigit() else None

    def effects_during(self, frames, cond, hold=None, held=0):
        """frames run until cond() (hold pressed for the first held frames, as tap() does: Yes is taken on the press, so the
        sale and its sound fall inside the tap); the effects queued meanwhile, frame by frame as 1ST writes them"""
        h, got = self.h, []
        w = h.r32(EFFECT_W)
        for t in range(frames):
            self.run(1, (hold,) if hold and t < held else ())
            w1 = h.r32(EFFECT_W)
            while w != w1:
                got.append(h.r32(EFFECT_Q + 4 * w)); w = (w + 1) & 7
            if t >= held and cond(): break
        return got

    # ---- the HQ's menu and list ----------------------------------------------------------------------------------------
    def hq_menu_up(self): return [self.h.r32(HQ_REC + 0xF4 + 4 * k) for k in range(4)] == HQ_WORDS

    def to_picker(self, tag):
        """from the HQ menu: Take (the right icon), the depot's item list (the cursor on its first item)"""
        self.tap('RIGHT', 12); self.tap(self.talk, 6)
        f = self.pump(self.picker_up, 1500, f'{tag}: the item list')
        self.run(30)
        self.cur = 0
        return f is not None

    def open_list(self, tag):
        """the HQ's person found and talked to (SYNTHETIC placement beside the person), Take; an empty depot is filled first by a real
        Deposit"""
        self.buttons_known()
        self.say(f'{tag}: the leader put beside the HQ\'s person (SYNTHETIC placement, where the game itself picks the person), talk')
        t = self.find_menu(HQ_WORDS, 'HQ', HQ_REC)
        if not t: return self.check(False, f'{tag}: no HQ menu')
        self.hq_key = (t['kind'], t['id'])
        if self.to_picker(tag): return True
        self.say(f'{tag}: no item list: the depot may be empty')
        self.to_idle()
        if not self.find_menu(HQ_WORDS, 'HQ', HQ_REC): return self.check(False, f'{tag}: no HQ menu (2)')
        if not self.deposit_first(): return self.check(False, f'{tag}: the depot is empty and no member has a bag item to deposit')
        self.settle(600)
        if not self.find_menu(HQ_WORDS, 'HQ', HQ_REC): return self.check(False, f'{tag}: no HQ menu (3)')
        return self.to_picker(f'{tag} after the deposit') or self.check(False, f'{tag}: no item list after the deposit')

    def deposit_first(self):
        """a real Deposit (the left icon): the first member with a bag item, its first bag item"""
        self.mod = BP2.X026
        self.tap('LEFT', 12); self.tap(self.talk, 6)
        if not self.pump(self.list_up, 1200, 'the member list'): return False
        for who in self.members():
            items = self.items(who)
            bag = [k for k in range(2, 6) if items[k] & 0x1FF and not items[k] & 0x4000]
            if not bag: continue
            self.pick_member(who)
            if not self.pump(self.pick_up, 900, 'the slot picker'): return False
            kind = items[bag[0]] & 0x1FF
            self.pick_slot(who, bag[0])
            self.run(120)
            self.say(f'the depot was empty: member {who} deposited its bag item {kind:#x} (real Deposit)')
            for _ in range(6): self.tap(self.back, 20)
            return True
        return False

    def back_to_menu(self, tag):
        """cancel tapped until the HQ menu is made again (its label words, cleared first, written back)"""
        self.h.write(HQ_REC + 0xF4, bytes(16))
        for _ in range(8):
            self.tap(self.back, 10)
            if self.pump(self.hq_menu_up, 120, f'{tag}: the HQ menu', wait_tap=False) is not None:
                self.run(40)
                return True
        return False

    def out_of_menu(self, tag):
        """from the list or the HQ menu back to the field, the leader walking"""
        for _ in range(12):
            if self.ready(): break
            self.tap(self.back, 20)
            self.pump(self.ready, 90, f'{tag}: the field')
        self.run(30)
        return self.check(self.ready(), f'{tag}: back in the field (the leader walks)')

    def deposit_zero(self):
        """from the item list: back to the HQ menu, a real Deposit of an item worth nothing that a listed member carries (not the
        key items 0x100 / 0x12A, not broken, not cursed or locked in the hands: what the deposit refuses), back to the menu and Take"""
        self.mod = BP2.X026
        cand = None
        for who in self.members():
            for slot, w in enumerate(self.items(who)):
                kind, row = w & 0x1FF, self.row(w & 0x1FF)
                if not kind or struct.unpack_from('>H', row, 0)[0] or kind in (0x100, 0x12A) or w & 0x4000: continue
                if slot <= 1 and row[3] & 9: continue
                cand = (who, slot, kind); break
            if cand: break
        if not cand:
            self.say('no item worth nothing in the depot or carried by a listed member: the refusal is not shown in this save')
            return False
        who, slot, kind = cand
        if not self.back_to_menu('after the sale'): return self.check(False, 'no HQ menu after leaving the list')
        self.tap('LEFT', 12); self.tap(self.talk, 6)                       # Deposit
        if not self.pump(self.list_up, 1200, 'the member list'): return self.check(False, 'no member list for the deposit')
        self.pick_member(who)
        if not self.pump(self.pick_up, 900, 'the slot picker'): return self.check(False, 'no slot picker for the deposit')
        self.pick_slot(who, slot)
        self.run(120); self.shot('zero_deposited')
        d = self.counts([kind])[kind][0]
        self.check(d >= 1 and not self.items(who)[slot], f'real Deposit: member {who}\'s slot {slot} item {kind:#x} (worth nothing) is in the depot ({d})')
        if not self.back_to_menu('after the deposit'): return self.check(False, 'no HQ menu after the deposit')
        if not self.to_picker('Take, for the refusal'): return self.check(False, 'no item list for the refusal')
        self.zero_kind = kind
        return True

    def x_on(self, idx, tag):
        """the cursor moved to list place idx (right for more, on to the next page; left for fewer, back to the page before), X pressed"""
        d = idx - self.cur
        for _ in range(abs(d)): self.tap('RIGHT' if d > 0 else 'LEFT', 10)
        self.cur = idx
        self.run(20); self.shot(f'{tag}_cursor')
        self.tap('Y', 6)                                    # the RetroPad's Y is the Saturn's X

    def sell(self, k, tag, yes=True):
        """X on kind k in the list, the question answered; (gold before, gold after, total after, effects) read from RAM"""
        ks = self.kinds()
        if k not in ks: self.check(False, f'{tag}: {k:#x} is not in the list'); return None
        self.x_on(ks.index(k), tag)
        if self.pump(self.question_up, 900, f'{tag}: the question') is None:
            self.check(False, f'{tag}: X on {k:#x} asks no question'); return None
        self.run(20); self.shot(f'{tag}_question')
        g0 = self.gold()
        if yes:
            fx = self.effects_during(240, lambda: self.pending() != self._p0 or self.gold() != g0, self.talk, 3)
        else:
            self.tap(self.back, 8); fx = []
        fx += self.effects_during(60, lambda: False)
        back = self.pump(self.picker_up, 900, f'{tag}: the list after the answer')
        self.run(30); self.shot(f'{tag}_after')
        n = len(self.kinds())
        self.cur = min(self.cur, max(n - 1, 0))
        if back is None and n: self.check(False, f'{tag}: the list is not back')
        return g0, self.gold(), self.pending(), fx

    def sell_checked(self, k, tag):
        """a sale of k with the checks of a sale inside the HQ: the gold unchanged (or the waiting total paid when the price would pass
        65,535), the total + the price, one copy out, the deals, the sound; the price"""
        p0, c0 = self.pending(), self.counts([k])[k]
        self._p0 = p0
        e = self.sale(k)
        r = self.sell(k, tag)
        if r is None: return None
        g0, g1, p1, fx = r
        c1 = self.counts([k])[k]
        if p0 + e > HQS_MAX:
            self.check(g1 == min(999999, g0 + p0) and p1 == e,
                       f'{tag}: {k:#x} for {e}: the total {p0} + {e} would pass {HQS_MAX}: the waiting {p0} paid at once (gold {g0} -> {g1}), '
                       f'the price waits alone (total {p1})')
        else:
            self.check(g1 == g0 and p1 == p0 + e, f'{tag}: {k:#x} sold for {e} (price {self.price(k)}): gold {g0} -> {g1} (unchanged), the total {p0} -> {p1}')
        self.check(c1[0] == c0[0] - 1 and c1[1] == c0[1] + (1 if self.rare(k) else 0),
                   f'{tag}: the depot {c0[0]} -> {c1[0]}, the deals {c0[1]} -> {c1[1]} (rare {self.rare(k)})')
        self.check(SALE_SOUND in fx, f'{tag}: the effects queued {[hex(x) for x in fx]} include the sale sound {SALE_SOUND:#x}')
        return e

    def first_worth(self, but=()):
        return next((k for k in self.kinds() if self.price(k) and k not in but), None)

    # ---- the field: walking to an exit -------------------------------------------------------------------------------
    def lead_pos(self):
        _, o = NV.leader(self.h)
        if not o: return None
        return s32(self.h.r32(o + 12)) / 65536, s32(self.h.r32(o + 20)) / 65536

    def exits(self, kind=1):
        """the event map's exit cells (kind 1; kind 2: the step-on cells, as a church's door): {id: [(cx, cz)]}"""
        em = self.h.read(NV.EVENT_MAP, 64 * 64)
        out = {}
        for c in range(64 * 64):
            if em[c] >> 4 == kind: out.setdefault(em[c] & 15, []).append((c % 64, c // 64))
        return out

    def cells_of(self, eid):
        """exit eid's cells; 'step:N': step-on cell N's (a door whose step-on event takes the exit)"""
        if isinstance(eid, str) and eid.startswith('step:'): return self.exits(2).get(int(eid[5:]))
        return self.exits().get(eid)

    def map_note(self):
        evs = NV.events(self.h)
        return (f'exit cells {sorted(self.exits().items())}; step-on cells {sorted(self.exits(2).items())}; talk table exit rows '
                f'{[(hex(e[1]), e[2] & 0xFF, hex(e[4])) for e in evs if e[1] & 15 == 1]}, step-on rows {[(hex(e[1]), e[2] & 0xFF, hex(e[4])) for e in evs if e[1] & 15 == 2]}')

    def path_to(self, cells):
        """points from the leader to a node beside the cells (breadth first over npc_visit's walkable grid), the last the cell's own"""
        room = NV.Room(self.h)
        g = room.blocked()
        N, G = NV.N, NV.GRID
        goal = set()
        for cx, cz in cells:
            for j in range(cz * 32 // G, (cz + 1) * 32 // G):
                for i in range(cx * 32 // G, (cx + 1) * 32 // G):
                    goal.add((i, j))
        x, z = self.lead_pos()
        s = (int(x // G), int(z // G))
        g = bytearray(g)
        sc = (int(x // 32), int(z // 32))              # (the cell the leader stands on: walkable, though it may be a door's step-on cell)
        for j in range(sc[1] * 32 // G, (sc[1] + 1) * 32 // G):
            for i in range(sc[0] * 32 // G, (sc[0] + 1) * 32 // G):
                if (i, j) not in goal: g[j * N + i] = 0
        par = {s: None}
        q = deque([s])
        end = None
        while q:
            i, j = q.popleft()
            if any(n in goal for n in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1))):
                end = (i, j); break
            for a, b in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
                if 0 <= a < N and 0 <= b < N and (a, b) not in par and not g[b * N + a]:
                    par[(a, b)] = (i, j); q.append((a, b))
        if end is None: return None
        path, n = [], end
        while n: path.append(n); n = par[n]
        path.reverse()
        pts = [(i * G + G / 2, j * G + G / 2) for i, j in path]
        ex, ez = min(((cx * 32 + 16, cz * 32 + 16) for cx, cz in cells), key=lambda c: math.hypot(c[0] - pts[-1][0], c[1] - pts[-1][1]))
        return pts + [(ex, ez)]

    def pad_dirs(self):
        """the world direction each pad direction (and each diagonal) walks the leader: tried from a copy of the state, put back"""
        h, out = self.h, {}
        for d in ('UP', 'DOWN', 'LEFT', 'RIGHT'):
            st = h.state_bytes()
            p0 = self.lead_pos()
            self.run(24, (d,))
            p1 = self.lead_pos()
            h.load_state(st)
            v = (p1[0] - p0[0], p1[1] - p0[1]) if p0 and p1 else (0, 0)
            out[d] = v if math.hypot(*v) > 4 else None
        opp = {'UP': 'DOWN', 'DOWN': 'UP', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}
        for d in list(out):
            if out[d] is None and out[opp[d]] is not None: out[d] = (-out[opp[d]][0], -out[opp[d]][1])
        if out['UP'] and not out['RIGHT']: out['RIGHT'] = (-out['UP'][1], out['UP'][0]); out['LEFT'] = (out['UP'][1], -out['UP'][0])
        if out['RIGHT'] and not out['UP']: out['UP'] = (out['RIGHT'][1], -out['RIGHT'][0]); out['DOWN'] = (-out['RIGHT'][1], out['RIGHT'][0])
        if not all(out.values()): return None
        n = {d: (v[0] / math.hypot(*v), v[1] / math.hypot(*v)) for d, v in out.items()}
        combos = {(d,): n[d] for d in n}
        for a_, b_ in (('UP', 'LEFT'), ('UP', 'RIGHT'), ('DOWN', 'LEFT'), ('DOWN', 'RIGHT')):
            v = (n[a_][0] + n[b_][0], n[a_][1] + n[b_][1]); m = math.hypot(*v)
            if m > 0.5: combos[(a_, b_)] = (v[0] / m, v[1] / m)
        return combos

    def walk_to_exit(self, eid, tag, limit=3600):
        """the leader walked with the pad to exit eid's cell (nothing pressed but the pad: the game takes the exit); True when the scene
        (or its entry) changed"""
        cells = self.cells_of(eid)
        if not cells: self.check(False, f'{tag}: no exit {eid} cell in the event map ({self.map_note()})'); return False
        w0 = self.scene_at()
        combos = self.pad_dirs()
        if not combos: self.check(False, f'{tag}: the pad moves the leader nowhere here'); return False
        pts = self.path_to(cells)
        if pts is None: self.say(f'{tag}: no walkable way to exit {eid}\'s cells {cells}'); return False
        face = None                                       # (a door's step-on row asks the leader to face the door: bit 11, bits 12-15)
        if isinstance(eid, str):
            row = next((e for e in NV.events(self.h) if e[1] & 15 == 2 and e[2] & 0xFF == int(eid[5:]) and e[2] & 0x800), None)
            if row: face = row[2] & 0xF000
            else:                                         # (or its key does, x008_region2: bits 8-11 2 or 3, the facing within 0x1FFF of
                row = next((e for e in NV.events(self.h)  # the key's bits 12-15; 3 also the walk blocked over 6 frames: walked into)
                            if e[1] & 15 == 2 and e[2] & 0xFF == int(eid[5:]) and e[1] & 0xE00 == 0x200), None)
                if row: face = row[1] & 0xF000
        self.say(f'{tag}: walking with the pad from {tuple(round(v) for v in self.lead_pos())} to exit {eid} (cells {cells}), {len(pts)} points'
                 + (f', the door faced {face:#06x}' if face is not None else ''))
        i, stuck, plans, d, f = 0, 0, 0, None, 0
        while f < limit:
            if self.scene_at() != w0:
                self.run(1)
                self.say(f'{tag}: exit {eid} taken after {f} frames: scene {w0} -> {self.scene_at()}')
                return True
            p = self.lead_pos()
            if p is None: self.run(1); f += 1; continue
            i0 = i
            near = min(range(i, min(i + 12, len(pts))), key=lambda k: math.hypot(pts[k][0] - p[0], pts[k][1] - p[1]))
            if math.hypot(pts[near][0] - p[0], pts[near][1] - p[1]) < 12: i = near
            t = pts[min(i + 3, len(pts) - 1)]
            v = (t[0] - p[0], t[1] - p[1])
            if face is not None and i >= len(pts) - 2 and (int(p[0] // 32), int(p[1] // 32)) in [tuple(c) for c in cells] + [
                    (int(pts[-2][0] // 32), int(pts[-2][1] // 32))]:
                v = NV.ahead(face, 16)                    # (on or beside the door's cell: towards the door)
            m = math.hypot(*v) or 1
            score = {c: combos[c][0] * v[0] / m + combos[c][1] * v[1] / m for c in combos}
            best = max(score, key=score.get)
            if d is None or score.get(d, -2) < score[best] - 0.2: d = best      # (the same choice kept while it is near the best: no turning on the spot)
            self.run(4, d); f += 4
            stuck = 0 if i > i0 else stuck + 4
            if stuck > 200:
                plans += 1
                self.say(f'{tag}: stuck at {tuple(round(v) for v in p)} (point {i} of {len(pts)}): a step aside, planned again')
                if plans > 6: break
                side = {('UP',): ('LEFT',), ('DOWN',): ('RIGHT',), ('LEFT',): ('DOWN',), ('RIGHT',): ('UP',)}.get(d, ('UP',))
                self.run(16, side); f += 16
                combos = self.pad_dirs() or combos
                pts = self.path_to(cells)
                if pts is None: break
                i, stuck, d = 0, 0, None
        self.say(f'{tag}: exit {eid} not reached in {limit} frames (at {self.lead_pos()})'); self.shot(f'{tag}_not_reached')
        return False

    # ---- the leave window ----------------------------------------------------------------------------------------------
    def watch_leave(self, total, g0, tag, frames=3000):
        """after the HQ is left: nothing pressed until X002's leave window is up; its checks; Down and Up (one line: it stays), A
        (closes, pays). total 0: no window may show before the next scene idles"""
        h = self.h
        for f in range(frames):
            if self.leave_win(): break
            if not total and f > 120 and self.ready(): break
            self.run(1)
        win = self.leave_win()
        if not total:
            self.check(win is None and self.gold() == g0 and self.pending() == 0,
                       f'{tag}: nothing waiting: no window (scene {self.scene_at()}), gold {self.gold()} (was {g0}), total {self.pending()}')
            self.arrive()
            self.shot(f'{tag}_arrived')
            self.say(f'{tag}: arrived in scene {self.scene_at()}' + ('' if self.ready() else f' (not ready: {self.field_state()})'))
            return True
        if not self.check(win is not None, f'{tag}: the leave window is up after {f} frames, nothing pressed (scene {self.scene_at()}; '
                          f'open windows {self.open_wins()}, gold {self.gold()}, total {self.pending()})'):
            self.shot(f'{tag}_no_window'); return False
        self.run(90); self.shot(f'{tag}_window')
        bg = h.r16(BGON)
        self.check(win == (160, 112, 224, 16), f'{tag}: the window at ({win[0]}, {win[1]}), {win[2]} x {win[3]}: one line (16), 224 wide')
        self.check(self.num_str() == total, f'{tag}: the number X003 printed in it: {self.num_str()} (the total {total})')
        self.check(self.gold() == g0 and self.pending() == 0, f'{tag}: while it is up the gold is {self.gold()} (was {g0}), the total {self.pending()} (taken)')
        self.check(bg & ~0x0202 == 0, f'{tag}: the planes on: BGON {bg:#06x} (NBG1 alone: the black screen)')
        self.say(f'{tag}: the scene the game goes to: {self.scene_at()}')
        self.run(300)
        self.check(self.leave_win() is not None and self.gold() == g0, f'{tag}: 300 frames on, nothing pressed: the window still up, gold {self.gold()}')
        self.tap('DOWN', 30); self.tap('UP', 30)
        self.check(self.leave_win() is not None, f'{tag}: Down and Up: the window still up (one line: nothing to scroll)')
        self.tap(self.talk, 4)
        f2 = 0
        for f2 in range(600):
            if self.leave_win() is None: break
            self.run(1)
        self.run(10)
        want = min(999999, g0 + total)
        self.check(self.leave_win() is None and self.gold() == want and self.pending() == 0,
                   f'{tag}: A: the window closed after {f2} frames, gold {self.gold()} (expected {g0} + {total} = {want}), total {self.pending()}')
        self.arrive()
        self.run(60); self.shot(f'{tag}_arrived')
        self.say(f'{tag}: arrived in scene {self.scene_at()}, gold {self.gold()}' + ('' if self.ready() else f' (not ready: {self.field_state()})'))
        return True

    def watch_none(self, total, g0, tag, frames=1500):
        """after a door that stays in the HQ (the inner door, HQI1 A): the frames until the field waits for the player watched every
        frame; no leave window may show, the gold and the total must stay as they were"""
        seen, f = None, 0
        for f in range(frames):
            seen = seen or self.leave_win()
            if f > 120 and self.ready(): break
            self.run(1)
        seen = seen or self.leave_win()
        self.shot(f'{tag}_arrived')
        if seen: self.say(f'{tag}: a leave window {seen} showed')
        ok = self.check(seen is None and self.gold() == g0 and self.pending() == total,
                        f'{tag}: no leave window in {f} frames (scene {self.scene_at()}), gold {self.gold()} (was {g0}), the total {self.pending()} '
                        f'still waiting (was {total})')
        if seen: self.watch_leave(total, g0, tag)
        else: self.arrive()
        return ok

    def inner_doors(self, total, g0, tag):
        """with a total waiting: the HQ's inner door (exit 2) and back (exit 10), walked; each: the same scene as the one that ran
        (HQS_SAME_PLACE), no window, the gold and the total unchanged (watch_none). True when both were taken"""
        self.check(total > 0, f'{tag}: a total waits before the inner door: {total}')
        for eid, t in ((2, tag), (10, f'{tag} back')):
            w0 = self.scene_at()
            if not self.ready(): self.arrive()
            if not self.walk_to_exit(eid, t): return self.check(False, f'{t}: exit {eid} not taken')
            fl = self.files()
            self.check(self.scene_at()[0] == w0[0],
                       f'{t}: exit {eid}: scene {w0} -> {self.scene_at()}: the scene that ran (HQS_SAME_PLACE); its scene file {fl[0]:#x}, '
                       f'the file loaded {fl[1]:#x} (shown only)')
            self.watch_none(total, g0, t)
        return True

    def back_to_person(self, tag):
        """the leader put beside the HQ's person again (SYNTHETIC placement, as for a sale: a spot the player walks to), nothing
        pressed; the person found again by open_list's key (the scene's objects are set up again after a door)"""
        key = getattr(self, 'hq_key', None)
        for t in NV.targets(self.h):
            if key and (t['kind'], t['id']) == key and NV.place(self.h, t):
                self.run(2)
                self.arrive()
                self.say(f'{tag}: the leader put beside the HQ\'s person again (SYNTHETIC placement, as for a sale), scene {self.scene_at()}')
                return True
        self.say(f'{tag}: the HQ\'s person not found again: the walk starts where the leader stands')
        return False

    def ready(self):
        """the field waits for the player: npc_visit.is_idle, but region word 0 may hold the step-on cell the leader stands on (an
        arrival through a door puts the leader on the door's own step-on cell; its event waits for the leader to face the door)"""
        h = self.h
        u, o = NV.leader(h)
        if u is None or not 0x06000000 <= o < 0x060FFF00 or h.r32(o) != NV.WALK_SCRIPT or h.read(o + 99, 1)[0]: return False
        if h.read(FLAGS + (0x104 >> 3), 1)[0] >> (0x104 & 7) & 1: return False
        r = h.r32(NV.REGIONS_PTR)
        return 0x06000000 <= r < 0x06100000 and not any(h.read(r + 4, 24))

    def arrive(self, frames=6000):
        """frames run until the field waits for the player (a line waiting for a button tapped, typing held: nothing else pressed)"""
        return self.pump(self.ready, frames, 'the field', hold=True) is not None

    def field_state(self):
        h = self.h
        u, o = NV.leader(h)
        r = h.r32(NV.REGIONS_PTR)
        regs = h.read(r, 36).hex() if 0x06000000 <= r < 0x06100000 else None
        return (f'leader {u} object {o:#x} script {h.r32(o) if o else 0:#x}, text {NV.text_state(h)}, flag 0x104 '
                f'{h.read(FLAGS + 0x20, 1)[0] >> 4 & 1}, regions {regs}, exits {sorted(self.exits())}')

    # ---- the church -----------------------------------------------------------------------------------------------------
    def menu_waits(self):
        a = self.h.r32(SPIN_T); self.run(2)
        return self.h.r32(SPIN_T) != a and NV.text_state(self.h) is None

    def find_priest(self):
        """each talk target of the room talked to (SYNTHETIC placement beside it) until an icon menu waits (the priest's)"""
        h = self.h
        self.buttons_known()
        for t in NV.targets(h):
            if not NV.place(h, t): continue
            self.run(2); self.tap(self.talk, 5)
            for f in range(1500):
                st = NV.text_state(h)
                if st == 'typing': self.run(1, (self.talk,))
                elif st == 'wait': self.tap(self.talk, 5)
                elif NV.is_idle(h) and f > 60: break
                elif f > 30 and self.menu_waits():
                    self.run(30); self.say(f'the priest\'s menu: {NV.name(t)} (talk row {t["row"]:08X}; SYNTHETIC placement beside it)'); return t
                else: self.run(1)
            self.to_idle()
        return None

    def bram(self):
        import ctypes as C
        import save_unified as U
        L = self.h.lib
        L.retro_get_memory_data.restype = C.c_void_p; L.retro_get_memory_size.restype = C.c_size_t
        raw = C.string_at(L.retro_get_memory_data(0), L.retro_get_memory_size(0))
        return {f['name']: f for f in U.bram_files(raw)}

    def put_bram(self, files):
        import ctypes as C
        import save_stages_play as P
        L = self.h.lib; L.retro_get_memory_data.restype = C.c_void_p
        C.memmove(L.retro_get_memory_data(0), P.bram_image(files), 0x8000)

    def church_save(self, tag):
        """the priest's menu, Save (Down), confirmed until the memory's file changes; the file"""
        before = {k: v['data'] for k, v in self.bram().items()}
        self.tap('DOWN', 20); self.shot(f'{tag}_save_icon'); self.tap('B', 10)
        saved = None
        for t in range(16):
            for f in range(300):
                st = NV.text_state(self.h)
                self.run(1, ('B',) if st and f % 10 < 3 else ())
            now = self.bram()
            saved = next((k for k, v in now.items() if before.get(k) != v['data']), None)
            if saved: break
            self.tap('B', 30)
        self.shot(f'{tag}_saved')
        now = self.bram()
        self.say(f'{tag}: the memory after the save: ' + ', '.join(f'{k} ({len(v["data"])} bytes{", written" if k == saved else ""})' for k, v in sorted(now.items())))
        self.check(saved is not None, f'{tag}: the save wrote {saved} (the slot {self.h.read(SYS, 11).split(bytes(1))[0]!r})')
        for _ in range(8):
            if self.ready(): break
            self.tap(self.back, 30)
            self.pump(self.ready, 200, f'{tag}: out of the menu')
        return now.get(saved) if saved else None

    def load_saved(self, f, tag, gold):
        """the Load list's first file confirmed; when that is not the file just saved (another scene shows, or the gold is not the
        saved gold: the owner's file was saved in the same church), the memory is made to hold the saved file alone (SYNTHETIC, said)
        and the load is done again"""
        def other():
            """the older file's scene shows"""
            w = self.p.where()
            return bool(w and w[1] not in (self.scene, 0, 1) and not self.p.in_room())
        if not self.boot(None, stop=other): return False
        if self.scene_at()[0] == self.scene and self.gold() == gold:
            self.say(f'{tag}: the Load list\'s first file is the save just made (scene {self.scene_at()}, gold {self.gold()})'); return True
        self.say(f'{tag}: the Load list\'s first file was not the save just made (scene {self.scene_at()}, gold {self.gold()}, saved {gold}): '
                 f'SYNTHETIC: the memory now holds '
                 f'{f["name"]} alone, power cycle, Load again')
        self.put_bram([(f['name'].encode(), f['comment'], f['date'], f['data'])])
        self.h.lib.retro_reset(); self.p.r.frame = 0
        return self.boot(None)

    def soft_reset(self):
        """A+B+C held, then Start (1ST's pad word 0x0700 then 0x0F00), as emu/fpv_play.py"""
        self.run(6, ('B', 'A', 'R')); self.run(8, ('B', 'A', 'R', 'START')); self.run(240)
        self.p.r.frame = 0

    def request_raw(self, row, entry):
        """the scene row asked for as a warp does (reserves_play.request: the row and entry into the game state, exit 999), 3 frames run"""
        h = self.h
        gs = self.gs()
        h.write(gs + 0x10, struct.pack('>HH', row, entry))
        h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 999))
        self.run(3)
        return self.scene_at()

    # ---- cases -------------------------------------------------------------------------------------------------------------
    def warps(self):
        """the current scene's exits from X002's warp list (*0x0605E018, as x002_warp reads it): {exit id: [(scene, entry, flag)]}"""
        h, sc = self.h, self.scene_at()[0]
        p = h.r32(0x0605E018)
        if not 0x06000000 <= p < 0x06100000: return {}
        raw = h.read(p, 4 * 2048)
        ws = [struct.unpack_from('>I', raw, 4 * k)[0] for k in range(2048)]
        out, k = {}, 0
        while k < len(ws):
            w = ws[k]; k += 1
            if w & 0x7E00: continue
            if w & 0x1FF == 0x1FF: break
            if w & 0x1FF != sc: continue
            while k < len(ws):
                w = ws[k]; k += 1
                i = (w & 0x7E00) >> 9
                if w & 0x1FF == 0x1FF or not i: break
                out.setdefault(i, []).append((w & 0x1FF, w >> 27, (w << 5 & 0xFFFFFFFF) >> 20))
            break
        return out

    def go_to(self, scene, tag, total=0):
        """walked with the pad to the scene's door: an exit cell whose warp leads there, else the step-on cells (doors: their events take
        an exit) tried in turn from a copy of the emulator's state (put back after a wrong one; the right one is kept: real play from
        there); then the leave window (or none) watched. True when the scene is reached"""
        h, here = self.h, self.scene_at()[0]
        if not self.ready(): self.arrive()
        known = getattr(self, 'doors', {}).get((here, scene))
        cand = [known] if known else []
        ws = self.warps()
        to = lambda k: any(t[0] == scene for t in ws.get(k, ()))
        cand += [k for k in sorted(self.exits()) if to(k) and k not in cand]
        # (a door is a step-on cell whose event takes the exit of the same number: the step-ons whose exit leads there first)
        cand += ['step:%d' % k for k in sorted(self.exits(2), key=lambda k: not to(k)) if 'step:%d' % k not in cand]
        self.say(f'{tag}: from scene {here} to {scene}: doors to try {cand} (the warps here: {ws})')
        for c in cand:
            st = h.state_bytes()
            g = self.gold()
            if self.walk_to_exit(c, f'{tag} [{c}]', limit=2400 if isinstance(c, str) else 3600) and self.scene_at()[0] == scene:
                self.doors = getattr(self, 'doors', {}); self.doors[(here, scene)] = c
                fl = self.files()
                self.say(f'{tag}: scene {here} -> {scene}: its scene file {fl[0]:#x}, the file loaded {fl[1]:#x}'
                         f' ({"the same" if fl[0] == fl[1] else "another"})')
                self.watch_leave(total, g, tag)
                return self.scene_at()[0] == scene or self.check(False, f'{tag}: scene {self.scene_at()} after the door, not {scene}')
            self.say(f'{tag}: {c} led to {self.scene_at()}, not {scene}: the state put back')
            h.load_state(st); self.run(2)
        return self.check(False, f'{tag}: no door from {here} to {scene} reached on foot')

    def walk(self, eid, tag, total=0):
        """exit eid walked to, the leave window (or none) watched; True when the scene changed"""
        g = self.gold()
        if not self.ready(): self.arrive()
        if not self.walk_to_exit(eid, tag): return False
        self.watch_leave(total, g, tag)
        return True

    def first_checks(self, tag):
        """in the HQ's item list: No, Yes, the refusal, a second sale; the kinds sold"""
        h = self.h
        self.shot(f'{tag}_picker')
        ks = self.kinds()
        self.say(f'{tag}: the depot: {len(ks)} kinds, ' + ', '.join(f'{k:#x} ({self.price(k)})' for k in ks))
        k = self.first_worth()
        if k is None: self.check(False, f'{tag}: no item worth something in the depot'); return None
        self._p0 = p_start = self.pending()
        # 1. No
        c0, g0 = self.counts([k])[k], self.gold()
        r = self.sell(k, f'{tag} no', yes=False)
        if r is None: return None
        c1 = self.counts([k])[k]
        self.check(r[1] == g0 and r[2] == p_start and c1 == c0,
                   f'{tag}: No: gold {r[1]} (was {g0}), total {r[2]}, depot {c1[0]} (was {c0[0]}), deals {c1[1]} (was {c0[1]}): nothing changed')
        # 2. Yes
        e1 = self.sell_checked(k, f'{tag} yes')
        if e1 is None: return None
        # 3. an item worth nothing
        z = next((x for x in self.kinds() if not self.price(x)), None)
        if z is None and self.deposit_zero(): z = self.zero_kind
        if z is not None:
            z0, g3, p3 = self.counts([z])[z], self.gold(), self.pending()
            self.x_on(self.kinds().index(z), f'{tag} zero')
            f = self.pump(lambda: NV.text_state(h) == 'wait', 900, 'the refusal', wait_tap=False)
            self.run(10); self.shot(f'{tag}_zero_refusal')
            self.check(f is not None and self.question_up() is False, f'{tag}: X on {z:#x} (worth nothing): a line waits for a button, no question')
            self.tap(self.talk, 8)
            back = self.pump(self.picker_up, 900, 'the list after the refusal')
            self.run(30)
            z1 = self.counts([z])[z]
            self.check(back is not None and z1 == z0 and self.gold() == g3 and self.pending() == p3,
                       f'{tag}: refused: the list back, depot {z1[0]} (was {z0[0]}), gold {self.gold()} (was {g3}), total {self.pending()}')
        # 4. a second sale; a save made now (SYNTHETIC)
        k2 = self.first_worth()
        if k2 is None: self.check(False, f'{tag}: no second item worth something'); return None
        if self.sell_checked(k2, f'{tag} second') is None: return None
        self.save_test(f'{tag}: in the HQ with a total waiting')
        return sorted({k, k2})

    def case_full(self, a):
        """the town case: from the owner's church save, on foot into the HQ, the sales, every way out, the church's Save and Load, a
        soft reset (P: the scenes and exits of the scenario's warps)"""
        h, P = self.h, PLACES[a.case]
        self.say(f'the places ({a.case}): church {P["church"]}, town {P["town"]}, HQ {P["hq"]} (Work/data warps.csv); the doors between them '
                 f'found on foot (go_to)')
        if self.scene_at()[0] != P['church']: return self.check(False, f'the save is not in the church: {self.scene_at()}')
        # on foot into the HQ
        if not (self.go_to(P['town'], 'church to town') and self.go_to(P['hq'], 'town to HQ')):
            return self.check(False, 'the HQ was not reached on foot')
        self.check(self.scene_at()[0] == P['hq'], f'in the HQ on foot: scene {self.scene_at()}')
        self.say('the HQ\'s exit cells: ' + '; '.join(f'exit {k}: {v}' for k, v in sorted(self.exits().items())))
        if not self.open_list('list'): return
        g_start = self.gold()
        sold = self.first_checks('hq')
        if sold is None: return
        total = self.pending()
        # 5. out through the door, walked
        if not self.out_of_menu('before the door'): return
        g1 = self.gold()
        self.check(g1 == g_start, f'leaving the menu pays nothing: gold {g1} (was {g_start}), total {total}')
        if not self.go_to(P['town'], 'door', total): return self.check(False, 'the HQ door was not walked through')
        self.check(self.scene_at()[0] == P['town'], f'the door led to the town: scene {self.scene_at()}')
        # 6. walked back in: nothing waiting, no window
        if not self.go_to(P['hq'], 'back in'): return self.check(False, 'the HQ door was not walked through (in)')
        # 7. a sale, then the HQ's inner door and back (the HQ to itself: HQI1 A, no window, the total keeps waiting), then the HQ's own
        #    door: the window with the whole total, A pays; walked back in
        if 2 in self.exits() and 10 in self.exits() and self.open_list('inner'):
            k3 = self.first_worth()
            e3 = self.sell_checked(k3, 'inner') if k3 else None
            if e3 and self.out_of_menu('before the inner door'):
                g3, p3 = self.gold(), self.pending()
                if self.inner_doors(p3, g3, 'inner door'):
                    self.back_to_person('door after the inner door')
                    if self.go_to(P['town'], 'door after the inner door', p3):
                        self.check(self.scene_at()[0] == P['town'], f'the door after the inner door led to the town: scene {self.scene_at()}')
                        if not self.go_to(P['hq'], 'back in (2)'): return self.check(False, 'the HQ door was not walked through (in, 2)')
                    else: return self.check(False, 'the HQ door was not walked through after the inner door')
                sold = sorted(set(sold) | {k3})
        # 8. a sale, then a scene request (SYNTHETIC: as a story event's scene change)
        if self.scene_at()[0] == P['hq'] and self.open_list('request'):
            k4 = self.first_worth()
            e4 = self.sell_checked(k4, 'request') if k4 else None
            if e4 and self.out_of_menu('before the request'):
                g4, p4 = self.gold(), self.pending()
                at = self.request_raw(P['town'], P['h2t_entry'])
                self.say(f'SYNTHETIC: the HQ left by a scene request (row {P["town"]} entry {P["h2t_entry"]}, as a story event\'s scene change): {at}')
                self.watch_leave(p4, g4, 'request')
                sold = sorted(set(sold) | {k4})
        self.sold = sold
        # 9. to the church on foot, Save, a power cycle, Load
        if self.scene_at()[0] == P['hq']: self.go_to(P['town'], 'to the town', self.pending())
        if self.scene_at()[0] != P['town']: return self.check(False, f'not in the town for the church ({self.scene_at()})')
        if not self.go_to(P['church'], 'town to church'): return self.check(False, 'the church door was not walked through')
        if self.find_priest() is None: return self.check(False, 'no priest\'s menu in the church')
        gs_, ds_ = self.gold(), self.counts(self.sold)
        f_saved = self.church_save('church')
        if not f_saved: return
        self.say(f'saved: gold {gs_}, the sold items in the depot {[(hex(x), ds_[x][0]) for x in self.sold]}, total {self.pending()}')
        h.lib.retro_reset(); self.p.r.frame = 0
        self.say('power cycle (the memory kept): Load, the list\'s first file (the newest) confirmed')
        self.scene = P['church']
        if not self.load_saved(f_saved, 'reload', gs_): return self.check(False, 'the church save did not load after the power cycle')
        self.settle(); self.shot('church_reloaded')
        d2 = self.counts(self.sold)
        self.check(self.scene_at()[0] == P['church'] and self.gold() == gs_ and d2 == ds_ and self.pending() == 0,
                   f'loaded after the power cycle: scene {self.scene_at()}, gold {self.gold()} (saved {gs_}), the sold items in the depot '
                   f'{[(hex(x), d2[x][0]) for x in self.sold]} (saved {[(hex(x), ds_[x][0]) for x in self.sold]}), total {self.pending()}')
        # 10. back to the HQ on foot, a sale, a soft reset before leaving, Load
        if not (self.go_to(P['town'], 'church to town (2)') and self.go_to(P['hq'], 'town to HQ (2)')):
            return self.check(False, 'the HQ was not reached on foot after the reload')
        if not self.open_list('reset'): return
        k5 = self.first_worth()
        if k5 is None: return self.check(False, 'reset: nothing worth something left in the depot')
        c5 = self.counts([k5])[k5]
        if not self.sell_checked(k5, 'reset'): return
        self.say(f'a soft reset with {self.pending()} waiting (gold {self.gold()})')
        self.soft_reset(); self.shot('after_reset')
        if not self.load_saved(f_saved, 'after the reset', gs_): return self.check(False, 'the save did not load after the soft reset')
        self.settle()
        c6 = self.counts([k5])[k5]
        self.check(self.scene_at()[0] == P['church'] and self.gold() == gs_ and c6 == c5 and self.pending() == 0,
                   f'after the soft reset and Load: scene {self.scene_at()}, gold {self.gold()} (saved {gs_}), {k5:#x} in the depot {c6[0]} '
                   f'(before the sale {c5[0]}), total {self.pending()}: the sale undone with everything not saved')

    case_ch4 = case_full
    case_s2 = case_full

    def case_ch2(self, a):
        """the owner's save made in the Destonia HQ at the start of chapter 2 (scene 53): a sale, the door walked (the port, 48 entry
        12); what the game does after it is reported (the story puts the force back in the HQ)"""
        if self.scene_at()[0] != 53: return self.check(False, f'the save is not in the HQ: {self.scene_at()}')
        self.say('the HQ\'s exit cells: ' + '; '.join(f'exit {k}: {v}' for k, v in sorted(self.exits().items())))
        if not self.open_list('ch2'): return
        k = self.first_worth()
        if k is None: return self.check(False, 'no item worth something in the depot')
        e = self.sell_checked(k, 'ch2 sale')
        if e is None or not self.out_of_menu('ch2: before the door'): return
        if 2 in self.exits() and 10 in self.exits():          # (HQI1 A: this HQ's inner door and back first, the total kept)
            if not self.inner_doors(self.pending(), self.gold(), 'ch2 inner door'): return
        if not self.go_to(48, 'ch2 door', self.pending()): return self.check(False, 'the HQ door was not walked through')
        self.say(f'after the door: scene {self.scene_at()}, gold {self.gold()}, total {self.pending()}')

    def case_big(self, a):
        P = PLACES['ch4']
        if not (self.go_to(P['town'], 'church to town') and self.go_to(P['hq'], 'town to HQ')):
            return self.check(False, 'the HQ was not reached on foot')
        if not self.open_list('big'): return
        ks = self.kinds()
        cnt = {k: n for k, (n, _) in self.counts(ks).items()}
        worth = sorted(((self.sale(k), k) for k in ks if self.price(k)), reverse=True)
        value = sum(e * cnt[k] for e, k in worth)
        self.say(f'the depot: {len(ks)} kinds, {sum(cnt.values())} items, worth {value} at the shop\'s price; gold {self.gold()}; total {self.pending()}')
        plan, t = [], self.pending()
        for e, k in worth:
            for _ in range(cnt[k]):
                if t > HQS_MAX: break
                plan.append(k); t += e
        if t <= HQS_MAX or len(plan) > 40:
            k = worth[0][1]
            v = HQS_MAX - self.sale(k) + 1
            self.set_pending(v)
            self.say(f'SYNTHETIC: the total set to {v} (the depot is worth {value}; {len(plan)} sales would be needed), then {k:#x} sold for {self.sale(k)}')
            plan = [k]
        else:
            self.say(f'{len(plan)} real sales pass {HQS_MAX}: ' + ', '.join(f'{k:#x} ({self.sale(k)})' for k in plan))
        for n, k in enumerate(plan):
            if self.sell_checked(k, f'big{n + 1}') is None: return
        if not self.out_of_menu('big: before the door'): return
        if not self.go_to(P['town'], 'big door', self.pending()): self.check(False, 'big: the HQ door was not walked through')

    def save_test(self, tag):
        """x002_save (export 30's entry, X002_SAVE: the function's own 0x0602B304 is another function's middle once X002 is
        relinked) run in sh2emu on a copy of the state (SYNTHETIC: no save is made inside the HQ in real play): the total is in the
        save's flag block (+0x1AC)"""
        from beetle import load
        f = os.path.join(self.a.out, 'save.state')
        open(f, 'wb').write(self.h.state_bytes())
        c = load(f); c = c[0] if isinstance(c, tuple) else c
        buf = 0x00240000
        c.call(X002_SAVE, buf)
        raw = c.read_bytes(buf + 0x1AC + 0x3D, 1)[0] | c.read_bytes(buf + 0x1AC + 0x3F, 1)[0] << 8
        self.check(raw == self.pending(), f'{tag}: a save made now (SYNTHETIC, sh2emu) holds the total {raw} (the game\'s {self.pending()})')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--case', default='ch4', choices=('ch4', 'ch2', 'big', 'pendload', 's2'))
    ap.add_argument('--pend', type=int, default=1234, help='pendload: the total written into the file')
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    a = ap.parse_args()
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    note = None
    if a.case == 'pendload':
        # SYNTHETIC: the file's flag bytes 0x3D / 0x3F (the save's flag block at +0x1AC) hold a total, as a debug-menu save in the HQ would
        import save_stages_play as P
        import save_unified as U
        from sf3save import decode
        f = next(f for f in U.bram_files(open(a.bram, 'rb').read()) if f['name'] == a.file)
        d = bytearray(decode(f['data'])[0])
        old = d[0x1AC + 0x3D] + d[0x1AC + 0x3F]
        d[0x1AC + 0x3D], d[0x1AC + 0x3F] = a.pend & 0xFF, a.pend >> 8
        # (+4: the byte sum from +8 that X032 checks, x032_checksum; a file whose sum is wrong is "Can't use this record")
        struct.pack_into('>I', d, 4, (struct.unpack_from('>I', d, 4)[0] + d[0x1AC + 0x3D] + d[0x1AC + 0x3F] - old) & 0xFFFFFFFF)
        a.bram = os.path.join(a.out, 'pendload.bkr')
        open(a.bram, 'wb').write(P.bram_image([(f['name'].encode(), f['comment'], f['date'], bytes(d))]))
        note = (f'SYNTHETIC: {a.file}\'s flag bytes 0x3D / 0x3F set to a total of {a.pend} (the file\'s gold {struct.unpack_from(">i", d, 12 + 12)[0]}); '
                f'the memory holds it alone')
    R = H(a)
    R.say(f'image {a.image}; case {a.case}')
    if note: R.say(note)
    if a.case == 'pendload':
        g_file = struct.unpack_from('>i', R.save, 12 + 12)[0]

        def win():
            """the leave window is up"""
            return R.leave_win() is not None
        if not R.boot(None, stop=win):
            R.fails += 1
        else:
            R.say(f'at the stop: scene {R.scene_at()}, gold {R.gold()}, total {R.pending()}')
            R.buttons_known()
            R.watch_leave(a.pend, g_file, 'pendload')
            R.settle(); R.shot('pendload_after')
            R.say(f'after it: scene {R.scene_at()}, gold {R.gold()}, total {R.pending()}')
    elif not R.boot(None):
        R.fails += 1
    else:
        R.settle(); R.shot('loaded')
        R.say(f'loaded: gold {R.gold()}, total {R.pending()}, scene {R.scene_at()}')
        R.buttons_known()
        getattr(R, 'case_' + a.case)(a)
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
    R.h.close()
    print('FAILS', R.fails)
    return 1 if R.fails else 0


if __name__ == '__main__':
    sys.exit(main())
