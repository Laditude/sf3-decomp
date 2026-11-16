"""Phase 4 check of OPT_EXTENDED_SPECIALS (docs/EXTENDED_SPECIALS.md 3.5, section 6): X013's status lists and table E for
the specials past 255, in sh2emu on the user's real S3 battle state with the built modules written in (X003, X013).

    python -I tools/decomp/ext_specials_tables_test.py DIR_ON [--battle STATE]

DIR_ON: build_modules.py --pack output of X003 and X013 built with --opt EXTENDED_SPECIALS.

1. x013_in_list (all 16 status lists, read only through it): the ORIGINAL X013 (the disc's) against the switch-on one (its
   x013_in_list jumps to X003's x003_spec_in_list) for ids 0-255 and -1 on every list: equal. With the merged tables'
   block: 0x100, 0x101 (no status flags), 0x102 (no row), 0x3FF: on no list. PLANTED (SYNTHETIC block): 0x100's row with
   one flag bit at a time is on exactly that list (bit i = specials.py LISTS[i], by address), all 16 bits on all lists,
   a cleared block on none.
2. x013_special_fx (table E): ids 0-255, 0xFFFF and -1 equal to the original; past 255 the block row's descriptor | 0x8000
   (0x100 Flame Prison, 0x101 Demon Call from the merged tables), -1 for an id without a row and for a descriptor 0xFFFF
   (planted); 0x103, table E's one key past 255, reads the block (-1), not that row (the original's answer is listed).
3. The readers that use the lists, end to end (SYNTHETIC: a block row's flags planted, a battle state): for each status
   list with entries, its first special s; x013_special_status with the critical's special = 0x100 flagged as s is (every
   list s is on) on the switch-on X013 against the original X013 with s, the attacker, target and random seed the same:
   every byte of RAM each writes (X003's and X013's code and the stack aside) equal; x013_death_damage for the two death
   lists over 50 seeds equal.
Exits 1 on any difference.
"""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'data')]
from ext_specials_class_test import Machine, modules, STATES, BLOCK, REC, SEED, ACT_ATTACKER, ACT_TARGET, CRIT_SP
import specials_block
from specials import LISTS
from common import disc

IN_LIST, SPECIAL_FX, SPECIAL_STATUS, DEATH_DAMAGE = 0x06082608, 0x060869CC, 0x06083590, 0x06082920
NAMES = ('X003', 'X013')
EA2, EA7 = 0x06087EA2, 0x06087EA7
ROW0 = BLOCK + specials_block.ROWS                          # special 0x100's row


def s32(v):
    return v - (1 << 32) if v & 0x80000000 else v


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('dir_on')
    ap.add_argument('--battle', default=STATES + '4')
    a = ap.parse_args()
    rows, chars, _ = specials_block.from_merged()
    blk, bad = specials_block.block_bytes(rows, chars, None, specials_block.weapon_specials())
    d3 = disc('S3')
    mo = Machine(a.battle, {n: d3.read(n + '.BIN') for n in NAMES})
    mn = Machine(a.battle, modules(a.dir_on, NAMES))
    for m in (mo, mn):
        m.c.write_bytes(BLOCK, blk); m.snap = [bytes(r.b) for r in m.c.regions]
    out = []

    def check(what, got, want):
        ok = got == want
        out.append(f'  {"ok " if ok else "BAD"} {what}: {got!r}' + ('' if ok else f', wanted {want!r}'))
        if not ok: bad.append(what)

    # 1. the lists
    n = diff = 0
    for name, addr in LISTS:
        for i in list(range(256)) + [-1]:
            n += 1
            if mo.call(IN_LIST, i & 0xFFFFFFFF, addr) != mn.call(IN_LIST, i & 0xFFFFFFFF, addr):
                diff += 1; bad.append(f'in_list {i:#x} {name}')
    check(f'x013_in_list: ids 0-255 and -1 on the 16 lists ({n} calls) equal to the original', diff, 0)
    check('the merged block: 0x100, 0x101, 0x102, 0x3FF on no list',
          [mn.call(IN_LIST, i, addr) for i in (0x100, 0x101, 0x102, 0x3FF) for _, addr in LISTS], [0] * 64)
    hits = []
    for b, (name, _) in enumerate(LISTS):
        mn.c.ww(ROW0 + 4, 1 << b)
        hits.append([mn.call(IN_LIST, 0x100, addr) for _, addr in LISTS])
    check('PLANTED: 0x100 with flag bit i alone is on list i only (16 bits)', hits, [[int(j == i) for j in range(16)] for i in range(16)])
    mn.c.ww(ROW0 + 4, 0xFFFF)
    check('PLANTED: all 16 bits: on every list', [mn.call(IN_LIST, 0x100, addr) for _, addr in LISTS], [1] * 16)
    check('PLANTED: 0x102 (no row) with 0x100 flagged: on no list', [mn.call(IN_LIST, 0x102, addr) for _, addr in LISTS], [0] * 16)
    mn.c.write_bytes(BLOCK, bytes(len(blk)))
    check('a cleared block: 0x100 on no list', [mn.call(IN_LIST, 0x100, addr) for _, addr in LISTS], [0] * 16)
    mn.restore()

    # 2. table E
    diff = 0
    for i in list(range(256)) + [0xFFFF, -1]:
        if mo.call(SPECIAL_FX, i & 0xFFFFFFFF) != mn.call(SPECIAL_FX, i & 0xFFFFFFFF):
            diff += 1; bad.append(f'special_fx {i:#x}')
    check('x013_special_fx: ids 0-255, 0xFFFF and -1 equal to the original', diff, 0)
    want = {0x100: rows[0x100][5], 0x101: rows[0x101][5]}
    check('past 255: 0x100, 0x101 the block\'s descriptors | 0x8000; 0x102, 0x103, 0x3FF none (-1)',
          [s32(mn.call(SPECIAL_FX, i)) for i in (0x100, 0x101, 0x102, 0x103, 0x3FF)],
          [want[0x100] | 0x8000, want[0x101] | 0x8000, -1, -1, -1])
    out.append(f'      (the original\'s answer for 0x103, table E\'s row: {s32(mo.call(SPECIAL_FX, 0x103)):#x}; for 0x100: '
               f'{s32(mo.call(SPECIAL_FX, 0x100)):#x})')
    mn.c.ww(ROW0 + 6, 0xFFFF)
    check('PLANTED: 0x100 with descriptor 0xFFFF: none (-1)', s32(mn.call(SPECIAL_FX, 0x100)), -1)
    mn.c.write_bytes(BLOCK, bytes(len(blk)))
    check('a cleared block: 0x100 none (-1)', s32(mn.call(SPECIAL_FX, 0x100)), -1)
    mn.restore()

    # 3. end to end: x013_special_status and x013_death_damage with 0x100 flagged as a byte special of the list is (its flags:
    # every list that special is on) against that byte special. What they write is compared: every byte of RAM they change
    # but X003's and X013's code (which differ) and the stack
    att = 0
    tgt = next(u for u in range(0x80, 0xBC) if mo.c.rb(mo.rec(u) + 0x99) and mo.c.rw(mo.rec(u) + 0x82))
    lists = {}
    for name, addr in LISTS:
        k, ids = addr, set()
        while mo.c.rb(k): ids.add(mo.c.rb(k)); k += 1
        lists[name] = ids
    flags_of = lambda s: sum(1 << b for b, (name, _) in enumerate(LISTS) if s in lists[name])
    skip = ((0x06036800, 0x0603C900), (0x06080000, 0x06086D18), (0x060F8000, 0x06100000), (BLOCK, BLOCK + len(blk)))

    def writes(m, fn, *args):
        before = [bytes(r.b) for r in m.c.regions]
        v = m.call(fn, *args)
        ch = {}
        for r, b0 in zip(m.c.regions, before):
            if bytes(r.b) == b0: continue
            for i in (i for i in range(len(b0)) if r.b[i] != b0[i]):
                a_ = r.base + i
                if not any(lo <= a_ < hi for lo, hi in skip): ch[a_] = r.b[i]
        return v, ch

    applied = []
    for b, (name, addr) in enumerate(LISTS):
        first = mo.c.rb(addr)
        if not first: continue
        res = []
        for m, sid in ((mo, first), (mn, 0x100)):
            m.restore()
            m.c.ww(ROW0 + 4, flags_of(first))
            m.c.wl(ACT_ATTACKER, att); m.c.wl(ACT_TARGET, tgt); m.c.ww(CRIT_SP, sid); m.c.wl(SEED, 0x2468ACE)
            m.c.wb(EA2, 0); m.c.wb(EA7, 0)
            res.append(writes(m, SPECIAL_STATUS)[1])
        same = res[0] == res[1]
        if not same: bad.append(f'special_status list {name}: ' + ', '.join(f'{k:08X}' for k in sorted(set(res[0]) ^ set(res[1]) | {k for k in res[0] if res[1].get(k) != res[0][k]})))
        applied.append(f'{name} ({first:#x}, flags {flags_of(first):#06x}): {"same" if same else "DIFFERENT"}, '
                       f'{len(res[0])} bytes written (' + ', '.join(f'{k:08X}' for k in sorted(res[0], key=lambda k: (k < 0x06000000, k))[:6])
                       + (' ...' if len(res[0]) > 8 else '') + ')')
    out.append('  x013_special_status, the original with the list\'s first special against the switch-on with 0x100 flagged '
               f'as it (attacker {att}, target {tgt:#x}; the RAM each writes, X003 / X013 code and the stack aside):')
    out += ['      ' + x for x in applied]
    for b, (name, addr) in enumerate(LISTS):
        if name not in ('death1', 'death2'): continue
        first = mo.c.rb(addr)
        vals = []
        for m, sid in ((mo, first), (mn, 0x100)):
            m.restore(); m.c.ww(ROW0 + 4, flags_of(first)); m.c.wl(ACT_ATTACKER, att); m.c.wl(ACT_TARGET, tgt)
            v = []
            for s in range(50):
                m.c.wl(SEED, 0x1357 + 7919 * s)
                v.append(s32(m.call(DEATH_DAMAGE, sid, 0)))
            vals.append(v)
        check(f'x013_death_damage, {name} ({first:#x} against 0x100 flagged), 50 seeds: equal ({sum(1 for x in vals[0] if x)} kills)',
              vals[1], vals[0])
    print('\n'.join(out))
    for b in bad: print('DIFFERENT:', b)
    print('all as expected' if not bad else f'{len(bad)} wrong')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
