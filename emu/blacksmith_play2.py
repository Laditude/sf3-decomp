"""The Blacksmith mod's round 92 additions in real play (bst2, 5 Dec 2026): a tempered weapon's sale price (BS11), the HQ depot's question (BS13 B) and
giving it to another member, on the owner's S3 chapter 4 save (emu/blacksmith_play.py's boot; SYNTHETIC scene requests of rows 66 and 69 as there).

    python -I emu/blacksmith_play2.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--case temper,sell,store,status]

temper  (the real Temper of blacksmith_play: the smith of X1BEERIN row 66, member's worn shop weapon) -> OUT/menu.state (untempered, the smith's menu)
        and OUT/temper.state / temper.json
sell    X1BEERIN's weapon shop (actor 86): the worn weapon sold untempered (the control, from menu.state) and tempered (temper.state): the gold taken
        in each against the standard price (3/4 of the item row's price) and 1.5 times it
store   the HQ (row 69, X1BEERJI, SYNTHETIC request from the tempered state): the depot's Deposit with the tempered weapon: the question; No keeps
        it (word, depot count unchanged), Yes stores it as its kind (the member's slot empty, the depot holds one more, no marked word anywhere)

Round 93 (bst3, 6 Dec 2026: the sparkle on every item icon drawn from a word, no green name). Each screen is checked in VDP1's walked command list
(battle_prep_play.vdp1_sprites): every 24 x 24 8-bit sprite named by the plain icon of an item kind (ITEM_CG.DAT in RAM, tools/data/lzss.py) and its
marks (sparkle, E, broken), and the text's LUT colours counted (X003: colour c = (CMDCOLR - *0x0603C640) / 4; round 88's green name was colour 4):
smith   X027's Temper slot picker: the untempered worn weapon (menu.state, the control) and the tempered one (the smith talked to again)
sell    (as above) + X023's sell slot picker, control and tempered, and their text colours compared
store   (as above) + X026's deposit slot picker
party   the HQ's party screen (X026 faces: each member's worn items), from OUT/hq.state (store's)
give    (as bst2, SYNTHETIC move of the worn word to the bag) + X021's / X008's four icons and the Give panel at every --steps step
equip   the field Item menu's Equip (--steps-equip), the worn tempered weapon (no move): bst3 found its picker lists the bag only (the same X021
        four icons as Give), so the worn weapon is not drawn there: NOT REACHED, no check
status  X017's member list and status pages (the tempered weapon), status_ctrl the same from menu.state (untempered); text colours compared
Exit 1 when a check fails."""
import os, sys, struct, argparse, json, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import blacksmith_play as B                                # noqa: E402
import npc_visit as NV                                     # noqa: E402
import battle_prep_play as BP                              # noqa: E402  (state_sections, vdp1_sprites; puts tools/data on the path)
import lzss                                                # noqa: E402  (tools/data: 1ST 0x06012FF8's LZSS)

MARK = 0x1000
SPARKLE_SPELL, ITEM_CG, LUT_BASE, LUT_TABLE = 0x0D, 0x002D0000, 0x0603C640, 0x0603C300
TL = [y * 24 + x for y in range(8) for x in range(8)]                          # the top-left 8 x 8 (the sparkle, the E)
BR = [0x190 + y * 24 + x for y in range(8) for x in range(8)]                  # the lower-right 8 x 8 (the broken mark)
KEEP = sorted(set(range(576)) - set(TL) - set(BR))
# X023 (the shop): the member list, the slot picker's windows, the members listed, the icon menu's record
X023 = dict(LIST=0x0607D934, PICK=0x0607D940, MEMBERS=0x0607F200, COUNT=0x0607F27A)
X026 = dict(LIST=0x0607DC54, PICK=0x0607DC60, MEMBERS=0x0607F580, COUNT=0x0607F61C)
X027 = dict(LIST=B.WIN_LIST, PICK=B.WIN_D940, MEMBERS=B.MEMBERS, COUNT=B.MEMBER_N)
MENU_REC = 0x0607E3C0


def src(a, name):
    """OUT/name, else the --resume folder's"""
    f = os.path.join(a.out, name)
    return f if os.path.exists(f) or not a.resume else os.path.join(a.resume, name)


class B2(B.BS):
    mod = X023

    def members(self):
        m = self.mod
        return [B.s16(self.h.r16(m['MEMBERS'] + 2 * k)) for k in range(self.h.r16(m['COUNT']))]

    def list_up(self): return self.h.r32(self.mod['LIST']) != 0
    def pick_up(self): return self.h.r32(self.mod['PICK']) != 0

    def answer(self, yes, frames, cond, tag):
        """frames run until cond(): a yes/no question answered Yes (the talk button) or No (cancel); text waiting for a button tapped"""
        h = self.h
        self.buttons_known()
        for f in range(frames):
            if cond(): return f + 1
            st = NV.text_state(h)
            if self.question_up(): self.tap(self.talk if yes else self.back, 8)
            elif st == 'wait': self.tap(self.talk, 4)
            else: self.run(1)
        self.say(f'  (timeout waiting for {tag})')
        return None

    def to_idle(self):
        for _ in range(30):
            if NV.is_idle(self.h): return True
            self.tap(self.back, 20)
        return NV.is_idle(self.h)

    def find_menu(self, words, tag, rec=MENU_REC):
        """talk to each target of the room until an icon menu with the label words (the menu record +0xF4..) is up"""
        h = self.h
        self.buttons_known()
        tried = set()
        for rnd in range(2):
            for t in NV.targets(h):
                key = (t['kind'], t['id'])
                if key in tried: continue
                tried.add(key)
                h.write(rec + 0xF4, bytes(16))
                if not NV.place(h, t): continue
                self.run(2); self.tap(self.talk, 5)
                for f in range(1500):
                    if [h.r32(rec + 0xF4 + 4 * k) for k in range(4)] == words and self.question_up() is False:
                        self.run(40)
                        self.say(f'the {tag} menu: {NV.name(t)} (talk row {t["row"]:08X}, action {t["action"]:08X}), after {f} frames')
                        return t
                    st = NV.text_state(h)
                    if st == 'typing': self.run(1, (self.talk,))
                    elif st == 'wait': self.tap(self.talk, 5)
                    elif NV.is_idle(h) and f > 60: break
                    elif f % 90 == 89 and f > 240: self.tap(self.back, 5)
                    else: self.run(1)
                self.settle(600)
        return None

    # ---- the VDP1 checks (round 93, bst3) ----------------------------------------------------------------------------
    def dec(self, a, n):
        """n bytes of the LZSS stream at a (RAM), decoded by tools/data/lzss.py"""
        end = 0x00300000 if a < 0x00300000 else 0x06100000
        w = lzss.decode(self.h.read(a, min(0x1800, end - a)))[0]
        return struct.pack(f'>{len(w)}H', *w)[:n]

    def ref(self, kind):
        """the plain icon of an item kind (24 x 24, 8 bits: X021 data word 5's offsets into ITEM_CG.DAT at 0x002D0000); the first call also decodes the
        sparkle (the Confuse spell's icon, data word 4's offsets + 0x12A48: its top-left 8 x 8 drawn pixels are the sparkle) and the marks (data word 3:
        the E 8 x 8, then the broken 8 x 8)"""
        h = self.h
        if not hasattr(self, '_ref'):
            self._icons = h.r32(0x0606803C)
            self._spark = self.dec(h.r32(h.r32(0x06068030) + 4 * SPARKLE_SPELL) + 0x12A48 + ITEM_CG, 576)
            m = self.dec(h.r32(0x06068024), 128)
            self._E, self._broken, self._ref = m[:64], m[64:128], {}
            sp = [i for i in TL if self._spark[i]]
            self.say(f'the references: the sparkle = {len(sp)} drawn pixels of the Confuse icon\'s top-left 8 x 8; the E mark {sum(1 for v in self._E if v)} '
                     f'pixels, the broken mark {sum(1 for v in self._broken if v)}')
        if kind not in self._ref:
            self._ref[kind] = self.dec(h.r32(self._icons + 4 * kind) + ITEM_CG, 576)
        return self._ref[kind]

    def marks_of(self, t, plain):
        """the marks a drawn texture t carries over the plain icon: S the sparkle (each of its drawn pixels there), E the E (its pixels not under a
        sparkle there, and not the plain icon's own), B the broken mark; trivial: the plain icon itself already has the sparkle's pixels (a weak test)"""
        sp = [(i, self._spark[i]) for i in TL if self._spark[i]]
        s = all(t[i] == v for i, v in sp)
        under = {i for i, _ in sp} if s else set()
        ep = [(y * 24 + x, self._E[y * 8 + x]) for y in range(8) for x in range(8) if self._E[y * 8 + x] and y * 24 + x not in under]
        e = bool(ep) and all(t[i] == v for i, v in ep) and not all(plain[i] == v for i, v in ep)
        bp = [(0x190 + y * 24 + x, self._broken[y * 8 + x]) for y in range(8) for x in range(8) if self._broken[y * 8 + x]]
        b = bool(bp) and all(t[i] == v for i, v in bp) and not all(plain[i] == v for i, v in bp)
        return dict(S=s, E=e, B=b, trivial=all(plain[i] == v for i, v in sp))

    def drawn(self):
        """the walked VDP1 command list now: ([item icons: {kind, x, y, S, E, B}], other 24 x 24 8-bit textures (spells, frames), Counter of the text's
        LUT colours). An item icon: a 24 x 24 sprite in 256-colour mode whose texture has every drawn pixel of a kind's plain icon outside the two
        mark corners (an icon over X021's frame keeps them: x021_compose lays the icon's non-zero bytes over the frame); the kinds tried are every item
        word's of the 60 records"""
        h = self.h
        sprites, vram = BP.vdp1_sprites(BP.state_sections(h.state_bytes()))
        kinds = sorted({x & 0x1FF for u in range(60) for x in self.items(u) if x & 0x1FF})
        base, icons, other, cols = h.r16(LUT_BASE), [], 0, collections.Counter()
        for cmd, pmod, colr, tex, w, hh, x, y in sprites:
            mode = (pmod >> 3) & 7
            if mode == 1 and colr >= base and (colr - base) % 4 == 0 and (colr - base) // 4 < 24: cols[(colr - base) // 4] += 1
            if (w, hh) != (24, 24) or mode != 4 or tex + 576 > len(vram): continue
            t = vram[tex:tex + 576]
            best = None
            for k in kinds:
                p = self.ref(k)
                n = [i for i in KEEP if p[i]]
                if len(n) >= 16 and all(t[i] == p[i] for i in n) and (best is None or len(n) > best[1]): best = (k, len(n))
            if not best: other += 1; continue
            icons.append(dict(kind=best[0], x=x, y=y, **self.marks_of(t, self.ref(best[0]))))
        return icons, other, cols

    @staticmethod
    def desc(d):
        return f"{d['kind']:#x}{'+E' if d['E'] else ''}{'+broken' if d['B'] else ''}{'+sparkle' if d['S'] else ''}@{d['x']},{d['y']}"

    def screen(self, tag, w, shot=True):
        """one screen's VDP1 check (logged): (the icons of w's kind, the other item icons, the text colours)"""
        if shot: self.shot(tag)
        icons, other, cols = self.drawn()
        k = w & 0x1FF
        T = [d for d in icons if d['kind'] == k]
        O = [d for d in icons if d['kind'] != k]
        if T and any(d['trivial'] for d in T): self.say(f'  [{tag}] note: the plain icon of {k:#x} already has the sparkle\'s pixels (a weak test)')
        self.say(f'  [{tag}] VDP1: {len(icons)} item icons ({", ".join(map(self.desc, icons))}), {other} other 24 x 24 textures; text LUT colours '
                 f'{dict(sorted(cols.items()))}')
        return T, O, cols

    def verdict(self, what, T, O, w, tempered, optional=False, no_e=False):
        """the screen's checks: w's icon drawn, with the sparkle when tempered (bit 12) and without it as the control; no other icon with a sparkle"""
        if not T and optional:
            self.say(f'NOT REACHED {what}: no icon of {w & 0x1FF:#x} was drawn at any step (no check made)'); return
        if tempered:
            self.check(bool(T) and all(d['S'] for d in T), f'{what}: the tempered {w:#x}: its icon drawn = the plain icon + the sparkle '
                       f'({", ".join(sorted(set(map(self.desc, T)))) or "not drawn"})')
        else:
            self.check(bool(T) and not any(d['S'] for d in T), f'{what}: control, the untempered {w:#x}: its icon drawn plain, no sparkle '
                       f'({", ".join(sorted(set(map(self.desc, T)))) or "not drawn"})')
        self.check(not any(d['S'] for d in O), f'{what}: the other item icons drawn ({len(O)}, untempered) carry no sparkle')
        if no_e: self.check(not any(d['E'] for d in T + O), f'{what}: no "E" on any icon drawn (round 95 BS18 A: the Blacksmith drops it on the slot pickers too)')
        e = [d for d in T if d['E']]
        if e: self.say(f'  {what}: the "E" mark is drawn on {w:#x}\'s icon too ({len(e)} of {len(T)}){" under the sparkle" if tempered else ""}')

    def lut_row(self, c):
        """X003's text colour c: its LUT row (RAM 0x0603C300 + 32 c), the distinct non-zero words (colour-bank codes into CRAM, not RGB: the bst3
        run's report printed them misread as RGB)"""
        ws = struct.unpack('>16H', self.h.read(LUT_TABLE + 32 * c, 32))
        out = []
        for v in ws:
            if v and f'{v:#06x}' not in out: out.append(f'{v:#06x}')
        return out

    def colours_same(self, what, ctrl, temp):
        """the text colours of a screen with the untempered weapon and with the tempered one: the same colours (the name not in another), none in 4"""
        self.check(set(ctrl) == set(temp) and temp.get(4, 0) == ctrl.get(4, 0),
                   f'{what}: the text\'s LUT colours with the tempered weapon {sorted(temp)} = with the untempered one {sorted(ctrl)}; colour 4 '
                   f'(round 88\'s green, LUT row {self.lut_row(4)[:3]}) used {temp.get(4, 0)} times (control {ctrl.get(4, 0)})')

    def sell(self, tag, state, want_word, g_expect, shot_tag):
        """the shop's Sell on the worn weapon from state; returns the gold taken"""
        h = self.h
        h.load_state(open(state, 'rb').read()); self.run(10)
        self.mod = X023
        self.to_idle()
        who, w = self.who, want_word
        self.check(h.r16(self.rec(who) + 44) == w, f'{tag}: member {who} wears {h.r16(self.rec(who) + 44):#x} (expected {w:#x})')
        if not self.find_menu([0x4A, 0x4B, 0x4C, 0x4D], 'shop'): return self.check(False, f'{tag}: no shop menu')
        g0 = self.gold()
        self.tap('LEFT', 12); self.tap(self.talk, 6)                      # Sell (1)
        if not self.pump(self.list_up, 900, 'the member list'): return self.check(False, f'{tag}: no member list')
        self.pick_member(who)
        if not self.pump(self.pick_up, 900, 'the slot picker'): return self.check(False, f'{tag}: no slot picker')
        self.run(40)
        T, O, cols = self.screen(f'{shot_tag}_slot_price', w)
        self.verdict(f'{tag}: X023\'s sell slot picker', T, O, w, bool(w & MARK), no_e=True)
        self.sell_cols[bool(w & MARK)] = cols
        self.pick_slot(who, 0)
        self.pump(self.question_up, 1500, 'the price question', yes=False)
        self.run(20); self.shot(f'{shot_tag}_question')
        self.answer(True, 2400, lambda: self.gold() != g0, 'the sale')
        self.run(60); self.shot(f'{shot_tag}_sold')
        got = self.gold() - g0
        self.check(h.r16(self.rec(who) + 44) == 0, f'{tag}: the weapon left the hands (word now {h.r16(self.rec(who) + 44):#x})')
        self.check(got == g_expect, f'{tag}: gold {g0} -> {self.gold()} (paid {got}, expected {g_expect})')
        return got

    # ---- the cases -----------------------------------------------------------------------------------------------------
    def case_sell(self, a, lead):
        t = self.from_temper(a)
        if not t: return
        self.who, w = t['who'], t['word']
        kind = w & 0x1FF
        std = self.price(kind) * 3 // 4
        self.say(f'sell: the weapon {kind:#x}, price {self.price(kind)}, the standard sale price 3/4 = {std}, tempered 1.5 x = {std * 3 // 2}')
        d = a.out if os.path.exists(os.path.join(a.out, 'menu.state')) else a.resume
        self.sell_cols = {}
        g1 = self.sell('sell untempered (control)', os.path.join(d, 'menu.state'), kind, std, 'sell_ctrl')
        g2 = self.sell('sell tempered', os.path.join(d, 'temper.state'), w, std * 3 // 2, 'sell_temper')
        if g1 and g2: self.say(f'sell: tempered paid {g2} = {g2 / g1:.3f} x the standard {g1}')
        if len(self.sell_cols) == 2: self.colours_same('sell: X023\'s sell slot picker', self.sell_cols[False], self.sell_cols[True])

    def deposit(self, yes, tag, who, w, depot0, icons=False):
        h = self.h
        self.tap('LEFT', 12); self.tap(self.talk, 6)                      # Deposit (left)
        if not self.pump(self.list_up, 1200, 'the member list'): return self.check(False, f'{tag}: no member list')
        self.pick_member(who)
        if not self.pump(self.pick_up, 900, 'the slot picker'): return self.check(False, f'{tag}: no slot picker')
        if icons:
            self.run(40)
            T, O, cols = self.screen(f'{tag}_slot_picker', w)
            self.verdict(f'{tag}: X026\'s deposit slot picker', T, O, w, True, no_e=True)
        self.pick_slot(who, 0)
        q = self.pump(self.question_up, 900, 'the question', yes=False)
        self.run(20); self.shot(f'{tag}_question')
        self.say(f'  text state at the question: {NV.text_state(h)}'); self.run(150); self.shot(f'{tag}_question_late')
        self.say(f'  text state later: {NV.text_state(h)}')
        self.check(q is not None, f'{tag}: the question is asked for the tempered weapon')
        if yes: self.answer(True, 900, lambda: h.r16(self.rec(who) + 44) != w, tag)
        else: self.answer(False, 300, lambda: False, tag + ' (No: nothing to wait for)')
        self.run(90); self.shot(f'{tag}_after')
        nw = h.r16(self.rec(who) + 44)
        d1 = self.depot_count(w & 0x1FF)
        if yes:
            self.check(nw == 0 and d1 == depot0 + 1, f'{tag}: Yes: the slot empty (word {nw:#x}), the depot holds {d1} of {w & 0x1FF:#x} (was {depot0})')
            marks = [(u, k, x) for u in range(60) for k, x in enumerate(self.items(u)) if x & MARK]
            self.check(not marks, f'{tag}: no item word of any record carries the mark {marks}')
        else:
            self.check(nw == w and d1 == depot0, f'{tag}: No: the weapon kept (word {nw:#x}), the depot still {d1}')

    def case_probe(self, a, lead):
        """the field menu's icons, each opened (pictures only): which one is Items (use, give, equip, drop)"""
        t = self.from_temper(a)
        if not t: return
        h = self.h
        self.pump(lambda: NV.is_idle(h), 900, 'idle')
        self.tap('DOWN', 30); self.tap('DOWN', 30); self.run(30)
        for d in ('UP', 'LEFT', 'RIGHT'):
            self.tap(self.talk, 40); self.run(40)
            self.tap(d, 25); self.shot(f'probe_{d}_cursor')
            self.tap(self.talk, 60); self.run(60); self.shot(f'probe_{d}_opened')
            for _ in range(6):
                self.tap(self.back, 25)
            self.run(30)

    def case_give(self, a, lead):
        """the field menu's Item icon (right), its Give: the leader's worn tempered weapon given to another member: the word (bit 12) kept"""
        t = self.from_temper(a)
        if not t: return
        h, who, w = self.h, t['who'], t['word']
        self.pump(lambda: NV.is_idle(h), 900, 'idle')
        # SYNTHETIC: the Item menu's Give lists the bag only, so the tempered weapon is taken off (as Equip would: the whole word moves) into the first bag slot
        bag = self.items(who)
        self.say(f'before: items of {who} {[hex(x) for x in bag]}; free bag slots by member: ' + ', '.join(f'{u}:{sum(1 for x in self.items(u)[2:] if not x)}' for u in self.members_from_force()))
        self.set_item(who, 2, w); self.set_item(who, 0, 0)
        self.say(f'SYNTHETIC: member {who}: worn slot emptied, the tempered word {w:#x} in bag slot 0 (it replaced {bag[2]:#x}, which is not part of the test)')
        h.run(1)
        self.tap('DOWN', 30); self.tap('DOWN', 30); self.run(30)
        self.tap(self.talk, 40); self.run(40)
        self.tap('RIGHT', 25); self.tap(self.talk, 60); self.run(60); self.shot('give_item_menu')
        steps = a.steps.split(',') if a.steps else []
        TT, OO = [], []
        for k, st in enumerate(steps):
            self.step(st)
            self.say(f'  step {k} {st}: items of {who} {[hex(x) for x in self.items(who)]}; all marks {[(u, kk, hex(x)) for u in range(60) for kk, x in enumerate(self.items(u)) if x & MARK]}')
            if self.items(who)[2] == w:                                       # (until it is given: then the screens show it no more)
                T, O, _ = self.screen(f'give_step{k:02d}_{st}', w)
                TT += T; OO += O
            else: self.shot(f'give_step{k:02d}_{st}')
        self.verdict('give: the field Item menu\'s Give (X021\'s four icons, the Give panel)', TT, OO, w, True)
        marks = [(u, kk, x) for u in range(60) for kk, x in enumerate(self.items(u)) if x & MARK]
        got = [(u, kk) for u, kk, x in marks if u != who and x == w]
        self.check(len(marks) == 1 and len(got) == 1, f'give: the tempered word {w:#x} is now in slot of member {got[0][0] if got else None}, slot {got[0][1] if got else None}; all marked words {[(u, kk, hex(x)) for u, kk, x in marks]} (the temper kept, one copy)')


    def step(self, st):
        """one --steps token: a direction tapped, A the talk button, B cancel, wN N frames; then 30 frames"""
        if st in ('UP', 'DOWN', 'LEFT', 'RIGHT'): self.tap(st, 25)
        elif st == 'A': self.tap(self.talk, 40)
        elif st == 'B': self.tap(self.back, 40)
        elif st.startswith('w'): self.run(int(st[1:]))
        self.run(30)

    def field_menu(self):
        """from the field (idle): turned away from whoever is in front, the field menu opened"""
        h = self.h
        self.pump(lambda: NV.is_idle(h), 900, 'idle')
        self.tap('DOWN', 30); self.tap('DOWN', 30); self.run(30)
        self.tap(self.talk, 40); self.run(40)

    def temper_picker(self, tag, who, w, tempered):
        """the smith's menu up: Temper (right), the member, X027's slot picker: its VDP1 check"""
        self.mod = X027
        self.run(40)
        self.tap('RIGHT', 12); self.tap(self.talk, 6)
        if not self.pump(self.member_list_up, 900, 'the member list'): return self.check(False, f'{tag}: no member list')
        self.pick_member(who)
        if not self.pump(self.slot_pick_up, 900, 'the slot picker'): return self.check(False, f'{tag}: no slot picker')
        self.run(40)
        T, O, _ = self.screen(f'{tag}_slot_picker', w)
        self.verdict(f'{tag}: X027\'s Temper slot picker', T, O, w, tempered)

    def case_smith(self, a, lead):
        """X027's Temper slot picker with the worn weapon untempered (menu.state: the smith's menu before the Temper, the control) and tempered (the
        smith talked to again after it: no scene change needed for his menu)"""
        t = self.from_temper(a)
        if not t: return
        h, who, w = self.h, t['who'], t['word']
        self.pump(lambda: NV.is_idle(h), 900, 'idle')
        h.write(B.BS_MENU + 0xF4, bytes(16)); h.write(B.BS_IN, bytes(4))
        if not NV.place(h, self.smith): return self.check(False, 'smith: the smith\'s place')
        self.run(2); self.tap(self.talk, 5)
        if self.advance(self.menu_up, 1500, 'the menu again') is None:
            if not self.talk_again() or self.advance(self.menu_up, 1500, 'the menu') is None: return self.check(False, 'smith: no menu again')
        self.temper_picker('smith_temper', who, w, True)
        h.load_state(open(src(a, 'menu.state'), 'rb').read()); self.run(10)
        self.temper_picker('smith_ctrl', who, w & 0x1FF, False)

    def case_party(self, a, lead):
        """the HQ's party screen (its menu's lower icon; X026's faces: each member's worn weapon and ring, x026_broken_mark) from OUT/hq.state"""
        f = src(a, 'hq.state')
        if not os.path.exists(f): return self.say('NOT REACHED party: no hq.state (the store case makes it)')
        t = json.load(open(src(a, 'temper.json')))
        h, w = self.h, t['word']
        h.load_state(open(f, 'rb').read()); self.run(10)
        self.mod = X026
        self.tap('DOWN', 12); self.tap(self.talk, 6)
        TT, OO = [], []
        for k in range(40):
            for _ in range(60):
                if NV.text_state(h) == 'wait': self.tap(self.talk, 4)
                else: self.run(1)
            T, O, _ = self.screen(f'party_{k:02d}', w, shot=False)
            if T:
                self.shot(f'party_{k:02d}')
                TT += T; OO += O
                break
        if not TT: self.shot('party_last')
        self.verdict('party: the HQ\'s party screen (X026)', TT, OO, w, True, optional=True)

    def case_equip(self, a, lead):
        """the field Item menu's Equip (--steps-equip from the Item menu): the worn tempered weapon in its icons (no move)"""
        t = self.from_temper(a)
        if not t: return
        w = t['word']
        self.field_menu()
        self.tap('RIGHT', 25); self.tap(self.talk, 60); self.run(60); self.shot('equip_item_menu')
        TT, OO = [], []
        for k, st in enumerate(a.steps_equip.split(',') if a.steps_equip else []):
            self.step(st)
            T, O, _ = self.screen(f'equip_step{k:02d}_{st}', w)
            TT += T; OO += O
        self.verdict('equip: the field Item menu\'s Equip', TT, OO, w, True, optional=True)

    def status_walk(self, tag, w, tempered):
        """the field menu's Member: X017's member list (down until w's icon is drawn), then the member's status pages (right, four): their VDP1
        checks; returns {screen: text colours}"""
        self.field_menu()
        self.tap('DOWN', 20); self.tap(self.talk, 60); self.run(90)           # its lower icon: Member
        cols = {}
        for k in range(12):
            T, O, c = self.screen(f'{tag}_member_list_{k}', w)
            if T: break
            self.tap('DOWN', 30)
        cols['member list'] = c
        self.verdict(f'{tag}: X017\'s member list', T, O, w, tempered)
        self.tap(self.talk, 60); self.run(90)
        TT, OO = [], []
        for k in range(4):
            T, O, c = self.screen(f'{tag}_status_page_{k}', w)
            TT += T; OO += O; cols[f'status page {k}'] = c
            self.tap('RIGHT', 40); self.run(20)
        self.verdict(f'{tag}: X017\'s status pages', TT, OO, w, tempered)
        return cols

    def case_status(self, a, lead):
        t = self.from_temper(a)
        if not t: return
        self.status_cols = {True: self.status_walk('status', t['word'], True)}
        self.say(f'status: attack in the record {self.attack(t["who"])} (Temper: {t["attack"]})')

    def case_status_ctrl(self, a, lead):
        """the same screens from menu.state (the worn weapon untempered): the control; the text colours compared screen by screen"""
        t = json.load(open(src(a, 'temper.json')))
        self.h.load_state(open(src(a, 'menu.state'), 'rb').read()); self.run(10)
        self.to_idle()
        c = self.status_walk('status_ctrl', t['word'] & 0x1FF, False)
        got = getattr(self, 'status_cols', {}).get(True)
        if got:
            for k in c:
                if k in got: self.colours_same(f'status: {k}', c[k], got[k])

    def depot_count(self, kind):
        """X002 export 74's table in the game state: the depot's count of kind (the function itself, through sh2emu on the state)"""
        from beetle import load
        f = os.path.join(os.environ.get('TMP', '.'), 'bst2_depot.state')
        open(f, 'wb').write(self.h.state_bytes())
        c = load(f); c = c[0] if isinstance(c, tuple) else c
        return c.call(0x0602A378, kind, 0)

    def case_store(self, a, lead):
        t = self.from_temper(a)
        if not t: return
        h, who, w = self.h, t['who'], t['word']
        self.who = who
        at = self.request(69, 0)
        self.say(f'SYNTHETIC: scene row 69 (X1BEERJI, the HQ) asked for from the tempered state (now {at})')
        self.settle(); self.shot('hq_room')
        self.check(h.r16(self.rec(who) + 44) == w, f'store: member {who} still wears {w:#x}')
        self.mod = X026
        if not self.find_menu([0x42, 0x43, 0x44, 0x45], 'HQ', 0x0607F200): return self.check(False, 'store: no HQ menu')
        self.shot('hq_menu')
        open(os.path.join(a.out, 'hq.state'), 'wb').write(h.state_bytes())
        depot0 = self.depot_count(w & 0x1FF)
        self.say(f'store: the depot holds {depot0} of {w & 0x1FF:#x}')
        self.deposit(False, 'store_no', who, w, depot0, icons=True)
        h.load_state(open(os.path.join(a.out, 'hq.state'), 'rb').read()); self.run(10)
        self.deposit(True, 'store_yes', who, w, depot0)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--case', default='temper,sell,store')
    ap.add_argument('--resume', help='an earlier OUT folder with menu.state, smith.json, temper.state, temper.json')
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    ap.add_argument('--steps', default=''); ap.add_argument('--gold', type=int, default=0); ap.add_argument('--scene', default='66:0')
    ap.add_argument('--steps-equip', default='', help='equip: the steps from the field Item menu (as --steps)')
    a = ap.parse_args()
    R = B2(a)
    h = R.h

    def done():
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
        h.close()
        return 1 if R.fails else 0
    cases = a.case.split(',')
    if 'temper' in cases:
        if not R.boot(None): R.fails += 1; return done()
        R.settle(); R.shot('loaded')
        at = R.request(66, 0)
        R.say(f'SYNTHETIC: scene row 66 (X1BEERIN: the smith and the weapon shop) asked for from the field (now {at})')
        R.settle(); R.shot('room')
        grp, lead, nib, lv, won = R.force()
        R.say(f'the force: group {grp}, leader {lead}; gold {R.gold()}')
        t = R.find_smith()
        if not t: R.check(False, 'no talk target opened the Blacksmith menu'); return done()
        R.shot('menu')
        open(os.path.join(a.out, 'menu.state'), 'wb').write(h.state_bytes())
        json.dump(t, open(os.path.join(a.out, 'smith.json'), 'w'))
        R.case_temper(a, lead)
        cases.remove('temper')
    else:
        h.load_state(open(os.path.join(a.resume, 'temper.state'), 'rb').read()); R.run(20)
        R.smith = json.load(open(os.path.join(a.resume, 'smith.json')))
        R.smith['cells'] = [tuple(c) for c in R.smith.get('cells', [])]
        R.buttons_known(); lead = R.force()[1]
        R.say(f'resumed from {a.resume}')
    for c in cases:
        R.say(f'--- case {c}')
        getattr(R, 'case_' + c)(a, lead)
    return done()


if __name__ == '__main__':
    sys.exit(main())
