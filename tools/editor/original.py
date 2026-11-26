"""Original discs (9 Nov 2026): the battle editor on the player's own disc, as it is, for that disc's own engine (no
SF3Sync engine changes). A project per disc, original/<DISC>/battles.json: {"battles": {row: {"battle": {...}}}}, the
scene editor's battle schema (docs/SCENE_EDITOR.md "Battle events", "The Battle tab"; tools/scenes/build_scenes.py
build_battle): "enemies" {base monster id: monster}, "slots" {"table:slot": {monster, x, y, facing, remove, reserve,
ally, ai, still, until_flag, favours, revenge}}, "add" [{table, monster, x, y, like, item, facing, ai, ...} or
{table, force: true, x, y, facing}]. Monsters are the disc's own ("S3:0xA8"): their sprites, models and records are on
it. A battle's tables keep their size (0x1022 bytes, 52 slots), so its scene file keeps its size and the build
patches it into a copy of the player's image in place (tools/disc/quick_patch.py): Work/original/<DISC>/<DISC>
edited.cue. S1, S2 and S3 have their own battles edited; the Premium Disc also takes new battles ("new").

The same edits as build_battle makes for a mixed bank's battle, without the bank: the base battle's own monsters stay
as they are, a swap names another monster of the disc by its own id.
"""
import os, re, sys, json, shutil, struct
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
for d in ('tools/scenes', 'tools/disc', 'tools/text', 'tools/port', 'emu', 'tools/mpd'): sys.path.insert(0, os.path.join(ROOT, d))
import build_scenes, x5lib
from build_scenes import battle_tables, apply_ai, apply_ai_extras, facing_bits, TOKENS, RESERVE_OFF, BARREL
from paths import WORK

PROJ = os.environ.get('SF3_ORIG_PROJECT') or os.path.join(ROOT, 'original')    # (tests use their own folders)
DISCS = ('S3', 'PD', 'S2', 'S1')            # the discs this version builds for
# each disc's scene table in X002 (file offset, rows) and the word in RAM that points at it (X002 reads it at boot)
TABLE = {'S3': (0x57D0, 169), 'PD': (0x58BC, 30), 'S2': (0x4BD8, 206), 'S1': (0x47A4, 173)}
TABLE_PTR = {'S3': 0x06030260, 'PD': 0x0602FA9C, 'S2': 0x0602F8B8, 'S1': 0x0602DA74}
# the game state's pointer and the field state's (a scene request: game state +0x10 the row, field state +4 999); S1's
# X002 loads at 0x06028800 (the others' at 0x0602A000), the words at the same offsets
GS_PTR = {'S1': 0x06028854}
FIELD_PTR = {'S1': 0x0602886C}
def gs_ptr(disc): return GS_PTR.get(disc, 0x0602A054)
def field_ptr(disc): return FIELD_PTR.get(disc, 0x0602A06C)
# a state of each disc for Run in game. S3: a town with the player in control, the row asked for there (game state
# +0x10, field state +4 = 999). PD: battle prep with a party picked and "Are you prepared to go forth into the
# temple?" open (Work/runs/scenes/pd_ready.state, made from a viewer state of the player's PD): YES, and the scene
# number prep sets for the first battle (row 4, X1BTLPRE's own code, not its warps) is changed to the row (enter_pd)
STATES = {'S3': os.path.join(WORK, 'runs', 'scenes', 'sc56_end.state'),
          'PD': os.path.join(WORK, 'runs', 'scenes', 'pd_ready.state'),
          # S2: Saraband Docks (row 47) after a new game's first battle, the player in control (made on the player's
          # disc: the earlier S2 states are an older core's)
          'S2': os.path.join(WORK, 'runs', 'scenes', 's2_docks.state'),
          # S1: a new game's opening on the player's disc (row 39 X1OP102) just before it leaves for row 40 by itself;
          # the scene word is changed then (enter_switch): its field takes no request in the opening
          'S1': os.path.join(WORK, 'runs', 'scenes', 's1_opening.state')}
# the place names in the dialogue banks (string base + row; a save made in a scene lists it, X032 0x0608B948), and a
# row whose bank the editor reads them from
PLACE_BASE = {'S3': 0x20A, 'PD': 0x20B, 'S2': 0x1E5, 'S1': 0x593}
PLACE_ROW = {'S3': 78, 'PD': 4, 'S2': 7, 'S1': 6}

# New battles (docs/BATTLE_EDITOR_ORIGINAL.md "New battles (the Premium Disc)") are made on the Premium Disc only: the
# main story's discs (S1, S2, S3) have their own battles edited and nothing added (10 Nov 2026). The scene table can't
# grow without engine work, so a new battle takes a row the game never reaches: the PD's developer room X1SHOP_T (row
# 29, which only a debug menu opens; its file serves that row alone), and the row holds them side by side ("Several
# battles in one row").
FREE_ROWS = {'PD': (29,)}
NEW_DISCS = tuple(FREE_ROWS)
# Battle ids. The engine sets flag 0x380 + id when a battle is won (X007 0x0605AF48). The PD's own are 0x23-0x25 and
# 0x79-0x7F and it can read an S3 record (X1F3BKUP), so a new id is one no scenario's battle has (S1 0x01-0x21 and
# 0x79-0x7B, S2 0x29-0x4F, S3 0x51-0x77). The PD's X012 has no bonus-battle rule (no compare with 109), so any serves.
IDS = {'PD': (0x22, 0x26, 0x27, 0x28, 0x50, 0x78)}


# ---- battles by key: a game battle by its row ("4"); a new battle by its row, the row's first ("165"), or by its row
# and the entry number the way in gives ("165.2": the row's second battle, docs/BATTLE_EDITOR_ORIGINAL.md "Several
# battles in one row") ----
def split_key(key):
    """'165' -> (165, 1), '165.2' -> (165, 2)"""
    r, _, e = str(key).partition('.')
    return int(r), int(e or 1)


def battle_key(row, entry=1):
    return str(int(row)) if int(entry) == 1 else f'{int(row)}.{int(entry)}'


def norm_key(key): return battle_key(*split_key(key))


ROW_ENTRIES = 31            # a warp word's entry is 5 bits: a row holds battles 1-31


# ---- what a battle's sprites can be (docs/BATTLE_EDITOR_ORIGINAL.md "What fits"). A battle draws its units from its
# row's sprite sheet (scene table column chr, at 0x00210000; sprite id 0xC8 + the monster's sprite index, X005 export 39's
# alias pairs). The party's sets are loaded downward from 0x00290000 (X007 0x06054A30), so the sheet and the party share
# 512 KB; S3's largest battle sheet (XBTL92.CHR, 0x4BE44 bytes) plays with any party of twelve beside it. A row in mode 4
# (column +12) also loads the sets its file's header slot 42 lists (bit 12: a monster) from ENEMYS.CHP below the party's
# (the bonus battles, X1BTL324, X1BTL327 do): monsters not on the sheet, as many as fit beside the sheet within the
# largest sheet's size. X007 keeps 16 such sets (0x0605D930), 8 of them for the group's ally counters (X002 export 79).
# S3 and the PD (S3's X007, its tables 0x40 lower) do this; S2's battle files have no slot 42, S1 has no ENEMYS.CHP ----
SPRITE_AT = {'S3': dict(x005=0x0603C900, alias=0x06041824, x007=0x06054500, sets=0x0605CFE0),
             'PD': dict(x005=0x0603C900, alias=0x06041834, x007=0x06054500, sets=0x0605CFA0)}
SPRITE_ROOM = 0x4BE44       # S3's XBTL92.CHR: a battle's sheet and the sets loaded beside it stay within this
EXTRA_KINDS = 8
SPRITE_ID = 0xC8
CATALOGUE = os.path.join(WORK, 'monsters', 'catalogue.json')    # tools/monsters/monsters.py (S2's, S1's sprite indices)


def module(src, name):
    cache = src.__dict__.setdefault('_mods', {})
    if name not in cache:
        e = next((e for e in src.files if e['name'] == name), None)
        cache[name] = src.iso.read(e['lba'], e['size']) if e else b''
    return cache[name]


def sprite_of(src, m):
    """the sprite index of monster m's map sprite (its sheet entry is 0xC8 + it): the disc's X005 alias pairs (S3, the
    PD), else the monster catalogue's (S2, S1: from their own tables), else m"""
    if '_alias' not in src.__dict__:
        at = SPRITE_AT.get(src.disc)
        if at:
            d, o, src._alias = module(src, 'X005.BIN'), at['alias'] - at['x005'], {}
            while o + 1 < len(d) and d[o] != 0xFF:
                src._alias.setdefault(d[o], d[o + 1]); o += 2
        else:
            try: src._alias = {c['id']: c['sprite'] for c in json.load(open(CATALOGUE, encoding='utf-8')).get(src.disc, [])}
            except (OSError, ValueError): src._alias = {}
    return src._alias.get(m, m)


def set_bytes(src, m):
    """the size of monster m's map sprite set in ENEMYS.CHP (X007's table: sector, size / 16 by sprite index); 0 none"""
    at = SPRITE_AT.get(src.disc)
    if not at: return 0
    d, s = module(src, 'X007.BIN'), sprite_of(src, m)
    o = at['sets'] - at['x007'] + 4 * s
    return struct.unpack_from('>H', d, o + 2)[0] * 16 if s < 192 and o + 4 <= len(d) else 0


def sheet_ids(src, fid):
    """the sprite ids a sprite sheet (file id) holds"""
    cache = src.__dict__.setdefault('_sheets', {})
    if fid not in cache:
        import chpset
        cache[fid] = {e['id'] for e in chpset.entries(src.src.read(fid))} if fid in src.by else set()
    return cache[fid]


def table_monsters(disc, x1):
    """the monster ids a battle file's tables place (X019's tokens 0x5B, 0xB7 and 0xBC are no monsters to draw)"""
    out = set()
    for t, off in disc_tables(disc, x1):
        for i in range(struct.unpack_from('>h', x1, off)[0]):
            m = struct.unpack_from('>h', x1, off + 0x0A + 0x34 * i)[0]
            if m >= 0 and m not in (0x5B, 0xB7, 0xBC): out.add(m)
    return out


def sprite_plan(src, disc, base_x1, x1, chr_fid, mode, where):
    """the monsters a battle (its edited file x1) places that its sheet doesn't hold and the base battle didn't place
    (the base's own are drawn as the game draws them: map objects, its own slot 42 list, another front's sheet): the
    sets the row must load (sorted ids). ValueError when they can't be: S2 and S1, a row that switches fronts (modes
    1-3), more than 8 kinds, or more than fits beside the sheet"""
    ids, own = sheet_ids(src, chr_fid), table_monsters(disc, base_x1)
    need = sorted(m for m in table_monsters(disc, x1) - own if SPRITE_ID + sprite_of(src, m) not in ids)
    if not need: return []
    names = ', '.join(f'0x{m:X}' for m in need)
    if disc not in SPRITE_AT:
        raise ValueError(f'{where}: monsters {names} are not on this battle\'s sprite sheet ({src.by[chr_fid]["name"]}), and '
                         f'{"Scenario 2" if disc == "S2" else "Scenario 1"}\'s engine draws a battle\'s units from its sheet only')
    if mode in (1, 2, 3):
        raise ValueError(f'{where}: monsters {names} are not on this battle\'s sprite sheet, and a battle that switches fronts '
                         f'(its row\'s mode {mode}) can\'t load more')
    no_set = [m for m in need if set_bytes(src, m) <= 32]
    if no_set: raise ValueError(f'{where}: monsters {", ".join(f"0x{m:X}" for m in no_set)} have no map sprite on the disc')
    kinds = sorted({sprite_of(src, m) for m in need})
    if len(kinds) > EXTRA_KINDS:
        raise ValueError(f'{where}: {len(kinds)} kinds of monster not on the sprite sheet ({names}); {EXTRA_KINDS} at most')
    size = sum(set_bytes(src, m) for m in {next(x for x in need if sprite_of(src, x) == k) for k in kinds})
    room = SPRITE_ROOM - src.by[chr_fid]['size']
    if size > room:
        raise ValueError(f'{where}: the sprites of {names} take {size // 1024} KB; beside this battle\'s sheet there is room '
                         f'for {max(0, room) // 1024} KB')
    return need


def sprite_report(src, disc, chr_fid, mode, base_x1, x1):
    """for the page: the sheet, the room beside it, and every monster of the disc: 0 on the sheet, its set's bytes when
    the row can load it, -1 when it can't be fielded here"""
    ids, own = sheet_ids(src, chr_fid), table_monsters(disc, base_x1)
    loads = disc in SPRITE_AT and mode not in (1, 2, 3)
    room = SPRITE_ROOM - src.by[chr_fid]['size'] if chr_fid in src.by else 0
    mons = {}
    for m in monster_rows(src):
        if SPRITE_ID + sprite_of(src, m) in ids or m in own: mons[m] = 0
        else:
            b = set_bytes(src, m) if loads else 0
            mons[m] = b if b > 32 else -1
    need = sorted(m for m in table_monsters(disc, x1) - own if SPRITE_ID + sprite_of(src, m) not in ids)
    kinds = {sprite_of(src, m): m for m in need}
    used = sum(set_bytes(src, m) for m in kinds.values()) if loads else 0
    return {'sheet': src.by[chr_fid]['name'] if chr_fid in src.by else None, 'sheet_size': src.by.get(chr_fid, {}).get('size', 0),
            'loads': loads, 'mode': mode, 'room': room if loads else 0, 'used': used, 'kinds': len(kinds),
            'max_kinds': EXTRA_KINDS if loads else 0, 'extra': need, 'monsters': mons}
# a battle file's header hooks that are its story: the start (4, 5), each turn and action (6, 7, 8), the victory, defeat
# and retreat scenes (9, 10, 11). A new battle runs the base's with these off unless asked (its "keep" list); its
# setup (0-3), deployment (26, 27), AI (19, 20, 33, 34) and rounds (31) hooks stay.
STORY_HOOKS = (4, 5, 6, 7, 8, 9, 10, 11)
FORCE_GROUP = {'PD': 1}       # the force's group (game state +0x102): a battle's own table
def SCENES_JSON(disc): return os.path.join(HERE, f'orig_scenes_{disc}.json')  # the ways in (tools/editor/orig_tails.py)
SCENE_BASE, SCENE_END = 0x0605E000, 0x06068000    # the scene window (X011 / X021 load at 0x06068000)
VAR_MARGIN = 0x200          # room left above the highest address a scene's data points at (its variables)
RET0 = b'\x00\x0b\xe0\x00'  # rts / mov #0, r0
BATTLE_ENTRY = 1            # the entry the story's warps into a battle give (S3: every one)


def check_disc(disc):
    if disc not in DISCS: raise ValueError(f'{disc}: not an original disc this version builds for ({", ".join(DISCS)})')
    return disc


# a battle file's layout: where the scene loads, the header word that points at P (P+0: the five placement tables'
# pointers), the slots a table holds, where its regions, points and paths start (docs/BATTLE_TABLES.md; S1's 72-slot
# tables put them 0x410 later, tools/port/s1layout.py)
LAYOUTS = {'S1': dict(base=0x0605F000, p=0x18, slots=72, regions=0xEAA),
           'S3': dict(base=0x0605E000, p=0x24, slots=52, regions=0xA9A)}
def layout(disc): return LAYOUTS['S1' if disc == 'S1' else 'S3']


def disc_tables(disc, x1):
    """[(table 1..5, file offset)] of a battle file in its disc's layout (build_scenes.battle_tables for S3's)"""
    L = layout(disc); B = L['base']
    rl = lambda a: struct.unpack_from('>I', x1, a - B)[0]
    p = struct.unpack_from('>I', x1, L['p'])[0]
    if not B <= p < B + len(x1): raise ValueError('not a battle scene')
    q = rl(p)
    return [(k + 1, rl(q + 4 * k) - B) for k in range(5) if rl(q + 4 * k)]


def s3_view(disc, x1, off):
    """a table as S3 lays it out (52 slots, then regions, points, paths, spawn points), for build_scenes' AI edits"""
    L = layout(disc)
    return bytearray(x1[off:off + 0x0A + 52 * 0x34] + x1[off + L['regions']:off + L['regions'] + 0x580])


def from_s3_view(disc, x1, off, v):
    L = layout(disc)
    x1[off:off + 0x0A + 52 * 0x34] = v[:0x0A + 52 * 0x34]
    x1[off + L['regions']:off + L['regions'] + 0x580] = v[0xA9A:0xA9A + 0x580]


def ai_edit(disc, x1, off, so, spec, where):
    """build_scenes.apply_ai on a slot of a table in the disc's layout (S1's through an S3-shaped view)"""
    if layout(disc)['regions'] == 0xA9A: return apply_ai(x1, off, so, spec, where)
    if (so - off - 0x0A) // 0x34 >= 52: raise ValueError(f'{where}: AI orders on S1 slots past 51 are not built')
    v = s3_view(disc, x1, off)
    r = apply_ai(v, 0, so - off, spec, where)
    from_s3_view(disc, x1, off, v)
    return r


def project_path(disc): return os.path.join(PROJ, check_disc(disc), 'battles.json')


def load(disc):
    p = project_path(disc)
    return json.load(open(p, encoding='utf-8')) if os.path.exists(p) else {'battles': {}}


def write(disc, pj):
    os.makedirs(os.path.dirname(project_path(disc)), exist_ok=True)
    with open(project_path(disc), 'w', encoding='utf-8', newline='\n') as f:
        json.dump(pj, f, indent=2, ensure_ascii=False); f.write('\n')


def save_battle(disc, row, battle, script=None, map_edits=None):
    """a battle's edits and its script (a new battle's own story, or events beside a game battle's own); an empty
    battle without a script drops out of the project. map_edits (None: left as they are): its row's map edits"""
    pj, key = load(disc), norm_key(row)
    script = (script or '').strip('\n')
    if script and check_disc(disc) not in EVENT_DISCS:
        raise ValueError(f"battle scripts are built for {', '.join(EVENT_DISCS)} (S1: its engine's calls are not mapped yet)")
    if split_key(key)[1] > 1 and key not in pj.get('new', {}): raise ValueError(f'{disc} {key}: no such battle')
    keep = battle and any(battle.get(k) for k in ('enemies', 'slots', 'add', 'light', 'weather'))
    if keep or script:
        pj['battles'][key] = dict({'battle': battle or {}}, **({'script': script + '\n'} if script else {}))
    else: pj['battles'].pop(key, None)
    if map_edits is not None: put_map(pj, key, map_edits)
    write(disc, pj)
    return pj['battles'].get(key, {}).get('battle', {})


# ---- the battle map painter (15 Nov 2026; docs/BATTLE_EDITOR_ORIGINAL.md "Painting a battle's map"): a row's map
# edits (the scene editor's "map" form: tools/mpd/mpd_edit.py) in the project's "maps" {row: edits}, one set a row (a
# row's battles share its map). The build gives the row its own copy of the map, an added file _ZB<row>.MPD whose id
# goes in the row's mpd column: the disc's other rows on that map (a town, cutscenes) keep the original. An added file
# takes a directory entry (each disc's 1ST holds DIR_CAP) and its sectors on the CD (CD_SECTORS, an 80-minute disc)
CD_SECTORS = 360000                         # docs/DISC_BUDGET.md
DIR_CAP = {'S3': 1300, 'PD': 1300, 'S2': 1300, 'S1': 1350}   # GFS's directory (the word 12 below its table, read in states)
def map_row(key): return str(split_key(key)[0])
def map_file(row): return f'_ZB{int(row):03X}.MPD'           # sorts after every disc's own names: file ids kept


def load_map(disc, key):
    """a row's map edits in the project ({} none)"""
    return load(disc).get('maps', {}).get(map_row(key), {})


def put_map(pj, key, edits):
    """a row's map edits set (empty kinds dropped; none: the row keeps the disc's map)"""
    edits = {k: v for k, v in (edits or {}).items() if v}
    bad = set(edits) - {'terrain', 'slope', 'heights', 'tiles', 'events'}
    if bad: raise ValueError(f'map edits: {", ".join(sorted(bad))} are not map edits')
    maps = pj.setdefault('maps', {})
    if edits: maps[map_row(key)] = edits
    else: maps.pop(map_row(key), None)
    if not maps: pj.pop('maps')


def image_sectors(disc):
    """the player's image's sectors (Track 1 and the audio, 2352 bytes each)"""
    if os.path.isdir(x5lib.DISCS[disc]):
        raise ValueError(f'{x5lib.DISCS[disc]}: an installed disc folder has no image size; this needs the disc image')
    return os.path.getsize(x5lib.DISCS[disc]) // 2352


def map_copies(src, disc, pj, x002, out):
    """the rows' own maps: {added file name: bytes}, each row's mpd column in x002 set to its id. Added files take the
    ids after the disc's last, in name order (tools/disc/build_disc.py keeps every other id)"""
    import mpd_edit
    T = TABLE[disc][0]
    maps = {int(r): e for r, e in pj.get('maps', {}).items() if e}
    if not maps: return {}
    names = sorted(map_file(r) for r in maps)
    first = max(src.by) + 1
    if first + len(names) > DIR_CAP[disc]:
        raise ValueError(f'{disc}: {len(names)} battle maps of their own would need {first + len(names)} directory entries; '
                         f'this disc\'s game reads {DIR_CAP[disc]} ({DIR_CAP[disc] - first} left): paint fewer rows\' maps')
    files, col = {}, T + 2 * build_scenes.COLS.index('mpd')
    for r, ed in sorted(maps.items()):
        fid = struct.unpack_from('>H', x002, col + 16 * r)[0]
        if fid not in src.by: raise ValueError(f'{disc} row {r}: its map (file {fid}) is not on the disc')
        try: data, notes = mpd_edit.apply(src.src.read(fid), ed)
        except ValueError as e: raise ValueError(f'{disc} row {r}, map {src.by[fid]["name"]}: {e}')
        n = map_file(r)
        struct.pack_into('>H', x002, col + 16 * r, first + names.index(n))
        files[n] = data
        out.append(f'row {r}: its own map {n} (file {first + names.index(n)}, from {src.by[fid]["name"]}, '
                   + ', '.join(f'{len(v)} {k}' for k, v in ed.items() if v) + ')' + ''.join(f'; {x}' for x in notes))
    return files


def map_report(src, disc, pj, row, mpd, edits):
    """what painting a row's map costs, for the page (shown before painting, live while painting): its own copy's size,
    the rows that keep the original, the directory entries and CD space left with every painted row's copy"""
    import mpd_edit
    name = src.by.get(mpd, {}).get('name')
    out = {'map': name, 'file': map_file(row), 'size': src.by.get(mpd, {}).get('size', 0), 'edited': None, 'edits': 0,
           'problems': [], 'shared': []}
    T, n = TABLE[disc]
    for r in range(n):
        if r == row: continue
        c = dict(zip(build_scenes.COLS, struct.unpack_from('>8H', src.src.x002, T + 16 * r)))
        if c['mpd'] == mpd and c['x1'] in src.by: out['shared'].append({'row': r, 'file': src.by[c['x1']]['name']})
    others = [int(r) for r, e in pj.get('maps', {}).items() if e and int(r) != row]
    copies = len(others) + (1 if edits else 0)
    out['edits'] = sum(len(v) for v in (edits or {}).values())
    if edits and name:
        try: out['edited'] = len(mpd_edit.apply(src.src.read(mpd), edits)[0])
        except ValueError as e: out['problems'].append(str(e))
    first = max(src.by) + 1
    out['dir_left'] = DIR_CAP[disc] - first - copies
    sizes = 0
    for r in others:
        c = dict(zip(build_scenes.COLS, struct.unpack_from('>8H', src.src.x002, T + 16 * r)))
        sizes += src.by.get(c['mpd'], {}).get('size', 0)
    sizes += (out['edited'] or out['size']) if edits else 0
    out['cd_left'] = (CD_SECTORS - image_sectors(disc)) * 2048 - sizes
    if out['dir_left'] < 0:
        out['problems'].append(f'this disc\'s game reads {DIR_CAP[disc]} files: {-out["dir_left"]} too many rows with maps of their own')
    if out['cd_left'] < 0: out['problems'].append('the disc would be longer than an 80-minute CD')
    return out


class Table:
    """a disc's scene table (X002) and files: row(n) as build_scenes.COLS, read(file id)"""
    def __init__(self, iso, by, x002, disc):
        self.iso, self.by, self.x002 = iso, by, x002
        self.offset, self.rows = TABLE[disc]

    def row(self, n): return dict(zip(build_scenes.COLS, struct.unpack_from('>8H', self.x002, self.offset + 16 * n)))
    def nrows(self): return self.rows
    def read(self, fid): e = self.by[fid]; return self.iso.read(e['lba'], e['size'])


class Source:
    """the disc's files and scene table, from the player's image"""
    def __init__(self, disc):
        from iso import Iso
        self.disc = check_disc(disc)
        self.iso = Iso(x5lib.DISCS[disc])
        self.files = list(self.iso.walk())
        self.by = {e['dirindex']: e for e in self.files}
        x = next(e for e in self.files if e['name'] == 'X002.BIN')
        self.src = Table(self.iso, self.by, self.iso.read(x['lba'], x['size']), disc)

    def battles(self):
        out = []
        for n in range(self.src.nrows()):
            r = self.src.row(n)
            if r['chp'] and r['x1'] in self.by:
                out.append({'row': n, 'x1': self.by[r['x1']]['name'], 'battle_id': r['chp']})
        return out

    def x1(self, row):
        r = self.src.row(int(row))
        if not r['chp']: raise ValueError(f'{self.disc} row {row} is not a battle')
        return self.by[r['x1']]['name'], self.src.read(r['x1'])

    def file(self, row):
        """a row's scene file: (name, bytes) or (None, None)"""
        f = self.src.row(int(row))['x1']
        return (self.by[f]['name'], self.src.read(f)) if f in self.by else (None, None)

    def words(self, row):
        """the warp words of a row's section in its scene file: [(exit, scene, entry, guard)] (the disc's, read once)"""
        cache = self.__dict__.setdefault('_words', {})
        if self.disc == 'S1': return []                      # (S1's exits are in X002's table, not its scene files)
        if int(row) not in cache:
            name, x1 = self.file(row)
            if not x1 or struct.unpack_from('>I', x1, 0)[0] != 0xD001402B: cache[int(row)] = []
            else:
                try: cache[int(row)] = [fields(w) for w in section(warp_table(x1)[1], int(row))]
                except ValueError: cache[int(row)] = []      # (a file whose +0x18 is no warp table)
        return cache[int(row)]

    def place_names(self):
        """{row: the place's name} from a dialogue bank (string PLACE_BASE + row; S3: row 78's bank, PD: row 4's)"""
        if not hasattr(self, '_places'):
            try:
                f = self.src.row(PLACE_ROW[self.disc])['x5']; x5 = x5lib.X5(self.src.read(f), self.by[f]['name'])
                clean = lambda codes: re.sub(r'\{[^}]*\}', '', x5lib.codes_to_text(codes)).strip()
                base = PLACE_BASE[self.disc]
                self._places = {n: clean(x5.strings[base + n]) for n in range(self.src.nrows()) if base + n < len(x5.strings)}
            except Exception:
                self._places = {}
        return self._places


# ---- warp tables (header +0x18: words entry << 27 | guard << 15 | exit << 9 | scene, sections headed by a scene
# number, 0x1FF ends; X002 0x0602C6F8 takes the first word of the current scene's section for the exit whose guard
# flag is clear, 0xFFF none) ----
def warp_table(x1):
    """(offset, words with the closing 0x1FF) of a scene file's warp table; ValueError when +0x18 leads to none"""
    at = o = struct.unpack_from('>I', x1, 0x18)[0] - SCENE_BASE
    if not 0x40 <= at < len(x1): raise ValueError('no warp table')
    out = []
    while o + 4 <= len(x1):
        w = struct.unpack_from('>I', x1, o)[0]; o += 4; out.append(w)
        if w == 0x1FF: return at, out
    raise ValueError('no warp table (it runs past the file)')


def section(words, scene):
    """the words of a scene's section"""
    out, cur = [], None
    for w in words:
        if w & 0xFFFFFE00 == 0: cur = w; continue
        if cur == scene: out.append(w)
    return out


def fields(w): return ((w >> 9) & 0x3F, w & 0x1FF, w >> 27, (w >> 15) & 0xFFF)


def put_table(x1, words, where, top=SCENE_END):
    """the scene file with this warp table: in the old one's place when it is no longer, else below `top` (the top of
    the scene window) above the highest address the file's data points at (the scene's variables live past its end, so
    the file grows to reach the table; the zeros it brings in land on variables the scene sets up itself)"""
    x1 = bytearray(x1)
    at, old = warp_table(x1)
    data = b''.join(struct.pack('>I', w) for w in words)
    if len(words) <= len(old):
        x1[at:at + len(data)] = data
        return bytes(x1)
    reach = max([v for o in range(0, len(x1) - 3, 2) for v in [struct.unpack_from('>I', x1, o)[0]]
                 if SCENE_BASE <= v < SCENE_END], default=SCENE_BASE)
    start = (top - len(data)) & ~0xF
    low = max(reach, SCENE_BASE + len(x1))
    if start - low < VAR_MARGIN:
        raise ValueError(f'{where}: the scene has no room for a longer warp table (its data reaches {reach:08X}'
                         + (f', the row\'s other battles from {top:08X}' if top < SCENE_END else '') + ')'
                         + ('' if top < SCENE_END else ': lead the story in through another scene'))
    x1 += bytes(start - SCENE_BASE - len(x1)) + data
    struct.pack_into('>I', x1, 0x18, start)
    return bytes(x1)


def insert_words(x1, inserts, where):
    """warp words put among a scene's words for an exit: [(scene, exit, [words])], each list before the exit's first
    word without a guard (the story's own guarded words for it, a pending event or battle, keep going first), or at
    the end of the exit's words when they all have guards"""
    at, ws = warp_table(x1)
    ws = list(ws)
    for scene, exit_, new in inserts:
        cur, pos, last = None, None, None
        for i, v in enumerate(ws):
            if v & 0xFFFFFE00 == 0:
                if cur == scene: break                         # the section's end
                cur = v
                if cur == 0x1FF: break
                continue
            if cur != scene or fields(v)[0] != exit_: continue
            last = i
            if fields(v)[3] == 0xFFF: pos = i; break
        if pos is None and last is None: raise ValueError(f'{where}: scene {scene} has no exit {exit_}')
        pos = pos if pos is not None else last + 1
        ws[pos:pos] = new
    return put_table(x1, ws, where)


# ---- new battles: project "new" {row: {base, battle_id, from: {scene, exit}, lost: {scene, entry}, keep: [hook]}} ----
def hooks_of(src, base):
    """{hook: description} of a battle's story hooks that do something (each one that isn't an empty hook; the PD's
    scene C is Ghidra's drafts, so they aren't described yet)"""
    name, x1 = src.x1(base)
    out = {}
    for s in STORY_HOOKS:
        if x1[12 * s:12 * s + 4] != b'\xd0\x01\x40\x2b': continue
        t = struct.unpack_from('>I', x1, 12 * s + 8)[0] - SCENE_BASE
        if 0 <= t < len(x1) - 3 and x1[t:t + 4] != RET0: out[str(s)] = '(not described yet)'
    return out


def free_rows(disc, pj=None):
    used = (pj or load(disc)).get('new', {})
    return [r for r in FREE_ROWS.get(check_disc(disc), ()) if str(r) not in used]


def free_ids(disc, pj=None):
    taken = {nb['battle_id'] for nb in (pj or load(disc)).get('new', {}).values()}
    return [i for i in IDS.get(check_disc(disc), ()) if i not in taken]


def default_lost(src, scene, exit_):
    """where a lost or left new battle sends the force: back to the scene it came from, at the entry the scene it was
    heading for uses for the way back (else the first entry any warp gives that scene, else 0). Led in from a battle
    (one of its exits, its victory), where that battle's own defeat goes: going back would fight it again"""
    if src.src.row(int(scene))['chp']:
        d = next((w for w in src.words(scene) if w[0] == 2), None)
        if d: return {'scene': d[1], 'entry': d[2]}
    ws = [w for w in src.words(scene) if w[0] == exit_]
    if ws:
        back = [w for w in src.words(ws[0][1]) if w[1] == scene]
        if back: return {'scene': scene, 'entry': back[0][2]}
    for n in range(src.src.nrows()):
        back = [w for w in src.words(n) if w[1] == scene and n != scene]
        if back: return {'scene': scene, 'entry': back[0][2]}
    return {'scene': scene, 'entry': 0}


def way_in(disc, scene):
    """what the survey found for a scene as a way in: (usable, words)"""
    try: s = json.load(open(SCENES_JSON(disc), encoding='utf-8')).get(str(int(scene)))
    except OSError: s = None
    if not s: return True, 'not checked in the game'
    if str(s.get('canary', '')).startswith('written'): return False, f'the scene uses the top of its memory ({s["canary"]})'
    if s.get('room', 0) < VAR_MARGIN + 0x100: return False, 'the scene\'s data reaches the top of its memory'
    if s.get('canary') == 'kept': return True, 'checked in the game'
    return True, f'checked for a while only ({s.get("canary")})'


def set_options(disc, src, pj, nb, ch, key):
    """a new battle's settings from the page: "from" {scene, exit}, "lost" {scene, entry}, "keep" [hooks], "after" (a
    story flag before which the way in leads where it always did; 0 or none: from the start), "name" (its place
    name in the save files; empty: its base's). A row's later battles share its first's story hooks and place name"""
    row, entry = split_key(key)
    if entry > 1: ch = {k: v for k, v in ch.items() if k not in ('keep', 'name')}
    if ch.get('lost') and (int(ch['lost']['scene']) == row or str(int(ch['lost']['scene'])) in pj.get('new', {})):
        raise ValueError('lost or left, the force goes to one of the game\'s own scenes, not into a new battle\'s row')
    if 'from' in ch:
        scene, exit_ = int(ch['from']['scene']), int(ch['from']['exit'])
        if not any(w[0] == exit_ for w in src.words(scene)): raise ValueError(f'scene {scene} has no exit {exit_}')
        if str(scene) in pj.get('new', {}) or scene in FREE_ROWS.get(disc, ()): raise ValueError('lead in from one of the game\'s own scenes')
        ok, why = way_in(disc, scene)
        if not ok: raise ValueError(f'scene {scene} can\'t lead into a new battle: {why}')
        nb['from'] = {'scene': scene, 'exit': exit_}
    if ch.get('lost'):
        nb['lost'] = {'scene': int(ch['lost']['scene']), 'entry': int(ch['lost']['entry'])}; nb.pop('lost_auto', None)
    elif 'lost' in ch or 'lost' not in nb or nb.get('lost_auto'):         # back where it came from: follows "from"
        nb['lost'] = default_lost(src, nb['from']['scene'], nb['from']['exit']); nb['lost_auto'] = True
    if 'keep' in ch: nb['keep'] = sorted(int(k) for k in ch['keep'] if int(k) in STORY_HOOKS)
    if 'after' in ch:
        f = int(str(ch['after'] or 0), 0)
        if f and not 0 < f < 0xFFF: raise ValueError(f'"not before" takes a story flag 0x001-0xFFE ({f:#x})')
        if 0x100 <= f <= 0x1FF: raise ValueError(f'{f:#x} is one of the engine\'s own flags (0x100-0x1FF): take a story flag, '
                                                 'or a battle\'s won flag (0x380 + its id) for "after that battle"')
        if f and not any(w[0] == nb['from']['exit'] and w[3] == 0xFFF for w in src.words(nb['from']['scene'])):
            raise ValueError('this exit has no unconditional way to keep before the flag: pick another exit')
        if f: nb['after'] = f
        else: nb.pop('after', None)
    if 'name' in ch:
        name = (ch['name'] or '').strip()
        if name and (x5lib.codes_to_text(x5lib.text_to_codes(name)) != name or len(name) > 24):
            raise ValueError(f'place name "{name}": 24 characters at most, letters the game\'s font has')
        if name: nb['name'] = name
        else: nb.pop('name', None)


def row_battles(pj, row):
    """a row's new battles: [(entry, key, settings)] by entry (its first is entry 1)"""
    return sorted((split_key(k)[1], k, nb) for k, nb in pj.get('new', {}).items() if split_key(k)[0] == int(row))


def create_new(disc, src, row, base, ch):
    """a new battle in a free row: a copy of battle row `base`, led into from scene ch['from']['scene']'s exit
    ch['from']['exit'] until it is won (set_options for the rest). ch["share"]: one more battle in `row`, a row that
    has a new battle already (on its base's map and sprite sheet, entered by the next entry number); ch["copy"]: a
    battle's key whose unit edits it starts from. -> its key. The Premium Disc only: S1, S2 and S3 have their own
    battles edited, nothing added"""
    if check_disc(disc) not in NEW_DISCS: raise ValueError(f'new battles are made on the Premium Disc only; {disc}\'s own battles are edited')
    pj = load(disc)
    row, base = int(row), int(base)
    if ch.get('share'):
        first = pj.get('new', {}).get(str(row))
        if not first: raise ValueError(f'row {row} has no new battle to share: make one there first')
        base = first['base']
        used = {e for e, _, _ in row_battles(pj, row)}
        entry = next((e for e in range(2, ROW_ENTRIES + 1) if e not in used), None)
        if entry is None: raise ValueError(f'row {row} holds {ROW_ENTRIES} battles: a warp\'s entry number goes no higher')
    else:
        if row not in free_rows(disc, pj): raise ValueError(f'row {row} is not a free row of {disc} ({", ".join(map(str, free_rows(disc, pj)))})')
        if str(base) in pj.get('new', {}) or not src.src.row(base)['chp']: raise ValueError(f'row {base} is not one of the disc\'s battles')
        entry, first = 1, None
    ids = free_ids(disc, pj)
    if not ids: raise ValueError(f'no battle id left for a new battle (the {disc} has {len(IDS[disc])})')
    key = battle_key(row, entry)
    nb = {'base': base, 'battle_id': ids[0], 'keep': list(first.get('keep', [])) if first else []}
    set_options(disc, src, pj, nb, ch, key)
    if 'from' not in nb: raise ValueError('a new battle needs its way in (a scene and its exit)')
    pj.setdefault('new', {})[key] = nb
    cp = ch.get('copy') and pj['battles'].get(norm_key(ch['copy']), {}).get('battle')
    if cp: pj['battles'][key] = {'battle': json.loads(json.dumps(cp))}
    write(disc, pj)
    return dict(nb, key=key)


def update_new(disc, src, key, changes):
    """a new battle's settings changed (set_options)"""
    pj, key = load(disc), norm_key(key)
    nb = pj.get('new', {}).get(key)
    if not nb: raise ValueError(f'{key} is not a new battle')
    set_options(disc, src, pj, nb, changes, key)
    write(disc, pj)
    return nb


def delete_new(disc, key):
    """a new battle and its edits gone; a row's first takes the row's other battles with it"""
    pj, key = load(disc), norm_key(key)
    row, entry = split_key(key)
    for e, k, _ in row_battles(pj, row):
        if entry == 1 or k == key: pj['new'].pop(k, None); pj['battles'].pop(k, None)
    write(disc, pj)


def make_new(src, disc, row, nb, battle, script=None, appends=None, top=SCENE_END, entry=1):
    """a new battle's scene file and its scene table row (8 words); with a script, its events compiled in and its
    lines added to `appends` ({dialogue bank file id: [codes]}, the bank's new strings in order). What it adds above the
    base file's data (a moved warp table, its code) goes below `top` -> (x1, row, log, the lowest address it added at)"""
    where = f'{disc} new battle {battle_key(row, entry)}'
    name, x1 = src.x1(nb['base'])
    base_x1 = x1
    x1 = bytearray(x1)
    stubs = [12 * s + 8 for s in range(64) if x1[12 * s:12 * s + 4] == b'\xd0\x01\x40\x2b']
    ret0 = next((t for t in (struct.unpack_from('>I', x1, o)[0] for o in stubs)
                 if 0 <= t - SCENE_BASE < len(x1) - 3 and x1[t - SCENE_BASE:t - SCENE_BASE + 4] == RET0), None)
    off = []
    for s in STORY_HOOKS:
        if s in nb.get('keep', []) or x1[12 * s:12 * s + 4] != b'\xd0\x01\x40\x2b': continue
        t = struct.unpack_from('>I', x1, 12 * s + 8)[0] - SCENE_BASE
        if 0 <= t < len(x1) - 3 and x1[t:t + 4] == RET0: continue                  # nothing there already
        if ret0 is None: raise ValueError(f'{where}: the base file has no empty hook to point the story hooks at')
        struct.pack_into('>I', x1, 12 * s + 8, ret0); off.append(s)
    r, fronts = new_row(src, row, nb)
    if fronts:                                   # the force's front only: the others' monsters kept off the field
        tabs = dict(disc_tables(src.disc, bytes(x1)))
        for t in fronts[1:]:
            off_, n = tabs[t], struct.unpack_from('>h', x1, tabs[t])[0]
            # kept off as reserves no event calls in, and inert (slot +48 flag 0x40: X007 counts no such monster for
            # victory and passes it over in the turn order), keeping every unit's number: S2's X1BTL222 has kept hooks
            # that bring front-4 units in by number (with them taken out, x = -1, a hook moved a stale record instead)
            for i in range(n):
                so = off_ + 0x0A + 0x34 * i
                m = struct.unpack_from('>h', x1, so)[0]
                if m >= 0 and m != 0x5B:                 # (X019's tokens are monsters there too)
                    x1[so + 13] = (x1[so + 13] & 0x80) | RESERVE_OFF; x1[so + 15] = (x1[so + 15] & 0xF0) | 0xF
                    struct.pack_into('>H', x1, so + 48, struct.unpack_from('>H', x1, so + 48)[0] | 0x40)
        off.append(f'front {fronts[0]} only (tables {", ".join(map(str, fronts[1:]))} kept off)')
    x1, log = apply_battle(bytes(x1), battle or {}, disc, where)
    log = ([f'story hooks off: {", ".join(map(str, off))}'] if off else []) + log
    scene, exit_ = nb['from']['scene'], nb['from']['exit']
    win = [w for w in src.words(scene) if w[0] == exit_]
    lost = [build_scenes.warp_word(int(nb['lost']['entry']), d, int(nb['lost']['scene'])) for d in (2, 62)]
    words = [row] + [build_scenes.warp_word(en, 1, sc, g) for _, sc, en, g in win]
    if all(g != 0xFFF for _, _, _, g in win): words.append(lost[0] & ~(0x3F << 9) | 1 << 9)   # none sure to apply
    x1 = put_table(x1, words + lost + [0x1FF], where, top)
    at = struct.unpack_from('>I', x1, 0x18)[0]
    lo = at if SCENE_BASE + len(base_x1) <= at < top else top                    # (a table moved below `top`)
    sprites = sprite_plan(src, disc, base_x1, x1, r['chr'], r['unknown'], where)
    if sprites:
        r['unknown'] = 4                                    # mode 4: header slot 42's monsters' sets loaded
        log.append(f'sprites loaded beside the sheet: {", ".join(f"0x{m:X}" for m in sprites)}')
    ex = battle_extras(src, disc, base_x1, x1, battle or {}, where, sprites)
    x1, elog, lo = with_code(src, disc, r['x5'], x1, base_x1, script, ex, appends, where, lo)
    log += elog
    log.append(f'battle {nb["battle_id"]:#x}, a copy of row {nb["base"]} ({name}); won: as scene {scene} exit {exit_}; '
               f'lost: scene {nb["lost"]["scene"]} entry {nb["lost"]["entry"]}')
    return x1, [r[c] for c in build_scenes.COLS], log, lo


# ---- several battles in one row (docs/BATTLE_EDITOR_ORIGINAL.md "Several battles in one row"): the row's file is its
# first battle's; each later battle (entry 2, 3...) is built as its own file on the same base, what it adds above the
# base's data (a moved warp table, its code) below the battles before it, and kept as the bytes where its file differs
# from the row's (scenes/sdk/battle_row.c writes them over the file once, by the warp's entry number) ----
ROW_SLOTS = (0, 4, 18, 26, 42)       # the header slots that lead to the selector until a battle is chosen (42: S3, PD)
_CODE = {}                           # compiled blobs by their inputs (the page's fit report builds a row again and again)


def diff_runs(old, new, force=()):
    """the bytes where `new` differs from `old` (as long), runs a few bytes apart joined, and the (offset, count)
    ranges `force` always in: u16 offset, u16 count, the bytes (padded to even) per run, 0xFFFF after the last"""
    mark = bytearray(1 if a != b else 0 for a, b in zip(old, new))
    for a, n in force: mark[a:a + n] = b'\x01' * n
    runs, i = [], 0
    while i < len(mark):
        if not mark[i]: i += 1; continue
        j = i
        while j < len(mark) and (mark[j] or any(mark[j:j + 6])): j += 1
        runs.append((i, j)); i = j
    return b''.join(struct.pack('>HH', a, b - a) + bytes(new[a:b]) + bytes((b - a) & 1) for a, b in runs) + b'\xff\xff'


def row_code(disc, origin, battles, wrap):
    """scenes/sdk/battle_row.c for a row's battles [(entry, battle id, diff_runs bytes)] (the first is the default),
    linked at origin -> (blob, {slot: its function})"""
    key = (disc, origin, tuple(battles), tuple(wrap))
    if key in _CODE: return _CODE[key]
    import tempfile
    words, at = [], []
    for _, _, d in battles:
        at.append(len(words)); words += [struct.unpack_from('>H', d, o)[0] for o in range(0, len(d), 2)]
    h = ['#pragma once', f'#define ROW_GS 0x{gs_ptr(disc):08X}', f'#define ROW_BASE 0x{layout(disc)["base"]:08X}',
         f'#define ROW_N {len(battles)}',
         'static const s16 ROW_ENTRY[] = {' + ', '.join(str(e) for e, _, _ in battles) + '};',
         'static const s16 ROW_ID[] = {' + ', '.join(f'0x{i:X}' for _, i, _ in battles) + '};',
         'static const u16 ROW_AT[] = {' + ', '.join(map(str, at)) + '};',
         'static const u16 ROW_DIFF[] = {' + ', '.join(f'0x{w:X}' for w in words) + '};']
    h += [f'#define ROW_W{k} 0x{build_scenes.slot_word(disc, k):X}' for k in wrap]
    tmp = tempfile.mkdtemp(prefix='sf3row_')
    try:
        open(os.path.join(tmp, 'row_gen.h'), 'w').write('\n'.join(h) + '\n')
        ld = open(os.path.join(ROOT, 'scenes', 'sdk', 'scene.ld')).read().replace('@ORIGIN@', f'0x{origin:08X}')
        open(os.path.join(tmp, 'scene.ld'), 'w').write(ld)
        run, tool = build_scenes.run, build_scenes.tool
        libgcc = run([tool('gcc'), '-m2', '-mb', '-print-libgcc-file-name']).strip()
        elf = os.path.join(tmp, 'row.elf')
        run([tool('gcc')] + build_scenes.CFLAGS + ([f'-DSF3_{disc}'] if disc != 'S3' else [])
            + ['-I', os.path.join(ROOT, 'scenes', 'sdk'), '-I', tmp, os.path.join(ROOT, 'scenes', 'sdk', 'battle_row.c'),
               '-T', os.path.join(tmp, 'scene.ld'), '-o', elf, libgcc])
        run([tool('objcopy'), '-O', 'binary', '-j', '.text', elf, os.path.join(tmp, 'row.bin')])
        blob = open(os.path.join(tmp, 'row.bin'), 'rb').read()
        syms = {p_[2].lstrip('_'): int(p_[0], 16) for p_ in (l.split() for l in run([tool('nm'), elf]).splitlines()) if len(p_) == 3}
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    _CODE[key] = blob, {k: syms[f'row_slot_{k}'] for k in wrap}
    return _CODE[key]


def make_row(src, disc, row, members, appends=None):
    """a free row's new battles [(entry, settings, battle edits, script)], its first (entry 1) first: (the row's scene
    file, its scene table row, log lines, the bytes left free above the base's data). One battle: make_new's file.
    More: the first's file, each later battle's own additions below the ones before, the selector (battle_row.c) with
    each battle's bytes below them all. They share the first's base (map, sprite sheet), story hooks and place name"""
    first = members[0][1]
    B, base = layout(disc)['base'], first['base']
    name, base_x1 = src.x1(base)
    L, low = len(base_x1), max(data_top(base_x1, layout(disc)['base']), B + len(base_x1))
    parts, top, log, cols = [], SCENE_END, [], None
    for entry, nb, bt, sc in members:
        nb = dict(nb, base=base, keep=first.get('keep', []))
        x1, c, lg, lo = make_new(src, disc, row, nb, bt, sc, appends, top, entry)
        parts.append((entry, nb, x1, top, lo))
        log.append((f'{battle_key(row, entry)}: ' if len(members) > 1 else '') + ', '.join(lg))
        if cols is None: cols = c
        elif c[6] == 4: cols[6] = 4                     # (COLS[6], the mode: any battle's sprites make the row's 4)
        top = lo
    if len(parts) == 1: return parts[0][2], cols, log, top - low - VAR_MARGIN
    merged = bytearray(parts[0][2])
    for entry, nb, x1, hi, lo in parts[1:]:             # each battle's own warp table and code, where it was built
        if lo < hi:
            if len(merged) < hi - B: merged += bytes(hi - B - len(merged))
            merged[lo - B:hi - B] = x1[lo - B:hi - B]
    wrap = [k for k in ROW_SLOTS if (k != 42 or disc in SPRITE_AT)
            and base_x1[build_scenes.slot_word(disc, k) - 8:build_scenes.slot_word(disc, k) - 4] == b'\xd0\x01\x40\x2b']
    force = [(build_scenes.slot_word(disc, k), 4) for k in wrap]   # each battle's own target for the selector's slots
    runs = [(entry, nb['battle_id'], diff_runs(merged[:L], x1[:L], force)) for entry, nb, x1, _, _ in parts]
    blob, _ = row_code(disc, SCENE_END - 0x8000, runs, wrap)
    origin = (top - len(blob) - 0x10) & ~0xF
    if origin - low < VAR_MARGIN:
        raise ValueError(f'{disc} row {row}: its {len(parts)} battles don\'t fit: the last needs '
                         f'{low + VAR_MARGIN - origin} bytes more than the scene\'s memory has above its data')
    blob, slots = row_code(disc, origin, runs, wrap)
    if len(merged) < origin - B + len(blob): merged += bytes(origin - B + len(blob) - len(merged))
    merged[origin - B:origin - B + len(blob)] = blob
    for k, a in slots.items(): struct.pack_into('>I', merged, build_scenes.slot_word(disc, k), a)
    log.append(f'{len(parts)} battles by entry ({", ".join(str(p[0]) for p in parts)}): selector and their bytes '
               f'({sum(len(d) for _, _, d in runs)}) {len(blob)} bytes at {origin:#x}, {origin - low - VAR_MARGIN} free')
    return bytes(merged), cols, log, origin - low - VAR_MARGIN


def new_row(src, row, nb):
    """a new battle's scene table row (the base's columns, the free row's file, its id) and, when it plays its first
    front only, the base's fronts (else []). A battle of several fronts moves the force between them in its turn and
    action hooks (6, 8: ruins entrances, gates), which carry its story too: with both off, the other fronts' monsters
    would count for victory out of reach, so the copy keeps them off the field and its row is single-front (+12 = 0)"""
    r = dict(src.src.row(nb['base'])); r['x1'] = src.src.row(int(row))['x1']; r['chp'] = nb['battle_id']
    if {6, 8} & set(nb.get('keep', [])): return r, []
    fronts = [t for t, _ in disc_tables(src.disc, src.x1(nb['base'])[1]) if 1 <= t <= 4]
    if len(fronts) < 2: return r, []
    # modes 1-3 switch fronts (X007 0x06056D68); 4 is another thing (the sets header slot 42 lists, "What fits"), kept
    if r['unknown'] in (1, 2, 3): r['unknown'] = 0
    # the front kept is the force's own: a single-front battle is fought on the group's front (game state +0x102)
    main = FORCE_GROUP[src.disc] if FORCE_GROUP[src.disc] in fronts else fronts[0]
    return r, ([main] + [t for t in fronts if t != main]) if len(fronts) > 1 else []


# ---- a new battle's own story: its script (the scene editor's battle events, SCENE_EDITOR.md "Battle events")
# compiled as the SF3Sync build compiles a mixed bank's battle (build_scenes.battle_code: header slots 6, 8, 9, 10
# call the battle's own hook, then the events; "once" flags 0x360-0x37E, which no game battle uses and the engine
# clears when a battle loads), its lines added to the battle's dialogue bank. The code calls the engine through its
# modules' export slots only (scenes/sdk/sf3.h); what needs SF3Sync's cartridge is refused.
EVENT_DISCS = ('S3', 'PD', 'S2')   # the PD: S3's modules and export slots, its 1ST's addresses (sf3.h SF3_PD); S2: its
                                   # module bases, 1ST's addresses and X022's renumbered slots (sf3.h SF3_S2)
EVENT_BANK = {'S3': 0, 'PD': 3, 'S2': 2, 'S1': 1}    # the flag names of the disc (tools/text/flagindex)
NOT_ON_ORIGINALS = {'complete_save': 'a Gaiden\'s complete save', 'leave': 'a character leaving the force'}


LACKS = {'sf3_not_on_S2_actor_tints': 'actor tints ([A tints X])', 'sf3_not_on_S2_camera_rig': 'the camera rig and object moves (camera glides)',
         'sf3_not_on_S2_depot': "the force's storage (depot)"}


def compile_error(where, e):
    """build_scenes' compile error as the editor says it: an engine call the disc lacks (sf3.h's link symbols) by name"""
    lacks = sorted({w for k, w in LACKS.items() if k in str(e)})
    if lacks: return ValueError(f"{where}: the script needs {', '.join(lacks)}, which Scenario 2's engine doesn't have")
    return ValueError(f'{where}: {e}')


def battle_events(src, disc, script, x5, where):
    """a battle script -> (hooks, C source, [(label, codes)]): build_scenes.battle_script with the disc's own speakers
    (characters 0-59 of its dialogue bank) and items, and without what needs the cartridge"""
    if disc not in EVENT_DISCS: raise ValueError(f'{where}: battle events are built for {", ".join(EVENT_DISCS)} only so far')
    import screenplay, flagindex
    names = {}
    for c in range(60):
        if 0x13A + c < len(x5.strings):
            t = re.sub(r'\{[^}]*\}', '', x5lib.codes_to_text(x5.strings[0x13A + c])).strip()
            if t: names.setdefault(t.lower(), c)
    sc = screenplay.parse(script, {}, names, names=flagindex.names_for(EVENT_BANK[disc]),
                          items=build_scenes.item_names() if screenplay.needs_items(script) else None)
    if sc.errors: raise ValueError(f'{where}: the script:\n' + '\n'.join(f'  line {l}: {m}' for l, m in sc.errors))
    if not sc.events: return {}, None, []                # comments only: nothing to build
    bad = [e for e in sc.events if e['kind'] not in ('battle_start', 'after_action', 'unit_falls', 'victory', 'defeat', 'event')]
    if bad: raise ValueError(f'{where}: line {bad[0]["line"]}: a battle takes battle events (on battle start, after each '
                             f'action, when NAME falls, on victory, on defeat) and named events, not {bad[0]["kind"]}')
    for e in sc.events:
        for st in screenplay.walk_steps(e['body']):
            if st['op'] in NOT_ON_ORIGINALS:
                raise ValueError(f'{where}: line {st["line"]}: {NOT_ON_ORIGINALS[st["op"]]} needs SF3Sync, not an original disc')
            if st['op'] in ('shop', 'forge', 'room_event'):
                raise ValueError(f'{where}: line {st["line"]}: shops and room events are for field scenes, not battles')
            if st['op'] in ('give', 'take', 'depot') and st.get('item', 0) > 0xFF:
                raise ValueError(f'{where}: line {st["line"]}: item 0x{st["item"]:X} is not one of the disc\'s')
    msgs, c_src = screenplay.c_source(sc, path='script.sfs', battle=True)
    hooks = screenplay.battle_hooks(sc)
    hooks['arrive'] = [(s['a'].value, s['line']) for e in sc.events for s in screenplay.walk_steps(e['body'])
                       if s['op'] == 'arrive' and s['a'] is not None and s['a'].kind in ('actor', 'char')]
    return hooks, c_src, [(lab, build_scenes.message_codes(lines)) for lab, lines in msgs]


def data_top(x1, base=SCENE_BASE):
    """the highest address in the scene window a file's data points at (its variables reach at least there)"""
    return max([v for o in range(0, len(x1) - 3, 2) for v in [struct.unpack_from('>I', x1, o)[0]]
                if base <= v < SCENE_END], default=base)


def add_events(x1, base_x1, hooks, c_src, msg_defs, where, extras=None, disc='S3', top=SCENE_END):
    """the compiled events (and extras) placed below `top` (the top of the scene window, a warp table moved below it
    taken into account), above the battle's variables (as put_table); header slots 6, 8, 9, 10 (with extras 0, 11, 27,
    with sprites 42) pointed at them -> (x1, log, the code's address)"""
    name = where
    x1 = bytearray(x1)
    def code(origin):
        import hashlib
        key = (hashlib.sha1(bytes(x1)).hexdigest(), repr(hooks), c_src, repr(msg_defs), origin, repr(extras), disc)
        if key not in _CODE: _CODE[key] = build_scenes.battle_code(name, bytes(x1), hooks, c_src, msg_defs, False, origin, extras, disc)
        if len(_CODE) > 200: _CODE.pop(next(iter(_CODE)))
        return _CODE[key]
    blob, _, _ = code(SCENE_END - 0x8000)                                      # its size
    B = layout(disc)['base']                                                  # (S1's scenes load at 0x0605F000)
    table_at = struct.unpack_from('>I', x1, 0x18)[0] if disc != 'S1' else 0  # (S1's +0x18 is P: no warps in its files)
    ceiling = table_at if B + len(base_x1) <= table_at < top else top        # a moved table sits at the top
    origin = (ceiling - len(blob) - 0x10) & ~0xFF
    low = max(data_top(base_x1, B), B + len(base_x1))
    if origin - low < VAR_MARGIN:
        raise ValueError(f'{where}: no room for the battle\'s code ({len(blob)} bytes) above its data ({low:08X})'
                         + (f' below the row\'s other battles ({top:08X})' if top < SCENE_END else '')
                         + ': shorten the script')
    blob, slots, clog = code(origin)
    if len(x1) < origin - B: x1 += bytes(origin - B - len(x1))
    end = origin - B + len(blob)
    if len(x1) < end: x1 += bytes(end - len(x1))
    x1[origin - B:end] = blob
    for k, a in slots.items(): struct.pack_into('>I', x1, build_scenes.slot_word(disc, k), a)
    return bytes(x1), [f'code {len(blob)} bytes at {origin:#x}: ' + ', '.join(clog)], origin


# ---- a battle's extras (scenes/sdk/battle_extras.c, compiled by build_scenes.battle_code): monsters with stats of
# their own, the light (the screen's tint, the map light's brightness, tint and direction) and the weather (rain,
# snow, a storm). The code calls only X002's exports 11/12 and the addresses build_scenes.EXTRAS_AT gives for the disc
EXTRAS_DISCS = tuple(build_scenes.EXTRAS_AT)     # all four (S1's addresses, header slots and window its own)


def monster_rows(src):
    """the disc's monster rows (X019: +0 points at 76-byte rows, a record's +16 on): {id: bytes}"""
    if '_mrows' not in src.__dict__:
        e = next((e for e in src.files if e['name'] == 'X019.BIN'), None)
        x = src.iso.read(e['lba'], e['size']) if e else b''
        p = struct.unpack_from('>I', x, 0)[0] - 0x060A0000 if x else 0
        src._mrows = {m: x[p + 76 * m:p + 76 * m + 76] for m in range(max(0, (len(x) - p) // 76))} if x else {}
    return src._mrows


def with_code(src, disc, x5f, x1, base_x1, script, ex, appends, where, top=SCENE_END):
    """a battle file with its script's events (and its extras, battle_extras) compiled in, below `top` (the top of the
    scene window): (x1, log, the lowest address used: the code's, else `top`). The script's lines go after the dialogue
    bank's own strings (`appends`: {bank file id: [codes]}, each bank's new strings in order, which build_files writes)"""
    log, done, lo = [], False, top
    if script and script.strip():
        x5 = x5lib.X5(src.src.read(x5f), src.by[x5f]['name'])
        hooks, c_src, msgs = battle_events(src, disc, script, x5, where)
        if c_src:
            res = build_scenes.reserve_units(bytes(x1))
            for v, line in hooks.get('arrive', []):
                if v not in res:
                    raise ValueError(f'{where}: script line {line}: unit 0x{v:X} is not a reinforcement (tick "a reinforcement" '
                                     f'on its slot); reserves here: {", ".join(f"0x{u:X}" for u in sorted(res)) or "none"}')
            appends = appends if appends is not None else {}
            first = len(x5.strings) + len(appends.get(x5f, []))
            try:
                x1, elog, lo = add_events(bytes(x1), base_x1, hooks, c_src, [(lab, first + i) for i, (lab, _) in enumerate(msgs)],
                                          where, ex, disc, top)
            except SystemExit as e:                  # build_scenes' compile errors
                raise compile_error(where, e)
            done = True
            appends.setdefault(x5f, []).extend(c for _, c in msgs)
            log += elog + ([f'{len(msgs)} lines from 0x{first:X} in {src.by[x5f]["name"]}'] if msgs else [])
    if ex and not done:
        try:
            x1, elog, lo = add_events(bytes(x1), base_x1, None, None, [], where, ex, disc, top)
        except SystemExit as e:
            raise compile_error(where, e)
        log += elog
    return x1, log, lo


def battle_extras(src, disc, base_x1, x1, bt, where, sprites=()):
    """a battle's extras for build_scenes.extras_header (or None): the units with stats of their own ("stats" on a
    "slots" entry or an "add" entry: {level, hp, mp, attack, defence, agility, move, luck}, each the number the unit
    shows on Normal; numbered as X012 deploys them, on the edited file), "light" {screen: [r, g, b] (the colour the
    screen fades in to, -255..255), level (the map light's brightness, percent), tint: [r, g, b] (added to its colours,
    -31..31), angles: [about x, about y] (degrees)}, "weather" (rain, snow, storm) and the monsters whose sprite sets
    the row loads (sprite_plan: header slot 42)"""
    num = lambda v: int(str(v), 0)
    li, weather = bt.get('light') or {}, bt.get('weather') or None
    if weather not in build_scenes.WEATHER: raise ValueError(f'{where}: weather "{weather}" (rain, snow or storm)')
    slots = {}
    for k, v in (bt.get('slots') or {}).items():
        t_, s_ = str(k).split(':'); slots[(int(t_), int(s_))] = v if isinstance(v, dict) else {}
    base_n = {t: struct.unpack_from('>h', base_x1, off)[0] for t, off in disc_tables(disc, base_x1)}
    added, cnt = {}, dict(base_n)
    for a in bt.get('add', []):                      # apply_battle puts them after each table's slots, in order
        t = num(a.get('table', next(iter(base_n))))
        added[(t, cnt[t])] = a; cnt[t] += 1
    rows, stats, u = monster_rows(src), [], 0x80
    for t, off in disc_tables(disc, x1):
        for i in range(struct.unpack_from('>h', x1, off)[0]):
            so = off + 0x0A + 0x34 * i
            m, x = struct.unpack_from('>hh', x1, so)
            if m < 0 or m == 0x5B or x == -1: continue
            st = ((added.get((t, i)) if i >= base_n.get(t, 0) else slots.get((t, i))) or {}).get('stats') or {}
            st = {k: v for k, v in st.items() if v not in (None, '')}
            if st:
                w = f'{where}: unit 0x{u:X} (table {t} slot {i})'
                row = rows.get(m)
                if not row or len(row) < 9: raise ValueError(f'{w}: monster 0x{m:X} has no row in X019')
                own = [struct.unpack_from('>H', row, 0)[0], row[2], row[4], row[5], row[6], row[7], row[8]]
                for k, v in st.items():
                    if k not in build_scenes.STAT_TOP: raise ValueError(f'{w}: "stats" has no "{k}"')
                    if not (1 if k in ('hp', 'level') else 0) <= num(v) <= build_scenes.STAT_TOP[k]:
                        raise ValueError(f'{w}: {k} {v} (0-{build_scenes.STAT_TOP[k]})')
                d = [num(st[k]) - own[j] if k in st else 0 for j, k in enumerate(build_scenes.STAT_KEYS)]
                lv = num(st['level']) if 'level' in st and num(st['level']) != row[3] else 0
                if lv or any(d): stats.append((u, m, lv, d))
            u += 1
    def trio(v, lo, hi, what):
        if v in (None, '', [0, 0, 0]): return None
        if not (isinstance(v, (list, tuple)) and len(v) == 3) or not all(lo <= num(c) <= hi for c in v):
            raise ValueError(f'{where}: light "{what}" is three numbers {lo}..{hi}')
        return tuple(num(c) for c in v)
    screen = trio(li.get('screen'), -255, 255, 'screen')
    tint, level = trio(li.get('tint'), -31, 31, 'tint'), num(li.get('level', 100) or 100)
    if not 0 <= level <= 200: raise ValueError(f'{where}: light "level" {level} (percent, 0-200)')
    ang = li.get('angles')
    if ang not in (None, '', []):
        if not (isinstance(ang, (list, tuple)) and len(ang) == 2): raise ValueError(f'{where}: light "angles" is two numbers (degrees)')
        ang = tuple(((round(float(a) * 65536 / 360) + 0x8000) & 0xFFFF) - 0x8000 for a in ang)
    else: ang = None
    light = {'level': level, 'tint': tint or (0, 0, 0), 'angles': ang} if (level != 100 or tint or ang) else None
    if not (stats or screen or light or build_scenes.WEATHER[weather] or sprites): return None
    if disc not in EXTRAS_DISCS: raise ValueError(f'{where}: units\' own stats, light and weather are built for '
                                                  f'{", ".join(EXTRAS_DISCS)} so far')
    return {'stats': stats, 'screen': screen, 'light': light, 'weather': weather, 'sprites': list(sprites)}


def detour_words(src, row, nb, entry=BATTLE_ENTRY):
    """the words a new battle puts among its way in's: into the battle (its row, its entry) while its won flag is
    clear; with "after" (a story flag) the exit's usual way first, while that flag is clear"""
    out = []
    if nb.get('after'):
        plain = next((w for w in src.words(nb['from']['scene']) if w[0] == nb['from']['exit'] and w[3] == 0xFFF), None)
        if plain: out.append(build_scenes.warp_word(plain[2], plain[0], plain[1], int(nb['after'])))
    out.append(build_scenes.warp_word(entry, nb['from']['exit'], int(row), 0x380 + (nb['battle_id'] & 0x7F)))
    return out


def apply_battle(x1, bt, disc, where):
    """the edits of one battle on its scene file: (new bytes, log lines)"""
    x1, log = bytearray(x1), []
    def own(spec, what):
        m = re.fullmatch(r'(\w+):(0x[0-9a-fA-F]+|\d+)', str(spec).strip())
        if not m: raise ValueError(f'{where}: {what}: monster "{spec}" (expected {disc}:0x..)')
        if m.group(1) != disc: raise ValueError(f'{where}: {what}: {spec} is not a {disc} monster (an original disc has its own only)')
        return int(m.group(2), 0)
    num = lambda v: int(str(v), 0)
    swap = {num(k): own(v, f'"enemies" {k}') for k, v in bt.get('enemies', {}).items()}
    slots = {}
    for k, v in bt.get('slots', {}).items():
        t_, s_ = str(k).split(':')
        slots[(int(t_), int(s_))] = v if isinstance(v, dict) else {'monster': v}
    tabs = dict(disc_tables(disc, x1))
    most = 52                                         # (S1's tables hold 72, but its AI edits go through S3's shape)
    for k, a in enumerate(bt.get('add', [])):           # after each table's slots, in order (unit numbers follow)
        t = num(a.get('table', next(iter(tabs))))
        if t not in tabs: raise ValueError(f'{where}: "add" {k}: the battle has no table {t}')
        off = tabs[t]; n = struct.unpack_from('>h', x1, off)[0]
        if n >= most: raise ValueError(f'{where}: "add" {k}: table {t} has {most} slots already')
        so = off + 0x0A + 0x34 * n
        sl = lambda i: struct.unpack_from('>h', x1, off + 0x0A + 0x34 * i)[0]
        if a.get('force'):                               # a force place: a copy of the table's first one
            src = next((off + 0x0A + 0x34 * i for i in range(n) if sl(i) == -1), None)
            if src is None: raise ValueError(f'{where}: "add" {k}: table {t} has no force place to copy')
            x1[so:so + 0x34] = x1[src:src + 0x34]
            struct.pack_into('>hh', x1, so + 2, num(a['x']), num(a['y']))
            if 'facing' in a: x1[so + 16] = (x1[so + 16] & 0x1F) | facing_bits(a['facing'], f'{where}: "add" {k}')
            struct.pack_into('>h', x1, off, n + 1); log.append(f'{t}:{n} force place added'); continue
        if a.get('like'):
            lt, ls = (int(x) for x in str(a['like']).split(':')); src = tabs[lt] + 0x0A + 0x34 * ls
        else:
            src = next((off + 0x0A + 0x34 * i for i in range(n) if sl(i) >= 0 and sl(i) not in TOKENS), None)
            if src is None: raise ValueError(f'{where}: "add" {k}: table {t} has no monster slot to copy (give "like")')
        mid = own(a['monster'], f'"add" {k}')
        if mid == BARREL: raise ValueError(f'{where}: "add" {k}: barrels need battle code, not built for original discs yet')
        x1[so:so + 0x34] = x1[src:src + 0x34]
        struct.pack_into('>hhh', x1, so, mid, num(a['x']), num(a['y']))
        if 'item' in a: struct.pack_into('>hh', x1, so + 6, num(a['item']), 1)    # held, dropped when it falls
        if 'ai' in a: ai_edit(disc, x1, off, so, a['ai'], f'{where}: "add" {k}')
        if any(q in a for q in ('still', 'until_flag', 'favours', 'revenge')): apply_ai_extras(x1, so, a, f'{where}: "add" {k}')
        if a.get('reserve'): x1[so + 13] = (x1[so + 13] & 0x80) | 2
        if a.get('ally'): x1[so + 17] = 0
        if 'facing' in a: x1[so + 16] = (x1[so + 16] & 0x1F) | facing_bits(a['facing'], f'{where}: "add" {k}')
        struct.pack_into('>h', x1, off, n + 1); log.append(f'{t}:{n} added {mid:#x}')
    done = set()
    for t, off in disc_tables(disc, x1):
        for i in range(struct.unpack_from('>h', x1, off)[0]):
            so = off + 0x0A + 0x34 * i
            m = struct.unpack_from('>h', x1, so)[0]
            v = slots.get((t, i))
            if v is not None:
                done.add((t, i))
                if v.get('remove') and m == -1:          # a force place taken away: X012 skips x = -1
                    struct.pack_into('>h', x1, so + 2, -1); log.append(f'{t}:{i} force place taken away')
                elif v.get('remove'):
                    if m < 0 or m in TOKENS: raise ValueError(f'{where}: "slots" {t}:{i}: only monster slots and force places can be removed')
                    x1[so + 13] = (x1[so + 13] & 0x80) | RESERVE_OFF; x1[so + 15] = (x1[so + 15] & 0xF0) | 0xF
                    log.append(f'{t}:{i} kept off the field')
                else:
                    struct.pack_into('>hh', x1, so + 2, num(v.get('x', struct.unpack_from('>h', x1, so + 2)[0])),
                                     num(v.get('y', struct.unpack_from('>h', x1, so + 4)[0])))
                if 'ai' in v: ai_edit(disc, x1, off, so, v['ai'], f'{where}: "slots" {t}:{i}'); log.append(f'{t}:{i} AI')
                if any(q in v for q in ('still', 'until_flag', 'favours', 'revenge')):
                    log.append(f'{t}:{i} ' + ', '.join(apply_ai_extras(x1, so, v, f'{where}: "slots" {t}:{i}')))
                if v.get('reserve'): x1[so + 13] = (x1[so + 13] & 0x80) | 2; log.append(f'{t}:{i} reserve')
                if v.get('ally'): x1[so + 17] = 0; log.append(f'{t}:{i} ally')
                if 'facing' in v:
                    x1[so + 16] = (x1[so + 16] & 0x1F) | facing_bits(v['facing'], f'{where}: "slots" {t}:{i}'); log.append(f'{t}:{i} facing')
            if m < 0 or m in TOKENS: continue
            new = own(v['monster'], f'"slots" {t}:{i}') if v and v.get('monster') else swap.get(m)
            if new is not None and new != m:
                if new == BARREL: raise ValueError(f'{where}: {t}:{i}: barrels need battle code, not built for original discs yet')
                struct.pack_into('>h', x1, so, new); log.append(f'{t}:{i} {m:#x}->{new:#x}')
    for k in set(slots) - done: raise ValueError(f'{where}: "slots" {k[0]}:{k[1]}: no slot there')
    n = unit_count(disc, x1)
    if n > MONSTER_UNITS:
        raise ValueError(f'{where}: {n} monster units; the engine has {MONSTER_UNITS} records for them (0x80-0xBB): '
                         'take some away (a monster kept off the field still has its number)')
    return bytes(x1), log


MONSTER_UNITS = 60          # unit records 0x80-0xBB (X012 numbers the tables' monsters in order, 0x0607FF30)


def unit_count(disc, x1):
    """the monster units X012 numbers in a battle file (slots with a monster and a cell: build_scenes.reserve_units)"""
    n = 0
    for t, off in disc_tables(disc, x1):
        for i in range(struct.unpack_from('>h', x1, off)[0]):
            m, x = struct.unpack_from('>hh', x1, off + 0x0A + 0x34 * i)
            if m >= 0 and m != 0x5B and x != -1: n += 1
    return n


def fit(disc, src, key, battle=None, script=None, map_edits=None):
    """what fits, for the page: a battle as it is being edited (`battle`, `script`, `map_edits`: the page's, unsaved;
    None: the project's) against the engine's counts (monster units, slots, force places), its sprites against its sheet,
    its row's memory (a new battle: the row's battles built; a game battle: the room its code has), the rows and ids
    left, and what its row's own map costs (map_report)"""
    pj, key = json.loads(json.dumps(load(disc))), norm_key(key)
    row, entry = split_key(key)
    if battle is not None or script is not None:
        b = pj['battles'].setdefault(key, {'battle': {}})
        if battle is not None: b['battle'] = battle
        if script is not None: b['script'] = script
    nb = pj.get('new', {}).get(key)
    first = pj.get('new', {}).get(str(row)) if nb else None
    base = first['base'] if nb else row
    name, base_x1 = src.x1(base)
    B, problems = layout(disc)['base'], []
    bt = pj['battles'].get(key, {}).get('battle') or {}
    try: x1 = apply_battle(base_x1, bt, disc, key)[0]
    except ValueError as e: x1 = base_x1; problems.append(str(e))
    tabs, force = [], 0
    for t, off in disc_tables(disc, x1):
        n = struct.unpack_from('>h', x1, off)[0]
        tabs.append({'table': t, 'slots': n, 'max': 52})
        force += sum(1 for i in range(n) if struct.unpack_from('>hh', x1, off + 0x0A + 0x34 * i) [0] == -1
                     and struct.unpack_from('>h', x1, off + 0x0C + 0x34 * i)[0] != -1)
    cols = new_row(src, row, first)[0] if nb else src.src.row(row)
    sp = sprite_report(src, disc, cols['chr'], cols['unknown'], base_x1, x1)
    try: sprite_plan(src, disc, base_x1, x1, cols['chr'], cols['unknown'], key)
    except ValueError as e: problems.append(str(e))
    low = max(data_top(base_x1, B), B + len(base_x1))
    mem = {'window': SCENE_END - SCENE_BASE, 'data': low - B, 'room': SCENE_END - low - VAR_MARGIN, 'free': None,
           'battle': sum(0x0A + 0x34 * t['slots'] for t in tabs) + 0x40}   # a battle here with every unit changed
    try:
        if nb:
            mem['free'] = make_row(src, disc, row, [(e, n_, pj['battles'].get(k, {}).get('battle'), pj['battles'].get(k, {}).get('script'))
                                                    for e, k, n_ in row_battles(pj, row)], {})[3]
        else:
            r = src.src.row(row)
            ex = battle_extras(src, disc, base_x1, x1, bt, key, sprite_plan(src, disc, base_x1, x1, r['chr'], r['unknown'], key))
            mem['free'] = with_code(src, disc, r['x5'], x1, base_x1, pj['battles'].get(key, {}).get('script'), ex, {}, key)[2] - low - VAR_MARGIN
    except ValueError as e: problems.append(str(e))
    medits = pj.get('maps', {}).get(map_row(key), {}) if map_edits is None else map_edits
    paint = map_report(src, disc, pj, row, cols['mpd'], medits)
    problems += paint['problems']
    return {'key': key, 'base': base, 'file': name, 'map': src.by.get(cols['mpd'], {}).get('name'), 'new': bool(nb), 'paint': paint,
            'units': {'monsters': unit_count(disc, x1), 'max': MONSTER_UNITS, 'tables': tabs, 'force': force, 'force_max': 12},
            'sprites': sp, 'memory': mem, 'problems': problems,
            'row_battles': [{'key': k, 'entry': e, 'battle_id': n_['battle_id']} for e, k, n_ in row_battles(pj, row)] if nb else [],
            'adds': disc in NEW_DISCS, 'rows_free': len(free_rows(disc, pj)), 'ids_free': len(free_ids(disc, pj)),
            'events': disc in EVENT_DISCS}


def image_prefix(disc): return os.path.join(os.environ.get('SF3_ORIG_OUT') or os.path.join(WORK, 'original'), disc, f'{disc} edited')


def build_files(disc, src=None):
    """every scene file (and X002) the project changes: ({name: bytes}, log lines)"""
    src, pj, out = src or Source(disc), load(disc), []
    files, new, coded = {}, pj.get('new', {}), {}
    appends = {}                                          # dialogue bank -> the scripts' lines
    x002 = bytearray(src.src.x002)
    T = TABLE[disc][0]
    for row, b in sorted(pj['battles'].items(), key=lambda kv: split_key(kv[0])):
        if row in new: continue                           # a new battle's edits go on its copy below
        name, x1 = src.x1(int(row))
        base_x1, x1 = x1, files.get(name, x1)             # rows sharing a scene file: their edits in turn
        where = f'{disc} row {row} ({name})'
        data, log = apply_battle(x1, b['battle'], disc, where)
        r = src.src.row(int(row))
        sprites = sprite_plan(src, disc, base_x1, data, r['chr'], r['unknown'], where)
        if sprites:                                       # mode 4 on every row the file plays (0 or 4 already)
            for n in range(src.src.nrows()):
                rn = src.src.row(n)
                if rn['x1'] != r['x1']: continue
                if rn['unknown'] not in (0, 4):
                    raise ValueError(f'{where}: row {n} plays this file in mode {rn["unknown"]} (fronts): it can\'t load '
                                     f'the sprites of {", ".join(f"0x{m:X}" for m in sprites)}')
                struct.pack_into('>H', x002, T + 16 * n + 12, 4)
            log.append(f'sprites loaded beside the sheet: {", ".join(f"0x{m:X}" for m in sprites)}')
        ex = battle_extras(src, disc, base_x1, data, b['battle'], where, sprites)
        data, elog, _ = with_code(src, disc, r['x5'], data, base_x1, b.get('script'), ex, appends, where)
        if elog:                                          # (the code sits at the window's top: once a file)
            if name in coded: raise ValueError(f'{disc} rows {coded[name]} and {row} share {name}: give a script, stats, '
                                               f'light, weather or monsters from off its sheet on one of them (they are one battle file)')
            coded[name] = row
        log += elog
        files[name] = data
        out.append(f'row {row} {name}: ' + (', '.join(log) or 'no change'))
    if new and disc not in NEW_DISCS:
        raise ValueError(f'the {disc} project has new battles ({", ".join(sorted(new))}): new battles are made on the Premium '
                         f'Disc only; delete them from original/{disc}/battles.json ("new")')
    if new:
        links = {}                                        # scene file -> [(scene, exit, detour word)]
        for row in sorted({split_key(k)[0] for k in new}):
            bs = row_battles(pj, row)
            if bs[0][0] != 1: raise ValueError(f'{disc} row {row}: its first battle is missing (delete the others, or make one)')
            name = src.file(row)[0]
            data, cols, log, free = make_row(src, disc, row, [(e, nb, pj['battles'].get(k, {}).get('battle'),
                                                               pj['battles'].get(k, {}).get('script')) for e, k, nb in bs], appends)
            files[name] = data
            struct.pack_into('>8H', x002, T + 16 * row, *cols)
            for e, k, nb in bs:
                sc = nb['from']['scene']
                ok, why = way_in(disc, sc)
                if not ok: raise ValueError(f'new battle {k}: scene {sc} can\'t lead into it ({why}): pick another way in')
                links.setdefault(src.file(sc)[0], []).append((sc, nb['from']['exit'], detour_words(src, row, nb, e)))
            out.append(f'row {row} {name}: new battle{"s" if len(bs) > 1 else ""}: ' + '; '.join(log))
        for name, ins in links.items():
            x1 = files.get(name) or src.iso.read(*next((e['lba'], e['size']) for e in src.files if e['name'] == name))
            files[name] = insert_words(x1, ins, f'{disc} {name}')
            out.append(f'{name}: ' + '; '.join(f'scene {s} exit {e} leads into row {w[-1] & 0x1FF}'
                                               + (f' entry {w[-1] >> 27}' if w[-1] >> 27 != BATTLE_ENTRY else '')
                                               + ' until its battle is won' for s, e, w in ins))
    files.update(map_copies(src, disc, pj, x002, out))    # the painted rows' own maps (added files)
    if bytes(x002) != src.src.x002: files['X002.BIN'] = bytes(x002)
    if new or appends: files.update(place_banks(src, new, out, appends))
    return files, out


def changed_rows(src, x002):
    """{row: 16 bytes} of the scene table rows a built X002 changes"""
    if not x002: return {}
    T, n = TABLE[src.disc]
    return {r: bytes(x002[T + 16 * r:T + 16 * r + 16]) for r in range(n)
            if x002[T + 16 * r:T + 16 * r + 16] != src.src.x002[T + 16 * r:T + 16 * r + 16]}


def place_names_codes(src, nb, x5):
    """a new battle's place name in a dialogue bank: its own ("name"), else its base's"""
    if nb.get('name'): return x5lib.text_to_codes(nb['name'])
    return x5.strings[PLACE_BASE[src.disc] + nb['base']]


def place_banks(src, new, out, appends=None):
    """every dialogue bank with the new battles' place names (string PLACE_BASE + row: the save files list the scene a
    battle was saved in by it, X032 0x0608B948; the rows' own are the developer rooms' "Polygon Character Test"...),
    and the new battles' lines after a bank's own strings (`appends`)"""
    files, base, appends = {}, PLACE_BASE[src.disc], appends or {}
    for f in sorted({src.src.row(n)['x5'] for n in range(src.src.nrows())}):
        if f not in src.by: continue
        e = src.by[f]
        x5 = x5lib.X5(src.iso.read(e['lba'], e['size']), e['name'])
        strings = list(x5.strings) + [list(c) for c in appends.get(f, [])]
        for key, nb in new.items():                      # (a row's first battle names it)
            row, entry = split_key(key)
            if entry == 1 and base + row < len(x5.strings): strings[base + row] = place_names_codes(src, nb, x5)
        if strings == x5.strings: continue
        data = x5lib.encode(strings, x5.font_base, getattr(x5, 'font_kanji', b''))
        if len(data) > x5lib.X5_RAM_LIMIT:
            raise ValueError(f'{e["name"]}: {len(data)} bytes with the new place names and lines (0x10000 at most): shorten the script')
        files[e['name']] = data
    if files: out.append(f'place names: {len(files)} dialogue banks')
    return files


# discs whose Run in game states take no scene request: the game's own next scene change is caught and its scene word
# made the row's. PD: battle prep's YES sets row 4 for its first battle (X1BTLPRE's code, not its warps); S1: the
# opening (STATES['S1'], row 39 X1OP102, a new game on the player's disc) leaves for row 40 by itself
SWITCH = {'PD': ('to', 4), 'S1': ('from', 39)}


def enter_switch(h, disc, row, entry=1, frames=6000):
    """the disc from its STATES state to a row (SWITCH): confirm pressed on, and the frame the game sets its next scene
    the scene word becomes the row's (X002 then loads the row's files); lines tapped through until a battle has its id
    (game state +0x18) or a non-battle row's file is in. True when the row is reached"""
    gs = h.r32(gs_ptr(disc))
    scene = lambda: struct.unpack('>H', h.read(gs + 0x10, 2))[0]
    kind, at = SWITCH[disc]
    h.hold('B', 6, 10)
    switched = kind == 'to' and row == at
    for f in range(frames):
        h.run(1)
        if not switched and (scene() == at if kind == 'to' else scene() != at):
            h.write(gs + 0x10, struct.pack('>HH', row, entry)); switched = True
        if not switched and kind == 'from' and f % 30 == 0: h.hold('B', 4, 4)
        if switched and f % 60 == 0:
            if struct.unpack('>h', h.read(gs + 0x18, 2))[0] > 0 and scene() == row: return True
            if scene() == row and h.read(layout(disc)['base'], 4) == b'\xd0\x01\x40\x2b' and f > 600: return True
            h.hold('B', 6, 10)
    return False


def enter_pd(h, row, entry=1, frames=6000): return enter_switch(h, 'PD', row, entry, frames)


def table_rows(disc, src=None):
    """{row: its 16 bytes} of the scene table rows the project changes (new battles' rows, rows set to load more
    sprites). X002 is read once at boot, so a state saved on the player's disc holds the old table: Run in game writes
    these over it (the table's address: the word at TABLE_PTR). build() gives them as 'rows' too"""
    src = src or Source(disc)
    return changed_rows(src, build_files(disc, src)[0].get('X002.BIN'))


def build(disc):
    """a fresh copy of the player's image with the project's battles in: {ok, output, image, rows (table_rows)}. Files
    that keep their sectors are patched into a copy of the image in place; when one grows (a new battle, a scene with a
    longer warp table) the image is rebuilt around them (tools/disc/build_disc.py: Track 1 and Track 2 files)"""
    src = Source(disc)
    files, out = build_files(disc, src)
    return dict(image_of(disc, src, files, out), rows=changed_rows(src, files.get('X002.BIN')))


def image_of(disc, src, files, out):
    """the patched copy of the player's image with these files: {ok, output, image}"""
    import io, contextlib, quick_patch, build_disc
    pre = image_prefix(disc)
    os.makedirs(os.path.dirname(pre), exist_ok=True)
    bin_src = x5lib.DISCS[disc]; cue_src = os.path.splitext(bin_src)[0] + '.cue'
    size = {e['name']: e['size'] for e in src.files}
    added = sorted(n for n in files if n not in size)      # the painted rows' own maps (map_copies)
    grows = [n for n, d in files.items() if n in size and (len(d) + 2047) // 2048 > (size[n] + 2047) // 2048] + added
    for p in (pre + '.bin', pre + ' (Track 1).bin', pre + ' (Track 2).bin'):
        try:
            if os.path.exists(p): os.remove(p)            # no image of an earlier build left over
        except PermissionError:
            return {'ok': False, 'output': '\n'.join(out + [f'{p} is in use (a game running on it?): stop it and build again']), 'image': None}
    if not grows:
        shutil.copyfile(bin_src, pre + '.bin')            # always from the player's disc: no edits left over
        cue = open(cue_src, encoding='utf-8', errors='replace').read()
        cue = re.sub(r'FILE "[^"]+"', f'FILE "{os.path.basename(pre)}.bin"', cue, count=1)
        open(pre + '.cue', 'w', encoding='utf-8', newline='\n').write(cue)
        if files and not quick_patch.quick_patch(pre + '.cue', files, log=out.append):
            return {'ok': False, 'output': '\n'.join(out + ['a file no longer fits its sectors']), 'image': None}
        out.append(f'image: {pre}.cue ({len(files)} file(s) patched in place)')
        return {'ok': True, 'output': '\n'.join(out), 'image': pre}
    fdir = os.path.join(os.path.dirname(pre), 'files')
    os.makedirs(fdir, exist_ok=True)
    rep, add = {}, {}
    for n, d in files.items():
        (add if n in added else rep)[n] = os.path.join(fdir, n)
        open(os.path.join(fdir, n), 'wb').write(d)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf): build_disc.build(cue_src, pre, rep, add)
    out += [l for l in buf.getvalue().splitlines() if l.strip()]
    out.append(f'image: {pre}.cue (rebuilt: {", ".join(n for n in grows if n not in added) or "no file"} grew'
               + (f'; added {", ".join(added)}' if added else '') + ')')
    return {'ok': True, 'output': '\n'.join(out), 'image': pre}
