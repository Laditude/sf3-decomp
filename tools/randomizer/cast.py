"""The playable cast for the randomizer v1 (docs/RANDOMIZER.md "v1"): where a character lives on each disc, and
placing characters into the slots of others, so that the newcomer plays the old character's part everywhere the
game names that character by its id (joins, scenes, battles, menus, names).

    tables = Tables(disc)                  # the disc's character tables (S3 for now; S1, S2 and the PD to come)
    mod = place(disc, tables, {7: 40, 40: 31, 31: 7})   # slot P gets the character S of this disc: Kate leads

A placement is injective: each character goes to one slot at most. A character whose slot goes to someone else
and who goes nowhere leaves the game: their gameplay rows are taken out of the tables (X033's new-game routine
runs every starting row, so a row can't just be renumbered to an unused id), and their art stays on the disc
unused. What moves with a character (P = the slot, S = the character, t = promotion tier), every copy of a
table included:

  stats rows (123 bytes {character, class, curves, spells, specials, movement ...}): X033, X031 (the in-combat
      level-up module, X033's code relinked), X046 (the combat-scene test driver); looked up by (character,
      class), so the character byte is rewritten and the order doesn't matter;
  starting rows (32 bytes {character, class, level, sex, weapon, accessory, 4 items, 4 weapon skills}): X033 and
      X031; X033's new-game routine runs them all;
  second-promotion rows ({character, from, to, 0}): X024 (the church), X018 (debug), X023 and X027 (dead code);
  dialogue faces (X022's face table, 300 x {file, offset, size}): faces P + 60 t take S's entries;
  combat and equip-screen models (X014, X044: 12-byte rows {X8PC file, stride, mask});
  battle-map sprites (X007) and field sprites (X022): 28-byte rows {u16 character, u16 file, 6 x {sector,
      size / 16}}, P's row takes S's file and sectors; the sets there register under the id of their first
      entry, which becomes P (s3_swap.set_ids);
  the leaders' walking sprites (X008's scene-start rows for 0, 7 and 20, the same layout, CBW files: the CBF
      sets with full sets of 66 frames, six directions, where the others have 44): P's row takes S's CBW row,
      or S's field row when S is no leader (the engine draws sets of either size);
  status portraits (FACE64), menu faces (FACE32, re-coloured when another force's file has none) and names
      (X5DREAM strings 0x13A + c, copied into the records at a new game): as s3_swap.

Jane (59) has no stats, starting or model row on S3 (only the PD carries them), so on S3 she is neither a slot nor
a character to place.
"""
import struct, collections
import s3_swap
from s3_swap import Disc, Mod, rd16, set_ids, move_face32, SLOT64

TABLES = {
    'S3': dict(
        stats=[('X033.BIN', 0x1030), ('X031.BIN', 0xFF4), ('X046.BIN', 0x34D0)],
        start=[('X033.BIN', 0x54E6), ('X031.BIN', 0x54AA)],
        promo=[('X024.BIN', 0x21F4), ('X018.BIN', 0x1F00), ('X023.BIN', 0x5834), ('X027.BIN', 0x4DB0)],
        battle_rows=('X007.BIN', 0x8150), field_rows=('X022.BIN', 0x5EE0), walk_rows=('X008.BIN', 0x6BF4),
        faces=('X022.BIN', 0x65B0), models=[('X014.BIN', 0x12A00), ('X044.BIN', 0x6304)],
        names=[('X5DREAM.BIN', 0x13A)], enemy_models=0x06098B6A, battle='X1BTL301.BIN'),
}
STATS_LEN, START_LEN, PROMO_LEN = 123, 32, 4
WALK_ROWS = 3                                    # X008: Synbios, Medion, Julian, then 0xFFFF


class Tables:
    """one disc's character tables, checked against the disc"""
    def __init__(self, disc, tag=None):
        tag = tag or next((t for t, c in TABLES.items() if c['battle'] in disc.files), None)
        if tag is None: raise SystemExit('cast.py knows S3 only so far (no X1BTL301.BIN on this disc)')
        self.disc, self.tag, self.c = disc, tag, TABLES[tag]
        for kind, size in (('stats', STATS_LEN), ('start', START_LEN), ('promo', PROMO_LEN)):
            first = None
            for name, off in self.c[kind]:
                rows = self.rows(name, off, size)
                if not rows or any(not 0 <= r[0] < 60 for r in rows):
                    raise SystemExit(f'{name}: no {kind} table at {off:#x} (another disc version?)')
                if first is None: first = rows
                elif rows != first: raise SystemExit(f'{name}: its {kind} table differs from {self.c[kind][0][0]}\'s')
        name, base = self.c['battle_rows']
        if [rd16(disc.read(name), base + 28 * c) for c in range(3)] != [0, 1, 2]:
            raise SystemExit(f'{name}: no sprite rows at {base:#x}')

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

    def cast(self):
        """the characters with a starting row: the slots of this disc's story"""
        return [r[0] for r in self.rows(*self.c['start'][0], START_LEN)]

    def walkers(self):
        name, base = self.c['walk_rows']
        d = self.disc.read(name)
        return {rd16(d, base + 28 * k): base + 28 * k for k in range(WALK_ROWS) if rd16(d, base + 28 * k) != 0xFFFF}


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


def rebuild_table(t, mod, kind, size, new_of, leaving):
    """every copy of a table: placed characters' rows renumbered to their slots (starting rows rebuilt by
    start_row), leavers' rows taken out, the rest kept; the table keeps its room (0xFF after the last row,
    zeros after that)"""
    for name, off in t.c[kind]:
        rows = t.rows(name, off, size)
        inv = {s: p for p, s in new_of.items()}
        out = []
        for r in rows:
            c = r[0]
            if c in inv and kind == 'start': out.append(start_row(t, inv[c], c) if inv[c] != c else r)
            elif c in inv: out.append(bytes([inv[c]]) + r[1:])
            elif c not in leaving: out.append(r)
        room = t.table_room(name, off, size)
        data = b''.join(out) + b'\xFF'
        if len(data) > room: raise SystemExit(f'{name}: {kind} rows don\'t fit ({len(data)} > {room} bytes)')
        mod.put(name, off, data + bytes(room - len(data)))


def char_sets(disc, t):
    """{(character, kind, tier, variant): (file, set bytes)} of every character's own sets: kind 'P' battle map
    (X007 rows), 'F' field (X022 rows), 'W' the leaders' walking sets (X008 rows); variant 0 small, 1 full"""
    out = {}
    for kind, (name, base) in (('P', t.c['battle_rows']), ('F', t.c['field_rows'])):
        d = disc.read(name)
        for c in range(60):
            if rd16(d, base + 28 * c) != c: continue
            f = disc.by_index.get(rd16(d, base + 28 * c + 2))
            if not f: continue
            fd = disc.read(f)
            for k in range(6):
                sec, size = rd16(d, base + 28 * c + 4 + 4 * k), rd16(d, base + 28 * c + 6 + 4 * k)
                out[(c, kind, k // 2, k % 2)] = (f, fd[sec * 0x800:sec * 0x800 + size * 16])
    wname, _ = t.c['walk_rows']
    wd = disc.read(wname)
    for c, at in t.walkers().items():
        f = disc.by_index[rd16(wd, at + 2)]; fd = disc.read(f)
        for k in range(6):
            sec, size = rd16(wd, at + 4 + 4 * k), rd16(wd, at + 6 + 4 * k)
            out[(c, 'W', k // 2, k % 2)] = (f, fd[sec * 0x800:sec * 0x800 + size * 16])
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
    out = {}
    for n in sheets_of(disc):
        d = disc.read(n); found = []
        for e in chpset.entries(d):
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
            best = max((k for k in keys if k[0] == c), key=lambda k: (keys[k], k[2] == 0, k[3]), default=None)
            found.append((e['id'], c, best[1:] if best else None, keys.get(best, 0), len(fr)))
        if found: out[n] = found
    return out


def sheet_sets(disc, t, moves, mod, extra=None):
    """for each sheet set showing character P whose slot gets S: S's set of the same kind, tier and variant (the
    best-matching one; for a pose none of P's sets has, S's full field set of P's tier when P joins), padded to
    the old set's animation and frame counts and written into the bytes the old set used (s3_enemies.
    overwrite_sets: sheets keep their size; with fewer poses where the set doesn't fit). A sheet the enemy
    randomizer rebuilt (mod.whole) is patched as rebuilt."""
    from s3_enemies import padded, overwrite_sets         # (puts tools/monsters on the path)
    import chpset, sets as spritesets
    allsets = char_sets(disc, t)
    found = sheet_chars(disc, t, allsets)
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
            src = allsets.get((s, kind, tr, var)) or allsets.get((s, 'F', tr, var)) or allsets.get((s, 'F', tr, 1))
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
HUD_SETS = 0x0605CCE0           # X007: 192 x {u16 sector, u16 size / 16} of ENEMY.CHP, the HUD figures by sprite index
MONSTER_NAMES = 0x648           # S3: monster m's name is string 0x648 + m of every dialogue bank
NAME_STRINGS = 0x13A            # S3: character c's name, string 0x13A + c


def enemy_versions(disc, t):
    """{monster: (character, tier)}: the monsters that are a playable character met as an enemy or guest unit
    (S3: the White Dragon 0x70 is 47, Edmund 0x80 is 42, Marky 0x9C is 56, Produn 0xA7 is 50). X014's model
    function (0x06098AC8) gives them the character's own combat model through four cmp/eq literal pairs {0x2000
    | monster, character * 16 + tier * 4} (at 0x06098B6A); their sprite, HUD figure, portrait (FACE64M), dialogue
    face (180 + portrait) and name are the monster's own copies of the character's"""
    x = disc.read('X014.BIN'); o = t.c['enemy_models'] - X014_RAM
    out = {}
    for k in range(4):
        a, b = struct.unpack_from('>HH', x, o + 4 * k)
        if a & 0xFF00 != 0x2000 or not b < 0x2000 or (b >> 4) >= 60:
            raise SystemExit(f'X014: no enemy -> character model pairs at {t.c["enemy_models"]:#x}')
        out[a & 0xFF] = (b >> 4, (b >> 2) & 3)
    return out


def enemy_version_art(disc, t, moves, mod):
    """each enemy version of a slot's character becomes the newcomer's: status portrait (FACE64M slot k), its
    dialogue face (X022 face 180 + k), HUD figure (ENEMY.CHP, written into the old figure's bytes), map sprite on
    its battles' sheets (sheet_sets) and name (rename). -> ({sheet: {sprite id: (character, kind, tier, var)}},
    {monster: newcomer})"""
    import scenario, s3_enemies
    from s3_enemies import padded, overwrite_sets
    import sets as spritesets
    game = scenario.Game(disc); mons = s3_enemies.Monsters(game)
    allsets = char_sets(disc, t)
    fname, fbase = t.c['faces']
    x022, d64, x007 = disc.read(fname), disc.read('FACE64D.DAT'), disc.read('X007.BIN')
    sheet_targets, names = collections.defaultdict(dict), {}
    for m, (p, tr) in enemy_versions(disc, t).items():
        if p not in moves: continue
        s = moves[p]
        k = mons.portrait.get(m)
        if k is not None:
            mod.put('FACE64M.DAT', k * SLOT64, d64[(3 + 3 * s + tr) * SLOT64:][:SLOT64])
            mod.put(fname, fbase + 12 * (s3_enemies.NPC_FACE_BASE + k), x022[fbase + 12 * (s + 60 * tr):][:12])
        idx, sid = mons.idx(m), mons.sprite(m)
        sec, size = struct.unpack_from('>HH', x007, HUD_SETS - X007_RAM + 4 * idx)
        ene = mod.whole.get('ENEMY.CHP') or (bytes(mod.new['ENEMY.CHP']) if 'ENEMY.CHP' in mod.new else disc.read('ENEMY.CHP'))
        region = ene[sec * 0x800:sec * 0x800 + size * 16]
        old = spritesets.cut(region, sid)
        new = padded(spritesets.cut(allsets[(s, 'P', tr, 1)][1]), len(old['scripts']), len(old['frame_of']))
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
    """names: the strings a new game copies into the records (t.c['names']: string 0x13A + P <- 0x13A + S of the
    same bank) and, in every dialogue bank, the names of the enemy versions (0x648 + m <- the bank's own 0x13A + S).
    Banks are rebuilt whole (x5lib.encode) and read back"""
    import x5lib
    edits = collections.defaultdict(dict)
    for bank, at in t.c['names']:
        for p, s in chars.items(): edits[bank][at + p] = s
    if monsters:
        for bank in sorted(n for n in disc.files if n.startswith('X5') and n.endswith('.BIN')):
            for m, s in monsters.items(): edits[bank][MONSTER_NAMES + m] = s
    n = 0
    for bank, e in edits.items():
        try: xb = x5lib.X5(disc.read(bank), bank)
        except Exception: continue
        if any(i >= len(xb.strings) or NAME_STRINGS + s >= len(xb.strings) for i, s in e.items()): continue
        strings = list(xb.strings)
        for i, s in e.items(): strings[i] = xb.strings[NAME_STRINGS + s]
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


def set_class_literals(disc, t, moves, mod):
    for x1, off, c, cls in set_class_sites(disc, t):
        if c not in moves: continue
        new = class_at(t, moves[c], tier_of(cls))
        if not 0 <= new < 0x80: raise SystemExit(f'{x1}: class {new:#x} doesn\'t fit a mov #imm')
        d = disc.read(x1)
        if d[off] & 0xF0 != 0xE0 or d[off + 1] != cls: raise SystemExit(f'{x1} {off:#x}: not mov #{cls:#x}')
        mod.put(x1, off + 1, bytes([new]))
        mod.rep.append(f'{x1}: set_class({c}, {cls:#x}) -> {new:#x} ({moves[c]}\'s class of tier {tier_of(cls)})')


def place(disc, t, new_of, names=True, mod=None, sheets=True):
    """slot P gets this disc's character S for each P: S of new_of -> the Mod"""
    mod = mod or Mod(disc)
    cast = set(t.cast())
    for p, s in new_of.items():
        if p not in cast: raise SystemExit(f'slot {p}: not a character of this disc\'s story (no starting row)')
        if s not in cast: raise SystemExit(f'character {s}: no starting row on this disc')
    if len(set(new_of.values())) != len(new_of): raise SystemExit('a character can go to one slot only')
    moves = [(p, s) for p, s in sorted(new_of.items()) if p != s]
    for p, s in moves:
        if s not in new_of: raise SystemExit(f'character {s} moves to slot {p}, so slot {s} needs someone too')
    leaving = {p for p in new_of if p not in new_of.values()}

    # gameplay rows, every copy
    rebuild_table(t, mod, 'stats', STATS_LEN, new_of, leaving)
    rebuild_table(t, mod, 'start', START_LEN, new_of, leaving)
    rebuild_table(t, mod, 'promo', PROMO_LEN, new_of, leaving)
    mod.rep.append('stats, starting and promotion rows: ' + ', '.join(f'{p} <- {s}' for p, s in moves)
                   + (f'; leaving: {sorted(leaving)}' if leaving else ''))

    # dialogue faces and models
    fname, fbase = t.c['faces']
    x = disc.read(fname)
    for p, s in moves:
        for k in range(3):
            mod.put(fname, fbase + 12 * (p + 60 * k), x[fbase + 12 * (s + 60 * k):][:12])
        for name, base in t.c['models']:
            mod.put(name, base + 12 * p, disc.read(name)[base + 12 * s:][:12])

    # sprites: battle map, field, and the leaders' walking sets
    rows = {}
    for key, kind in (('battle_rows', 'CBP'), ('field_rows', 'CBF')):
        name, base = t.c[key]
        d = disc.read(name)
        rows[key] = d
        for p, s in moves:
            row = d[base + 28 * s:][:28]
            if rd16(row, 0) != s or rd16(d, base + 28 * p) != p:
                raise SystemExit(f'{name}: sprite rows {s}/{p} are not where expected')
            mod.put(name, base + 28 * p + 2, row[2:])
            sets = disc.by_index.get(rd16(row, 2))
            if not sets or not sets.startswith(kind): raise SystemExit(f'{name} row {s}: file {rd16(row, 2):#x} is not a {kind} file')
            set_ids(mod, sets, sorted({rd16(row, 4 + 4 * k) for k in range(6)}), p, f'{name} row {p}')
    walk = t.walkers()
    wname, _ = t.c['walk_rows']
    wd = disc.read(wname)
    fname, fbase = t.c['field_rows']
    for p, s in moves:
        if p not in walk: continue
        src = wd[walk[s]:][:28] if s in walk else rows['field_rows'][fbase + 28 * s:][:28]
        mod.put(wname, walk[p] + 2, src[2:])
        sets = disc.by_index[rd16(src, 2)]
        set_ids(mod, sets, sorted({rd16(src, 4 + 4 * k) for k in range(6)}), p, f'{wname} walking row {p}')
        mod.rep.append(f'{wname}: leader {p} walks with {s}\'s {sets} sets')

    # status portraits (FACE64A/B/C: slot 3 + 3 (c % 20) + t of the force's file; FACE64D: 3 + 3 c + t)
    for p, s in moves:
        for k in range(3):
            src = disc.read(f'FACE64{"ABC"[s // 20]}.DAT')[(3 + 3 * (s % 20) + k) * SLOT64:][:SLOT64]
            dst = f'FACE64{"ABC"[p // 20]}.DAT'
            if len(src) == SLOT64 and (3 + 3 * (p % 20) + k + 1) * SLOT64 <= len(disc.read(dst)):
                mod.put(dst, (3 + 3 * (p % 20) + k) * SLOT64, src)
            src = disc.read('FACE64D.DAT')[(3 + 3 * s + k) * SLOT64:][:SLOT64]
            mod.put('FACE64D.DAT', (3 + 3 * p + k) * SLOT64, src)
    move_face32(mod, disc, moves)

    # story promotions: set_class(slot, class) with literal arguments (X033 export 1 through 0x0607800C; S3:
    # X1BTLAHL promotes Gracia to 0x58 and Julian to 0x20, 0x48) give the newcomer their class of that tier
    set_class_literals(disc, t, dict(moves), mod)

    # the slot's enemy and guest versions, and its own art on room, cutscene and battle sheets
    targets, monster_names = enemy_version_art(disc, t, dict(moves), mod) if moves else ({}, {})
    if sheets and moves:
        sheet_sets(disc, t, dict(moves), mod, targets)

    # names: the records' and the enemy versions'
    if names and moves:
        rename(disc, t, mod, dict(moves), monster_names)
    return mod
