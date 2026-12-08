"""Test of tools/data/spell_icons.py and the icon table of spells_block.py (Extended Spells phase 5). Reads the S3 disc's own ITEM_CG.DAT,
X011.BIN and X003.BIN from Work/S3 (game data, never in the repository); the PD's files are a planted stand-in (SYNTHETIC).
The check that matters is the READER's: the address a menu decompresses from, `entry + 0x12A48 + 0x2D0000` as 32-bit arithmetic (X011
x011_icon, X017 x017_icon ...), must hold the stream of the picture the plan names, for every id 0-112, once the build has put the
pictures at their address in _CART.BIN (cart_build's relocation).   python -I tools/data/test_spell_icons.py"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import spell_icons as si, spells_block as sb, lzss

CODE_ADDR = 0x22424000                     # cart_map.h CART_CODE_ADDR


def main():
    try:
        s3, pd, src = si.sources()
    except OSError as e:
        print('SKIP: the S3 files are not there:', e)
        return 0
    plan = si.read_plan()
    table, pics, rep, bad = si.build(plan, s3, None, src)
    assert not bad, bad
    assert len(table) == 128 and table[:74] == s3.table[:74], 'ids 0-73 are the game\'s own offsets'
    new = [i for i in range(74, 128) if table[i] & si.FLAG]
    assert new == [81, 82, 87, 97, 99, 103, 108], new
    assert len(pics) % 4 == 0 and len(pics) < 2600, len(pics)
    # the block with the table, then the file as cart_build lays it: 'code' padded, the block's sector, the pictures
    rows = sb.read_csv()
    block, texts, pbad, warn, s = sb.build(rows, None, None, None, table)
    assert not pbad, pbad
    assert struct.unpack_from('>H', block, sb.OFS_ICON_FLAG)[0] == 1 and len(block) == 2048
    code = bytes(0x3000)
    rows_off = len(code)
    rb = sb.relocate(block, CODE_ADDR + rows_off + sb.SECTOR)
    file = code + rb + pics
    ram = {'cg': (0x002D0000, s3.cg), 'cart': (CODE_ADDR, file)}

    def stream_at(a):
        for base, b in ram.values():
            if base <= a < base + len(b): return b[a - base:]
        raise AssertionError(f'the reader decompresses from {a:#x}: no memory there')

    def reader_pixels(entries, i):
        a = (entries[i] + 0x12A48 + 0x2D0000) & 0xFFFFFFFF            # x017_icon / x011's: the table, + 0x12A48, + 0x2D0000
        words, _ = lzss.decode(stream_at(a), 0)
        return b''.join(struct.pack('>H', w) for w in words)
    entries = list(struct.unpack_from('>128I', rb, sb.OFS_ICONS))
    assert all(not e & si.FLAG for e in entries), 'a marker left in the table'
    for i in range(74):
        assert reader_pixels(entries, i) == s3.pixels(i), i           # the game's own icons, as before
    n_game = n_rec = 0
    for i, r in plan.items():
        kind = (r['source'] or '').strip()
        if kind == 'game':
            assert reader_pixels(entries, i) == s3.pixels(int(r['value'])), (i, r['name']); n_game += 1
        elif kind == 'recipe':
            want = si.to_indices(src, si.RECIPES[r['value']](src))
            assert reader_pixels(entries, i) == want, (i, r['name']); n_rec += 1
            a = (entries[i] + 0x12A48 + 0x2D0000) & 0xFFFFFFFF
            assert CODE_ADDR + rows_off + sb.SECTOR <= a < CODE_ADDR + len(file) and a % 4 == 0, hex(a)
    for i, r in plan.items():
        if not (r['source'] or '').strip() and i != 74:
            assert entries[i] == 0, (i, 'no icon: the table entry is 0')
    # the recipes equal the owner's mockup (Work/art/spell_icon_mockup/icons_24x24), where it is there
    mock = 'P:/Projects/Modding - SF3 Project/Work/art/spell_icon_mockup/icons_24x24'
    checked = 0
    if os.path.isdir(mock):
        import pngio
        for i, nm in ((81, 'Doom'), (82, 'Endure'), (87, 'Teleport'), (97, 'Gravity'), (99, 'Storm_Breath'), (103, 'Megadrain'), (108, 'Bolt')):
            w, h, px, _ = pngio.read(os.path.join(mock, nm + '.png'))
            assert bytes(px) == reader_pixels(entries, i), nm
            checked += 1
    # a PD stand-in (SYNTHETIC: S3's own pictures given as the PD's 74-76): one the same as an S3 picture (no copy), one a new stream
    class PdCg(si.Cg):
        def __init__(self):
            self.cg, self.offs = s3.cg, s3.offs
            self.first = s3.first
            self.table = list(s3.table[:74]) + [s3.table[3], s3.table[57], s3.table[5]]
    pcg = PdCg()
    assert pcg.pixels(75) == s3.pixels(57)
    # make the PD's picture 75 differ so it must be copied: a recolour stream appended to its own file
    px = bytearray(s3.pixels(57)); px[10] ^= 1
    extra = si.encode(bytes(px))
    pcg.cg = s3.cg + extra
    pcg.table[75] = len(s3.cg) - pcg.first
    t2, p2, rep2, bad2 = si.build(plan, s3, pcg, src)
    assert not bad2, bad2
    assert t2[74] == s3.table[3] and not t2[74] & si.FLAG, 'PD spell 74 = an S3 picture: no copy'
    assert t2[75] & si.FLAG and p2[(t2[75] & 0x7FFFFFFF):(t2[75] & 0x7FFFFFFF) + len(extra)] == extra, 'PD spell 75 copied'
    assert any('the same as an S3 picture' in r for r in rep2)
    # refusals
    bp = dict(plan); bp[78] = dict(plan[78], source='recipe', value='nope')
    assert si.build(bp, s3, None, src)[3], 'unknown recipe'
    bp[78] = dict(plan[78], source='game', value='99')
    assert si.build(bp, s3, None, src)[3], 'a game spell past 73'
    bp[78] = dict(plan[78], source='stha', value='x')
    assert si.build(bp, s3, None, src)[3], 'another source'
    print(f'PASS: spell_icons: {n_game} game icons and {n_rec} recipes read back through the reader\'s arithmetic ({len(pics)} bytes of pictures), '
          f'{checked} equal to the owner\'s mockup, ids 0-73 unchanged, the PD branch (SYNTHETIC), 3 refusals')


if __name__ == '__main__':
    sys.exit(main())
