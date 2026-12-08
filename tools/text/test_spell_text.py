"""Test of tools/text/spell_text.py (Extended Spells phase 3): a text bank of the player's S3 disc (skipped without one) through item_text's
step with the token 'spells': the 169 labels empty, the 108 ids hold the CSV's names and descriptions, nothing else changes, the bank
decodes as written and is no bigger than the 47,104 bytes the all-in-one's banks may take (EXTENDED_SPELLS.md 3.2).
    python -I tools/text/test_spell_text.py [--all]"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'data')]
import x5lib, item_text, spell_text


def strip(s): return list(s[:s.index(0)] if 0 in s else s)


def main():
    try: banks = [(n, d) for n, _, d in x5lib.iter_x5('S3')]
    except Exception as e:
        print('SKIP: no S3 disc:', e); return
    tx = spell_text.texts('')
    assert len(tx) >= 31, len(tx)
    banks = banks if '--all' in sys.argv else [b for b in banks if b[0] in ('X5SAMPLE.BIN', 'X5ASBRK3.BIN')]
    done = 0
    for name, d in banks:
        if not item_text.is_bank(d): continue
        x = x5lib.X5(d, name)
        if x.layout != 'S2' or x.kanji_count: continue
        new, _ = item_text.bank(d, 0, None, name, ['spells'])
        if not spell_text.regular(x.strings):
            assert new == bytes(d), name; continue
        y = x5lib.X5(new, name)
        assert len(new) <= 47104, (name, len(new))
        for i in range(spell_text.LAB_LO, spell_text.LAB_HI + 1):
            if spell_text.NAME0 <= i <= spell_text.DESC0 + 53: continue
            assert not strip(y.strings[i]), (name, hex(i))
        for sid, (n, de) in tx.items():
            assert x5lib.codes_to_text(strip(y.strings[0x2D1 + sid - 74])) == n, (name, sid)
            assert x5lib.codes_to_text(strip(y.strings[0x307 + sid - 74])) == de, (name, sid)
        for sid in range(74, 128):
            if sid not in tx: assert not strip(y.strings[0x2D1 + sid - 74]) and not strip(y.strings[0x307 + sid - 74]), sid
        for i in list(range(0, 0x2B3)) + list(range(0x35C, len(x.strings))):          # everything else as it was
            assert strip(y.strings[i]) == strip(x.strings[i]), (name, hex(i))
        done += 1
    assert done, 'no regular bank tested'
    print(f'PASS: spell_text: {done} banks: labels empty, {len(tx)} spells\' text in, the rest unchanged')


if __name__ == '__main__':
    main()
