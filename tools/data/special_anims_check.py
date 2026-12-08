"""XS1 (2 Dec 2026): the attack animation rows of X014's table in each scenario's own disc, for the specials past 255
(specials_block.DISC_ANIMS).

    python -I tools/data/special_anims_check.py

The table is x014_attack_anim's (S3 0x0609ACC4, 122 rows; S2 0x0609A704, 72; S1 0x06097C98, 68): {s16 unit (-1 any), u8 special,
u8 animation}, found by the function's literal pool (its first jsr / pointer: the pointer to the table follows the function),
read here as the longest run of rows. Prints, for S1's special 0x26 (Demon Call) and S2's 0xC4 (Flame Prison), the rows or "no row"
and exits 1 when they differ from DISC_ANIMS. Reads only the player's discs (common.disc); nothing is stored.
"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'decomp'), os.path.join(HERE, '..')]
from common import disc
import specials_block

TABLE = {'S1': 0x06097C98, 'S2': 0x0609A704, 'S3': 0x0609ACC4}
ROWS = {'S1': 68, 'S2': 72, 'S3': 122}
SPECIAL = {'S1': (0x26, 0x101), 'S2': (0xC4, 0x100)}


def rows(tag):
    d = disc(tag).read('X014.BIN')
    a = TABLE[tag] - 0x06088000
    return [struct.unpack('>hBB', d[a + 4 * i:a + 4 * i + 4]) for i in range(ROWS[tag])]


def main():
    bad = []
    for tag, (sp, wide) in SPECIAL.items():
        r = [x for x in rows(tag) if x[1] == sp]
        want = [(u, a) for u, a in specials_block.DISC_ANIMS.get(wide, [])]
        got = [(u, a) for u, _, a in r]
        print(f'{tag}: special {sp:#x} (unified {wide:#x}): ' + (', '.join(f'unit {u} animation {a:#x}' for u, a in got) or 'no row (the default animation)'))
        if got != want: bad.append(f'{tag} {sp:#x}: the disc has {got}, DISC_ANIMS {want}')
    for b in bad: print('DIFFERENT:', b)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
