"""Sell from HQ storage (OPT_HQ_SELL, X026 x026_depot_pick / x026_withdraw; hqx1, 6 Dec 2026) in real play: the owner's save continued on an
image built with the item (emu/blacksmith_play.py's boot: the save is the only file in the internal backup RAM), the HQ scene asked for from
the save's field (SYNTHETIC: a scene request, row 69 X1BEERJI by default, as blacksmith_play2.py's store case), the HQ's person talked to,
the menu's Take (the depot's withdraw), and in its item list:

  1. X on the first item worth something: the question (pictures), No: gold, the depot's count and the deals unchanged, the list back;
  2. X on it again, Yes: one copy gone from the depot, the gold + the shop's price (3/4 of item row +0, rounded down: the image has no
     Items retain value), a rare item (row +3 bit 4) one more in the deals, the effect 0x276 queued (1ST's effect queue 0x060238A0, write
     index 0x0602387C, read as the game writes it), the list back;
  3. X on an item worth nothing (a price of 0): the depot's own, else one a listed member carries, put in first by a real Deposit
     (back to the HQ menu, Deposit, the member, the slot; then Take again): the refusal line (picture), nothing changed.

Every result is read from RAM (the counts through X002's exports 74 and 51 run in sh2emu on a copy of the state), the pictures show the
lines. The depot must hold something: an empty one is filled first by a real Deposit of the first bag item of the first member that
has one (said).

    python -I emu/hq_sell_play.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--scene ROW] [--frames N]
Exit 1 when a check fails."""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import blacksmith_play2 as BP2                             # noqa: E402
import npc_visit as NV                                     # noqa: E402

HQ_REC = 0x0607F200                                        # X026's HQ menu record (X021 export 17), labels at +0xF4
WIN_A, WIN_DC68, LIST_CURSOR = 0x0607DC48, 0x0607DC68, 0x0607DC6C
DEPOT_KINDS = 0x0607F750
ITEMS = 0x0602D54C
EFFECT_Q, EFFECT_W = 0x060238A0, 0x0602387C
SALE_SOUND = 0x276


class H(BP2.B2):
    def picker_up(self): return self.h.r32(WIN_DC68) != 0
    def row(self, k): return self.h.read(ITEMS + 24 * k, 24)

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

    def to_picker(self, tag):
        """from the HQ menu: Take (the right icon), the depot's item list"""
        self.tap('RIGHT', 12); self.tap(self.talk, 6)
        f = self.pump(self.picker_up, 1500, f'{tag}: the item list')
        self.run(30)
        return f is not None

    def deposit_first(self):
        """a real Deposit (the left icon): the first member with a bag item, its first bag item"""
        h = self.h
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

    def hq_menu_up(self): return [self.h.r32(HQ_REC + 0xF4 + 4 * k) for k in range(4)] == [0x42, 0x43, 0x44, 0x45]

    def back_to_menu(self, tag):
        """cancel tapped until the HQ menu is made again (its label words, cleared first, written back)"""
        self.h.write(HQ_REC + 0xF4, bytes(16))
        for _ in range(8):
            self.tap(self.back, 10)
            if self.pump(self.hq_menu_up, 120, f'{tag}: the HQ menu', wait_tap=False) is not None:
                self.run(40)
                return True
        return False

    def deposit_zero(self):
        """from the item list: back to the HQ menu, a real Deposit of an item worth nothing that a listed member carries (not the
        key items 0x100 / 0x12A, not broken, not cursed or locked in the hands: what the deposit refuses), back to the menu and Take"""
        h = self.h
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
        self.check(d == 1 and not self.items(who)[slot], f'real Deposit: member {who}\'s slot {slot} item {kind:#x} (worth nothing) is in the depot ({d})')
        if not self.back_to_menu('after the deposit'): return self.check(False, 'no HQ menu after the deposit')
        if not self.to_picker('Take, for the refusal'): return self.check(False, 'no item list for the refusal')
        self.zero_kind = kind
        return True

    def x_on(self, idx, tag):
        """the cursor moved idx places (right for more, on to the next page; left for fewer, back to the page before), X pressed"""
        for _ in range(abs(idx)): self.tap('RIGHT' if idx > 0 else 'LEFT', 10)
        self.run(20); self.shot(f'{tag}_cursor')
        self.tap('Y', 6)                                    # the RetroPad's Y is the Saturn's X

    def case_sell(self, a):
        h = self.h
        self.buttons_known()
        at = self.request(a.scene, 0)
        self.say(f'SYNTHETIC: scene row {a.scene} (the HQ) asked for from the save\'s field (now {at})')
        self.settle(); self.shot('hq_room')
        if not self.find_menu([0x42, 0x43, 0x44, 0x45], 'HQ', HQ_REC): return self.check(False, 'no HQ menu')
        self.shot('hq_menu')
        if not self.to_picker('first look'):
            self.say('no item list: the depot may be empty')
            self.to_idle()
            if not self.find_menu([0x42, 0x43, 0x44, 0x45], 'HQ', HQ_REC): return self.check(False, 'no HQ menu (2)')
            if not self.deposit_first(): return self.check(False, 'the depot is empty and no member has a bag item to deposit')
            self.settle(600)
            if not self.find_menu([0x42, 0x43, 0x44, 0x45], 'HQ', HQ_REC): return self.check(False, 'no HQ menu (3)')
            if not self.to_picker('after the deposit'): return self.check(False, 'no item list after the deposit')
        open(os.path.join(a.out, 'picker.state'), 'wb').write(h.state_bytes())
        ks = self.kinds()
        price = {k: struct.unpack_from('>H', self.row(k), 0)[0] for k in ks}
        rare = {k: bool(self.row(k)[3] & 0x10) for k in ks}
        self.say(f'the depot: {len(ks)} kinds, ' + ', '.join(f'{k:#x} ({price[k]})' for k in ks))
        self.shot('picker')
        sel = next((i for i, k in enumerate(ks) if price[k]), None)
        zero = next((i for i, k in enumerate(ks) if not price[k]), None)
        if sel is None: return self.check(False, 'no item worth something in the depot')
        k = ks[sel]
        expect = price[k] * 3 // 4
        c0 = self.counts([k])[k]
        g0 = self.gold()
        self.say(f'the item: {k:#x} (list place {sel}), price {price[k]}, a shop pays 3/4 = {expect}; rare {rare[k]}; depot {c0[0]}, deals {c0[1]}; gold {g0}')

        # 1. X, the question, No
        self.x_on(sel, 'no')
        q = self.pump(self.question_up, 900, 'the question')
        self.check(q is not None, 'X on the item asks the question')
        self.run(20); self.shot('no_question'); self.run(120); self.shot('no_question_late')
        self.tap(self.back, 8)                              # No (cancel)
        back = self.pump(self.picker_up, 900, 'the list after No')
        self.run(30); self.shot('no_after')
        c1 = self.counts([k])[k]
        self.check(back is not None, 'No: the item list is back')
        self.check(self.gold() == g0 and c1 == c0, f'No: gold {self.gold()} (was {g0}), depot {c1[0]} (was {c0[0]}), deals {c1[1]} (was {c0[1]}): nothing changed')

        # 2. X again (the cursor stayed on the item), Yes
        self.x_on(0, 'yes')
        q = self.pump(self.question_up, 900, 'the question (2)')
        self.check(q is not None, 'X again: the question')
        self.run(20); self.shot('yes_question')
        fx = self.effects_during(900, lambda: self.gold() != g0, self.talk, 3)     # Yes: the tap (3 frames held), until paid
        fx += self.effects_during(60, lambda: False)
        back = self.pump(self.picker_up, 900, 'the list after Yes')
        self.run(30); self.shot('yes_after')
        c2 = self.counts([k])[k]
        g2 = self.gold()
        self.check(g2 == g0, f'Yes: the gold is not paid in the HQ ({g0} -> {g2})')
        self.check(self.pending() == expect, f'Yes: the pending total (flag bytes 0x3D / 0x3F) is {self.pending()}, expected {expect}')
        self.sold = expect
        self.check(c2[0] == c0[0] - 1, f'Yes: the depot holds {c2[0]} of {k:#x} (was {c0[0]})')
        self.check(c2[1] == c0[1] + (1 if rare[k] else 0), f'Yes: the deals hold {c2[1]} (was {c0[1]}; rare {rare[k]})')
        self.check(SALE_SOUND in fx, f'Yes: the effects queued {[hex(x) for x in fx]} include the sale sound {SALE_SOUND:#x}')
        self.check(back is not None or c2[0] == 0 and len(ks) == 1, 'Yes: the item list is back (or the depot is empty)')
        open(os.path.join(a.out, 'sold.state'), 'wb').write(h.state_bytes())

        # 3. an item worth nothing: the depot's own, else one a member carries put in first by a real Deposit
        if zero is None:
            if not self.deposit_zero(): return
            z, cur = self.zero_kind, 0
        else:
            z = ks[zero]
            cur = None
        ks2 = self.kinds()
        if z not in ks2: return self.check(False, f'the item worth nothing {z:#x} is not in the list')
        zi = ks2.index(z)
        if cur is None: cur = ks2.index(k) if k in ks2 else min(sel, len(ks2) - 1)
        z0 = self.counts([z])[z]
        g3 = self.gold()
        self.say(f'the item worth nothing: {z:#x} (list place {zi}), depot {z0[0]}')
        self.x_on(zi - cur, 'zero')
        f = self.pump(lambda: NV.text_state(h) == 'wait', 900, 'the refusal', wait_tap=False)
        self.run(10); self.shot('zero_refusal')
        self.check(f is not None, 'X on an item worth nothing: a line waits for a button')
        self.check(self.question_up() is False, 'no question for an item worth nothing')
        self.tap(self.talk, 8)
        back = self.pump(self.picker_up, 900, 'the list after the refusal')
        self.run(30); self.shot('zero_after')
        z1 = self.counts([z])[z]
        self.check(back is not None and z1 == z0 and self.gold() == g3, f'refused: the list back, depot {z1[0]} (was {z0[0]}), gold {self.gold()} (was {g3})')
        self.leave(a, k, ks2, g0)

    def pending(self):
        return self.h.read(0x06030FA0 + 0x3D, 1)[0] | self.h.read(0x06030FA0 + 0x3F, 1)[0] << 8

    def save_test(self, tag):
        """x002_save (export 30) run in sh2emu on a copy of the state: the pending bytes are in the save's flag block (+0x1AC)"""
        from beetle import load
        f = os.path.join(self.a.out, 'save.state')
        open(f, 'wb').write(self.h.state_bytes())
        c = load(f); c = c[0] if isinstance(c, tuple) else c
        buf = 0x00240000
        c.call(0x0602B304, buf)
        raw = c.read(buf + 0x1AC + 0x3D, 1)[0] | c.read(buf + 0x1AC + 0x3F, 1)[0] << 8
        self.check(raw == self.pending(), f'{tag}: a save made now holds the pending total {raw} (the game's {self.pending()})')

    def leave(self, a, k, ks2, g0):
        """a second sale, then the HQ left (SYNTHETIC: the scene asked for again by a request, the loop's scene change is the same as the
        exit's): the gold unchanged on the black screen's window, a button, the gold raised by both prices, the total 0"""
        h = self.h
        ks3 = self.kinds()
        j = next((i for i, x in enumerate(ks3) if struct.unpack_from('>H', self.row(x), 0)[0] and x != k), None)
        if j is None: j = next((i for i, x in enumerate(ks3) if struct.unpack_from('>H', self.row(x), 0)[0]), None)
        if j is None: return self.check(False, 'no second item worth something to sell')
        k2 = ks3[j]
        e2 = struct.unpack_from('>H', self.row(k2), 0)[0] * 3 // 4
        cur = min(max(ks2.index(k) if k in ks2 else 0, 0), len(ks3) - 1)
        g1 = self.gold()
        self.x_on(j - cur, 'yes2')
        self.pump(self.question_up, 900, 'the question (3)')
        self.tap(self.talk, 3); self.run(200)
        self.check(self.gold() == g1 and self.pending() == self.sold + e2, f'second sale: gold {self.gold()} (was {g1}), pending {self.pending()} (expected {self.sold + e2})')
        self.save_test('in the HQ with the total pending')
        total = self.sold + e2
        self.back_to_menu('before leaving'); self.tap(self.back, 10); self.run(60)
        at = self.request(self.scene_back, 0)
        self.say(f'SYNTHETIC: the HQ left by a scene request to row {self.scene_back} (now {at})')
        self.run(240); self.shot('leave_window'); self.run(120); self.shot('leave_window_late')
        self.check(self.gold() == g1 and self.pending() == total, f'on the leave window the gold is still {self.gold()} (was {g1}), pending {self.pending()}')
        self.tap(self.talk, 6); self.run(300); self.shot('leave_after')
        self.check(self.gold() == min(999999, g1 + total) and self.pending() == 0,
                   f'after the button: gold {self.gold()} (expected {min(999999, g1 + total)}), pending {self.pending()}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--scene', type=int, default=69)
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    a = ap.parse_args()
    R = H(a)
    if not R.boot(None):
        R.fails += 1
    else:
        R.settle(); R.shot('loaded')
        R.say(f'gold {R.gold()}')
        R.case_sell(a)
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
    R.h.close()
    print('FAILS', R.fails)
    return 1 if R.fails else 0


if __name__ == '__main__':
    sys.exit(main())
