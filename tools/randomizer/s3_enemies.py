"""Enemy randomizer for Scenario 3 (GS-9203 V1.001, with or without the translation): every enemy type of a
battle becomes another type of its pool (all X of battle Z become Y), and the monsters of a story pool
are replaced the same way in every battle and in the rooms and cutscenes that show them (sprite and
portrait). The result is a patch-wizard mod folder like s3_swap.py's (docs/RANDOMIZER.md, "Enemies").

    python -I s3_enemies.py pools IMAGE.bin OUT.csv
        every monster with a default pool and scope (rules below); edit the pool and scope columns
    python -I s3_enemies.py make IMAGE.bin POOLS.csv OUT_DIR [--seed N] [--title T]
        the mod folder (OUT_DIR/T), OUT_DIR/spoiler.csv and OUT_DIR/report.txt

What a monster id brings into battle by itself (docs/MONSTER_BANKS.md): its stats record (X019), name,
HUD figure (ENEMY.CHP), combat model (X014), status portrait (X017), battle music (X007) and the effects
lists of X013. Only its map sprite has to be on the battle's sheet: a unit draws the set registered
under sprite id 0xC8 + its sprite index (X005 0x06041824: byte pairs monster -> index, else the id), and
the battle's sheet (scene row "chr", loaded at 0x00210000) holds those sets. So:
  - placement slots (docs/BATTLE_TABLES.md): +0 of every slot of a replaced type whose side (+17) is an
    enemy side (not 0, 3, 6, 7, 8, 9: allies, staged actors and objects keep their monster);
  - each battle sheet is rebuilt (tools/monsters/sets.py): its sets in their order, the new types' sets
    from ENEMYS.CHP (X007 0x0605CFE0: 192 x {u16 sector, u16 size / 16}) added, sets of types no unit
    shows any more left out unless the battle's code passes their sprite id to a call (a cutscene actor)
    or calls X012 export 70 (spawn a monster by id; 0x06070348). A rebuilt sheet may not be larger than
    the largest battle sheet S3 itself uses; a battle whose sheet would be is drawn again with smaller
    sets, and left as it is if that fails (report.txt);
  - story scope: a monster's look is also on room and cutscene sheets under its battle sprite id, and
    some have a second sprite (a room sprite) with the same portrait. X002's NPC face table (0x0602D3B0,
    {s16 sprite id, u16 face, u16 face}, -1 end) gives a speaking actor its portrait by sprite id. A
    story replacement puts the new monster's set under the old one's ids in every sheet that has them
    (its room sprite if it has one, else its battle set) and its portrait into those face entries (the
    portrait of its own entry, else dialogue face 180 + its status portrait; with neither the entry is
    removed: no portrait). Room and cutscene sheets may not grow (a larger XHARBOR.CHR faults the
    harbour even with S3's own sets) and hold more than their entries list: the new set is written into
    the bytes only the old one used (with fewer poses when it doesn't fit); a monster with a look that
    has no room anywhere keeps all its looks and portraits (report.txt). Scripted lines pass portraits
    explicitly (X022 slot 24 say_face(who, pflags, face), 0x06070120): those face literals are rewritten
    when every load of them feeds a say_face, and an actor of the function's cutscene_start table that
    speaks with a monster's face is another look of it on that scene's sheet (Defenda lying, 0x200 on
    XBARRIE; ids from 0x189 are each sheet's own). Text that names the old monster is story text.
A set that takes another's place is padded to the other's counts: animations (copies of its idle
script) and frame-table entries (its frames repeated), so a pose a script plays or a frame code picks by
number exists (room sets have up to 13 poses, battle sets 3).

Default pools: Fixed (never moved, never drawn) for ids S3's code treats specially (tools/monsters/
monsters.py S3_SPECIAL), map objects (record +0x36), monsters without a map sprite, thieves (the ruins'
chest AI), villagers and placeholders; Boss, scope "story", for monsters with a status portrait or a
dialogue face (by level band of the lowest member of its look); the rest by movement type (record +0x41: 5 flying, 6 floating/swimming, 7 sea) and level
band, scope "battle". A story pool's members are permuted among themselves (no one keeps their place
when the pool has two or more groups); monsters that share a look (Goriate's two records, Yasha's) move
as a group, matched by level rank.
"""
import os, sys, csv, struct, random, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
for p in (HERE, os.path.join(HERE, '..', 'text'), os.path.join(HERE, '..', 'port'), os.path.join(HERE, '..', 'monsters')):
    sys.path.insert(0, p)
import chpset, sets as spritesets
from s3_swap import Disc, Mod
from scenario import Game, u16, s16, u32, call_args, call_sites, pool_loads

X005_RAM, ALIAS_RAM = 0x0603C900, 0x06041824
X007_RAM, SETS_RAM = 0x06054500, 0x0605CFE0
X017_RAM, PORTRAITS_RAM = 0x06088000, 0x0608E8C8
X002_RAM, FACES_RAM = 0x0602A000, 0x0602D3B0
X022_FACES, N_FACES = 0x65B0, 300                 # X022 (file offsets): 300 x {u32 file, u32 offset, u32 size}
SPAWN_STUB = 0x06070348                 # X012 export 70: spawn a monster by record id
SAY_FACE = (0x06070120, 0x06071040)     # X022 slot 24 say_face(who, pflags, face): a line with an explicit portrait
CUTSCENE_START = 0x06070060              # X022 slot 8 cutscene_start(ActorPlace *): NPC records become actors 61, 62...
SPRITE_ID, SPRITES = 0xC8, 192
NPC_FACE_BASE = 180                      # dialogue face of status portrait k: 180 + k (ENGINE_NOTES)
NOT_ENEMY = {0, 3, 6, 7, 8, 9}           # slot sides that are not fought (allies, staged actors, objects)
SIDE, ID = 17, 0
FIXED, STORY, BATTLE = 'Fixed', 'story', 'battle'
SPECIAL = {0x3F, 0x46, 0x56, 0x57, 0x5B, 0x5F, 0x6A, 0x6C, 0x76, 0x77, 0x8D, 0x8E, 0x8F, 0x90, 0x91, 0x9E, 0xA2,
           0xA3, 0xA4, 0xA6, 0xB5, 0xB7, 0xB9, 0xBB, 0xBC}       # tools/monsters/monsters.py S3_SPECIAL
JANE = (0x90, 0x97, 0xA5)

rnd_name = lambda m: f'{m:#04x}'


# ---- the monsters -------------------------------------------------------------------------------------
class Monsters:
    """S3's monsters with what the randomizer needs: record, sprite index and set, portrait, face, battles"""
    def __init__(self, game):
        self.g = g = game
        x005, x007, x017, x002 = g.read('X005.BIN'), g.read('X007.BIN'), g.read('X017.BIN'), g.x002
        self.alias = {}
        o = ALIAS_RAM - X005_RAM
        while x005[o] != 0xFF: self.alias.setdefault(x005[o], x005[o + 1]); o += 2
        self.sets = [(u16(x007, SETS_RAM - X007_RAM + 4 * i), u16(x007, SETS_RAM - X007_RAM + 4 * i + 2) * 16) for i in range(SPRITES)]
        self.portrait, k, o = {}, 0, PORTRAITS_RAM - X017_RAM
        while s16(x017, o) != -1:
            v = s16(x017, o); o += 2
            if v == 999: k += 1
            else: self.portrait.setdefault(v, k)
        self.faces = []                                       # [(file offset, sprite id, face, face)]
        o = FACES_RAM - X002_RAM
        while s16(x002, o) != -1: self.faces.append((o, s16(x002, o), u16(x002, o + 2), u16(x002, o + 4))); o += 6
        self.faces_end = o
        self.face_of = {k: f for _, k, f, _ in self.faces}
        x022 = g.read('X022.BIN')
        self.face_ok = {f for f in range(N_FACES) if u32(x022, X022_FACES + 12 * f) and u32(x022, X022_FACES + 12 * f + 8)}
        self.records = g.monster_records()
        self.n = len(self.records)
        self.where, self.boss = collections.defaultdict(list), set()
        for x1 in g.battles():
            d = g.read(x1)
            for t, i, s in g.slots(x1, d):
                m = s16(d, s)
                if 0 <= m < self.n and s16(d, s + 2) != -1:
                    if x1[5:-4] not in self.where[m]: self.where[m].append(x1[5:-4])
                    if d[s + 16] & 0x10: self.boss.add(m)
        self._ens = None

    def idx(self, m): return self.alias.get(m, m)
    def group(self, m):
        """the monsters that share m's look, lowest level first"""
        return sorted((k for k in range(self.n) if self.idx(k) == self.idx(m)), key=lambda k: (self.level(k), k))
    def sprite(self, m): return SPRITE_ID + self.idx(m)
    def name(self, m): return self.g.monster_name(m)
    def level(self, m): return self.records[m][3]
    def hp(self, m): return u16(self.records[m], 0)
    def move(self, m): return self.records[m][0x41]
    def is_object(self, m): return self.records[m][0x36] != 0

    def set_size(self, m):
        i = self.idx(m)
        return self.sets[i][1] if i < SPRITES else 0

    def battle_set(self, m):
        """the monster's map set from ENEMYS.CHP, as tools/monsters/sets.py cuts it"""
        if self._ens is None: self._ens = self.g.read('ENEMYS.CHP')
        sec, size = self.sets[self.idx(m)]
        return spritesets.cut(self._ens[sec * 0x800:sec * 0x800 + size])

    def face(self, m):
        """the dialogue face a speaker drawn as this monster gets: its sprite's entry, else 180 + its status portrait;
        None when X022 has no picture for it"""
        f = self.face_of.get(self.sprite(m))
        if f is None and m in self.portrait: f = NPC_FACE_BASE + self.portrait[m]
        return f if f in self.face_ok else None

    def linked(self, m):
        """sprite ids of other looks of the same character: other face-table keys with its face (Yasha's room
        sprite 0x83 has face 208, 180 + its status portrait 28)"""
        f = self.face(m)
        return [] if f is None else [k for _, k, ff, _ in self.faces if ff == f and k != self.sprite(m)]


def default_pool(mons, m):
    """(pool, scope)"""
    nm = mons.name(m)
    if (m in SPECIAL or mons.is_object(m) or mons.set_size(m) <= 32 or mons.idx(m) >= SPRITES or nm in ('???', 'Not Set', '')
            or nm == 'Thief' or nm == 'Villager' or mons.level(m) == 0 or mons.move(m) == 7):
        return FIXED, BATTLE
    lv, mv = mons.level(mons.group(m)[0]), mons.move(m)
    if m in mons.portrait or mons.sprite(m) in mons.face_of:
        return ('Boss 1-19' if lv < 20 else 'Boss 20-29' if lv < 30 else 'Boss 30-39' if lv < 40 else 'Boss 40+'), STORY
    if mv == 5: return ('Flying 1-19' if lv < 20 else 'Flying 20-29' if lv < 30 else 'Flying 30+'), BATTLE
    if mv == 6: return ('Floating 1-29' if lv < 30 else 'Floating 30+'), BATTLE
    band = min(lv // 10, 4)
    return ('Ground 1-9', 'Ground 10-19', 'Ground 20-29', 'Ground 30-39', 'Ground 40+')[band], BATTLE


COLUMNS = ('id', 'name', 'level', 'hp', 'move', 'sprite', 'set_bytes', 'portrait', 'face', 'battles', 'pool', 'scope')


def write_pools(mons, path):
    with open(path, 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f); w.writerow(COLUMNS)
        for m in range(mons.n):
            pool, scope = default_pool(mons, m)
            w.writerow([f'0x{m:02X}', mons.name(m), mons.level(m), mons.hp(m), f'0x{mons.move(m):02X}', f'0x{mons.idx(m):02X}',
                        mons.set_size(m), mons.portrait.get(m, ''), mons.face(m) if mons.face(m) is not None else '',
                        ' '.join(mons.where.get(m, [])), pool, scope])


def read_pools(path, mons):
    """{monster: (pool, scope)}; a member that can't be drawn (no map sprite, a special id) is refused"""
    out = {}
    for row in csv.DictReader(open(path, encoding='utf-8-sig')):
        m = int(row['id'], 0)
        if not 0 <= m < mons.n: raise SystemExit(f'{path}: monster id {row["id"]} out of range')
        pool = (row.get('pool') or '').strip() or FIXED
        scope = (row.get('scope') or BATTLE).strip().lower()
        if scope not in (STORY, BATTLE): raise SystemExit(f'{path}: {row["id"]}: scope must be "story" or "battle"')
        if pool != FIXED and (mons.set_size(m) <= 32 or mons.idx(m) >= SPRITES):
            raise SystemExit(f'{path}: {row["id"]} {mons.name(m)} has no map sprite: it can only be Fixed')
        out[m] = (pool, scope)
    return out


# ---- drawing ------------------------------------------------------------------------------------------
def story_map(mons, pools, rng):
    """{old monster: new monster} for the story pools: groups (monsters sharing a look) permuted inside each
    pool, members matched by level rank"""
    groups = collections.defaultdict(list)
    for m, (pool, scope) in sorted(pools.items()):
        if scope == STORY and pool != FIXED: groups[(pool, mons.idx(m))].append(m)
    by_pool = collections.defaultdict(list)
    for (pool, i), ms in sorted(groups.items()): by_pool[pool].append(sorted(ms, key=lambda m: (mons.level(m), m)))
    out = {}
    for pool, gs in sorted(by_pool.items()):
        order = list(range(len(gs)))
        if len(gs) > 1:                              # Sattolo: one cycle, nobody keeps their place
            for i in range(len(order) - 1, 0, -1):
                j = rng.randrange(i); order[i], order[j] = order[j], order[i]
        for a, b in enumerate(order):
            src, dst = gs[a], gs[b]
            for r, m in enumerate(src): out[m] = dst[min(r, len(dst) - 1)]
    return out


def enemy_types(game, x1, d=None):
    """{monster: [slot offsets]} of a battle's fought slots"""
    d = d if d is not None else game.read(x1)
    out = collections.defaultdict(list)
    for t, i, s in game.slots(x1, d):
        m = s16(d, s)
        if m >= 0 and s16(d, s + 2) != -1 and d[s + SIDE] not in NOT_ENEMY: out[m].append(s)
    return out


def battle_map(mons, pools, types, story, rng, small=False):
    """{old: new} for one battle's battle-scope types: distinct new types not already in the battle"""
    used = {mons.idx(story.get(m, m)) for m in types}            # looks in the battle: every type keeps its own
    members = collections.defaultdict(list)
    for m, (pool, scope) in pools.items():
        if pool != FIXED and scope == BATTLE: members[pool].append(m)
    out = {}
    for m in sorted(types, key=lambda m: -len(types[m])):
        pool, scope = pools.get(m, (FIXED, BATTLE))
        if pool == FIXED or scope != BATTLE: continue
        cands = [c for c in members[pool] if mons.idx(c) not in used]
        if small: cands = [c for c in cands if mons.set_size(c) <= mons.set_size(m)]
        if not cands: continue
        new = rng.choice(sorted(cands)); used.add(mons.idx(new)); out[m] = new
    return out


# ---- sheets -------------------------------------------------------------------------------------------
def padded(st, n, frames=0):
    """a set with at least n animations (copies of its idle, else first, script) and at least `frames` frame
    table entries (its frames repeated: code may pick a frame by number, a room set has up to 13 poses x 4
    directions where a battle set has 3)"""
    st = dict(st)
    if len(st['scripts']) < n:
        k = 1 if len(st['scripts']) > 1 else 0
        st['scripts'] = list(st['scripts']) + [st['scripts'][k]] * (n - len(st['scripts']))
    fo = list(st['frame_of'])
    if len(fo) < frames: st['frame_of'] = fo + [fo[k % len(fo)] for k in range(len(fo), frames)]
    return st


def protected_ids(game, x1s, ids):
    """sprite ids of a sheet that its battles' code passes to calls (cutscene actors), all its monster ids when
    a battle spawns monsters by id"""
    out = set()
    for x1 in x1s:
        d = game.read(x1)
        if struct.pack('>I', SPAWN_STUB) in d: return set(ids)
        for _, regs in call_args(d, game.c['x1'], x1):
            out |= {v for r, v in regs.items() if r in ('r4', 'r5', 'r6', 'r7') and v in ids}
    return out


def rebuild(sheet, keep, replace, add, limit):
    """a sheet with each kept id's set (replace: id -> set put under that id), then the added (id, set)s;
    None if it is larger than limit"""
    out = []
    for e in chpset.entries(sheet):
        if e['id'] in replace: out.append((e['id'], replace[e['id']]))
        elif e['id'] in keep: out.append((e['id'], spritesets.cut(sheet, e['id'])))
    out += add
    new = spritesets.compose(out)
    if len(new) > limit: return None
    spritesets.check(new, out)
    return new


def set_spans(sheet, e):
    """the byte ranges a sheet entry's set uses: animation table, scripts, frame table, frames"""
    out = []
    anims, frames = chpset.offsets(sheet, e['at_']), chpset.offsets(sheet, e['ft'])
    out.append((e['at_'], e['at_'] + 4 * (len(anims) + 1)))
    out += [(o, spritesets._script_end(sheet, o)) for o in anims]
    out.append((e['ft'], e['ft'] + 4 * (len(frames) + 1)))
    out += [(f, f + chpset.decode(sheet, f)[1]) for f in set(frames)]
    return out


def scene_faces(game):
    """the portraits scenes give explicitly: ({face: [(scene, pool offset, size)]} of say_face literals that
    only feed say_face, {face: {(sheet, sprite id)}} of actors placed by the same function's cutscene_start
    table that speak with that face: other looks of the character on that scene's sheet (Defenda lying is
    0x200 in XBARRIE; ids past the monsters' are each sheet's own, 0x200 is someone else in XHARBOR)"""
    sites, looks = collections.defaultdict(list), collections.defaultdict(set)
    needles = [struct.pack('>I', a) for a in SAY_FACE]
    base = game.c['x1']
    for x1 in game.scene_files():
        d = game.read(x1)
        if not any(n in d for n in needles): continue
        calls = call_sites(d, base, x1)
        feeds = collections.defaultdict(set)              # pool -> load pcs that reach a say_face face argument
        found = []
        for c in calls:
            if c['target'] in SAY_FACE and isinstance(c['regs'].get('r6'), int):
                f = c['regs']['r6']; src = c['src'].get('r6')
                if src: feeds[src[0]].add(src[2]); found.append((f, src))
        loads = pool_loads(d, base, x1)
        for f, (pool, size, pc) in found:
            if set(loads.get(pool, [])) <= feeds[pool] and (x1, pool - base, size) not in sites[f]:
                sites[f].append((x1, pool - base, size))
        actors = {}                                       # per function: actor id -> placed code
        for c in sorted(calls, key=lambda c: (c['fn'], c['pc'])):
            if c['target'] == CUTSCENE_START and isinstance(c['regs'].get('r4'), int):
                t, nxt, ids = c['regs']['r4'] - base, 61, {}
                while 0 <= t < len(d) - 24 and s16(d, t) != -1 and len(ids) < 40:
                    code = s16(d, t)
                    if code > 59: ids[nxt] = code; nxt += 1
                    t += 24
                actors[c['fn']] = ids
            elif c['target'] in SAY_FACE and isinstance(c['regs'].get('r6'), int) and isinstance(c['regs'].get('r4'), int):
                code = actors.get(c['fn'], {}).get(c['regs']['r4'] & 0xFFF)
                if code is not None:                      # cutscene sprite ids are the scene's own sheet's
                    for r in game.rows_of(x1):
                        if r['chr']: looks[c['regs']['r6']].add((r['chr'], code))
    return sites, looks


def free_bytes(sheet, es, sid):
    """[(lo, hi)] of the bytes set sid uses and no other entry's set does, merged"""
    spans = {e['id']: set_spans(sheet, e) for e in es}
    used = bytearray(len(sheet))
    for k, v in spans.items():
        if k != sid:
            for l, h in v: used[l:h] = b'\x01' * (h - l)
    out = []
    for l, h in sorted(spans[sid]):
        for i in range(l, h):
            if used[i]: continue
            if out and out[-1][1] == i: out[-1][1] = i + 1
            elif out and out[-1][1] > i: continue
            else: out.append([i, i + 1])
    return [tuple(x) for x in out]


def fewer_poses(st, k):
    """the set showing only its first k frames (k/4 poses x 4 directions): frame-table entry i shows frame i % k,
    so every pose a script or code picks shows the first poses in the right direction (k < 4: in fewer
    directions, the last resort for a one-pose cutscene slot)"""
    fo = [st['frame_of'][i % k] for i in range(len(st['frame_of']))]
    used = sorted(set(fo))
    st = dict(st); st['frames'] = [st['frames'][j] for j in used]; st['frame_of'] = [used.index(j) for j in fo]
    return st


def overwrite_sets(sheet, replace):
    """a sheet of the same size with each replaced id's new set written into the bytes only its old set used
    (scripts, tables and each frame placed where they fit, 4-aligned; with fewer poses when all don't fit:
    a one-pose slot such as Defenda lying shows the new monster's first pose): room sheets may not grow (a
    larger XHARBOR.CHR faults the harbour, S3's own sets kept), hold more than their entries list, and
    interleave their sets' pieces, so nothing else moves. replace is updated with what went in.
    -> (sheet, ids not replaced: no room)"""
    out, failed = bytearray(sheet), set()
    es = chpset.entries(sheet)
    for e in es:
        sid = e['id']
        if sid not in replace: continue
        free = free_bytes(sheet, es, sid)
        n = len(replace[sid]['frame_of'])
        for k in [n] + [k for k in range(n - n % 4 - 4, 3, -4) if k < n] + [2, 1]:   # all poses, fewer, one frame
            st = replace[sid] if k == n else fewer_poses(replace[sid], k)
            holes = [list(h) for h in free]

            def place(size):
                for hl in holes:
                    at = hl[0] + (-hl[0] % 4)
                    if at + size <= hl[1]: hl[0] = at + size; return at
                return None
            frames = [place(len(f)) for f in st['frames']]
            scripts = [place(len(x)) for x in st['scripts']]
            at_tab = place(4 * (len(st['scripts']) + 1)); ft_tab = place(4 * (len(st['frame_of']) + 1))
            if None not in frames + scripts + [at_tab, ft_tab]: break
        else:
            failed.add(sid); continue
        replace[sid] = st
        for o, f in zip(frames, st['frames']): out[o:o + len(f)] = f
        for o, x in zip(scripts, st['scripts']): out[o:o + len(x)] = x
        out[at_tab:at_tab + 4 * (len(scripts) + 1)] = b''.join(struct.pack('>I', o) for o in scripts) + bytes(4)
        out[ft_tab:ft_tab + 4 * (len(st['frame_of']) + 1)] = b''.join(struct.pack('>I', frames[j]) for j in st['frame_of']) + bytes(4)
        entry = bytearray(st['entry']); struct.pack_into('>H', entry, 0, sid); struct.pack_into('>II', entry, 0x10, ft_tab, at_tab)
        entry[0x0A] = sheet[e['at'] + 0x0A]     # the old set's class-tier filter (packart.tier_filters): a
        out[e['at']:e['at'] + 0x18] = entry      # sheet may list one character at several tiers, each its own
    out = bytes(out)
    for sid, st in replace.items():
        got = spritesets.cut(out, sid)
        got['entry'] = got['entry'][:0x0A] + st['entry'][0x0A:0x0B] + got['entry'][0x0B:]   # (its filter kept)
        if sid not in failed and not spritesets.same(got, st):
            raise SystemExit(f'patched sheet: set {sid:#x} differs')
    return out, failed


class Plan:
    def __init__(self, game, mons, pools, seed):
        self.g, self.m, self.pools, self.seed = game, mons, pools, seed
        self.rng = random.Random(seed)
        self.story = story_map(mons, pools, self.rng)
        self.battles = {x1: enemy_types(game, x1) for x1 in game.battles() if game.rows_of(x1)}
        self.sheet_of = {}
        for x1 in self.battles:
            chrs = {r['chr'] for r in game.rows_of(x1) if r['chr']}
            if len(chrs) == 1: self.sheet_of[x1] = chrs.pop()
        self.groups = collections.defaultdict(list)
        for x1, sh in sorted(self.sheet_of.items()): self.groups[sh].append(x1)
        sizes = [game.files[s]['size'] for s in self.groups]
        self.battle_limit = max(sizes) if sizes else 0
        self.maps, self.sheets, self.rep = {}, {}, []
        self.unpatched = set()          # sprite ids some sheet still shows with the old look: their portrait stays
        self.say_sites, self.say_looks = scene_faces(game) if any(b != r for b, r in self.story.items()) else ({}, {})

    def unit_ids(self, x1, mapping):
        """sprite ids every placed unit of a battle draws with, after mapping"""
        d = self.g.read(x1); out = set()
        for t, i, s in self.g.slots(x1, d):
            m = s16(d, s)
            if 0 <= m < self.m.n and s16(d, s + 2) != -1:
                if d[s + SIDE] not in NOT_ENEMY: m = mapping.get(m, m)
                if self.m.idx(m) < SPRITES: out.add(self.m.sprite(m))
        return out

    def story_looks(self):
        """{key: (new monster, set)} for the looks of story-replaced monsters: key = a sprite id (the same on
        every sheet) or (sheet, sprite id)"""
        out, mons = {}, self.m
        for b, r in self.story.items():
            if b == r: continue
            look = None
            for k in mons.linked(r):                     # the new monster's room sprite, when it has one
                if k < SPRITE_ID:
                    sh = self.find_sheet(k)
                    if sh: look = spritesets.cut(self.g.read(sh), k); break
            look = look or mons.battle_set(r)
            out.setdefault(mons.sprite(b), (r, mons.battle_set(r)))
            for k in self.keys_of(b):
                if k != mons.sprite(b): out.setdefault(k, (r, look))
        return out

    def keys_of(self, b):
        """every sprite id that shows monster b: its battle sprite, the face table's other looks, the actors
        that speak with its face"""
        mons, f = self.m, self.m.face(b)
        extra = sorted(self.say_looks.get(f, ())) if f is not None else []
        return list(dict.fromkeys([mons.sprite(b)] + mons.linked(b) + extra))

    def face_patches(self):
        """[(scene, offset, size, new face)] for the say_face literals of story-replaced monsters whose looks
        all went in"""
        out = []
        for b, r in sorted(self.story.items()):
            fb, fr = self.m.face(b), self.m.face(r)
            if b == r or fb is None or fr is None or fb == fr: continue
            if any(k in self.unpatched for k in self.keys_of(b)): continue
            for x1, off, size in self.say_sites.get(fb, []): out.append((x1, off, size, fr))
        return sorted(set(out))

    def find_sheet(self, sid):
        for n in sorted(self.g.files):
            if n.startswith('X') and n.endswith('.CHR'):
                try:
                    if any(e['id'] == sid for e in chpset.entries(self.g.read(n))): return n
                except Exception: pass
        return None

    def build_battle_sheet(self, sheet, x1s, looks):
        g, mons = self.g, self.m
        data = g.read(sheet)
        entries = chpset.entries(data)
        ids = [e['id'] for e in entries]
        anims = {e['id']: len(chpset.offsets(data, e['at_'])) for e in entries}
        nframes = {e['id']: len(chpset.offsets(data, e['ft'])) for e in entries}
        prot = protected_ids(g, x1s, ids)
        for attempt in range(25):
            small = attempt >= 5
            if attempt < 24:
                maps = {x1: battle_map(mons, self.pools, self.battles[x1], self.story, self.rng, small) for x1 in x1s}
            else:
                maps = {x1: {} for x1 in x1s}            # last try: only the story replacements
            full = {x1: {**self.story, **maps[x1]} for x1 in x1s}
            need = set().union(*(self.unit_ids(x1, full[x1]) for x1 in x1s))
            before = set().union(*(self.unit_ids(x1, {}) for x1 in x1s))
            # an old look stays (showing the new monster) where code draws it or no unit ever did (a cutscene sprite)
            replace = {i: padded(st, anims[i], nframes[i]) for i, (k, (r, st)) in self.looks_on(looks, sheet).items()
                       if i in ids and i not in need and (i in prot or i not in before)}
            gone = {i for i in before - need if i in anims and i not in prot and i not in replace}
            keep = set(ids) - gone
            pad_to = max([anims[i] for i in gone | set(replace)] or [0])
            pad_frames = max([nframes[i] for i in gone | set(replace)] or [0])
            add = [(i, padded(mons.battle_set(self.mon_of(i, full)), pad_to, pad_frames))
                   for i in sorted(need - before - set(ids))]
            new = rebuild(data, keep, replace, add, self.battle_limit)
            if new is not None:
                if attempt: self.rep.append(f'{sheet}: drawn {attempt + 1} times to fit ({", ".join(x1s)})')
                if attempt == 24: self.rep.append(f'{sheet}: only the story replacements fit; battle types kept')
                return maps, new
        self.rep.append(f'{sheet}: does not fit even unchanged ({", ".join(x1s)}): left as it is')
        self.unpatched |= {k for i, (k, v) in self.looks_on(looks, sheet).items() if i in ids}
        return {x1: {} for x1 in x1s}, None

    def mon_of(self, sprite_id, full):
        for x1, mp in full.items():
            for m in list(mp.values()) + list(self.battles[x1]):
                if self.m.idx(m) < SPRITES and self.m.sprite(m) == sprite_id: return m
        for m in range(self.m.n):
            if self.m.idx(m) < SPRITES and self.m.sprite(m) == sprite_id: return m
        raise KeyError(sprite_id)

    @staticmethod
    def looks_on(looks, sheet):
        """{sprite id: (key, (new monster, set))} of the looks a sheet may show (its own ids first)"""
        out = {k: (k, v) for k, v in looks.items() if isinstance(k, int)}
        out.update({k[1]: (k, v) for k, v in looks.items() if not isinstance(k, int) and k[0] == sheet})
        return out

    def room_sheets(self, looks):
        """[(name, data, {sprite id: padded new set}, {sprite id: key})] of the room and cutscene sheets that
        show a story look"""
        out = []
        for n in sorted(self.g.files):
            if not (n.startswith('X') and n.endswith('.CHR')) or n in self.groups: continue
            try: data = self.g.read(n); es = chpset.entries(data)
            except Exception: continue
            on = self.looks_on(looks, n)
            hit = {e['id']: (len(chpset.offsets(data, e['at_'])), len(chpset.offsets(data, e['ft']))) for e in es if e['id'] in on}
            if hit: out.append((n, data, {i: padded(on[i][1][1], *k) for i, k in hit.items()}, {i: on[i][0] for i in hit}))
        return out

    def run(self):
        looks = self.story_looks()
        # first: the looks some room sheet has no room for keep their old look (and portrait) everywhere
        for n, data, replace, keys in self.room_sheets(looks):
            failed = overwrite_sets(data, replace)[1]
            if failed:
                self.unpatched |= {keys[i] for i in failed}
                self.rep.append(f'{n}: no room for the new look of {", ".join(f"{i:#x}" for i in sorted(failed))}')
        for b, r in self.story.items():                   # a monster keeps all its looks or none
            if b != r and any(k in self.unpatched for k in self.keys_of(b)): self.unpatched |= set(self.keys_of(b))
        if self.unpatched:
            name = lambda k: f'{k:#x}' if isinstance(k, int) else f'{k[1]:#x} on {k[0]}'
            self.rep.append('old look and portrait kept everywhere for ' + ', '.join(name(k) for k in sorted(self.unpatched, key=str)))
        looks = {k: v for k, v in looks.items() if k not in self.unpatched}
        for sheet, x1s in sorted(self.groups.items()):
            maps, new = self.build_battle_sheet(sheet, x1s, looks)
            for x1 in x1s: self.maps[x1] = {**self.story, **maps[x1]}
            if new is not None and new != self.g.read(sheet): self.sheets[sheet] = new
        for x1 in self.battles:                          # battles without one sheet of their own stay as they are
            if x1 not in self.maps:
                self.maps[x1] = {}
                if any(m in self.story and self.story[m] != m for m in self.battles[x1]):
                    self.rep.append(f'{x1}: no sheet of its own; its story monsters stay')
        for n, data, replace, keys in self.room_sheets(looks):
            new, failed = overwrite_sets(data, replace)
            assert not failed, (n, failed)
            if new != data: self.sheets[n] = new
        return self

    def faces(self):
        """the NPC face table with the story replacements' portraits (bytes for X002 from the table start)"""
        mons, rows = self.m, []
        new_face = {}
        for b, r in self.story.items():
            if b == r or any(k in self.unpatched for k in self.keys_of(b)): continue
            f = mons.face(r)
            for k in self.keys_of(b):
                if isinstance(k, int): new_face.setdefault(k, f)
        for _, k, f1, f2 in mons.faces:
            if k in new_face:
                if new_face[k] is None: continue
                rows.append((k, new_face[k], new_face[k]))
            else: rows.append((k, f1, f2))
        out = b''.join(struct.pack('>hHH', *r) for r in rows) + struct.pack('>h', -1)
        old_len = mons.faces_end + 2 - (FACES_RAM - X002_RAM)
        return out + struct.pack('>h', -1) * ((old_len - len(out)) // 2)


def apply(game, plan, mod=None):
    mod = mod or Mod(game.disc)
    for x1, mp in plan.maps.items():
        d = game.read(x1)
        for m, slots in enemy_types(game, x1, d).items():
            if mp.get(m, m) != m:
                for s in slots: mod.put(x1, s + ID, struct.pack('>h', mp[m]))
    for n, data in plan.sheets.items(): mod.whole[n] = data
    faces = plan.faces()
    mod.put('X002.BIN', FACES_RAM - X002_RAM, faces)
    for x1, off, size, f in plan.face_patches():
        mod.put(x1, off, struct.pack('>H' if size == 2 else '>I', f))
    return mod


def spoiler(game, plan):
    mons, out = plan.m, []
    for x1 in sorted(plan.maps):
        for m, slots in sorted(enemy_types(game, x1).items()):
            new = plan.maps[x1].get(m, m)
            out.append((x1[5:-4], f'{m:#04x} {mons.name(m)}', len(slots), f'{new:#04x} {mons.name(new)}',
                        plan.pools.get(m, (FIXED, BATTLE))[0], STORY if m in plan.story else BATTLE if new != m else ''))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    a1 = sub.add_parser('pools'); a1.add_argument('image'); a1.add_argument('out')
    a2 = sub.add_parser('make'); a2.add_argument('image'); a2.add_argument('pools'); a2.add_argument('out')
    a2.add_argument('--seed', type=int, default=1); a2.add_argument('--title', default=None)
    a = ap.parse_args()
    game = Game(Disc(a.image))
    if game.tag != 'S3': raise SystemExit(f'{a.image} is {game.tag}: the enemy randomizer reads S3 discs only (for now)')
    mons = Monsters(game)
    if a.cmd == 'pools':
        write_pools(mons, a.out)
        c = collections.Counter(default_pool(mons, m) for m in range(mons.n))
        print(f'{mons.n} monsters -> {a.out}; pools:', ', '.join(f'{p} ({s}) {n}' for (p, s), n in sorted(c.items())))
        return
    pools = read_pools(a.pools, mons)
    plan = Plan(game, mons, pools, a.seed).run()
    mod = apply(game, plan)
    title = a.title or f'S3 enemy randomizer seed {a.seed}'
    mod.rep += plan.rep
    mod.write(a.out, title, f'Enemy types replaced within pools (seed {a.seed}).', game.c['product'])
    with open(os.path.join(a.out, 'spoiler.csv'), 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f); w.writerow(['battle', 'was', 'units', 'now', 'pool', 'scope'])
        w.writerows(spoiler(game, plan))
    changed = sum(1 for x1, mp in plan.maps.items() for m in enemy_types(game, x1) if mp.get(m, m) != m)
    print(f'{len(plan.maps)} battles, {changed} enemy types replaced, {len(plan.story)} story replacements, '
          f'{len(plan.sheets)} sheets rebuilt; mod: {os.path.join(a.out, title)}')
    for line in plan.rep: print(' ', line)


if __name__ == '__main__':
    main()
