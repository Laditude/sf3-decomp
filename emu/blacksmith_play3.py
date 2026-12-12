"""The Blacksmith mod's Gamble in real play (fu5, 8 Dec 2026; the owner's spec: behind the counter a random mithril item for 9,500, always from behind,
at the Haggle's rate from the front, once a visit), on the owner's S3 chapter 4 save (emu/blacksmith_play.py's boot; a SYNTHETIC scene request of row 66,
X1BEERIN, whose smith stands at (848, 240) facing 0: x1beerin.c bin_blacksmith_talk).

    python -I emu/blacksmith_play3.py IMAGE.cue OUT --bram SAVES.bin --file NAME [--case spots,back_yes,back_no,again,ch6]

The smith is found as in blacksmith_play (the talk target whose talk opens the menu, from the front). Then
spots     for each of the four facings, npc_visit.spot for the smith's event cell: can the leader STAND there (X008's walk test, the room's own terrain)
          and talk to the cell from that facing: the measurement behind "can the player walk round the back" (the owner's BS1)
back_yes  the leader placed behind the smith (the facing the smith's placed angle 0): the greeting, the offer (shared lines 0x822, 0x823), Yes: the gold
          taken 9,500, an item of the block's pool (rows of Large / Small Mithril on this save: flag 0x3E6 clear) handed to a member, flag 0x2D8 set
back_no   the same, No: the gold unchanged, nothing ordered, flag 0x2D8 set
again     after back_yes' offer, the smith talked to again from behind: no second offer (once a visit): the menu opens as from the front
ch6       SYNTHETIC: flag 0x3E6 (battle 322 won: X007's 0x380 + the battle id, 322 - 220 = 102) set by hand: the pool is Orichalcum / Dark Matter
Exit 1 when a check fails."""
import os, sys, struct, argparse, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import blacksmith_play as B                                # noqa: E402
import blacksmith_play2 as B2m                             # noqa: E402
import npc_visit as NV                                     # noqa: E402

VISIT, CH6 = 0x2D8, 0x3E6
PRICE = 9500


class B3(B2m.B2):
    mod = B2m.X027

    def flag(self, f):
        return bool(self.h.read(B.FLAGS + ((f & 0xFFF) >> 3), 1)[0] & (1 << (f & 7)))

    def set_flag(self, f, on=True):
        a = B.FLAGS + ((f & 0xFFF) >> 3)
        v = self.h.read(a, 1)[0]
        self.h.write(a, bytes([(v | (1 << (f & 7))) if on else (v & ~(1 << (f & 7)) & 0xFF)]))

    def pool(self, mats):
        return sorted({w for m, t, ws, pr in self.table() if m in mats for w, _ in ws})

    def all_items(self):
        return {u: [x & 0x1FF for x in self.items(u)] for u in range(60)}

    def spot_for(self, facing):
        """the standing spot for the smith's cell at that facing (npc_visit's rules: standable, nobody nearer), or None"""
        t = dict(self.smith)
        t['who'] = 0x0800 | (t['who'] & 0x00FF) | (facing & 0xF000)
        r = NV.Room(self.h)
        return t, NV.spot(self.h, t, r, {})

    def stand(self, facing, tag):
        """the leader put at the spot for that facing (the game's own placement rules); False when the cell can't be talked to from there"""
        t, s = self.spot_for(facing)
        if s is None:
            self.say(f'  [{tag}] no standing spot for facing {facing:#06x}')
            return False
        NV.place(self.h, t)
        self.say(f'  [{tag}] the leader placed at ({s[0]}, {s[1]}) facing {s[2]:#06x}')
        return True

    def offer_up(self):
        return self.flag(VISIT) and (self.question_up() or NV.text_state(self.h) in ('typing', 'wait'))

    def talk_from(self, facing, tag):
        """the leader behind (or in front of) the smith and the talk button: True when the Gamble's flag came up (the offer begins)"""
        self.set_flag(VISIT, False)
        if not self.stand(facing, tag): return False
        self.run(2); self.tap(self.talk, 5)
        return self.pump(lambda: self.flag(VISIT), 1500, 'the offer') is not None

    # ---- cases ----------------------------------------------------------------------------------------------------
    def case_spots(self, a, lead):
        for ang in (0x0000, 0x4000, 0x8000, 0xC000):
            t, s = self.spot_for(ang)
            self.say(f'spots: facing {ang:#06x}: ' + (f'the leader can stand at ({s[0]}, {s[1]}) and talk to the cell' if s else 'no spot (not standable, or another target nearer)'))

    def accept(self, yes, tag):
        """the offer's two text pages, the gold window, the question answered; returns when the answer is in"""
        g0 = self.gold()
        self.pump(lambda: self.question_up(), 900, 'the question', yes=False)
        self.run(20); self.shot(tag + '_question')
        self.tap(self.talk if yes else self.back, 8)
        return g0

    def case_back_yes(self, a, lead):
        h = self.h
        pool = self.pool({286, 103} if self.flag(CH6) else {101, 102})
        before = self.all_items()
        g0 = self.gold()
        self.say(f'back_yes: battle 322 {"won" if self.flag(CH6) else "not won"} in this save (flag {CH6:#x}): the block is {"Orichalcum / Dark Matter" if self.flag(CH6) else "Large / Small Mithril"} ({len(pool)} weapons)')
        if not self.talk_from(0x0000, 'back'):
            return self.check(False, 'back_yes: the offer did not come from behind (no spot, or the smith did not start the Gamble)')
        self.check(self.flag(VISIT), f'back_yes: flag {VISIT:#x} set by the offer')
        self.pump(lambda: self.question_up(), 1500, 'the question')
        self.run(20); self.shot('back_question')
        self.tap(self.talk, 8)                                              # Yes
        self.pump(lambda: self.gold() != g0, 1200, 'the payment', yes=True)
        self.run(10)
        self.gold_check(g0, PRICE, 'back_yes: the Gamble price')
        order = self.order_bytes()
        self.check(order in pool, f'back_yes: the order {order:#x} is a weapon of the block\'s rows ({len(pool)} of them)')
        if not self.pump(self.member_list_up, 900, 'the delivery list', yes=False, wait_tap=False):
            return self.check(False, 'back_yes: no delivery member list')
        first = next((u for u in self.members() if self.items(u)[5] == 0), self.members()[0])
        self.pick_member(first)
        self.pump(lambda: NV.is_idle(h) and self.order_bytes() == 0, 2400, 'the talk over', yes=True)
        self.run(30); self.shot('back_delivered')
        after = self.all_items()
        got = [u for u in after if after[u].count(order) == before[u].count(order) + 1]
        self.check(got == [first], f'back_yes: item {order:#x} went to member(s) {got} (wanted {first}); its items {[hex(x) for x in self.items(first)]}')
        self.check(self.order_bytes() == 0, f'back_yes: the order cleared ({self.order_bytes():#x})')
        open(os.path.join(a.out, 'after_offer.state'), 'wb').write(h.state_bytes())

    def case_back_no(self, a, lead):
        g0, o0 = self.gold(), self.order_bytes()
        if not self.talk_from(0x0000, 'back'):
            return self.check(False, 'back_no: the offer did not come from behind')
        self.pump(lambda: self.question_up(), 1500, 'the question')
        self.run(20); self.shot('back_no_question')
        self.tap(self.back, 8)                                              # No
        self.pump(lambda: NV.is_idle(self.h), 1500, 'the talk over')
        self.run(30)
        self.check(self.gold() == g0 and self.order_bytes() == o0, f'back_no: nothing paid or ordered (gold {self.gold()}, order {self.order_bytes():#x})')
        self.check(self.flag(VISIT), f'back_no: flag {VISIT:#x} stays set (no second offer in this visit)')

    def case_again(self, a, lead):
        """after an offer (flag set) the smith from behind is the plain smith: the menu"""
        self.set_flag(VISIT, True)
        if not self.stand(0x0000, 'back'): return self.check(False, 'again: no spot behind')
        self.h.write(B.BS_MENU + 0xF4, bytes(16)); self.h.write(B.BS_IN, bytes(4))
        self.run(2); self.tap(self.talk, 5)
        up = self.pump(self.menu_up, 1800, 'the menu')
        self.check(up is not None and self.flag(VISIT), 'again: flag set, so from behind the smith opens its menu (no second Gamble offer)')

    def case_ch6(self, a, lead):
        self.set_flag(CH6, True)
        self.say(f'SYNTHETIC: flag {CH6:#x} (battle 322 won) set by hand: chapter 6 on')
        pool = self.pool({286, 103})
        g0 = self.gold()
        before = self.all_items()
        if not self.talk_from(0x0000, 'back'):
            return self.check(False, 'ch6: the offer did not come from behind')
        self.pump(lambda: self.question_up(), 1500, 'the question')
        self.run(20); self.tap(self.talk, 8)
        self.pump(lambda: self.gold() != g0, 1200, 'the payment', yes=True)
        order = self.order_bytes()
        self.check(order in pool, f'ch6: the order {order:#x} is a weapon of Orichalcum / Dark Matter ({len(pool)} of them: {", ".join(f"{w:#x}" for w in pool)})')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--bram', required=True); ap.add_argument('--file', required=True)
    ap.add_argument('--case', default='spots,back_yes,back_no,again,ch6')
    ap.add_argument('--frames', type=int, default=40000); ap.add_argument('--cart', default='none', choices=('none', '4mb'))
    ap.add_argument('--scene', default='66:0'); ap.add_argument('--gold', type=int, default=0)
    ap.add_argument('--steps', default=''); ap.add_argument('--resume', default='')
    a = ap.parse_args()
    R = B3(a)
    h = R.h

    def done():
        open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(R.lines) + '\n')
        h.close()
        return 1 if R.fails else 0
    if not R.boot(None): R.fails += 1; return done()
    R.settle(); R.shot('loaded')
    row, _, entry = a.scene.partition(':')
    at = R.request(int(row, 0), int(entry or '0', 0))
    R.say(f'SYNTHETIC: scene row {row} (X1BEERIN: the smith) asked for from the field (now {at})')
    R.settle(); R.shot('room')
    grp, lead, nib, lv, won = R.force()
    R.say(f'the force: group {grp}, leader {lead}; gold {R.gold()}')
    t = R.find_smith()
    if not t: R.check(False, 'no talk target opened the Blacksmith menu'); return done()
    R.smith = t
    json.dump(t, open(os.path.join(a.out, 'smith.json'), 'w'))
    # the room again (a scene change: the menu's flags and windows cleared), the state the cases start from
    R.request(int(row, 0), int(entry or '0', 0)); R.settle()
    open(os.path.join(a.out, 'room2.state'), 'wb').write(h.state_bytes())
    for case in a.case.split(','):
        h.load_state(open(os.path.join(a.out, 'room2.state'), 'rb').read()); R.run(10)
        R.buttons_known()
        R.say(f'--- case {case}')
        getattr(R, 'case_' + case)(a, lead)
    return done()


if __name__ == '__main__':
    sys.exit(main())
