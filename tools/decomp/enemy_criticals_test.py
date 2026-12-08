"""OPT_ENEMY_CRITICALS' data pass over the four discs' X019 records and S3's generated header: python -I tools/decomp/enemy_criticals_test.py (prints OK).
Needs the player's discs' X019 in Work (SF3_WORK). Only blank rows change, only +0x28, to 1; map objects stay; the header matches the disc."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'emu')); sys.path.insert(0, os.path.join(HERE, '..', 'data')); sys.path.insert(0, HERE)
from paths import WORK
from monsters import enemy_criticals_table, RECORDS
import enemy_criticals_gen as g
want = dict(S1=101, S2=119, S3=97, PD=89)
for t, (o, n) in RECORDS.items():
    x = open(os.path.join(WORK, t, 'X019.BIN'), 'rb').read()
    d = x[o:o + 76 * n]; e = enemy_criticals_table(d)
    assert len(e) == len(d)
    ch = [i for i in range(n) if d[76 * i:76 * i + 76] != e[76 * i:76 * i + 76]]
    assert len(ch) == want[t], (t, len(ch))
    for i in range(n):
        r, q = d[76 * i:76 * i + 76], e[76 * i:76 * i + 76]
        if i in ch: assert r[0x28:0x2C] == bytes(4) and r[0x36] != 1 and q[0x28] == 1 and q[:0x28] == r[:0x28] and q[0x29:] == r[0x29:]
        else: assert r[0x28:0x2C] != bytes(4) or r[0x36] == 1
    assert enemy_criticals_table(e) == e, 'idempotent'
    if t == 'S3': assert g.header(x) == open(g.OUT, encoding='utf-8', newline='').read()
print('OK')
