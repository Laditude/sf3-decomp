"""The playable cast for the randomizer v1 (docs/RANDOMIZER.md "v1"): where a character lives on each disc, and
placing characters into the slots of others, so that the newcomer plays the old character's part everywhere the
game names that character by its id (joins, scenes, battles, menus, names).

    tables = Tables(disc)                  # the disc's character tables (S1, S2, S3, PD)
    mod = place(disc, tables, {7: 40, 40: 31, 31: 7})   # slot P gets the character S of this disc: Kate leads

A placement is injective: each character goes to one slot at most. A character whose slot goes to someone else
and who goes nowhere leaves the game: their gameplay rows are taken out of the tables (X033's new-game routine
runs every starting row, so a row can't just be renumbered to an unused id), and their art stays on the disc
unused. What moves with a character (P = the slot, S = the character, t = promotion tier), every copy of a
table included (offsets per disc in TABLES; S1 and S2 have two tiers, S3 and the PD three):

  stats rows (123 bytes {character, class, curves, spells, specials, movement ...}): X033, X031 (the in-combat
      level-up module, X033's code relinked), X046 (the combat-scene test driver), the PD's X044; looked up by
      (character, class) (X033's search, the same code on every disc), so the character byte is rewritten;
  starting rows (32 bytes {character, class, level, sex, weapon, accessory, 4 items, 4 weapon skills}): X033,
      X031 (S1: X046); X033's new-game routine runs them all;
  second-promotion rows ({character, from, to, 0}; S3 and the PD only): X024, X018, X023 and X027;
  dialogue faces (X022's face table {file, offset, size}): faces P + 60 t take S's entries;
  combat models, a row per character: S3 and the PD {X8PC file, sub-model stride, mask} (X014, X044); S2 {first
      X8PCnnA-H file, a nibble per sub-model} (X014 0x0609A5C4); S1 8 file ids, one per sub-model (X014
      0x060975A8, read at 0x06092144);
  sprites: battle map (X007), field (X022, and S1's copy in X008) and the walking sets the scene start loads
      for the force leader (X008: S3 Synbios, Medion, Julian; S2 Medion; S1 everyone, 0 and 7 with CBW files).
      S2 and S3 rows are 28 bytes {u16 character, u16 file, 6 x {u16 sector, u16 size / 16}} found by their
      character (S2's battle rows skip 0 and 7); S1's are 52 bytes {u32 file, 6 x {u32 offset, u32 size}} by
      position. 6 = tier 0-2 x variant 0 (small) / 1 (full). P's row takes S's file and sets; the sets register
      under the id of their first entry, which becomes P. A slot with a walking row and a newcomer without one
      walks with the newcomer's field row (a set of 44 frames, four directions, leads fine);
  status portraits (FACE64A/B/C slot 3 + tiers (c % 20) + t of file c / 20, FACE64D 3 + tiers c + t; the
      table X017 0x0608D8C8 is the same on every disc), menu faces (S2, S3, PD: FACE32A-D entry 4 c + t, a
      file per force, re-coloured when a file lacks the newcomer; S1: FACE32.DAT entry c) and names (strings
      name_base + c: S1 0x137, the others 0x13A; S3 the bank a new game names the records from, X5DREAM; S1 and
      S2 every bank).

Jane (59) has no stats, starting or model row on S3 (only the PD carries them), so on S3 she is neither a slot nor
a character to place. S2's character 7 is an unused second Julian (its Julian is 31).
"""
import struct, collections
import s3_swap
from s3_swap import Disc, Mod, rd16, move_face32, SLOT64

TABLES = {
    'S3': dict(
        battle='X1BTL301.BIN', tiers=3,
        stats=[('X033.BIN', 0x1030), ('X031.BIN', 0xFF4), ('X046.BIN', 0x34D0)],
        start=[('X033.BIN', 0x54E6), ('X031.BIN', 0x54AA)],
        promo=[('X024.BIN', 0x21F4), ('X018.BIN', 0x1F00), ('X023.BIN', 0x5834), ('X027.BIN', 0x4DB0)],
        sprites={'P': [('X007.BIN', 0x8150, 28, 60)], 'F': [('X022.BIN', 0x5EE0, 28, 60)],
                 'W': [('X008.BIN', 0x6BF4, 28, 3)]},
        faces=('X022.BIN', 0x65B0), models=[('X014.BIN', 0x12A00, 12), ('X044.BIN', 0x6304, 12)],
        face32='force', names=['X5DREAM.BIN'], name_base=0x13A, enemy_models=0x06098B6A, exclude=(), canon={}),
    'PD': dict(
        battle='X1BTLP01.BIN', tiers=3,
        stats=[('X033.BIN', 0x1204), ('X031.BIN', 0x11BC), ('X046.BIN', 0x34C8), ('X044.BIN', 0x2AC8)],
        start=[('X033.BIN', 0x5734), ('X031.BIN', 0x56EC)],
        promo=[('X024.BIN', 0x21FC), ('X018.BIN', 0x1F00), ('X023.BIN', 0x583C), ('X027.BIN', 0x4DB8)],
        sprites={'P': [('X007.BIN', 0x8110, 28, 60)], 'F': [('X022.BIN', 0x5EE0, 28, 60)],
                 'W': [('X008.BIN', 0x6BFC, 28, 3)]},
        faces=('X022.BIN', 0x65B0), models=[('X014.BIN', 0x12AB4, 12)],
        face32='force', names=['X5DREAM.BIN'], name_base=0x13A, enemy_models=None, exclude=(), canon={}),
    'S2': dict(
        battle='X1BTL201.BIN', tiers=2,
        stats=[('X033.BIN', 0xF08), ('X031.BIN', 0xEB4), ('X046.BIN', 0x2FA4)],
        start=[('X033.BIN', 0x2EBE), ('X031.BIN', 0x2E6A)], promo=[],
        sprites={'P': [('X007.BIN', 0x7EAC, 28, 38)], 'F': [('X022.BIN', 0x54E4, 28, 20)],
                 'W': [('X008.BIN', 0x6B84, 28, 1)]},
        faces=('X022.BIN', 0x5754), models=[('X014.BIN', 0x125C4, 8)],
        face32='force', names='all', name_base=0x13A, enemy_models=None, exclude=(7,), canon={31: 7}),
    'S1': dict(
        battle='X1BTL101.BIN', tiers=2,
        stats=[('X033.BIN', 0xDA4), ('X031.BIN', 0xD74), ('X046.BIN', 0x331C)],
        start=[('X033.BIN', 0x1D80), ('X031.BIN', 0x1D50), ('X046.BIN', 0x42F8)], promo=[],
        sprites={'P': [('X007.BIN', 0x7778, 52, 20)], 'F': [('X022.BIN', 0x5170, 52, 20), ('X008.BIN', 0x6250, 52, 20)],
                 'W': [('X008.BIN', 0x6660, 52, 20)]},
        faces=('X022.BIN', 0x55BC), models=[('X014.BIN', 0xF5A8, 32)],
        face32='single', names='all', name_base=0x137, enemy_models=None, exclude=(), canon={}),
}
STATS_LEN, START_LEN, PROMO_LEN = 123, 32, 4


class Tables:
    """one disc's character tables, checked against the disc"""
    def __init__(self, disc, tag=None):
        tag = tag or next((t for t, c in TABLES.items() if c['battle'] in disc.files), None)
        if tag is None: raise SystemExit('not an SF3 scenario disc cast.py knows (no X1BTL101/201/301/P01)')
        self.disc, self.tag, self.c = disc, tag, TABLES[tag]
        self.tiers = self.c['tiers']
        for kind, size in (('stats', STATS_LEN), ('start', START_LEN), ('promo', PROMO_LEN)):
            first = None
            for name, off in self.c[kind]:
                rows = self.rows(name, off, size)
                if not rows or any(not 0 <= r[0] < 60 for r in rows):
                    raise SystemExit(f'{tag} {name}: no {kind} table at {off:#x} (another disc version?)')
                if first is None: first = rows
                elif rows != first: raise SystemExit(f'{tag} {name}: its {kind} table differs from {self.c[kind][0][0]}\'s')
        self.sprite = {}                               # kind -> [(file, fmt, {character: row offset})]
        for kind, tabs in self.c['sprites'].items():
            self.sprite[kind] = []
            for name, off, fmt, n in tabs:
                d = disc.read(name); rows = {}
                for k in range(n):
                    at = off + fmt * k
                    if fmt == 28:
                        c, f = struct.unpack_from('>HH', d, at)
                        if c == 0xFFFF: break
                    else:
                        c, f = k, struct.unpack_from('>I', d, at)[0]
                    if not disc.by_index.get(f, '').startswith('CB'):
                        raise SystemExit(f'{tag} {name}: sprite row {k} at {at:#x} names no sprite file')
                    rows[c] = at
                self.sprite[kind].append((name, fmt, rows))

    def rows(self, name, off, size):
        """[bytes] of a table ended by 0xFF in its first byte"""
        d, out = self.disc.read(name), []
        while off + size <= len(d) and d[off] != 0xFF:
            out.append(bytes(d[off:off + size])); off += size
        return out if off < len(d) and d[off] == 0xFF else None

    def table_room(self, name, off, size):
        """bytes from the table's start through its 0xFF and the zeros after it (S3 keeps room for one more row)"""
        d = self.disc.read(name); end = off
        while d[end] != 0xFF: end += size
        end += 1
        while end < len(d) and d[end] == 0 and end - off < 0x10000: end += 1
        return end - off

    def stats(self, c):
        return [r for r in self.rows(*self.c['stats'][0], STATS_LEN) if r[0] == c]

    def start(self, c):
        return next((r for r in self.rows(*self.c['start'][0], START_LEN) if r[0] == c), None)

    def promo(self, c):
        return [r for r in self.rows(*self.c['promo'][0], PROMO_LEN) if r[0] == c] if self.c['promo'] else []

    def cast(self):
        """the characters with a starting row and stats rows: the slots of this disc's story (S1's Medion, 20, has
        a starting row and no stats row)"""
        have = {r[0] for r in self.rows(*self.c['stats'][0], STATS_LEN)}
        return [r[0] for r in self.rows(*self.c['start'][0], START_LEN) if r[0] not in self.c['exclude'] and r[0] in have]

    def canon(self, c):
        """S3's id for a character of this disc (S2's Julian is 31 there, 7 in S3)"""
        return self.c['canon'].get(c, c)

    def kinds(self, c):
        """the sprite kinds this disc has rows for: P battle map, F field, W walking"""
        return {k for k, tabs in self.sprite.items() if any(c in rows for _, _, rows in tabs)}

    def can_take(self, p, s):
        """character s brings every kind of sprite slot p shows (a walking row can come from a field row)"""
        have = self.kinds(s)
        return all(k in have or k == 'W' and 'F' in have for k in self.kinds(p))

    def row_sets(self, name, fmt, at):
        """[(sprite file, byte offset, size)] x 6 of the row at `at` (tier 0-2 x variant 0/1)"""
        d = self.disc.read(name)
        if fmt == 28:
            f = self.disc.by_index[rd16(d, at + 2)]
            return [(f, rd16(d, at + 4 + 4 * k) * 0x800, rd16(d, at + 6 + 4 * k) * 16) for k in range(6)]
        f = self.disc.by_index[struct.unpack_from('>I', d, at)[0]]
        return [(f, *struct.unpack_from('>II', d, at + 4 + 8 * k)) for k in range(6)]

    def face64(self, c, t):
        """[(file, slot)] of character c's status portrait of tier t (the force's file and FACE64D)"""
        if t >= self.tiers: return []
        out = [(f'FACE64{"ABC"[c // 20]}.DAT', 3 + self.tiers * (c % 20) + t), ('FACE64D.DAT', 3 + self.tiers * c + t)]
        return [(f, k) for f, k in out if f in self.disc.files and (k + 1) * SLOT64 <= self.disc.files[f]['size']]


def set_ids_at(mod, t, name, sets, new_id, why):
    """the sets at these byte offsets of a sprite file register under their first entry's id: make that id new_id
    (in every entry carrying it). Empty slots (S1's third tier, 0x1C bytes) are skipped"""
    d = t.disc.read(name); n, olds = 0, set()
    for o in sets:
        owner = rd16(d, o)
        if owner == 0xFFFF: continue
        olds.add(owner)
        for k in range(16):
            sid = rd16(d, o + 0x18 * k)
            if sid == 0xFFFF: break
            if sid == owner: mod.put(name, o + 0x18 * k, struct.pack('>H', new_id)); n += 1
    mod.rep.append(f'{name}: {n} set entries {sorted(olds)} -> {new_id} ({why})')


def class_at(t, c, k):
    """character c's class of promotion tier k (their own line, from the stats rows), else their nearest tier's"""
    line = sorted({r[1] for r in t.stats(c)})
    for d in (0, 1, -1, 2, -2):
        hit = [x for x in line if tier_of(x) == k + d]
        if hit: return hit[0]
    return line[0]


def start_row(t, p, s):
    """slot p's starting row for character s (the owner, 27 Oct 2026): the slot's level and promotion tier, s's own
    class line at that tier, sex, equipment, items and weapon skills (s's kit fits s's weapons)"""
    rp, rs = t.start(p), t.start(s) or t.start(p)
    return bytes([p, class_at(t, s, tier_of(rp[1])), rp[2]]) + rs[3:]


def rebuild_table(t, mod, kind, size, new_of, leaving, own=None):
    """every copy of a table: placed characters' rows renumbered to their slots (starting rows rebuilt by
    start_row), leavers' rows taken out, the rest kept; own: {kept slot: [rows]} written where the slot's rows
    were (its character may be placed elsewhere as well). The table keeps its room (0xFF after the last row,
    zeros after that; S3 has room for one more row). Stats rows that don't fit lose the rows nothing reads: a
    moved character's tiers below the tier its slot joins at (the class never goes below the joining one)"""
    own = own or {}
    inv = {s: p for p, s in new_of.items() if p not in own}
    joins = {p: tier_of(t.start(p)[1]) for p in new_of} if kind == 'stats' else {}
    for name, off in t.c[kind]:
        rows = t.rows(name, off, size)
        out, done = [], set()                 # (row, dead): dead = a tier below the slot's joining tier
        for r in rows:
            c = r[0]
            if c in own and c not in done:
                out += [(x, False) for x in own[c]]; done.add(c)
            if c in inv and kind == 'start': out.append((start_row(t, inv[c], c) if inv[c] != c else r, False))
            elif c in inv:
                out.append((bytes([inv[c]]) + r[1:], kind == 'stats' and inv[c] != c and tier_of(r[1]) < joins[inv[c]]))
            elif c not in leaving and c not in own: out.append((r, False))
        room = t.table_room(name, off, size)
        if (len(out) * size + 1 > room) and any(dead for _, dead in out):
            mod.rep.append(f'{name}: {kind} rows below their slot\'s joining tier left out, for room: '
                           + ', '.join(f'{r[0]}/{r[1]:#04x}' for r, dead in out if dead))
            out = [x for x in out if not x[1]]
        data = b''.join(r for r, _ in out) + b'\xFF'
        if len(data) > room: raise SystemExit(f'{name}: {kind} rows don\'t fit ({len(data)} > {room} bytes)')
        mod.put(name, off, data + bytes(room - len(data)))


def char_sets(disc, t):
    """{(character, kind, tier, variant): (file, set bytes)} of every character's own sets: kind 'P' battle map,
    'F' field, 'W' the walking sets; variant 0 small, 1 full (the first table of each kind)"""
    out = {}
    for kind, tabs in t.sprite.items():
        name, fmt, rows = tabs[0]
        for c, at in rows.items():
            for k, (f, o, size) in enumerate(t.row_sets(name, fmt, at)):
                st = disc.read(f)[o:o + size]
                if len(st) >= 0x30 and rd16(st, 0) != 0xFFFF: out[(c, kind, k // 2, k % 2)] = (f, st)
    return out


def frame_owners(sets):
    """frame pixels -> [(character, kind, tier, variant)] for every frame of every character's own sets"""
    import chpset
    out = collections.defaultdict(list)
    for key, (_, st) in sets.items():
        for e in chpset.entries(st):
            for f in set(chpset.offsets(st, e['ft'])):
                try: out[tuple(chpset.decode(st, f)[0])].append(key)
                except Exception: pass
    return out


def sheets_of(disc):
    """every sprite sheet scenes and battles load (X*.CHR)"""
    return sorted(n for n in disc.files if n.startswith('X') and n.endswith('.CHR'))


def sheet_chars(disc, t, sets=None, owners=None):
    """{sheet: [(sprite id, character, (kind, tier, variant) or None, frames matched, frames)]}: the sets on room,
    cutscene and battle sheets that show a playable character: under the character's own id (0-59: a room where
    the character stands, any pose), or under another id when most of its frames are the character's (a guest or
    enemy unit, a cutscene pose)"""
    import chpset
    sets = sets or char_sets(disc, t)
    owners = owners or frame_owners(sets)
    nframes = {k: len(chpset.offsets(st, chpset.entries(st)[0]['ft'])) for k, (_, st) in sets.items()}
    out = {}
    for n in sheets_of(disc):
        d = disc.read(n); found = []
        try: es = chpset.entries(d)
        except Exception: continue
        for e in es:
            fr = []
            for f in set(chpset.offsets(d, e['ft'])):
                try: fr.append(tuple(chpset.decode(d, f)[0]))
                except Exception: pass
            keys = collections.Counter(k for f in fr for k in set(owners.get(f, ())))
            chars = collections.Counter()
            for (c, *_), v in keys.items(): chars[c] = max(chars[c], v)
            c, hits = chars.most_common(1)[0] if chars else (None, 0)
            if e['id'] < 60: c = e['id']
            elif not (c is not None and (2 * hits >= len(fr) and hits >= 3 or 3 * hits >= len(fr) and hits >= 8)):
                continue                        # (a cutscene pose set: Julian's 0xCF in XJASN02 has 12 of 36)
            # the set matching most frames; of equals, the one nearest the sheet set's frame count (a 12-frame
            # room set is the small set, not the full one whose first 12 frames it also matches)
            best = max((k for k in keys if k[0] == c),
                       key=lambda k: (keys[k], -abs(nframes.get(k, 0) - len(fr)), k[2] == 0), default=None)
            found.append((e['id'], c, best[1:] if best else None, keys.get(best, 0), len(fr)))
        if found: out[n] = found
    return out


def sheet_sets(disc, t, moves, mod, extra=None, new_sets=None):
    """for each sheet set showing character P whose slot gets S: S's set of the same kind, tier and variant (the
    best-matching one; for a pose none of P's sets has, S's full field set of P's tier when P joins), padded to
    the old set's animation and frame counts and written into the bytes the old set used (s3_enemies.
    overwrite_sets: sheets keep their size; with fewer poses where the set doesn't fit). A sheet the enemy
    randomizer rebuilt (mod.whole) is patched as rebuilt. new_sets: {(S, kind, tier, variant): (file, set
    bytes)} for an S that is no disc character (a pack, packart.py)."""
    from s3_enemies import padded, overwrite_sets         # (puts tools/monsters on the path)
    import chpset, sets as spritesets
    allsets = char_sets(disc, t)
    found = sheet_chars(disc, t, allsets)
    allsets.update(new_sets or {})
    for n, tg in (extra or {}).items():               # the enemy versions' map sprites (enemy_version_art)
        rows = found.setdefault(n, [])
        for sid, (c, kind, tr, var) in tg.items():
            rows[:] = [r for r in rows if r[0] != sid] + [(sid, c, (kind, tr, var), 0, 0)]
    start_tier = {r[0]: tier_of(r[1]) for r in t.rows(*t.c['start'][0], START_LEN)}
    for n, rows in found.items():
        want = {}
        for sid, c, key, hits, nfr in rows:
            if c not in moves: continue
            s = moves[c]
            kind, tr, var = key if key else ('F', start_tier.get(c, 0), 1)
            src = allsets.get((s, kind, tr, var)) or allsets.get((s, 'F', tr, var)) or allsets.get((s, 'F', tr, 1)) \
                or allsets.get((s, 'P', min(tr, t.tiers - 1), var)) or allsets.get((s, 'P', 0, var))
            if not src: mod.rep.append(f'WARNING {n} {sid:#x}: no set of {s} for {kind} tier {tr}'); continue
            want[sid] = (s, src[1])
        if not want: continue
        base = mod.whole.get(n) or (bytes(mod.new[n]) if n in mod.new else disc.read(n))
        es = {e['id']: e for e in chpset.entries(base)}
        want = {k: v for k, v in want.items() if k in es}   # (a sheet the enemy randomizer rebuilt may not have it)
        rep = {}
        for sid, (s, st) in want.items():
            new = spritesets.cut(st)
            old = spritesets.cut(base, sid)
            rep[sid] = padded(new, len(old['scripts']), len(old['frame_of']))
        data, failed = overwrite_sets(base, rep)
        if n in mod.whole: mod.whole[n] = data
        else: mod.put(n, 0, data)
        mod.rep.append(f'{n}: ' + ', '.join(f'{sid:#x} <- {want[sid][0]}' for sid in sorted(want) if sid not in failed)
                       + (f'; no room for {[hex(x) for x in sorted(failed)]}' if failed else ''))


def tier_of(cls): return 2 if cls > 71 else 1 if cls > 31 else 0


SET_CLASS = 0x0607800C          # X033 export 1 (X033 loaded at 0x06078000; other modules there answer other calls)
X014_RAM, X007_RAM = 0x06088000, 0x06054500
HUD_SETS = 0x0605CCE0           # S3 X007: 192 x {u16 sector, u16 size / 16} of ENEMY.CHP, the HUD figures by sprite index
MONSTER_NAMES = 0x648           # S3: monster m's name is string 0x648 + m of every dialogue bank


def enemy_versions(disc, t):
    """{monster: (character, tier)}: the monsters that are a playable character met as an enemy or guest unit
    (S3: the White Dragon 0x70 is 47, Edmund 0x80 is 42, Marky 0x9C is 56, Produn 0xA7 is 50). X014's model
    function (0x06098AC8) gives them the character's own combat model through four cmp/eq literal pairs {0x2000
    | monster, character * 16 + tier * 4} (at 0x06098B6A); their sprite, HUD figure, portrait (FACE64M), dialogue
    face (180 + portrait) and name are the monster's own copies of the character's. Other discs: not mapped yet"""
    if not t.c['enemy_models']: return {}
    x = disc.read('X014.BIN'); o = t.c['enemy_models'] - X014_RAM
    out = {}
    for k in range(4):
        a, b = struct.unpack_from('>HH', x, o + 4 * k)
        if a & 0xFF00 != 0x2000 or not b < 0x2000 or (b >> 4) >= 60:
            raise SystemExit(f'X014: no enemy -> character model pairs at {t.c["enemy_models"]:#x}')
        out[a & 0xFF] = (b >> 4, (b >> 2) & 3)
    return out


def enemy_version_art(disc, t, moves, mod, new_sets=None):
    """each enemy version of a slot's character becomes the newcomer's: status portrait (FACE64M slot k), its
    dialogue face (X022 face 180 + k), HUD figure (ENEMY.CHP, written into the old figure's bytes), map sprite on
    its battles' sheets (sheet_sets) and name (rename). A newcomer from a pack (new_sets, as sheet_sets takes
    them) brings no portrait yet: the enemy version keeps its own. -> ({sheet: {sprite id: (character, kind,
    tier, var)}}, {monster: newcomer})"""
    ev = enemy_versions(disc, t)
    if not any(p in moves for p, _ in ev.values()): return {}, {}
    import scenario, s3_enemies
    from s3_enemies import padded, overwrite_sets
    import sets as spritesets
    game = scenario.Game(disc); mons = s3_enemies.Monsters(game)
    allsets = char_sets(disc, t)
    allsets.update(new_sets or {})
    fname, fbase = t.c['faces']
    x022, d64, x007 = disc.read(fname), disc.read('FACE64D.DAT'), disc.read('X007.BIN')
    sheet_targets, names = collections.defaultdict(dict), {}
    for m, (p, tr) in ev.items():
        if p not in moves: continue
        s = moves[p]
        k = mons.portrait.get(m)
        if k is not None and not isinstance(s, str):
            mod.put('FACE64M.DAT', k * SLOT64, d64[(3 + 3 * s + tr) * SLOT64:][:SLOT64])
            mod.put(fname, fbase + 12 * (s3_enemies.NPC_FACE_BASE + k), x022[fbase + 12 * (s + 60 * tr):][:12])
        idx, sid = mons.idx(m), mons.sprite(m)
        sec, size = struct.unpack_from('>HH', x007, HUD_SETS - X007_RAM + 4 * idx)
        ene = mod.whole.get('ENEMY.CHP') or (bytes(mod.new['ENEMY.CHP']) if 'ENEMY.CHP' in mod.new else disc.read('ENEMY.CHP'))
        region = ene[sec * 0x800:sec * 0x800 + size * 16]
        old = spritesets.cut(region, sid)
        src = allsets.get((s, 'P', tr, 1)) or allsets.get((s, 'P', min(tr, t.tiers - 1), 1))
        if src is None: mod.rep.append(f'WARNING {mons.name(m)}: no battle figure of {s} for tier {tr}'); continue
        new = padded(spritesets.cut(src[1]), len(old['scripts']), len(old['frame_of']))
        data, failed = overwrite_sets(region, {sid: new})
        if failed: mod.rep.append(f'WARNING ENEMY.CHP: no room for {s}\'s HUD figure in {mons.name(m)}\'s')
        else: mod.put('ENEMY.CHP', sec * 0x800, data)
        for b in mons.where[m]:
            for r in game.rows_of(f'X1BTL{b}.BIN'):
                if r['chr']: sheet_targets[r['chr']][sid] = (p, 'P', tr, 0)
        names[m] = s
        mod.rep.append(f'{mons.name(m)} ({m:#x}, battles {", ".join(mons.where[m])}): plays {s}, as {p} did')
    return sheet_targets, names


def rename(disc, t, mod, chars, monsters):
    """names: the strings a new game copies into the records (string name_base + P <- name_base + S of the same
    bank, or the text S for a pack's newcomer; S3 and the PD: X5DREAM, the bank a new game names them from; S1 and
    S2: every bank) and, in every
    dialogue bank, the names of the enemy versions (0x648 + m <- the bank's own name_base + S). Banks are rebuilt
    whole (x5lib.encode) and read back"""
    import x5lib
    at = t.c['name_base']
    banks = sorted(n for n in disc.files if n.startswith('X5') and n.endswith('.BIN'))
    edits = collections.defaultdict(dict)
    for bank in (banks if t.c['names'] == 'all' else t.c['names']):
        for p, s in chars.items(): edits[bank][at + p] = s
    if monsters:
        for bank in banks:
            for m, s in monsters.items(): edits[bank][MONSTER_NAMES + m] = s
    n = 0
    for bank, e in edits.items():
        try: xb = x5lib.X5(mod.whole.get(bank) or disc.read(bank), bank)   # on top of an earlier call's names
        except Exception: continue
        e = {i: s for i, s in e.items() if i < len(xb.strings) and (isinstance(s, str) or at + s < len(xb.strings))}
        if not e: continue
        strings = list(xb.strings)
        for i, s in e.items(): strings[i] = x5lib.text_to_codes(s) if isinstance(s, str) else xb.strings[at + s]
        if strings == xb.strings: continue
        data = x5lib.encode(strings, xb.font_base, xb.font_kanji)
        if x5lib.X5(data, bank).strings != strings: raise SystemExit(f'{bank}: re-encoded bank does not read back')
        mod.whole[bank] = data; n += 1
    mod.rep.append(f'names: {n} banks rebuilt (records: ' + ', '.join(f'{p} <- {s}' for p, s in chars.items())
                   + (f'; enemy versions: {", ".join(f"{m:#x} <- {s}" for m, s in monsters.items())}' if monsters else '') + ')')


def set_class_sites(disc, t):
    """[(scene file, pc, character, class)] of scene calls set_class(character, class) whose class is a `mov
    #imm` and (character, class) has a stats row (that tells them from the calls other modules at 0x06078000
    take: shops, HQ)"""
    import scenario
    game = scenario.Game(disc)
    valid = {(r[0], r[1]) for r in t.rows(*t.c['stats'][0], STATS_LEN)}
    out = []
    for x1 in game.scene_files():
        for c in scenario.call_sites(game.read(x1), game.c['x1'], x1):
            r4, r5 = c['regs'].get('r4'), c['regs'].get('r5')
            if c['target'] == SET_CLASS and (r4, r5) in valid and 'r5' in c['imm']:
                out.append((x1, c['imm']['r5'] - game.c['x1'], r4, r5))
    return out


def set_class_literals(disc, t, moves, mod, lines=None):
    """the literals of set_class_sites for slots whose character moved (moves {slot: character}: their class of
    that tier) or whose newcomer brings a class line (lines {slot: {tier: class}}: its class of that tier, else
    the nearest tier's)"""
    lines = lines or {}
    for x1, off, c, cls in set_class_sites(disc, t):
        if c in lines:
            k = tier_of(cls)
            new = lines[c][min(lines[c], key=lambda x: (abs(x - k), -x))]
        elif c in moves: new = class_at(t, moves[c], tier_of(cls))
        else: continue
        if not 0 <= new < 0x80: raise SystemExit(f'{x1}: class {new:#x} doesn\'t fit a mov #imm')
        d = disc.read(x1)
        if d[off] & 0xF0 != 0xE0 or d[off + 1] != cls: raise SystemExit(f'{x1} {off:#x}: not mov #{cls:#x}')
        mod.put(x1, off + 1, bytes([new]))
        who = 'the newcomer' if c in lines else moves[c]
        mod.rep.append(f'{x1}: set_class({c}, {cls:#x}) -> {new:#x} ({who}\'s class of tier {tier_of(cls)})')


def move_sprites(disc, t, moves, mod):
    """every sprite table: P's row takes S's file and sets (a walking row S lacks: S's row of the same format among
    the field rows), and those sets register under P"""
    for kind, tabs in t.sprite.items():
        for name, fmt, rows in tabs:
            d = disc.read(name)
            for p, s in moves:
                if p not in rows: continue
                src = None
                if s in rows: src = (name, rows[s])
                elif kind == 'W':                     # a newcomer who never led: their field row
                    src = next(((n2, r2[s]) for n2, f2, r2 in t.sprite['F'] if f2 == fmt and s in r2), None)
                if src is None: raise SystemExit(f'{name}: character {s} has no {kind} row for slot {p} (can_take)')
                row = disc.read(src[0])[src[1]:src[1] + fmt]
                mod.put(name, rows[p] + (2 if fmt == 28 else 0), row[2:] if fmt == 28 else row)
                sets = t.row_sets(src[0], fmt, src[1])
                set_ids_at(mod, t, sets[0][0], sorted({o for _, o, size in sets if size >= 0x30}), p, f'{name} {kind} row {p}')


def move_portraits(disc, t, moves, mod):
    """status portraits (FACE64), menu faces (FACE32)"""
    for p, s in moves:
        for k in range(t.tiers):
            src = dict(t.face64(s, k)); dst = dict(t.face64(p, k))
            for f, slot in dst.items():
                sf = f if f in src else next(iter(src), None)
                if sf is None: continue
                mod.put(f, slot * SLOT64, disc.read(sf)[src[sf] * SLOT64:][:SLOT64])
    if t.c['face32'] == 'force':
        move_face32(mod, disc, moves)
    else:                                              # S1: FACE32.DAT, one face a character (entry c)
        d = disc.read('FACE32.DAT')
        for p, s in moves:
            a, b = struct.unpack_from('>i', d, 4 * p)[0], struct.unpack_from('>i', d, 4 * s)[0]
            if a > 0 and b > 0: mod.put('FACE32.DAT', 4 * p, struct.pack('>i', b))


def place(disc, t, new_of, names=True, mod=None, sheets=True, keep=(), extra_names=None, own=None):
    """slot P gets this disc's character S for each P: S of new_of -> the Mod. keep: slots that hold a newcomer
    from a pack (P: P in new_of; packart.py gives it its art), whose own character may also go to another slot;
    extra_names: {slot: name text} for them; own: {kept slot: {'stats': [rows], 'start': [row], 'promo': [rows]}},
    the newcomer's rows (roster.py), character byte the slot's. A kept slot without them keeps its own rows (a
    copy, when its character plays elsewhere too)"""
    mod = mod or Mod(disc)
    cast = set(t.cast())
    for p, s in new_of.items():
        if p not in cast: raise SystemExit(f'slot {p}: not a character of this disc\'s story (no starting row)')
        if s not in cast: raise SystemExit(f'character {s}: no starting row on this disc')
        if not t.can_take(p, s): raise SystemExit(f'character {s} lacks sprites slot {p} shows ({sorted(t.kinds(p))})')
    if any(new_of[p] != p for p in keep): raise SystemExit('a kept slot maps to itself')
    if set(own or {}) - set(keep): raise SystemExit('rows of their own for slots that aren\'t kept')
    placed = [s for p, s in new_of.items() if p not in keep]
    if len(set(placed)) != len(placed): raise SystemExit('a character can go to one slot only')
    moves = [(p, s) for p, s in sorted(new_of.items()) if p != s]
    for p, s in moves:
        if s not in new_of: raise SystemExit(f'character {s} moves to slot {p}, so slot {s} needs someone too')
    leaving = {p for p in new_of if p not in new_of.values()}

    # gameplay rows, every copy; a kept slot's: the newcomer's, else the slot's own
    own = {p: dict({'stats': t.stats(p), 'start': [t.start(p)], 'promo': t.promo(p)}, **(own or {}).get(p, {}))
           for p in keep}
    for p, rows in own.items():
        for kind in ('stats', 'start', 'promo'):
            if any(r[0] != p for r in rows[kind]): raise SystemExit(f'slot {p}: {kind} rows of another character')
    rebuild_table(t, mod, 'stats', STATS_LEN, new_of, leaving, {p: r['stats'] for p, r in own.items()})
    rebuild_table(t, mod, 'start', START_LEN, new_of, leaving, {p: r['start'] for p, r in own.items()})
    rebuild_table(t, mod, 'promo', PROMO_LEN, new_of, leaving, {p: r['promo'] for p, r in own.items()})
    mod.rep.append('stats, starting and promotion rows: ' + ', '.join(f'{p} <- {s}' for p, s in moves)
                   + (f'; leaving: {sorted(leaving)}' if leaving else '')
                   + (f'; kept for packs: {sorted(keep)}' if keep else ''))

    # dialogue faces and models
    fname, fbase = t.c['faces']
    x = disc.read(fname)
    for p, s in moves:
        for k in range(t.tiers):
            mod.put(fname, fbase + 12 * (p + 60 * k), x[fbase + 12 * (s + 60 * k):][:12])
        for name, base, size in t.c['models']:
            mod.put(name, base + size * p, disc.read(name)[base + size * s:][:size])

    move_sprites(disc, t, moves, mod)
    move_portraits(disc, t, moves, mod)

    # story promotions: set_class(slot, class) with literal arguments (X033 export 1 through 0x0607800C; S3:
    # X1BTLAHL promotes Gracia to 0x58 and Julian to 0x20, 0x48) give the newcomer their class of that tier
    lines = {p: {tier_of(r[1]): r[1] for r in rows['stats']} for p, rows in own.items()}
    set_class_literals(disc, t, dict(moves), mod, {p: ln for p, ln in lines.items() if set(ln.values()) != {r[1] for r in t.stats(p)}})

    # the slot's enemy and guest versions, and its own art on room, cutscene and battle sheets
    targets, monster_names = enemy_version_art(disc, t, dict(moves), mod) if moves else ({}, {})
    if sheets and moves:
        sheet_sets(disc, t, dict(moves), mod, targets)

    # names: the records' and the enemy versions'
    if names and (moves or extra_names):
        rename(disc, t, mod, {**dict(moves), **(extra_names or {})}, monster_names)
    return mod
