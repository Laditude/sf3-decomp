"""The SF3 randomizer, v1 (docs/RANDOMIZER.md "v1"): characters, items and enemies replaced within pools you edit
as CSV files, written as a patched copy of your own disc (unmodded, or translated with any patch-wizard options).

    python -I randomize.py init DISC.cue OUT_DIR [--packs DIR [--roster ROSTER.csv [--class-map MAP.csv]]]
        writes the pool files for that disc into OUT_DIR: characters.csv, classes.csv, items.csv, enemies.csv
    python -I randomize.py make DISC.cue OUT_PREFIX [--seed N] [--mode random|class|scenario]
                                [--pools DIR] [--draw POOL,...] [--packs DIR] [--roster ROSTER.csv] [--class-map MAP.csv]
                                [--no-items] [--no-enemies] [--no-names]
        writes "OUT_PREFIX (Track 1).bin", "(Track 2).bin", OUT_PREFIX.cue and OUT_PREFIX_spoiler/ (what went
        where); the pool files from --pools (default: the init ones beside OUT_PREFIX, else the defaults)

Characters: every slot of the disc's story (a character with a starting row) gets a character drawn from the
enabled characters of the drawn pools (characters.csv `pool`; --draw, default all), each character once, and the
newcomer plays the slot's part everywhere (cast.py). Modes: random (anyone), class (the newcomer's base class is
in the same class pool as the slot's character's, classes.csv), scenario (the newcomer comes from the same
scenario). Classes and promotion paths don't change: a newcomer brings their own. A slot no draw can fill keeps
its character.

Characters from outside this disc (Shining the Holy Ark, SF1, SF2 ...) come as character packs
(docs/RANDOMIZER_PACKS.md): `init ... --packs DIR` lists each pack in characters.csv (key pack:<folder>, art the
folder; variants are looks of another character and aren't listed), `make ... --packs DIR` draws the packs that
are ready (models, and battle and field sets with set.json at every stage) like the disc's characters. A pack's
newcomer gets its rows from the owner's roster sheet (--roster, its CSV export; roster.py): its class line, stats,
spells, specials, types and kit, at the slot's level and tier (a pack the roster lacks keeps the slot's rows), and
the pack's name, combat models and map sprites (packart.py), written into the files of a disc character placed
nowhere; its portrait stays the slot's, and the slot's enemy versions play it too (portrait excepted). Its class
pool is its roster line's lowest class (none without the roster). --class-map gives a disc class for the sheet's
class names the disc lacks (a CSV: sheet, disc).
"""
import os, sys, csv, random, argparse, tempfile, shutil, collections, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
from s3_swap import Disc, Mod
import cast as castlib
import scenario

ORIGIN = 'Shining Force III'
CLASS_NAMES = {'S1': 0x19C, 'S2': 0x19F, 'S3': 0x19F, 'PD': 0x19F}   # class k's name: string base + k


def track1(cue):
    if cue.lower().endswith('.bin'): return cue
    d = os.path.dirname(os.path.abspath(cue))
    return os.path.join(d, next(ln.split('"')[1] for ln in open(cue, encoding='utf-8') if ln.startswith('FILE')))


def force(c):
    """the scenario a character comes from (their force): S3 holds Julian (7), Gracia (31) and Donhort (32)"""
    if c in (7, 31, 32): return 'S3'
    return 'S1' if c < 20 else 'S2' if c < 40 else 'PD' if c == 59 else 'S3'


def tier(cls): return 2 if cls > 71 else 1 if cls > 31 else 0


class Catalogue:
    """the disc's characters and classes as pool rows"""
    def __init__(self, disc):
        self.disc, self.t, self.game = disc, castlib.Tables(disc), scenario.Game(disc)

    def base_class(self, c):
        return min(r[1] for r in self.t.stats(c))

    def class_name(self, cls):
        return self.game.text(CLASS_NAMES[self.t.tag] + cls)

    def key(self, c):
        """a character's key in the pool files: S3's id (S2's Julian is 31 on its disc, SF3:7)"""
        return f'SF3:{self.t.canon(c)}'

    def disc_id(self, key):
        c = int(key.split(':')[1], 0)
        return next((d for d, k in self.t.c['canon'].items() if k == c), c)

    def name(self, c):
        return self.game.text(self.t.c['name_base'] + c)

    def characters(self):
        out = []
        for c in self.t.cast():
            b = self.base_class(c)
            out.append(dict(key=self.key(c), name=self.name(c), origin=ORIGIN, scenario=force(self.t.canon(c)),
                            cls=f'{b:#04x}', class_name=self.class_name(b), pool=ORIGIN, enabled='yes', art='disc',
                            notes=''))
        return out

    def classes(self):
        seen = sorted({r[1] for c in self.t.cast() for r in self.t.stats(c)})
        return [dict(cls=f'{k:#04x}', name=self.class_name(k), tier=tier(k),
                     pool=self.class_name(k) if tier(k) == 0 else '') for k in seen]


def pack_rows(packs):
    """characters.csv rows for the packs in PACKS (docs/RANDOMIZER_PACKS.md): key pack:<folder>, art the folder;
    variants are looks of another character, not drawn"""
    import importer
    rows = []
    for d in sorted(os.listdir(packs), key=str.lower):
        p = os.path.join(packs, d, 'character.json')
        if not os.path.isfile(p): continue
        try:
            mt = importer.load(p)['meta']
        except (ValueError, OSError):
            continue
        if mt.get('variant_of'): continue
        rows.append(dict(key=f'pack:{d}', name=mt['name'], origin=mt.get('pool', ''), scenario='', cls='',
                         class_name='', pool=mt.get('pool', ''), enabled='yes', art=d, notes=''))
    return rows


def pack_info(t, packs, row):
    """(folder, meta, sprite kinds) of a characters.csv pack row when it can be placed, else (None, None, why)"""
    import importer, packart
    folder = os.path.join(packs, row['art'])
    try:
        meta = importer.load(os.path.join(folder, 'character.json'))['meta']
        packart.pack_models(folder, meta, packart.pack_mask(meta))
    except (ValueError, OSError, SystemExit) as e:
        return None, None, str(e)
    kinds = packart.pack_kinds(folder, meta, t)
    if not {'P', 'F'} <= kinds:
        return None, None, f'its battle and field sets need set.json at every stage (complete: {sorted(kinds) or "none"})'
    return folder, meta, kinds


def one_look(packs, seed):
    """packs {key: (folder, meta, kinds)} keeps one pack per character: alternatives (another rig or look, the same
    name and pool, no variant_of: "Kazin (alt)", "Akane (Hagane rig)") are one character, whose look the seed
    picks. -> log lines for the others, taken out of packs"""
    looks, log = collections.defaultdict(list), []
    for k, (folder, meta, kinds) in sorted(packs.items()): looks[(meta['name'], meta.get('pool', ''))].append(k)
    pick = random.Random(f'{seed} looks')
    for (name, pool), keys in looks.items():
        if len(keys) < 2: continue
        keep = pick.choice(keys)
        for k in keys:
            if k != keep: del packs[k]; log.append(f'{k}: another look of {name} ({pool}); this seed uses {keep}')
    return log


POOL_TYPES = {'Shining Force 1': 'SF1', 'Shining Force 2': 'SF2', 'Shining the Holy Ark': 'SArk',      # pack pool:
              'Shining Force Gaiden': 'SFG1', 'Shining Force Gaiden II': 'SFG2',                       # roster Type
              'Shining Force Gaiden: Final Conflict': 'SFGFC', 'Shining Wisdom': 'SW', 'Shining in the Darkness': 'SitD'}


def roster_row(rows, folder, meta):
    """a pack's row of the owner's roster: the folder is its roster name (docs/RANDOMIZER_PACKS.md); a name two rows
    share (the two Lukes) or a folder the roster lacks (SF1's Luke is "Luke (Lug)") by the pack's name and pool"""
    hits = [r for r in rows if r['Characters'] == os.path.basename(folder)] or \
        [r for r in rows if r['Characters'] == meta['name']]
    ty = POOL_TYPES.get(meta.get('pool', ''))
    if ty: hits = [r for r in hits if r.get('Type') == ty]   # never another game's: SF3's Arthur, SF1's Luke for SF2's
    return hits[0] if len(hits) == 1 else None


def read_class_map(path):
    """{sheet class name: disc class name} from a CSV of two columns (header: sheet, disc), for the sheet's
    class names the disc lacks (the owner maps each to the closest original)"""
    if not path: return {}
    with open(path, newline='', encoding='utf-8-sig') as f:
        return {r[0].strip(): r[1].strip() for r in list(csv.reader(f))[1:] if len(r) >= 2 and r[0].strip()}


def roster_own(t, rgame, items, row, p, classes=None):
    """(rows, notes): a pack newcomer's rows in slot p from its roster row (roster.py), character byte p:
    {'stats': its rows at the tiers the slot has, 'start': [the slot's level, the newcomer's class at the slot's
    tier and kit], 'promo': [its second promotion]}, or None (the slot keeps its rows) when the sheet gives no
    class of the disc at the slot's tiers. A tier the line lacks keeps the slot's row; unpromoted and promoted
    go together (the engine promotes class u to u + 0x20)"""
    import roster
    line, notes = roster.class_line(row, rgame, classes)
    slot = {castlib.tier_of(r[1]): r for r in t.stats(p)}
    use = {k: line[k] for k in slot if k in line}
    if 0 in slot and 1 in slot and (0 in use) != (1 in use): use.pop(0, None); use.pop(1, None)
    if not use: return None, notes + ['no class of the disc at the slot\'s tiers: the slot\'s rows stay']
    try:
        made, more = roster.stats_rows(row, rgame, use, template=slot)
    except ValueError as e:
        return None, notes + [f'{e}: the slot\'s rows stay']
    notes += more
    tiers = sorted(slot)
    stats = [bytes([p]) + bytes(made[k][1:]) if k in use else slot[k] for k in tiers]
    notes += [f'tier {k}: the slot\'s row stays (class {slot[k][1]:#04x})' for k in tiers if k not in use]
    cls = {k: r[1] for k, r in zip(tiers, stats)}
    # starting row: the slot's level and joining tier; the newcomer's class there, sex, weapon, accessory, items
    # and weapon skills (a weapon or accessory it can't use: the slot's if it can, else none)
    rp = t.start(p); k = castlib.tier_of(rp[1]); jr = stats[tiers.index(k)]
    st = bytearray(rp); st[1] = cls[k]
    sex = {'male': 1, 'female': 2}.get(row.get('Sex', '').strip().lower())
    if sex: st[3] = sex
    item_id = {it['name'].lower(): it['id'] for it in items if it['id'] and it['name'] not in ('', '???')}
    filled = lambda col: row.get(col, '') not in ('', '0')
    def pick(col, types, old):
        v, i = row.get(col, ''), None
        if filled(col):
            i = item_id.get(v.lower())
            if i is None: notes.append(f'{col} {v}: no item of the disc')
            elif items[i]['type'] not in types: notes.append(f'{col} {v}: a {items[i]["type_name"]}, not a type it uses'); i = None
        if i is None:
            i = old if old and items[old]['type'] in types else 0
            if filled(col): notes.append(f'{col}: ' + (f'the slot\'s {items[i]["name"]}' if i else 'none'))
        return i
    ws, acc = [x for x in jr[0x73:0x77] if x], [x for x in jr[0x77:0x7B] if x]
    struct.pack_into('>HH', st, 4, pick('Weapon', ws, struct.unpack_from('>H', rp, 4)[0]),
                     pick('Accessory', acc, struct.unpack_from('>H', rp, 6)[0]))
    if any(filled(f'Item #{i}') for i in range(1, 5)):         # none listed: the slot's
        ids = []
        for i in range(1, 5):
            v = row.get(f'Item #{i}', '')
            ids.append(item_id.get(v.lower(), 0) if filled(f'Item #{i}') else 0)
            if filled(f'Item #{i}') and not ids[-1]: notes.append(f'Item #{i} {v}: no item of the disc')
        struct.pack_into('>4H', st, 8, *ids)
    for i in range(4):
        ty, pts = jr[0x73 + i], int(roster.number(row.get(f'WXP #{i + 1}')) or 0)
        st[16 + 4 * i:20 + 4 * i] = bytes([ty, 0]) + struct.pack('>H', min(pts, 9999)) if ty else bytes(4)
    promo = [bytes([p, cls[1], cls[2]]) + r[3:] if {1, 2} <= set(cls) else r for r in t.promo(p)]
    return {'stats': stats, 'start': [bytes(st)], 'promo': promo}, notes


CHAR_COLS = ['key', 'name', 'origin', 'scenario', 'cls', 'class_name', 'pool', 'enabled', 'art', 'notes']
CLASS_COLS = ['cls', 'name', 'tier', 'pool']


def write_csv(path, cols, rows, head=None):
    with open(path, 'w', newline='', encoding='utf-8') as f:
        w = csv.DictWriter(f, fieldnames=cols); w.writeheader(); w.writerows(rows)


def read_csv(path):
    with open(path, newline='', encoding='utf-8-sig') as f: return list(csv.DictReader(f))


def num(v): return int(str(v).strip(), 0)


def plan_characters(cat, chars, classes, mode, draw, rng, packs=None):
    """{slot: character} and a log: a character is this disc's id, or a pack's key (pack:<folder>) when packs
    {key: (folder, meta, sprite kinds)} has it. A pack newcomer needs every sprite kind the slot shows (a walking
    row can use its field sets)"""
    slots = cat.t.cast()
    pool_of_class = {num(r['cls']): (r.get('pool') or '').strip() for r in classes}
    rows = {r['key']: r for r in chars}
    packs = packs or {}
    log = []
    cands = []
    for r in chars:
        if r.get('enabled', 'yes').strip().lower() not in ('yes', 'y', '1', 'true'): continue
        if draw and r['pool'].strip() not in draw: continue
        if r['key'].startswith('SF3:') and (r.get('art') or 'disc').strip() == 'disc':
            c = cat.disc_id(r['key'])
            if c in slots: cands.append(c); continue
        if r['key'] in packs: cands.append(r['key']); continue
        log.append(f'{r["key"]} {r["name"]}: not placed (' + ('its pack isn\'t ready: see the report' if r['key'].startswith('pack:')
                                                               else 'not a character of this disc') + ')')
    slot_row = {c: rows.get(cat.key(c), {}) for c in slots}
    cand_row = {c: rows[c] if isinstance(c, str) else rows[cat.key(c)] for c in cands}

    def fits(slot, c):
        if isinstance(c, str):                        # a pack's newcomer
            have = packs[c][2] | ({'W'} if 'F' in packs[c][2] else set())
            if not cat.t.kinds(slot) <= have: return False
        elif not cat.t.can_take(slot, c): return False   # the newcomer has every sprite the slot shows on this disc
        if mode == 'random': return True
        if mode == 'scenario':
            return cand_row[c]['scenario'].strip() == (slot_row[slot].get('scenario') or force(cat.t.canon(slot))).strip()
        if not str(cand_row[c].get('cls', '')).strip(): return False      # a pack without its class yet
        a = pool_of_class.get(num(cand_row[c]['cls']), '') or cand_row[c]['class_name']
        b = pool_of_class.get(cat.base_class(slot), '') or cat.class_name(cat.base_class(slot))
        return a == b
    # a random maximum matching (Kuhn's algorithm on shuffled lists): every slot that can be filled is
    order = list(slots); rng.shuffle(order)
    adj = {s: [c for c in cands if fits(s, c)] for s in order}
    for s in order: rng.shuffle(adj[s])
    owner = {}

    def augment(s, seen):
        for c in adj[s]:
            if c in seen: continue
            seen.add(c)
            if c not in owner or augment(owner[c], seen): owner[c] = s; return True
        return False
    for s in order: augment(s, set())
    new_of = {s: c for c, s in owner.items()}
    empty = [s for s in slots if s not in new_of]
    free = [c for c in slots if c not in owner]          # this disc's characters placed nowhere
    for s in list(empty):                                # a slot nobody fits keeps its character when it's free
        if s in free:
            new_of[s] = s; empty.remove(s); free.remove(s); log.append(f'slot {s}: no character fits ({mode}); keeps its own')
    # its character went elsewhere: one of those left over who has its sprites (a second matching, any mode)
    rng.shuffle(free)
    adj.update({s: [c for c in free if cat.t.can_take(s, c)] for s in empty})
    owner = {}
    for s in empty: augment(s, set())
    for c, s in owner.items():
        new_of[s] = c; log.append(f'slot {s}: no character fits ({mode}); gets {c}, left over')
    if len(new_of) != len(slots):
        raise SystemExit(f'no placement fills slots {sorted(set(slots) - set(new_of))}: their sprites only their own have')
    return new_of, log


def place_packs(disc, t, mod, new_of, pack_of, packs):
    """each pack slot's art (packart.py) into the files of a disc character placed nowhere (their rows now point
    at whoever took their slots, so nothing else reads them): its own slot's when its character is out"""
    import packart
    placed = {c for c in new_of.values() if not isinstance(c, str)}
    out = [c for c in t.cast() if c not in placed]
    def files_of(c):
        fs = {}
        for kind in ('P', 'F'):
            name, fmt, rows = t.sprite[kind][0]
            if c in rows: fs[kind] = t.row_sets(name, fmt, rows[c])[0][0]
        return fs
    for p, key in sorted(pack_of.items()):
        donor = next((c for c in ([p] if p in out else []) + out if {'P', 'F'} <= set(files_of(c))), None)
        if donor is None: raise SystemExit(f'slot {p}: no free files for {key}')
        out.remove(donor)
        folder, meta, kinds = packs[key]
        model = disc.by_index[packart.model_row(disc, t, donor)[0]]
        packart.put_models(disc, t, mod, p, folder, meta, file=model)
        _, new_sets = packart.put_sprites(disc, t, mod, p, folder, meta, files=files_of(donor), key=key, sheets=False)
        # the slot's enemy versions play the newcomer too (HUD figure, map sprite, name; their model follows
        # the slot's model row), then every sheet showing the slot or them
        targets, monster_names = castlib.enemy_version_art(disc, t, {p: key}, mod, new_sets) if t.c.get('enemy_models') else ({}, {})
        castlib.sheet_sets(disc, t, {p: key}, mod, targets, new_sets)
        if monster_names: castlib.rename(disc, t, mod, {}, {m: meta['name'] for m in monster_names})
        mod.rep.append(f'pack {key} in slot {p}: files of {donor} ({model}, {", ".join(files_of(donor).values())}); '
                       f'the slot\'s portrait stays')


def write_image(cue, mod, out_prefix):
    sys.path.insert(0, os.path.join(HERE, '..', 'disc'))
    import build_disc
    tmp = tempfile.mkdtemp(prefix='sf3rando_')
    try:
        files = {n: bytes(b) for n, b in mod.new.items()}
        files.update({n: bytes(b) for n, b in mod.whole.items()})
        rep = {}
        for n, data in files.items():
            if data == mod.disc.read(n): continue
            p = os.path.join(tmp, n); open(p, 'wb').write(data); rep[n] = p
        os.makedirs(os.path.dirname(os.path.abspath(out_prefix)) or '.', exist_ok=True)
        build_disc.build(cue, out_prefix, rep, {})
        return sorted(rep)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def roster_of(disc, path, class_map=None):
    """The owner's roster sheet (its CSV export) for the packs' rows: {rows, game (roster.Game), items, classes,
    line(row) -> {tier: class id}}"""
    import roster
    rg = roster.Game(disc)
    classes = read_class_map(class_map)
    return dict(rows=roster.load(path), game=rg, items=scenario.Game(disc).items(), classes=classes,
                line=lambda row: roster.class_line(row, rg, classes)[0])


def cmd_init(a):
    disc = Disc(track1(a.disc)); cat = Catalogue(disc)
    os.makedirs(a.out, exist_ok=True)
    packs = pack_rows(a.packs) if a.packs else []
    if packs and a.roster:                               # a pack's class: its roster line's lowest class
        import importer
        sheet = roster_of(disc, a.roster, a.class_map)
        for r in packs:
            folder = os.path.join(a.packs, r['art'])
            row = roster_row(sheet['rows'], folder, importer.load(os.path.join(folder, 'character.json'))['meta'])
            line = sheet['line'](row) if row else {}
            if line: r['cls'], r['class_name'] = f'{line[min(line)]:#04x}', cat.class_name(line[min(line)])
            else: r['notes'] = 'not in the roster' if row is None else 'no class of the disc in the roster'
    write_csv(os.path.join(a.out, 'characters.csv'), CHAR_COLS, cat.characters() + packs)
    write_csv(os.path.join(a.out, 'classes.csv'), CLASS_COLS, cat.classes())
    import s3_items, s3_enemies
    s3_items.write_pools(s3_items.item_table(cat.game), os.path.join(a.out, 'items.csv'))
    if cat.game.tag == 'S3':
        s3_enemies.write_pools(s3_enemies.Monsters(cat.game), os.path.join(a.out, 'enemies.csv'))
    print(f'{cat.game.tag}: pool files in {a.out}: characters.csv ({len(cat.t.cast())} characters'
          + (f', {len(packs)} packs' if packs else '') + '), classes.csv, items.csv' + (', enemies.csv' if cat.game.tag == 'S3' else ''))


def cmd_make(a):
    disc = Disc(track1(a.disc)); cat = Catalogue(disc); game = cat.game
    pools = a.pools or os.path.dirname(os.path.abspath(a.out))
    path = lambda n: os.path.join(pools, n)
    chars = read_csv(path('characters.csv')) if os.path.exists(path('characters.csv')) else cat.characters()
    classes = read_csv(path('classes.csv')) if os.path.exists(path('classes.csv')) else cat.classes()
    rng = random.Random(a.seed)
    draw = {x.strip() for x in a.draw.split(',')} if a.draw else None
    packs, plog = {}, []
    if a.packs:
        for r in chars:
            if not r['key'].startswith('pack:') or r.get('enabled', 'yes').strip().lower() not in ('yes', 'y', '1', 'true'): continue
            folder, meta, kinds = pack_info(cat.t, a.packs, r)
            if folder: packs[r['key']] = (folder, meta, kinds)
            else: plog.append(f'{r["key"]}: {kinds}')
        plog += one_look(packs, a.seed)               # alternatives of one character: one look
    sheet = roster_of(disc, a.roster, a.class_map) if a.roster else None
    if sheet:                                            # a pack's class pool: its roster line's lowest class
        for r in chars:
            if r['key'] in packs and not str(r.get('cls', '')).strip():
                row = roster_row(sheet['rows'], *packs[r['key']][:2])
                line = sheet['line'](row) if row else {}
                if line: r['cls'], r['class_name'] = f'{line[min(line)]:#04x}', cat.class_name(line[min(line)])
    new_of, log = plan_characters(cat, chars, classes, a.mode, draw, rng, packs)
    log += plog
    mod = Mod(disc)
    names = {cat.disc_id(r['key']): r['name'] for r in chars if r['key'].startswith('SF3:')}
    names.update({k: v[1]['name'] for k, v in packs.items()})
    spoil = os.path.abspath(a.out) + '_spoiler'; os.makedirs(spoil, exist_ok=True)
    with open(os.path.join(spoil, 'characters.csv'), 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f); w.writerow(['slot', 'was', 'now'])
        for p in sorted(new_of): w.writerow([p, names.get(p, p), names.get(new_of[p], new_of[p])])
    if not a.no_items:
        import s3_items
        items = s3_items.item_table(game)
        pool_of = s3_items.read_pools(path('items.csv'), len(items)) if os.path.exists(path('items.csv')) else \
            {i: s3_items.default_pool(it) for i, it in enumerate(items)}
        pls = s3_items.placements(game)
        new, ilog = s3_items.randomize(pls, pool_of, a.seed, 'shuffle', s3_items.FOUND + s3_items.STORE)
        s3_items.apply(disc, pls, new, mod)
        with open(os.path.join(spoil, 'items.csv'), 'w', newline='', encoding='utf-8') as f:
            w = csv.writer(f); w.writerow(['kind', 'file', 'where', 'was', 'now', 'pool'])
            for kind, fn, where, old, newi, pool in ilog:
                w.writerow([kind, fn, where, items[old]['name'], items[newi]['name'], pool])
    if not a.no_enemies and game.tag == 'S3':
        import s3_enemies
        mons = s3_enemies.Monsters(game)
        epools = s3_enemies.read_pools(path('enemies.csv'), mons) if os.path.exists(path('enemies.csv')) else \
            {m: s3_enemies.default_pool(mons, m) for m in range(mons.n)}
        for m, (c, _) in castlib.enemy_versions(disc, cat.t).items():   # they follow the character randomizer
            if new_of.get(c, c) != c: epools[m] = (s3_enemies.FIXED, s3_enemies.BATTLE)
        plan = s3_enemies.Plan(game, mons, epools, a.seed).run()
        s3_enemies.apply(game, plan, mod)
        with open(os.path.join(spoil, 'enemies.csv'), 'w', newline='', encoding='utf-8') as f:
            w = csv.writer(f); w.writerow(['battle', 'was', 'units', 'now', 'pool', 'scope'])
            w.writerows(s3_enemies.spoiler(game, plan))
    # characters last: their sheet edits go on the sheets the enemy randomizer rebuilt. A pack's slot gets the
    # newcomer's rows from the roster (else it keeps its own), name and art
    pack_of = {p: c for p, c in new_of.items() if isinstance(c, str)}
    own = {}
    for p, key in sorted(pack_of.items()):
        row = roster_row(sheet['rows'], *packs[key][:2]) if sheet else None
        if row is None:
            mod.rep.append(f'pack {key} in slot {p}: ' + ('not in the roster: ' if sheet else '') + 'the slot\'s rows stay')
            continue
        rows, notes = roster_own(cat.t, sheet['game'], sheet['items'], row, p, sheet['classes'])
        if rows: own[p] = rows
        mod.rep.append(f'pack {key} in slot {p}: ' + (f'the roster\'s rows ({row["Characters"]}, classes '
                       + ', '.join(f'{r[1]:#04x}' for r in rows['stats']) + ')' if rows else 'the slot\'s rows stay')
                       + ''.join(f'; {n}' for n in notes))
    castlib.place(disc, cat.t, {p: p if p in pack_of else c for p, c in new_of.items()}, names=a.names, mod=mod,
                  keep=set(pack_of), extra_names={p: packs[c][1]['name'] for p, c in pack_of.items()}, own=own)
    if pack_of:
        place_packs(disc, cat.t, mod, new_of, pack_of, packs)
    open(os.path.join(spoil, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(log + mod.rep) + '\n')
    files = write_image(a.disc, mod, a.out)
    moved = sum(1 for p, s in new_of.items() if p != s)
    print(f'seed {a.seed}, mode {a.mode}: {moved} of {len(new_of)} slots have a new character; {len(files)} files '
          f'changed; spoiler: {spoil}')
    for line in log: print(' ', line)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    i = sub.add_parser('init'); i.add_argument('disc'); i.add_argument('out')
    m = sub.add_parser('make'); m.add_argument('disc'); m.add_argument('out')
    m.add_argument('--seed', type=int, default=1); m.add_argument('--mode', choices=['random', 'class', 'scenario'], default='random')
    m.add_argument('--pools'); m.add_argument('--draw'); m.add_argument('--packs')
    i.add_argument('--packs')
    for p in (i, m): p.add_argument('--roster'); p.add_argument('--class-map')
    m.add_argument('--no-items', action='store_true'); m.add_argument('--no-enemies', action='store_true')
    m.add_argument('--no-names', dest='names', action='store_false')
    a = ap.parse_args()
    {'init': cmd_init, 'make': cmd_make}[a.cmd](a)


if __name__ == '__main__':
    main()
