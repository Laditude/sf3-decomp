"""Makes (or checks, --check) decomp/s3/x019_crit.h: OPT_ENEMY_CRITICALS' DATA_AT lines for S3's X019 (decomp/include/options.h).

    python -I tools/decomp/enemy_criticals_gen.py [--check] [X019.BIN]

One 1-byte line per monster record whose four specials are blank (and that is no map object): record + 0x28 = 1 (Critical Hit).
The header holds record ids and addresses only, no disc bytes. X019.BIN defaults to Work/S3/X019.BIN. --check: the header on disk is
the one the disc gives (exit 1 if not)."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'emu')); sys.path.insert(0, os.path.join(HERE, '..', 'data'))
from paths import WORK
from monsters import enemy_criticals, RECORDS

OUT = os.path.join(HERE, '..', '..', 'decomp', 's3', 'x019_crit.h')
BASE = 0x060A0EB0


def header(x019):
    o, n = RECORDS['S3']
    ids = [i for i in range(n) if enemy_criticals(x019[o + 76 * i:o + 76 * i + 76]) != x019[o + 76 * i:o + 76 * i + 76]]
    out = ['/* OPT_ENEMY_CRITICALS: S3 X019 records with four blank specials get Critical Hit (special 1) in the first (+0x28).',
           ' * Made by tools/decomp/enemy_criticals_gen.py (record ids only); %d records. Included by x019.c. */' % len(ids)]
    out += [f'DATA_AT(0x{BASE + 76 * i + 0x28:08X}) const u8 x019_crit_{i:02x}[1] = {{ 1 }};    /* record 0x{i:02X} */' for i in ids]
    return '\n'.join(out) + '\n'


if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if x != '--check']
    x = open(a[0] if a else os.path.join(WORK, 'S3', 'X019.BIN'), 'rb').read()
    h = header(x)
    if '--check' in sys.argv:
        ok = open(OUT, encoding='utf-8', newline='').read() == h
        print('x019_crit.h', 'matches the disc' if ok else 'DIFFERS from the disc'); sys.exit(0 if ok else 1)
    open(OUT, 'w', encoding='utf-8', newline='').write(h)
    print(f'{OUT}: {h.count(chr(10)) - 2} records')
