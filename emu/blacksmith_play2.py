"""The Blacksmith mod's round 92 additions in real play (bst2, 5 Dec 2026): a tempered weapon's sale price (BS11), the HQ depot's question (BS13 B) and
giving it to another member, on the owner's S3 chapter 4 save (emu/blacksmith_play.py's boot; SYNTHETIC scene requests of rows 66 and 69 as there).

    python -I emu/blacksmith_play2.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--case temper,sell,store,status]

temper  (the real Temper of blacksmith_play: the smith of X1BEERIN row 66, member's worn shop weapon) -> OUT/menu.state (untempered, the smith's menu)
        and OUT/temper.state / temper.json
sell    X1BEERIN's weapon shop (actor 86): the worn weapon sold untempered (the control, from menu.state) and tempered (temper.state): the gold taken
        in each against the standard price (3/4 of the item row's price) and 1.5 times it
store   the HQ (row 69, X1BEERJI, SYNTHETIC request from the tempered state): the depot's Deposit with the tempered weapon: the question; No keeps
        it (word, depot count unchanged), Yes stores it as its kind (the member's slot empty, the depot holds one more, no marked word anywhere)
Exit 1 when a check fails."""
import os, sys, struct, argparse, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import blacksmith_play as B                                # noqa: E402
import npc_visit as NV                                     # noqa: E402

MARK = 0x1000
# X023 (the shop): the member list, the slot picker's windows, the members listed, the icon menu's record
X023 = dict(LIST=0x0607D934, PICK=0x0607D940, MEMBERS=0x0607F200, COUNT=0x0607F27A)
X026 = dict(LIST=0x0607DC54, PICK=0x0607DC60, MEMBERS=0x0607F580, COUNT=0x0607F61C)
MENU_REC = 0x0607E3C0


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
        self.run(40); self.shot(f'{shot_tag}_slot_price')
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
        g1 = self.sell('sell untempered (control)', os.path.join(d, 'menu.state'), kind, std, 'sell_ctrl')
        g2 = self.sell('sell tempered', os.path.join(d, 'temper.state'), w, std * 3 // 2, 'sell_temper')
        if g1 and g2: self.say(f'sell: tempered paid {g2} = {g2 / g1:.3f} x the standard {g1}')

    def deposit(self, yes, tag, who, w, depot0):
        h = self.h
        self.tap('LEFT', 12); self.tap(self.talk, 6)                      # Deposit (left)
        if not self.pump(self.list_up, 1200, 'the member list'): return self.check(False, f'{tag}: no member list')
        self.pick_member(who)
        if not self.pump(self.pick_up, 900, 'the slot picker'): return self.check(False, f'{tag}: no slot picker')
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
        for k, st in enumerate(steps):
            if st in ('UP', 'DOWN', 'LEFT', 'RIGHT'): self.tap(st, 25)
            elif st == 'A': self.tap(self.talk, 40)
            elif st == 'B': self.tap(self.back, 40)
            elif st.startswith('w'): self.run(int(st[1:]))
            self.run(30); self.shot(f'give_step{k:02d}_{st}')
            self.say(f'  step {k} {st}: items of {who} {[hex(x) for x in self.items(who)]}; all marks {[(u, kk, hex(x)) for u in range(60) for kk, x in enumerate(self.items(u)) if x & MARK]}')
        marks = [(u, kk, x) for u in range(60) for kk, x in enumerate(self.items(u)) if x & MARK]
        got = [(u, kk) for u, kk, x in marks if u != who and x == w]
        self.check(len(marks) == 1 and len(got) == 1, f'give: the tempered word {w:#x} is now in slot of member {got[0][0] if got else None}, slot {got[0][1] if got else None}; all marked words {[(u, kk, hex(x)) for u, kk, x in marks]} (the temper kept, one copy)')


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
        self.deposit(False, 'store_no', who, w, depot0)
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
        R.buttons_known(); lead = R.force()[1]
        R.say(f'resumed from {a.resume}')
    for c in cases:
        R.say(f'--- case {c}')
        getattr(R, 'case_' + c)(a, lead)
    return done()


if __name__ == '__main__':
    sys.exit(main())
