"""Test of tools/text/item_text.py's alternates (SF3_ITEM_TEXT_ALT, the PC's Item descriptions row): SYNTHETIC banks through banks_files
in each form; the table beside the folder gives every other form of each description and name, whichever form the bank holds, and every
bank has the icon block. With the player's S3 disc also its banks (--disc; skipped without one).
    python -I tools/text/test_item_text.py [--disc]"""
import os, shutil, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'data'), os.path.join(HERE, '..', 'disc')]
import x5lib, item_text as T
FORMS = ((0, True), (1, True), (2, True), (1, False), (2, False))         # the table's columns
ITEMS = {3: ('Test Blade', 'Sword - Critical +4'), 5: ('Test Claw', 'Glove - Attack +10, Cursed'), 9: ('Test Ring', 'Ring - Fire, Ice resist +20'),
         12: ('Test Rod', 'Rod - Dispel L1 if used'), 20: ('Test Herb', 'Herb - 10 HP')}


def made_bank(items):
    s = [[] for _ in range(T.NAME + T.ITEMS + 4)]
    for i, (name, desc) in items.items():
        s[T.NAME + i], s[T.DESC + i] = x5lib.text_to_codes(name), x5lib.text_to_codes(desc)
    return x5lib.encode(s, bytes(x5lib.BASE_GLYPHS * x5lib.BASE_GLYPH_SIZE))


def read_table(path):
    L = open(path, encoding='ascii').read().splitlines()
    assert L[0] == T.ALT_HEAD, L[:1]
    t = {}
    for l in L[1:]:
        k, i, *v = l.split(' ')
        assert len(v) == len(FORMS), l
        f = lambda h: () if h == '-' else tuple(int(h[a:a + 4], 16) for a in range(0, len(h), 4))
        t.setdefault((k, int(i)), []).append([f(v[0])] + [f(v[0]) if q == '=' else f(q) for q in v[1:]])
    return t


def check(files, out, what):
    """banks_files in each setup a PC install can have; every text of every bank found again in every form"""
    block = T.icon_block([bytes([k + 1]) * 256 for k in range(8)])
    T.block_for = lambda *a, **k: (block, 'test icons')
    n = 0
    plain = {name: x5lib.X5(open(p, 'rb').read(), name).strings for name, p in files.items()}
    for sw in ([], ['RESISTANCE_ICONS'], ['WEAPON_TEXT=1'], ['WEAPON_TEXT=2']):
        spec, mode = T.switch_spec(sw), int(sw[0][-1]) if sw and '=' in sw[0] else 0
        assert T.parse_spec(spec) == (mode, True), (sw, spec)
        o = os.path.join(out, 'run%d%d' % (len(sw), mode))
        res, _ = T.banks_files(files, spec, None, o)
        assert set(res) == set(files), (what, sw, 'a bank without the icons')
        t = read_table(T.alt_path(o))
        for name, p in res.items():
            now = x5lib.X5(open(p, 'rb').read(), name)
            assert now.kanji_count and open(p, 'rb').read().find(T.ICON_MAGIC) > 0, name
            for c, (m, icons) in enumerate(FORMS):
                want = T.transform(plain[name], m, icons)[0] if m else plain[name]
                for i in range(T.ITEMS):
                    for kind, base in (('D', T.DESC), ('N', T.NAME)):
                        have = T._cut(now.strings[base + i])
                        got = next((r[c] for r in t.get((kind, i), ()) if have in r), have)
                        assert got == T._cut(want[base + i]), (what, sw, name, kind, i, (m, icons), x5lib.codes_to_text(list(got)))
                        n += 1
    return n


def main():
    os.environ.pop(T.ALT_ENV, None)
    assert T.switch_spec([]) == '' and T.switch_spec(['WEAPON_TEXT=2']) == '2', 'the Saturn\'s build has no step of its own'
    tmp = tempfile.mkdtemp(prefix='itemtext_')
    try:
        p = {}
        for name, items in (('X5ONE.BIN', ITEMS), ('X5TWO.BIN', {**ITEMS, 3: ('Test Blade', 'Sword - Counter +2')})):
            p[name] = os.path.join(tmp, name)
            open(p[name], 'wb').write(made_bank(items))
        os.environ[T.ALT_ENV] = '1'
        n = check(p, tmp, 'made')
        print(f'PASS: item_text alternates: {n} texts of made banks, every form from every form')
        if '--disc' in sys.argv:
            try: disc = [(a, d) for a, _, d in x5lib.iter_x5('S3')]
            except Exception as e:
                print('SKIP: no S3 disc:', e); return
            p = {}
            for a, d in disc[::12]:
                if not T.is_bank(d) or x5lib.X5(d, a).kanji_count: continue
                p[a] = os.path.join(tmp, a)
                open(p[a], 'wb').write(d)
            print(f'PASS: item_text alternates: {check(p, os.path.join(tmp, "disc"), "disc")} texts of {len(p)} banks of the S3 disc' if p
                  else 'SKIP: no translated bank on the S3 disc')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    main()
