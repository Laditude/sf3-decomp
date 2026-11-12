"""The HQ bookcase (docs/DATA_TABLES.md §9d): X025's entries, the advisor's records of the force and the story, as a
data table (tools/data/common.py: per disc, raw values, the round trip). S2, S3 and the PD (S1 has no X025).

X025 (loaded at 0x06078000, decomp/s3/x025.c) copies the entries whose conditions hold from its table (S3 0x06078C24:
16 bytes each, eight halfwords; 0x7FFF in the first starts a section) and shows them. The table is found from export
0's literals (the one pointing at a 0x7FFF entry); its length runs to the variable after it (S3 198 entries, S2 137,
the loop's count). Message ids are the HQ text's (file 0x300, loaded at 0x00200000 by the HQ scenes)."""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import Col, Field, Layout, ArrayTable, info, TAGS                  # noqa: E402
from scenefiles import X, u32, u16                                           # noqa: E402
from battlerules import leaf_lits                                            # noqa: E402

FILE, BASE = 'X025.BIN', 0x06078000
W = 'X025\'s entries (x025_bookcase, export 0)'


def place(d):
    """(file offset, entries) of the table, or None"""
    if not d.has(FILE): return None
    x = d.read(FILE)
    lits = sorted({v for v in leaf_lits(x, BASE, u32(x, 8), 1024) if BASE <= v < BASE + len(x)})
    for i, v in enumerate(lits):
        if u16(x, v - BASE) == 0x7FFF and i + 1 < len(lits):
            n, rest = divmod(lits[i + 1] - v, 16)
            if not rest and n: return v - BASE, n
    return None


class Bookcase(ArrayTable):
    name = 'bookcase'
    merge = 'stack'
    doc = 'the HQ bookcase\'s entries: portrait, condition and the messages each shows'
    id_col = Col('entry', 'u', 2, desc='the entry (0 first; in the table\'s order)')

    def layout(self, d):
        h = lambda name, off, desc: Field(X(name, 2, desc, W + f' +{off}', 4), off)
        return Layout(16, [
            h('portrait', 0, 'a character id (its portrait and name), 0x1000 | n portrait n of file 0xD1, 0x7FFF a section '
              'starts (the other fields unused)'),
            h('condition', 2, 'kind << 12 | argument: 1 the character (portrait) joined, 2 story flag set, 3 flag clear, 5 '
              'joined and promoted twice, others always (story flag 0x170: every entry)'),
            h('list_label', 4, 'the list row: 0x1000 the character\'s name, else message 0x4E6 + n'),
            h('title', 6, 'message 0x535 + n'),
            h('info1', 8, '0x1000 | id the name (0x425), else message 0x5F0 + n'),
            h('info2', 10, '0x1000 the character\'s class, else message 0x64E + n'),
            h('info3', 12, 'message 0x6AD + n'),
            h('text', 14, 'the main text: message 0x42B + n')]).check()

    def where(self, d):
        p = place(d)
        return ([(FILE, p[0])], p[1]) if p else None

    def info_cols(self):
        return [('portrait', info('character', 'the character\'s name (portrait < 60)'))]

    def info(self, d, i, rec):
        p = struct.unpack_from('>H', rec, 0)[0]
        return dict(character=d.name('characters', p) if p < 60 else '')


TABLES = [Bookcase()]
NATURAL = dict(bookcase=('entry',))

for _t in TABLES:
    _t.key = NATURAL[_t.name]
    type(_t).__doc__ = _t.doc


def merged(m):
    import scenefiles as sf
    return sf.stacked(m, TABLES, NATURAL)


if __name__ == '__main__':
    from common import disc, round_trip
    for tag in (sys.argv[1:] or TAGS):
        d = disc(tag)
        for t in TABLES:
            if not t.available(d): print(tag, t.name, 'not on this disc'); continue
            rows = t.read(d)
            ok, msg = round_trip(t, d, rows)
            print(tag, t.name, len(rows), 'OK' if ok else 'FAILS', msg)
