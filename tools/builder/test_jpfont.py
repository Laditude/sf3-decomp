"""Tests for jpfont.py (standard library only): python tools/builder/test_jpfont.py (prints OK).
Every font and bank here is made by hand: no glyph or byte from a disc."""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import jpfont as J

BLOCK = [0xFF00] * 12


def font(maker):
    out = bytearray()
    for c in range(0x20, 0x100):
        w, rows = maker(c)
        out += struct.pack('>H12H', w, *rows)
    return bytes(out)


def jp_maker(c):
    if c in (0x24, 0x40, 0x3E) or 0x80 <= c <= 0x84:          # the JP set's gaps: solid blocks
        return 9, BLOCK
    if c == 0x20:
        return 9, [0] * 12
    if c == 0x54:                                             # 'T': ink 9 wide, so its advance must grow past the English 6
        return 9, [0xFF80] + [0x0800] * 11
    if c == 0x49:                                             # 'I': narrow ink, the English advance stays
        return 9, [0x4000] * 12
    if c == 0x3B:                                             # ';': a real-looking JP glyph, which JF3 2A still replaces by the English record
        return 9, [0xFFFF] + [0] * 11
    return 9, [(((c & 0x1F) | 1) << 11) & 0xFFFF] + [0] * 11


def en_maker(c):
    return 6 if c != 0x20 else 4, [(c << 8) & 0xFFFF] + [1] * 11


JP, EN = font(jp_maker), font(en_maker)


def rec(f, c):
    return f[(c - 0x20) * 26:(c - 0x20) * 26 + 26]


blk, widths = J.make_block(JP, EN)
assert len(blk) == 5824 and len(widths) == 224
# a gap takes the English record whole (shape and width), also for the star and arrows
for c in (0x24, 0x40, 0x3E, 0x80, 0x84):
    assert rec(blk, c) == rec(EN, c), hex(c)
# the owner's JF3 2A: ';' and '<' are the English font's records, whole (shape and width)
for c in (0x3B, 0x3C):
    assert rec(blk, c) == rec(EN, c), hex(c)
# a JP glyph keeps its shape; its advance is the English one EXACTLY (the owner's JF3 1A: variant (e), the build's only behaviour)
assert rec(blk, 0x41)[2:] == rec(JP, 0x41)[2:] and widths[0x41 - 0x20] == 6
assert rec(blk, 0x54)[2:] == rec(JP, 0x54)[2:] and widths[0x54 - 0x20] == 6, 'no widening: the English 6, though the ink is 9'
assert widths[0x49 - 0x20] == 6
assert widths == J.widths_of(EN)[:len(widths)] and widths == J.widths_of(EN), 'every advance is the English one'
# the developer's comparison (jpfont_overflow.py --widen) keeps variant (c): the advance grows where the ink would touch
wblk, wwidths = J.make_block(JP, EN, widen=True)
assert wwidths[0x54 - 0x20] == 10 and wwidths[0x3B - 0x20] == 6 and wwidths[0x3C - 0x20] == 6
assert widths[0x20 - 0x20] == 4
# codes above 0x7E take the English advance
assert widths[0xA1 - 0x20] == 6
st = J.stats(JP, EN)
assert st['gaps_filled'] == [0x24, 0x3E, 0x40, 0x80, 0x81, 0x82, 0x83, 0x84] and st['widened'] == [], 'nothing widened'
assert 0x54 in J.stats(JP, EN, True)['widened']

# a text bank: hdr[0] = RAM + 0x30 (layout S2); only the 5,824 font bytes change
bank = bytearray(0x1000)
struct.pack_into('>12I', bank, 0, J.RAM + 0x30, 0, 0, J.RAM + 0x30 + 5824, 0, 0, J.RAM + 0x800, 0, 0, J.RAM + 0xC00, 0, 0)
bank[0x30:0x30 + 5824] = EN
bank[0x30 + 5824:0x40 + 5824] = b'\xAA' * 16
new = J.apply_to_bank(bytes(bank), JP)
assert len(new) == len(bank) and new[:0x30] == bank[:0x30] and new[0x30 + 5824:] == bank[0x30 + 5824:]
assert new[0x30:0x30 + 5824] == blk and J.bank_font(new) == blk
assert J.jp_block_from_x5(bytes(bank)) == EN, 'the S2 layout carries its font as is'

# Scenario 1's layout: 9-word header, 28-byte records (13 rows, the first blank for the Latin letters)
s1 = bytearray(0x3000)
struct.pack_into('>9I', s1, 0, J.RAM + 0x24, 0, 0, J.RAM + 0x2400, 0, 0, J.RAM + 0x2C00, 0, 0)
recs = bytearray()
for c in range(0x20, 0x20 + 224):
    w, rows = jp_maker(c)
    recs += struct.pack('>H13H', w, 0, *rows) if c < 0x7F else struct.pack('>H13H', 5, 0xFFFF, *([0xFFFF] * 12))
s1[0x24:0x24 + len(recs)] = recs
struct.pack_into('>II', s1, 0x2400, J.RAM + 0x2800, J.RAM + 0x2900)           # context 0: leaves, tree
got = J.jp_block_from_x5(bytes(s1))
assert len(got) == 5824 and all(rec(got, c)[2:] == rec(JP, c)[2:] for c in range(0x20, 0x7F)), 'one row lower brought to the cell'
assert J._is_block(rec(got, 0xA1)), 'a non-Latin code of Scenario 1 is left as a gap'
try:
    J.apply_to_bank(bytes(s1), JP)
    raise AssertionError('an S1-layout bank takes no font')
except J.FontError:
    pass
try:
    J.jp_block_from_x5(b'\0' * 0x40)
    raise AssertionError('not a bank')
except J.FontError:
    pass

# the discs: the first linked ORIGINAL Japanese disc, never a translated image or the US Scenario 1
ok = lambda slot, tr, reg: {'state': 'ok', 'slot': slot, 'translated': tr, 'region': reg, 'track1': slot + '.bin'}
assert J.find_japanese_disc({'S3': ok('S3', False, 'Japan'), 'S2': ok('S2', False, 'Japan')}) == ('S3', 'S3.bin')
assert J.find_japanese_disc({'S3': ok('S3', True, 'Japan'), 'S2': ok('S2', False, 'Japan')}) == ('S2', 'S2.bin')
assert J.find_japanese_disc({'S1': ok('S1', False, 'USA'), 'S3': ok('S3', True, 'Japan')}) is None
assert J.find_japanese_disc({}) is None

# the build's file
import tempfile
with tempfile.TemporaryDirectory() as d:
    p = J.save_block(os.path.join(d, 'sub', 'jp.bin'), JP)
    assert J.load_block(p) == JP
    os.environ[J.ENV] = p
    assert J.load_block() == JP
    del os.environ[J.ENV]
    assert J.load_block() is None

# the plan: the Text Font item (Core > Translation) with the choice japanese_english needs an original Japanese disc; the default needs nothing
import catalog
cat = catalog.load()
assert not cat.problems, cat.problems
m = cat.items['text-font']
assert m['core'] and [c['value'] for c in m['settings'][0]['choices']] == ['translation', 'japanese_english']
assert m['settings'][0]['choices'][1]['needs_linked'] == 'jp-original'


def plan(pick, tr, patch=False):
    d = {'state': 'ok', 'slot': 'S3', 'path': 's3.cue', 'track1': 's3.bin', 'translated': tr, 'region': 'Japan', 'game': 'S3', 'name': 'Scenario 3'}
    sel = {'template': 'definitive', 'settings': {'text-font': {'font': pick}}}
    return catalog.plan(cat, sel, {'discs': {'S3': d}, 'patch': {'state': 'ok', 'items': []} if patch else {}, 'recipes': {}, 'layouts': {}})


bad = lambda p: [i for i in p['issues'] if i['level'] == 'bad' and i.get('item') == 'text-font']
assert 'text-font' in plan('translation', True)['on'] and not bad(plan('translation', True))
assert 'jp-original' in plan('translation', False)['linked'] and 'jp-original' not in plan('translation', True)['linked']
assert not bad(plan('japanese_english', False)), 'an original Japanese disc linked: available'
b = bad(plan('japanese_english', True))
assert len(b) == 1 and 'Japanese English' in b[0]['text'] and 'original Japanese disc' in b[0]['text'], b
print('OK')
