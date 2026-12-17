"""Test of tools/text/place_names.py (16 Dec 2026, pn1; the owner's answer PN 1 "A"): the scenario's own place names at
0x20A + row in the port's text banks. Synthetic banks (a blank font, made-up names; no disc needed):
  - the ids: row r at 0x20A + r; S1's 173 rows end at 0x2B6, S2's 206 at 0x2D7 (the spill past S3's 169 into 0x2B3 up);
  - EXTENDED_SPELLS: no row at 0x2D1 or past it (S2's rows 199-205 left out), the spells' names there kept;
  - everything else in the bank as it was; the bank decodes as written; a row with no name gets an empty string;
  - a name with a kanji or control code, an id the port maps a scene's shared text to: left out;
  - a bank whose 0x20A-0x2B2 is not the other banks' shared text: kept as it is;
  - the room: a bank past LIMIT with every name takes its own rows' names first, then the others' in row order as far as
    it fits; one whose own rows alone don't fit is kept as it is;
  - the place block's reader, own_rows (scenes.json's rows -> the port's bank names) and shared_targets (the port's
    report lines).
    python -I tools/text/test_place_names.py"""
import os, sys, struct, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import x5lib, place_names as P

FONT = bytes(x5lib.BASE_GLYPHS * x5lib.BASE_GLYPH_SIZE)
N_STR = 0x360                                       # past the labels (0x2B3-0x35B) and the spells. ids (0x2D1-0x33C)


def codes(t): return x5lib.text_to_codes(t)[:-1]


def text(s): return x5lib.codes_to_text(P.strip(s))


def shared():
    """a bank's strings: S3-like names at 0x20A-0x2B2, labels from 0x2B3, other text elsewhere"""
    st = [codes(f'msg {i:X}') + [0] for i in range(N_STR)]
    for r in range(169): st[0x20A + r] = codes(f'S3 place {r}') + [0]
    for r in range(169, N_STR - 0x20A): st[0x20A + r] = codes(f'LABEL{r}') + [0]
    return st


def bank(strings, name):
    return x5lib.encode(strings, FONT, b'')


def block(names):
    """a place block as port_scenes.py writes it (bank data version 11)"""
    pt, ps = struct.pack('>H', len(names)), b''
    for n in names:
        pt += struct.pack('>H', 2 + 2 * len(names) + len(ps) if n else 0)
        if n: ps += b''.join(struct.pack('>H', c) for c in n + [0])
    return pt + ps


def names_of(scen, rows):
    out = [codes(f'{scen} town {r} of the long names') for r in range(rows)]      # (longer than the bank's: the room test)
    out[5] = None                                   # a row with no name
    return out


def run(files, names, ext=False, limit=None, own=None, taken=()):
    with tempfile.TemporaryDirectory() as t:
        res, rep = P.banks('S2', files, names, os.path.join(t, 'out'), ext, limit, own, taken)
        got = {n: x5lib.X5(open(p, 'rb').read(), n) for n, p in res.items()}
    return got, rep


def main():
    # the place block's reader
    nm = [codes('Flagard'), None, codes('Flagard HQ')]
    assert P.block_names(b'\0\0\0\0' + block(nm), 4) == nm
    # the ids
    s1 = P.row_ids(173, False)
    assert s1[0] == (0, 0x20A) and s1[113] == (113, 0x27B) and s1[-1] == (172, 0x2B6), s1[-1]
    assert [i for r, i in s1 if r >= 169] == [0x2B3, 0x2B4, 0x2B5, 0x2B6]
    assert P.row_ids(173, True) == s1                                   # S1 never reaches 0x2D1
    s2 = P.row_ids(206, False)
    assert s2[-1] == (205, 0x2D7) and len(s2) == 206
    s2x = P.row_ids(206, True)
    assert len(s2x) == 199 and s2x[-1] == (198, 0x2D0), s2x[-1]         # rows 199-205 (0x2D1-0x2D7) left out
    # own_rows, shared_targets
    assert P.own_rows([{'x5': 7}, {'x5': 8}, {'x5': 7}, 'x'], {7: '_2T0007.BIN', 8: '_2T0008.BIN'}) == \
        {'_2T0007.BIN': [0, 2], '_2T0008.BIN': [1]}
    rep = ('X5A.BIN: field bank, dialogue 0x831.. shift +309; shared-range ids 7C7->986, 7DB->2B4 (2 appended); 38280 bytes\n'
           'X5B.BIN: field bank, dialogue 0x831.. shift +309; shared-range ids  (0 appended); 100 bytes\nfile 1 _2T0001.BIN 5')
    assert P.shared_targets(rep) == {0x986, 0x2B4}

    with tempfile.TemporaryDirectory() as t:
        def write(name, strings):
            p = os.path.join(t, name)
            open(p, 'wb').write(bank(strings, name))
            return p
        base = shared()
        odd = [list(s) for s in base]; odd[0x20A + 7] = codes('not the shared text') + [0]
        spells = [list(s) for s in base]
        for i in range(0x2B3, 0x35C): spells[i] = [0]
        for k in range(54): spells[0x2D1 + k] = codes(f'Spell {k}') + [0]
        files = {'_2T0001.BIN': write('_2T0001.BIN', base), '_2T0002.BIN': write('_2T0002.BIN', base),
                 '_2T0003.BIN': write('_2T0003.BIN', base), '_2T0004.BIN': write('_2T0004.BIN', odd),
                 '_2T0005.BIN': write('_2T0005.BIN', spells),
                 'X5OTHER.BIN': write('X5OTHER.BIN', base)}         # not a port bank (S3's own: left alone)
        names = names_of('S2', 206)
        names[9] = codes('Kanji') + [0x105]                                # a kanji code: left out
        names[10] = codes('Name') + [0x11, 0x02]                           # a control code: left out
        got, rep = run(files, names, taken={0x20A + 11})
        assert set(got) == {'_2T0001.BIN', '_2T0002.BIN', '_2T0003.BIN', '_2T0005.BIN'}, (set(got), rep)   # 0004 kept, X5OTHER not a port bank
        assert any('_2T0004.BIN' in l and 'kept' in l for l in rep), rep
        assert any('9-10' in l and 'kanji or control' in l for l in rep), rep
        assert any('rows 11 left out' in l for l in rep), rep
        y = got['_2T0001.BIN']
        for r in range(206):
            i = 0x20A + r
            if r in (9, 10, 11): assert text(y.strings[i]) == text(base[i]), r          # left out: the bank's own
            elif r == 5: assert P.strip(y.strings[i]) == [], r                          # no name: empty
            else: assert text(y.strings[i]) == f'S2 town {r} of the long names', (r, text(y.strings[i]))
        for i in list(range(0x20A)) + list(range(0x2D8, N_STR)):                         # the rest as it was
            assert P.strip(y.strings[i]) == P.strip(base[i]), hex(i)
        assert text(y.strings[0x2D7]) == 'S2 town 205 of the long names' and text(y.strings[0x2B3]) == 'S2 town 169 of the long names'   # the spill
        # EXTENDED_SPELLS: the spells' names from 0x2D1 stay, S2's rows up to 198 at 0x2B3-0x2D0
        got, rep = run({'_2T0005.BIN': files['_2T0005.BIN'], '_2T0001.BIN': files['_2T0001.BIN'],
                        '_2T0002.BIN': files['_2T0002.BIN']}, names_of('S2', 206), ext=True)
        y = got['_2T0005.BIN']
        assert text(y.strings[0x2D0]) == 'S2 town 198 of the long names' and text(y.strings[0x2B3]) == 'S2 town 169 of the long names'
        for k in range(54): assert text(y.strings[0x2D1 + k]) == f'Spell {k}', k
        assert any('left out: EXTENDED_SPELLS' in l for l in rep), rep
        # S1 (173 rows) with EXTENDED_SPELLS: every row, the last at 0x2B6
        got, rep = run({'_2T0001.BIN': files['_2T0001.BIN']}, names_of('S1', 173), ext=True)
        y = got['_2T0001.BIN']
        assert text(y.strings[0x2B6]) == 'S1 town 172 of the long names' and text(y.strings[0x2B7]) == text(base[0x2B7])
        # the room: every name passes LIMIT -> the bank's own rows first, then the others in row order as far as it fits
        full, _ = run({'_2T0001.BIN': files['_2T0001.BIN']}, names_of('S2', 206))
        whole = len(x5lib.compact(x5lib.encode(full['_2T0001.BIN'].strings, FONT, b''), '_2T0001.BIN')[0])
        own = {'_2T0001.BIN': [150, 190]}
        alone = len(x5lib.compact(open(files['_2T0001.BIN'], 'rb').read(), '_2T0001.BIN')[0])
        assert whole > alone + 400, (whole, alone)
        limit = (whole + alone) // 2
        got, rep = run({'_2T0001.BIN': files['_2T0001.BIN']}, names_of('S2', 206), limit=limit, own=own)
        y = got['_2T0001.BIN']
        put = [r for r in range(206) if r != 5 and text(y.strings[0x20A + r]) == f'S2 town {r} of the long names']
        assert 150 in put and 190 in put, put
        rest = [r for r in put if r not in (150, 190)]
        assert rest and rest == [r for r in range(206) if r not in (5, 150, 190)][:len(rest)], rest
        assert rest[-1] < 149, rest                                        # not all of them: the limit holds
        b = x5lib.compact(x5lib.encode(y.strings, FONT, b''), '_2T0001.BIN')[0]
        assert len(b) <= limit, (len(b), limit)
        assert any('within' in l and 'its own [150, 190] first' in l for l in rep), rep
        # own rows alone past the limit: the bank kept
        got, rep = run({'_2T0001.BIN': files['_2T0001.BIN']}, names_of('S2', 206), limit=100, own=own)
        assert not got and any('kept as they are' in l for l in rep), rep
    print('test_place_names: ok')


if __name__ == '__main__':
    main()
