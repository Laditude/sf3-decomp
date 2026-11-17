"""Phase 5 check of OPT_EXTENDED_SPECIALS (docs/EXTENDED_SPECIALS.md section 6): the names of the specials past 255, in
sh2emu.

    python -I tools/decomp/ext_specials_names_test.py DIR_ON [--battle STATE] [--field STATE]

DIR_ON: build_modules.py --pack output of X003, X013, X017 built with --opt EXTENDED_SPECIALS. The specials block is
tools/data/specials_block.py's from the merged tables, the names read from the player's discs at the test's run (Flame
Prison from S2's bank, Demon Call from S1's: specials.csv's S2_id / S1_id); no disc text is kept anywhere.

1. X003 alone, the ORIGINAL (the disc's) and the switch-on X003 on the same memory: 1ST, the block, a battle text bank
   of the S3 disc the user's states run (X5BTL304.BIN, whose message 0x89D is the battle's special banner, "{code 24}"):
   - x003_msg_to(0x71B + i), i = 0-255 (SPEC_NAME_MSG(i) is 0x71B + i): the same codes in both;
   - message 0x89D expanded (x003_open, x003_expand: the argument of type 7 is the special, X003 code 24): the same codes
     for 0-255; 0x100 and 0x101 print Flame Prison and Demon Call with the switch on (the original: messages 0x81B /
     0x81C, the first weapon types' names);
   - the marks: x003_msg_to(0x6900 / 0x6901) the names, 0x6902 (no row) and 0x6BFF the empty text, and with the block
     cleared (no names) 0x6901 too; the first reader (x003_open + x003_code) answers a mark;
   - export 18 (x003_print_msg, what X017 and X014 call) of SPEC_NAME_MSG(0x101): Demon Call into the code buffer.
2. PLANTED (SYNTHETIC data on the user's real S3 states): Synbios (unit 0) is given Demon Call (0x101) as a learnt class
   special: his record's byte 0x01 in his weapon type's first slot (the other two and the weapon's own special cleared),
   the block's bits for it 1. With the switch-on X003, X013 (and X017):
   - listed: x013_specials gives [0x101];
   - the class page (field state, X017 resident: the switch-on X017 written over it): x017_page_class with X003's drawing
     (x003_print_codes) stubbed, the text it prints in the specials row (x 4, y 113): Demon Call;
   - the battle banner (battle state, the disc's X014 written in as the combat scene loads it): X003 export 23 (the
     argument 0x101, type 7, as x014_cmd_attack passes the special a side shows) and x014_banner(0x89D, 25): the text
     printed is Demon Call;
   and the same with the disc's X003, X013, X017: the weapon type's name (message 0x71B + 0x101 = 0x81C).
Exits 1 on any difference.
"""
import os, re, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'data'),
                os.path.join(ROOT, 'tools', 'text')]
from sh2emu import SH2
import specials_block, x5lib
import ext_specials_class_test as ect
from common import disc

BASE = 0x06036800
BLOCK = int(__import__('re').search(r'define SPEC_BLOCK_ADDR\s+(0x[0-9A-Fa-f]+)',
            open(os.path.join(ROOT, 'decomp', 'include', 'registry_specials.h')).read()).group(1), 16)   # registry_specials.h SPEC_BLOCK_ADDR
STACK, BUF, RAW = 0x060FFFF0, 0x06201000, 0x06202000
A_MSG_TO, A_EXPAND, A_OPEN, A_CODE = 0x06039C94, 0x060398B4, 0x060392F0, 0x060392CC
A_ARGS_CLEAR, A_ARG_SET, A_PRINT_MSG, A_PRINT_CODES = 0x060397D4, 0x060397F8, 0x060390B0, 0x06038F88
EXPORT_ARG_SET = 0x06036914                               # export 23 (X014's x003_msg_arg_set)
TEXT_BUF, TEXT_N = 0x0603C660, 0x0603C64C
BANNER, BANNER_STATE = 0x0608A7C4, 0x06099E60             # X014's x014_banner(msg, n), its state word
MARK = 0x6800                                             # SPEC_NAME_MARK
DEMON_CALL, FLAME_PRISON = 0x101, 0x100
X014_BASE, X017_BASE = 0x06088000, 0x06088000


def moved(dir_, module, addr):
    """the address of a function's code in a packed build: its slot, or where the report says it moved"""
    rep = os.path.join(dir_, module + '.BIN.txt') if dir_ else ''
    if rep and os.path.exists(rep):
        m = re.search(r'^%08X\s.*-> moved ([0-9A-F]{8})' % addr, open(rep, encoding='utf-8').read(), re.M)
        if m: return int(m.group(1), 16)
    return addr


class X3:
    """X003 alone: 1ST, the module, a text bank at 0x00200000, the block"""
    def __init__(self, data, text, first, block):
        c = self.cpu = SH2()
        c.map(0x06004000, 0x1F000, first)
        c.map(0x06036000, 0x8000, b'\0' * 0x800 + data)
        c.map(0x00200000, 0x20000, text)
        c.map(0x060F0000, 0x10000)
        c.map(BUF & ~0xFFFF, 0x10000)
        c.write_bytes(BLOCK, block)
        c.stubs[0x0602A084] = lambda cpu: cpu.r.__setitem__(0, BUF + 0x800)   # x002_record (codes 17, 18 only)

    def call(self, a, *args): return self.cpu.call(a, *args, sp=STACK)

    def codes(self, a, n=60):
        out = []
        while len(out) < n and self.cpu.rw(a + 2 * len(out)): out.append(self.cpu.rw(a + 2 * len(out)))
        return out

    def msg(self, m):
        for i in range(60): self.cpu.ww(BUF + 2 * i, 0xEEEE)
        self.call(A_MSG_TO, m, BUF)
        return self.codes(BUF)

    def banner_text(self, sp):
        """message 0x89D expanded with the argument (sp, type 7): the code buffer"""
        self.call(A_ARGS_CLEAR)
        self.call(A_ARG_SET, sp, 7)
        self.call(A_OPEN, 0x89D)
        self.cpu.wl(TEXT_N, 0)
        self.call(A_EXPAND)
        return [self.cpu.rw(TEXT_BUF + 2 * i) for i in range(self.cpu.rl(TEXT_N) & 0xFF)]

    def first_reader(self, m):
        self.call(A_OPEN, m)
        out = []
        for _ in range(40):
            v = self.call(A_CODE) & 0xFFFF
            if not v: break
            out.append(v)
        return out


def text(codes): return x5lib.codes_to_text(list(codes) + [0])


def part1(dir_on, block, names, bad, out):
    d3, s3 = disc('S3'), x5lib.DISCS['S3']
    first = d3.read('1ST.BIN')
    iso, files = x5lib.disc_files(s3)
    e = next(f for f in files if f['name'] == 'X5BTL304.BIN')
    bank = iso.read(e['lba'], e['size'])
    orig = X3(d3.read('X003.BIN'), bank, first, block)
    on = X3(open(os.path.join(dir_on, 'X003.BIN'), 'rb').read(), bank, first, block)
    n = sum(orig.msg(0x71B + i) == on.msg(0x71B + i) and bool(orig.msg(0x71B + i)) for i in range(256))
    if n != 256: bad.append(f'x003_msg_to(0x71B + i): {n} of 256 equal')
    out.append(f'  x003_msg_to(0x71B + i), i = 0-255: {n} of 256 names equal the original\'s')
    n = 0
    for i in range(256):
        a, b = orig.banner_text(i), on.banner_text(i)
        if a == b and len(a) > 1: n += 1
        else: bad.append(f'banner of {i:#x}: original {text(a)!r}, switch-on {text(b)!r}')
    out.append(f'  message 0x89D (the banner, code 24) with the argument i = 0-255: {n} of 256 equal the original\'s '
               f'(e.g. 0x01 {text(on.banner_text(1))!r}, 0xFF {text(on.banner_text(0xFF))!r})')
    for sp in (FLAME_PRISON, DEMON_CALL):
        a, b = orig.banner_text(sp), on.banner_text(sp)
        want = names[sp]
        ok = b[:-1] == want and b[-1:] == [0]
        out.append(f'  {"ok " if ok else "BAD"} banner of {sp:#x}: switch-on {text(b)!r}; the original printed {text(a)!r} '
                   f'(message {0x71B + sp:#x})')
        if not ok: bad.append(f'banner of {sp:#x}: {b} want {want} + [0]')
        if a[:-1] != orig.msg(0x71B + sp): bad.append(f'the original\'s banner of {sp:#x} is not message 0x71B + id')
    chk = [(MARK + FLAME_PRISON, names[FLAME_PRISON], 'mark 0x6900 (Flame Prison)'),
           (MARK + DEMON_CALL, names[DEMON_CALL], 'mark 0x6901 (Demon Call)'),
           (MARK + 0x102, [], 'mark 0x6902 (no row): the empty text'), (0x6BFF, [], 'mark 0x6BFF: the empty text')]
    for m, w, what in chk:
        g = on.msg(m)
        out.append(f'  {"ok " if g == w else "BAD"} x003_msg_to: {what}: {text(g)!r}')
        if g != w: bad.append(f'{what}: {g}')
    g = on.first_reader(MARK + DEMON_CALL)
    out.append(f'  {"ok " if g == names[DEMON_CALL] else "BAD"} the first reader (x003_open + x003_code) of 0x6901: {text(g)!r}')
    if g != names[DEMON_CALL]: bad.append(f'first reader: {g}')
    for i in range(60): on.cpu.ww(TEXT_BUF + 2 * i, 0xEEEE)
    on.call(A_ARGS_CLEAR)
    on.cpu.stubs[moved(dir_on, 'X003', A_PRINT_CODES)] = lambda cpu: cpu.r.__setitem__(0, 0)
    on.call(A_PRINT_MSG, MARK + DEMON_CALL, 0, 0, 0)
    g = on.codes(TEXT_BUF)
    out.append(f'  {"ok " if g == names[DEMON_CALL] else "BAD"} export 18 (x003_print_msg) of 0x6901: the code buffer {text(g)!r}')
    if g != names[DEMON_CALL]: bad.append(f'x003_print_msg: {g}')
    on.cpu.write_bytes(BLOCK, bytes(len(block)))
    g = on.msg(MARK + DEMON_CALL)
    out.append(f'  {"ok " if g == [] else "BAD"} the block cleared (no file): mark 0x6901 is the empty text')
    if g: bad.append(f'cleared block: {g}')


def capture_prints(m, addrs):
    """x003_print_codes stubbed (its slot and its code): each call's (x, y, codes)"""
    got = []

    def f(cpu):
        p, cs = cpu.r[4], []
        while len(cs) < 60 and cpu.rw(p + 2 * len(cs)): cs.append(cpu.rw(p + 2 * len(cs)))
        got.append((cpu.r[6] - (1 << 32) if cpu.r[6] & 0x80000000 else cpu.r[6], cpu.r[7], cs))
        cpu.r[0] = 0
    for a in set(addrs): m.c.stubs[a] = f
    return got


def plant(m):
    """Synbios: his weapon type's first special 0x01 (learnt), the other two and the weapon's own cleared -> k"""
    r = m.rec(0)
    k = 3 * m.call(ect.WEAPON_SLOT, 0)
    m.c.wb(r + 0x38 + k, 0x01); m.c.wb(r + 0x39 + k, 0); m.c.wb(r + 0x3A + k, 0)
    m.c.wb(r + 0xAE, 0)
    return k


def part2(dir_on, battle, field, rows, chars, names, bad, out):
    d3 = disc('S3')
    for tag, src in (('switch on', dir_on), ('original', None)):
        rd = (lambda n: open(os.path.join(src, n + '.BIN'), 'rb').read()) if src else (lambda n: d3.read(n + '.BIN'))
        want = names[DEMON_CALL] if src else None
        out.append(f'  {tag}:')
        # the class page, field
        m = ect.Machine(field, {n: rd(n) for n in ('X003', 'X013')})
        if m.c.read_bytes(X017_BASE, 0x200) != d3.read('X017.BIN')[:0x200]: bad.append('X017 not resident in the field state')
        m.c.write_bytes(X017_BASE, rd('X017'))
        k = plant(m)
        ids = list(chars.get(0, [0] * 12)); ids[k] = DEMON_CALL
        blk, prob = specials_block.block_bytes(rows, {**chars, 0: ids}, names)
        bad += prob
        m.c.write_bytes(BLOCK, blk)
        lst = m.specials(0, 3)
        exp_list = [DEMON_CALL] if src else [0x01]
        out.append(f'    {"ok " if lst == exp_list else "BAD"} x013_specials(Synbios, 3): {[hex(x) for x in lst]}')
        if lst != exp_list: bad.append(f'{tag}: list {lst}')
        for a in (ect.PAGE_CLEAR, ect.PAGE_HEAD, ect.NUMBER, ect.STYLE_RESET): m.c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 0)
        got = capture_prints(m, (A_PRINT_CODES, moved(src, 'X003', A_PRINT_CODES)))
        m.call(ect.PAGE_CLASS, 0, 0, 0)
        row = [cs for x, y, cs in got if (x, y) == (4, 113)]
        if src:
            ok = row == [want]
            out.append(f'    {"ok " if ok else "BAD"} the class page (X017), the specials row (4, 113): {text(row[0]) if row else None!r}')
            if not ok: bad.append(f'class page: {row}')
        else:
            out.append(f'    the class page (X017), the specials row (4, 113): {text(row[0]) if row else None!r} '
                       f'(Critical Hit: without the switch the byte 0x01 is listed)')
            if row and row[0] == names[DEMON_CALL]: bad.append('original class page shows the name')
        out.append(f'      (the page printed {len(got)} texts: ' + ', '.join(f'({x}, {y}) {text(cs)!r}' for x, y, cs in got) + ')')
        # the banner, battle
        m = ect.Machine(battle, {n: rd(n) for n in ('X003', 'X013')})
        m.c.write_bytes(X014_BASE, d3.read('X014.BIN'))
        m.c.write_bytes(BLOCK, blk)
        m.c.ww(BANNER_STATE, 0)
        got = capture_prints(m, (A_PRINT_CODES, moved(src, 'X003', A_PRINT_CODES)))
        m.call(A_ARGS_CLEAR)
        m.call(EXPORT_ARG_SET, DEMON_CALL, 7)
        m.call(BANNER, 0x89D, 25)
        b = [cs for x, y, cs in got if (x, y) == (5, 0)]
        if src:
            ok = b == [want]
            out.append(f'    {"ok " if ok else "BAD"} the battle banner (x014_banner(0x89D) with the argument 0x101): {text(b[0]) if b else None!r}')
            if not ok: bad.append(f'banner: {b}')
        else:
            out.append(f'    the battle banner with the argument 0x101: {text(b[0]) if b else None!r} (message 0x71B + 0x101 = 0x81C)')
            if b and b[0] == names[DEMON_CALL]: bad.append('original banner shows the name')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('dir_on')
    ap.add_argument('--battle', default=ect.STATES + '4')
    ap.add_argument('--field', default=ect.STATES + '11')
    a = ap.parse_args()
    rows, chars, bad = specials_block.from_merged()
    names, b = specials_block.disc_names()
    bad += b
    block, b = specials_block.block_bytes(rows, chars, names)
    bad += b
    print(f'the names from the discs: 0x100 {text(names[FLAME_PRISON])!r}, 0x101 {text(names[DEMON_CALL])!r}')
    out = []
    print('1. X003 alone: the original against the switch-on X003')
    part1(a.dir_on, block, names, bad, out)
    print('\n'.join(out), flush=True)
    out = []
    print('2. PLANTED (SYNTHETIC data on real states: Synbios given Demon Call 0x101 as a learnt class special)')
    part2(a.dir_on, a.battle, a.field, rows, chars, names, bad, out)
    print('\n'.join(out))
    for x in bad: print('DIFFERENT:', x)
    print('all as expected' if not bad else f'{len(bad)} wrong')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
