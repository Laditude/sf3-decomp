"""Extended Spells phase 5 (docs/EXTENDED_SPELLS.md 15): the menus' readers on planted spells, in sh2emu (funcdiff's Runner, as
emu/ext_spells_behaviour_test.py) on a REAL battle state of the original disc (Work/states GS-9203_V1.001 b10.state5, the owner's own play).

    python -I emu/ext_spells_menu_test.py build       the builds (switch on: X003 X002 X013 X017 X011 X021 X008) in OUT/np_on
    python -I emu/ext_spells_menu_test.py [CASE ...]  the checks (cases: icon view names)

SYNTHETIC, in every line: the cartridge holds the build's own spell block (tools/data/spells_block.py: the owner's rows 77-112, the menu icon
table) and its pictures, laid out as cart_build.py lays _CART.BIN (the block's sector at the code block's file offset, the pictures after it,
the table relocated); the units' spell slots are planted over the real state (ids 77+ that no game unit has). The reference of an
icon is the picture itself: the 576 bytes the reader decompressed into 0x060BE480 must equal the plan's picture (a game spell's, or the recipe's).
Cases:
- icon: X017's x017_icon (ORIG 0x0608A28C, kind 1 = a spell) for every id 0-112: the decompressor's source address, and the 576 bytes it wrote;
  the same ids on the ORIGINAL disc module for 0-73 (the switch alone changes nothing: same source address and bytes);
- view: X017s x017_spells_view (ORIG 0x06089884, the status pages spell list: icons, names, level marks) for a unit holding four planted
  spells: the four icons (the bytes at 0x060BE480 after each icon call, as the decompressor's calls say) and the four names (X003's
  x003_text_at calls: message 0x2D1 + id - 74, the PD's three 74-76 included);
- names: X011's x011_spell_mp and X021's (the magic menu's name and MP) for planted entries: the name message, and the description windows'
  message by SPELL_DESC_MSG (x011's x011_desc_open reads 0x307 + id - 74).
Exit 0 when every check passes; prints one line a check."""
import os, sys, subprocess, struct
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..'))
WORK = os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
OUT = os.environ.get('XS6_OUT', 'D:/SF3Sync/tmp/xs6')
os.environ.setdefault('TMP', OUT)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'data')]
import ext_spells_behaviour_test as B

B.OUT = OUT
B.MODS = {'X013': 0x06080000, 'X003': 0x06036800, 'X002': 0x0602A000, 'X017': 0x06088000, 'X011': 0x06068000, 'X021': 0x06068000,
          'X008': 0x06054500}
SPELL_ICONS_AT = 0x06038898                      # registry_spells.h SPELL_ICONS_AT: x003_spell_icons
BLOCK, CODE_ADDR, IDBYTE = 0x22420000, 0x22424000, 0x24FFFFFF
ICON_BUF = 0x060BE480
X017_ICON, X017_VIEW = 0x0608A28C, 0x06089884
TEXT_AT, DECOMP = None, 0x06012FF8
check = B.check


def build():
    py = sys.executable
    r = subprocess.run([py, '-I', ROOT + '/tools/decomp/build_modules.py', '--opt', 'EXTENDED_SPELLS', '--out', OUT + '/np_on'] + list(B.MODS), cwd=ROOT)
    if r.returncode: sys.exit(r.returncode)
    print('RESULT PASS (builds)')


def image():
    """(the cartridge file's bytes as cart_build lays them, the block's bytes at SPELL_ROWS, the plan's expected pixels {id: bytes}, ids, the S3 Cg)"""
    import spell_icons as si, spells_block as sb
    s3, pd, src = si.sources()
    plan = si.read_plan()
    table, pics, rep, bad = si.build(plan, s3, None, src)
    assert not bad, bad
    block, texts, pbad, warn, s = sb.build(sb.read_csv(), None, None, None, table)
    assert not pbad, pbad
    code = bytes(0x3000)
    rb = sb.relocate(block, CODE_ADDR + len(code) + sb.SECTOR)
    want = {i: s3.pixels(i) for i in range(74)}
    for i, r in plan.items():
        k = (r['source'] or '').strip()
        if k == 'game': want[i] = s3.pixels(int(r['value']))
        elif k == 'recipe': want[i] = si.to_indices(src, si.RECIPES[r['value']](src))
    return code + rb + pics, rb, want, s3, plan


class Rig(B.Rig):
    def __init__(self):
        super().__init__()
        t = self.F.jump_target(self.on['X003'], B.MODS['X003'], SPELL_ICONS_AT)
        B.HELPERS.add(SPELL_ICONS_AT)
        if t is not None: B.HELPERS.add(t)
        self.file, self.rb, self.want, self.s3, self.plan = image()
        self.text_at = 0x060390B0                   # x003_text_at's body (the call's target in the build)
        self.x011 = open(f'{WORK}/S3/X011.BIN', 'rb').read()

    def setup_menu(self, plant=(), on=True):
        """the cartridge (the file, the block, the ID byte), ITEM_CG.DAT where the game loads it, X011 (its data word 4 is the game's table)"""
        R = self.R
        R.fixed = [(a + i, b) for a, d in plant for i, b in enumerate(d)]
        R.stub(B.RANDOM, [0])
        base = [(0x002D0000, self.s3.cg), (0x06068000, self.x011)]
        if on:
            base += [(CODE_ADDR, self.file), (BLOCK, self.rb)]
            R.fixed += [(IDBYTE, 0x5C)]
        self.menu_loads = base

    def go(self, mod, which, fn, args):
        R = self.R
        r = self.run(mod, which, fn, args)
        return r

    def run(self, mod, which, fn, args, module=None):
        R = self.R
        R.base = B.MODS[mod]
        data = self.orig[mod] if which == 'orig' else self.on[mod]
        R.end = R.base + len(data)
        R.extra = self.ovl[mod] if which == 'on' else []
        R.loads = list(self.menu_loads)
        if which == 'on':
            for m in ('X002', 'X003'):
                if m != mod: R.loads += self.base_loads[m]
        if mod == 'X011': R.loads = [x for x in R.loads if x[0] != 0x06068000]
        return R.run(data, fn, args)


def decomp_calls(res):
    return [c for c in res[2] if c[0] == DECOMP]


def pixels_at(rig, a):
    """what 1ST's decompressor makes of the stream at a: the planted memory is the ITEM_CG.DAT (0x002D0000) and the cartridge file"""
    import lzss
    for base, b in ((0x002D0000, rig.s3.cg), (CODE_ADDR, rig.file)):
        if base <= a < base + len(b):
            words, _ = lzss.decode(b[a - base:], 0)
            return b''.join(struct.pack('>H', w) for w in words)
    return None


def case_icon(rig):
    print('icon: x017_icon (kind 1) for every id', flush=True)
    rig.setup_menu()
    ok_all, n = True, 0
    for i in sorted(rig.want):
        res = rig.run('X017', 'on', X017_ICON, [0x060C8000, 0x060C8100, i, 30, 40, 1, 0])
        dc = decomp_calls(res)
        got = pixels_at(rig, dc[-1][1][0]) if dc else None
        ok = bool(dc) and dc[-1][1][1] == ICON_BUF and got == rig.want[i]
        if not ok:
            ok_all = False
            check(f'id {i}', False, f'decompress calls {[tuple(hex(v) if isinstance(v, int) else v for v in c[1]) for c in dc]} equal {got == rig.want[i]} result {res[0]}')
        n += 1
    check(f'every id with a picture ({n} ids, 0-73 and the plan): the stream x017_icon hands the decompressor, decoded, equals the plan picture', ok_all)
    both = True
    for i in range(0, 74, 7):
        a = rig.run('X017', 'orig', X017_ICON, [0x060C8000, 0x060C8100, i, 30, 40, 1, 0])
        b = rig.run('X017', 'on', X017_ICON, [0x060C8000, 0x060C8100, i, 30, 40, 1, 0])
        if decomp_calls(a) != decomp_calls(b) or a[1] != b[1]:
            both = False; check(f'game id {i} on the disc module', False)
    check('game ids 0, 7 .. 70: the switch-on module reads the same stream and writes the same as the disc module', both)


def case_view(rig):
    print('view: x017_spells_view for a unit holding four planted spells', flush=True)
    ids = [78, 81, 87, 112]      # castable rows only (a row whose +3 is not 0, as 99 Storm Breath, is not listed)
    rec = 0x06033BE0
    R = rig.R
    pl = bytearray(8)
    for k, v in enumerate(ids): pl[2 * k], pl[2 * k + 1] = v, 1 + k       # the id a byte at +36 +2k, its level the next byte
    rig.setup_menu(plant=[(rec + 36, bytes(pl))])
    res = rig.run('X017', 'on', X017_VIEW, [0x060C9000, 0, 1, 1])
    dc = decomp_calls(res)
    tx = [c for c in res[2] if c[0] == rig.text_at]
    names = [c[1][0] for c in tx if c[1][0] != 0x9A]
    check('four icons decompressed', len(dc) >= 4, f'{len(dc)} decompress calls, result {res[0]}')
    ok = [pixels_at(rig, c[1][0]) == rig.want[i] for c, i in zip(dc[:4], ids)]
    check(f'icons of {ids}: the decoded streams equal the plan pictures', all(ok), str(ok))
    want_names = [(0x2D1 + i - 74) if i >= 74 else 0x4D2 + i for i in ids]
    check(f'names {want_names}', names[:4] == want_names, f'got {names[:6]}')


def be32(v): return struct.pack('>I', v & 0xFFFFFFFF)


def case_names(rig):
    print('names: X011 x011_spell_mp (the magic menu entry: name) and x011_desc (the description window)', flush=True)
    SP_MP, SP_DESC = 0x06068E9C, 0x06069360
    MENU = 0x060C8000
    ok_n = ok_d = same = True
    for i in range(0, 113):
        if i not in rig.want: continue
        plant = [(0x0606F790, be32(i) + be32(1)), (0x0606F428, be32(2)), (0x0606F1A0, be32(0x060C9000)), (MENU + 0xDC, be32(1))]
        want_n = (0x2D1 + i - 74) if i >= 74 else 0x4D2 + i
        want_d = (0x307 + i - 74) if i >= 74 else 0x35C + i
        rig.setup_menu(plant=plant)
        r = rig.run('X011', 'on', SP_MP, [0x060C9000, 0, 0, 0])
        got = [c[1][0] for c in r[2] if c[0] == rig.text_at]
        if got[:1] != [want_n]: ok_n = False; check(f'name of {i}', False, f'{got} want {want_n}')
        r = rig.run('X011', 'on', SP_DESC, [MENU, 0])
        got = [c[1][0] for c in r[2] if c[0] == rig.text_at]
        if got[:1] != [want_d]: ok_d = False; check(f'description of {i}', False, f'{got} want {want_d} {r[0]}')
        if i < 74 and i % 9 == 0:
            for fn, a in ((SP_MP, [0x060C9000, 0, 0, 0]), (SP_DESC, [MENU, 0])):
                o = rig.run('X011', 'orig', fn, a); n = rig.run('X011', 'on', fn, a)
                if o[1] != n[1] or [c for c in o[2] if c[0] == rig.text_at] != [c for c in n[2] if c[0] == rig.text_at]:
                    same = False; check(f'game id {i} {fn:#x} disc vs build', False)
    check('x011_spell_mp: the name message of every id 0-112 with a picture is SPELL_NAME_MSG (0x4D2 + id below 74, 0x2D1 + id - 74 from there)', ok_n)
    check('x011_desc (state 2): the description message is SPELL_DESC_MSG (0x35C + id below 74, 0x307 + id - 74)', ok_d)
    check('the game ids: the switch-on module equals the disc module in writes and text calls', same)


CASES = {'icon': case_icon, 'view': case_view, 'names': case_names}


def main():
    if len(sys.argv) > 1 and sys.argv[1] == 'build':
        return build()
    rig = Rig()
    for name in (sys.argv[1:] or list(CASES)):
        CASES[name](rig)
    print('RESULT ' + ('PASS' if not B.FAIL else f'FAIL {B.FAIL}'))
    return 1 if B.FAIL else 0


if __name__ == '__main__':
    sys.exit(main())
