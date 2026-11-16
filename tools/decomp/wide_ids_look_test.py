"""Phase 5 comparison of OPT_WIDE_MONSTER_IDS (docs/WIDE_MONSTER_IDS.md section 5): the look tables, original lookups against
the bank lookups, table by table.

    python -I tools/decomp/wide_ids_look_test.py DIR_ON

DIR_ON: a build_modules.py output (X005, X007, X008, X013, X014, X017 + .ovl) built with --opt WIDE_MONSTER_IDS.

The bank is written by tools/data/monsters.py from the master table (bank_rows: the look columns come from each disc's own
tables); the switch-on module's own code (registry_monsters.h's mon_look_load, compiled here as a probe) copies the columns
into the resident block; then, in sh2emu (stubs for the record lookup 0x0602A084, X013's equipment bytes and 1ST's sound call):

  S3: the ORIGINAL functions (from the S3 disc's module files) on every S3 monster id against the switch-on functions on the
      type's bank row: x005_monster_alias (sprite sheet; switch on, X007's x007_mon_sheet, which reads the look row and calls
      X005's export 39 for a type without one, as X007 does since 16 Nov 2026: stubbed here to the X005 machine's
      x005_monster_alias), x014_monster_model (model), x014_model_of_unit, x014_miss_kind,
      x014_model_scale_of, x007_unit_sound, x008_portrait_of, x017_npc_face, x013_equip_bonus for the four category kinds.
      Batches of at most 60 types per bank, as a battle's. Also the switch-on functions with NO block: every id equal to
      the original (the fallback).
  PD, S2, S1: the disc's own tables (read here in plain loops, the engine's first-match semantics) against the switch-on
      functions on that disc's bank, for every master type the disc numbers; what the master table does not hold (S1 and
      S2 sprite and model, their category lists) is not compared.
  Wide ids: types 255, 300, 999, 1000, 1023 and 0xFFFF with looks of their own read their own row, none of the sentinels
      (0xFF, 0, 999, -1) takes another.
"""
import os, sys, struct, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'data')]
import hybrid
from sh2emu import SH2
import monsters, music, art
from common import disc

BASES = {'X005': 0x0603C900, 'X007': 0x06054500, 'X008': 0x06054500, 'X013': 0x06080000, 'X014': 0x06088000, 'X017': 0x06088000}
BANKAT, REC, OBJ = 0x06020000, 0x06201000, 0x06202000
# the resident look block's place is the header's (the switch-on modules under test are built with it)
BLOCK = int(__import__('re').search(r'define MON_LOOK_ADDR\s+(0x[0-9A-Fa-f]+)',
            open(os.path.join(ROOT, 'decomp', 'include', 'registry_monsters.h')).read()).group(1), 16)
STACK = 0x060FFFF0
A_ALIAS, A_MODEL, A_MOU, A_MISS, A_SCALE = 0x060413FC, 0x06099DE0, 0x06098AC8, 0x06098E3C, 0x06098EE0
A_SOUND, A_PORT8, A_PORT17, A_BONUS, A_EQUIP = 0x06056698, 0x0605AEF8, 0x0608D640, 0x06081754, 0x060816E0
# x007_mon_sheet (a HELPER, 16 Nov 2026): the sprite's look row moved from x005_monster_alias into X007, export 39's only caller,
# so the packed X005 has room; X005 export 39 (0x0603CAD4) stays the fallback. A tree without it reads the sprite in X005
A_SHEET, A_EXPORT39 = 0x0605A134, 0x0603CAD4
SHEET_IN_X007 = 'ORIG(0x0605A134) s32 x007_mon_sheet' in open(os.path.join(ROOT, 'decomp', 's3', 'x007.c'), encoding='utf-8').read()
PROBE = r'''
#include "sf3.h"
#include "registry_monsters.h"
void p_load(const u8 *bank) { mon_look_load(bank); }
'''


def probe_machine():
    work = tempfile.mkdtemp(dir=os.environ.get('TMP'))
    src, obj = os.path.join(work, 'p.c'), os.path.join(work, 'p.o')
    open(src, 'w').write(PROBE)
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, '-DOPT_WIDE_MONSTER_IDS=1', f'-DMON_LOOK_ADDR={BLOCK:#x}', '-I',
                os.path.join(ROOT, 'decomp', 'include'), '-c', src, '-o', obj])
    binp = os.path.join(work, 'p.bin')
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.text', obj, binp])
    sym = {}
    for ln in hybrid.run([hybrid.tool('nm'), obj]).splitlines():
        p = ln.split()
        if len(p) == 3 and p[1] in 'Tt': sym[p[2].lstrip('_')] = int(p[0], 16)
    cpu = SH2()
    cpu.map(0x06000000, 0x2000, open(binp, 'rb').read())
    cpu.map(BLOCK & ~0xFFFF, 0x10000)
    cpu.map(BANKAT, 0x4000)
    cpu.map(0x060FF000, 0x1000)

    def load(bank):
        for i in range(0x4000): cpu.wb(BANKAT + i, bank[i] if i < len(bank) else 0)
        for i in range(8): cpu.wb(BLOCK + i, 0)
        cpu.call(0x06000000 + sym['p_load'], BANKAT, sp=STACK)
        n = cpu.rw(BLOCK + 4) if cpu.rl(BLOCK) == 0x4D4C4F4B else 0
        return bytes(cpu.rb(BLOCK + i) for i in range(8 + 20 * n))
    return load


class M:
    """one module's machine: the module (and its overflow) mapped, the record lookup, the equipment bytes and 1ST's sound stubbed"""
    def __init__(self, data, base, ovl=None):
        c = self.cpu = SH2()
        c.map(base, (len(data) + 0xFFF) & ~0xFFF, data)
        if ovl:
            oa = struct.unpack('>I', ovl[4:8])[0]
            c.map(oa & 0xFFFFF000, ((oa & 0xFFF) + len(ovl) + 0xFFF) & ~0xFFF)
            for i, b in enumerate(ovl[8:]): c.wb(oa + i, b)
        c.map(BLOCK & ~0xFFFF, 0x10000)
        c.map(0x060FF000, 0x1000)
        c.map(REC & ~0xFFF, 0x4000)
        self.cur_k = 5
        c.stubs[0x0602A084] = self._record
        c.stubs[0x060128E8] = lambda cpu: cpu.r.__setitem__(0, cpu.r[4])
        c.stubs[A_EQUIP] = self._equip
        self.set(0, 0, 0)

    def _record(self, cpu): cpu.r[0] = REC if cpu.r[4] >= 0x80 else REC + 0x100
    def _equip(self, cpu):
        out = cpu.r[5]
        vals = [self.cur_k, 10, 0, 0, 0, 0, 0, 0] if cpu.r[4] < 0x80 else [0] * 8
        for i, v in enumerate(vals): cpu.wb(out + i, v)

    def block(self, data):
        for i in range(0x600): self.cpu.wb(BLOCK + i, data[i] if i < len(data) else 0)

    def set(self, wide, legacy, snd_flag=1):
        for i in range(0xB0): self.cpu.wb(REC + i, 0)
        self.cpu.ww(REC + 0x72, wide); self.cpu.wb(REC + 0x78, legacy); self.cpu.wb(REC + 0x97, snd_flag)

    def call(self, addr, *a): return self.cpu.call(addr, *a, sp=STACK)


def s32(v): v &= 0xFFFFFFFF; return v - (1 << 32) if v & 0x80000000 else v


def machines(src, dir_on, tag='S3'):
    """{name: M} for the module files of SRC (a disc: the original; DIR_ON: the switch-on build)"""
    out = {}
    for mod, base in BASES.items():
        if src is None:
            d = open(os.path.join(dir_on, mod + '.BIN'), 'rb').read()
            ovp = os.path.join(dir_on, mod + '.BIN.ovl')
            ovl = open(ovp, 'rb').read() if os.path.exists(ovp) else None
            out[mod] = M(d, base, ovl if ovl and len(ovl) > 8 else None)
        else:
            out[mod] = M(src.read(mod + '.BIN'), base)
    out['X007'].sheet = src is None and SHEET_IN_X007        # the switch-on build: the sprite through x007_mon_sheet
    if out['X007'].sheet:                                     # its export 39 call: the X005 machine's function
        out['X007'].cpu.stubs[A_EXPORT39] = lambda cpu: cpu.r.__setitem__(0, out['X005'].call(A_ALIAS, cpu.r[4]))
    return out


def lookups(ms, wide, legacy):
    """the nine lookups of one monster (record +0x72 wide, +0x78 legacy), the S3 engine's functions"""
    for m in ms.values(): m.set(wide, legacy)
    key = wide if wide else legacy
    r = {}
    r['sprite'] = ms['X007'].call(A_SHEET, key) if ms['X007'].sheet else ms['X005'].call(A_ALIAS, key)
    r['model'] = ms['X014'].call(A_MODEL, key)
    r['model_of_unit'] = ms['X014'].call(A_MOU, 0x80)
    r['miss'] = ms['X014'].call(A_MISS, 0x80)
    mo = ms['X014']
    for o in (68, 70): mo.cpu.ww(OBJ + o, r['model_of_unit'] & 0xFFFF)
    r['scale'] = s32(mo.call(A_SCALE, OBJ))
    r['sound'] = ms['X007'].call(A_SOUND, 0x80)
    r['port8'] = s32(ms['X008'].call(A_PORT8, 0x80))
    r['port17'] = s32(ms['X017'].call(A_PORT17, 0x80))
    for k in range(5, 9):
        ms['X013'].cur_k = k
        r[f'cat{k}'] = ms['X013'].call(A_BONUS, 1, 0x80)
    return r


# ---- the discs' own tables, plain loops (the engines' first-match semantics) ----------------------------------------------
def disc_expect(tag, i, master_row):
    """what the disc's own tables give a monster of id I: {column: value}; None where this test cannot know"""
    d = disc(tag)
    out = {}
    if tag in monsters.ALIASES:
        for kind, key in (('sprite', 'sprite'), ('model', 'model')):
            mod, addr = monsters.ALIASES[tag][kind]
            x = d.read(mod + '.BIN'); o = d.off(mod, addr); v = i
            while x[o] != 0xFF:
                if x[o] == i: v = x[o + 1]; break
                o += 2
            out[key] = v
    else:
        for key, col in (('sprite', 'sprite_index'), ('model', 'model')):
            if master_row.get(col): out[key] = monsters.number(master_row[col])
    x = d.read('X007.BIN')
    if tag in music.PAIRS:
        o = music.PAIRS[tag] - music.X007_BASE[tag]; v = 5
        while x[o] != 0xFF:
            if x[o] == i: v = x[o + 1]; break
            o += 2
        out['sound'] = v
    else:
        a, n = music.MONSTER[tag]
        out['sound'] = x[a - music.X007_BASE[tag] + i]
    f, o = art.MONSTER_PORTRAITS[tag][0]
    xf = d.read(f); g = 0; v = -1
    while True:
        w = struct.unpack_from('>h', xf, o)[0]; o += 2
        if w == -1: break
        if w == 999: g += 1
        elif w == i: v = g | 0x80; break
    out['port8'] = out['port17'] = v
    if tag in monsters.CREATURES:
        a = monsters.CREATURES[tag]
        for k in range(4):
            lst = d.ram('X013', a[k], a[k + 1] - a[k])
            out[f'cat{k + 5}'] = 10 if i in lst[:lst.index(0)] else 0
    return out


def main():
    dir_on = sys.argv[1]
    load = probe_machine()
    master = monsters.master_types()
    bad = []
    d3 = disc('S3')
    orig = machines(d3, None)
    on = machines(None, dir_on)
    by = {tag: {i: t for t, r in master.items() for i in monsters.disc_ids(r, tag)} for tag in monsters.TAGS}

    def check(what, got, want):
        bad.append(f'{what}: got {got}, want {want}')

    # ---- S3: the original binaries against the bank, every id -----------------------------------------------------------
    n_ids = 212
    ids = list(range(n_ids))
    cols = ('sprite', 'model', 'model_of_unit', 'miss', 'scale', 'sound', 'port8', 'port17', 'cat5', 'cat6', 'cat7', 'cat8')
    want = {i: lookups(orig, 0, i) for i in ids}
    n_eq = 0
    for b in range(0, n_ids, 60):
        batch = ids[b:b + 60]
        types = [by['S3'][i] for i in batch]
        blk = load(monsters.bank_bytes(monsters.bank_rows(types, master, 'S3')))
        for m in on.values(): m.block(blk)
        for i, t in zip(batch, types):
            got = lookups(on, t, i if i < 256 else 0xFE)
            diff = [c for c in cols if got[c] != want[i][c]]
            if diff: bad.append(f'S3 id {i:#04x} ({master[t]["name"]}): ' + ', '.join(f'{c} {got[c]} != {want[i][c]}' for c in diff))
            else: n_eq += 1
    print(f'S3: {n_eq} of {n_ids} monster ids give the same {len(cols)} lookups from the bank (original binaries vs switch-on, batches of 60 types)')
    # the fallback: the switch-on functions with no block
    for m in on.values(): m.block(b'')
    n_fb = sum(1 for i in ids if all(lookups(on, 0, i)[c] == want[i][c] for c in cols))
    print(f'S3: {n_fb} of {n_ids} ids equal the original with no block at all (the fallback)')
    if n_fb != n_ids: bad.append(f'fallback: {n_ids - n_fb} ids differ')

    # ---- the other discs: their own tables against their bank -----------------------------------------------------------
    for tag in ('PD', 'S2', 'S1'):
        n, n_eq, skipped, n_amb = 0, 0, set(), 0
        pairs = sorted(by[tag].items())
        for b in range(0, len(pairs), 60):
            batch = pairs[b:b + 60]
            try:
                rows_ = monsters.bank_rows([t for _, t in batch], master, tag)
            except ValueError:                  # S2's Tybalt: special1 0x100 does not fit a record byte (phase 4's gap); the stats are not tested here
                rows_ = monsters.bank_rows([t for _, t in batch], {**master, **{t: {k: ('0x00' if k.startswith('special') and k[7:].isdigit() and monsters.number(v) > 255 else v) for k, v in master[t].items()} for _, t in batch}}, tag)
            blk = load(monsters.bank_bytes(rows_))
            for m in on.values(): m.block(blk)
            for i, t in batch:
                if monsters.disc_ids(master[t], tag)[0] != i:          # another id of a type the disc numbers several times: the type keeps the first's looks (phase 4's gap 1)
                    n_amb += 1
                    continue
                exp = disc_expect(tag, i, master[t])
                got = lookups(on, t, i & 0xFF)
                n += 1
                diff = [c for c in exp if got[c] != exp[c]]
                if diff: bad.append(f'{tag} id {i:#04x} ({master[t]["name"]}, type {t:#x}): ' + ', '.join(f'{c} {got[c]} != {exp[c]}' for c in diff))
                else: n_eq += 1
                skipped |= {c for c in ('sprite', 'model', 'cat5') if c not in exp}
        print(f'{tag}: {n_eq} of {n} ids give the same lookups as the disc\'s own tables (plus {n_amb} more ids of a type the disc numbers several times: the type keeps the first id\'s looks)' + (f' (not compared, the master holds no {sorted(skipped)})' if skipped else ''))

    # ---- wide ids, sentinels ----------------------------------------------------------------------------------------------
    rows = []
    for k, t in enumerate((255, 300, 999, 1000, 1023, 0xFFFF, 0x7FFF)):
        look = dict(sprite_sheet=0x20 + k, hud_figure=0x20 + k, model=0x30 + k, sound=9 + k, portrait=17 + k,
                    categories=1 << (k % 4), scale=0x18000 + k, miss_kind=1, name_msg=0x6400 + k)
        rows.append(dict(type_id=t, legacy_id=0xFE, flags=0, base_id=t, stats=bytes(76), look=look))
    blk = load(monsters.bank_bytes(rows))
    for m in on.values(): m.block(blk)
    for r in rows:
        k, lk, t = 0, r['look'], r['type_id']
        k = [x['type_id'] for x in rows].index(t)
        g = lookups(on, t, 0xFE)
        w = dict(sprite=lk['sprite_sheet'], model=lk['model'], sound=lk['sound'], port8=lk['portrait'] | 0x80,
                 port17=lk['portrait'] | 0x80, cat5=10 if lk['categories'] & 1 else 0, cat6=10 if lk['categories'] & 2 else 0,
                 cat7=10 if lk['categories'] & 4 else 0, cat8=10 if lk['categories'] & 8 else 0)
        diff = [c for c in w if g[c] != w[c]]
        if diff: bad.append(f'wide type {t:#x}: ' + ', '.join(f'{c} {g[c]} != {w[c]}' for c in diff))
    print(f'wide types 255, 300, 999, 1000, 1023, 0xFFFF, 0x7FFF each read their own row: {"ok" if not [b for b in bad if b.startswith("wide")] else "WRONG"}')
    print('WRONG:' if bad else 'all as expected', len(bad))
    for b in bad[:40]: print('  ', b)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
