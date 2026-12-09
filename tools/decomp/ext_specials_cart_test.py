"""Check of the Extended specials list's cartridge steps (OPT_SPECIALS_CART 1-3; docs/EXTENDED_SPECIALS.md 3.8) and the small RAM steps
(OPT_SPECIALS_RAM 1-2, 3.9; 8 Dec 2026), in sh2emu.

    python -I tools/decomp/ext_specials_cart_test.py DIR_C1 DIR_C2 DIR_C3 --ram DIR_RAM [--small DIR_R1 DIR_R2] [--battle STATE] [--field STATE]
    python -I tools/decomp/ext_specials_cart_test.py --ram DIR_RAM --small DIR_R1 DIR_R2        only the 16-named steps
(DIR_R1 / DIR_R2: the modules built with --opt EXTENDED_SPECIALS,SPECIALS_RAM=1 / 2; the block is at 0x060FC740, 16 dummy specials)

DIRn: build_modules.py --pack --pack-keep output of X003, X013, X017 built with --opt EXTENDED_SPECIALS,SPECIALS_CART=n (n = 1-3).
SYNTHETIC (labelled): the specials block is tools/data/specials_block.py's dummy one (--dummy W: W specials 0x100 up named
"Dummy <hex id>", kinds, powers, status flags and effect descriptors from the id), W = the step's size (124 / 319 / 514), written
at the cartridge address (0x22410000, mapped as the cartridge's RAM), and the readers are the switch-on modules'. For each step:

1. X003 alone (the module and 1ST on a text bank): the name of the first special, the last the RAM step holds (0x14A, row 74), the
   first past it (0x14B), the step's last and the id after it (the empty text): x003_msg_to(0x6800 + id); X003's table A row
   helper (x003_spec_row) against the block's bytes, the status-list helper (x003_spec_in_list) against the row's flags, and the
   effect helper (x003_spec_fx) against the row's descriptor, for every row of the step;
2. a real battle state (the user's), Synbios (unit 0) given a dummy special past the basic range as his class special (the record's
   byte, the block's high bits): x013_specials lists it, x013_pick_special(1) makes it the critical's special, its slot code
   for side 0 is set, x013_special_damage's values equal the RAM step's for a row with the same bytes (a block of the RAM step,
   at 0x060FC740, its row 1 a copy of this row, the special 0x101), and the battle banner (x014_banner(0x89D, 25) with the
   argument = the special, X003 export 23) prints its name;
3. a real field state: the class page (x017_page_class, X017 resident) prints the name in its specials row.
Exits 1 on any difference.
"""
import os, sys, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'data'),
                os.path.join(ROOT, 'tools', 'text')]
from sh2emu import SH2
import specials_block as sb, x5lib
import ext_specials_class_test as ect
import ext_specials_names_test as nt
from common import disc

CART = 0x22410000                                       # registry_specials.h SPEC_CART_ADDR
RAM = 0x060FC740                                        # SPEC_BLOCK_ADDR of the RAM step
SIZES = {1: 124, 2: 319, 3: 514}
# (8 Dec 2026, spx1) the small RAM steps (OPT_SPECIALS_RAM 1-2, EXTENDED_SPECIALS.md 3.9) take the same checks with the block at the RAM
# address: 'r1' the 1,088 B block (16 named), 'r2' the 1,600 B block (16 named, the full weapon table reserved). Per step: the
# switch's flag, the block's writer arguments (cartridge step, RAM step, table), the dummy specials W, the address, the block's size
INFO = {1: ('-DOPT_SPECIALS_CART=1', 1, 0, False, 124, CART), 2: ('-DOPT_SPECIALS_CART=2', 2, 0, False, 319, CART),
        3: ('-DOPT_SPECIALS_CART=3', 3, 0, False, 514, CART),
        'r1': ('-DOPT_SPECIALS_RAM=1', 0, 1, False, 16, RAM), 'r2': ('-DOPT_SPECIALS_RAM=2', 0, 2, True, 16, RAM)}


def geom(step):
    """(compile flag, the writer's cartridge step, RAM step, table, W, the block's address, its size, on the cartridge)"""
    f, c, r, t, w, at = INFO[step]
    return f, c, r, t, w, at, sb.geometry(c, r)[0], at >= 0x20000000


def block(step, rows, chars, names):
    f, c, r, t, w, at, n, cart = geom(step)
    return sb.block_bytes(rows, chars, names, None, c, None, r, t)
SPEC_ROW_AT, SPEC_FX_AT, SPEC_IN_LIST_AT = 0x06038690, 0x060386D0, 0x06038710
LISTS = 0x0608711C                                      # SPEC_LISTS_FIRST (X013's lists; only their addresses are read)


class X3(nt.X3):
    """X003 alone with the block at BLOCK_AT (the cartridge: mapped here)"""
    def __init__(self, data, text, first, block, at):
        c = self.cpu = SH2()
        c.map(0x06004000, 0x1F000, first)
        c.map(0x06036000, 0x8000, b'\0' * 0x800 + data)
        c.map(0x00200000, 0x20000, text)
        c.map(0x060F0000, 0x10000)
        c.map(nt.BUF & ~0xFFFF, 0x10000)
        if at >= 0x20000000: c.map(at & ~0xFFFF, (len(block) + 0xFFFF) & ~0xFFFF)
        c.write_bytes(at, block)
        c.stubs[0x0602A084] = lambda cpu: cpu.r.__setitem__(0, nt.BUF + 0x800)


def text(codes): return x5lib.codes_to_text(list(codes) + [0])


def part1(step, d, bad, out):
    _, _, _, _, w, AT, _, _ = geom(step)
    rows, chars, names = sb.dummy_content(w)
    blk, prob = block(step, rows, chars, names)
    bad += prob
    out.append(f'  block {len(blk)} bytes ({w} rows) at {AT:#x}')
    d3 = disc('S3')
    iso, files = x5lib.disc_files(x5lib.DISCS['S3'])
    e = next(f for f in files if f['name'] == 'X5BTL304.BIN')
    x = X3(open(os.path.join(d, 'X003.BIN'), 'rb').read(), iso.read(e['lba'], e['size']), d3.read('1ST.BIN'), blk, AT)
    want = lambda i: x5lib.text_to_codes(names[i]) if isinstance(names[i], str) else names[i]
    for i in sorted(j for j in {0x100, 0x14A, 0x14B, 0x100 + w - 1} if j < 0x100 + w):
        g, wnt = x.msg(nt.MARK + i), [c for c in want(i) if c]
        out.append(f'  {"ok " if g == wnt else "BAD"} name of {i:#x} (mark {nt.MARK + i:#x}): {text(g)!r}'
                   + (' (past the RAM step)' if i > 0x14A else ''))
        if g != wnt: bad.append(f'step {step}: name of {i:#x}: {g} want {wnt}')
    g = x.msg(nt.MARK + 0x100 + w)
    out.append(f'  {"ok " if g == [] else "BAD"} the id past the step (no row): the empty text')
    if g: bad.append(f'step {step}: id {0x100 + w:#x} has a name {g}')
    nrow = nfx = nlist = 0
    for k in range(w):
        i = 0x100 + k
        kinds, p1, p2, p3, flags, desc = struct.unpack_from('>BbbbHH', blk, sb.ROWS + k * sb.ROW_BYTES)
        a = x.call(SPEC_ROW_AT, i)
        got = bytes(x.cpu.rb(a + j) for j in range(4))
        if got == blk[sb.ROWS + k * 8: sb.ROWS + k * 8 + 4]: nrow += 1
        else: bad.append(f'step {step}: row of {i:#x}: {got.hex()}')
        fx = x.call(SPEC_FX_AT, i)
        if fx == (0xFFFFFFFF if desc == 0xFFFF else (desc | 0x8000)): nfx += 1
        else: bad.append(f'step {step}: effect of {i:#x}: {fx:#x}, descriptor {desc:#x}')
        # the status lists: bit b of the flags is the b-th list; list b's address from the lists' mask (registry_specials.h)
        starts = [p for p in range(48) if ((0x00000B51 << 32 | 0x0A12AA09) >> p) & 1]
        ok = all(x.call(SPEC_IN_LIST_AT, i, LISTS + 4 * p) == (flags >> b & 1) for b, p in enumerate(starts[:16]))
        if ok: nlist += 1
        else: bad.append(f'step {step}: status lists of {i:#x} (flags {flags:#x})')
    out.append(f'  {"ok " if nrow == nfx == nlist == w else "BAD"} rows {nrow}, effects {nfx}, status flags {nlist} of {w} equal the block\'s')


def loader(step, bad, out):
    """spec_block_load (the loader x002_main runs) compiled for the step with 1ST's two calls stubbed: it loads the whole file to the
    cartridge address, keeps a block of this magic and version, clears the whole cartridge block otherwise, writes nowhere else"""
    import ext_specials_probe as pr, tempfile
    flag, _, _, _, _, CART, nbytes, cart = geom(step)      # CART: the block's address (the cartridge's or work RAM-H's)
    fid = 1186
    work = tempfile.mkdtemp()
    obj = pr.build(1, work, (flag, f'-DSPEC_BLOCK_FILE={fid}'))
    img, syms = pr.load(obj, work)
    for name, head in (('a block', (0x5350424B, 1)), ('another version', (0x5350424B, 2)), ('no magic', (0x19670704, 1))):
        cpu = SH2()
        cpu.map(0x06000000, 0x2000, img); cpu.map(0x060FF000, 0x1000); cpu.map(CART & ~0xFFF if not cart else CART, 0x10000 if cart else 0x1000)
        cpu.write_bytes(CART, b'Z' * nbytes)
        if cart:                                      # CART_PRESENT() (cart_map.h, 6 Dec 2026: the loader leaves a build with no cartridge alone): the ID byte reads 0x5C
            cpu.map(0x24FF0000, 0x10000); cpu.wb(0x24FFFFFF, 0x5C)
        loads = []

        def part(c, head=head):
            loads.append((c.r[4], c.r[5], c.r[6], c.r[7]))
            c.wl(CART, head[0]); c.ww(CART + 4, head[1]); c.wb(CART + nbytes - 384, 0x41); c.r[0] = 16

        def clear(c):
            for i in range(c.r[5]): c.wl(c.r[4] + 4 * i, 0)
        cpu.stubs[pr.LOAD_PART] = part; cpu.stubs[pr.CLEAR_WORDS] = clear
        cpu.call(0x06000000 + syms['p_load'], sp=0x060FFFF0)
        kept = cpu.rl(CART) == 0x5350424B and cpu.rb(CART + nbytes - 384) == 0x41
        cleared = cpu.read_bytes(CART, nbytes) == bytes(nbytes)
        ok = loads == [(fid, CART, 0, nbytes)] and (kept, cleared) == ((True, False) if name == 'a block' else (False, True))             and cpu.rb(CART + nbytes) == 0
        out.append(f'  {"ok " if ok else "BAD"} loader, {name}: part load {[tuple(hex(v) for v in l) for l in loads]}, kept {kept}, cleared {cleared}')
        if not ok: bad.append(f'step {step}: loader, {name}: {loads} kept {kept} cleared {cleared}')


def part2(step, d, battle, field, bad, out):
    _, _, _, _, w, AT, _, ON_CART = geom(step)
    rows, _, names = sb.dummy_content(w)
    d3 = disc('S3')
    mods = lambda dd: {n: open(os.path.join(dd, n + '.BIN'), 'rb').read() for n in ('X002', 'X003', 'X013')}
    P = 0x100 + (302 if w > 302 else w - 4)               # an even row: kinds 1 (critical), well past the RAM step's 75
    row = rows[P]
    out.append(f'  special {P:#x} "{names[P]}": kinds {row[0]}, power {row[1:4]}, row {P - 0x100}')

    def machine(state, dd, at, blk, cart):
        m = ect.Machine(state, mods(dd) if dd else {})
        if cart: m.c.map(at & ~0xFFFF, (len(blk) + 0xFFFF) & ~0xFFFF)
        m.c.write_bytes(at, blk)
        return m

    def give(m, p):
        r = m.rec(0)
        k = 3 * m.call(ect.WEAPON_SLOT, 0)
        m.c.wb(r + 0x38 + k, p & 0xFF); m.c.wb(r + 0x39 + k, 0); m.c.wb(r + 0x3A + k, 0); m.c.wb(r + 0xAE, 0)
        return r, k

    ids = [0] * 12
    # the cartridge step's machine
    m0 = ect.Machine(battle, {})
    k = 3 * m0.call(ect.WEAPON_SLOT, 0)
    ids[k] = P
    blk, prob = block(step, rows, {0: ids}, names)
    bad += prob
    m = machine(battle, d, AT, blk, ON_CART)
    r, k = give(m, P)
    got = m.specials(0, 3)
    out.append(f'  {"ok " if got == [P] else "BAD"} x013_specials(Synbios, 3) with the block on the cartridge: {[hex(x) for x in got]}')
    if got != [P]: bad.append(f'step {step}: list {got}')
    tgt = next(u for u in range(0x80, 0xBC) if m.c.rb(m.rec(u) + 0x99))
    m.c.wl(ect.ACT_ATTACKER, 0); m.c.wl(ect.ACT_TARGET, tgt); m.c.wb(ect.DEBUG_SP, 0); m.c.wb(r + 0xA8, 0)
    m.call(ect.PICK, 1)
    ok = m.s16(ect.CRIT_SP) == P
    out.append(f'  {"ok " if ok else "BAD"} x013_pick_special(1): the critical\'s special {m.s16(ect.CRIT_SP):#x}')
    if not ok: bad.append(f'step {step}: pick {m.s16(ect.CRIT_SP):#x}')
    dm = []
    for s in range(50):
        m.c.wl(ect.SEED, 0x12345 + 7919 * s); m.c.ww(ect.CRIT_SP, P)
        v = m.call(ect.DAMAGE, 0) & 0xFFFF
        dm.append(v - 0x10000 if v & 0x8000 else v)
    # the same row as special 0x100 in the RAM step (the shipped basic step's modules: X013 built with no cart switch is the same code)
    ram_rows = {0x100: (0, 0, 0, 0, 0, 0xFFFF), 0x101: row}      # 0x101: a class special's low byte is not 0
    mr = ect.Machine(battle, {})
    kr = 3 * mr.call(ect.WEAPON_SLOT, 0)
    rblk, prob = sb.block_bytes(ram_rows, {0: [0x101 if i == kr else 0 for i in range(12)]}, {0x100: 'x', 0x101: names[P]}, None, 0)
    bad += prob
    mr = machine(battle, d_ram[0], RAM, rblk, False)
    rr, kr = give(mr, 0x101)
    mr.c.wl(ect.ACT_ATTACKER, 0); mr.c.wl(ect.ACT_TARGET, tgt); mr.c.wb(ect.DEBUG_SP, 0); mr.c.wb(rr + 0xA8, 0)
    dr = []
    for s in range(50):
        mr.c.wl(ect.SEED, 0x12345 + 7919 * s); mr.c.ww(ect.CRIT_SP, 0x101)
        v = mr.call(ect.DAMAGE, 0) & 0xFFFF
        dr.append(v - 0x10000 if v & 0x8000 else v)
    ok = dm == dr and len(set(dm)) > 1
    out.append(f'  {"ok " if ok else "BAD"} x013_special_damage over 50 seeds: cartridge {sorted(set(dm))}, the RAM step\'s same row {sorted(set(dr))}')
    if not ok: bad.append(f'step {step}: damage {dm[:8]} vs {dr[:8]}')
    m.call(ect.SIDE, 0, P, 0)
    out.append(f'  x013_special_side(0, {P:#x}): slot code {m.s16(ect.SIDE0_CODE):#x}')
    # the banner
    m.c.write_bytes(nt.X014_BASE, d3.read('X014.BIN'))
    m.c.ww(nt.BANNER_STATE, 0)
    shown = nt.capture_prints(m, (nt.A_PRINT_CODES, nt.moved(d, 'X003', nt.A_PRINT_CODES)))
    m.call(nt.A_ARGS_CLEAR)
    m.call(nt.EXPORT_ARG_SET, P, 7)
    m.call(nt.BANNER, 0x89D, 25)
    b = [cs for x, y, cs in shown if (x, y) == (5, 0)]
    want = [c for c in x5lib.text_to_codes(names[P]) if c]
    ok = b == [want]
    out.append(f'  {"ok " if ok else "BAD"} the battle banner with the argument {P:#x}: {text(b[0]) if b else None!r}')
    if not ok: bad.append(f'step {step}: banner {b}')
    # the class page (field, X017)
    mf = machine(field, d, AT, blk, ON_CART)
    mf.c.write_bytes(nt.X017_BASE, open(os.path.join(d, 'X017.BIN'), 'rb').read())
    give(mf, P)
    for a in (ect.PAGE_CLEAR, ect.PAGE_HEAD, ect.NUMBER, ect.STYLE_RESET): mf.c.stubs[a] = lambda cpu: cpu.r.__setitem__(0, 0)
    shown = nt.capture_prints(mf, (nt.A_PRINT_CODES, nt.moved(d, 'X003', nt.A_PRINT_CODES)))
    mf.call(ect.PAGE_CLASS, 0, 0, 0)
    row_ = [cs for x, y, cs in shown if (x, y) == (4, 113)]
    ok = row_ == [want]
    out.append(f'  {"ok " if ok else "BAD"} the class page (X017), the specials row: {text(row_[0]) if row_ else None!r}')
    if not ok: bad.append(f'step {step}: class page {row_}')


d_ram = []


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('d1', nargs='?'); ap.add_argument('d2', nargs='?'); ap.add_argument('d3', nargs='?')
    ap.add_argument('--small', nargs=2, metavar=('R1', 'R2'), help='the small RAM steps modules (OPT_SPECIALS_RAM=1, 2): their 16-named blocks, 1,088 B and 1,600 B')
    ap.add_argument('--ram', required=True, help='the RAM step\'s modules (X002 X003 X013): build_modules --opt EXTENDED_SPECIALS')
    ap.add_argument('--battle', default=ect.STATES + '4')
    ap.add_argument('--field', default=ect.STATES + '11')
    a = ap.parse_args()
    d_ram.append(a.ram)
    bad = []
    todo = ([(1, a.d1), (2, a.d2), (3, a.d3)] if a.d1 else []) + ([('r1', a.small[0]), ('r2', a.small[1])] if a.small else [])
    for step, d in todo:
        out = []
        f_, _, _, _, w_, at_, n_, c_ = geom(step)
        print(f'step {step} ({w_} named specials, {n_} bytes {"on the cartridge" if c_ else "in work RAM-H"}):')
        loader(step, bad, out)
        part1(step, d, bad, out)
        part2(step, d, a.battle, a.field, bad, out)
        print('\n'.join(out), flush=True)
    for x in bad: print('DIFFERENT:', x)
    print('all as expected' if not bad else f'{len(bad)} wrong')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
