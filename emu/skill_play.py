"""Real play for the Skill Tree's points (st2, 6 Dec 2026; decomp/include/skill_state.h): the owner's real Scenario 3 battle save
(SFORCE33_03, scene 5, battle 82: an original file, written before the skill tree existed) loaded on an all-in-one Definitive image built
with the Skill Tree (build.py definitive --developer --enable skill-tree), then a battle played so that characters gain levels through
EXP. Checks, read from Beetle's save states (emu/beetle.py: the 4 MB cartridge's RAM is in the state, 0x22421000 = SKILL_STATE):

 1. the load: the old file has no skill block, so each force member's points are set by SK3's rule (level - 1 in the class, +9 after
    the first promotion, +19 after the second) from the record's level and class (tier: class > 71 two, > 31 one: x002_class_tier);
    members outside the force have none;
 2. a level gained through EXP (x031_exp_check / x033_exp_check, the game's own code) gives exactly 1 point: for every character, the
    points after minus the points before equals the levels gained, in every state saved after a level-up;
 3. the game is not stopped in its CPU exception handler at the end (the end state's master PC; skn1, 7 Dec 2026), and the battle's scene was left.
 --cart none is NOT a check of this image (skn1): a cartridge image is not a product without the cartridge (the builder refuses it on the
    no-cartridge target, round 93), and its Extended specials block reads as the empty A-bus (0xFF): a special's name mark (0x6800 + 0x339, the
    class special's high bits read as 3) becomes the message address 0x2241FFFF + 34 x 0x239 = 0x22424B91, odd: an ADDRESS ERROR in X003's
    word reader (vector 9, the handler loops at 0x06014224), a stall at scene 5 (ca3_skill_nc / _nc2). The run is refused unless --unsupported
    is given (then it may stop that way). The Skill Tree's own no-cartridge guard (skill_state.h CART_PRESENT) is proven in
    emu/skill_state_sh2test.py.
SYNTHETIC aids (labelled in the report): the force's AI flag (record +0x96) so both sides act without a player (as cart_play.py), and
every 30 frames the force's EXP (record +0x95) raised to 99 (never lowered) so that the next EXP gained is a level (the game's own level-up then runs).
The file, the battle, the EXP gained from the attacks and the level-ups are the game's.

    python -I emu/skill_play.py IMAGE.cue OUT [--cart 4mb|none] [--battle 9000]

Writes OUT/report.txt, OUT/before.state, OUT/after_<n>.state, OUT/end.state. Exit 0 when every check passed."""
import os, sys, argparse, struct
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
import libretro_host as LH
import options_play as O
import cart_play as CP
import beetle

SK = 0x22421000
SS_EXT = 0x2243F800                                     # cart_map.h CART_SS_EXT_ADDR
FLAGS = 0x06030FA0
CHARS = CP.CHARS


def tier_of(cls):
    return 2 if cls > 71 else 1 if cls > 31 else 0


def force_members(h):
    out = []
    for c in range(60):
        f = h.read(FLAGS + (c >> 1), 1)[0]
        if (f >> 4 if c & 1 else f & 15): out.append(c)
    return out


def levels(h):
    return [h.read(CHARS + 0xB0 * c + 19, 1)[0] for c in range(60)], [h.read(CHARS + 0xB0 * c + 0x78, 1)[0] for c in range(60)]


def cart_state(path):
    c, _ = beetle.load(path)
    raw = c.read_bytes(SK, 544)
    return raw[:4], [(raw[4 + 9 * i:4 + 9 * i + 7], raw[4 + 9 * i + 7], raw[4 + 9 * i + 8]) for i in range(60)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--cart', default='4mb', choices=('4mb', 'none'))
    ap.add_argument('--battle', type=int, default=9000)
    ap.add_argument('--ss-ext', action='store_true', help='the image has Spell Slots with the code block: its record extension is on the cartridge (SS_EXT_ADDR 0x2243F800): 360 zero bytes at the load and after the battle (cleared at the boot, written only by x002_recompute for a spell that is there)')
    ap.add_argument('--frames', type=int, default=30000)
    ap.add_argument('--trace', action='store_true', help='log the acting unit, its EXP gain and EXP byte whenever they change (diagnosis, exp1)')
    ap.add_argument('--aid-until', type=int, default=None, help='stop the EXP aid after this battle frame (diagnosis, exp1)')
    ap.add_argument('--unsupported', action='store_true', help='run --cart none anyway (a cartridge image without the cartridge: see 3 above)')
    a = ap.parse_args()
    if a.cart == 'none' and not a.unsupported:
        sys.exit('skill_play: --cart none is refused: a cartridge image is not a product without the cartridge (see the file\'s item 3; --unsupported runs it anyway)')
    a.image, a.out = os.path.abspath(a.image), os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    if a.cart == '4mb':
        _init = LH.Host.__init__

        def init(self, *args, **k):
            opts = dict(k.pop('options', None) or {})
            opts['beetle_saturn_cart'] = 'Extended RAM (4MB)'
            _init(self, *args, options=opts, **k)
        LH.Host.__init__ = init
    battle = CP.owner_file(CP.BATTLE)
    O.say(f'the owner\'s real save {CP.BATTLE} (scene {CP.scene_of(battle)}, an original S3 file: no skill block) on {os.path.basename(a.image)}, cartridge: {a.cart}')
    r = O.Run(a.image, [], a.out, 'p', CP.memory(battle))
    if CP.load(r, a, 'battle', battle) is None:
        return CP.finish(a)
    r.run(300)
    h = r.h
    lv0, cl0 = levels(h)
    force = force_members(h)
    O.say(f'the force at the load ({len(force)}): ' + ', '.join(f'{c}:L{lv0[c]}/tier{tier_of(cl0[c])}' for c in force))
    if a.cart == '4mb':
        before = os.path.join(a.out, 'before.state')
        h.save_state(before)
        head, st = cart_state(before)
        O.check(head == bytes([0x53, 0x4B, 1, 60]), f'the state\'s head on the cartridge: {head.hex()} (SK, version 1, 60)')
        bad = []
        for c in range(60):
            want = (lv0[c] - 1 + (9 if tier_of(cl0[c]) >= 1 else 0) + (10 if tier_of(cl0[c]) >= 2 else 0)) if c in force else 0
            if st[c][2] != want or bool(st[c][1] & 1) != (c in force): bad.append((c, st[c][2], want))
        O.check(not bad, 'SK3\'s rule at the load: each force member\'s points are level - 1 (+9 / +19 after a promotion), the others none'
                         + (f' (wrong: {bad[:6]})' if bad else f' ({sum(st[c][2] for c in force)} points in all, {len(force)} members)'))
        O.say('points at the load: ' + ', '.join(f'{c}:{st[c][2]}' for c in force))
        if a.ss_ext:
            c0, _ = beetle.load(before)
            e0 = c0.read_bytes(SS_EXT, 360)
            O.check(not any(e0), f'the Spell Slots extension on the cartridge ({SS_EXT:#x}, 360 bytes) at the load: {"zeros" if not any(e0) else e0.hex()}')
    # the battle: SYNTHETIC aids (the AI flag, EXP at 99)
    seen, combats, last, tr_last, tr_st, tr_one = {}, 0, None, None, None, None
    import hashlib
    for f in range(a.battle):
        if f % 30 == 0:
            CP.ai_force(h)
            if a.aid_until is None or f <= a.aid_until:
                for c in force:
                    # raised to 99, never lowered: an EXP over 99 is a gain waiting for the game's level-up check (exp1, 8 Dec: the aid wrote 99 over
                    # 126 eight frames before the check ran, so a level was lost or kept by where the 30-frame beat fell)
                    if h.read(CHARS + 0xB0 * c + 0x95, 1)[0] < 99: h.write(CHARS + 0xB0 * c + 0x95, bytes([99]))
        r.run(1, ('B',) if f % 20 in range(10, 13) else ())
        if a.trace:
            _t = [(h.read(CHARS + 0xB0 * c + 19, 1)[0], h.read(CHARS + 0xB0 * c + 0x95, 1)[0]) for c in (32,)]
            if _t != tr_one: O.say(f'trace1 f{f}: char 32 (level, EXP) {_t}, where {r.where()}'); tr_one = _t
        if f % 10 == 0:
            hsh = hashlib.sha1(h.read(CP.SCRIPT, 64)).hexdigest()
            if last is not None and hsh != last and any(h.read(CP.SCRIPT, 64)): combats += 1
            last = hsh
            if a.trace:
                att = struct.unpack('>I', h.read(0x06087E84, 4))[0]
                key = (att, struct.unpack('>h', h.read(0x06087E80, 2))[0], struct.unpack('>h', h.read(0x06087E8A, 2))[0])
                if key != tr_last:
                    tr_last = key
                    ex = h.read(CHARS + 0xB0 * att + 0x95, 1)[0] if att < 60 else None
                    O.say(f'trace f{f}: attacker {att} ACT_EXP {key[1]} spell {key[2]} (its EXP byte {ex}), where {r.where()}')
            if a.trace:
                st = [(h.read(CHARS + 0xB0 * c + 19, 1)[0], h.read(CHARS + 0xB0 * c + 0x95, 1)[0]) for c in force]
                if st != tr_st:
                    O.say(f'trace f{f}: (level, EXP) changed: ' + ', '.join(f'{c}:{x}' for c, x, y in zip(force, st, tr_st or st) if x != y or tr_st is None and c == 32))
                    tr_st = st
            lv, cl = levels(h)
            up = [c for c in range(60) if lv[c] > lv0[c] and c not in seen]
            for c in up:
                seen[c] = f
            if up and a.cart == '4mb' and len(seen) <= 3 and len(seen) - len(up) < 3:
                r.run(40)
                p = os.path.join(a.out, f'after_{len(seen)}.state')
                h.save_state(p)
                O.say(f'frame {f}: level gained by {up} (levels {[(c, lv0[c], lv[c]) for c in up]}); state {os.path.basename(p)}')
        if f % 3000 == 0: O.say(f'battle frame {f}: where {r.where()}, combat scripts {combats}, characters with a level gained {sorted(seen)}')
    r.shot('battle_end')
    O.check(combats > 0, f'combat scenes played ({combats} command scripts)')
    lv, cl = levels(h)
    gained = {c: lv[c] - lv0[c] for c in range(60) if lv[c] != lv0[c]}
    O.say(f'levels gained through EXP in {a.battle} frames (SYNTHETIC EXP aid): {gained}')
    O.check(len(gained) > 0, 'at least one character gained a level through the game\'s own EXP check')
    h.save_state(os.path.join(a.out, 'end.state'))
    pc = struct.unpack('<I', beetle.sections(os.path.join(a.out, 'end.state'))['SH2-M']['PC'][:4])[0]
    O.check(not 0x06014200 <= pc < 0x06014230, f'the game is not stopped in its CPU exception handler (master PC {pc:#x}; 0x06014200-0x0601422F is vector 9)')
    O.check(r.where() is not None and r.where()[1] != 5, f'the battle ended: the game left the battle\'s scene (where {r.where()})')
    if a.cart == '4mb':
        _, st0 = cart_state(os.path.join(a.out, 'before.state'))
        _, st1 = cart_state(os.path.join(a.out, 'end.state'))
        bad = [(c, gained.get(c, 0), st1[c][2] - st0[c][2]) for c in range(60) if st1[c][2] - st0[c][2] != gained.get(c, 0)]
        O.check(not bad, 'every level gained gave exactly 1 point: points after - before == levels gained for all 60 characters'
                         + (f' (wrong {bad[:6]}: character, levels, points)' if bad else f' ({sum(gained.values())} levels, {sum(st1[c][2] - st0[c][2] for c in range(60))} points)'))
        if a.ss_ext:
            c1, _ = beetle.load(os.path.join(a.out, 'end.state'))
            e1 = c1.read_bytes(SS_EXT, 360)
            O.check(not any(e1), f'the Spell Slots extension on the cartridge after the battle: {"zeros (no accessory spell exists in the data of S3)" if not any(e1) else e1.hex()}')
        steps = [st1[c][0] for c in range(60)]
        O.check(all(not any(s) for s in steps), 'no step bought (nothing can be bought before the tab)')
    return CP.finish(a)


if __name__ == '__main__':
    sys.exit(main())
