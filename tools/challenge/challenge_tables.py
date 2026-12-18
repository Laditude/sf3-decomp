"""Challenge Battles, phase 1 (18 Dec 2026, the owner's rules: Work/incoming/challenge_battles_2026-12-18; docs/CHALLENGE_BATTLES.md):
the data the owner's rules ask for, per scenario and battle number, worked out from the player's discs at build time, as
one workbook per scenario for the owner to check. Nothing here goes into the repository: the output is game data.

    python -B tools/challenge/challenge_tables.py [--tags S1,S2,S3] [--out DIR] [--promote 10] [--p2 20]

Reads (every value from the player's disc through the data tables, tools/data; nothing from SF3X or the patcher):
  items, characters, character_classes, promotions, classes   (tools/data/items.py, characters.py, classes.py)
  shop_lists, shop_deals, shop_rare, shop_calls                (tools/data/shops.py; X023's lists, the scenes' shop calls)
  blacksmith_materials                                         (tools/data/blacksmith.py; the forge's table)
  scenes                                                       (tools/data/scenefiles.py; battle ids, scene files)
  chests, locked chests, barrels                               (tools/randomizer/scenario.py placements: the scene files'
                                                                talk tables and the battles' placement slots)
  joins and gifts (optional)                                   the screenplay workbook Work/script/screenplay/<tag>_screenplay.xlsx
                                                                (tools/text/screenplay_sheet.py, made from the player's discs);
                                                                without it the join points fall back to the character ids
What is the project's own knowledge, not the disc's (kept here): the battle numbering and the towns between battles (the
owner's chrono cut, Work/incoming/chrono_2026-11-11/chrono cut.xlsx: B1-B30 / B31 per scenario), which scene files make up
each town and which shop ids it opens, each scenario's character ids, the item names the owner's rules use.

Every reading of the owner's rules that is not settled is the recommended one of docs/CHALLENGE_BATTLES.md's questions and is
named in the workbook's About tab; --promote / --p2 change the promotion levels (question CB-4).
DIR (default Work/challenge): challenge_S1.xlsx, challenge_S2.xlsx, challenge_S3.xlsx and report.txt."""
import os, re, sys, argparse, collections

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
for _p in ('data', 'randomizer', 'text', 'disc'):
    _d = os.path.join(REPO, 'tools', _p)
    if _d not in sys.path: sys.path.insert(0, _d)
import common                                    # noqa: E402  (tools/data)
import items as items_mod                        # noqa: E402
import characters as chars_mod                   # noqa: E402
import classes as classes_mod                    # noqa: E402
import shops as shops_mod                        # noqa: E402
import blacksmith as smith_mod                   # noqa: E402
import scenefiles as scenes_mod                  # noqa: E402
import scenario as rscen                         # noqa: E402  (tools/randomizer)

# ------------------------------------------------------------------------------------------- the project's knowledge
# Battle numbers (the owner's chrono cut): battle N's id. N <= 29: the scenario's first id + N. The last battles are
# several ids (floors, parts); the first id is the one the challenge is keyed by (question CB-2).
FIRST_ID = dict(S1=0x00, S2=0x28, S3=0x50)
COUNT = dict(S1=30, S2=30, S3=31)
# S1: ids 0x01-0x1D are B1-B29 (id = N); the chrono cut's B30 has no story battle id of its own on the disc (0x79 "Battle
# for Aspia" is an unused row, 0x1E-0x21 the optional shrines): question CB-2.
LAST = {('S1', 30): [], ('S2', 30): [0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D],
        ('S3', 30): [0x6E, 0x6F, 0x75, 0x70, 0x76, 0x71, 0x77, 0x72, 0x73], ('S3', 31): [0x74]}
NOTE_LAST = {('S1', 28): 'the Titan of Aspia, first part (0x1C)',
             ('S1', 29): 'the Titan of Aspia, second part (0x1D)',
             ('S1', 30): 'the chrono cut has a B30 after B29; S1 has no further story battle id (0x79 "Battle for Aspia" is an '
                         'unused row; 0x1E-0x21 are the optional shrines): CB-2',
             ('S2', 30): 'the Ruins, floors 1-7 and the bottom floor (0x46-0x4D): one challenge or eight (CB-2)',
             ('S3', 30): 'the Ruins of the Wise L1-L9 (0x6E-0x73, 0x75-0x77): one challenge or nine (CB-2)',
             ('S3', 31): 'the Ruins of the Wise L10 (0x74)'}


def ids_of(tag, n):
    """battle n's ids (the first keys the challenge)"""
    if (tag, n) in LAST: return LAST[tag, n]
    return [FIRST_ID[tag] + n]


# The towns between battles (the owner's chrono cut), each: after battle P (0: before battle 1), its name, the shop ids
# it opens (shop id % 100 is the town's number: the deal lists 0..k open in town k), and the scene files that belong to
# it (a name ending in '*' is a prefix). A scene file of the scenario's that holds a chest and is in no town and no
# battle is listed in the workbook's "Unplaced" tab.
TOWNS = {
    'S1': [
        (0, 'Saraband', [101], ['X1OP103', 'X1S_RM*', 'X1S_SHOP', 'X1SARA0*']),
        (3, 'Balsamo', [2, 102], ['X1BALSA', 'X1BAL_*']),
        (4, 'Dwarf Valley (field)', [], ['X1BTL03']),
        (5, 'Railhead', [3, 103], ['X1RAIL*', 'X1EKI', 'X1HEYA*', 'X1HOME']),
        (8, 'Train', [4, 104], ['X1GDI*']),
        (10, 'Quonus', [5, 105, 113], ['X1OBA*', 'X1YAKA*', 'X1BOCHI*']),
        (13, 'Vagabond', [6, 106], ['X1BAKA', 'X1BAKAIN']),
        (15, 'Aspia', [7, 107], ['X1ASCASL', 'X1A_RM*', 'X1JOUSAI', 'X1Z_AS', 'X1FED06', 'X1DAM']),
        (16, 'Storich', [8, 108], ['X1STRI*']),
        (19, 'Flagard', [9, 109, 114], ['X1RINO*', 'X1FURIN*']),
        (21, 'Lookover', [10, 110], ['X1OBU', 'X1OBROOM', 'X1TOUE*']),
        (23, 'Vagabond (again)', [11, 111], ['X1BAKA2']),
        (24, 'Malorie', [7, 12, 112], ['X1MAR*', 'X1MY_RM*']),
        (26, 'Aspia North Plain (field)', [], ['X1BTL26']),
    ],
    'S2': [
        (0, 'Saraband Docks', [], ['X1SNIOKI']),
        (1, 'Saraband', [101], ['X1S2SRM*', 'X1SERM2*']),
        (2, 'Balsamo', [2, 102], ['X12BAL*']),
        (3, 'Dusty', [3, 103], ['X1DUSTY', 'X1DUIN*']),
        (4, 'Dusty Mountain Trail (field)', [], ['X1B4_DAS']),
        (5, 'Anafect', [4, 104], ['X1ANA', 'X1FTIN_A', 'X1HASBTL']),
        (8, 'Rhineside', [5, 105], ['X1LINE', 'X1L_RM*', 'X1L_HON', 'X1TAID00']),
        (10, 'Stump', [6, 106], ['X1STAMP*', 'X1STAIN']),
        (13, 'Barrand', [7, 107], ['X1B_LAND', 'X1B_ROYA', 'X1B_YAKA', 'X1B_RM*', 'X1B_SANB']),
        (15, 'Elbesem', [8, 108], ['X1ELT', 'X1ELTIN*']),
        (18, 'Seagate', [9, 109], ['X1FNKA00', 'X1ELINA', 'X1ELINB', 'X1ZOKU04']),
        (20, 'Saraband (again)', [10, 110], ['X1S_RM5*', 'X1SO_*', 'X1SOGEST', 'X1GURABI', 'X1S_SOTO']),
        (23, 'Airo', [11, 111], ['X1AIRO*']),
        (24, 'Swampland', [12, 112], ['X1SWND', 'X1SUWAN', 'X1SWA_*']),
        (26, 'Storich', [13, 113], ['X1ST2*', 'X1STIN', 'X1T_MIZU', 'X1MGMA02']),
        (29, 'Ruins (field)', [], ['X1TMAP01']),
    ],
    'S3': [
        (1, 'Flagship', [101], ['X1FNKA01']),
        (2, 'Destonia', [3, 103], ['X1D_PORT', 'X1D_FACT', 'X1DST_I']),
        (4, 'Destonia (again), Great Cavern', [], ['X1DIDO*']),
        (6, 'Foothills', [4, 104], ['X1FUTT*']),
        (8, 'Guarder', [5, 105], ['X1GUILD', 'X1GLRM*', 'X1GL_BAR']),
        (11, 'Baersol', [6, 106], ['X1BEER*', 'X1BUBBLE']),
        (13, 'Aspia', [107], ['X1A_RM01', 'X1ASCASL']),
        (15, 'Aural', [8, 108], ['X1OHRAL', 'X1OH_RM', 'X1OHCAVE']),
        (18, 'Maya', [9, 109], ['X1SC3000', 'X1MAYA*']),
        (20, 'Bowlet', [10, 110], ['X1PARIN', 'X1HOWIN']),
        (22, 'Dormant', [11, 111], ['X1DLMANT', 'X1DLROOM']),
        (25, 'Flagship (again)', [12, 112], ['X1FNKA6']),
        (27, 'Remotest', [13, 113], ['X1LEMIN*', 'X1LEMONC']),
    ],
}
# each scenario's characters (ids; the pool "from that scenario", question CB-1 for S3's carried members)
CHAR_IDS = dict(S1=range(0x00, 0x14), S2=range(0x14, 0x28), S3=range(0x00, 0x3B))
# the new game's members (X033's new game; ENGINE_NOTES "The new game"): battle 1 from the start
START = dict(S1=[0x00], S2=[0x14], S3=[0x07, 0x1F, 0x20, 0x28, 0x2A])
# blacksmith (the owner's rules): {slot: [(first, last, chance rank 0 high / 1 middle / 2 low or 'ori')]}
SMITH = {'S1': dict(primary=[(21, 24, 0), (25, 27, 1), (28, 30, 2)], secondary=[(23, 26, 0), (27, 29, 1), (30, 30, 2)]),
         'S3': dict(primary=[(7, 10, 0), (11, 14, 1), (15, 20, 2), (21, 31, 'ori')],
                    secondary=[(9, 13, 0), (14, 18, 1), (19, 23, 2), (24, 31, 'ori')])}
SMITH['S2'] = SMITH['S1']
MITHRIL, ORICHALCUM = 0x65, 0x11E
# the owner's item names; the discs' own names in brackets where they differ (matched case-blind, first found)
ITEM_NAMES = {'Healing Herb': ('healing herb', 'medical herb'), 'Antidote Herb': ('antidote herb', 'antidote'),
              'Healing Drop': ('healing drop',), 'Fairy Powder': ('fairy powder',), 'Goddess Tear': ('goddess tear',),
              'Potion': ('potion',)}
CASTER_TYPES = {0x3C, 0x3D, 0x3E, 0x3F}                 # Rod, Wand, Ankh, Staff
CASTER_ALSO = ('Pendolf',)                              # the owner: "including Pendolf"
HERO_WORDS = ('hero', 'dragon', 'wolf', 'were')         # "heroes, dragons, werewolves, dragon men": the class names
XP, WXP1, WXP2, FRIEND, FRIEND_CAP = 80, 10, 6, 2, 44
SKILL_STEPS = (70, 150, 250)

# ------------------------------------------------------------------------------------------- helpers
def num(v, d=0):
    if v is None: return d
    v = str(v).strip()
    if not v: return d
    try: return int(v, 0)
    except ValueError:
        try: return int(float(v))
        except ValueError: return d


def match(name, pats):
    base = name[:-4] if name.upper().endswith('.BIN') else name
    return any(base.startswith(p[:-1]) if p.endswith('*') else base == p for p in pats)


class Scenario:
    def __init__(self, tag, report):
        self.tag, self.report = tag, report
        d = self.d = common.disc(tag)
        self.items = {num(r['id']): r for r in items_mod.TABLE.read(d)}
        self.chars = {num(r['id']): r for r in chars_mod.TABLE.read(d)}
        self.rows = collections.defaultdict(dict)               # character -> class -> class row
        for r in chars_mod.CLASSES_TABLE.read(d): self.rows[num(r['character'])][num(r['class'])] = r
        self.promos = {}
        if chars_mod.PROMOTIONS.available(d):
            for r in chars_mod.PROMOTIONS.read(d): self.promos[(num(r['character']), num(r['from_class']))] = num(r['to_class'])
        self.classes = {num(r['id']): r for r in classes_mod.TABLE.read(d)}
        tabs = {t.name: t for t in shops_mod.TABLES}
        self.shop_lists = {num(r['list']): [num(x) & 0x1FF for x in r['items'].split()] for r in tabs['shop_lists'].read(d)}
        self.deals = {num(r['list']): (num(r.get('flag')), [num(x) & 0x1FF for x in r['items'].split()]) for r in tabs['shop_deals'].read(d)}
        self.rare = {num(r['list']): [num(x) & 0x1FF for x in r['items'].split()] for r in tabs['shop_rare'].read(d)}
        self.calls = tabs['shop_calls'].read(d)
        self.smith = smith_mod.TABLES[0].read(d)
        sc = next(t for t in scenes_mod.TABLES if t.name == 'scenes')
        self.scenes = sc.read(d)
        self.hero_list = set()
        if chars_mod.HEROES.available(d):
            self.hero_list = {num(r.get('character', r.get('id'))) for r in chars_mod.HEROES.read(d)}
        self.game = rscen.Game(d, tag)
        self.place = rscen.placements(self.game)
        self.names = {k: (r.get('name') or '').strip() for k, r in self.items.items()}
        self.type_range = collections.defaultdict(int)
        for k, r in self.items.items():
            t = num(r['type'])
            if 10 <= t < 100: self.type_range[t] = max(self.type_range[t], num(r['range_max']))
        self.ids = {}
        for want, alts in ITEM_NAMES.items():
            hit = next((k for a in alts for k, n in sorted(self.names.items()) if n.lower() == a), None)
            self.ids[want] = hit
            if hit is None: report.append(f'{tag}: no item named {want} {alts} on this disc')

    # ---- names
    def iname(self, i): return f'{self.names.get(i, "?")} ({i:#05x})' if i else ''

    def cname(self, c): return (self.chars.get(c) or {}).get('name', f'#{c}')

    def clname(self, k): return (self.classes.get(k) or {}).get('name', f'{k:#04x}')

    def tier(self, k): return num((self.classes.get(k) or {}).get('tier'), 0)

    # ---- the story's order
    def battle_rows(self):
        """{battle id: [scene file]}"""
        out = collections.defaultdict(list)
        for r in self.scenes:
            b = num(r.get('battle'))
            if b: out[b].append(r['x1_name'])
        return out

    def battle_no(self):
        """{battle id: battle number}"""
        out = {}
        for n in range(1, COUNT[self.tag] + 1):
            for b in ids_of(self.tag, n): out.setdefault(b, n)
        return out

    def town_of(self, name):
        for pos, town, shops, pats in TOWNS[self.tag]:
            if match(name, pats): return pos, town
        return None

    def file_pos(self, name, bno, brow):
        """(after which battle the file's items are there, label) or None"""
        t = self.town_of(name)
        if t: return t
        if name.startswith('X1BTL'):
            ns = [bno[b] for b, fs in brow.items() if name in fs and b in bno]
            if ns: return min(ns), f'battle {min(ns)}'
        return None


# ------------------------------------------------------------------------------------------- the screenplay (joins, gifts)
JOIN_TEXT = re.compile(r'^(.+?) (joins the force|set in the force)')


def screenplay(tag, sc, report):
    path = os.path.join(common.PROJECT, 'Work', 'script', 'screenplay', f'{tag}_screenplay.xlsx')
    if not os.path.exists(path):
        report.append(f'{tag}: no screenplay workbook ({path}): join points by character id, gifts not read'); return [], []
    import openpyxl
    ws = openpyxl.load_workbook(path, read_only=True)[f'{tag} screenplay']
    byname = {}
    for c in CHAR_IDS[tag]:
        n = sc.cname(c)
        if n: byname.setdefault(n, c)
    joins, gifts, cur, last_battle = [], [], None, 0
    x1 = {num(r['row']): r['x1_name'] for r in sc.scenes}
    bno = sc.battle_no()
    for r in ws.iter_rows(values_only=True, min_row=2):
        typ, row, text, call, args = r[1], r[8], r[3] or '', r[10] or '', r[11]
        if typ in ('Scene', 'Battle'):
            cur = num(row, None)
            if typ == 'Battle':
                b = next((num(rr['battle']) for rr in sc.scenes if num(rr['row']) == cur), 0)
                if b in bno: last_battle = max(last_battle, bno[b])
            continue
        if cur is None: continue
        ctx = (cur, x1.get(cur, ''), last_battle)
        m = JOIN_TEXT.match(text)
        who = []
        if m and m.group(1) in byname: who = [byname[m.group(1)]]
        elif 'x022_join' in call and args:
            who = [num(a.strip(), None) for a in str(args).split(',')[:2] if num(a.strip(), None) is not None]
            if 'force2' not in call: who = who[:1]
        for c in who:
            if c in CHAR_IDS[tag]: joins.append((c,) + ctx)
        if call == 'x022_give_item_force' and args:
            i = num(str(args).split(',')[0], None)
            if i: gifts.append((i,) + ctx)
    return joins, gifts


# ------------------------------------------------------------------------------------------- the rules
def simulate(sc, c, join_n, n, promote, p2, reading):
    """class, tier, level, EXP before battle n's challenge (the engine's rules: +1 level at 100 EXP, the rest x 7/10;
    unpromoted classes stop at 20; promotion resets the level to 1 and EXP to 0)"""
    ch = sc.chars[c]
    cls, lvl = num(ch['start_class']), max(1, num(ch['start_level'], 1))
    if reading == 'C': lvl = 1
    steps = (n - join_n + 1) if reading == 'A' else n
    exp = 0
    for _ in range(max(0, steps)):
        exp += XP
        if exp >= 100:
            if sc.tier(cls) == 0 and lvl >= 20: exp = 99
            else: lvl += 1; exp = (exp - 100) * 7 // 10
        t = sc.tier(cls)
        if t == 0 and lvl >= promote and (cls + 0x20) in sc.rows[c]:
            cls, lvl, exp = cls + 0x20, 1, 0
        elif t == 1 and p2 and lvl >= p2 and (c, cls) in sc.promos and sc.promos[(c, cls)] in sc.rows[c]:
            cls, lvl, exp = sc.promos[(c, cls)], 1, 0
    return cls, sc.tier(cls), lvl, exp


def path_of(sc, c):
    """the character's classes: the joining class, its first promotion (class + 0x20), the second (promotions)"""
    cls0 = num(sc.chars[c]['start_class'])
    path = [cls0]
    if sc.tier(cls0) == 0 and (cls0 + 0x20) in sc.rows[c]: path.append(cls0 + 0x20)
    if (c, path[-1]) in sc.promos: path.append(sc.promos[(c, path[-1])])
    return path


def skill_level(p): return sum(p >= s for s in SKILL_STEPS)


def types_of(sc, c, cls):
    r = sc.rows[c].get(cls) or {}
    return [num(r.get(f'weapon_type{k}')) for k in range(1, 5) if num(r.get(f'weapon_type{k}'))]


def primary_type(sc, c, cls):
    ch = sc.chars[c]
    w = num(ch['weapon'])
    t = num(sc.items[w]['type']) if w in sc.items else 0
    src = 'initially equipped'
    if not t:
        sk = [(num(ch.get(f'skill{k}_points')), num(ch.get(f'skill{k}_type'))) for k in range(1, 5)]
        sk = [x for x in sk if x[1]]
        if sk: t, src = max(sk)[1], 'highest skill points'
    ts = types_of(sc, c, cls)
    if t not in ts and ts: t, src = ts[0], f'class slot 1 ({src} type {t:#04x} not in the class)'
    return t, src


def secondary_type(sc, c, cls, prim):
    ts = [t for t in types_of(sc, c, cls) if t != prim]
    if not ts: return 0, 'one weapon type only'
    ranged = lambda t: sc.type_range.get(t, 1) > 1
    if not ranged(prim) and any(ranged(t) for t in ts):
        return next(t for t in ts if ranged(t)), 'first ranged type (melee primary)'
    if all(ranged(t) == ranged(prim) for t in ts):
        return max(ts), 'all the same range: the highest id'
    return max(ts), 'ranged primary, melee others: not covered by the rule (CB-6); the highest id'


def can_equip(sc, c, tier, item):
    r = sc.items.get(item)
    if not r: return False
    req = num(r['requires'])
    sex = num(sc.chars[c].get('sex'))
    if req & 1 and tier < 1: return False
    if req & 2 and tier < 2: return False
    if req & 4 and c not in sc.hero_list: return False
    if req & 8 and sex != 1: return False
    if req & 16 and sex != 2: return False
    return True


def score(sc, i):
    r = sc.items[i]
    return (num(r['attack']), num(r['attack_rank']), num(r['price']), i)


def smith_weapons(sc):
    """{(material, weapon type): [weapons by chance, highest first]}"""
    out = {}
    for r in sc.smith:
        ws = [num(x) for x in r['weapons'].split()]
        wt = [num(x) for x in r['weights'].split()]
        out[(num(r['material']), num(r['weapon_type']))] = [w for _, w in sorted(zip(wt, ws), key=lambda x: (-x[0], ws.index(x[1])))]
    return out


def smith_pick(sc, sw, slot_rules, n, wtype):
    for a, b, rank in slot_rules:
        if a <= n <= b:
            if rank == 'ori':
                ws = sw.get((ORICHALCUM, wtype)) or []
                return (ws[0] if ws else 0), 'Orichalcum'
            ws = sw.get((MITHRIL, wtype)) or []
            if not ws: return 0, 'no mithril weapon of this type'
            k = min(rank, len(ws) - 1)
            return ws[k], ('highest', 'middle', 'lowest')[rank] + ' chance mithril'
    return None, ''


def superseded(sc, sw, slot_rules, n, wtype):
    """the mithril weapons given as the default before battle n and replaced since (HQ, unlimited)"""
    out = []
    for a, b, rank in slot_rules:
        if b < n and rank != 'ori':
            ws = sw.get((MITHRIL, wtype)) or []
            if ws: out.append(ws[min(rank, len(ws) - 1)])
    return out


# ------------------------------------------------------------------------------------------- the tables
def build(tag, promote, p2, report):
    sc = Scenario(tag, report)
    N = COUNT[tag]
    brow, bno = sc.battle_rows(), sc.battle_no()
    sw = smith_weapons(sc)
    rules = SMITH[tag]
    out = collections.OrderedDict()

    # battles
    bt = []
    for n in range(1, N + 1):
        ids = ids_of(tag, n)
        files = sorted({f for b in ids for f in brow.get(b, [])})
        places = sorted({(r.get('place') or '').strip() for r in sc.scenes if num(r.get('battle')) in ids})
        bt.append(dict(n=n, ids=' '.join(f'{b:#04x}' for b in ids), files=' '.join(files), place=' / '.join(places),
                       note=NOTE_LAST.get((tag, n), '')))

    # towns and shops in story order
    def town_at(n):
        """the most recent town with a shop before battle n"""
        best = None
        for pos, town, shops, pats in TOWNS[tag]:
            if pos <= n - 1 and shops: best = (pos, town, shops)
        return best

    # found items: chests, locked chests, barrels; gifts from the screenplay
    joins, gifts = screenplay(tag, sc, report)
    found, unplaced = [], collections.Counter()
    for pl in sc.place:
        if pl.kind not in ('chest', 'locked', 'barrel'): continue
        p = sc.file_pos(pl.scene, bno, brow)
        if p is None:
            unplaced[(pl.scene, pl.kind, pl.item)] += 1; continue
        found.append(dict(pos=p[0], where=p[1], file=pl.scene, kind=pl.kind, item=pl.item))
    for i, row, x1, last in gifts:
        p = sc.file_pos(x1, bno, brow)
        found.append(dict(pos=p[0] if p else last, where=(p[1] if p else f'ESTIMATE: after battle {last} in the screenplay\'s order (check)'),
                          file=x1, kind='gift', item=i))
    found.sort(key=lambda f: (f['pos'], f['file'], f['item']))

    # joins: battle number from which a character can be picked
    join_n, join_src = {}, {}
    for c in START[tag]:
        join_n[c], join_src[c] = 1, 'the new game'
    for c, row, x1, last in joins:
        if c in join_n or x1 == 'X1DREAM.BIN': continue          # X1DREAM: the previous scenarios' import, not a join
        if x1.startswith('X1BTL') and any(x1 in fs for b, fs in brow.items() if b in bno):
            n = min(bno[b] for b, fs in brow.items() if x1 in fs and b in bno); src = f'in battle {n} ({x1})'
        else:
            p = sc.town_of(x1)
            n, src = (p[0] + 1, f'{p[1]} ({x1})') if p else (last + 1, f'ESTIMATE {x1}, after battle {last} in the screenplay\'s order: check (CB-1)')
        join_n[c], join_src[c] = max(1, min(n, N)), src
    members = [c for c in CHAR_IDS[tag] if c in sc.chars and num(sc.chars[c].get('start_class'), -1) >= 0
               and (sc.chars[c].get('start_class') or '').strip()]
    for c in members:
        if c not in join_n:
            join_n[c], join_src[c] = None, 'not read (no join event found in the screenplay): question CB-1'
    order = sorted(members, key=lambda c: (join_n[c] if join_n[c] else 99, c))

    # characters
    ch_rows = []
    for c in members:
        ch = sc.chars[c]
        cls0 = num(ch['start_class'])
        path = path_of(sc, c)
        names = ' > '.join(sc.clname(k) for k in path)
        caster = sc.cname(c) in CASTER_ALSO or (types_of(sc, c, path[-1]) and set(types_of(sc, c, path[-1])) <= CASTER_TYPES)
        heroish = any(w in sc.clname(k).lower() for k in path for w in HERO_WORDS)
        prim, psrc = primary_type(sc, c, path[-1])
        sec, ssrc = secondary_type(sc, c, path[-1], prim)
        ts = types_of(sc, c, path[-1])
        ch_rows.append(dict(id=f'{c:#04x}', name=sc.cname(c), joins=join_n[c] or '', join_from=join_src[c],
                            start=f'{sc.clname(cls0)} L{ch["start_level"]}', classes=names,
                            types=', '.join(f'{sc.type_name(t)} ({t:#04x}, range {sc.type_range.get(t, 0)})' for t in ts)
                            if hasattr(sc, 'type_name') else '',
                            primary=f'{prim:#04x}', primary_why=psrc, secondary=f'{sec:#04x}' if sec else '', secondary_why=ssrc,
                            p2_caster='yes' if caster else '', p2_hero_group='yes' if heroish else ''))

    # the kit per battle
    kit = []
    for n in range(1, N + 1):
        town = town_at(n)
        stock, deal_items, rare_items = [], [], []
        if town:
            pos, tname, shops = town
            for s in shops:
                lst = s % 100 + (20 if s >= 100 else 0)
                stock += [i for i in sc.shop_lists.get(lst, []) if i not in stock]
            k = max(s % 100 for s in shops)
            for t in range(0, k + 1):
                flag, its = sc.deals.get(t, (0, []))
                deal_items += its
                rare_items += sc.rare.get(t, [])
        uniq = collections.Counter(f['item'] for f in found if f['pos'] <= n - 1)
        uniq.update(deal_items)
        hq = collections.Counter(uniq)                     # what is not handed out stays in HQ
        acc_order = [f['item'] for f in found if f['pos'] <= n - 1] + deal_items + stock
        acc_order = [i for i in acc_order if num(sc.items.get(i, {}).get('type')) >= 100]
        acc_seen = []
        for i in acc_order:
            if i not in acc_seen: acc_seen.append(i)
        acc_left = list(acc_seen)
        for c in [c for c in order if join_n[c] and join_n[c] <= n]:
            ch = sc.chars[c]
            cls, tier, lvl, exp = simulate(sc, c, join_n[c], n, promote, p2, 'A')
            clsC, tierC, lvlC, _ = simulate(sc, c, join_n[c], n, promote, p2, 'C')
            prim, _ = primary_type(sc, c, cls)
            sec, _ = secondary_type(sc, c, cls, prim)
            row = dict(battle=n, id=f'{c:#04x}', name=sc.cname(c), joined=join_n[c],
                       cls=f'{sc.clname(cls)} ({("UP", "P1", "P2")[tier]})', level=lvl, exp=exp,
                       cls_c=f'{sc.clname(clsC)} ({("UP", "P1", "P2")[tierC]}) L{lvlC}',
                       wxp1=f'{WXP1 * n} (skill L{skill_level(WXP1 * n)})', wxp2=f'{WXP2 * n} (skill L{skill_level(WXP2 * n)})' if sec else '',
                       friend=min(FRIEND * n, FRIEND_CAP))
            for slot, wtype in (('primary', prim), ('secondary', sec)):
                if not wtype: row[slot] = ''; row[slot + '_from'] = ''; continue
                m, why = smith_pick(sc, sw, rules[slot], n, wtype)
                choice, src = None, ''
                if m:
                    choice, src = m, f'blacksmith: {why}'
                    if not can_equip(sc, c, tier, m): src += ' (CAN NOT EQUIP: needs promotion; CB-7)'
                    for old in superseded(sc, sw, rules[slot], n, wtype):
                        hq[old] = hq.get(old, 0) or 999
                if choice is None:
                    cands = [(score(sc, i), i, 'shop') for i in stock if num(sc.items.get(i, {}).get('type')) == wtype
                             and can_equip(sc, c, tier, i)]
                    cands += [(score(sc, i), i, 'found/deal (unique)') for i in list(hq) if hq[i] > 0 and hq[i] < 999
                              and num(sc.items.get(i, {}).get('type')) == wtype and can_equip(sc, c, tier, i)]
                    if cands:
                        best = max(cands)
                        choice, src = best[1], best[2]
                        if src.startswith('found'): hq[choice] -= 1
                    else:
                        w0 = num(ch['weapon'])
                        if slot == 'primary' and w0 and num(sc.items[w0]['type']) == wtype:
                            choice, src = w0, 'the joining weapon (nothing better in reach)'
                row[slot] = sc.iname(choice) if choice else '(none in reach)'
                row[slot + '_from'] = src
            acc = next((i for i in acc_left if can_equip(sc, c, tier, i)), None)
            if acc:
                acc_left.remove(acc)
                if acc in hq and 0 < hq[acc] < 999: hq[acc] -= 1
            row['accessory'] = sc.iname(acc) if acc else ''
            caster = sc.cname(c) in CASTER_ALSO or (types_of(sc, c, cls) and set(types_of(sc, c, cls)) <= CASTER_TYPES)
            heroish = any(w in sc.clname(k).lower() for k in path_of(sc, c) for w in HERO_WORDS)
            if tier == 0: its = ['Healing Herb', 'Antidote Herb']
            else:
                its = ['Healing Drop', 'Fairy Powder']
                if tier == 2 and caster: its[1] = 'Goddess Tear'
                if tier == 2 and heroish: its[0] = 'Potion'
            row['items'] = ', '.join(sc.iname(sc.ids[i]) if sc.ids.get(i) else f'{i} (not on this disc)' for i in its)
            kit.append(row)
        kit.append(dict(battle=n, name='(HQ)', primary=', '.join(sc.iname(i) + (' (unlimited)' if hq[i] >= 999 else f' x{hq[i]}')
                                                              for i in hq if hq[i] > 0)))

    # shops and found per battle
    shop_rows, found_rows = [], []
    for n in range(1, N + 1):
        town = town_at(n)
        if town:
            pos, tname, shops = town
            for s in shops:
                lst = s % 100 + (20 if s >= 100 else 0)
                shop_rows.append(dict(battle=n, town=tname, after=pos, shop=s, kind='weapon' if s < 100 else 'item', list=lst,
                                      items=', '.join(sc.iname(i) for i in sc.shop_lists.get(lst, []))))
            k = max(s % 100 for s in shops)
            for t in range(0, k + 1):
                flag, its = sc.deals.get(t, (0, []))
                if its: shop_rows.append(dict(battle=n, town=tname, after=pos, shop=f'deals {t}', kind='deal' + (f' (flag {flag:#05x})' if flag else ''),
                                              list=t, items=', '.join(sc.iname(i) for i in its)))
                if sc.rare.get(t): shop_rows.append(dict(battle=n, town=tname, after=pos, shop=f'leaving offer {t}', kind='haggle (not counted: CB-8)',
                                                         list=t, items=', '.join(sc.iname(i) for i in sc.rare[t])))
        else:
            shop_rows.append(dict(battle=n, town='(no shop yet)'))
    for f in found:
        found_rows.append(dict(from_battle=f['pos'] + 1, where=f['where'], file=f['file'], kind=f['kind'], item=sc.iname(f['item']),
                               type=(sc.items.get(f['item']) or {}).get('type_name', '')))
    un_rows = [dict(file=k[0], kind=k[1], item=sc.iname(k[2]), count=v) for k, v in sorted(unplaced.items())]

    # blacksmith table per weapon type
    sm_rows = []
    for (mat, wt), ws in sorted(sw.items()):
        if mat not in (MITHRIL, ORICHALCUM): continue
        sm_rows.append(dict(material=sc.iname(mat), type=f'{wt:#04x} {sc.type_name(wt)}',
                            by_chance=', '.join(sc.iname(w) for w in ws)))
    out['Battles'] = bt
    out['Characters'] = ch_rows
    out['Kit'] = kit
    out['Shops'] = shop_rows
    out['Found'] = found_rows
    out['Unplaced'] = un_rows
    out['Blacksmith'] = sm_rows
    out['Items'] = [dict(rule=k, item=sc.iname(v) if v else '(not found)') for k, v in sc.ids.items()]
    return sc, out


def type_name(self, t):
    for r in self.items.values():
        if num(r['type']) == t and r.get('type_name'): return r['type_name']
    return ''


Scenario.type_name = type_name

HEADS = {
    'Battles': [('n', 'Battle'), ('ids', 'Battle id(s)'), ('files', 'Scene file(s)'), ('place', 'Place (disc)'), ('note', 'Note')],
    'Characters': [('id', 'Id'), ('name', 'Name'), ('joins', 'First battle'), ('join_from', 'Join read from'), ('start', 'Joins as'),
                   ('classes', 'Class path'), ('types', 'Weapon types (last class; range from the disc\'s items)'),
                   ('primary', 'Primary type'), ('primary_why', 'Why'), ('secondary', 'Secondary type'), ('secondary_why', 'Why'),
                   ('p2_caster', 'P2: Goddess Tear'), ('p2_hero_group', 'P2: Potion')],
    'Kit': [('battle', 'Battle'), ('id', 'Id'), ('name', 'Name'), ('joined', 'First battle'), ('cls', 'Class (reading A)'),
            ('level', 'Level (A)'), ('exp', 'EXP (A)'), ('cls_c', 'Class and level (reading C)'), ('wxp1', 'Primary WXP'),
            ('wxp2', 'Secondary WXP'), ('friend', 'Friendship points a pair (CB-3 A)'), ('primary', 'Primary weapon'),
            ('primary_from', 'From'), ('secondary', 'Secondary weapon'), ('secondary_from', 'From'), ('accessory', 'Accessory'),
            ('items', 'Items')],
    'Shops': [('battle', 'Battle'), ('town', 'Most recent town with a shop'), ('after', 'After battle'), ('shop', 'Shop id'),
              ('kind', 'Kind'), ('list', 'List'), ('items', 'Items')],
    'Found': [('from_battle', 'From battle'), ('where', 'Where'), ('file', 'Scene file'), ('kind', 'Kind'), ('item', 'Item'),
              ('type', 'Type')],
    'Unplaced': [('file', 'Scene file'), ('kind', 'Kind'), ('item', 'Item'), ('count', 'Count')],
    'Blacksmith': [('material', 'Material'), ('type', 'Weapon type'), ('by_chance', 'Weapons, highest chance first')],
    'Items': [('rule', 'The rules\' name'), ('item', 'On this disc')],
}

ABOUT = """Challenge Battles, {tag}: the owner's rules (18 Dec 2026) worked out from the player's {tag} disc ({disc}).
Made by tools/challenge/challenge_tables.py; the design and the questions (CB-n) are in docs/CHALLENGE_BATTLES.md.
Game data: keep it out of the repository.

Readings used (the recommended answer of each open question):
- Battle numbers: the owner's chrono cut (B1-B{N}); battle N's id is the scenario's first id + N up to 29 (CB-2 for the last ones).
- Level, reading A: the joining class and level, then 80 EXP for each battle from the first one the character can take part in
  up to N (the engine's rule: a level at 100 EXP, the rest kept x 7/10; unpromoted classes stop at 20). Reading C beside it:
  level 1 of the joining class plus 80 x N. Promotion (CB-4 A): P1 at level {promote}{p2}.
- WXP: 10 x N on the primary type, 6 x N on the secondary (skill levels at 70, 150, 250 points), whatever the join's points.
- Primary type: the initially equipped weapon's type, else the type with the most skill points; the class's first type
  when the class can't use it. Secondary: the owner's rule (first ranged type for a melee primary, else the highest id).
- Friendship (CB-3 A): every pair of the picked force 2 x N points, at most 44 (no Soulmate at the start).
- Equipment (CB-5 A): the best weapon of the slot's type (attack, then attack rank, then price) among the most recent
  town's shops (unlimited), the deal lists 0..k of that town (one each) and the items found before the battle (chests,
  locked chests, barrels, gifts: one each), handed out in join order (earliest first); the blacksmith's weapons from the
  battles the owner named replace them (the weapons they replace and the earlier mithril ones go to HQ: the (HQ) rows).
- Accessories (CB-9 A): in order of attainment (found, then deals, then shop stock), each to the earliest-joined member
  who can wear it and has none.
- Items: unpromoted Healing Herb + Antidote Herb; promoted Healing Drop + Fairy Powder; P2 casters (all class weapon
  types Rod/Wand/Ankh/Staff, and Pendolf) Goddess Tear for the Fairy Powder; P2 heroes, dragons, werewolves (class
  names) a Potion for the Healing Drop.
Tabs: Battles, Characters, Kit (each battle: every member joined by then, then the HQ), Shops (per battle: the most
recent town's lists, deals and leaving offers), Found (every chest, barrel and gift placed in story order), Unplaced (chests
in scene files the town table does not place: optional areas and places to check), Blacksmith, Items (the rules' item
names on this disc).
"""


def write_book(tag, sc, out, path, promote, p2):
    import openpyxl
    from openpyxl.styles import Font, PatternFill, Alignment
    wb = openpyxl.Workbook()
    ws = wb.active; ws.title = 'About'
    for line in ABOUT.format(tag=tag, disc=os.path.basename(sc.d.path), N=COUNT[tag], promote=promote,
                             p2=f', P2 at P1 level {p2} (S3 only)' if p2 else '').splitlines():
        ws.append([line])
    ws.column_dimensions['A'].width = 140
    for name, rows in out.items():
        ws = wb.create_sheet(name)
        heads = HEADS[name]
        ws.append([h for _, h in heads])
        for c in ws[1]:
            c.font = Font(bold=True); c.fill = PatternFill('solid', fgColor='DCE6F2')
        for r in rows:
            ws.append([r.get(k, '') for k, _ in heads])
            if name == 'Kit' and r.get('name') == '(HQ)':
                for c in ws[ws.max_row]: c.fill = PatternFill('solid', fgColor='F2F2F2')
        for i, (k, h) in enumerate(heads, 1):
            w = max([len(str(h))] + [len(str(r.get(k, ''))) for r in rows[:400]])
            ws.column_dimensions[openpyxl.utils.get_column_letter(i)].width = min(60, max(6, w + 2))
        for row in ws.iter_rows(min_row=2):
            for c in row: c.alignment = Alignment(wrap_text=True, vertical='top')
        ws.freeze_panes = 'A2'
    wb.save(path)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--tags', default='S1,S2,S3')
    ap.add_argument('--out', default=os.path.join(common.PROJECT, 'Work', 'challenge'))
    ap.add_argument('--promote', type=int, default=10, help='P1 at this level (CB-4)')
    ap.add_argument('--p2', type=int, default=20, help='P2 at this P1 level, S3 (CB-4); 0: never')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    report = []
    for tag in a.tags.split(','):
        sc, out = build(tag, a.promote, a.p2 if tag == 'S3' else 0, report)
        path = os.path.join(a.out, f'challenge_{tag}.xlsx')
        write_book(tag, sc, out, path, a.promote, a.p2 if tag == 'S3' else 0)
        counts = ', '.join(f'{k} {len(v)}' for k, v in out.items())
        report.append(f'{tag}: {path}: {counts}')
        print(report[-1])
    with open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8') as f:
        f.write('\n'.join(report) + '\n')
    for r in report:
        if 'no ' in r: print(r)


if __name__ == '__main__':
    main()
