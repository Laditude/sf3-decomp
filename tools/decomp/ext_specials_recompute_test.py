"""Phase 3 check of OPT_EXTENDED_SPECIALS (docs/EXTENDED_SPECIALS.md 3.3, section 6): x002_recompute and item modifier kind
22 ("weapon special past 255": its value a row of the specials block's weapon table), in sh2emu on the user's real S3
states with the built modules written in (X002, X003, X013).

    python -I tools/decomp/ext_specials_recompute_test.py DIR_ON DIR_OFF [--battle STATE] [--field STATE] [--real STATE ...]
                                                                         [--random N]

DIR_ON / DIR_OFF: build_modules.py --pack outputs of X002 X003 X013, with and without --opt EXTENDED_SPECIALS.

1. REAL (nothing planted): on each --real state, x002_recompute of the ORIGINAL X002 (the disc's) and of the switch-on X002
   (with the merged tables' block: its weapon table holds Demon Call, which no S3 item names) for every character with a
   level and every monster on the field: the whole record (0xB0 bytes) and the result equal.
2. RANDOM (SYNTHETIC records on a real state): N records of the characters with random base stats (+0x14-+0x23), status
   bytes (+0x9B, +0x9C, +0x9D, +0xA7, +0xA8, +0xAC, +0x4E, +0x4F) and worn items (S3's ids): the original against the
   switch-on recompute (its eight stat clamps are a loop: the room kind 22 takes), every record and result equal.
3. PLANTED (SYNTHETIC data on a real state: no S3 item has kind 22): Synbios's weapon's item row gets modifier 4 = {22, 0}
   and the block's weapon table [0x101] (Demon Call). With the switch on:
   - x002_recompute(0): +0xAE = 0x01, +0x7F bits 0-1 = 1, its other bits kept; x013_specials lists 0x101 as the weapon's
     special (X013 / X003 switch-on);
   - {22, 1} (past the table): no special (+0xAE 0, the bits 0);
   - the weapon {22, 0} and an accessory {18, 0xC4}: 0xC4 (the last item wins, as kind 18 in the original; a value above
     0x7F is a byte, no high bits); the weapon {18, 0x26} and the accessory {22, 0}: 0x101;
   - a monster's record with +0x7F = 0x39 (its four specials' high bits) and the weapon {22, 0}: +0x7F kept, +0xAE 0;
   - a save and load (x002_save, the character records wiped, x002_load): the record's bytes back, listed again.
   Switch off: kind 22 ignored (+0xAE 0, +0x7F untouched); switch on with the block cleared: no special.
Exits 1 on any difference.
"""
import os, sys, random, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'data')]
import ext_specials_class_test as ct
from ext_specials_class_test import Machine, modules, STATES, BLOCK, CHARS, REC, SAVE, LOAD, BUF
import specials_block
from common import disc
import items

RECOMPUTE = 0x0602AB00                                       # X002 export 36
ITEM_ROWS = 0x0602D54C                                       # x002_item_row: + 24 x (id & 0x1FF)
NAMES = ('X002', 'X003', 'X013')


def item_row(w):
    return ITEM_ROWS + 24 * (w & 0x1FF)


def block(weapons=(0x101,)):
    rows, chars, _ = specials_block.from_merged()
    blk, prob = specials_block.block_bytes(rows, chars, None, list(weapons))
    return blk, prob


def recompute(m, u):
    v = m.call(RECOMPUTE, u)
    return v, m.c.read_bytes(m.rec(u), REC)


def real(dir_on, states):
    orig = {n: disc('S3').read(n + '.BIN') for n in NAMES}
    blk, bad = block()
    out = []
    for st in states:
        ma, mb = Machine(st, {n: orig[n] for n in NAMES}), Machine(st, modules(dir_on, NAMES))
        for m in (ma, mb):
            m.c.write_bytes(BLOCK, blk); m.snap = [bytes(r.b) for r in m.c.regions]
        units = [u for u in range(60) if ma.c.rb(ma.rec(u) + 0x13)] + [u for u in range(0x80, 0xBC) if ma.c.rb(ma.rec(u) + 0x99)]
        for u in units:
            ma.restore(); mb.restore()
            a, b = recompute(ma, u), recompute(mb, u)
            if a != b:
                bad.append(f'{os.path.basename(st)} unit {u:#x}: result {a[0]} / {b[0]}, bytes '
                           + ','.join(f'{k:#x}' for k in range(REC) if a[1][k] != b[1][k]))
        out.append(f'{os.path.basename(st)}: {len(units)} units recomputed, records and results compared')
    return bad, out


def randomised(dir_on, state, n):
    orig = {x: disc('S3').read(x + '.BIN') for x in NAMES}
    ma, mb = Machine(state, {x: orig[x] for x in NAMES}), Machine(state, modules(dir_on, NAMES))
    blk, bad = block()
    for m in (ma, mb):
        m.c.write_bytes(BLOCK, blk); m.snap = [bytes(r.b) for r in m.c.regions]
    count = items.h(items.REGISTRY['sources']['S3']['rows']['count'])
    chars = [u for u in range(60) if ma.c.rb(ma.rec(u) + 0x13)]
    rnd = random.Random(0x5EC3)
    for i in range(n):
        u = rnd.choice(chars)
        put = {k: rnd.randrange(256) for k in range(0x14, 0x24)}
        put.update({0x9B: rnd.choice((0, 0, 1)), 0x9C: rnd.choice((0, 0, 1)), 0x9D: rnd.randrange(256),
                    0xA7: rnd.choice((0, 0, 1)), 0xA8: rnd.choice((0, 0, 1)), 0xAC: rnd.randrange(256),
                    0x4E: rnd.randrange(101), 0x4F: rnd.randrange(101)})
        worn = (rnd.randrange(count), rnd.choice((0, rnd.randrange(count))))
        res = []
        for m in (ma, mb):
            m.restore()
            r = m.rec(u)
            for k, v in put.items(): m.c.wb(r + k, v)
            m.c.ww(r + 0x2C, worn[0]); m.c.ww(r + 0x2E, worn[1])
            res.append(recompute(m, u))
        if res[0] != res[1]:
            bad.append(f'random record {i} (unit {u}, items {worn}): result {res[0][0]} / {res[1][0]}, bytes '
                       + ','.join(f'{k:#x}' for k in range(REC) if res[0][1][k] != res[1][1][k]))
    return bad, [f'{os.path.basename(state)}: {n} random records recomputed (both modules), compared']


def planted(dir_on, dir_off, battle, field):
    bad, out = [], []

    def check(what, got, want):
        ok = got == want
        out.append(f'  {"ok " if ok else "BAD"} {what}: {got!r}' + ('' if ok else f', wanted {want!r}'))
        if not ok: bad.append(what)

    def mods(m, w, put):
        """item w's four modifiers set to PUT [(kind, value)]"""
        a = item_row(w)
        for j in range(4):
            k, v = put[j] if j < len(put) else (0, 0)
            m.c.wb(a + 14 + 2 * j, k); m.c.wb(a + 15 + 2 * j, v & 0xFF)

    blk, prob = block()
    bad += prob
    for state in (battle, field):
        st = os.path.basename(state)
        for tag, d, b in (('switch on', dir_on, blk), ('switch off', dir_off, blk), ('switch on, block cleared', dir_on, bytes(len(blk)))):
            out.append(f'{st}, {tag}:')
            on = tag == 'switch on'
            m = Machine(state, modules(d, NAMES))
            m.c.write_bytes(BLOCK, b)
            r = m.rec(0)
            weapon = m.c.rw(r + 0x2C)
            acc = next(w for w in range(1, 0x100) if w != weapon & 0x1FF)       # an item row to plant as the accessory
            m.snap = [bytes(x.b) for x in m.c.regions]
            m.c.wb(r + 0x7F, 0xA4)
            orig4 = (m.c.rb(item_row(weapon) + 20), m.c.rb(item_row(weapon) + 21))
            mods(m, weapon, [(m.c.rb(item_row(weapon) + 14 + 2 * j), m.c.rb(item_row(weapon) + 15 + 2 * j)) for j in range(3)] + [(22, 0)])
            m.c.ww(r + 0x2E, 0)
            recompute(m, 0)
            out.append(f'    (Synbios\'s weapon {weapon:#x}: modifier 4 was {orig4}, now (22, 0))')
            check('{22, 0}: +0xAE, +0x7F', (m.c.rb(r + 0xAE), m.c.rb(r + 0x7F)), (0x01, 0xA5) if on else (0, 0xA4) if 'off' in tag else (0, 0xA4))
            lst = m.specials(0, 3)
            if on: check('x013_specials lists the weapon\'s special last', lst[-1:], [0x101])
            else: check('x013_specials lists no weapon special (0x101 or its byte 0x01)', [x for x in lst if x in (0x01, 0x101)], [])
            if on:
                m.c.wb(item_row(weapon) + 21, 1)
                recompute(m, 0)
                check('{22, 1} (past the table): no special', (m.c.rb(r + 0xAE), m.c.rb(r + 0x7F) & 3), (0, 0))
                m.c.wb(item_row(weapon) + 21, 0)
                m.c.ww(r + 0x2E, acc); mods(m, acc, [(18, 0xC4)])
                recompute(m, 0)
                check('weapon {22, 0}, accessory {18, 0xC4}: the last wins', (m.c.rb(r + 0xAE), m.c.rb(r + 0x7F) & 3), (0xC4, 0))
                mods(m, weapon, [(18, 0x26)]); mods(m, acc, [(22, 0)])
                recompute(m, 0)
                check('weapon {18, 0x26}, accessory {22, 0}: the last wins', (m.c.rb(r + 0xAE), m.c.rb(r + 0x7F) & 3), (0x01, 1))
                mon = next((u for u in range(0x80, 0xBC) if m.c.rb(m.rec(u) + 0x99)), None)
                if mon is not None:
                    rm = m.rec(mon)
                    m.c.wb(rm + 0x7F, 0x39); m.c.ww(rm + 0x2C, weapon); m.c.ww(rm + 0x2E, acc)
                    recompute(m, mon)
                    check(f'a monster ({mon:#x}) with {{22, 0}} worn: +0x7F kept, +0xAE 0', (m.c.rb(rm + 0x7F), m.c.rb(rm + 0xAE)), (0x39, 0))
                mods(m, weapon, [(22, 0)]); m.c.ww(r + 0x2E, 0)
                recompute(m, 0)
                before = m.c.read_bytes(r, REC)
                m.c.write_bytes(BUF, bytes(0x6000))
                check('save (x002_save) returns 0', m.call(SAVE, BUF), 0)
                m.c.write_bytes(CHARS, bytes(60 * REC))
                check('load (x002_load) returns 0', m.call(LOAD, BUF), 0)
                after = m.c.read_bytes(r, REC)
                check('save and load: the record\'s bytes back (+0xAE, +0x7F)', (after == before, after[0xAE], after[0x7F] & 3), (True, 0x01, 1))
                check('save and load: listed again (last)', m.specials(0, 3)[-1:], [0x101])
                recompute(m, 0)
                check('recomputed after the load: the same', m.c.read_bytes(r, REC) == before, True)
    return bad, out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('dir_on'); ap.add_argument('dir_off')
    ap.add_argument('--battle', default=STATES + '4')
    ap.add_argument('--field', default=STATES + '11')
    ap.add_argument('--real', nargs='*', default=[STATES + s for s in ('4', '9', '15', '20', '11', '17', '22', '24')])
    ap.add_argument('--random', type=int, default=2000)
    a = ap.parse_args()
    print('1. REAL states (nothing planted): the original X002 against the switch-on one')
    b1, o1 = real(a.dir_on, a.real)
    print('\n'.join(o1), flush=True)
    print('2. RANDOM records (SYNTHETIC records on a real state)')
    b2, o2 = randomised(a.dir_on, a.battle, a.random)
    print('\n'.join(o2), flush=True)
    print('3. PLANTED (SYNTHETIC data: an item with kind 22 on a real state)')
    b3, o3 = planted(a.dir_on, a.dir_off, a.battle, a.field)
    print('\n'.join(o3))
    bad = b1 + b2 + b3
    for b in bad: print('DIFFERENT:', b)
    print('all as expected' if not bad else f'{len(bad)} wrong')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
