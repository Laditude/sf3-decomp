"""The tables the randomizer tools read, for each of the four discs (S1, S2, S3, PD; translated or the
original US releases): items, monsters, the scene table (scene file -> map, place name), battle placement
tables, shops, and every item placement (docs/RANDOMIZER.md, "Items" and "All-scenario item list").

    game = Game(Disc(image))         # the scenario is told by its battle files (X1BTL101, 201, 301, P01)

Offsets are file offsets unless a name ends in _RAM. Where they come from:
  items       X002 rows of 24 bytes {u16 price, u8 type, u8 flags, ...}; S1 0x2B28 and S2 0x2E9C (256
              items), S3 0x354C and the PD 0x35FC (300). Names, type names, monster names and place
              names are strings of a dialogue bank (every bank carries them): S3 items 0x51C + id, types
              0x81B + type, monsters 0x648 + id, places 0x20A + location - 1.
  monsters    X019 records of 0x4C bytes: S1 and S2 from +0x0C (142 and 191), S3 and the PD from
              +0xEB0 (212). +0 HP, +3 level, +58 the item it drops, +0x41 movement type.
  scenes      X002's scene table, 16-byte rows {location, scene file, sheet, text bank, music, map,
              ?, battle sheet} of GFS file ids (S1 0x47A4, S2 0x4BD8, S3 0x57D0, PD 0x58BC).
  scene files load at 0x0605E000 (S1 0x0605F000). Header slot 1 (+0x0C) is the talk table (chests),
              battles keep P (-> 5 placement-table pointers) in slot 3 (+0x24; S1 slot 2, +0x18).
              Placement tables: count at +0, 52 slots of 0x34 bytes from +0x0A (S1 72):
              docs/BATTLE_TABLES.md.
  shops       X023 (loaded at 0x06078000): one literal each points at the shop, deal and haggle pointer
              tables (S1 0x2C5C / 0x0F68 / 0x1024, S2 0x2DC0 / 0x0F80 / 0x103C, S3 0x2F70 / 0x10C8 /
              0x1184, PD 0x2F78 / 0x10D0 / 0x118C). A shop list is u32 items ending in 0; S3's and the
              PD's deal lists start with a u32 game flag; haggle lists are {u32 item, u32 flag} pairs.
              Scenes open shops through X023 slot 1 (weapons) and 2 (items) as (keeper, shop id, first
              line, labels); list = id % 100, + 20 for item shops. Deal and haggle list k belong to town
              k. Churches are loaded at the same address and called without lines.
"""
import os, sys, struct, collections
HERE = os.path.dirname(os.path.abspath(__file__))
for p in ('text', 'port', 'sh2'): sys.path.insert(0, os.path.join(HERE, '..', p))
import x5lib

SCENARIOS = {
    'S1': dict(product='MK-81383', x002=0x06028800, items=0x2B28, n_items=256, item_names=0x34A, type_names=0x6ED,
               monster_names=0x44A, monsters=142, x019=0x0C, scenes=0x47A4, n_scenes=173, places=0x593,
               shops=0x2C5C, deals=0x0F68, haggles=0x1024, deal_flag=False, x1=0x0605F000, battle_p=0x18,
               slots=72, battle='X1BTL101.BIN'),
    'S2': dict(product='GS-9188', x002=0x0602A000, items=0x2E9C, n_items=256, item_names=0x4FB, type_names=0x782,
               monster_names=0x5FB, monsters=191, x019=0x0C, scenes=0x4BD8, n_scenes=206, places=0x1E5,
               shops=0x2DC0, deals=0x0F80, haggles=0x103C, deal_flag=False, x1=0x0605E000, battle_p=0x24,
               slots=52, battle='X1BTL201.BIN'),
    'S3': dict(product='GS-9203', x002=0x0602A000, items=0x354C, n_items=300, item_names=0x51C, type_names=0x81B,
               monster_names=0x648, monsters=212, x019=0xEB0, scenes=0x57D0, n_scenes=169, places=0x20A,
               shops=0x2F70, deals=0x10C8, haggles=0x1184, deal_flag=True, x1=0x0605E000, battle_p=0x24,
               slots=52, battle='X1BTL301.BIN'),
    'PD': dict(product='6106979', x002=0x0602A000, items=0x35FC, n_items=300, item_names=0x40D, type_names=0x70C,
               monster_names=0x539, monsters=212, x019=0xEB0, scenes=0x58BC, n_scenes=30, places=0x20B,
               shops=0x2F78, deals=0x10D0, haggles=0x118C, deal_flag=True, x1=0x0605E000, battle_p=0x24,
               slots=52, battle='X1BTLP01.BIN'),
}
ORDER = ('S1', 'S2', 'S3', 'PD')
X023_RAM = 0x06078000
SHOP_CALLS = {0x0607800C: 'weapon shop', 0x06078018: 'item shop'}    # X023 slots 1 and 2
REC, DROP, MOVE = 0x4C, 58, 0x41
ROW = 24
TABLE_SLOTS_AT, SLOT = 0x0A, 0x34
BARREL = 0x5F                          # the barrel monster, the same id on every disc
CHEST, LOCKED, GOLD = 0x100, 0x101, 0x200      # talk-table actions (u16 at +8): item chest, chest only monsters open, gold
FOUND = ('chest', 'locked', 'barrel', 'held', 'drop')
STORE = ('shop', 'deal', 'haggle')

u16 = lambda d, o: struct.unpack_from('>H', d, o)[0]
s16 = lambda d, o: struct.unpack_from('>h', d, o)[0]
u32 = lambda d, o: struct.unpack_from('>I', d, o)[0]


def detect(disc):
    tags = [t for t in ORDER if SCENARIOS[t]['battle'] in disc.files]
    if len(tags) != 1: raise SystemExit(f'not an SF3 scenario disc (battle files found for {tags or "none"})')
    return tags[0]


class Game:
    """one disc's tables (disc: anything with .files and .read(name), e.g. s3_swap.Disc)"""
    def __init__(self, disc, tag=None):
        self.disc, self.tag = disc, tag or detect(disc)
        self.c = c = SCENARIOS[self.tag]
        self.files = disc.files
        self.x002 = disc.read('X002.BIN')
        names = {disc.by_index.get(u16(self.x002, c['scenes'] + 16 * r + 2)) for r in range(min(c['n_scenes'], 4))}
        if not all(n and n.startswith('X1') for n in names):
            raise SystemExit(f'{self.tag}: the scene table is not where this tool expects it (another disc version?)')
        self._bank = self._rows = self._shop_towns = None

    def read(self, name): return self.disc.read(name)

    # ---- text ---------------------------------------------------------------------------------------
    @property
    def bank(self):
        if self._bank is None:
            name = 'X5SAMPLE.BIN' if 'X5SAMPLE.BIN' in self.files else max(
                (e for e in self.files.values() if e['name'].startswith('X5') and not e['name'].startswith('X5JI')),
                key=lambda e: e['size'])['name']
            self._bank = x5lib.X5(self.read(name), name)
        return self._bank

    def text(self, i):
        s = self.bank.strings
        return x5lib.codes_to_text(s[i]).split('{')[0].strip() if 0 <= i < len(s) else ''

    # ---- items and monsters -------------------------------------------------------------------------
    def items(self):
        """[{id, name, type, type_name, price, flags}]"""
        c, out = self.c, []
        for i in range(c['n_items']):
            r = self.x002[c['items'] + ROW * i:][:ROW]
            out.append(dict(id=i, name=self.text(c['item_names'] + i), type=r[2],
                            type_name='Item' if r[2] == 1 else self.text(c['type_names'] + r[2]), price=u16(r, 0), flags=r[3]))
        return out

    def monster_records(self):
        x019, c = self.read('X019.BIN'), self.c
        return [x019[c['x019'] + REC * m:][:REC] for m in range(c['monsters'])]

    def monster_name(self, m):
        return self.text(self.c['monster_names'] + m) if 0 <= m < self.c['monsters'] else f'monster {m:#x}'

    # ---- scenes -------------------------------------------------------------------------------------
    def scene_rows(self):
        """[{row, location, place, x1, sheet, mpd, chr}] (file names; None where the id names no file)"""
        if self._rows is None:
            c, by = self.c, self.disc.by_index
            self._rows = []
            for r in range(c['n_scenes']):
                loc, x1, chp, x5, music, mpd, _, chr_ = struct.unpack_from('>8H', self.x002, c['scenes'] + 16 * r)
                self._rows.append(dict(row=r, location=loc, place=self.text(c['places'] + loc - 1) if loc else '',
                                       x1=by.get(x1), sheet=by.get(chp), mpd=by.get(mpd), chr=by.get(chr_)))
        return self._rows

    def rows_of(self, x1):
        return [r for r in self.scene_rows() if r['x1'] == x1]

    def where(self, x1):
        """(place names, map files) of the rows that use a scene file, each joined with ' / '"""
        rows = self.rows_of(x1)
        j = lambda k: ' / '.join(dict.fromkeys(r[k] for r in rows if r[k]))
        return j('place'), j('mpd')

    def scene_files(self):
        return sorted(n for n in self.files if n.startswith('X1') and n.endswith('.BIN') and n != 'X1BTL99.BIN')

    # ---- battles ------------------------------------------------------------------------------------
    def battle_tables(self, x1, d=None):
        """[(table number 1-5, file offset of the table)] of a battle scene file ([] for other scenes)"""
        d = d if d is not None else self.read(x1)
        base, lim = self.c['x1'], self.c['x1'] + len(d)
        if len(d) < 0x40: return []
        p = u32(d, self.c['battle_p'])
        if not base <= p < lim - 4: return []
        q = u32(d, p - base)
        if not base <= q < lim - 20: return []
        out = []
        for t in range(5):
            tp = u32(d, q - base + 4 * t)
            if base <= tp < lim - TABLE_SLOTS_AT and 0 <= s16(d, tp - base) <= self.c['slots']:
                out.append((t + 1, tp - base))
        return out

    def slots(self, x1, d=None):
        """[(table, slot index, file offset of the slot)] of a battle scene file, unused slots included"""
        d = d if d is not None else self.read(x1)
        return [(t, i, T + TABLE_SLOTS_AT + SLOT * i) for t, T in self.battle_tables(x1, d) for i in range(s16(d, T))]

    def battles(self):
        return [n for n in self.scene_files() if n.startswith('X1BTL') and self.battle_tables(n)]

    # ---- shops --------------------------------------------------------------------------------------
    def shop_pointers(self, key):
        x023 = self.read('X023.BIN')
        tab, out = u32(x023, self.c[key]) - X023_RAM, []
        while 0 <= tab + 4 * len(out) < len(x023) - 3:
            p = u32(x023, tab + 4 * len(out))
            if not X023_RAM <= p < X023_RAM + len(x023): break
            out.append(p)
        return out

    def shop_towns(self):
        """{shop list: [(shop kind, shop id, scene file)]} from the scenes' X023 calls"""
        if self._shop_towns is None:
            out = collections.defaultdict(list)
            needles = [struct.pack('>I', a) for a in SHOP_CALLS]
            x023 = self.files['X023.BIN']['dirindex']
            for x1 in self.scene_files():
                d = self.read(x1)
                if not any(n in d for n in needles): continue
                calls = call_args(d, self.c['x1'], x1)
                if not any(regs.get('r4') == x023 for _, regs in calls): continue   # other modules load there too (churches)
                for target, regs in calls:
                    sid = regs.get('r5')
                    # (keeper, shop id, first line, labels): a church loaded at the same address takes no lines
                    if not all(isinstance(regs.get(r), int) for r in ('r4', 'r6', 'r7')): continue
                    if target in SHOP_CALLS and isinstance(sid, int) and (0 < sid < 20 or 100 < sid < 120):
                        k = sid % 100 + (20 if sid >= 100 else 0)
                        if (SHOP_CALLS[target], sid, x1) not in out[k]: out[k].append((SHOP_CALLS[target], sid, x1))
            self._shop_towns = dict(out)
        return self._shop_towns

    def town_of(self, k):
        """place names of the scenes that open shop list k"""
        return ' / '.join(dict.fromkeys(p for _, _, x1 in self.shop_towns().get(k, []) for p in [self.where(x1)[0]] if p))


def call_sites(d, base, name=''):
    """every jsr through a literal in a scene file's code, as {fn, pc, target, regs, src}: regs = the values
    r0-r14 hold at the call (constants, literals and register copies seen in the same straight run, the
    delay slot included; r0-r7 forgotten after a call), src = for a value loaded from a literal pool, the
    pool's address and size and the loading instruction (pc)"""
    from x1scan import Scene, reg_of
    from disasm import decode
    try: m = Scene(d, base, name).m
    except Exception: return []
    out = []

    def step(x, pc, regs, src, imm):
        if x.mn == 'mov' and x.ops.startswith('#'):
            v, r = x.ops[1:].split(','); regs[r] = int(v); src.pop(r, None); imm[r] = pc
        elif x.lit is not None and m.inside(x.lit):
            r = reg_of(x.ops); regs[r] = m.l(x.lit) if x.litsize == 4 else m.w(x.lit); src[r] = (x.lit, x.litsize, pc)
            imm.pop(r, None)
        elif x.mn == 'mov' and '@' not in x.ops and x.ops.count(',') == 1:
            a, b = (t.strip() for t in x.ops.split(','))
            if a in regs: regs[b] = regs[a]; src.pop(b, None); src.update({b: src[a]} if a in src else {})
            else: regs.pop(b, None); src.pop(b, None)
            imm.pop(b, None); imm.update({b: imm[a]} if a in imm else {})
        else:
            dst = reg_of(x.ops)
            if dst in regs and not x.mn.startswith('cmp') and x.mn != 'tst': regs.pop(dst, None); src.pop(dst, None)
            if not x.mn.startswith('cmp') and x.mn != 'tst': imm.pop(dst, None)

    for e, f in m.funcs.items():
        pcs = sorted(f['code']); regs, src, imm = {}, {}, {}
        for i, pc in enumerate(pcs):
            if i and pcs[i - 1] != pc - 2: regs, src, imm = {}, {}, {}
            x = decode(m.w(pc), pc)
            if x.mn == 'jsr':
                at, at_src, at_imm = dict(regs), dict(src), dict(imm)
                if pc + 2 in f['code']: step(decode(m.w(pc + 2), pc + 2), pc + 2, at, at_src, at_imm)
                # imm: for a value set by `mov #v,rN`, the pc of that instruction (its low byte is v)
                out.append(dict(fn=e, pc=pc, target=regs.get(x.ops[1:]), regs=at, src=at_src, imm=at_imm))
                for r in ('r0', 'r1', 'r2', 'r3', 'r4', 'r5', 'r6', 'r7'): regs.pop(r, None); src.pop(r, None); imm.pop(r, None)
            else:
                step(x, pc, regs, src, imm)
    return out


def call_args(d, base, name=''):
    """[(call target, {register: value})] for every jsr through a literal in a scene file's code (call_sites)"""
    return [(c['target'], c['regs']) for c in call_sites(d, base, name)]


def pool_loads(d, base, name=''):
    """{pool address: [pcs of the instructions that load it]} of a scene file's code"""
    from x1scan import Scene
    from disasm import decode
    try: m = Scene(d, base, name).m
    except Exception: return {}
    out = collections.defaultdict(list)
    for e, f in m.funcs.items():
        for pc in f['code']:
            x = decode(m.w(pc), pc)
            if x.lit is not None and m.inside(x.lit): out[x.lit].append(pc)
    return out


# ---- item placements --------------------------------------------------------------------------------
class Placement:
    """one item on the disc: kind (FOUND, STORE, or 'gold' whose 'item' is an amount), the bytes that hold
    it (file, off, size: the low 9 bits are the item), the group of placements that are one pickup, and
    readable context (where; scene, monster, flag, list for the catalogue)"""
    __slots__ = ('kind', 'file', 'off', 'size', 'item', 'group', 'where', 'scene', 'monster', 'flag', 'list')

    def __init__(self, kind, file, off, size, item, group, where, scene=None, monster=None, flag=None, list=None):
        self.kind, self.file, self.off, self.size, self.item, self.group, self.where = kind, file, off, size, item, group, where
        self.scene, self.monster, self.flag, self.list = scene, monster, flag, list


def placements(game, gold=False):
    """every item placement of a disc (gold rows only with gold=True: their value is an amount)"""
    c, out = game.c, []
    base = c['x1']
    for name in game.scene_files():
        d = game.read(name)
        if len(d) < 0x40: continue
        p = u32(d, 0x0C)
        if base <= p < base + len(d):
            o, k = p - base, 0
            while o + 12 <= len(d) and k < 256:
                key, flag, _, action, item = struct.unpack_from('>IHHHH', d, o)
                if key >> 16 == 0xFFFF: break
                if action in (CHEST, LOCKED) and item & 0x1FF:
                    kind = 'chest' if action == CHEST else 'locked'
                    out.append(Placement(kind, name, o + 10, 2, item & 0x1FF, ('flag', flag, item & 0x1FF),
                                         f'{name} talk row {k} (flag {flag:#x})', scene=name, flag=flag,
                                         list=(key >> 16 & 0x3FFF, key & 0xFF)))
                elif action == GOLD and gold:
                    out.append(Placement('gold', name, o + 10, 2, item, ('flag', flag, 'gold'),
                                         f'{name} talk row {k} (flag {flag:#x})', scene=name, flag=flag,
                                         list=(key >> 16 & 0x3FFF, key & 0xFF)))
                o += 12; k += 1
        if name.startswith('X1BTL'):
            for t, i, s in game.slots(name, d):
                m, item = s16(d, s), u16(d, s + 6) & 0x1FF
                if m < 0 or s16(d, s + 2) == -1 or not item: continue
                kind = 'barrel' if m == BARREL else 'held'
                out.append(Placement(kind, name, s + 6, 2, item, (name, s + 6), f'{name} table {t} slot {i}',
                                     scene=name, monster=m, flag=u16(d, s + 50) if m == BARREL else None))
    for m, r in enumerate(game.monster_records()):
        if u16(r, DROP) & 0x1FF:
            o = c['x019'] + REC * m + DROP
            out.append(Placement('drop', 'X019.BIN', o, 2, u16(r, DROP) & 0x1FF, ('X019.BIN', o), f'monster {m:#04x}', monster=m))
    x023 = game.read('X023.BIN')
    shops = game.shop_pointers('shops')
    for i, p in enumerate(shops):
        for j, o in enumerate(list_words(x023, p - X023_RAM)):
            out.append(Placement('shop', 'X023.BIN', o, 4, u32(x023, o) & 0x1FF, ('X023.BIN', o), f'shop list {i} item {j} ({p:#x})', list=i))
    skip = 4 if c['deal_flag'] else 0
    for i, p in enumerate(game.shop_pointers('deals')):
        flag = u32(x023, p - X023_RAM) if skip else None
        for j, o in enumerate(list_words(x023, p - X023_RAM + skip)):
            out.append(Placement('deal', 'X023.BIN', o, 4, u32(x023, o) & 0x1FF, ('X023.BIN', o), f'deal list {i} item {j} ({p:#x})',
                                 list=i, flag=flag))
    for i, p in enumerate(game.shop_pointers('haggles')):
        if p in shops: continue
        for j, o in enumerate(list_words(x023, p - X023_RAM, step=8)):
            out.append(Placement('haggle', 'X023.BIN', o, 4, u32(x023, o) & 0x1FF, ('X023.BIN', o), f'haggle list {i} item {j} ({p:#x})',
                                 list=i, flag=u32(x023, o + 4)))
    seen, uniq = set(), []                       # one placement per byte position (shops share lists)
    for pl in out:
        if (pl.file, pl.off) not in seen: seen.add((pl.file, pl.off)); uniq.append(pl)
    return uniq


def list_words(d, o, step=4):
    """offsets of a 0-ended list's item words"""
    out = []
    while 0 <= o and o + 4 <= len(d) and u32(d, o) and len(out) < 64:
        out.append(o); o += step
    return out
