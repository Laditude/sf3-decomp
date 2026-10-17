"""A monster bank put together from any scenario's monsters (docs/MONSTER_BANKS.md, "Banks of mixed
monsters"): the bank data a scenario bank of its own (Gaiden chapters, mixed battles) needs for its battles,
built from the catalogue (monsters.py) by tools/scenes/build_scenes.py.

A definition (scenes/banks/<name>.json):
  bank       4 or 5 (cart/banks.c MAX_BANKS)
  name       for reports and the editor
  scenario, leader   the bank's game-state bytes on its first entry (+0x101/+0x102, +0x100), as campaign.json
             "banks"
  monsters   ["S3:Demon Knight", "S1:Garosh", "S2:0x1D", {"monster": "PD:Dark Dragon", "id": "0x4C"}, ...]: a
             monster by its scenario and name (a name several monsters share needs the id) or id
  complete   {"question": text, "next": [{"portal": "0x1CB", "text": text}, ...], "carry_flags": ["0x400-0x4FF"]}:
             Continue on the bank's COMPLETE record (its last scene's [complete save]) starts one of these new-game
             portals (asked when several), the Gaiden's force keeping their records and these flags carried
             (cart/banks.c gaiden_next, bank_new_game)
  new_game   {"start": [scene, entry], "joins": [7, 31, ...], "characters": ["S1:0", ...]}: the bank's new game
             (a campaign.json portal with "new_game": true; cart/banks.c bank_new_game): where it starts, who
             joins, and each character's initial info (X033's 32-byte rows: class, level, equipment, items)
             from a scenario's own table, S3's by default (S1, S2, PD: their banks' new-game rows)

Ids. A monster's id is one byte, and S3's code treats some ids specially (monsters.S3_SPECIAL), picks
portraits by id (X017) and checks "effective against" lists by id (X013). So S3's monsters keep their own
ids, the PD's too where S3 doesn't take them (its engine is S3's), and S1's and S2's theirs where free and
not special to S3 (their own banks run them under those ids today); the rest take a free id in none of
those lists. "id" forces one. Battles name their monsters as the definition does.

Looks. A battle draws a unit with sprite id 0xC8 + its sprite index (the bank's alias maps the monster to
it): S3's looks keep S3's index (S3's battle sheets and HUD figures then fit as they are), a look of
another scenario identical to S3's at the same index counts as S3's, the others keep their own index if
free or take a free one. The bank's sprite-set file holds every look (ENEMYS.CHP's role: monsters scripts
add; the source of battle sheets); its HUD-figure file the figures S3's ENEMY.CHP lacks (HUD table entries
with sector bit 15, cart/banks.c bank_hud_face).

Bank data (cart/banks.c; port_scenes.py writes the scenario banks' in the same layout), version 12: as
version 11 (stats, music, alias, HUD figures, sprite sets, file ids, combat-model pairs and files, place
names; faces, scenery and shops left to S3's) plus +0x50: each id's origin {u8 scenario bank, u8 id}
(0xFF 0xFF: none), for rules a monster brings from its own scenario; +0x54: each scene's origin {u16 count,
u8 scenario bank per scene number} (its base room's or battle's), for what the engine does for S1's and S2's
own scene files (cart/banks.c scene_origin); +0x58: X013's four creature lists ("effective against": 0-ended id
lists, X013 literals 0x06081918-0x06081924), each id in its source id's lists; +0x5C: the next stories after its
COMPLETE record {u16 portals, u16 flag ranges, portals x {u16 portal, u16 0}, ranges x {u16 first, u16 last}}. +0x48: the new game, as the scenario
banks' (version 10: {u16 scene, u16 entry, u8 joins, 3 x 0, ids padded to 4, 32-byte rows, 0xFF end}).

Combat scenery (+0x38, cart/banks.c scenery): X014 picks a combat's stage and background by the battle map;
a mixed bank's battles are on maps of any scenario, so its block is keyed by battle id (count | 0x8000, the
PD's way): each battle gets its base battle's record from that battle's scenario (S3's X014 table, the
ported banks' blocks), its stage lists copied, its background copied into the bank's own background file
(_ZK<bank>000.DAT, 64 KB entries as BTLENKEI.DAT); any other battle S3's first record.
"""
import struct, json, re
import monsters as M
import sets as S

S3_SCENERY = 0x06099EDC            # X014: 16-byte records {map file, stage file or list pointer, u16 background,
S3_X014 = 0x06088000               #   u16 mode, u16 flag, u16 -1}, key -1 ends; S3's backgrounds BTLENKEI.DAT
BG_ENTRY = 0x10000

VERSION = 12
HEAD = 0x60
MAX_ID = 0xD3                      # names are messages 0x648 + id: S3's 212 slots end at 0x71B (special names follow)
SHEET_OBJECTS = (0xBE, 0xBF)       # sprite indices of the battle sheets' common objects (ids 0x186, 0x187)
TAG_RANK = {'S3': 0, 'PD': 1, 'S2': 2, 'S1': 2}


X013_CATS = (0x06086CB8, 0x06086CDC, 0x06086CF8, 0x06086C98)   # in the order of X013's literals 0x06081918..24


def s3_categories(w):
    """S3's four X013 creature lists, as sets of ids"""
    d, b = w.module('S3', 'X013'); out = []
    for a in X013_CATS:
        o, ids = a - b, set()
        while d[o]: ids.add(d[o]); o += 1
        out.append(ids)
    return out


def s3_id_lists(w):
    """ids S3's engine keys portraits (X017 0x0608E8C8 groups) and creature checks (X013 lists) on"""
    d, b = w.module('S3', 'X017'); o = 0x0608E8C8 - b; out = set()
    while True:
        v = struct.unpack_from('>h', d, o)[0]; o += 2
        if v == -1: break
        if v != 0x3E7: out.add(v)
    d, b = w.module('S3', 'X013')
    for a in (0x06086C98, 0x06086CB8, 0x06086CDC, 0x06086CF8):
        o = a - b
        while d[o]: out.add(d[o]); o += 1
    return out


class MixBank:
    def __init__(self, defn, w, cat, origin=''):
        self.defn, self.w, self.cat = defn, w, cat
        self.bank = int(str(defn['bank']), 0)
        if self.bank not in (4, 5): raise SystemExit(f'{origin}: bank {self.bank}: mixed banks are 4 and 5')
        self.where = origin
        self.notes = []
        self._assign_ids()
        self._assign_looks()

    # ---- monsters and ids
    def find(self, spec):
        """(tag, catalogue record) of "TAG:Name" / "TAG:0xID" """
        tag, _, key = str(spec).partition(':')
        if tag not in self.cat: raise SystemExit(f'{self.where}: monster {spec!r}: scenario {tag!r} (S3, S1, S2, PD; S1/S2/PD need their port)')
        ms = self.cat[tag]
        if re.fullmatch(r'(0x[0-9a-fA-F]+|\d+)', key.strip()):
            i = int(key, 0)
            if not 0 <= i < len(ms): raise SystemExit(f'{self.where}: {spec}: {tag} has monsters 0..{len(ms) - 1:#x}')
            return tag, ms[i]
        hits = [m for m in ms if m['name'].lower() == key.strip().lower()]
        if not hits: raise SystemExit(f'{self.where}: {spec}: no {tag} monster of that name')
        if len(hits) > 1: raise SystemExit(f'{self.where}: {spec}: {len(hits)} {tag} monsters have that name '
                                           f'({", ".join(hex(m["id"]) for m in hits)}): give the id')
        return tag, hits[0]

    def _assign_ids(self):
        avoid = set(M.S3_SPECIAL) | s3_id_lists(self.w) | {0xFF}       # for monsters that move
        s3name = {m['id']: m['name'].lower() for m in self.cat['S3']}
        want = []
        for k, it in enumerate(self.defn.get('monsters', [])):
            spec = it['monster'] if isinstance(it, dict) else it
            tag, m = self.find(spec)
            force = int(str(it['id']), 0) if isinstance(it, dict) and 'id' in it else None
            want.append((k, spec, tag, m, force))
        self.by_id, self.key = {}, {}
        seen = {}
        for k, spec, tag, m, force in want:
            if (tag, m['id']) in seen: raise SystemExit(f'{self.where}: {spec} is listed twice')
            seen[(tag, m['id'])] = spec
        # forced ids first, then S3's, the PD's, S1's and S2's own ids, then the rest anywhere free
        order = sorted(want, key=lambda x: (x[4] is None, TAG_RANK[x[2]], x[0]))
        later = []
        for k, spec, tag, m, force in order:
            i = force if force is not None else m['id']
            # S1's and S2's own ids: as in their banks, unless S3's code treats the id specially for another monster
            own_ok = force is not None or tag in ('S3', 'PD') or i not in M.S3_SPECIAL or s3name.get(i) == m['name'].lower()
            if i > MAX_ID or i in self.by_id or not own_ok:
                if force is not None: raise SystemExit(f'{self.where}: {spec}: id {i:#x} is taken or out of range')
                if tag == 'S3': raise SystemExit(f'{self.where}: {spec}: S3 id {i:#x} is taken (S3 monsters keep their ids)')
                later.append((k, spec, tag, m)); continue
            self.by_id[i] = (tag, m, spec)
        for k, spec, tag, m in later:
            i = next((i for i in range(1, MAX_ID + 1) if i not in self.by_id and i not in avoid), None)
            if i is None: raise SystemExit(f'{self.where}: no free monster id for {spec}')
            self.by_id[i] = (tag, m, spec)
        for i, (tag, m, spec) in self.by_id.items():
            self.key[spec] = i; self.key[(tag, m['id'])] = i
        self.n = max(self.by_id) + 1 if self.by_id else 1

    def id_of(self, spec):
        """the bank's id of a monster as the definition (or a battle) names it"""
        if spec in self.key: return self.key[spec]
        tag, m = self.find(spec)
        if (tag, m['id']) not in self.key: raise SystemExit(f'{self.where}: {spec} is not in bank {self.bank}\'s monsters')
        return self.key[(tag, m['id'])]

    # ---- looks
    def _set_of(self, tag, m):
        """the monster's map sprite set (sets.cut form), or None"""
        if 'set' in m and m['set']['size'] > 32:
            return S.cut(M.part_bytes(self.w, m['set']))
        if m['sheets']:
            return S.cut(M.sheet_bytes(self.w, M.BANK_OF[tag], m['sheets'][0]), M.SPRITE_ID + m['sprite'])
        return None

    def _assign_looks(self):
        s3 = {m['sprite']: m for m in self.cat['S3']}
        looks = {}                         # look key -> {set, hud part, index}
        self.look_of = {}
        for i, (tag, m, spec) in sorted(self.by_id.items()):
            st = self._set_of(tag, m)
            key = ('S3', m['sprite']) if tag == 'S3' else (tag, m['sprite'])
            if tag != 'S3' and st is not None and m['sprite'] in s3:
                s3st = self._set_of('S3', s3[m['sprite']]) if 'set' in s3[m['sprite']] else None
                if s3st is not None and S.same(st, s3st): key = ('S3', m['sprite'])
            if key not in looks:
                hud = m.get('hud')
                if key[0] == 'S3' and tag != 'S3' and hud and m['sprite'] in s3 and s3[m['sprite']].get('hud')                         and M.part_bytes(self.w, hud) == M.part_bytes(self.w, s3[m['sprite']]['hud']):
                    hud = s3[m['sprite']]['hud']               # the same figure as S3's: S3's file
                looks[key] = {'set': st, 'hud': hud, 'src': m['sprite'], 'who': spec}
            self.look_of[i] = key
        used, self.index = set(SHEET_OBJECTS), {}
        for key in sorted(looks, key=lambda k: k[0] != 'S3'):
            src = looks[key]['src']
            if key[0] == 'S3' or (src < M.SPRITES and src not in used): ix = src
            else:
                ix = next((x for x in range(1, M.SPRITES) if x not in used), None)
                if ix is None: raise SystemExit(f'{self.where}: more than {M.SPRITES - 3} looks')
            if ix in used and key[0] == 'S3': raise SystemExit(f'{self.where}: sprite index {ix:#x} twice')
            used.add(ix); self.index[key] = ix
        self.looks = looks

    def sprite(self, i): return self.index[self.look_of[i]]

    # ---- combat scenery
    def set_battles(self, battles):
        """the bank's battles: [(battle id, base scenario tag, base row {location, x1, chp, x5, music, mpd, ...})]"""
        self.battles = battles

    def _scenery_record(self, tag, row):
        """(16-byte record, its 8 stage files or None, background entry bytes) of a battle in its scenario"""
        rd32 = lambda d, o: struct.unpack_from('>I', d, o)[0]
        if tag == 'S3':
            d, b = self.w.module('S3', 'X014')
            o, recs = S3_SCENERY - b, []
            while rd32(d, o) != 0xFFFFFFFF: recs.append(d[o:o + 16]); o += 16
            rec = next((r for r in recs if rd32(r, 0) == row['mpd']), recs[0])
            st = rd32(rec, 4)
            lst = list(struct.unpack_from('>8I', d, st - b)) if S3_X014 <= st < S3_X014 + len(d) else None
            bgf = self.w.disc('S3').read('BTLENKEI.DAT')
        else:
            bank = M.BANK_OF[tag]; bd = self.w.bank_data(bank)
            o = rd32(bd, 0x38)
            if not o: return self._scenery_record('S3', dict(row, mpd=-1))
            cnt, bgfid = struct.unpack_from('>HH', bd, o)
            size = 32 if cnt & 0x8000 else 16
            recs = [bd[o + 4 + size * i:o + 4 + size * i + 16] for i in range(cnt & 0x7FFF)]
            key = row['chp'] if cnt & 0x8000 else row['mpd']
            rec = next((r for r in recs if rd32(r, 0) == key), None) or next((r for r in recs if rd32(r, 0) == 0xFFFF), recs[0])
            st = rd32(rec, 4); here = 0x22700000 + 0x10000 * bank
            lst = list(struct.unpack_from('>8I', bd, st - here)) if here <= st < here + 0x10000 else None
            bgf = self.w.port_file(bank, bgfid) or M.sheet_bytes(self.w, 0, bgfid)
        k = struct.unpack_from('>H', rec, 8)[0]
        return rec, lst, bgf[BG_ENTRY * k:BG_ENTRY * (k + 1)]

    def _scenery_parts(self):
        """[(key, record, stage list or None, background index)], the background file"""
        out, bgs = [], []
        def bg(entry):
            entry = entry + bytes(BG_ENTRY - len(entry))
            if entry not in bgs: bgs.append(entry)
            return bgs.index(entry)
        rec, lst, e = self._scenery_record('S3', {'mpd': -1, 'chp': 0})
        default = (0xFFFF, rec, lst, bg(e))
        seen = set()
        for bid, tag, row in getattr(self, 'battles', []):
            if bid in seen: continue
            seen.add(bid)
            rec, lst, e = self._scenery_record(tag, row)
            out.append((bid, rec, lst, bg(e)))
        return out + [default], b''.join(bgs)

    def _scenery_block(self, at, bg_fid):
        """the scenery block for bank data offset `at` (its stage lists are cache-through cart pointers)"""
        recs, _ = self.scen
        n = len(recs)
        lists_at = 0x22700000 + 0x10000 * self.bank + at + 4 + 32 * n
        body, lists = b'', b''
        for key, rec, lst, bgi in recs:
            st = lists_at + len(lists) if lst else struct.unpack_from('>I', rec, 4)[0]
            if lst: lists += b''.join(struct.pack('>I', x) for x in lst)
            body += struct.pack('>II', key, st) + struct.pack('>H', bgi) + rec[10:16] + bytes([0xFF] * 4) + bytes(12)
        return struct.pack('>HH', n | 0x8000, bg_fid) + body + lists

    # ---- files
    def files(self):
        """{name: bytes}: the bank's sprite sets (ENEMYS.CHP's role) and HUD figures S3's ENEMY.CHP lacks"""
        b = self.bank
        sets_f, huds_f = bytearray(), bytearray()
        self.sets_tab, self.hud_tab = bytearray(4 * M.SPRITES), bytearray(4 * M.SPRITES)
        for key, lk in sorted(self.looks.items(), key=lambda kv: self.index[kv[0]]):
            ix = self.index[key]
            if lk['set'] is not None:
                chunk = S.compose([(M.SPRITE_ID + ix, lk['set'])])
                struct.pack_into('>HH', self.sets_tab, 4 * ix, len(sets_f) // 0x800, len(chunk) // 16)
                sets_f += chunk + bytes(-len(chunk) % 0x800)
            h = lk['hud']
            if not h: continue
            if h.get('disc') == 'S3' and h.get('file') == 'ENEMY.CHP':        # S3's own figure: S3's file
                struct.pack_into('>HH', self.hud_tab, 4 * ix, h['off'] // 0x800, h['size'] // 16)
            else:
                fig = M.part_bytes(self.w, h)
                struct.pack_into('>HH', self.hud_tab, 4 * ix, 0x8000 | len(huds_f) // 0x800, (len(fig) + 15) // 16)
                huds_f += fig + bytes(-len(fig) % 0x800)
        self.names_ = {'sets': f'_ZE{b:X}000.CHP', 'huds': f'_ZF{b:X}000.CHP', 'data': f'_ZB{b:X}000.BIN',
                       'bgs': f'_ZK{b:X}000.DAT'}
        out = {self.names_['sets']: bytes(sets_f)}
        if huds_f: out[self.names_['huds']] = bytes(huds_f)
        self.scen = self._scenery_parts()
        out[self.names_['bgs']] = self.scen[1]
        return out

    def portraits(self):
        """[(bank id, scenario, source id)] for portraits (bank_portraits)"""
        return [(i, tag, m['id']) for i, (tag, m, spec) in sorted(self.by_id.items())]

    def names(self):
        """{id: name codes} for the bank's dialogue banks (message 0x648 + id)"""
        return {i: m['name_codes'] for i, (tag, m, spec) in self.by_id.items()}

    def new_game(self):
        """the bank's new-game block (bank data +0x48), or b''"""
        ng = self.defn.get('new_game')
        if not ng: return b''
        joins = [int(str(c), 0) for c in ng.get('joins', [])]
        want = {}                                   # character -> scenario of its row
        for c in joins: want[c] = 'S3'
        for spec in ng.get('characters', []):
            tag, _, c = str(spec).partition(':'); want[int(c, 0)] = tag
        rows = []
        for c, tag in sorted(want.items()):
            tab = self._init_rows(tag)
            if c not in tab: raise SystemExit(f'{self.where}: new game: {tag} has no initial info for character {c}')
            rows.append(tab[c])
        sc, en = (int(str(x), 0) for x in ng['start'])
        j = bytes(joins) + bytes(-len(joins) % 4)
        return struct.pack('>HHBBBB', sc, en, len(joins), 0, 0, 0) + j + b''.join(rows) + bytes([0xFF] * 4)

    def _init_rows(self, tag):
        """{character: its 32-byte initial-info row} of a scenario: S3's X033 table (pool word 0x0607831C),
        the ported banks' new-game rows (their item ids already the merged game's)"""
        out = {}
        if tag == 'S3':
            d, b = self.w.module('S3', 'X033')
            o = struct.unpack_from('>I', d, 0x0607831C - b)[0] - b
            while d[o] != 0xFF: out[d[o]] = d[o:o + 0x20]; o += 0x20
            return out
        bd = self.w.bank_data(M.BANK_OF[tag])
        if not bd or struct.unpack_from('>I', bd, 4)[0] < 10 or not struct.unpack_from('>I', bd, 0x48)[0]:
            raise SystemExit(f'{self.where}: the {tag} bank has no new-game rows')
        o = struct.unpack_from('>I', bd, 0x48)[0]
        o += 8 + ((bd[o + 4] + 3) & ~3)
        while bd[o] != 0xFF: out[bd[o]] = bd[o:o + 0x20]; o += 0x20
        return out

    def data(self, fid, places=None, origins=None):
        """the bank data file; fid: the merged disc's ids of the files (build_scenes' fid map)"""
        n = self.n
        recs = bytearray(M.REC * n)
        for i, (tag, m, spec) in self.by_id.items(): recs[M.REC * i:M.REC * (i + 1)] = bytes.fromhex(m['stats'])
        music = b''.join(bytes([i, m['music']]) for i, (tag, m, spec) in sorted(self.by_id.items())
                         if m['music'] != M.MUSIC_DEFAULT) + bytes([0xFF, 0])
        alias = b''.join(bytes([i, self.sprite(i)]) for i in sorted(self.by_id) if self.sprite(i) != i) + bytes([0xFF, 0])
        own, pairs = [], []
        for i, (tag, m, spec) in sorted(self.by_id.items()):
            mf = m.get('model_file') or {}
            if 'fid' in mf:                               # a model file a port carries (past S3's 0xD2)
                if mf['fid'] not in own: own.append(mf['fid'])
                mm = M.S3_MODELS_N + own.index(mf['fid'])
            else: mm = m['model']
            if mm > 0xFF: raise SystemExit(f'{self.where}: model {mm:#x}: more than {0x100 - M.S3_MODELS_N} carried models')
            if mm != i: pairs.append(bytes([i, mm]))
        models = b''.join(pairs) + bytes([0xFF, 0])
        mfiles = struct.pack('>HH', M.S3_MODELS_N, len(own)) + b''.join(struct.pack('>H', f) for f in own) if own else b''
        origin = bytearray([0xFF] * (2 * n))
        for i, (tag, m, spec) in self.by_id.items(): origin[2 * i:2 * i + 2] = bytes([M.BANK_OF[tag], m['id']])
        body = bytearray()
        def put(blob):
            nonlocal body
            body += bytes(-(HEAD + len(body)) % 4)
            at = HEAD + len(body); body += blob; return at
        o_stats = put(bytes(recs)); o_music = put(music); o_alias = put(alias)
        o_hud = put(bytes(self.hud_tab)); o_sets = put(bytes(self.sets_tab))
        o_models = put(models); o_mfiles = put(mfiles) if own else 0
        o_places = 0
        if places:
            rows = max(places) + 1
            pt, ps = struct.pack('>H', rows), b''
            for r in range(rows):
                c = places.get(r)
                pt += struct.pack('>H', 2 + 2 * rows + len(ps) if c else 0)
                if c: ps += b''.join(struct.pack('>H', x) for x in list(c) + [0])
            o_places = put(pt + ps)
        o_origin = put(bytes(origin))
        body += bytes(-(HEAD + len(body)) % 4)
        o_scen = HEAD + len(body); body += self._scenery_block(o_scen, fid[self.names_['bgs']])
        ng = self.new_game(); o_ng = put(ng) if ng else 0
        cats = s3_categories(self.w)                # each id in its source id's lists (as in its own bank)
        lists = [bytes(sorted(i for i, (tag, m, spec) in self.by_id.items() if i and m['id'] in c)) + bytes(1) for c in cats]
        offs, at = [], 8
        for l in lists: offs.append(at); at += len(l)
        o_cats = put(struct.pack('>4H', *offs) + b''.join(lists))
        cp = self.defn.get('complete') or {}
        nx = [int(str(x['portal']), 0) for x in cp.get('next', [])]
        rg = []
        for r_ in cp.get('carry_flags', []):
            a_, _, b_ = str(r_).partition('-'); rg.append((int(a_, 0), int(b_ or a_, 0)))
        if len(nx) > 15: raise SystemExit(f'{self.where}: "complete": at most 15 next stories')
        o_comp = put(struct.pack('>HH', len(nx), len(rg)) + b''.join(struct.pack('>HH', x, 0) for x in nx)
                     + b''.join(struct.pack('>HH', a_, b_) for a_, b_ in rg)) if nx else 0
        o_sorg = 0
        if origins:
            n_ = max(origins) + 1
            o_sorg = put(struct.pack('>H', n_) + bytes(origins.get(k, 0) for k in range(n_)))
        body += bytes(-(HEAD + len(body)) % 4)
        hud_fid = fid.get(self.names_['huds'], 0)
        sets_fid = fid[self.names_['sets']]
        hdr = struct.pack('>IIIIIII', VERSION, n, o_stats, o_music, o_alias, o_hud, o_sets)
        hdr += struct.pack('>HHHH', 0, sets_fid, sets_fid, hud_fid)
        hdr += struct.pack('>IIIIIIIIIIIIII', 0, 0, 0, 0, o_scen, o_models, o_mfiles, 0, o_ng, o_places, o_origin, o_sorg, o_cats, o_comp)
        out = b'SF3B' + hdr + bytes(body)
        assert len(b'SF3B' + hdr) == HEAD
        if len(out) > 0x10000: raise SystemExit(f'{self.where}: bank data {len(out)} bytes (64 KB a bank)')
        return out

    # ---- battles
    def sheet(self, base, base_tag, ids):
        """a battle's sprite sheet: the base battle's (scenario base_tag) with the bank's sets for monsters
        `ids` under their sprite ids; the base's monster sets whose index this bank gives another look go"""
        keep = []
        at_index = {v: k for k, v in self.index.items()}
        for e in M.chpset.entries(base):
            ix = e['id'] - M.SPRITE_ID
            if 0 <= ix < M.SPRITES and ix not in SHEET_OBJECTS and ix in at_index:
                base_key = ('S3', ix) if base_tag == 'S3' else (base_tag, ix)
                if at_index[ix] != base_key: continue        # the bank shows another look there
            keep.append((e['id'], S.cut(base, e['id'])))
        have = {sid for sid, _ in keep}
        for i in sorted(set(ids)):
            lk = self.looks[self.look_of[i]]; sid = M.SPRITE_ID + self.sprite(i)
            if sid in have: continue
            if lk['set'] is None:                      # as in its own battles (S1's Titan, statues: part of the map)
                self.notes.append(f'{lk["who"]}: no map sprite set (none in its scenario either)'); continue
            keep.append((sid, lk['set'])); have.add(sid)
        out = S.compose(keep)
        S.check(out, keep)
        return out

    def report(self):
        lines = [f'bank {self.bank} ({self.defn.get("name", "")}): {len(self.by_id)} monsters, ids 0..{self.n - 1:#x}, '
                 f'{len(self.looks)} looks']
        for i, (tag, m, spec) in sorted(self.by_id.items()):
            key = self.look_of[i]
            lines.append(f'  {i:#04x} {m["name"]} ({tag} {m["id"]:#04x}): sprite {self.sprite(i):#04x}'
                         + (' (S3 look)' if key[0] == 'S3' and tag != 'S3' else '')
                         + (', figure ' + ('S3' if (m.get('hud') or {}).get('disc') == 'S3' else 'own') if m.get('hud') else ', no figure')
                         + f', model {m["model"]:#x}' + (' (carried file)' if 'fid' in (m.get('model_file') or {}) else ''))
        if hasattr(self, 'scen'):
            recs, bgf = self.scen
            lines.append(f'  combat scenery: ' + ', '.join(f'battle {k:#x}: ' + (f'stages {len(l)}' if l else f'stage {struct.unpack_from(">I", r, 4)[0]}')
                                                       + f', background {g}' for k, r, l, g in recs) + f'; {len(bgf) // BG_ENTRY} backgrounds')
        return lines + ['  ' + x for x in dict.fromkeys(self.notes)]
