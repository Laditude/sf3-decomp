"""XS1 check (2 Dec 2026) of OPT_EXTENDED_SPECIALS' attack animations (docs/EXTENDED_SPECIALS.md section 8, question 4, answer B), in sh2emu
on the user's real S3 battle state with the built modules written in (X003, X014):

    python -I tools/decomp/ext_specials_anim_test.py DIR_ON [--state STATE]

DIR_ON: build_modules.py --pack-keep --pack output of X003 and X014 built with --opt EXTENDED_SPECIALS.

x014_attack_anim (0x06098D50) of the switch-on X014 against the ORIGINAL X014 (the disc's):
 1. ids 0-255 and -1, 0x8000 and 0xFFFF as s16 (negative): equal for every model below (the table's rows, the default);
 2. ids 256-0x3FF with a cleared block (no rows) and with the merged tables' block: the original answers the default (0x60 / 0x30,
    -1 without a model); the switch-on answers the same except 0x101, whose block row {any, 0x90} gives 0x90 (and every unit);
 3. SYNTHETIC rows planted in a block: a row for one unit only (not any), two rows for one special (the first wins), a row
    for a special without a block row, 0x3FF.
The models are SYNTHETIC records in a mapped buffer (x014_anim_find reads +4 -> a list of 12-byte entries, the id at +4, ended by
-1; the unit is the s16 at +68): one with 0x60, one with only 0x30, one with neither, one with no list, and the null model.
Exits 1 on any difference.
"""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'sh2'),
                os.path.join(ROOT, 'tools', 'data')]
import ext_specials_class_test as C
from ext_specials_class_test import Machine, modules, STATES, BLOCK, BUF
import specials_block
from common import disc

ATTACK_ANIM = 0x06098D50
X014, X003 = 0x06088000, 0x06036800
C.BASES['X014'] = X014


def model(m, at, unit, anims):
    """a synthetic model record at `at`: the unit at +68, +4 -> its animation list (12-byte entries) after the record"""
    lst = at + 0x100
    m.c.write_bytes(at, bytes(0x100))
    m.c.ww(at + 68, unit & 0xFFFF)
    if anims is None:
        m.c.wl(at + 4, 0)
    else:
        m.c.wl(at + 4, lst)
        for i, a in enumerate(anims): m.c.write_bytes(lst + 12 * i, struct.pack('>hhhhI', 0, 0, a, 0, 0))
        m.c.write_bytes(lst + 12 * len(anims), struct.pack('>h', -1))
    return at


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('dir_on')
    ap.add_argument('--state', default=STATES + '4')
    a = ap.parse_args()
    d3 = disc('S3')
    orig = {n: d3.read(n + '.BIN') for n in ('X003', 'X014')}
    on = modules(a.dir_on, ('X003', 'X014'))
    ma, mb = Machine(a.state, {'X014': orig['X014']}), Machine(a.state, on)
    merged = specials_block.block_bytes(*specials_block.from_merged()[:2], None, None, 0, specials_block.attack_anims(specials_block.from_merged()[0]))[0]
    merged_rows = specials_block.from_merged()[0]
    models = [('0x60,0x30,0x90', 7, [0x30, 0x60, 0x90]), ('0x30 only', 9, [0x30]), ('none of them', 5, [0x80]), ('no list', 3, None)]
    bad, n = [], 0
    for blk_name, blk in (('cleared', bytes(specials_block.geometry(0)[0])), ('merged tables', merged)):
        for m in (mb,):
            m.c.write_bytes(BLOCK, blk)
        for label, unit, anims in models + [('null model', 0, 'null')]:
            for m in (ma, mb):
                m.restore(); m.c.write_bytes(BLOCK, blk)
            ptr = {}
            for m in (ma, mb): ptr[id(m)] = 0 if anims == 'null' else model(m, BUF + 0x1000, unit, anims)
            for k in list(range(0, 256)) + [-1, -0x8000, 0x100, 0x101, 0x102, 0x3FF]:
                got = [m.call(ATTACK_ANIM, ptr[id(m)], k & 0xFFFFFFFF) for m in (ma, mb)]
                got = [g - (1 << 32) if g & 0x80000000 else g for g in got]
                n += 1
                want = got[0]
                if blk_name == 'merged tables' and k == 0x101 and anims != 'null': want = 0x90   # the row {any, 0x90}
                if blk_name == 'merged tables' and k == 0x101 and anims == 'null': want = -1
                if got[1] != want: bad.append(f'block {blk_name}, model {label}, special {k:#x}: original {got[0]:#x}, switch-on {got[1]:#x}, wanted {want:#x}')
    # 3. planted rows (SYNTHETIC): unit-only row, two rows for one special, a special with no block row, 0x3FF
    rows = dict(merged_rows)
    rows[0x102] = rows[0x101]
    anims = [(7, 0x101, 0x40), (-1, 0x101, 0x70), (-1, 0x102, 0xA0)]
    pb, prob = specials_block.block_bytes(rows, {}, None, None, 0, anims)
    bad += [f'planted block: {p}' for p in prob]
    for m in (ma, mb):
        m.restore(); m.c.write_bytes(BLOCK, pb)
    m7, m9 = model(mb, BUF + 0x1000, 7, [0x30, 0x60]), model(mb, BUF + 0x2000, 9, [0x30, 0x60])
    for want, mp, k in ((0x40, m7, 0x101), (0x70, m9, 0x101), (0xA0, m7, 0x102), (0xA0, m9, 0x102), (0x60, m9, 0x3FF), (0x60, m7, 0x3FF), (0x60, m7, 0x103), (0x60, m9, 0x100)):
        g = mb.call(ATTACK_ANIM, mp, k)
        n += 1
        if g != want: bad.append(f'planted: model {mp:#x} special {k:#x}: {g:#x}, wanted {want:#x}')
    print(f'{n} x014_attack_anim calls compared, {len(bad)} different')
    for b in bad[:40]: print('DIFFERENT:', b)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
