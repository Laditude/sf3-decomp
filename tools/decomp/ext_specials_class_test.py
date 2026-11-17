"""Phase 6 check of OPT_EXTENDED_SPECIALS (docs/EXTENDED_SPECIALS.md section 6): a character's class special past 255, in
sh2emu on the user's real S3 states with the built modules written in (X002, X003, X013, X031, X033).

    python -I tools/decomp/ext_specials_class_test.py DIR_ON DIR_OFF [--battle STATE] [--field STATE] [--real STATE ...]

DIR_ON / DIR_OFF: build_modules.py --pack outputs of X002 X003 X013 X031 X033, with and without --opt EXTENDED_SPECIALS.

1. PLANTED (SYNTHETIC data on a real state: no disc data gives a character a special past 255): Synbios (unit 0) is given
   Demon Call (0x101; the unified tables' own row: kinds 1, power 18-23) as the first special of his weapon's type: his
   class row's byte for that slot (X031's and X033's tables) is 0x01 and the specials block (tools/data/specials_block.py's
   bytes, with that character's bits) gives bits 8-9 = 1. Then, with the switch on:
   - learns it: his skill for the type at level 0 with 70 points; the weapon-skill level-up (X031 in battle, X033 in the
     field) writes the record's byte 0x01 and reports 0x101 (SKILL_UP[2], the "learnt" message's special);
   - lists it: x013_specials (X013 export 10: X017's class page lists what it returns) gives 0x101;
   - uses it in battle: with Synbios the attacker, x013_pick_special(1) makes 0x101 the critical's special
     (0x06087EB4), x013_special_side puts its slot's code (0x80) for side 0, x013_special_damage reads Demon Call's power
     (18-23 over 50 seeds);
   - survives a save and load: x002_save into a buffer, the character records and the block wiped (power off), the block
     back as the loader leaves it at boot, x002_load: the record's bytes are back and x013_specials gives 0x101 again.
   The same with the switch off gives the byte (0x01, Critical Hit's row: power 3-5), and with the switch on and the block
   cleared (data with no special past 255) the byte too.
2. REAL (nothing planted): on each --real state, for every character with a level and every monster on the field, kinds
   1, 2, 3: x013_specials of the switch-on modules (with the merged tables' block: no special past 255 for a character)
   equals the ORIGINAL X013's (the disc's modules); in battle states, x013_special_side's code for every special listed
   and for the defaults 1, 2, 15, attacker against the last unit; and for every character, a forced weapon-skill level-up
   of each of its skill entries below level 3 through X033 (points set at the step) writes the same record and reports
   the same result as the original X033 (the disc's).
Exits 1 on any difference.
"""
import os, sys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'sh2'),
                os.path.join(ROOT, 'tools', 'data')]
from beetle import load
from harness import COMMON_STUBS
import specials_block
from common import disc

STATES = 'E:/RetroArch-Win64/states/Beetle Saturn/GS-9203_V1.001.state'
BASES = {'X002': 0x0602A000, 'X003': 0x06036800, 'X013': 0x06080000, 'X031': 0x0604C800, 'X033': 0x06078000}
BLOCK = int(__import__('re').search(r'define SPEC_BLOCK_ADDR\s+(0x[0-9A-Fa-f]+)',
            open(os.path.join(ROOT, 'decomp', 'include', 'registry_specials.h')).read()).group(1), 16)   # registry_specials.h SPEC_BLOCK_ADDR
CHARS, MONS, REC = 0x06033BE0, 0x060312A0, 0xB0
SP = 0x060FF400
WEAPON_SLOT, WEAPON_SKILL = 0x0602A300, 0x0602A27C          # X002 exports 64, 53
SAVE, LOAD = 0x0602B304, 0x0602B374                          # X002 exports 30 (x002_save), 31 (x002_load)
SPECIALS, PICK, SIDE, DAMAGE = 0x060839D4, 0x06082710, 0x06083AAC, 0x060829F0
ACT_ATTACKER, ACT_TARGET, CRIT_SP, SIDE0_CODE, DEBUG_SP = 0x06087E84, 0x06087E98, 0x06087EB4, 0x06087F50, 0x06087F40
SKILL = {'X031': (0x0604D5D0, 0x0605243C, 0x0604D7F4), 'X033': (0x06078E0C, 0x0607DC78, 0x06079030)}  # fn, SKILL_UP, rows
STEPS = (70, 150, 250)
SEED = 0x060FFF3C                                            # 1ST's random seed
BUF = 0x07000000                                             # a save buffer (mapped here only)
LIST_AT = 0x060FE000                                         # x013_specials' out
DEMON_CALL = 0x101
# X017's class page (x017_page_class) and what it calls: its page clear and head, X003 exports 18 (a message at x, y),
# 19 (a number), 24 (the text style reset)
PAGE_CLASS, PAGE_CLEAR, PAGE_HEAD = 0x0608BDA0, 0x0608C9AC, 0x0608D324
TEXT_AT, NUMBER, STYLE_RESET = 0x060368D8, 0x060368E4, 0x06036920


class Machine:
    """a real state in sh2emu with modules written in; restore() puts back the state as loaded (and the modules)"""
    def __init__(self, state, mods):
        self.c, _ = load(state)
        self.c.stubs.update(COMMON_STUBS)
        self.c.map(BUF, 0x8000)
        self.c.max_steps = 5_000_000
        self.raw = {n: self.c.read_bytes(BASES[n], 0x400) for n in BASES}
        self.x012 = self.c.read_bytes(0x06070000, 0xA000)      # X012's place as the state holds it (X033 is written over it)
        for name, data in mods.items(): self.c.write_bytes(BASES[name], data)
        self.snap = [bytes(r.b) for r in self.c.regions]
        self.sparse = dict(self.c.sparse)

    def restore(self):
        for r, s in zip(self.c.regions, self.snap): r.b[:] = s
        self.c.sparse = dict(self.sparse)

    def resident(self, name, original):
        return self.raw[name][:0x200] == original[:0x200]

    def call(self, addr, *args):
        self.c.steps = 0
        return self.c.call(addr, *args, sp=SP) & 0xFFFFFFFF

    def s16(self, a):
        v = self.c.rw(a)
        return v - 0x10000 if v & 0x8000 else v

    def rec(self, unit):
        return CHARS + REC * unit if unit < 0x80 else MONS + REC * (unit - 0x80)

    def specials(self, unit, mask):
        n = self.call(SPECIALS, unit, mask, LIST_AT)
        return [self.c.rl(LIST_AT + 4 * i) for i in range(n)] if n < 15 else ['bad count', n]


def modules(d, names):
    return {n: open(os.path.join(d, n + '.BIN'), 'rb').read() for n in names}


def class_row(m, rows, unit, cls):
    a = rows
    while m.c.rb(a) != 0xFF:
        if m.c.rb(a) == unit and m.c.rb(a + 1) == cls: return a
        a += 123
    return None


def planted(dir_on, dir_off, battle, field):
    rows, chars, _ = specials_block.from_merged()
    bad, out = [], []

    def check(what, got, want):
        ok = got == want
        out.append(f'  {"ok " if ok else "BAD"} {what}: {got!r}' + ('' if ok else f', wanted {want!r}'))
        if not ok: bad.append(what)

    def plant(m, rows_at, blk):
        """Synbios's class special k of his weapon's type: the class row's byte 0x01, his skill at level 0 with its
        step's points, the slot not learnt; the block. Returns (record, type, k)"""
        r = m.rec(0)
        k = 3 * m.call(WEAPON_SLOT, 0)
        e = m.call(WEAPON_SKILL, 0)
        m.c.write_bytes(BLOCK, blk)
        m.c.wb(class_row(m, rows_at, 0, m.c.rb(r + 0x78)) + 78 + k, 0x01)
        m.c.wb(e + 1, 0); m.c.ww(e + 2, STEPS[0])
        m.c.wb(r + 0x38 + k, 0)
        return r, m.c.rb(e), k

    ids = list(chars.get(0, [0] * 12))
    for tag, d, blk_on in (('switch on', dir_on, True), ('switch off', dir_off, True), ('switch on, block cleared', dir_on, False)):
        out.append(f'{tag}:')
        expect = DEMON_CALL if tag == 'switch on' else 0x01
        m = Machine(battle, modules(d, ['X002', 'X003', 'X013', 'X031']))
        k0 = 3 * m.call(WEAPON_SLOT, 0)
        ids[k0] = DEMON_CALL
        blk, prob = specials_block.block_bytes(rows, {**chars, 0: ids})
        bad += prob
        if not blk_on: blk = bytes(len(blk))
        r, typ, k = plant(m, SKILL['X031'][2], blk)
        out.append(f'  Synbios: class {m.c.rb(r + 0x78):#x}, weapon type {typ}, special {k} (record +{0x38 + k:#x}); '
                   f'the block\'s bits for it {(blk[specials_block.CHAR_HI + k // 4] >> 2 * (k % 4)) & 3}')
        fn, up, _ = SKILL['X031']
        p = m.call(fn, 0, typ)
        check('learns (X031, battle): the record\'s byte', m.c.rb(r + 0x38 + k), 0x01)
        check('learns (X031, battle): the special reported (SKILL_UP[2])', (p == up, m.s16(up + 4)), (True, expect))
        w = [m.c.rb(r + 0xAE)] if m.c.rb(r + 0xAE) else []   # his weapon's own special (the recompute's), listed last
        check('lists it (x013_specials, kinds 3; the weapon\'s own special last)', m.specials(0, 3), [expect] + w)
        m.c.wb(r + 0xAE, 0)                           # no weapon special (the recompute set it): one candidate
        tgt = next(u for u in range(0x80, 0xBC) if m.c.rb(m.rec(u) + 0x99))   # a monster on the field
        m.c.wl(ACT_ATTACKER, 0); m.c.wl(ACT_TARGET, tgt)
        m.c.wb(DEBUG_SP, 0); m.c.wb(r + 0xA8, 0)
        m.call(PICK, 1)
        check('uses it in battle: the critical\'s special (0x06087EB4)', m.s16(CRIT_SP), expect)
        m.call(SIDE, 0, expect, 0)
        if expect == DEMON_CALL:
            check('uses it in battle: its slot\'s code for side 0 (0x06087F50)', m.s16(SIDE0_CODE), 0x80)
        else:                                           # 1 is the plain critical: no slot of its own, a default code
            check('uses it in battle: special 1 has no slot code (0x06087F50 not 0x80)', m.s16(SIDE0_CODE) != 0x80, True)
        dmg = set()
        for s in range(50):
            m.c.wl(SEED, 0x12345 + 7919 * s); m.c.ww(CRIT_SP, expect)
            v = m.call(DAMAGE, 0) & 0xFFFF
            dmg.add(v - 0x10000 if v & 0x8000 else v)
        lo, hi = (18, 23) if expect == DEMON_CALL else (3, 5)
        check(f'uses it in battle: its damage over 50 seeds within {lo}-{hi}', (min(dmg) >= lo, max(dmg) <= hi, len(dmg) > 1), (True, True, True))
        out.append(f'      (damages seen {sorted(dmg)})')
        before = m.c.read_bytes(r, REC)                 # save, power off, boot (the block as the loader leaves it), load
        m.c.write_bytes(BUF, bytes(0x6000))
        check('save (x002_save) returns 0', m.call(SAVE, BUF), 0)
        m.c.write_bytes(CHARS, bytes(60 * REC))
        m.c.write_bytes(BLOCK, bytes(len(blk)))
        m.c.write_bytes(BLOCK, blk)
        check('load (x002_load) returns 0', m.call(LOAD, BUF), 0)
        check('save and load: the record\'s bytes back', m.c.read_bytes(r, REC) == before, True)
        check('save and load: listed again (first)', m.specials(0, 3)[:1], [expect])
        m2 = Machine(field, modules(d, ['X002', 'X003', 'X013', 'X033']))   # X033, the field's twin
        r2, typ2, k2 = plant(m2, SKILL['X033'][2], blk)
        fn, up, _ = SKILL['X033']
        p = m2.call(fn, 0, typ2)
        check('learns (X033, field): the record\'s byte, the special reported', (m2.c.rb(r2 + 0x38 + k2), p == up, m2.s16(up + 4)),
              (0x01, True, expect))
        check('lists it (field; the weapon\'s own special last)', m2.specials(0, 3),
              [expect] + ([m2.c.rb(r2 + 0xAE)] if m2.c.rb(r2 + 0xAE) else []))
        # X017's class page (the disc's X017, resident in the field state), its drawing stubbed: the messages it shows
        shown = []
        for a in (PAGE_CLEAR, PAGE_HEAD, NUMBER, STYLE_RESET): m2.c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 0)
        m2.c.stubs[TEXT_AT] = lambda cpu: (shown.append(tuple(cpu.r[4:8])), cpu.r.__setitem__(0, 0))
        m2.call(PAGE_CLASS, 0, 0, 0)
        specs = [msg for msg, win, x, y in shown if x == 4 and y >= 113]      # the specials' rows: (4, 113 + 13 i)
        check('the class page lists it: message 0x71B + the full id (its name: phase 5)', specs[:1], [0x71B + expect])
    return bad, out


def real(dir_on, states):
    """the switch-on modules (with the merged tables' block) against the disc's original modules on real states"""
    d3 = disc('S3')
    orig = {n: d3.read(n + '.BIN') for n in list(BASES) + ['X012']}
    on = modules(dir_on, list(BASES))
    blk, prob = specials_block.block_bytes(*specials_block.from_merged()[:2])
    bad, out = list(prob), []
    for st in states:
        names = ('X002', 'X003', 'X013', 'X033')
        ma, mb = Machine(st, {n: orig[n] for n in names}), Machine(st, {n: on[n] for n in names})
        for m in (mb,):
            m.c.write_bytes(BLOCK, blk); m.snap = [bytes(r.b) for r in m.c.regions]
        x12, n12 = orig['X012'], min(len(orig['X012']), 0xA000) // 32   # X012 resident (90% of its 32-byte blocks as the
        battle = sum(ma.x012[32 * i:32 * i + 32] == x12[32 * i:32 * i + 32] for i in range(n12)) >= 0.9 * n12   # state holds them): x013_special_side's export 21
        n_lists = n_side = n_skill = 0
        units = [u for u in range(60) if ma.c.rb(ma.rec(u) + 0x13)] + [u for u in range(0x80, 0xBC) if ma.c.rb(ma.rec(u) + 0x99)]
        for u in units:
            for mask in (1, 2, 3):
                la, lb = ma.specials(u, mask), mb.specials(u, mask)
                n_lists += 1
                if la != lb: bad.append(f'{os.path.basename(st)} unit {u:#x} kinds {mask}: {la} / {lb}')
                if not battle: continue
                for sp in sorted(set(la) | {1, 2, 15}):
                    codes = []
                    for m in (ma, mb):
                        m.restore()
                        m.c.wl(ACT_ATTACKER, u); m.c.wl(ACT_TARGET, units[-1]); m.c.wb(DEBUG_SP, 0); m.c.ww(SIDE0_CODE, 0x7777)
                        m.call(SIDE, 0, sp, 0)
                        codes.append(m.c.rw(SIDE0_CODE))
                    n_side += 1
                    if codes[0] != codes[1]: bad.append(f'{os.path.basename(st)} unit {u:#x} special {sp:#x}: side code {codes}')
        for u in [u for u in range(60) if ma.c.rb(ma.rec(u) + 0x13)]:
            for q in range(4):
                res = []
                for m in (ma, mb):
                    m.restore()
                    r = m.rec(u)
                    typ, lvl = m.c.rb(r + 0x62 + 4 * q), m.c.rb(r + 0x63 + 4 * q)
                    if not typ or lvl >= 3: break
                    m.c.ww(r + 0x64 + 4 * q, STEPS[lvl])
                    p = m.call(SKILL['X033'][0], u, typ)
                    res.append((p == SKILL['X033'][1], m.c.read_bytes(SKILL['X033'][1], 6) if p else b'', m.c.read_bytes(r, REC)))
                if len(res) < 2: continue
                n_skill += 1
                if res[0] != res[1]: bad.append(f'{os.path.basename(st)} character {u} skill entry {q}: {res[0][:2]} / {res[1][:2]}')
        ma.restore(); mb.restore()
        out.append(f'{os.path.basename(st)}: {"X012 resident" if battle else "no X012 (no side codes)"}, {len(units)} units; {n_lists} lists, '
                   f'{n_side} side codes, {n_skill} weapon-skill level-ups compared')
    return bad, out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('dir_on'); ap.add_argument('dir_off')
    ap.add_argument('--battle', default=STATES + '4')
    ap.add_argument('--field', default=STATES + '11')
    ap.add_argument('--real', nargs='*', default=[STATES + s for s in ('4', '9', '15', '20', '11', '17', '22', '24')])
    a = ap.parse_args()
    print('1. PLANTED (SYNTHETIC data: Synbios given Demon Call 0x101 as a class special, on a real state)')
    b1, o1 = planted(a.dir_on, a.dir_off, a.battle, a.field)
    print('\n'.join(o1), flush=True)
    print('2. REAL states (nothing planted): the switch-on modules against the original modules')
    b2, o2 = real(a.dir_on, a.real)
    print('\n'.join(o2))
    for b in b1 + b2: print('DIFFERENT:', b)
    print('all as expected' if not b1 + b2 else f'{len(b1 + b2)} wrong')
    sys.exit(1 if b1 + b2 else 0)


if __name__ == '__main__':
    main()
