"""Spell slots phase 1 (OPT_SPELL_SLOTS, decomp/include/spell_slots.h): the accessor, the 8-entry list, the accessory recompute
and X017's readers in sh2emu, on the user's real S3 states with built modules written in (X002, X003, X017, and the accessor's two helpers of 1ST).

    python -I tools/decomp/spell_slots_test.py DIR_ON DIR_OFF [--class-dir DIR --class-spell S --class-level L]
                                               [--real STATE ...] [--plant STATE]

DIR_ON / DIR_OFF: build_modules.py --pack outputs of X002 X003 X017, with and without --opt SPELL_SLOTS; DIR_ON also holds 1ST.BIN,
a relinked one (a fitcheck's banks/new_opt/relinked): the accessor lives in 1ST's sl_cmd09 tail since 5 Dec 2026, and only the bytes
from SS_SLOT_AT to SS_LIST_AT + 128 are written into the switch-on runs (the switch-off runs keep the state's own 1ST). --class-dir: the same
switch-on build of X003 with one row in data/spell_slots_class.csv for Synbios's class in --plant's state (spell S, level L).
The record's extension (SS_EXT_AT, 360 bytes in 1ST's relinked room; the states hold the original 1ST there) is zeroed first in
every run, as the relinked image's zero-filled reservation leaves it.

1. REAL (nothing planted; today's four slots only): on each --real state, for every character with a level (+0x13):
   - s1st_ss_slot(u, k) for k 0-7: the record's {id, level} for 0-3, 0 for 4-7; s1st_ss_list: those eight and the count;
   - x002_recompute(u) of the switch-on X002 against the switch-off one: the record (0xB0 bytes), the result, and the
     extension untouched (no S3 accessory has modifier 17);
   - x017_counts(u) (PAGE_N, PART_TWO) and x017_page_desc(u, part 1) for each spell entry (the message it prints): the
     switch-on X017 with X003 against the switch-off X017.
2. PLANTED (SYNTHETIC: data the game doesn't have yet, on a real state): Synbios given a Merchant spell, a Skill spell, an
   accessory whose item row gets modifier {17, v} (a weapon-spell row with a first level), and (--class-dir) a class spell:
   - x002_recompute(0): the accessory's spell in slot 5 at the row's first level; the weapon slot (+0x2A) as the switch-off
     X002 leaves it;
   - s1st_ss_slot(0, 4..7) and s1st_ss_list: each entry where it was put;
   - with his personal slots emptied: x017_counts' spell count and x017_page_desc's spell entries are the planted ones (the
     first four filled of the eight: the readers reach slots 5-8).
Exits 1 on any difference.
"""
import struct, os, sys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'sh2'),
                os.path.join(ROOT, 'tools', 'data')]
import ext_specials_class_test as ct
from ext_specials_class_test import Machine, STATES, CHARS, REC
import re

ct.BASES.update({'X017': 0x06088000})
H = open(os.path.join(ROOT, 'decomp', 'include', 'spell_slots.h'), encoding='utf-8').read()
SS_EXT_AT = int(re.search(r'#define\s+SS_EXT_AT\s+(0x[0-9A-Fa-f]+)', H).group(1), 16)
SS_EXT_BYTES = int(re.search(r'#define\s+SS_EXT_BYTES\s+(\d+)', H).group(1))
SS_SLOT = int(re.search(r'#define\s+SS_SLOT_AT\s+(0x[0-9A-Fa-f]+)', H).group(1), 16)
SS_LIST = int(re.search(r'#define\s+SS_LIST_AT\s+(0x[0-9A-Fa-f]+)', H).group(1), 16)
RECOMPUTE = 0x0602AB00                                       # X002 export 36
ITEM_ROWS = 0x0602D54C                                       # x002_item_row: + 24 x (id & 0x1FF)
WSPELL = 0x0602F734                                          # weapon-spell rows, 5 bytes: spell, level by skill level 0-3
COUNTS, DESC = 0x0608CB40, 0x0608C810                        # x017_counts, x017_page_desc
PAGE_N, PART_TWO, PART_SEL = 0x0608F1C0, 0x0608F1B8, 0x0608F254
TEXT_AT = 0x060368D8                                         # X003 export 18: a message at (x, y)
LIST_AT = 0x060FE000
NAMES = ('X002', 'X003', 'X017')
CART = False                                                 # --cart: the build has the cartridge code block, the extension is on the cartridge (spell_slots.h SS_EXT_ON_CART)
PATCH = []                                                   # [(address, bytes)]: the helpers' code, only in the switch-on runs


def modules(d, names=NAMES):
    return {n: open(os.path.join(d, n + '.BIN'), 'rb').read() for n in names if os.path.exists(os.path.join(d, n + '.BIN'))}


class M(Machine):
    def __init__(self, state, mods):
        super().__init__(state, mods)
        if CART: self.c.map(0x02400000, 0x400000)                   # (--cart) the 4 MB cartridge, whose cache-through mirror the interpreter folds onto it
        self.c.write_bytes(SS_EXT_AT, bytes(SS_EXT_BYTES))          # the reservation as the relinked image leaves it (1ST's, or the cartridge's boot clear)
        for at, blob in PATCH:                                      # the switch-on accessor's code in 1ST (see main)
            self.c.write_bytes(at, blob)
        self.msgs = []
        self.c.stubs[TEXT_AT] = lambda cpu: (self.msgs.append(cpu.r[4] & 0xFFFF), cpu.r.__setitem__(0, 0))
        self.snap = [bytes(r.b) for r in self.c.regions]

    def slot(self, u, k):
        return self.call(SS_SLOT, u, k)

    def lst(self, u):
        n = self.call(SS_LIST, u, LIST_AT)
        return n, [self.c.rb(LIST_AT + 2 * k) | self.c.rb(LIST_AT + 2 * k + 1) << 16 for k in range(8)]

    def counts(self, u):
        self.c.write_bytes(PART_TWO, bytes(2))                      # (x017_counts only sets them)
        self.call(COUNTS, u)
        return self.c.read_bytes(PAGE_N, 6), self.c.read_bytes(PART_TWO, 2)

    def descs(self, u, n=4):
        out = []
        for i in range(n):
            self.c.wb(PART_SEL + 1, i)
            self.msgs.clear()
            self.call(DESC, 0, u, 1)
            out.append(self.msgs[0] - 0x35C if self.msgs else None)
        return out


def rec_slots(m, u):
    r = m.rec(u)
    return [m.c.rb(r + 0x24 + 2 * k) | m.c.rb(r + 0x25 + 2 * k) << 16 for k in range(4)]


def ext(m):
    return m.c.read_bytes(SS_EXT_AT, SS_EXT_BYTES)


def real(on, off, states, bad, out):
    for st in states:
        mo, mf = M(st, on), M(st, off)
        chars = [u for u in range(60) if mo.c.rb(mo.rec(u) + 0x13)]
        n = nd = 0
        for u in chars:
            for m in (mo, mf): m.restore()
            want = rec_slots(mo, u) + [0] * 4
            got = [mo.slot(u, k) for k in range(8)]
            if got != want: bad.append(f'{os.path.basename(st)} unit {u}: ss_slot {got} / record {want}')
            cnt, lst = mo.lst(u)
            if lst != want or cnt != sum(1 for v in want if v & 0xFFFF):
                bad.append(f'{os.path.basename(st)} unit {u}: ss_list {cnt} {lst}')
            ra = mo.call(RECOMPUTE, u); rb = mf.call(RECOMPUTE, u)
            if (ra, mo.c.read_bytes(mo.rec(u), REC)) != (rb, mf.c.read_bytes(mf.rec(u), REC)):
                bad.append(f'{os.path.basename(st)} unit {u}: x002_recompute differs')
            if any(ext(mo)): bad.append(f'{os.path.basename(st)} unit {u}: the extension written by the recompute')
            ca, cb = mo.counts(u), mf.counts(u)
            if ca != cb: bad.append(f'{os.path.basename(st)} unit {u}: x017_counts {ca} / {cb}')
            nsp = max(1, ca[0][1] + (1 if ca[1][1] else 0))
            da, db = mo.descs(u, nsp), mf.descs(u, nsp)
            if da != db: bad.append(f'{os.path.basename(st)} unit {u}: x017_page_desc {da} / {db}')
            nd += sum(1 for x in da if x)
            n += 1
        out.append(f'{os.path.basename(st)}: {n} characters: ss_slot x8, ss_list, recompute, counts, page_desc compared '
                   f'({nd} spell descriptions printed)')


def planted(on, off, cls_on, state, cls_spell, cls_level, bad, out):
    def check(what, got, want):
        ok = got == want
        out.append(f'  {"ok " if ok else "BAD"} {what}: {got!r}' + ('' if ok else f', wanted {want!r}'))
        if not ok: bad.append(what)
    mods = dict(on)
    if cls_on: mods['X003'] = cls_on['X003']
    mo, mf = M(state, mods), M(state, off)
    r = mo.rec(0)
    cls = mo.c.rb(r + 0x78)
    out.append(f'  Synbios: class {cls}, personal + weapon {[hex(v) for v in rec_slots(mo, 0)]}, worn {mo.c.rw(r + 0x2C):#x} {mo.c.rw(r + 0x2E):#x}')
    # a weapon-spell row with a first level; an accessory word not the weapon's, its row's modifier 4 = {17, v}
    v = next(i for i in range(1, 64) if mo.c.rb(WSPELL + 5 * i) and mo.c.rb(WSPELL + 5 * i + 1))
    sp_acc, lv_acc = mo.c.rb(WSPELL + 5 * v), mo.c.rb(WSPELL + 5 * v + 1)
    acc = mo.c.rw(r + 0x2E) & 0x1FF
    if not acc or acc == mo.c.rw(r + 0x2C) & 0x1FF: acc = 0x150
    for m in (mo, mf):
        m.c.ww(r + 0x2E, acc)
        m.c.wb(ITEM_ROWS + 24 * acc + 14 + 6, 17); m.c.wb(ITEM_ROWS + 24 * acc + 15 + 6, v)
        m.snap = [bytes(x.b) for x in m.c.regions]
    ra, rb = mo.call(RECOMPUTE, 0), mf.call(RECOMPUTE, 0)
    check(f'recompute: slot 5 = weapon-spell row {v} (spell {sp_acc:#x}, level {lv_acc})', mo.slot(0, 5), sp_acc | lv_acc << 16)
    check('recompute: the weapon slot and the rest of the record (0xB0 bytes) and the result as the switch-off X002 leaves them',
          (ra, mo.c.read_bytes(r, REC)) == (rb, mf.c.read_bytes(r, REC)), True)
    # the Merchant and Skill slots: the extension's pairs 6, 7 of character 0
    mer, ski = (0x0D, 2), (0x01, 1)
    mo.c.write_bytes(SS_EXT_AT + 2, bytes(mer)); mo.c.write_bytes(SS_EXT_AT + 4, bytes(ski))
    check('ss_slot(0, 6) Merchant', mo.slot(0, 6), mer[0] | mer[1] << 16)
    check('ss_slot(0, 7) Skill', mo.slot(0, 7), ski[0] | ski[1] << 16)
    if cls_on: check(f'ss_slot(0, 4) class {cls}', mo.slot(0, 4), cls_spell | cls_level << 16)
    want = rec_slots(mo, 0) + [cls_spell | cls_level << 16 if cls_on else 0, sp_acc | lv_acc << 16,
                               mer[0] | mer[1] << 16, ski[0] | ski[1] << 16]
    check('ss_list(0): the eight by slot, and the count', mo.lst(0), (sum(1 for x in want if x & 0xFFFF), want))
    # personal and weapon slots emptied: X017's readers list the planted ones
    mo.c.write_bytes(r + 0x24, bytes(8))
    extra = [x & 0xFFFF for x in want[4:] if x & 0xFFFF]
    pn, pt = mo.counts(0)
    check('x017_counts: the spell count from slots 4-7 (PAGE_N[1] is one less above 1, PART_TWO[1] marks two)',
          2 if pt[1] else (pn[1] + 1 if pn[1] >= 2 else pn[1]), min(4, len(extra)))
    check('x017_page_desc: the spell entries (messages 0x35C + id) from slots 4-7', mo.descs(0, len(extra)), extra[:4])
    mf.c.write_bytes(r + 0x24, bytes(8))
    pf, _ = mf.counts(0)
    check('switch off: no spell counted for him', pf[1], 0)
    # SS14: the level by the wearer's level and tier (SYNTHETIC: the row's four levels set to 2, 4, 6, 8, then with a hole;
    # the class set to an unpromoted / P1 / P2 one and the level to the edges). x002_recompute reads both fields as it runs
    row = WSPELL + 5 * v
    P2 = int(re.search(r'#define\s+SS_ACC_P2_BP\s+(\d+)', H).group(1))
    cases = [(0x00, 1, 1), (0x00, 9, 1), (0x00, 10, 2), (0x00, 19, 2), (0x20, 1, 2), (0x20, 9, 2), (0x20, 10, 3), (0x20, 19, 3),
             (0x20, 20, 4), (0x20, 40, 4), (0x48, 1, P2), (0x48, 20, P2)]
    for lv_row, name in (((2, 4, 6, 8), 'levels 2 4 6 8'), ((2, 0, 6, 0), 'a hole at 2 and 4: levels 2 0 6 0')):
        mo.c.write_bytes(row + 1, bytes(lv_row))
        for cl, lv, bp in cases:
            mo.c.wb(r + 0x78, cl); mo.c.wb(r + 0x13, lv)
            mo.call(RECOMPUTE, 0)
            want_lv = next(lv_row[b - 1] for b in range(bp, 0, -1) if lv_row[b - 1])
            check(f'SS14 {name}: class {cl:#x} level {lv} -> breakpoint {bp}', mo.slot(0, 5), sp_acc | want_lv << 16)
    mo.c.write_bytes(row + 1, bytes((lv_acc, 0, 0, 0)))
    mo.c.wb(r + 0x78, cls); mo.c.wb(r + 0x13, 1)
    mo.call(RECOMPUTE, 0)
    check('SS14 only a first level: every tier keeps it', mo.slot(0, 5), sp_acc | lv_acc << 16)
    mo.c.wb(r + 0x78, 0x48); mo.c.wb(r + 0x13, 30)
    mo.call(RECOMPUTE, 0)
    check('SS14 only a first level, twice promoted level 30', mo.slot(0, 5), sp_acc | lv_acc << 16)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('dir_on'); ap.add_argument('dir_off')
    ap.add_argument('--class-dir'); ap.add_argument('--class-spell', type=lambda v: int(v, 0), default=0)
    ap.add_argument('--class-level', type=int, default=0)
    ap.add_argument('--cart', action='store_true', help='the switch-on modules and 1ST were built with the cartridge code block (--opt SPELL_SLOTS,EXTENDED_SPELLS ...): the extension is at CART_SS_EXT_ADDR on the cartridge')
    ap.add_argument('--cart-bin', help='with --cart: the real _CART.BIN of that build (cart_build.py): the accessor is its entries 5-6, planted on the cartridge')
    ap.add_argument('--plant', default=STATES + '11')
    ap.add_argument('--real', nargs='*', default=[STATES + s for s in ('4', '9', '15', '11', '12', '13', '14')])
    a = ap.parse_args()
    if a.cart:
        global CART, SS_EXT_AT
        CART = True
        cm = open(os.path.join(ROOT, 'decomp', 'include', 'cart_map.h'), encoding='utf-8').read()
        num = lambda k: int(re.search(r'#define\s+' + k + r'\s+(0x[0-9A-Fa-f]+)', cm).group(1), 16)
        SS_EXT_AT = num('CART_CODE_ADDR') + num('CART_CODE_BYTES') - num('CART_SS_EXT_BYTES')     # CART_SS_EXT_ADDR
        global SS_SLOT, SS_LIST
        if not a.cart_bin: ap.error('--cart needs --cart-bin (the accessor is in the code block)')
        blob = open(a.cart_bin, 'rb').read()
        hdr = int(re.search(r'#define\s+CART_CODE_HDR\s+(\d+)', cm).group(1))
        SS_SLOT, SS_LIST = struct.unpack_from('>II', blob, hdr + 4 * 5)       # CART_FUNCS entries 5 (cart_ss_slot) and 6 (cart_ss_list), run addresses
        PATCH.append((num('CART_CODE_ADDR'), blob))
        PATCH.append((0x24FFFFFF, bytes([num('CART_ID_4MB')])))     # CART_ID_BYTE
    on, off = modules(a.dir_on), modules(a.dir_off)
    first = os.path.join(a.dir_on, '1ST.BIN')
    if os.path.exists(first) and not a.cart:
        # the helpers sit at fixed addresses in 1ST (pinned in the relinked build, SS_SLOT_AT / SS_LIST_AT); only their bytes
        # are taken (SS_LIST_AT + 128 is the list helper's longest), since the rest of a relinked 1ST pairs with relinked modules
        d = open(first, 'rb').read(); o = SS_SLOT - 0x06004000
        PATCH.append((SS_SLOT, d[o:o + SS_LIST + 128 - SS_SLOT]))
    cls_on = modules(a.class_dir, ('X003',)) if a.class_dir else None
    bad, out = [], []
    print('1. REAL states (nothing planted): switch on against switch off')
    real(on, off, [s for s in a.real if os.path.exists(s)], bad, out)
    print('\n'.join(out), flush=True); out.clear()
    print(f'2. PLANTED (SYNTHETIC: a Merchant, a Skill, an accessory{" and a class" if cls_on else ""} spell for Synbios, on {os.path.basename(a.plant)})')
    planted(on, off, cls_on, a.plant, a.class_spell, a.class_level, bad, out)
    print('\n'.join(out))
    for b in bad: print('DIFFERENT:', b)
    print('RESULT:', 'FAIL' if bad else 'PASS')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
