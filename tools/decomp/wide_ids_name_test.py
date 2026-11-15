"""Phase 6 comparison of OPT_WIDE_MONSTER_IDS (docs/WIDE_MONSTER_IDS.md section 5): the monsters' names, in sh2emu.

    python -I tools/decomp/wide_ids_name_test.py DIR_ON DIR_ITEMS

DIR_ON: a build_modules.py output of X003 built with --opt WIDE_MONSTER_IDS.
DIR_ITEMS: X003 built with --opt SCENARIO_BANKS,WIDE_MONSTER_IDS (the item marks need a decl-only decomp/include/banks_map.h).

A real S3 battle text bank (X5BTL304.BIN of the S3 disc) is mapped at 0x00200000 on both machines; the ORIGINAL X003 (from
the disc) and the switch-on X003 then run, on the same memory:

  1. x003_msg_to(0x648 + id) for every monster id below 212: the same codes in both (the switch-on message for those ids
     is the original's: MON_NAME_MSG);
  2. the bank's names section: monsters.bank_bytes(rows, names) -> a probe built from registry_monsters.h's mon_name_load
     fills the resident block -> x003_msg_to(0x6400 + id) for ids 212, 255, 300, 999, 1023 returns the planted names,
     an id with no name the empty text, and ids below 212 are unchanged by the block;
  3. x003_expand with a planted raw message {code 0x12, end} and a unit whose record holds id n (+0x72 / +0x78): the name
     of n < 212 equals the original's x003_msg_to(0x648 + n); n = 300 the planted name; the buffer ends with 0;
  4. the first reader (x003_open + x003_code) answers a mark too;
  5. the item marks (X003 built with SCENARIO_BANKS and the Extension, DIR_ITEMS): a planted item text table at
     BANK_ITEM_TEXT_AT, marks 0x6000 + id and 0x6200 + id, the last mark 0x63FF, S3's own ids -> S3's messages, and 0x6400 up
     is not an item.
"""
import os, sys, struct, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'data'), os.path.join(ROOT, 'tools', 'text')]
import hybrid, monsters, x5lib
from sh2emu import SH2
from common import disc

BASE = 0x06036800
BANKAT, REC, STACK, BUF = 0x06110000, 0x06201000, 0x060FFFF0, 0x06202000
A_MSG_TO, A_EXPAND, A_OPEN, A_CODE = 0x06039C94, 0x060398B4, 0x060392F0, 0x060392CC
TEXT_BUF, ITEM_AT = 0x0603C660, 0x0603ACA4 - 0x620
BLOCK = int(__import__('re').search(r'define MON_NAME_ADDR\s+(0x[0-9A-Fa-f]+)',
            open(os.path.join(ROOT, 'decomp', 'include', 'registry_monsters.h')).read()).group(1), 16)
PROBE = r'''
#include "sf3.h"
#include "registry_monsters.h"
void p_load(const u8 *bank) { mon_name_load(bank); }
'''


def probe_machine():
    work = tempfile.mkdtemp(dir=os.environ.get('TMP'))
    src, obj = os.path.join(work, 'p.c'), os.path.join(work, 'p.o')
    open(src, 'w').write(PROBE)
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-DOPT_WIDE_MONSTER_IDS=1', '-I', os.path.join(ROOT, 'decomp', 'include'),
                '-c', src, '-o', obj])
    binp = os.path.join(work, 'p.bin')
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.text', obj, binp])
    sym = {}
    for ln in hybrid.run([hybrid.tool('nm'), obj]).splitlines():
        p = ln.split()
        if len(p) == 3 and p[1] in 'Tt': sym[p[2].lstrip('_')] = int(p[0], 16)
    return open(binp, 'rb').read(), 0x06000000 + sym['p_load']


class X3:
    """X003 (a module file, its overflow) with a text bank, a unit record stub and the probe's loader"""
    def __init__(self, data, ovl, text, probe, first=None):
        c = self.cpu = SH2()
        c.map(0x06004000, 0x1F000, first)                      # 1ST: the shift and copy helpers X003 calls
        c.map(0x06036000, 0x8000, b'\0' * 0x800 + data)       # the file at BASE (0x800 in)
        if ovl and len(ovl) > 8:
            oa = struct.unpack('>I', ovl[4:8])[0]
            c.map(oa & 0xFFFFF000, ((oa & 0xFFF) + len(ovl) + 0xFFF) & ~0xFFF)
            for i, b in enumerate(ovl[8:]): c.wb(oa + i, b)
        c.map(0x00200000, 0x10000, text)
        c.map(BANKAT, 0x4000)
        c.map(REC & ~0xFFF, 0x4000)
        c.map(BLOCK & ~0xFFFF, 0x10000)
        c.map(0x060FF000, 0x1000)
        c.map(0x06000000, 0x2000, probe[0])
        self.load_at = probe[1]
        c.stubs[0x0602A084] = lambda cpu: cpu.r.__setitem__(0, REC)
        self.puts = []

    def _put_codes(self, cpu):
        p, out = cpu.r[4], []
        while cpu.rw(p + 2 * len(out)): out.append(cpu.rw(p + 2 * len(out)))
        self.puts += out

    def call(self, a, *args): return self.cpu.call(a, *args, sp=STACK)

    def bank(self, data):
        for i in range(0x4000): self.cpu.wb(BANKAT + i, data[i] if i < len(data) else 0)
        for i in range(8): self.cpu.wb(BLOCK + i, 0)
        self.call(self.load_at, BANKAT)

    def msg(self, m):
        """x003_msg_to(m) -> the codes up to the 0"""
        for i in range(40): self.cpu.ww(BUF + 2 * i, 0xEEEE)
        self.call(A_MSG_TO, m, BUF)
        out = []
        while self.cpu.rw(BUF + 2 * len(out)) != 0 and len(out) < 40: out.append(self.cpu.rw(BUF + 2 * len(out)))
        return out

    def expand(self, wide, legacy, extra_codes=()):
        """x003_expand of the planted raw message {0x12, 0}: the codes it leaves in the text buffer"""
        c = self.cpu
        for i in range(0xB0): c.wb(REC + i, 0)
        c.ww(REC + 0x72, wide); c.wb(REC + 0x78, legacy)
        for i in range(8): c.wb(0x0603C658 + i, 0)
        c.wb(0x0603C658, 1); c.wl(0x0603C620, 0x80)                   # one argument, type 1, a unit
        raw = 0x06203000
        c.map(raw & ~0xFFF, 0x1000)
        for i, v in enumerate([0x12, 0]): c.ww(raw + 2 * i, v)
        c.wl(0x0603B6E0, raw); c.wl(0x0603B6D8, 1); c.wl(0x0603C64C, 0)
        self.puts = []
        self.call(A_EXPAND)
        return [c.rw(TEXT_BUF + 2 * i) for i in range(c.rl(0x0603C64C) & 0xFF)]


def main():
    dir_on, dir_items = sys.argv[1], sys.argv[2]
    probe = probe_machine()
    d3 = disc('S3')
    first = d3.read('1ST.BIN')
    text = next(d for n, _, d in x5lib.iter_x5('S3JP') if n == 'X5BTL304.BIN')
    rd = lambda d, f: open(os.path.join(d, f), 'rb').read() if os.path.exists(os.path.join(d, f)) else None
    orig = X3(d3.read('X003.BIN'), None, text, probe, first)
    on = X3(rd(dir_on, 'X003.BIN'), rd(dir_on, 'X003.BIN.ovl'), text, probe, first)
    bad = []

    # 1 ---- the original names, ids below 212
    n_eq = 0
    for i in range(212):
        a, b = orig.msg(0x648 + i), on.msg(0x648 + i)
        if a == b and a: n_eq += 1
        else: bad.append(f'id {i}: original {a} vs switch-on {b}')
    print(f'ids 0-211: {n_eq} of 212 names equal the original (message 0x648 + id, no block loaded)')

    # 2 ---- the planted names from the bank's names section
    names = {212: 'Wide Frog', 255: 'Id 255', 300: 'Test Kraken', 999: 'N999', 1023: 'Last One'}
    rows = [dict(type_id=t, legacy_id=0xFE, flags=0, base_id=t, stats=bytes(76)) for t in (7, 300, 1023)]
    bank = monsters.bank_bytes(rows, names)
    assert monsters.parse_names(bank) == {t: monsters.name_codes(n)[:monsters.name_codes(n).index(0)] for t, n in names.items()}
    on.bank(bank)
    want = {t: [ord(c) for c in n] for t, n in names.items()}
    for t, w in want.items():
        g = on.msg(0x6400 + t)
        if g != w: bad.append(f'mark of id {t}: {g} want {w}')
    print('ids 212, 255, 300, 999, 1023: planted names ' + ('read back by x003_msg_to' if not [b for b in bad if b.startswith('mark')] else 'WRONG'))
    if on.msg(0x6400 + 500) != []: bad.append('an id with no name is not the empty text')
    if on.msg(0x6400 + 3) != []: bad.append('an id below 212 with a mark is not empty')
    n2 = sum(1 for i in range(0, 212, 7) if on.msg(0x648 + i) == orig.msg(0x648 + i))
    if n2 != len(range(0, 212, 7)): bad.append('the block changed an original name')
    print(f'with the block loaded: ids below 212 still equal the original ({n2} of {len(range(0, 212, 7))} sampled), an unnamed id is empty')

    # 3 ---- x003_expand, code 0x12, the unit's id
    for t, legacy in ((0, 0), (5, 5), (150, 150), (211, 211), (300, 0xFE), (999, 0xFE)):
        got = on.expand(t, legacy)
        want_ = orig.msg(0x648 + t) if t < 212 else want[t]
        if got != want_ + [0]: bad.append(f'x003_expand of id {t}: {got} want {want_ + [0]}')
    # with the Extension on a record with no +0x72 is the legacy byte (the original's)
    for legacy in (3, 100, 200):
        if on.expand(0, legacy) != orig.msg(0x648 + legacy) + [0]: bad.append(f'x003_expand legacy {legacy}')
    print('x003_expand code 0x12: ids 0, 5, 150, 211 print the original strings, 300 and 999 the planted names, +0x72 empty reads +0x78: '
          + ('ok' if not [b for b in bad if b.startswith('x003_expand')] else 'WRONG'))

    # 4 ---- the first reader
    on.call(A_OPEN, 0x6400 + 300)
    g = []
    for _ in range(20):
        v = on.call(A_CODE)
        if not v: break
        g.append(v)
    if g != want[300]: bad.append(f'x003_open/x003_code of 0x6400 + 300: {g}')
    print('x003_open + x003_code (the first reader) on a name mark: ' + ('ok' if g == want[300] else 'WRONG'))

    # 5 ---- the item marks
    both = {}
    for tag, d in (('items', dir_items),):
        m = X3(rd(d, 'X003.BIN'), rd(d, 'X003.BIN.ovl'), text, probe, first)
        m.bank(bank)
        # a planted table: 18 names, 18 descriptions, the empty text; item 300's name "AB", its description "C"
        offs = [0x100] + [0x200] * 17 + [0x180] + [0x200] * 17 + [0x200]
        for k, o in enumerate(offs): m.cpu.ww(ITEM_AT + 2 * k, o)
        for k, v in enumerate([0x41, 0x42, 0]): m.cpu.ww(ITEM_AT + 0x100 + 2 * k, v)
        for k, v in enumerate([0x43, 0]): m.cpu.ww(ITEM_AT + 0x180 + 2 * k, v)
        m.cpu.ww(ITEM_AT + 0x200, 0)
        both[tag] = m
    m = both['items']
    chk = [(0x6000 + 300, [0x41, 0x42], 'item 300 name'), (0x6200 + 300, [0x43], 'item 300 description'),
           (0x6000 + 301, [], 'item 301 name (an empty text)'), (0x6000 + 400, [], 'item 400 name, past the table')]
    for msg, w, what in chk:
        g = m.msg(msg)
        if g != w: bad.append(f'{what}: {g} want {w}')
    for i in (0, 5, 77, 299):                  # S3's own items: the mark resolves to S3's message 0x51C + i (names) / 0x3A6 + i
        if m.msg(0x6000 + i) != orig.msg(0x51C + i): bad.append(f'item mark {i} (name)')
        if m.msg(0x6200 + i) != orig.msg(0x3A6 + i): bad.append(f'item mark {i} (description)')
    if m.msg(0x63FF) != []: bad.append('the last item mark 0x63FF')
    for t in (212, 300, 1023):
        if m.msg(0x6400 + t) != want[t]: bad.append(f'with items on, name mark {t}: {m.msg(0x6400 + t)}')
    print('item marks (SCENARIO_BANKS + the Extension): 0x6000 / 0x6200 + id planted texts, S3 ids to S3 messages, 0x63FF empty, '
          '0x6400 up the names: ' + ('ok' if not [b for b in bad if 'item' in b or 'mark' in b or 'name mark' in b] else 'WRONG'))
    print('WRONG:' if bad else 'all as expected', len(bad))
    for b in bad[:40]: print('  ', b)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
