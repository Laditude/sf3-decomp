"""The Blacksmith mod in real play (OPT_BLACKSMITH; the owner's spec Work/incoming/blacksmith_2026-11-27/blacksmith_mod.tsv, 4 Dec 2026), on the all-in-one
Definitive built with the switch, in Beetle: one of the owner's real Scenario 3 saves continued (emu/reserves_play.py's boot), a blacksmith scene asked for
from the field (SYNTHETIC: a scene request, as reserves_play --hq), the smith talked to (emu/npc_visit.py's targets), and each choice played to its end,
every result read from RAM (not from pictures).

    python -I emu/blacksmith_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--scene ROW[:ENTRY]] [--case menu,craft,reforge,request]
                                      [--gold N] [--cart none|4mb] [--frames N]

Cases (each from the same loaded state, written to OUT/loaded.state):
  menu     the menu's record (X027 0x0607E3C0: the label words +0xF4.. = 0x81D 0x81E 0x22 0x820), Temper not selectable (right does not move the cursor),
           cancel closes it
  craft    Craft: the first member with a material in the bag (the save's own, else SYNTHETIC: material 101 put in the leader's first bag slot, said), the
           order made (flag bytes 0x600/0x610), the gold taken = the row's price, the material gone
  reforge  Reforge: a crafted weapon in a bag slot (the save's own, else SYNTHETIC), the order made, the gold taken = the row's crafting price + 1/4 of
           the material's purchase price, the weapon gone
  reforge_broken  Reforge refuses a broken crafted weapon (item word bit 14; the save's own, else SYNTHETIC): +3, the member list again, nothing
           paid or ordered, the word kept (15 Dec 2026, the owner's BS2)
  request Request: the list (BS_LIST / BS_PRICE) against the model (every craftable item the leader can equip, price + 1/2 the material's), the first
           item bought, the gold taken, the item in a bag
Exit 1 when a check fails."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import reserves_play as RP                                 # noqa: E402
import one_room_play as OR                                 # noqa: E402
import config_page_play as C                               # noqa: E402
import save_stages_play as P                               # noqa: E402
import save_unified as U                                   # noqa: E402
from sf3save import decode                                 # noqa: E402
import npc_visit as NV                                     # noqa: E402

GSP, CHARS, FLAGS = 0x0602A054, 0x06033BE0, 0x06030FA0
# X027's variables (decomp/s3/x027.c)
WIN_LIST, WIN_P, WIN_FACE, WIN_D940, LIST_CURSOR = 0x0607CEB0, 0x0607CEB8, 0x0607CEB4, 0x0607CEBC, 0x0607CEC8
MEMBERS, MEMBER_N, ORDER, ITEMS7, MSG2 = 0x0607EFC0, 0x0607F03A, 0x0607F070, 0x0607EFA0, 0x0607F074
BS_MENU, BS_REFORGE, BS_IN, BS_N, BS_LIST, BS_PRICE = 0x0607E3C0, 0x0607E4D0, 0x0607E4D4, 0x0607E4D8, 0x0607E880, 0x0607E980
MATERIALS, ITEMS = 0x0607D830, 0x0602D54C
SHOP_LISTS, TEMPER_MARK, RANK_BONUS = 0x0607CC94, 0x1000, 0x0602D39C       # X027's copy of the shop lists; blacksmith.h; X002's attack bonus table
X027_BASE = 0x06078000


def s16(v): return v - 0x10000 if v & 0x8000 else v


class BS(RP.Run):
    def __init__(self, a):
        """the boot is one_room_play's (the one Gabriel's room, 28 Nov: the menu's Load, the file list): the save is the only file in the internal backup RAM"""
        f = next((f for f in U.bram_files(open(a.bram, 'rb').read()) if f['name'] == a.file), None)
        if not f: sys.exit(f'{a.file}: not in {a.bram}')
        data, _ = decode(f['data'])
        self.save, self.a, self.lines, self.fails, self.k = data, a, [], 0, 0
        os.makedirs(a.out, exist_ok=True)
        a.cue, a.frames_ = os.path.abspath(a.image), a.frames
        C.OUT = a.out
        raw = P.bram_image([(f['name'].encode(), f['comment'], f['date'], data)])
        self.p = OR.Play(a, 'bsm', raw=raw)
        self.h = self.p.h
        from libretro_host import PAD
        self.PAD = PAD
        self.talk, self.back = None, None
        self.scene = struct.unpack_from('>h', data, 12 + 0x10)[0]
        self.say(f'real-play save: the owner save {a.file} from {os.path.basename(a.bram)} (word {struct.unpack_from(">I", data, 8)[0]:#x}, scene {self.scene}), the only file in the internal backup RAM')

    def boot(self, at_load=None):
        """power-on, the title, Start, S3's Gabriel's room, its wake-up lines, the menu (the cursor on Load: this scenario has saves), Load, the file (the
        only one), confirm until the save's scene shows (then its own events: settle())"""
        p = self.p
        if p.boot_to_room() is None: self.say('NOT LOADED: no Gabriel room'); return False
        OR.to_menu(p); p.run(60); p.run(40)
        p.r.shot('menu_load')
        p.tap('B', 60)
        p.r.shot('files')
        for t in range(self.a.frames_):
            p.step(('B',) if t % 40 in range(20, 24) else ())
            w = p.where()
            if w and w[1] == self.scene and not p.in_room() and t > 200:
                self.say(f'frame {t}: the file scene {self.scene} (entry {w[2]})'); p.run(300); return True
        self.say(f'NOT LOADED: scene {self.scene} not reached'); self.shot('not_loaded')
        return False

    # ---- memory ---------------------------------------------------------------------------------------------------
    def gold(self): return struct.unpack('>i', self.h.read(self.gs() + 12, 4))[0]
    def set_gold(self, v): self.h.write(self.gs() + 12, struct.pack('>i', v))
    def rec(self, i): return CHARS + 0xB0 * i
    def items(self, i): return [self.h.r16(self.rec(i) + 44 + 2 * k) for k in range(6)]
    def set_item(self, i, slot, v): self.h.write(self.rec(i) + 44 + 2 * slot, struct.pack('>H', v))
    def price(self, item): return self.h.r16(ITEMS + 24 * (item & 0x1FF))
    def order(self): return (self.h.r16(ORDER))

    def table(self):
        """MATERIALS rows from RAM: [(material, type, [(weapon, weight)...], price)]"""
        h, rows, p = self.h, [], MATERIALS
        while h.r16(p) != 0xFFFF:
            b = h.read(p, 40)
            w = [(struct.unpack_from('>H', b, 4 + 4 * k)[0], struct.unpack_from('>H', b, 6 + 4 * k)[0]) for k in range(8)]
            rows.append((struct.unpack_from('>H', b, 0)[0], struct.unpack_from('>H', b, 2)[0], [x for x in w if x[0]], struct.unpack_from('>I', b, 36)[0]))
            p += 40
        return rows

    def material_of(self, item):
        for m, t, ws, pr in self.table():
            if any(w == item for w, _ in ws): return m
        return 0

    def x027_up(self):
        return self.h.r32(X027_BASE) == 0x060 << 20 | 0x7B608 or True

    # ---- driving --------------------------------------------------------------------------------------------------
    def buttons_known(self):
        if self.talk is None: self.talk, self.back = NV.buttons(self.h)

    def advance(self, cond, frames, tag):
        """frames run until cond() holds: a text typing is held, one waiting for a button tapped; returns the frame or None"""
        h = self.h
        self.buttons_known()
        for f in range(frames):
            if cond(): return f
            st = NV.text_state(h)
            if st == 'typing': self.run(1, (self.talk,))
            elif st == 'wait': self.tap(self.talk, 4)
            else: self.run(1)
        self.say(f'  (timeout waiting for {tag})')
        return None

    def menu_words(self):
        return [self.h.r32(BS_MENU + 0xF4 + 4 * k) for k in range(4)]

    def menu_up(self):
        return self.menu_words() == [0x81D, 0x81E, 0x81F, 0x820] and self.h.r32(BS_IN) == 1

    def find_smith(self):
        """talk to each target of the room until the Blacksmith menu is up: the target"""
        h = self.h
        self.buttons_known()
        tried = set()
        for rnd in range(2):
            for t in NV.targets(h):
                key = (t['kind'], t['id'])
                if key in tried: continue
                tried.add(key)
                h.write(BS_MENU + 0xF4, bytes(16)); h.write(BS_IN, bytes(4))
                if not NV.place(h, t): continue
                self.run(2); self.tap(self.talk, 5)
                for f in range(900):
                    if self.menu_up():
                        self.run(60)
                        self.smith = t
                        self.say(f'the Blacksmith menu: {NV.name(t)} (talk row {t["row"]:08X}, action {t["action"]:08X}), after {f} frames')
                        return t
                    st = NV.text_state(h)
                    if st == 'typing': self.run(1, (self.talk,))
                    elif st == 'wait': self.tap(self.talk, 5)
                    elif NV.is_idle(h) and f > 60: break
                    elif f % 90 == 89 and f > 240 and h.r32(BS_IN) == 0: self.tap(self.back, 5)
                    else: self.run(1)
                self.settle(600)
        return None

    def member_list_up(self): return self.h.r32(WIN_LIST) != 0
    def slot_pick_up(self): return self.h.r32(WIN_D940) != 0
    def my_list_up(self): return self.h.r32(LIST_CURSOR) != 0 and self.h.r32(WIN_LIST) == 0

    # ---- the cases -----------------------------------------------------------------------------------------------------
    LAST_DIR = 0x0606D90C

    def press_menu(self, d):
        self.tap(d, 12)
        return self.h.r32(self.LAST_DIR)

    def case_menu(self, a, lead):
        w = self.menu_words()
        self.check(w == [0x81D, 0x81E, 0x81F, 0x820], f'the menu record labels (+0xF4..): Craft 0x81D, Reforge 0x81E, Temper 0x81F, Request 0x820 = {[hex(x) for x in w]}')
        self.check(self.press_menu('RIGHT') == 2, 'right: Temper (LAST_DIR 2)')
        self.shot('menu_temper')
        self.check(self.press_menu('LEFT') == 1, 'left: Reforge (LAST_DIR 1)')
        self.check(self.press_menu('DOWN') == 3, 'down: Request (LAST_DIR 3)')
        self.check(self.press_menu('UP') == 0, 'up: Craft (LAST_DIR 0)')
        self.shot('menu_cursor')
        self.tap(self.back, 10)
        self.advance(lambda: NV.is_idle(self.h), 900, 'the talk over')
        self.check(NV.is_idle(self.h), 'cancel closes the menu and the talk ends (the field loop idles)')

    # ---- driving the screens -------------------------------------------------------------------------------------------
    def qscale(self):
        """X021's question: the pulse of its two icons' scale (Q_CMD 0x0606E130: +12 moves every frame while it is up; Q_WIN stays set after it closes)"""
        h, out = self.h, []
        for k in range(2):
            c = h.r32(0x0606E130 + 4 * k)
            out.append(h.r32(c + 12) if 0x06000000 <= c < 0x06100000 or 0x00200000 <= c < 0x00300000 else 0)
        return tuple(out)

    def question_up(self):
        a = self.qscale()
        for _ in range(4):
            self.run(1)
            if self.qscale() != a: return True
        return False

    def pump(self, cond, frames, tag, yes=False, hold=False, wait_tap=True):
        """frames run until cond() holds: a text typing is held, one waiting for a button tapped, a yes/no question answered Yes (the first icon)"""
        h = self.h
        self.buttons_known()
        for f in range(frames):
            if cond(): return f + 1
            st = NV.text_state(h)
            if yes and self.question_up(): self.tap(self.talk, 8)
            elif st == 'typing' and hold: self.run(1, (self.talk,))
            elif st == 'wait' and wait_tap: self.tap(self.talk, 4)
            else: self.run(1)
        self.say(f'  (timeout waiting for {tag})')
        return None

    def dump(self, tag):
        h = self.h
        self.say(f'  [{tag}] WIN_LIST {h.r32(WIN_LIST):#x} WIN_D940 {h.r32(WIN_D940):#x} CUR {h.r32(LIST_CURSOR):#x} WIN_P {h.r32(WIN_P):#x} ORDER {h.r16(ORDER):#x} text {NV.text_state(h)} Q {h.r32(0x0606E138):#x}')
        self.shot('dump_' + tag.replace(' ', '_'))

    def members(self):
        return [s16(self.h.r16(MEMBERS + 2 * k)) for k in range(self.h.r16(MEMBER_N))]

    def pick_member(self, uid):
        """the member list up: the cursor moved down to member uid, confirmed"""
        ms = self.members()
        if uid not in ms:
            self.say(f'  member {uid} is not in the list {ms}'); return False
        self.run(20)
        for _ in range(ms.index(uid)): self.tap('DOWN', 10)
        self.run(10); self.shot(f'member_{uid}')
        self.tap(self.talk, 6)
        return True

    def pick_slot(self, uid, slot):
        """the slot picker up: the cursor (it starts at the first bag slot; right goes round the filled slots) moved to slot, confirmed"""
        items = self.items(uid)
        filled = [k for k in range(6) if items[k] & 0x1FF]
        start = 2 if any(k >= 2 for k in filled) else 0
        while start not in filled: start = (start + 1) % 6
        i0, i1 = filled.index(start), filled.index(slot)
        self.run(20)
        for _ in range((i1 - i0) % len(filled)): self.tap('RIGHT', 10)
        self.run(10); self.shot(f'slot_{uid}_{slot}')
        self.tap(self.talk, 6)

    def gold_check(self, g0, expect, what):
        g1 = self.gold()
        self.check(g0 - g1 == expect, f'{what}: gold {g0} -> {g1} (taken {g0 - g1}, expected {expect})')

    def order_bytes(self):
        return self.h.read(FLAGS + 0xC0, 1)[0] << 8 | self.h.read(FLAGS + 0xC2, 1)[0]

    def kind(self, item): return self.h.read(ITEMS + 24 * (item & 0x1FF) + 2, 1)[0]

    def craft_row(self, who, mat):
        """x027_choose's row: (the row's weapons, its price) or None, the rules of decomp/s3/x027.c (the first row whose type is any (0x81) or the kind of a worn
        weapon, else the first whose type is one of the member's eight at record +0x5A)"""
        h, rec = self.h, self.rec(who)
        kinds = [self.kind(h.r16(rec + 44)), self.kind(h.r16(rec + 46))]
        skills = list(h.read(rec + 0x5A, 8)) + [0x81]
        rows = [r for r in self.table() if r[0] == mat]
        for r in rows:
            if r[1] == 0x81 or r[1] in kinds: return r
        for r in rows:
            if r[1] in skills: return r
        return None

    def talk_again(self):
        """a scene change (the order's ready flag 0x210 clears with it) and the smith talked to again at the place found: True when placed"""
        h = self.h
        row = h.r16(self.gs() + 0x10)
        at = self.request(row, 0)
        self.say(f'SYNTHETIC: the scene row {row} asked for again (a scene change; now {at})')
        self.settle()
        h.write(BS_MENU + 0xF4, bytes(16)); h.write(BS_IN, bytes(4))
        if not NV.place(h, self.smith): return False
        self.run(2); self.tap(self.talk, 5)
        return True

    def finish_order(self, tag):
        """the order made (flag bytes 0x600 / 0x610), the party out of the room and back: the smith hands it over: the first member of the list
        takes it. Returns (the weapon, the member who took it)"""
        order = self.order_bytes()
        self.say(f'{tag}: the order kept: item {order:#x}')
        self.pump(lambda: NV.is_idle(self.h), 1800, 'the talk over', yes=True)
        if not self.talk_again():
            self.check(False, f'{tag}: the smith again'); return order, None
        return order, True

    # ---- the cases -----------------------------------------------------------------------------------------------------
    def case_craft(self, a, lead):
        h, mats = self.h, {m for m, _, _, _ in self.table()}
        act = self.members_from_force()
        src = next(((u, k, x & 0x1FF) for u in act for k, x in enumerate(self.items(u)) if (x & 0x1FF) in mats), None)
        if not src:
            self.set_item(lead, 2, 101)
            self.say(f'SYNTHETIC: material 101 (Large Mithril) put in the leader {lead} first bag slot (no member holds one): {self.items(lead)}')
            src = (lead, 2, 101)
        holder, slot, mat = src
        who = lead
        self.say(f'Craft: member {holder} holds material {mat} in slot {slot}; forging for member {who}')
        exp = self.craft_row(who, mat)
        g0 = self.gold()
        n0 = self.items(holder)
        self.tap(self.talk, 6)                                     # the first icon: Craft
        if not self.pump(self.member_list_up, 900, 'the member list'): return self.check(False, 'Craft: no member list')
        self.pick_member(holder)
        if not self.pump(self.slot_pick_up, 900, 'the slot picker'): self.dump('craft no slot'); return self.check(False, 'Craft: no slot picker')
        self.pick_slot(holder, slot)
        if not self.pump(self.member_list_up, 1500, 'the forge member list'): return self.check(False, 'Craft: no forge member list')
        self.pick_member(who)
        self.pump(lambda: self.gold() != g0, 2400, 'the payment', yes=True)
        self.pump(lambda: self.order_bytes() != 0, 1200, 'the order kept')
        self.run(20); self.shot('crafted')
        order = self.order_bytes()
        self.say(f'Craft: order {order:#x}; the holder\'s items {[hex(x) for x in self.items(holder)]}')
        if exp:
            self.gold_check(g0, exp[3], f'Craft: the row\'s price (material {mat}, type {exp[1]:#x})')
            self.check(order in [w for w, _ in exp[2]], f'Craft: the order {order:#x} is one of the row\'s weapons {[hex(w) for w, _ in exp[2]]}')
        self.check(mat not in [x & 0x1FF for x in self.items(holder)] or [x & 0x1FF for x in n0].count(mat) > 1, f'Craft: the material {mat} left the holder items {[hex(x) for x in n0]} -> {[hex(x) for x in self.items(holder)]}')
        self.after_order('Craft', order)

    def members_from_force(self):
        grp, lead, nib, lv, won = self.force()
        return [i for i in range(60) if nib[i] == grp]

    def after_order(self, tag, order):
        """the party out of the room and back, the smith hands the order over (flag 0x210 cleared by the scene change): the first member takes it"""
        h = self.h
        self.pump(lambda: NV.is_idle(h), 2400, 'the talk over', yes=True)
        if not self.talk_again():
            return self.check(False, f'{tag}: the smith again')
        self.say(f'{tag}: the smith again: the order bytes {self.order_bytes():#x}')
        # an order waiting: the delivery runs first (the member list, then the menu)
        if not self.pump(self.member_list_up, 1500, 'the delivery member list', yes=False, wait_tap=False):
            return self.check(False, f'{tag}: no delivery member list')
        who = next((u for u in self.members() if self.items(u)[5] == 0), self.members()[0])
        before_all = {u: self.items(u) for u in self.members()}
        before = self.items(who)
        self.say(f'{tag}: handed to member {who} (the first with a free last bag slot; the list {self.members()})')
        self.pick_member(who)
        self.pump(lambda: self.menu_up() and self.order_bytes() == 0 and not self.member_list_up(), 2400, 'the menu after the delivery', yes=True)
        self.run(30)
        after = self.items(who)
        self.shot('delivered')
        got = [u for u in self.members() if [x & 0x1FF for x in self.items(u)].count(order) == [x & 0x1FF for x in before_all[u]].count(order) + 1]
        self.check(got == [who], f'{tag}: item {order:#x} went to member(s) {got}: wanted {who}; its items now {[hex(x) for x in after]} (before {[hex(x) for x in before]})')
        self.check(self.order_bytes() == 0, f'{tag}: the order cleared ({self.order_bytes():#x})')

    def case_reforge(self, a, lead):
        h, rows = self.h, self.table()
        crafted = {w for _, _, ws, _ in rows for w, _ in ws}
        act = self.members_from_force()
        src = next(((u, k, x & 0x1FF) for u in act for k, x in enumerate(self.items(u)) if k >= 2 and (x & 0x1FF) in crafted and not (h.read(ITEMS + 24 * (x & 0x1FF) + 3, 1)[0] & 9)), None)
        if not src:
            item = rows[0][2][0][0]
            self.set_item(lead, 2, item)
            self.say(f'SYNTHETIC: crafted weapon {item:#x} put in the leader {lead} first bag slot (no member holds one in the bag): {[hex(x) for x in self.items(lead)]}')
            src = (lead, 2, item)
        holder, slot, item = src
        mat = self.material_of(item)
        who = lead
        self.say(f'Reforge: member {holder} holds crafted weapon {item:#x} in slot {slot} (made from material {mat}); forging for member {who}')
        exp = self.craft_row(who, mat)
        g0 = self.gold()
        n0 = self.items(holder)
        self.tap('LEFT', 12); self.tap(self.talk, 6)                # the second icon: Reforge
        if not self.pump(self.member_list_up, 900, 'the member list'): return self.check(False, 'Reforge: no member list')
        self.pick_member(holder)
        if not self.pump(self.slot_pick_up, 900, 'the slot picker'): return self.check(False, 'Reforge: no slot picker')
        self.pick_slot(holder, slot)
        if not self.pump(self.member_list_up, 1500, 'the forge member list'): return self.check(False, 'Reforge: no forge member list')
        self.pick_member(who)
        self.pump(lambda: self.gold() != g0, 2400, 'the payment', yes=True)
        self.pump(lambda: self.order_bytes() != 0, 1200, 'the order kept')
        self.run(20); self.shot('reforged')
        order = self.order_bytes()
        self.say(f'Reforge: order {order:#x}; the holder items {[hex(x) for x in self.items(holder)]}')
        if exp:
            want = exp[3] + self.price(mat) // 4
            self.gold_check(g0, want, f'Reforge: the row price {exp[3]} (type {exp[1]:#x}) + 1/4 of material {mat} price {self.price(mat)}')
            self.check(order in [w for w, _ in exp[2]], f'Reforge: the order {order:#x} is one of the row weapons {[hex(w) for w, _ in exp[2]]}')
        self.check(item not in [x & 0x1FF for x in self.items(holder)] or [x & 0x1FF for x in n0].count(item) > 1, f'Reforge: the crafted weapon {item:#x} left the holder items {[hex(x) for x in n0]} -> {[hex(x) for x in self.items(holder)]}')
        self.after_order('Reforge', order)

    def case_reforge_broken(self, a, lead):
        """(15 Dec 2026, R6) Reforge refuses a broken weapon (the owner's BS2: "broken no (must be repaired)"): a crafted weapon in a bag slot with the
        broken bit (item word bit 14; the save's own, else SYNTHETIC: the bit set on the save's crafted weapon) picked: refused with the not-a-material
        line (+3) and the member list again (picking the member brings the slot picker, not the price question); no gold taken, no order, the word kept"""
        h, rows = self.h, self.table()
        crafted = {w for _, _, ws, _ in rows for w, _ in ws}
        act = self.members_from_force()
        src = next(((u, k, x) for u in act for k, x in enumerate(self.items(u)) if k >= 2 and (x & 0x1FF) in crafted and x & 0x4000), None)
        if not src:
            src = next(((u, k, x) for u in act for k, x in enumerate(self.items(u)) if k >= 2 and (x & 0x1FF) in crafted), None)
            if not src: return self.check(False, 'Reforge broken: no member holds a crafted weapon in the bag')
            u, k, x = src
            self.set_item(u, k, x | 0x4000)
            self.say(f'SYNTHETIC: the broken bit (0x4000) set on member {u} crafted weapon {x:#x} in slot {k} (no member holds a broken one): {[hex(v) for v in self.items(u)]}')
            src = (u, k, x | 0x4000)
        holder, slot, word = src
        g0, n0 = self.gold(), self.items(holder)
        self.say(f'Reforge broken: member {holder} holds the broken crafted weapon {word:#x} in slot {slot}; gold {g0}')
        self.tap('LEFT', 12); self.tap(self.talk, 6)                # the second icon: Reforge
        if not self.pump(self.member_list_up, 900, 'the member list'): return self.check(False, 'Reforge broken: no member list')
        self.pick_member(holder)
        if not self.pump(self.slot_pick_up, 900, 'the slot picker'): return self.check(False, 'Reforge broken: no slot picker')
        self.run(30); self.shot('reforge_broken_slots')
        self.pick_slot(holder, slot)
        self.pump(lambda: self.member_list_up() and not self.slot_pick_up(), 1500, 'the member list after the pick', yes=False)
        self.run(20); self.shot('reforge_broken_after_pick')
        self.check(not self.question_up() and self.gold() == g0 and self.order_bytes() == 0,
                   f'Reforge broken: no price asked, nothing paid (gold {self.gold()}), no order ({self.order_bytes():#x})')
        self.run(20); self.shot('reforge_broken_members_again')
        self.tap(self.talk, 6)                                       # x027_member_pick keeps its cursor on the member last picked (m): the holder
        self.pump(lambda: self.slot_pick_up() or self.question_up(), 1500, 'the slot picker or a price', yes=False)
        self.run(20)
        self.check(self.slot_pick_up() and not self.question_up(),
                   f'Reforge broken: picking member {holder} again brings the slot picker (the new order loop after the refusal), not a forge (slot picker {self.slot_pick_up()}, question {self.question_up()})')
        self.tap(self.back, 10); self.run(30)
        self.pump(self.member_list_up, 900, 'the member list', yes=False, wait_tap=False)
        self.run(30); self.tap(self.back, 10); self.run(60)
        self.pump(self.menu_up, 900, 'the menu', yes=False, wait_tap=False)
        self.check(self.gold() == g0 and self.items(holder) == n0 and self.order_bytes() == 0 and h.r16(ORDER) == 0,
                   f'Reforge broken: the weapon kept as it was ({[hex(x) for x in self.items(holder)]}), gold {self.gold()} (was {g0}), no order ({self.order_bytes():#x}, ORDER {h.r16(ORDER):#x})')

    def model_request(self, uid):
        """the Request list the rules give: every weapon of every MATERIALS row that X002's equip test (export 42, sh2emu on the saved state) lets member uid
        have, with its price + 1/2 of the material's"""
        from beetle import load
        import tempfile
        f = os.path.join(os.environ.get('TMP', '.'), 'bsm_model.state')
        open(f, 'wb').write(self.h.state_bytes())
        c = load(f); c = c[0] if isinstance(c, tuple) else c
        out = []
        for m, t, ws, pr in self.table():
            for w, _ in ws:
                if c.call(0x0602A1F8, uid, w) == 0: out.append((w, self.price(w) + self.price(m) // 2))
        return out

    def case_request(self, a, lead):
        h = self.h
        who = lead
        want = self.model_request(who)
        self.say(f'Request: the model lists {len(want)} items for member {who}')
        g0 = self.gold()
        n0 = self.items(who)
        self.tap('DOWN', 12); self.tap(self.talk, 6)                 # the fourth icon: Request
        if not self.pump(self.member_list_up, 900, 'the member list'): return self.check(False, 'Request: no member list')
        self.pick_member(who)
        if not self.pump(self.my_list_up, 900, 'the list'): return self.check(False, 'Request: no list')
        self.run(40); self.shot('list')
        got = []
        for k in range(h.r32(BS_N)):
            w = h.r16(BS_LIST + 2 * k)
            got.append((w, h.r16(BS_PRICE + 2 * k)))
        self.say(f'Request: the list holds {len(got)} items: ' + ', '.join(f'{w:#x}:{p}' for w, p in got))
        self.check(got == want, f'Request: the list = the model ({len(got)} vs {len(want)} items, names and prices in the table order)')
        # a few moves: down twice then up once (the cursor and the description), then confirm the item under it
        for _ in range(len(got) - 1): self.tap('DOWN', 4)
        self.run(20); self.shot('list_end')                         # the last item: the window scrolled to the end
        for _ in range(len(got) - 1): self.tap('UP', 4)
        self.run(20); self.shot('list_top_again')
        self.tap('DOWN', 10); self.tap('DOWN', 10); self.tap('UP', 10); self.shot('list_cursor')
        w1, p1 = got[1]
        self.tap(self.talk, 6)                                       # confirm: the price question (Yes), the payment
        self.pump(lambda: self.gold() != g0, 1800, 'the payment', yes=True)
        self.run(10)
        self.gold_check(g0, p1, f'Request: item {w1:#x} at its price + 1/2 of its material')
        if not self.pump(self.member_list_up, 900, 'the delivery list', yes=False, wait_tap=False): return self.check(False, 'Request: no delivery member list')
        self.run(20); self.shot('delivery')
        first = next((u for u in self.members() if self.items(u)[5] == 0), self.members()[0])
        before = self.items(first)
        self.say(f'Request: handed to member {first} (the first with a free last bag slot)')
        self.pick_member(first)
        for k in range(14):
            if NV.is_idle(h) and self.order_bytes() == 0: break
            self.pump(lambda: NV.is_idle(h) and self.order_bytes() == 0, 100, 'the talk over', yes=True)
            self.say(f'  [after the hand-over +{100 * k}] idle {NV.is_idle(h)} text {NV.text_state(h)} order {self.order_bytes():#x} WIN_LIST {h.r32(WIN_LIST):#x} Q {self.question_up()} menu {self.menu_words()} BS_IN {h.r32(BS_IN)}')
            self.shot(f'after_{k}')
        self.run(30)
        after = self.items(first)
        self.shot('delivered')
        self.check([x & 0x1FF for x in after].count(w1) == [x & 0x1FF for x in before].count(w1) + 1,
                   f'Request: one more item {w1:#x} in member {first} items: now {[hex(x) for x in after]} (before {[hex(x) for x in before]}; the equip offer swapped it into the hands)')
        self.check(self.order_bytes() == 0, f'Request: the order cleared ({self.order_bytes():#x})')

    # ---- Temper (the owner's round 88 BS5 shortcut) -------------------------------------------------------------------
    def shop_weapons(self):
        """every item X027's 40 shop lists (X023's copy) hold"""
        h, out = self.h, set()
        for k in range(40):
            p = h.r32(SHOP_LISTS + 4 * k)
            while h.r32(p): out.add(h.r32(p)); p += 4
        return out

    def row(self, item): return self.h.read(ITEMS + 24 * (item & 0x1FF), 24)

    def temperable(self, w, shop):
        r = self.row(w)
        return not (w & (TEMPER_MARK | 0x4000)) and 10 <= r[2] <= 99 and 1 <= r[8] <= 3 and (w & 0x1FF) in shop

    def skill_level(self, uid, wtype):
        b = self.h.read(self.rec(uid) + 0x62, 16)
        return next((b[4 * k + 1] for k in range(4) if b[4 * k] == wtype), 0)

    def bonus(self, rank, lv):
        v = self.h.read(RANK_BONUS + 4 * rank + lv, 1)[0]
        return v - 256 if v > 127 else v

    def attack(self, uid): return self.h.read(self.rec(uid) + 0x85, 1)[0]

    def case_temper(self, a, lead):
        """Temper: a member's worn shop weapon (rank A first: the S row; else any rank) tempered: 3/4 of its price, the mark (bit 12) in its word,
        the member's attack up by the bonus row of rank + 1 less the old row's (X002 0x0602D39C, row 4 = {0, 6, 12, 21} with the switch);
        a non-temperable item refused first (the cut line, nothing paid); the state after it saved (temper.state) for the status and reforge steps"""
        h = self.h
        t = [self.bonus(4, k) for k in range(4)]
        self.check(t == [0, 6, 12, 21], f'Temper: X002 rank-S row (0x0602D3AC) = {t} (the disc {{0, 8, 15, 30}})')
        shop = self.shop_weapons()
        self.say(f'Temper: the shop lists hold {len(shop)} items; temperable weapons among them: {sum(1 for i in shop if self.temperable(i, shop))}')
        act = self.members_from_force()
        cands = [(u, h.r16(self.rec(u) + 44)) for u in act if self.temperable(h.r16(self.rec(u) + 44), shop)]
        cands.sort(key=lambda c: (-self.row(c[1])[8], -self.skill_level(c[0], self.row(c[1])[2])))
        self.say('Temper: worn temperable weapons: ' + ', '.join(f'{u}:{w:#x} rank {self.row(w)[8]} lv {self.skill_level(u, self.row(w)[2])}' for u, w in cands))
        if not cands: return self.check(False, 'Temper: no member wears a temperable weapon in this save')
        who, w = cands[0]
        r, lv = self.row(w)[8], self.skill_level(who, self.row(w)[2])
        other = next(((k, x) for k, x in enumerate(self.items(who)) if x and not self.temperable(x, shop)), None)
        price = self.price(w) * 3 // 4
        att0, g0 = self.attack(who), self.gold()
        self.say(f'Temper: member {who} wears {w:#x} (attack rank {r}, its type {self.row(w)[2]:#x} at weapon XP level {lv}, price {self.price(w)}); attack {att0}, gold {g0}')
        self.tap('RIGHT', 12); self.tap(self.talk, 6)                # the third icon: Temper
        if not self.pump(self.member_list_up, 900, 'the member list'): return self.check(False, 'Temper: no member list')
        self.pick_member(who)
        if other:
            if not self.pump(self.slot_pick_up, 900, 'the slot picker'): return self.check(False, 'Temper: no slot picker')
            self.run(30); self.shot('temper_slots')
            self.pick_slot(who, other[0])
            self.pump(self.member_list_up, 1500, 'the member list after a refusal', yes=False)
            self.check(self.gold() == g0 and self.items(who)[other[0]] == other[1], f'Temper: item {other[1]:#x} (slot {other[0]}) refused: the cut line said, nothing paid (gold {self.gold()})')
            self.pick_member(who)
        if not self.pump(self.slot_pick_up, 900, 'the slot picker'): return self.check(False, 'Temper: no slot picker')
        self.pick_slot(who, 0)
        self.pump(self.question_up, 1500, 'the price question', yes=False)
        self.run(20); self.shot('temper_price')
        self.pump(lambda: self.gold() != g0, 2400, 'the payment', yes=True)
        self.run(60); self.shot('temper_paid')
        self.pump(lambda: NV.text_state(h) == 'wait', 600, 'the done line', wait_tap=False)
        self.shot('temper_done_line')
        self.pump(lambda: NV.is_idle(h), 2400, 'the talk over', yes=False)
        self.run(30); self.shot('tempered')
        w1, att1 = h.r16(self.rec(who) + 44), self.attack(who)
        self.gold_check(g0, price, f'Temper: 3/4 of the price {self.price(w)}')
        self.check(w1 == w | TEMPER_MARK, f'Temper: the worn word {w:#x} -> {w1:#x} (bit 12 set, the kind kept)')
        want = att0 - self.bonus(r, lv) + self.bonus(r + 1, lv)
        self.check(att1 == want, f'Temper: attack {att0} -> {att1}: rank {r} -> {r + 1} at level {lv}: bonus {self.bonus(r, lv)} -> {self.bonus(r + 1, lv)} (expected {want})')
        self.check(h.r16(ORDER) == 0 and self.order_bytes() == 0, f'Temper: no order made (ORDER {h.r16(ORDER):#x}, order bytes {self.order_bytes():#x})')
        open(os.path.join(a.out, 'temper.state'), 'wb').write(h.state_bytes())
        import json
        json.dump({'who': who, 'word': w1, 'rank': r, 'lv': lv, 'attack': [att0, att1]}, open(os.path.join(a.out, 'temper.json'), 'w'))

    def from_temper(self, a):
        """the state Temper left (OUT/temper.state, temper.json): {who, word, rank, lv, attack}"""
        import json
        d = a.out if os.path.exists(os.path.join(a.out, 'temper.state')) else (a.resume or a.out)
        f = os.path.join(d, 'temper.state')
        if not os.path.exists(f): self.check(False, 'no temper.state: run the temper case first'); return None
        self.h.load_state(open(f, 'rb').read()); self.run(10)
        self.say(f'from the state Temper left: {f}')
        return json.load(open(os.path.join(d, 'temper.json')))

    def vram_icon_has_sparkle(self, word):
        """is a VDP1 texture in VRAM an item icon (24 x 24 8-bit) of word's kind with the sparkle: the Confuse icon's top-left 8 x 8 drawn pixels
        (ITEM_CG.DAT at 0x002D0000, decompressed here by 1ST's own LZSS through sh2emu) over the plain icon's; returns (addresses, plain icon found)"""
        from beetle import load
        f = os.path.join(os.environ.get('TMP', '.'), 'bst_vram.state')
        open(f, 'wb').write(self.h.state_bytes())
        c = load(f); c = c[0] if isinstance(c, tuple) else c
        for adr in (0x060111C0, 0x060142E8, 0x06014354, 0x060146C4): c.stubs[adr] = lambda cpu: cpu.r.__setitem__(0, 0)
        r32 = lambda x: struct.unpack('>I', bytes(c.read_bytes(x, 4)))[0]
        icons = r32(0x0606803C)                      # X021/X017 data word 5: the item icons' offsets (ITEM_ICONS)
        sp = r32(r32(0x06068030) + 4 * 0x0D) + 0x12A48
        c.call(0x06012FF8, sp + 0x002D0000, 0x060F0000); spark = bytes(c.read_bytes(0x060F0000, 576))
        c.call(0x06012FF8, r32(icons + 4 * (word & 0x1FF)) + 0x002D0000, 0x060F0400); plain = bytes(c.read_bytes(0x060F0400, 576))
        c.call(0x06012FF8, r32(0x06068024), 0x060F0800); dots = bytes(c.read_bytes(0x060F0800, 64))   # the "E" mark (X021 data word 3)
        want = []
        for off in (0,):                             # round 92 BS14: the "E" is gone, the sparkle is top left on every list (the E variant, off 16, is not wanted)
            b = bytearray(plain)
            for y in range(8):
                for x in range(8):
                    v = spark[y * 24 + x]
                    if v: b[y * 24 + off + x] = v
            want.append(bytes(b))
        vram = bytes(c.read_bytes(0x05C00000, 0x80000))
        hits = [(vram.find(w), k) for k, w in enumerate(want) if vram.find(w) >= 0]
        return hits, vram.find(plain) >= 0

    def case_status(self, a, lead):
        """after Temper: the field menu, Member: the member list (x017_member_list: the worn items' names, the bag's icons), then the member's status
        pages; checked in VDP1's VRAM (the icon texture with the sparkle) and shown in pictures"""
        t = self.from_temper(a)
        if not t: return
        h, who, w = self.h, t['who'], t['word']
        self.pump(lambda: NV.is_idle(h), 900, 'idle')
        self.tap('DOWN', 30); self.tap('DOWN', 30)                   # turned away from the smith
        self.run(30)
        self.tap(self.talk, 40)                                      # the field menu
        self.run(40); self.shot('field_menu')
        self.say(f'status: field menu byte {h.read(0x060304BB, 1)[0]}')
        self.tap('DOWN', 20); self.shot('field_menu_member')        # its lower icon: Member (the cursor starts on Inspect, up)
        self.tap(self.talk, 60)
        self.run(90); self.shot('member_list')
        for k in range(12):
            hits, plain = self.vram_icon_has_sparkle(w)
            if hits: break
            self.tap('DOWN', 30); self.shot(f'member_list_{k}')
        self.check(bool(hits), f'status: the member list: an icon of {w & 0x1FF:#x} with the sparkle in VDP1 VRAM {[(hex(0x25C00000 + x), "top right" if k else "top left") for x, k in hits]}')
        self.shot('member_list_tempered')
        self.tap(self.talk, 60); self.run(90); self.shot('status_page')
        for k in range(4):
            hits, plain = self.vram_icon_has_sparkle(w)
            self.shot(f'status_page_{k}')
            if hits and k: break
            self.tap('RIGHT', 40)
        self.check(bool(hits), f'status: the status pages: the tempered icon with the sparkle in VRAM {[(hex(0x25C00000 + x), "top left") for x, k in hits]}')
        self.say(f'status: attack in the record {self.attack(who)} (Temper: {t["attack"]})')

    def case_reforge_temper(self, a, lead):
        """after Temper: the tempered weapon reforged (its own crafted weapon: the material it stands for), the new one handed over: no item word of
        the member carries the mark, the attack back to the plain rule"""
        t = self.from_temper(a)
        if not t: return
        h, who, w = self.h, t['who'], t['word']
        if not self.material_of(w & 0x1FF): return self.check(False, f'reforge: {w & 0x1FF:#x} is not a crafted weapon: Reforge can not take it (its temper stays)')
        self.pump(lambda: NV.is_idle(h), 900, 'idle')
        if not self.talk_again(): return self.check(False, 'reforge: the smith again')
        if not self.pump(self.menu_up, 1500, 'the menu'): return self.check(False, 'reforge: no menu')
        self.run(40)
        g0 = self.gold()
        self.tap('LEFT', 12); self.tap(self.talk, 6)
        if not self.pump(self.member_list_up, 900, 'the member list'): return self.check(False, 'reforge: no member list')
        self.pick_member(who)
        if not self.pump(self.slot_pick_up, 900, 'the slot picker'): return self.check(False, 'reforge: no slot picker')
        self.pick_slot(who, 0)
        if not self.pump(self.member_list_up, 1500, 'the forge member list'): return self.check(False, 'reforge: no forge member list')
        self.pick_member(who)
        self.pump(lambda: self.gold() != g0, 2400, 'the payment', yes=True)
        self.pump(lambda: self.order_bytes() != 0, 1200, 'the order kept')
        order = self.order_bytes()
        self.check(h.r16(self.rec(who) + 44) == 0, f'reforge: the tempered weapon {w:#x} taken from the hands (word now {h.r16(self.rec(who) + 44):#x}), order {order:#x}')
        self.after_order('Reforge (tempered)', order)
        marks = [(u, k, x) for u in self.members() for k, x in enumerate(self.items(u)) if x & TEMPER_MARK]
        self.check(not marks, f'reforge: no item word of the force carries the Temper mark ({[(u, k, hex(x)) for u, k, x in marks]})')
        self.shot('reforged_tempered')

    def case_back(self, a, lead):
        """cancels: Craft's member list cancelled returns to the menu; Request's list cancelled returns to its member list, that one to the menu"""
        h = self.h
        self.tap(self.talk, 6)
        if not self.pump(self.member_list_up, 900, 'the member list', yes=False, wait_tap=False): return self.check(False, 'back: no member list')
        self.run(30); self.tap(self.back, 10)
        self.run(60)
        self.check(not self.member_list_up(), 'back: Craft member list closed on cancel')
        self.check(self.press_menu('DOWN') == 3, 'back: the menu is up again (down moves to Request: LAST_DIR 3)')
        self.tap(self.talk, 6)                                           # Request
        if not self.pump(self.member_list_up, 900, 'the member list', yes=False, wait_tap=False): return self.check(False, 'back: no member list (Request)')
        self.run(30); self.tap(self.talk, 6)
        if not self.pump(self.my_list_up, 900, 'the list', yes=False, wait_tap=False): return self.check(False, 'back: no Request list')
        self.run(40); self.tap(self.back, 10)
        self.run(30)
        self.check(not self.my_list_up(), 'back: the Request list closed on cancel')
        self.check(self.pump(self.member_list_up, 900, 'the member list again', yes=False, wait_tap=False) is not None, 'back: the member list again after the list was cancelled')
        self.run(30); self.tap(self.back, 10); self.run(60)
        self.check(self.press_menu('LEFT') == 1, 'back: the menu again after the member list was cancelled (left moves to Reforge: LAST_DIR 1)')
        self.check(self.gold() == 83410 and self.order_bytes() == 0, f'back: nothing paid or ordered (gold {self.gold()}, order {self.order_bytes():#x})')

    def case_poor(self, a, lead):
        """Request without the gold: the price asked, the 'not enough gold' line (+9), nothing taken or ordered"""
        h = self.h
        self.set_gold(50)
        self.say('SYNTHETIC: gold set to 50')
        self.tap('DOWN', 12); self.tap(self.talk, 6)
        if not self.pump(self.member_list_up, 900, 'the member list', yes=False, wait_tap=False): return self.check(False, 'poor: no member list')
        self.pick_member(lead)
        if not self.pump(self.my_list_up, 900, 'the list', yes=False, wait_tap=False): return self.check(False, 'poor: no list')
        self.run(30); self.tap(self.talk, 6)
        self.pump(lambda: NV.is_idle(h) and not self.question_up(), 2400, 'the talk over', yes=True)
        self.run(30)
        self.check(self.gold() == 50 and self.order_bytes() == 0, f'poor: nothing taken (gold {self.gold()}), no order ({self.order_bytes():#x}), the talk over')

    def case_lists(self, a, lead):
        """Request's list for several members (the force's first eight), each against the model; cancelled without buying"""
        h = self.h
        ids = self.members_from_force()[:8]
        for k, uid in enumerate(ids):
            want = self.model_request(uid)
            if k == 0:
                self.tap('DOWN', 12)
            self.tap(self.talk, 6)                                       # Request
            if not self.pump(self.member_list_up, 900, 'the member list', yes=False, wait_tap=False): return self.check(False, f'lists: no member list for {uid}')
            self.pick_member(uid)
            if not self.pump(self.my_list_up, 900, 'the list', yes=False, wait_tap=False): return self.check(False, f'lists: no list for {uid}')
            self.run(40)
            got = [(h.r16(BS_LIST + 2 * j), h.r16(BS_PRICE + 2 * j)) for j in range(h.r32(BS_N))]
            self.check(got == want, f'lists: member {uid}: {len(got)} items = the model ({len(want)}): {" ".join(f"{w:#x}" for w, _ in got)}')
            self.tap(self.back, 10); self.run(30)
            self.pump(self.member_list_up, 900, 'the member list again', yes=False, wait_tap=False)
            self.run(30); self.tap(self.back, 10); self.run(60)
            self.tap('DOWN', 12)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--scene', default='66:0', help='the scene row (S3: 66 X1BEERIN, 91 X1HOWIN, 114 X1LEMIN2, 167 X1SHOP_T)')
    ap.add_argument('--case', default='menu,craft,reforge,request')
    ap.add_argument('--gold', type=int, default=0, help='SYNTHETIC: the gold set (0: the save\'s own)')
    ap.add_argument('--resume', help='an earlier OUT folder: its menu.state and smith.json instead of the boot (the same image)')
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    a = ap.parse_args()
    R = BS(a)
    h = R.h

    def done():
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
        h.close()
        return 1 if R.fails else 0
    import json
    if a.resume:
        h.load_state(open(os.path.join(a.resume, 'menu.state'), 'rb').read()); R.run(20)
        R.smith = json.load(open(os.path.join(a.resume, 'smith.json')))
        R.smith['cells'] = [tuple(c) for c in R.smith.get('cells', [])]
        R.buttons_known()
        lead = R.force()[1]
        R.say(f'resumed from {a.resume}: the Blacksmith menu state; leader {lead}, gold {R.gold()}')
        open(os.path.join(a.out, 'menu.state'), 'wb').write(h.state_bytes())
    else:
        if not R.boot(None): R.fails += 1; return done()
        R.settle(); R.shot('loaded')
        row, _, entry = a.scene.partition(':')
        at = R.request(int(row, 0), int(entry or '0', 0))
        R.say(f'SYNTHETIC: scene row {row} asked for from the field (now {at})')
        R.settle(); R.shot('room')
        if a.gold:
            R.set_gold(a.gold); R.say(f'SYNTHETIC: gold set to {a.gold}')
        grp, lead, nib, lv, won = R.force()
        act = [i for i in range(60) if nib[i] == grp]
        R.say(f'the force: group {grp}, leader {lead}, active {R.names(act)}; gold {R.gold()}')
        for i in act: R.say(f'  {i} items {[hex(x) for x in R.items(i)]}')
        open(os.path.join(a.out, 'room.state'), 'wb').write(h.state_bytes())
        t = R.find_smith()
        if not t:
            R.check(False, 'no talk target of the room opened the Blacksmith menu'); R.shot('no_menu'); return done()
        json.dump(t, open(os.path.join(a.out, 'smith.json'), 'w'))
        R.shot('menu')
        open(os.path.join(a.out, 'menu.state'), 'wb').write(h.state_bytes())
    for case in a.case.split(','):
        h.load_state(open(os.path.join(a.out, 'menu.state'), 'rb').read())
        R.run(10)
        R.say(f'--- case {case}')
        getattr(R, 'case_' + case)(a, lead)
    return done()


if __name__ == '__main__':
    sys.exit(main())
