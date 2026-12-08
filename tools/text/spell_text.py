"""The Extended Spells' text in every text bank (docs/EXTENDED_SPELLS.md 4, phase 3; decomp/include/registry_spells.h SPELL_NAME_MSG /
SPELL_DESC_MSG): the names of spells 74-127 at messages 0x2D1 + id - 74 and their descriptions at 0x307 + id - 74, the ids of the debug scene
labels. The bank's 169 labels (0x2B3-0x35B, X018's retail-debug scene list only) are emptied, the 108 ids then take the text; the bank is
encoded again with its own fonts by item_text.py's text step (spec token 'spells': switch EXTENDED_SPELLS), the same pass as the item text.

A bank whose 0x2B3-0x35B are not all scene labels (uppercase words, or empty, or the PD's three spell names at 0x2D1-0x2D3) is an outlier
(X5OP201, X5FED89, X5NEOPRO, X5JINMEI, or a bank without those ids): it is left as it is and reported.

    python -I tools/text/spell_text.py check [--disc S3]      every bank of the disc: regular or outlier, and the bank's size change
The text comes from tools/data/spells_block.py (data/spells/extended_spells.csv, the PD's three names from the merged table)."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'data')]
import x5lib

LAB_LO, LAB_HI = 0x2B3, 0x35B          # the scene labels (S3's numbering)
NAME0, DESC0, FIRST, LAST = 0x2D1, 0x307, 74, 127
FIRST_LABEL, LAST_LABEL = 'OPMOVIE', 'TESTRYUTA'       # the scene list's first and last row (every regular bank, phase 1)
LABEL = re.compile(r'^[A-Z0-9_ ]*$')
_TEXTS = {}


def texts(merged=None):
    """{id: (name, description)} of the spells 74-127 that have text"""
    key = merged or ''
    if key not in _TEXTS:
        import spells_block as sb
        from common import WORK_DATA
        m = merged or os.path.join(WORK_DATA, 'merged')
        _TEXTS[key] = sb.build(sb.read_csv(), m if os.path.isdir(m) else None)[1]
    return _TEXTS[key]


def regular(strings):
    """the bank holds the scene labels at 0x2B3-0x35B (and its spell names after the descriptions: 0x4D2 + 74 strings)"""
    if len(strings) < 0x4D2 + 74: return False
    txt = lambda i: x5lib.codes_to_text(list(strings[i][:strings[i].index(0)] if 0 in strings[i] else strings[i]))
    if txt(LAB_LO) != FIRST_LABEL or txt(LAB_HI) != LAST_LABEL: return False      # (X5JINMEI's table has other text there)
    for i in range(LAB_LO, LAB_HI + 1):
        s = x5lib.codes_to_text(list(strings[i][:strings[i].index(0)] if 0 in strings[i] else strings[i]))
        if NAME0 <= i < NAME0 + 3 and s: continue            # the PD's spell names (BANK_PD_SPELL_MSG)
        if not LABEL.match(s): return False
    return True


def put(strings, tx=None):
    """STRINGS (lists of codes) -> (new strings, True) with the labels emptied and the 108 ids written, or (the strings, False) for an outlier"""
    tx = texts() if tx is None else tx
    if not regular(strings): return strings, False
    out = [list(s) for s in strings]
    for i in range(LAB_LO, LAB_HI + 1): out[i] = [0]
    for sid in range(FIRST, LAST + 1):
        n, d = tx.get(sid, ('', ''))
        out[NAME0 + sid - FIRST] = x5lib.text_to_codes(n) if n else [0]
        out[DESC0 + sid - FIRST] = x5lib.text_to_codes(d) if d else [0]
    return out, True


def main():
    import argparse, item_text
    ap = argparse.ArgumentParser()
    ap.add_argument('what', choices=('check',))
    ap.add_argument('--disc', default='S3')
    a = ap.parse_args()
    n = reg = grow = 0
    out = []
    for name, _, data in x5lib.iter_x5(a.disc):
        if not item_text.is_bank(data): continue
        x = x5lib.X5(data, name)
        if x.layout != 'S2' or x.kanji_count: continue
        n += 1
        s, ok = put(x.strings)
        if not ok: out.append(name); continue
        reg += 1
        new = x5lib.compact(x5lib.encode(s, x.font_base, b''), name)[0]
        old = x5lib.compact(x5lib.encode(x.strings, x.font_base, b''), name)[0]
        grow = max(grow, len(new) - len(old))
    print(f'{a.disc}: {n} banks, {reg} regular, outliers {out}; the most one grows {grow} bytes')


if __name__ == '__main__':
    main()
