"""SF3Sync event compiler: build the scenes under scenes/ into scene files for the unified disc.

    python -I build_scenes.py OUT [--base-count N] [--only NAME,...] [--scenes DIR]

Each scenes/<name>/ holds scene.json, text (text.txt) and C sources. A scene starts from a base scene
of Scenario 3 (its scene-table row number): its scene file, dialogue bank, map, sprites and music. The
build reads those from the player's S3 disc (tools/text/x5lib.py DISCS), adds the scene's actors, talk
entries and messages, compiles its C code with sh-gcc against scenes/sdk/sf3.h and appends it after
the base scene's file and the memory the base scene uses past its end (scene files end below
0x06068000, where X011/X021 load). The header's talk table (slot 1) and actor list (slot 3) are
re-pointed at the new tables.

scene.json:
  scene      new row number in Scenario 3's bank (170 on; 169 is scenes_ext.json's test row)
  base       S3 scene row the scene starts from
  actors     [{name, sprite, x, y, z, angle, script ("base" = the base scene's first actor's)}]:
             placed after the base actors; ACTOR_<name> is its actor id
  talk       [{actor, call}]: talking to the actor runs the C function `call` (void, no arguments)
  on_enter   a C function run when the scene starts, after the base scene's own start event (it runs
             before the engine fades the scene in: call fade_in() before showing anything)
  row        overrides for the scene-table row (location, music, mpd, chr, ...); the location id
             decides the place-name banner shown when the player arrives from another location
  text       messages, one per "@label" (MSG_<label> = its id): a line break is a line break, an
             empty line starts a new page, {pause} pauses, other {XXXX} codes pass through
  sources    C files (they include sf3.h and the generated scene_gen.h)
  test       true: test builds only
  (build 65) a room with its own doors, e.g. the HQ's prison room (scenes/hq_prison):
  entries    [{id, x, y, z, angle, cam, cam2, flag}]: where the player stands on arriving by entry id
             (X1 header slot 4; 16-byte records, -1 ends; an unknown id takes the first record)
  doors      the map's exit regions (MPD event grid, type 1) that play the door sound (talk key
             0x0101000k: region k takes exit k)
  rows       [{scene, of, location, links: [{door, to: [scene, entry], from: [scene, exit]}]}]: one
             scene-table row each, all on this scene's files; `of` copies that S3 row's location (no
             place-name banner, no location change), sprite sheet and music. Door k's exit goes to `to` (each
             row's own warp section, X1 header slot 2); `from` re-points that scene's exit to this
             row's entry k (a checked 4-byte DFR edit of its X1's warp word, found by parsing its
             warp table)
  row "mpd"  may name a ported scene's map: "bank2:157" (that bank's row 157 in a --port scenes.json), or a
             map by name: "S1:TURI00.MPD" (S3/S1/S2/PD; through the port's file_maps; a map no port took
             is copied from its source disc as an added file _ZMnnnn.MPD)
  (build 79, the painters; rooms and battles)
  map        edits of the scene's map (tools/mpd/mpd_edit.py: "events", "terrain", "slope", "tiles",
             "heights", keyed "x,z"): the scene gets its own copy of the map, _ZN<bank><scene>.MPD
  cells      [{kind: "step" | "examine", cells: [[x, z], ...], call, cond}]: a C function run when the player
             steps on one of the cells (event grid type 2) or examines it (type 3; the field menu's INSPECT), while
             the condition flag holds (0xFFFF always, n while flag n is clear, n | 0x1000 while set). The script's
             `on step X,Z:` / `examine X,Z:` events add theirs. The build gives each a free id of its type and
             paints its cells into the scene's own map (rooms only)
  chests     [{x, z, item | gold, flag, facing, locked, id}]: chests (an examine cell of type 3 and a talk
             entry each; the game spawns the chest model there at map load); {"base": id, ...} changes the
             base map's chest `id` (x/z moves it, item/gold/flag/facing/locked change it, "remove": true
             takes it away). Flags: one per chest, unique in the bank; 0xE00-0xEFF are free in S3
  battle "add" entries may give "item" (held; a barrel, monster 0x5F, drops it when broken) and, for a
             barrel, "flag" (set once it is broken: it stays broken, slot +50)

Writes OUT/mod/ (files _ZS<scene>.BIN and _ZT<scene>.BIN, ids from --base-count + rank, as
build_disc appends them after the other added files; DFR edits of S3 scene files), OUT/scenes.json
(rows for build_sf3x.py --port) and OUT/report.txt.

Warp words (X002 0x0602C6F8): entry << 27 | guard flag << 15 (0xFFF = none) | exit << 9 | scene; a word
with only the scene bits starts that scene's section, 0x1FF ends the table.
"""
import os, sys, json, struct, argparse, subprocess, tempfile, shutil, re
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
sys.path.insert(0, os.path.join(HERE, '..', 'disc')); sys.path.insert(0, os.path.join(HERE, '..', 'text')); sys.path.insert(0, HERE)
from iso import Iso
import x5lib
import screenplay

sys.path.append(os.path.join(HERE, '..'))
import build_paths                 # (21 Dec 2026, sat1: the one place a build's compilers are looked up; SF3_TOOLCHAIN is read there)
CC = os.path.join(build_paths.folder('sh2'), 'sh2eb-elf-')
CFLAGS = ['-m2', '-mb', '-Os', '-ffreestanding', '-fno-builtin', '-nostdlib', '-fno-tree-loop-distribute-patterns',
          '-fno-pic', '-fomit-frame-pointer', '-Wall', '-Wno-unused-function']
B = 0x0605E000
LIMIT = 0x06068000                 # X011 / X021 load address: scene files end below it
S3_TABLE, S3_ROWS = 0x57D0, 169    # scene table in S3's X002
COLS = ('location', 'x1', 'chp', 'x5', 'music', 'mpd', 'unknown', 'chr')
num = lambda v: int(v, 0) if isinstance(v, str) else int(v)


def tool(name): return CC + name + ('.exe' if os.name == 'nt' else '')


def run(cmd, cwd=None):
    env = dict(os.environ); env['PATH'] = os.path.dirname(CC) + os.pathsep + env.get('PATH', '')
    r = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True)
    if r.returncode: raise SystemExit(' '.join(os.path.basename(c) for c in cmd[:1]) + ' failed:\n' + r.stdout + r.stderr)
    return r.stdout


def message_codes(lines):
    """a message's codes from its lines: a line break is a line break, an empty line starts a page"""
    lines = list(lines)
    while lines and not lines[-1].strip(): lines.pop()
    text, prev_blank = '', False
    for l in lines:
        if not l.strip(): prev_blank = True; continue
        if text: text += '{0001}' if prev_blank else '{0003}'
        text += l.rstrip(); prev_blank = False
    if not re.search(r'\{00(0[012]|1[Ee])\}$', text): text += '{0002}'    # wait for a button, close; a caption's 001E: no wait
    return x5lib.text_to_codes(text.replace('{pause}', '{0005}'))


def text_messages(path):
    """[(label, codes)] from a text file: '@label' starts a message; '#' lines are comments."""
    msgs, cur = [], None
    for line in open(path, encoding='utf-8').read().splitlines():
        if line.startswith('#'): continue
        if line.startswith('@'):
            cur = [line[1:].strip(), []]; msgs.append(cur); continue
        if cur is not None: cur[1].append(line)
    out = []
    for label, lines in msgs:
        if not re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*', label): raise SystemExit(f'{path}: bad label @{label}')
        out.append((label, message_codes(lines)))
    return out


def character_names(x5):
    """{lower-case name: id} for screenplay speakers: S3's characters 0-59 (string 0x13A + id of every
    S3 dialogue bank, docs/TEXT_BANKS.md) and the roster's extension characters (characters_ext.json)"""
    names = {}
    for c in range(60):
        if 0x13A + c < len(x5.strings):
            t = re.sub(r'\{[^}]*\}', '', x5lib.codes_to_text(x5.strings[0x13A + c])).strip()
            if t: names.setdefault(t.lower(), c)
    ext = os.path.join(ROOT, 'patches', 'sf3x', 'characters_ext.json')
    if os.path.exists(ext):
        for ch in json.load(open(ext, encoding='utf-8')).get('characters', []):
            if ch.get('name'): names.setdefault(ch['name'].lower(), num(ch['id']))
    return names


ITEMS = {'work': None, 'names': None}      # the merged item table's names (main sets the work folder)


def item_names():
    """{lower-case item name: id} of the merged item table (tools/items/export_items.py), loaded once"""
    if ITEMS['names'] is None:
        ITEMS['names'] = {}
        if ITEMS['work']:
            sys.path.insert(0, os.path.join(HERE, '..', 'items')); import export_items
            for i, nm in export_items.sf3_items(ITEMS['work'], None)[1].items(): ITEMS['names'].setdefault(nm.lower(), i)
    return ITEMS['names']


SHOP_TEXT = {'src': None, 'strings': None}   # the game's shop lines, from the S3 disc (main sets src)
SHOP_BANK, SHOP_AT = 'X5BEERIN.BIN', {'common': 0x9B8, 'weapon': 0x9C1, 'item': 0x9EE, 'forge': 0x983}   # Beerin's blocks


def shop_codes(spec):
    """a shop line's codes ({'shop': (block, k)} from the screenplay): X023 prints its labels from `common` and a
    kind's 45 lines from `greet` of the room's bank, so a scene gets copies of Beerin's (S3's X5BEERIN)"""
    blk, k = spec['shop']
    if SHOP_TEXT['strings'] is None:
        s3 = SHOP_TEXT['src']
        fid = next((f for f, e in s3.by.items() if e['name'].upper() == SHOP_BANK), None) if s3 else None
        if fid is None: raise SystemExit(f'shops: {SHOP_BANK} (the shop lines) is not on the S3 disc')
        SHOP_TEXT['strings'] = x5lib.X5(s3.read(fid), SHOP_BANK).strings
    return list(SHOP_TEXT['strings'][SHOP_AT[blk] + k])


def room_events(x1):
    """the base room's talk table as screenplay [room event ...] targets: {(kind, id): C statement}. Talk: key = the
    actor id, the handler a function (0x06...) or a message the actor says; examine / step: key 0x0003nnnn /
    0x0002nnnn (high bits: facing), always a function. An entry without a flag (0xFFFF) wins over conditional ones"""
    out, a = {}, struct.unpack_from('>I', x1, 0x0C)[0] - B
    while 0 <= a <= len(x1) - 12 and struct.unpack_from('>I', x1, a)[0] != 0xFFFF0000:
        k, fl, _, h = struct.unpack_from('>IHHI', x1, a); a += 12
        kind = {0: 'talk', 2: 'step', 3: 'examine'}.get(k >> 16 & 0xFF)
        if kind is None or (kind == 'talk' and k >> 16): continue
        if 0x06000000 <= h < 0x06100000: c = f'((void (*)(void))0x{h:08X})()'
        elif kind == 'talk' and 0 < h < 0x1000: c = f'say_lines({k & 0xFFFF}, 0x{h:X}, 1)'
        else: continue
        if (kind, k & 0xFFFF) not in out or fl == 0xFFFF and out[(kind, k & 0xFFFF)][1] != 0xFFFF:
            out[(kind, k & 0xFFFF)] = (c, fl)
    return {key: c for key, (c, _) in out.items()}


def compile_script(sdir, cfg, x5, room=None):
    """scenes/<name>/script.sfs -> (messages [(label, codes)], C source); merges its start and talk
    events into cfg (tools/scenes/screenplay.py)"""
    path = os.path.join(sdir, cfg.get('script', 'script.sfs'))
    if not os.path.exists(path): return [], None
    import flagindex                               # the bank's named flags (scenes/flags.json)
    text = open(path, encoding='utf-8').read()
    sc = screenplay.parse(text, {a['name']: num(a['sprite']) for a in cfg.get('actors', [])}, character_names(x5),
                          names=flagindex.names_for(num(cfg.get('bank', 0))), items=item_names() if screenplay.needs_items(text) else None)
    if sc.errors:
        raise SystemExit(f'{path}:\n' + '\n'.join(f'  line {l}: {m}' for l, m in sc.errors))
    msgs, src = screenplay.c_source(sc, path=os.path.basename(path))
    used = {(st['kind'], st['id']): st['line'] for e in sc.events for st in screenplay.walk_steps(e['body']) if st['op'] == 'room_event'}
    for (kind, id_), line in used.items():                # [room event ...]: the base room's own handlers
        if room is None or (kind, id_) not in room:
            have = ', '.join(f'{k} {i:#x}' for k, i in sorted(room or {})) or 'none'
            raise SystemExit(f'{path}: line {line}: the base room has no {kind} event {id_:#x} (it has: {have})')
        src = f'#define ROOM_{kind.upper()}_{id_:X}() {room[(kind, id_)]}\n' + src
    on, talks = screenplay.scene_hooks(sc)
    if on:
        if cfg.get('on_enter'): raise SystemExit(f'{path}: scene.json already has on_enter {cfg["on_enter"]}')
        cfg['on_enter'] = on
    cfg['talk'] = cfg.get('talk', []) + [{'actor': a, 'call': f} for a, f in talks]
    return [(lab, shop_codes(lines) if isinstance(lines, dict) else message_codes(lines)) for lab, lines in msgs], src


def script_cells(sdir, cfg):
    """the cell events of a scene: scene.json "cells" and its script's `on step` / `examine` events (parsed only)"""
    out = [dict(c) for c in cfg.get('cells', [])]
    path = os.path.join(sdir, cfg.get('script', 'script.sfs'))
    if os.path.exists(path):
        import flagindex
        sc = screenplay.parse(open(path, encoding='utf-8').read(), {a['name']: num(a['sprite']) for a in cfg.get('actors', [])},
                              names=flagindex.names_for(num(cfg.get('bank', 0))))
        out += screenplay.cell_hooks(sc)
    return out


def plan_cells(name, cells, grid, edits):
    """cell events -> [(talk key, cond, call)] and the event-grid bytes they need ({"x,z": byte}, added to edits).
    Each event takes a free id of its type (2 step, 3 examine: 1-15, ids the map, its chests and its painted cells
    don't use); its cells must hold no other event than type 5 (which only preloads an exit's files)"""
    g = bytearray(grid)
    for k_, v_ in (edits.get('events') or {}).items():
        x_, z_ = (num(t_) for t_ in str(k_).split(','))
        g[z_ * 64 + x_] = num(v_)
    plan, new = [], {}
    for k, c in enumerate(cells):
        t = {'step': 2, 'examine': 3}.get(c.get('kind'))
        where = f'{name}: cell event {k} ({c.get("kind")} {c.get("cells")})'
        if t is None: raise SystemExit(f'{where}: kind is "step" or "examine"')
        if not c.get('call'): raise SystemExit(f'{where}: no "call" (the C function it runs)')
        used = {b & 15 for b in g if b >> 4 == t}
        n = next((i for i in range(1, 16) if i not in used), None)   # 1-15: id 0 is no event (no game scene uses it)
        if n is None: raise SystemExit(f"{where}: the map's 15 {c['kind']} ids are all taken")
        for x_, z_ in c['cells']:
            x_, z_ = num(x_), num(z_)
            if not (0 < x_ < 63 and 0 < z_ < 63): raise SystemExit(f'{where}: cell {x_},{z_} is on the map edge')
            old = g[z_ * 64 + x_]
            if old and old >> 4 != 5:                    # type 5 only preloads an exit's files: it may go
                raise SystemExit(f'{where}: cell {x_},{z_} already has an event (byte 0x{old:02X}: type {old >> 4})')
            g[z_ * 64 + x_] = t << 4 | n; new[f'{x_},{z_}'] = t << 4 | n
        plan.append((t << 16 | n, num(c.get('cond', 0xFFFF)), c['call']))
    edits['events'] = dict(edits.get('events') or {}, **new)
    return plan


def warp_word(entry, exit_, scene, guard=0xFFF): return entry << 27 | guard << 15 | exit_ << 9 | scene


def link_word(l):
    """a scene.json link {door, to: [scene, entry], until?}: its warp word. With "until" (a flag) the move applies while
    that flag is clear; the game takes an exit's first word that applies, so a link with "until" goes before the door's
    plain one"""
    g = num(l.get('until', 0xFFF))
    if not 0 < g <= 0xFFF: raise SystemExit(f'link {l}: "until" is a flag id (0x1-0xFFE)')
    return warp_word(num(l['to'][1]), num(l['door']), num(l['to'][0]), g)


MSG_LIMIT = 0xB00                  # SF3X takes message ids 0xB00-0x1AFF as virtual names (src/sf3x.c virtual_name)


def own_warps(x1, base_scene, scene):
    """the base file's warp table (header slot 2) with the base scene's section copied under `scene`:
    X002's resolver (0x0602C6F8) looks the current scene's section up, and with none the exit request
    leaves the scene as it is (a door reloads the room)"""
    a = struct.unpack_from('>I', x1, 0x18)[0] - B
    out, cur, mine = [], None, []
    while True:
        w = struct.unpack_from('>I', x1, a)[0]; a += 4
        if w == 0x1FF: break
        out.append(w)
        if w & 0xFFFFFE00 == 0: cur = w
        elif cur == base_scene: mine.append(w)
    if not mine: return b''.join(struct.pack('>I', w) for w in out + [0x1FF])
    return b''.join(struct.pack('>I', w) for w in out + [scene] + mine + [0x1FF])


def find_warp(x1, scene, exit_):
    """offset of `scene`'s warp word for exit `exit_` in an S3 scene file (header slot 2's table)"""
    a = struct.unpack_from('>I', x1, 0x18)[0] - B
    cur = None
    while True:
        w = struct.unpack_from('>I', x1, a)[0]
        if w & 0xFFFFFE00 == 0:
            if w == 0x1FF: return None
            cur = w
        elif cur == scene and (w >> 9) & 0x3F == exit_: return a
        a += 4


class S3Source:
    """bank 0: Scenario 3's rooms, from the player's S3 disc (scene table in X002)"""
    bank = 0

    def __init__(self, iso, by, x002):
        self.iso, self.by, self.x002 = iso, by, x002

    def row(self, n): return dict(zip(COLS, struct.unpack_from('>8H', self.x002, S3_TABLE + 16 * n)))
    def nrows(self): return S3_ROWS
    def name(self, fid): return self.by[fid]['name']
    def size(self, fid): return self.by[fid]['size']
    def read(self, fid): e = self.by[fid]; return self.iso.read(e['lba'], e['size'])


class PortSource:
    """banks 1-3: a port's rooms (tools/port/port_scenes.py output: scenes.json rows, report.txt's
    'file ID NAME SIZE' lines, the files in mod/), S3's own files by id otherwise"""
    def __init__(self, bank, rows, port_dir, s3):
        self.bank, self.rows, self.s3, self.mod = bank, rows, s3, os.path.join(port_dir, 'mod')
        self.files = {int(m.group(1)): (m.group(2), int(m.group(3))) for m in
                      re.finditer(r'^file (\d+) (\S+) (\d+)', open(os.path.join(port_dir, 'report.txt'), encoding='utf-8').read(), re.M)}

    def row(self, n): return {k: num(self.rows[n][k]) for k in COLS}
    def nrows(self): return len(self.rows)
    def name(self, fid): return self.files[fid][0] if fid in self.files else self.s3.name(fid)
    def size(self, fid): return self.files[fid][1] if fid in self.files else self.s3.size(fid)
    def read(self, fid):
        if fid not in self.files: return self.s3.read(fid)
        return open(os.path.join(self.mod, self.files[fid][0]), 'rb').read()


BANK_NAMES = {0: 'S3', 1: 'S1', 2: 'S2', 3: 'PD'}
SET_TALK = 0x06070078                      # X022 slot 10: a scene that switches talk tables replaces ours


CHAR_SPRITES = 0x06075EE0 - 0x06070000    # X022: 60 x 28 bytes {u16 char, u16 file, 6 x {u16 sector, u16 size / 16}}
SPRITE_LIMIT = 0x00290000                  # load_char_sprites' bound for destinations below 0x2D0000
SHEET = 0x00210000                         # the room's sprite sheet (CHR) loads here


def char_sprites(name, codes, s3, chr_size):
    """(destination, variant, bytes) for the scene's character actors' sprite sets: X022 slot 4 loads each
    character's set for its promotion tier (variant 1 = the full set, 0 = a smaller one) into low RAM; the
    room's sheet loads at 0x210000, so they go after it, below 0x290000 (X1DST_C loads its four at its
    sheet's end the same way). The full sets if they fit (for any tier), else the small ones."""
    x022e = next(e for e in s3.by.values() if e['name'] == 'X022.BIN')   # the engine is S3's in every bank
    x022 = s3.iso.read(x022e['lba'], x022e['size'])
    sizes = {}
    for i in range(60):
        o = CHAR_SPRITES + 28 * i
        c = struct.unpack_from('>H', x022, o)[0]
        parts = [struct.unpack_from('>HH', x022, o + 4 + 4 * k)[1] * 16 for k in range(6)]
        sizes[c] = (max(parts[0::2]), max(parts[1::2]))   # (variant 0, variant 1) over the three tiers
    for c in codes:
        if c not in sizes: raise SystemExit(f'{name}: character {c} has no field sprites (X022 0x06075EE0)')
    dest = (SHEET + chr_size + 0x7FF) & ~0x7FF
    for variant in (1, 0):
        total = sum((sizes[c][variant] + 0x7FF) & ~0x7FF for c in codes)
        if dest + total <= SPRITE_LIMIT: return dest, variant, total
    raise SystemExit(f'{name}: no room for {len(codes)} characters\' sprites after the room\'s sheet '
                     f'(0x{dest:06X}..0x{SPRITE_LIMIT:06X}); place fewer characters')


def scene_range(name, cfg, bank, src):
    """the scene's number in its bank, checked: bank 0 from 170, a scenario bank past its ported rows, a mixed
    bank (4, 5: rows of compiled scenes only) any below the portals"""
    scene_no = num(cfg['scene']) if 'scene' in cfg else num((cfg.get('rows') or [{}])[0].get('scene', 0))
    if bank and cfg.get('rows'): raise SystemExit(f'{name}: "rows" (rooms with their own doors) are bank 0 only')
    if bank in (1, 2, 3) and not src.nrows() <= scene_no < 0x1C0:
        raise SystemExit(f'{name}: bank {bank} has rows 0..{src.nrows() - 1}: a new scene takes {src.nrows()}..0x1BF')
    if bank >= 4 and not 0 <= scene_no < 0x1C0: raise SystemExit(f'{name}: scene {scene_no}: 0..0x1BF (0x1C0 on are portals)')
    return scene_no


NAMES = 0x648                       # monster names: message 0x648 + id (212 slots, to 0x71B)


def bank_names(strings, names):
    """a dialogue bank's strings with a mixed bank's monster names at 0x648 + id (the battle HUD, X013)"""
    for i, codes in (names or {}).items():
        if NAMES + i >= len(strings): raise SystemExit(f'monster {i:#x}: the dialogue bank has no name slot for it')
        strings[NAMES + i] = list(codes) + [0]
    return strings


CHEST_KIND = 0x013                  # talk key high half & 0xFFF: trigger type 3 (examine), kind 1 (chest)
FACING = {'+z': 0, '+x': 1, '-z': 2, '-x': 3, 'north': 0, 'east': 1, 'south': 2, 'west': 3}


def plan_chests(name, chests, talk, grid, item_id):
    """scene.json "chests" on a map -> (talk entries, event-grid edits {"x,z": byte}, [(flag, where)]).
    A chest is an examine cell of type 3 with id n (0-15; event grid byte 0x30 | n) and a talk entry {facing <<
    30 | 0x00130000 | n, flag << 16, 0x01000000 | item (0x02000000 | gold; | 0x00010000 locked: only monsters
    open it)}: at map load the game makes the chest model on each such cell (battles X007 0x06055178, rooms
    X008 0x0605AAB4; the map's mesh 1, mesh 2 if locked) and blocks the cell; Search / examining gives the item
    and sets the flag, which keeps it open. Ids are shared with the map's other examine spots."""
    talk = [bytearray(e) for e in talk]
    key = lambda e: struct.unpack_from('>I', e, 0)[0]
    is_chest = lambda e, n: (key(e) >> 16) & 0xFFF == CHEST_KIND and key(e) & 0xFFFF == n
    cells = {}
    for i in range(64 * 64):
        if grid[i] >> 4 == 3: cells.setdefault(grid[i] & 0xF, []).append((i % 64, i // 64))
    used = set(cells) | {key(e) & 0xF for e in talk if (key(e) >> 16) & 0xF == 3}
    ev, flags, placed = {}, [], set()
    # pass 1: the base chests named, each once; the cells of those moved or taken away are free (whatever order)
    seen_base = set()
    for k, c in enumerate(chests):
        where = f'{name}: chests[{k}]'
        if ('x' in c) != ('z' in c): raise SystemExit(f'{where}: give both "x" and "z" (its cell)')
        if 'base' not in c: continue
        n = num(c['base'])
        if n in seen_base: raise SystemExit(f'{where}: base chest {n} is listed twice')
        seen_base.add(n)
        if not any(is_chest(e, n) for e in talk): raise SystemExit(f'{where}: the base map has no chest {n}')
        if c.get('remove') or 'x' in c:
            for x, z in cells.get(n, []): ev[f'{x},{z}'] = 0
    freed = {k_ for k_, v in ev.items() if v == 0}
    # pass 2: each chest's entry and cell
    for k, c in enumerate(chests):
        where = f'{name}: chests[{k}]'
        if 'base' in c:
            n = num(c['base'])
            if c.get('remove'):
                talk = [e for e in talk if not is_chest(e, n)]
                continue
            e = next(e for e in talk if is_chest(e, n))
        else:
            n = num(c['id']) if 'id' in c else next((i for i in range(15, 0, -1) if i not in used), None)
            if n is None: raise SystemExit(f"{where}: the map's 16 examine ids are all taken")
            if n in used or not 0 <= n <= 15: raise SystemExit(f'{where}: id {n} is taken on this map (or not 0..15)')
            if 'x' not in c: raise SystemExit(f'{where}: a new chest needs "x" and "z" (its cell)')
            if 'flag' not in c: raise SystemExit(f'{where}: a new chest needs a "flag" (0xE00-0xEFF are free in S3)')
            if 'item' not in c and 'gold' not in c: raise SystemExit(f'{where}: a new chest needs an "item" or "gold"')
            used.add(n); e = bytearray(12); struct.pack_into('>I', e, 0, CHEST_KIND << 16 | n); talk.append(e)
        if 'x' in c:
            x, z = num(c['x']), num(c['z'])
            if not (1 <= x <= 62 and 1 <= z <= 62): raise SystemExit(f'{where}: cell {x},{z}: 1..62 (the edge is no-entry)')
            if (x, z) in placed: raise SystemExit(f'{where}: cell {x},{z} has another chest')
            old = grid[z * 64 + x]
            if old and old != (0x30 | n) and f'{x},{z}' not in freed:
                raise SystemExit(f'{where}: cell {x},{z} has an event already ({old:#04x}: type {old >> 4}, id {old & 15})')
            ev[f'{x},{z}'] = 0x30 | n; placed.add((x, z))
        f = c.get('facing')
        if f is not None:
            f = FACING[str(f).lower()] if str(f).lower() in FACING else num(f)
            if f is None or not 0 <= f <= 3: raise SystemExit(f'{where}: facing +z/north, +x/east, -z/south, -x/west (0..3)')
            struct.pack_into('>I', e, 0, (key(e) & 0x0FFFFFFF) | (f << 30))
        if 'flag' in c:
            fl = num(c['flag'])
            if not 0 <= fl < 0x1000: raise SystemExit(f'{where}: flag {fl:#x}: 0..0xFFF')
            struct.pack_into('>HH', e, 4, fl, 0); flags.append((fl, where))
        act = struct.unpack_from('>I', e, 8)[0]
        lock = act & 0x000F0000                       # a base chest keeps its lock unless "locked" says otherwise
        if 'gold' in c or 'item' in c:
            if 'gold' in c:
                g_ = num(c['gold'])
                if not 0 < g_ <= 0xFFFF: raise SystemExit(f'{where}: gold 1..65535')
                act = 0x02000000 | g_
            else:
                it = item_id(c['item'], where)
                if not 0 <= it <= 0xFFFF: raise SystemExit(f'{where}: item {it:#x}: 0..0xFFFF')
                act = 0x01000000 | it
            if 'base' in c: act |= lock
        if 'locked' in c: act = (act & ~0x000F0000) | (0x00010000 if c['locked'] else 0)
        elif 'base' not in c: act &= ~0x000F0000
        struct.pack_into('>I', e, 8, act)
    return [bytes(e) for e in talk], ev, flags


def build_one(sdir, cfg, src, s3, rep, bank=None, names=None, talk_table=None):
    """one scene on a room of `src` (S3Source for bank 0, PortSource for banks 1-3), in bank `bank` (default
    the room's; a mixed bank's scenes take rooms of any bank, and its monster names)"""
    name = os.path.basename(sdir)
    bank = src.bank if bank is None else bank
    scene_no = scene_range(name, cfg, bank, src)
    row = src.row(num(cfg['base']))
    x1 = bytearray(src.read(row['x1']))
    x5 = x5lib.X5(src.read(row['x5']), src.name(row['x5']))
    rl = lambda a: struct.unpack_from('>I', x1, a - B)[0]
    if rl(B) != 0xD001402B: raise SystemExit(f'{name}: base scene {cfg["base"]} has no field header')
    if any(struct.unpack_from('>I', x1, i)[0] == SET_TALK for i in range(0, len(x1) - 3, 2)):
        rep.append(f'  warning: {name}: the room switches talk tables (X022 slot 10): talking to the scene\'s '
                   f'actors works only until it does')
    end = B + len(x1)
    # the base scene's tables
    talk_at, actor_at = rl(B + 0x0C), rl(B + 0x24)
    talk = []
    a = talk_at
    while rl(a) != 0xFFFF0000: talk.append(x1[a - B:a - B + 12]); a += 12
    if talk_table is not None: talk = talk_table      # with the scene's chests (plan_chests)
    actors, a = [], actor_at
    while struct.unpack_from('>h', x1, a - B)[0] != -1: actors.append(x1[a - B:a - B + 24]); a += 24
    base_script = struct.unpack_from('>I', actors[0], 4)[0] if actors else 0
    if src.bank == 1 and cfg.get('actors') and any(struct.unpack_from('>h', e, 0)[0] > 59 and
                                                   struct.unpack_from('>H', e, 2)[0] != 0xFFFF for e in actors):
        raise SystemExit(f'{name}: S1 numbers room people by which are present (cart/objects.c), and this room has '
                         f'conditional ones: its new actors\' ids would vary (pick another room)')
    start5 = rl(B + 0x3C + 8)                        # header slot 5 (stub at +0x3C): the scene-start event
    # memory the base scene uses past its file (its zero-initialised data): literals pointing there
    post = [v for v in (struct.unpack_from('>I', x1, i)[0] for i in range(0, len(x1) - 3, 2)) if end <= v < LIMIT]
    origin = ((max([end] + post) + 0x400) + 0xFF) & ~0xFF
    # actor ids: the base list's non-character entries are 61, 62...; then ours
    next_id = 61 + sum(1 for e in actors if struct.unpack_from('>h', e, 0)[0] > 59)
    ids, new_actors, char_actors, idle = {}, [], [], {}
    for ac in cfg.get('actors', []):
        code = num(ac['sprite'])
        if code <= 59: ids[ac['name']] = code
        else: ids[ac['name']] = next_id; next_id += 1
        sname = str(ac.get('script', 'base')).strip()
        if sname.lower() == 'base': scr = base_script
        elif re.fullmatch(r'(0x[0-9A-Fa-f]+|\d+)', sname): scr = num(sname)
        else:                                    # a named idle behaviour: a script in the scene's tables (idle_script)
            words_ = idle_script(sname, num(ac['x']), num(ac.get('y', 0)), num(ac['z']), f'{name}: actor {ac["name"]}')
            idle[ac['name']] = words_; scr = 0x5C5C5C5C   # placeholder word, replaced by the array's address below
        rec = struct.pack('>hHIiiiHH', code, num(ac.get('cond', 0xFFFF)), scr, num(ac['x']),
                          num(ac.get('y', 0)), num(ac['z']), num(ac.get('angle', 0)), 0)
        (char_actors if code <= 59 else new_actors).append((rec, ac['name'] if ac['name'] in idle else None))
    chars = char_sprites(name, [struct.unpack_from('>h', r, 0)[0] for r, _ in char_actors], s3, src.size(row['chr'])) if char_actors else None
    # messages: the text file's, then the screenplay's (its events join the talk table and start event)
    tpath = os.path.join(sdir, cfg.get('text', 'text.txt')) if cfg.get('text', 'text.txt') else None
    msgs = text_messages(tpath) if tpath and os.path.exists(tpath) else []
    cfg = dict(cfg)
    smsgs, script_c = compile_script(sdir, cfg, x5, room_events(src.read(row['x1'])))
    msgs += smsgs
    first = len(x5.strings)
    if first + len(msgs) > MSG_LIMIT:
        raise SystemExit(f'{name}: messages 0x{first:X}..0x{first + len(msgs) - 1:X} reach 0x{MSG_LIMIT:X}, where SF3X\'s '
                         f'virtual names start (the base room\'s bank has {MSG_LIMIT - first} free): fewer messages')
    strings = bank_names([list(s) for s in x5.strings], names) + [list(c) for _, c in msgs]
    x5data = x5lib.encode(strings, x5.font_base, x5.font_kanji, check=False)
    if len(x5data) > x5lib.X5_RAM_LIMIT: raise SystemExit(f'{name}: dialogue bank too big ({len(x5data)} bytes)')
    # generated sources
    tmp = tempfile.mkdtemp(prefix='sf3scene_')
    try:
        h = ['/* generated by tools/scenes/build_scenes.py from scene.json and the text file */', '#pragma once']
        h += [f'#define ACTOR_{n} {v}' for n, v in ids.items()]
        h += [f'#define MSG_{lab} 0x{first + i:X}' for i, (lab, _) in enumerate(msgs)]
        open(os.path.join(tmp, 'scene_gen.h'), 'w').write('\n'.join(h) + '\n')
        calls = sorted({t['call'] for t in cfg.get('talk', [])} | ({cfg['on_enter']} if cfg.get('on_enter') else set())
                       | {c_ for _, _, c_ in cfg.get('cells_plan', [])})
        words = lambda b: ', '.join(f'0x{x:08X}' for x in struct.unpack(f'>{len(b) // 4}I', b))
        g = ['#include "sf3.h"', '#include "scene_gen.h"'] + [f'extern void {c}(void);' for c in calls]
        def actor_words(e, nm_):                 # an actor record; a named idle behaviour points at its script
            w = words(e)
            return w if nm_ is None else w.replace('0x5C5C5C5C', f'(u32)idle_{nm_}', 1)
        g += ['#define TBL __attribute__((section(".text.tables"), aligned(4), used))']
        g += [f'extern const u32 idle_{nm_}[];' for nm_ in idle]      # idle behaviours, after the tables
        g += ['const u32 scene_talk_table[] TBL = {']
        g += ['    ' + words(e) + ',' for e in talk]
        for t in cfg.get('talk', []):
            g.append(f'    ACTOR_{t["actor"]}, 0x{num(t.get("cond", 0xFFFF)):04X}0000, (u32)&{t["call"]},')
        for key_, cond_, call_ in cfg.get('cells_plan', []):   # on step (type 2) / examine (type 3): a function
            g.append(f'    0x{key_:08X}, 0x{cond_:04X}0000, (u32)&{call_},')
        for d in dict.fromkeys(num(x) for x in cfg.get('doors', [])):   # door sound (talk key type 1, high half 0x0101): exit = door
            g.append(f'    0x0101{num(d):04X}, 0xFFFF0000, {num(d)},')
        g += ['    0xFFFF0000, 0, 0', '};', 'const u32 scene_actor_table[] TBL = {']
        g += ['    ' + words(e) + ',' for e in actors]
        g += ['    ' + actor_words(e, nm_) + ',' for e, nm_ in new_actors]
        g += ['    0xFFFF0000, 0, 0, 0, 0, 0', '};']
        for nm_, w in idle.items():              # object scripts (X005's VM, word-index jumps: never rewritten)
            g.append(f'const u32 idle_{nm_}[] = {{ ' + ', '.join(f'0x{x & 0xFFFFFFFF:X}' for x in w) + ' };')
        if chars:                                # characters: their sprite sets, then the actors (X1DST_C's way)
            dest, variant, _ = chars
            g += ['static const s16 scene_char_list[] TBL = {',
                  '    ' + ', '.join(f'{struct.unpack_from(">h", r, 0)[0]}, {variant}' for r, _ in char_actors) + ', -1, 0', '};',
                  'static const u32 scene_char_table[] TBL = {']
            g += ['    ' + actor_words(e, nm_) + ',' for e, nm_ in char_actors]
            g += ['    0xFFFF0000, 0, 0, 0, 0, 0', '};',
                  'static void scene_chars(void)', '{',
                  f'    ((void (*)(const s16 *, u32))X022(4))(scene_char_list, 0x{dest:08X});   /* load_char_sprites */',
                  '    CALL0(0x060120D8);                                      /* wait for the CD */',
                  '    ((void (*)(const u32 *))X022(9))(scene_char_table);     /* actors_add */', '}']
        if cfg.get('entries'):                   # header slot 4: arrival points, 16-byte records, -1 ends
            ent = b''.join(struct.pack('>hhhhhHhh', num(e['id']), num(e.get('flag', -1)), num(e['x']), num(e.get('y', 0)),
                                       num(e['z']), num(e.get('angle', 0)), num(e.get('cam', 0)), num(e.get('cam2', 0)))
                           for e in cfg['entries']) + struct.pack('>h', -1) + bytes(14)
            g += ['const u32 scene_entry_table[] TBL = {', '    ' + words(ent), '};']
        if cfg.get('rows'):                      # header slot 2: each row's warp section
            wp = b''
            for r in cfg['rows']:
                wp += struct.pack('>I', num(r['scene']))
                for l in r['links']: wp += struct.pack('>I', link_word(l))
            wp += struct.pack('>I', 0x1FF)
            g += ['const u32 scene_warp_table[] TBL = {', '    ' + words(wp), '};']
        elif cfg.get('links') is not None:       # its own doors ("links": [{door, to: [scene, entry]}])
            wp = struct.pack('>I', scene_no) + b''.join(struct.pack('>I', link_word(l))
                                                          for l in cfg['links']) + struct.pack('>I', 0x1FF)
            g += ['const u32 scene_warp_table[] TBL = {', '    ' + words(wp), '};']
        else:                                    # the base room's doors, under this scene's number
            g += ['const u32 scene_warp_table[] TBL = {', '    ' + words(own_warps(x1, num(cfg['base']), scene_no)), '};']
        own_start = cfg.get('base_start', True) is False   # "base_start": false: the base room's start event is left out
        if cfg.get('on_enter') or chars or own_start:   # header slot 5 (scene start): the base's, then ours
            g += [f'void scene_start(void) {{ ' + ('' if own_start else f'((void (*)(void))0x{start5:08X})(); ')
                  + ('scene_chars(); ' if chars else '') + (f'{cfg["on_enter"]}(); ' if cfg.get('on_enter') else '') + '}']
        open(os.path.join(tmp, 'scene_gen.c'), 'w').write('\n'.join(g) + '\n')
        ld = open(os.path.join(ROOT, 'scenes', 'sdk', 'scene.ld')).read().replace('@ORIGIN@', f'0x{origin:08X}')
        open(os.path.join(tmp, 'scene.ld'), 'w').write(ld)
        srcs = [os.path.join(tmp, 'scene_gen.c')] + [os.path.join(sdir, s) for s in cfg.get('sources', [])]
        if script_c:
            open(os.path.join(tmp, 'script_gen.c'), 'w', encoding='utf-8').write(script_c)
            srcs.append(os.path.join(tmp, 'script_gen.c'))
        inc = ['-I', os.path.join(ROOT, 'scenes', 'sdk'), '-I', tmp, '-I', sdir]
        libgcc = run([tool('gcc'), '-m2', '-mb', '-print-libgcc-file-name']).strip()
        elf = os.path.join(tmp, 'scene.elf')
        run([tool('gcc')] + CFLAGS + inc + srcs + ['-T', os.path.join(tmp, 'scene.ld'), '-o', elf, libgcc])
        blob_path = os.path.join(tmp, 'scene.bin')
        run([tool('objcopy'), '-O', 'binary', '-j', '.text', elf, blob_path])
        blob = open(blob_path, 'rb').read()
        syms = {}
        for line in run([tool('nm'), elf]).splitlines():
            p = line.split()
            if len(p) == 3: syms[p[2].lstrip('_')] = int(p[0], 16)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    if origin + len(blob) > LIMIT: raise SystemExit(f'{name}: code ends at 0x{origin + len(blob):08X}, past 0x{LIMIT:08X}')
    x1 += bytes(origin - end) + blob
    struct.pack_into('>I', x1, 0x0C, syms['scene_talk_table'])
    struct.pack_into('>I', x1, 0x24, syms['scene_actor_table'])
    if cfg.get('on_enter') or chars or cfg.get('base_start', True) is False: struct.pack_into('>I', x1, 0x3C + 8, syms['scene_start'])
    if cfg.get('entries'): struct.pack_into('>I', x1, 0x30, syms['scene_entry_table'])
    struct.pack_into('>I', x1, 0x18, syms['scene_warp_table'])
    # links: the other side's doors lead here (DFR edits of their scene files' warp words, old bytes checked)
    patches = {}
    for r in cfg.get('rows', []):
        for l in r['links']:
            sc, ex = num(l['from'][0]), num(l['from'][1])
            fe = s3.by[s3.row(sc)['x1']]
            fx = s3.iso.read(fe['lba'], fe['size'])
            o = find_warp(fx, sc, ex)
            if o is None: raise SystemExit(f'{name}: scene {sc} has no warp for exit {ex}')
            old = struct.unpack_from('>I', fx, o)[0]
            new = old & (0xFFF << 15) | num(l['door']) << 27 | ex << 9 | num(r['scene'])
            patches.setdefault(fe['name'], []).append(
                (o, old, new, f'{name}: scene {sc} exit {ex} -> scene {num(r["scene"])} entry {num(l["door"])} '
                              f'(was {old & 0x1FF}.{old >> 27})'))
    rep += [f'  {fn} {o:#06x}: {c}' for fn, ps in patches.items() for o, old, new, c in ps]
    rep.append(f'{name}: {BANK_NAMES.get(bank, bank)} bank scene {scene_no} from {BANK_NAMES[src.bank]} row {cfg["base"]} ({src.name(row["x1"])}, {src.name(row["x5"])}); '
               f'code at 0x{origin:08X}..0x{origin + len(blob):08X} ({len(blob)} bytes, {LIMIT - origin - len(blob)} free); '
               f'{len(new_actors) + len(char_actors)} actors ({", ".join(f"{k}={v}" for k, v in ids.items())}), '
               + (f'character sprites at 0x{chars[0]:06X} (variant {chars[1]}, {chars[2]} bytes), ' if chars else '')
               + f'{len(cfg.get("talk", []))} talk entries, ' + (f'{len(cfg["cells_plan"])} cell events, ' if cfg.get('cells_plan') else '')
               + f'{len(msgs)} messages from 0x{first:X} ({len(x5data)} bytes)'
               + (f', {len(cfg["chests"])} chest edits' if cfg.get('chests') else ''))
    return row, bytes(x1), x5data, patches


def battle_tables(x1):
    """[(table index 1..5, file offset of the table)] of a battle scene: header slot 3 (0x0605E024) points at
    P, P+0 at five placement-table pointers (docs/BATTLE_TABLES.md)"""
    rl = lambda a: struct.unpack_from('>I', x1, a - B)[0]
    p = rl(B + 0x24)
    if not B <= p < B + len(x1): raise SystemExit('not a battle scene (header slot 3)')
    q = rl(p)
    return [(k + 1, rl(q + 4 * k) - B) for k in range(5) if rl(q + 4 * k)]


TOKENS = {0x5B, 0xB7, 0xBC}         # placement tokens (guest character, X019's Ally Dragon and Monster)
RESERVE_OFF = 0x7F                  # a removed monster's group: a reserve no script calls in


BARREL = 0x5F                       # X012 forces side 9; drawn as the map's mesh 3; slot +50: its broken flag
BARREL_SLOT = bytes.fromhex('005f00160015000000000000000000ff000901ffffffffffffffffffffffffffffffffffff00ffff00ffff00ffff'
                            '000000000c70')   # S3's X1BTL312 table 4 slot 36: every S3 barrel's +10..+49 are these


def idle_script(spec, x, y, z, where):
    """a scene actor's idle behaviour (scene.json actor "script") as object-script words (X005's VM, docs/SCENE_API.md;
    jumps by word index, so a script is never rewritten): still (stands, idle animation), wander (S3's town wanderers,
    X1DLMA_J's words: random steps within 3 cells of its place), look (looks left and right now and then), pace X,Z
    (walks to the cell and back, a pause at each end, forever)"""
    s = spec.strip().lower()
    w = [21, 30, 1]                    # field 30 = 1 first, as every room person's script (X1A_RM01 0x0606192C: SET 30 1, END)
    if s == 'still': return w + [28, 1, 16]
    if s == 'wander':                  # X1A_RM01's own wanderer: speed 1.0 / 0.5, walking, WANDER 16.0 16.0 96.0, forever
        return w + [21, 15, 0x10000, 21, 16, 0x8000, 28, 2, 8, 0x100000, 0x100000, 0x600000, 1, 12, 0xFFFF, 11]
    if s in ('look', 'look around'):
        for d, pause in ((0x200, 40), (-0x400, 40), (0x200, 120)):
            at = len(w); w += [22, 3, d & 0xFFFFFFFF, 0, 1, 12, 16, at, 0, pause]
        return w + [12, 0xFFFF, 3]
    m = re.fullmatch(r'pace\s+(-?\d+(?:\.\d+)?)\s*,\s*(-?\d+(?:\.\d+)?)', s)
    if m:
        px, pz = (int(round((float(v) + 0.5) * 32 * 65536)) for v in m.groups())
        return w + [21, 15, 0x10000, 21, 16, 0x8000,
                    28, 2, 3, px, y, pz, 1, 28, 1, 0, 60, 28, 2, 3, x, y, z, 1, 28, 1, 0, 60, 12, 0xFFFF, 9]
    raise SystemExit(f'{where}: "script": base, still, wander, look, pace X,Z or a script address')


def ai_target(v, x1, off, where):
    """an AI order's target byte (docs/BATTLE_TABLES.md "AI"): none, "point X,Y" (a target point of the table, added
    when it is new), "point K", "path K", "monster 0x80" (a monster unit), "character N" (3-49), "slot unit" (the
    slot's +50 unit), {"path": [[x, y], ...]} (a path of the table, added when new), or a number"""
    if isinstance(v, dict) and 'path' in v: return 192 + ai_path([tuple(p) for p in v['path']], x1, off, where)
    s = str(v).strip().lower()
    if s in ('', 'none'): return 0xFF
    m = re.fullmatch(r'point\s+(-?\d+)\s*,\s*(-?\d+)', s)
    if m:
        p = (int(m.group(1)), int(m.group(2)))
        npt = struct.unpack_from('>h', x1, off + 4)[0]
        for k in range(npt):
            if struct.unpack_from('>hh', x1, off + 0xBBA + 4 * k) == p: return 50 + k
        if npt >= 32: raise SystemExit(f'{where}: the table has 32 AI points already')
        struct.pack_into('>hh', x1, off + 0xBBA + 4 * npt, *p); struct.pack_into('>h', x1, off + 4, npt + 1)
        return 50 + npt
    for pat, base_, hi in ((r'point\s+(\d+)', 50, 31), (r'path\s+(\d+)', 192, 31), (r'(?:monster|unit)\s+(\S+)', 0, 0xA0),
                           (r'char(?:acter)?\s+(\S+)', 0, 49)):
        m = re.fullmatch(pat, s)
        if m:
            k = int(m.group(1), 0)
            if pat.startswith('(?:monster') and not 0x80 <= k <= 0xA0: raise SystemExit(f'{where}: monster units are 0x80-0xA0')
            if pat.startswith('char') and not 3 <= k <= 49: raise SystemExit(f'{where}: an AI order can name characters 3-49')
            if base_ and not 0 <= k <= hi: raise SystemExit(f'{where}: {s}: 0..{hi}')
            return base_ + k
    if s == 'slot unit': return 2
    t = num(s)
    if t is None or not 0 <= t <= 0xFF: raise SystemExit(f'{where}: an AI target: none, point X,Y, point K, path K, monster 0x80, character N or a byte')
    return t


def ai_region(v, x1, off, where):
    """a trigger's region: an index of the table's regions, or "X0,Y0 X1,Y1" (cells, corners included: added when new)"""
    if isinstance(v, int): return v
    m = re.fullmatch(r'(-?\d+)\s*,\s*(-?\d+)\s+(-?\d+)\s*,\s*(-?\d+)', str(v).strip())
    if not m:
        r = num(v)
        if r is None: raise SystemExit(f'{where}: a region: an index or "X0,Y0 X1,Y1"')
        return r
    xa, ya, xb, yb = (int(g) for g in m.groups())
    xa, xb = sorted((xa, xb)); ya, yb = sorted((ya, yb))
    rec = bytes([4, 0]) + struct.pack('>8h', xa, ya, xa, yb, xb, yb, xb, ya)     # a quad as S3's (type 4)
    nreg = struct.unpack_from('>h', x1, off + 2)[0]
    for k in range(nreg):
        if x1[off + 0xA9A + 18 * k: off + 0xA9A + 18 * (k + 1)] == rec: return k
    if nreg >= 16: raise SystemExit(f'{where}: the table has 16 regions already')
    x1[off + 0xA9A + 18 * nreg: off + 0xA9A + 18 * (nreg + 1)] = rec; struct.pack_into('>h', x1, off + 2, nreg + 1)
    return nreg


AI_PRESETS = ('attack', 'hold', 'guard', 'wait N', 'guard 0x80', 'go X,Y')


def ai_path(points, x1, off, where):
    """a path of the table (+0xC3A, 22 bytes: 1, -1, count, 4 points; S3 303's own shape) for AI target bytes 192+k"""
    if not 2 <= len(points) <= 4: raise SystemExit(f'{where}: a path has 2-4 points')
    rec = struct.pack('>hhh', 1, -1, len(points)) + b''.join(struct.pack('>hh', px, py) for px, py in points)
    rec += struct.pack('>hh', 0, 63) * (4 - len(points))
    npath = struct.unpack_from('>h', x1, off + 6)[0]
    for k in range(npath):
        if x1[off + 0xC3A + 22 * k: off + 0xC3A + 22 * (k + 1)] == rec: return k
    if npath >= 32: raise SystemExit(f'{where}: the table has 32 paths already')
    x1[off + 0xC3A + 22 * npath: off + 0xC3A + 22 * (npath + 1)] = rec; struct.pack_into('>h', x1, off + 6, npath + 1)
    return npath


AI_FLAG_BITS = 0x669E      # slot +48 bits that steer the AI: 0x02 still, 0x04 / 0x400 whoever hit it last, 0x08 / 0x2000
                           # not until a flag, 0x10 favours a unit, 0x80 hold stays at 2 cells, 0x200 strategy order 3,
                           # 0x4000 short moves while flag 0x13B is clear (docs/BATTLE_TABLES.md "Slot flags")


def ai_preset(v, x, y):
    """a slot's "ai" as a word (docs/BATTLE_TABLES.md "AI orders"): attack (S3's default, mode 15), hold (stays within 2
    cells of its place, 4 once hurt: order p1 F0, p2 1), guard (within 4 cells: p2 2), wait N (holds until a hero
    comes within N cells, then attacks: a region trigger to mode 1, which has no order), guard 0x80 (stays within 4
    cells of that monster unit; attacks freely once it falls: p1 F4), go X,Y (marches there, then attacks freely:
    p1 FA); else the dict as given"""
    if isinstance(v, dict): return v
    s = str(v).strip().lower()
    if s == 'attack': return {'mode': 15, 'orders': [], 'triggers': []}
    if s in ('hold', 'guard'): return {'mode': 0, 'orders': [[f'point {x},{y}', 0xF0, 1 if s == 'hold' else 2]], 'triggers': []}
    m = re.fullmatch(r'wait\s+(\d+)', s)
    if m:
        n = int(m.group(1))
        return {'mode': 0, 'orders': [[f'point {x},{y}', 0xF0, 1]], 'triggers': [{'region': f'{x - n},{y - n} {x + n},{y + n}', 'mode': 1}]}
    m = re.fullmatch(r'guard\s+(\S+)', s)
    if m: return {'mode': 0, 'orders': [[f'monster {m.group(1)}', 0xF4, 2]], 'triggers': []}
    m = re.fullmatch(r'go\s+(-?\d+)\s*,\s*(-?\d+)', s)
    if m: return {'mode': 0, 'orders': [[f'point {m.group(1)},{m.group(2)}', 0xFA, 2]], 'triggers': []}
    # patrol: from its place along the points and back, two paths marched in turn (orders 0 -> 1 -> 0, as S3 303 chains
    # them), until a hero comes within 3 cells of the route: then orders 2, which has none (attack)
    m = re.fullmatch(r'patrol((?:\s+-?\d+\s*,\s*-?\d+){1,3})', s)
    if m:
        pts = [(x, y)] + [(int(a), int(b)) for a, b in re.findall(r'(-?\d+)\s*,\s*(-?\d+)', m.group(1))]
        xs, ys = [p[0] for p in pts], [p[1] for p in pts]
        return {'mode': 0, 'orders': [[{'path': pts}, 0x1A, 1], [{'path': pts[::-1]}, 0x0A, 1]],
                'triggers': [{'region': f'{min(xs) - 3},{min(ys) - 3} {max(xs) + 3},{max(ys) + 3}', 'mode': 2}]}
    raise SystemExit(f'"ai": {v}: attack, hold, guard, wait N, guard 0x80, go X,Y, patrol X,Y [X,Y X,Y] or {{"mode", "orders", "triggers", "flags", "boss"}}')


FACINGS = ['north', 'north-east', 'east', 'south-east', 'south', 'south-west', 'west', 'north-west']


def facing_bits(v, where):
    """a slot's facing (scene.json "facing": a compass word or 0-7) as slot +16 bits 5-7 (north is +z)"""
    s = str(v).strip().lower().replace(' ', '-')
    k = FACINGS.index(s) if s in FACINGS else (int(s, 0) if re.fullmatch(r'0x[0-9a-f]+|\d+', s) else -1)
    if not 0 <= k <= 7: raise SystemExit(f'{where}: "facing" {v!r}: north, north-east ... north-west or 0-7')
    return k << 5


def apply_ai(x1, off, so, ai, where):
    """a slot's AI (docs/BATTLE_TABLES.md): "mode" (+15 low nibble: 0-3 an order set, 15 attack freely), "orders" (up to 4,
    one a mode: [target, p1, p2], +35), "triggers" (up to 4: {"region", "mode", "repeat"}: a hero in the region
    switches the unit to that mode, once, or each time the region is entered again; +19), "flags" (+48), "boss"
    (+16 bit 4: left out of the default target search)"""
    x, y = struct.unpack_from('>hh', x1, so + 2)
    if not isinstance(ai, dict):                 # a preset: the base slot's own AI bits go (S3 301's 0x600: whoever hit
        fl = struct.unpack_from('>H', x1, so + 48)[0]   # it last, else Gracia), the rest stays (0x40 inert, 0x1000...)
        struct.pack_into('>H', x1, so + 48, fl & ~AI_FLAG_BITS)
    ai = ai_preset(ai, x, y)
    if 'mode' in ai:
        md = int(ai['mode'])
        if md not in (0, 1, 2, 3, 15): raise SystemExit(f'{where}: "mode" 0-3 or 15')
        x1[so + 15] = (x1[so + 15] & 0xF0) | md
    if 'orders' in ai:
        if len(ai['orders']) > 4: raise SystemExit(f'{where}: 4 orders at most (modes 0-3)')
        for mo in range(4):
            o = ai['orders'][mo] if mo < len(ai['orders']) else None
            if not o: x1[so + 35 + 3 * mo: so + 38 + 3 * mo] = b'\xff\xff\x00'; continue
            tg, p1, p2 = (list(o) + [0xF0, 2])[:3]
            x1[so + 35 + 3 * mo: so + 38 + 3 * mo] = bytes([ai_target(tg, x1, off, where), num(p1) & 0xFF, num(p2) & 0xFF])
    if 'triggers' in ai:
        if len(ai['triggers']) > 4: raise SystemExit(f'{where}: 4 triggers at most')
        for k in range(4):
            tr = ai['triggers'][k] if k < len(ai['triggers']) else None
            if not tr: x1[so + 19 + 4 * k: so + 23 + 4 * k] = b'\xff\xff\xff\xff'; continue
            r = ai_region(tr['region'], x1, off, where)
            x1[so + 19 + 4 * k: so + 23 + 4 * k] = bytes([(r & 0x7F) | (0x80 if tr.get('repeat') else 0), 0x10, 0, int(tr.get('mode', 15)) & 0xFF])
    if 'flags' in ai: struct.pack_into('>H', x1, so + 48, num(ai['flags']) & 0xFFFF)
    if 'boss' in ai: x1[so + 16] = (x1[so + 16] & ~0x10) | (0x10 if ai['boss'] else 0)


def apply_ai_extras(x1, so, v, where):
    """a slot's movement and target extras (slot +48 flags, +50 param; docs/BATTLE_TABLES.md "Slot flags"):
    "still" (0x02: never moves, acts from its cell), "until_flag" F (0x08: doesn't move until flag F is set),
    "favours" a unit (0x10: of the units it can attack this turn, that one: a character id, or a monster unit
    0x80+), "revenge" (0x04: of the units it can attack this turn, whoever hit it last). Returns words for the log"""
    fl, out = struct.unpack_from('>H', x1, so + 48)[0], []
    if 'until_flag' in v and 'favours' in v: raise SystemExit(f'{where}: "until_flag" and "favours" share the slot\'s +50: one of them')
    if 'still' in v:
        fl = fl | 0x02 if v['still'] else fl & ~0x02; out.append('still' if v['still'] else 'moves')
    if 'revenge' in v:
        fl = fl | 0x04 if v['revenge'] else fl & ~0x04; out.append('revenge' if v['revenge'] else 'no revenge')
    for key, bit in (('until_flag', 0x08), ('favours', 0x10)):
        if key not in v: continue
        p = v[key]
        if p in (None, False, ''):
            fl &= ~bit; continue
        p = num(p)
        if key == 'until_flag' and not 0 < p < 0x1000: raise SystemExit(f'{where}: "until_flag" is a flag id (1-0xFFF)')
        if key == 'favours' and not (0 <= p < 60 or 0x80 <= p < 0xBC): raise SystemExit(f'{where}: "favours" is a character id (0-59) or a monster unit (0x80-0xBB)')
        fl |= bit; struct.pack_into('>h', x1, so + 50, p); out.append(f'{key} 0x{p:X}')
    struct.pack_into('>H', x1, so + 48, fl)
    return out


BATTLE_ONCE = 0x360                # flags 0x360-0x37E: a compiled battle's events that run once (no game battle
                                    # uses them; 0x300-0x37F are cleared when a battle loads)
SLOT_WORD = {6: 0x50, 8: 0x68, 9: 0x74, 10: 0x80}   # header slot k's target word (12 k + 8): before a turn, after an
                                                    # action, victory, defeat
SLOT_WORD.update({0: 0x08, 11: 0x8C, 27: 0x14C})   # the scene set up (start, after each combat scene), retreat, after
                                                    # deployment (X007 0x060568B0, 0x06059A10; X012 0x06074BF8)

# the battle extras (scenes/sdk/battle_extras.c): the engine addresses they use on each disc. X002 exports 11-14 are
# the same code on all four; X006's light-table tint is export 25 (S2: 22), its Gouraud build export 11; the light
# table and angles X006 variables; the fade-in colour, 1ST's fade start and frame jobs, SGL's sprite put and the
# screen's near depth (found by their code on each disc, 10 Nov 2026)
EXTRAS_AT = {
    'S3': dict(X002=0x0602A000, X006=0x06043D00, X006_TINT=25, LIGHT_ANG=0x060488D0, LIGHT_TAB=0x060488D6,
               FADE_BASE=0x0602194C, FADE_START=0x060140D0, TASK_ADD=0x06010C64, SPRITE=0x06005544, NEAR=0x06023A18),
    'PD': dict(X002=0x0602A000, X006=0x06043D00, X006_TINT=25, LIGHT_ANG=0x060488D0, LIGHT_TAB=0x060488D6,
               FADE_BASE=0x0602191C, FADE_START=0x060140A4, TASK_ADD=0x06010C64, SPRITE=0x06005544, NEAR=0x060239E8),
    'S2': dict(X002=0x0602A000, X006=0x06044800, X006_TINT=22, LIGHT_ANG=0x06048DF0, LIGHT_TAB=0x06048DF6,
               FADE_BASE=0x060217C0, FADE_START=0x06014128, TASK_ADD=0x06010C68, SPRITE=0x06005544, NEAR=0x06023898),
    'S1': dict(X002=0x06028800, X006=0x06046000, X006_TINT=21, LIGHT_ANG=0x0604A0B0, LIGHT_TAB=0x0604A1F0,
               FADE_BASE=0x0601FF74, FADE_START=0x0601471C, TASK_ADD=0x06011268, SPRITE=0x0600403C, NEAR=0x06022058),
}
# S1's battle headers have no warp slot: its slot k is S3's k + 1 from 2 on (PORT_S1.md 6; the stubs S1's X007 and
# X012 call: 3-10, 25, 26 where S3's call 4-11, 26, 27)
HEADER_SLOT = {'S1': lambda k: k if k < 2 else k - 1}
def slot_word(disc, k): return 12 * HEADER_SLOT.get(disc, lambda k: k)(k) + 8      # header slot k's target word
WEATHER = {None: 0, '': 0, 'none': 0, 'rain': 1, 'snow': 2, 'storm': 3}
STAT_KEYS = ('hp', 'mp', 'attack', 'defence', 'agility', 'move', 'luck')     # ExStat.d order; 'level' apart
STAT_TOP = {'level': 99, 'hp': 999, 'mp': 250, 'attack': 250, 'defence': 250, 'agility': 250, 'move': 15, 'luck': 250}


def extras_header(disc, ex):
    """extras_gen.h for battle_extras.c: the disc's addresses and the battle's settings (ex: {'stats': [(unit, monster,
    level, [7 deltas])], 'screen': (r, g, b), 'light': {'level': percent, 'tint': (r, g, b), 'angles': (x, y)},
    'weather': name})"""
    at = EXTRAS_AT[disc]
    h = ['#pragma once'] + [f'#define EX_{k} 0x{v:X}' for k, v in at.items()]
    st = ex.get('stats') or []
    h.append(f'#define EX_NSTATS {len(st)}')
    h.append('#define EX_STATS ' + ', '.join('{0x%X, 0x%X, %d, 0, {%s}}' % (u, m & 0xFF, lv, ', '.join(str(int(d)) for d in ds))
                                             for u, m, lv, ds in st))
    sc = ex.get('screen')
    h.append(f'#define EX_SCREEN {1 if sc else 0}')
    if sc: h += [f'#define EX_SCREEN_{c} ({int(v)})' for c, v in zip('RGB', sc)]
    li = ex.get('light')
    h.append(f'#define EX_LIGHT {1 if li else 0}')
    if li:
        h.append(f'#define EX_LEVEL 0x{round(li.get("level", 100) * 0x10000 / 100):X}')
        h += [f'#define EX_TINT_{c} ({int(v)})' for c, v in zip('RGB', li.get('tint') or (0, 0, 0))]
        if li.get('angles'): h += [f'#define EX_ANGLE_{c} ({int(v)})' for c, v in zip('XY', li['angles'])]
    h.append(f'#define EX_WEATHER {WEATHER[ex.get("weather")]}')
    return '\n'.join(h) + '\n'


def battle_script(sdir, cfg, x5, bank):
    """a battle scene's script.sfs -> (hooks, C source, messages [(label, codes)]) or (None, None, []): its battle
    events (on battle start, after each action, when X falls, on victory, on defeat) and named events"""
    path = os.path.join(sdir, cfg.get('script', 'script.sfs'))
    if not os.path.exists(path): return None, None, []
    import flagindex
    text = open(path, encoding='utf-8').read()
    sc = screenplay.parse(text, {}, character_names(x5), names=flagindex.names_for(bank), items=item_names() if screenplay.needs_items(text) else None)
    if sc.errors: raise SystemExit(f'{path}:\n' + '\n'.join(f'  line {l}: {m}' for l, m in sc.errors))
    bad = [e for e in sc.events if e['kind'] not in ('battle_start', 'after_action', 'unit_falls', 'victory', 'defeat', 'event')]
    if bad: raise SystemExit(f'{path}: line {bad[0]["line"]}: a battle takes battle events (on battle start, after each '
                             f'action, when NAME falls, on victory, on defeat) and named events, not {bad[0]["kind"]}')
    msgs, src = screenplay.c_source(sc, path=os.path.basename(path), battle=True)
    hooks = screenplay.battle_hooks(sc)
    hooks['arrive'] = [(s['a'].value, s['line']) for e in sc.events for s in screenplay.walk_steps(e['body'])
                       if s['op'] == 'arrive' and s['a'] is not None and s['a'].kind in ('actor', 'char')]
    shop = next((st for e in sc.events for st in screenplay.walk_steps(e['body']) if st['op'] in ('shop', 'forge', 'room_event')), None)
    if shop: raise SystemExit(f'{path}: line {shop["line"]}: shops and room events are for field scenes, not battles')
    return hooks, src, [(lab, message_codes(lines)) for lab, lines in msgs]


def reserve_units(x1):
    """the battle's reserve monster units (slot group >= 2), numbered as X012 deploys them: 0x80 up in table order,
    slots with a monster id and a cell (0x5B guests place a character and take no number; X019's tokens 0xB7 and 0xBC
    are monsters there and take one: X012 0x06074EC0, S2 X1BTL222's unit 0x8D)"""
    u, out = 0x80, set()
    for t, off in battle_tables(x1):
        for i in range(struct.unpack_from('>h', x1, off)[0]):
            so = off + 0x0A + 0x34 * i
            m, x = struct.unpack_from('>hh', x1, so)
            if m < 0 or m == 0x5B or x == -1: continue
            if (x1[so + 13] & 0x7F) >= 2: out.add(u)
            u += 1
    return out


def battle_code(name, x1, hooks, script_c, msg_defs, barrels, origin, extras=None, disc='S3'):
    """the code a compiled battle adds (after its tables): its header slots 6 (before a unit's turn), 8 (after
    every action), 9 (victory) and 10 (defeat) call the battle's own first, then the script's events (once a
    battle: flags BATTLE_ONCE...), and slot 8 marks broken barrels. With extras (extras_header: units' own stats,
    the light, the weather; scenes/sdk/battle_extras.c) slots 0, 27, 6, 9, 10 and 11 call those too.
    S3's slot numbers throughout (slot_word gives the disc's). -> (blob, {slot: address}, [log])"""
    hooks = hooks or {'start': None, 'after': None, 'victory': None, 'defeat': None, 'falls': []}
    ex = extras if extras and (extras.get('stats') or extras.get('screen') or extras.get('light') or WEATHER[extras.get('weather')]) else None
    sprites = (extras or {}).get('sprites') or []            # monsters whose sets X007 loads beside the sheet (mode 4)
    used = {6, 8, 9, 10} | ({0, 6, 9, 10, 11, 27} if ex else set()) | ({42} if sprites else set())
    orig = {}
    for k in sorted(used):
        w = slot_word(disc, k)
        if struct.unpack_from('>I', x1, w - 8)[0] != 0xD001402B: raise SystemExit(f'{name}: header slot {k} is not code')
        orig[k] = struct.unpack_from('>I', x1, w)[0]
    fns = [f for f in (hooks['start'], hooks['after'], hooks['victory'], hooks['defeat']) if f] + [f for _, f in hooks['falls']]
    if len(hooks['falls']) + 1 > 0x37F - BATTLE_ONCE: raise SystemExit(f'{name}: too many "when ... falls" events')
    g = ['#include "sf3.h"', '#include "scene_gen.h"', 'typedef s32 (*slot_fn)(s32, s32, s32, s32);',
         's32 sp_battle_result;                       /* [the battle is won / lost] */']
    g += [f'extern void {f}(void);' for f in fns]
    if ex: g += ['void ex_scene_start(void);', 'void ex_after_deploy(void);', 'void ex_turn(void);', 'void ex_end(void);']
    slots, log = {}, []
    if sprites:                       # slot 42 (a row in mode 4): the file's own list, then these monsters (bit 12 each)
        g += ['s32 scene_units_list(s32 a, s32 b, s32 c, s32 d)   /* slot 42: units whose sprite sets X007 loads */', '{',
              '    static const s16 own[] = {' + ', '.join(f'0x{0x1000 | m:X}' for m in sprites) + '};',
              '    s16 *out = (s16 *)a;', f'    s32 n = ((slot_fn)0x{orig[42]:08X})(a, b, c, d), k;',
              f'    for (k = 0; k < {len(sprites)}; k++) out[n++] = own[k];', '    out[n] = -1;', '    return n;', '}']
        slots[42] = 'scene_units_list'
        log.append(f'slot 42 lists {len(sprites)} monsters\' sprite sets')
    if ex:
        for k, fn, call, what in ((0, 'scene_setup', 'ex_scene_start', 'the scene set up (slot 0)'),
                                  (27, 'scene_deployed', 'ex_after_deploy', 'after deployment (slot 27)')):
            g += [f's32 {fn}(s32 a, s32 b, s32 c, s32 d)', '{', f'    s32 r = ((slot_fn)0x{orig[k]:08X})(a, b, c, d);',
                  f'    {call}();', '    return r;', '}']
            slots[k] = fn
        log.append('extras: ' + ', '.join(w for w, on in ((f'{len(ex["stats"])} units\' own stats', ex.get('stats')),
                                                          ('screen tint', ex.get('screen')), ('map light', ex.get('light')),
                                                          (f'weather {ex.get("weather")}', WEATHER[ex.get('weather')])) if on))
    if hooks['start'] or ex:
        g += ['s32 scene_turn(s32 a, s32 b, s32 c, s32 d)     /* slot 6: before a unit\'s turn */', '{']
        if ex: g.append('    ex_turn();')
        g += [f'    s32 r = ((slot_fn)0x{orig[6]:08X})(a, b, c, d);', '    if (r) return r;']
        if hooks['start']:
            g.append(f'    if (!flag_test(0x{BATTLE_ONCE:X})) {{ flag_set(0x{BATTLE_ONCE:X}); {hooks["start"]}(); }}')
            log.append(f'on battle start (slot 6, flag {BATTLE_ONCE:#x})')
        if ex: g.append('    ex_turn();                                  /* again: a cutscene sets the tint back */')
        g += ['    r = sp_battle_result; sp_battle_result = 0; return r;', '}']
        slots[6] = 'scene_turn'
    if hooks['after'] or hooks['falls'] or barrels or ex:          # (extras: after the story's cutscenes)
        g += ['s32 scene_after_action(s32 a, s32 b, s32 c, s32 d)   /* slot 8: after every action (nonzero ends) */', '{',
              f'    s32 r = ((slot_fn)0x{orig[8]:08X})(a, b, c, d);']
        if barrels:                               # each broken barrel's flag (its slot +50, X012 export 44): it stays
            g += ['    { s32 u, f;                       /* broken, as X1BTL302 0x0605E2F0 does */',
                  '      for (u = 0x80; u <= 0xBB; u++) {',
                  '          const u8 *rec = (const u8 *)CALLR1(X002(11), u);',
                  "          if (!rec || *(const s16 *)(rec + 0x82) > 0 || rec[0x78] != 0x5F) continue;",
                  '          if ((f = CALLR1(0x06070210, u)) != 0) flag_set(f);', '      } }']
            log.append('slot 8 marks broken barrels')
        g.append('    if (r) return r;')
        for k, (unit, f) in enumerate(hooks['falls']):
            fl = BATTLE_ONCE + 1 + k
            g.append(f'    if (!flag_test(0x{fl:X}) && unit_hp({unit}) <= 0) {{ flag_set(0x{fl:X}); {f}(); }}')
            log.append(f'{f} (unit {unit}, flag {fl:#x})')
        if hooks['after']: g.append(f'    {hooks["after"]}();'); log.append('after each action (slot 8)')
        if ex: g.append('    ex_turn();')
        g += ['    r = sp_battle_result; sp_battle_result = 0; return r;', '}']
        slots[8] = 'scene_after_action'
    for k, key, fn in ((9, 'victory', 'scene_victory'), (10, 'defeat', 'scene_defeat'), (11, 'retreat', 'scene_retreat')):
        if hooks.get(key) or ex:
            g += [f's32 {fn}(s32 a, s32 b, s32 c, s32 d)', '{'] + (['    ex_end();'] if ex else []) \
                 + ([f'    {hooks[key]}();'] if hooks.get(key) else []) + [f'    return ((slot_fn)0x{orig[k]:08X})(a, b, c, d);', '}']
            slots[k] = fn
            if hooks.get(key): log.append(f'on {key} (slot {k})')
    tmp = tempfile.mkdtemp(prefix='sf3battle_')
    try:
        open(os.path.join(tmp, 'scene_gen.h'), 'w').write('#pragma once\n' + ''.join(f'#define MSG_{lab} 0x{v:X}\n' for lab, v in msg_defs))
        open(os.path.join(tmp, 'glue.c'), 'w', encoding='utf-8').write('\n'.join(g) + '\n')
        srcs = [os.path.join(tmp, 'glue.c')]
        if ex:
            open(os.path.join(tmp, 'extras_gen.h'), 'w').write(extras_header(disc, ex))
            srcs.append(os.path.join(ROOT, 'scenes', 'sdk', 'battle_extras.c'))
        if script_c:
            open(os.path.join(tmp, 'script_gen.c'), 'w', encoding='utf-8').write(script_c); srcs.append(os.path.join(tmp, 'script_gen.c'))
        ld = open(os.path.join(ROOT, 'scenes', 'sdk', 'scene.ld')).read().replace('@ORIGIN@', f'0x{origin:08X}')
        open(os.path.join(tmp, 'scene.ld'), 'w').write(ld)
        libgcc = run([tool('gcc'), '-m2', '-mb', '-print-libgcc-file-name']).strip()
        elf = os.path.join(tmp, 'code.elf')
        run([tool('gcc')] + CFLAGS + ([f'-DSF3_{disc}'] if disc != 'S3' else [])
            + ['-I', os.path.join(ROOT, 'scenes', 'sdk'), '-I', tmp] + srcs + ['-T', os.path.join(tmp, 'scene.ld'), '-o', elf, libgcc])
        run([tool('objcopy'), '-O', 'binary', '-j', '.text', elf, os.path.join(tmp, 'code.bin')])
        blob = open(os.path.join(tmp, 'code.bin'), 'rb').read()
        syms = {p_[2].lstrip('_'): int(p_[0], 16) for p_ in (l.split() for l in run([tool('nm'), elf]).splitlines()) if len(p_) == 3}
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    return blob, {k: syms[f] for k, f in slots.items()}, log


def build_battle(sdir, cfg, src, rep, bank, mb, scenario=3, talk_table=None, item_id=None):
    """a battle of a mixed bank on a battle of `src` (any bank): its placement tables' monsters become the
    bank's (cfg "battle": "enemies" {base monster: bank monster} for every slot of that monster, "slots"
    {"table:slot": bank monster}; other monsters must be in the bank), its sprite sheet holds their sets
    (mixbank.MixBank.sheet), its dialogue bank the bank's monster names, its warp section the scene's
    "links" ({door: exit (1 victory, 2 defeat, 62 retreat), to: [scene, entry]}) or the base's"""
    name = os.path.basename(sdir)
    scene_no = scene_range(name, cfg, bank, src)
    bt = cfg['battle']
    base_tag = BANK_NAMES[src.bank]
    row = src.row(num(cfg['base']))
    if not row['chp']: raise SystemExit(f'{name}: base row {cfg["base"]} is not a battle (no battle id)')
    x1 = bytearray(src.read(row['x1']))
    if struct.unpack_from('>I', x1, 0)[0] != 0xD001402B: raise SystemExit(f'{name}: base scene has no scene header')
    cat = mb.cat[base_tag]

    def base_id(k):
        if re.fullmatch(r'(0x[0-9a-fA-F]+|\d+)', str(k)): return int(str(k), 0)
        return mb.find(f'{base_tag}:{k}')[1]['id']
    swap = {base_id(k): mb.id_of(v) for k, v in bt.get('enemies', {}).items()}
    # "slots": {"table:slot": monster, or {"monster", "x", "y", "remove"}}: its monster, its cell (any slot,
    # the force's places too), or no unit there: a monster kept as a reserve of group 0x7F, which no script
    # calls in (hidden, no turns, not counted for victory; docs/BATTLE_TABLES.md), so the later monster
    # units keep their ids, which the base battle's script may name; "add": [{"table", "monster", "x", "y",
    # "like": "table:slot"}]: more monsters after the table's slots (52 at most), with the AI settings of the
    # "like" slot (default the table's first monster slot)
    # "facing" (any slot, the force's places too, and "add" entries): north, north-east ... north-west or 0-7, slot +16
    # bits 5-7 (north is +z; X012 gives units and force members (n << 13) as their angle). "remove" on a force place
    # takes it away (x = -1: X012 0x06074CD0 skips it without using up a member, so one fewer fights; 9 Nov 2026);
    # "add" entries with "force": true are new places after the table's slots (a copy of its first force place)
    slots, place = {}, {}
    for k, v in bt.get('slots', {}).items():
        t_, s_ = str(k).split(':'); key = (int(t_), int(s_))
        v = v if isinstance(v, dict) else {'monster': v}
        if v.get('monster'): slots[key] = mb.id_of(v['monster'])
        if v.get('remove') or 'x' in v or 'y' in v or 'ai' in v or v.get('reserve') or v.get('ally') or 'facing' in v: place[key] = v
    tabs, added = dict(battle_tables(x1)), {}
    for k, a_ in enumerate(bt.get('add', [])):
        t = int(a_.get('table', next(iter(tabs))))
        if t not in tabs: raise SystemExit(f'{name}: "add" {k}: the base battle has no table {t}')
        off = tabs[t]; n = struct.unpack_from('>h', x1, off)[0]
        if n >= 52: raise SystemExit(f'{name}: "add" {k}: table {t} has 52 slots already')
        if a_.get('force'):                       # a new place for a force member: a copy of the table's first one
            src_ = next((off + 0x0A + 0x34 * i for i in range(n) if struct.unpack_from('>h', x1, off + 0x0A + 0x34 * i)[0] == -1), None)
            if src_ is None: raise SystemExit(f'{name}: "add" {k}: table {t} has no force place to copy')
            so = off + 0x0A + 0x34 * n
            x1[so:so + 0x34] = x1[src_:src_ + 0x34]
            struct.pack_into('>hh', x1, so + 2, int(a_['x']), int(a_['y']))
            if 'facing' in a_: x1[so + 16] = (x1[so + 16] & 0x1F) | facing_bits(a_['facing'], f'{name}: "add" {k}')
            struct.pack_into('>h', x1, off, n + 1)
            continue
        if a_.get('like'):
            lt, ls = (int(x) for x in str(a_['like']).split(':'))
            src_ = tabs[lt] + 0x0A + 0x34 * ls
        else:
            src_ = next((off + 0x0A + 0x34 * i for i in range(n) if struct.unpack_from('>h', x1, off + 0x0A + 0x34 * i)[0] >= 0
                         and struct.unpack_from('>h', x1, off + 0x0A + 0x34 * i)[0] not in TOKENS), None)
            if src_ is None: raise SystemExit(f'{name}: "add" {k}: table {t} has no monster slot to copy (give "like")')
        so = off + 0x0A + 0x34 * n
        x1[so:so + 0x34] = x1[src_:src_ + 0x34]
        mid = mb.id_of(a_['monster'])
        struct.pack_into('>hhh', x1, so, mid, int(a_['x']), int(a_['y']))
        if mid == BARREL:                         # a barrel as S3's (302, 308, 312, 318): its slot bytes (group 0,
            x1[so + 10:so + 50] = BARREL_SLOT[10:50]               # side 9, no AI orders), no item unless given; its
            struct.pack_into('>hh', x1, so + 6, 0, 0)               # flag (+50) keeps it broken: S3 gives every barrel one
            if 'flag' not in a_: raise SystemExit(f'{name}: "add" {k}: a barrel needs a "flag" (set once it is broken)')
        if 'item' in a_:                          # held item (+6), dropped when it falls (+8 = 1, as S3's barrels)
            struct.pack_into('>hh', x1, so + 6, item_id(a_['item'], f'{name}: "add" {k}'), 1)
        if 'flag' in a_:
            if mid != BARREL: raise SystemExit(f'{name}: "add" {k}: "flag" is for barrels (monster 0x5F)')
            fl = num(a_['flag'])
            if not 0 <= fl < 0x1000: raise SystemExit(f'{name}: "add" {k}: flag {fl:#x}: 0..0xFFF')
            struct.pack_into('>H', x1, so + 50, fl)
        if 'ai' in a_: apply_ai(x1, off, so, a_['ai'], f'{name}: "add" {k}')
        if any(k_ in a_ for k_ in ('still', 'until_flag', 'favours', 'revenge')): apply_ai_extras(x1, so, a_, f'{name}: "add" {k}')
        if a_.get('reserve'): x1[so + 13] = (x1[so + 13] & 0x80) | 2      # waits off the field until [Name arrives]
        if a_.get('ally'): x1[so + 17] = 0                                  # side 0: an AI-controlled ally
        if 'facing' in a_: x1[so + 16] = (x1[so + 16] & 0x1F) | facing_bits(a_['facing'], f'{name}: "add" {k}')
        struct.pack_into('>h', x1, off, n + 1)
        added[(t, n)] = mid
    ids, done, log, removed, removed_ids = set(), set(), [], set(), []
    for t, off in battle_tables(x1):
        n = struct.unpack_from('>h', x1, off)[0]
        for i in range(n):
            so = off + 0x0A + 0x34 * i
            if (t, i) in place:
                v = place[(t, i)]
                if v.get('remove') and struct.unpack_from('>h', x1, so)[0] == -1:     # a force place taken away
                    struct.pack_into('>h', x1, so + 2, -1); log.append(f'{t}:{i} force place taken away')
                elif v.get('remove'):
                    if struct.unpack_from('>h', x1, so)[0] < 0 or struct.unpack_from('>h', x1, so)[0] in TOKENS:
                        raise SystemExit(f'{name}: "slots" {t}:{i}: only monster slots and force places can be removed')
                    x1[so + 13] = (x1[so + 13] & 0x80) | RESERVE_OFF; x1[so + 15] = (x1[so + 15] & 0xF0) | 0xF
                    removed.add((t, i)); log.append(f'{t}:{i} kept off the field')
                else:
                    struct.pack_into('>hh', x1, so + 2, int(v.get('x', struct.unpack_from('>h', x1, so + 2)[0])),
                                     int(v.get('y', struct.unpack_from('>h', x1, so + 4)[0])))
                if 'facing' in v:
                    x1[so + 16] = (x1[so + 16] & 0x1F) | facing_bits(v['facing'], f'{name}: "slots" {t}:{i}'); log.append(f'{t}:{i} facing')
                if 'ai' in v:                         # after the move: "hold" and "wait" take the slot's new cell
                    apply_ai(x1, off, so, v['ai'], f'{name}: "slots" {t}:{i}'); log.append(f'{t}:{i} AI')
                if any(k_ in v for k_ in ('still', 'until_flag', 'favours', 'revenge')):
                    log.append(f'{t}:{i} ' + ', '.join(apply_ai_extras(x1, so, v, f'{name}: "slots" {t}:{i}')))
                if v.get('reserve'):                  # waits off the field until a script's [Name arrives] (group 2)
                    x1[so + 13] = (x1[so + 13] & 0x80) | 2; log.append(f'{t}:{i} reserve')
                if v.get('ally'):                     # side 0: an AI-controlled ally of the force (X012 sets +0x96)
                    x1[so + 17] = 0; log.append(f'{t}:{i} ally')
                done.add((t, i))
            m = struct.unpack_from('>h', x1, so)[0]
            if (t, i) in added: ids.add(added[(t, i)]); continue      # already the bank's monster
            if m < 0 or m in TOKENS: continue
            if (t, i) in removed:                     # off the field: any monster of the battle will do
                new = slots.get((t, i)) or swap.get(m) or mb.key.get((base_tag, m))
                if new is None: removed_ids.append(so); continue
                struct.pack_into('>h', x1, so, new); continue
            if (t, i) in slots: new = slots[(t, i)]; done.add((t, i))
            elif m in swap: new = swap[m]
            else:
                if (base_tag, m) not in mb.key:
                    nm_ = cat[m]['name'] if m < len(cat) else '?'
                    raise SystemExit(f'{name}: table {t} slot {i}: {base_tag} monster {m:#x} ({nm_}) is not in bank {bank}: '
                                     f'add "{base_tag}:{m:#x}" to the bank\'s monsters, or replace it ("enemies" / "slots")')
                new = mb.key[(base_tag, m)]
            struct.pack_into('>h', x1, so, new); ids.add(new)
            if new != m: log.append(f'{t}:{i} {m:#x}->{new:#x}')
    for so in removed_ids:                           # a removed slot whose monster the bank lacks: the battle's first
        struct.pack_into('>h', x1, so, min(ids) if ids else next(iter(mb.by_id)))
    for k in (set(slots) | set(place)) - done: raise SystemExit(f'{name}: "slots" {k[0]}:{k[1]}: no slot there')
    if bt.get('add'): log.append(f'{len(bt["add"])} added')
    # X012 places the table of the scenario byte (game state +0x101; docs/BATTLE_TABLES.md): S1's and the PD's
    # battles have table 1, S2's table 2, S3's table 3. A battle of another scenario has its table moved to the
    # bank's scenario (the force members of that force fill its -1 slots)
    rl = lambda a: struct.unpack_from('>I', x1, a - B)[0]
    q = rl(rl(B + 0x24)) - B
    qs = [struct.unpack_from('>I', x1, q + 4 * k)[0] for k in range(5)]
    if not qs[scenario - 1]:
        k = next((k for k in range(3) if qs[k]), None)
        if k is None: raise SystemExit(f'{name}: the base battle has no placement table 1-3')
        # moved, not shared: X012 deploys every table that is there (1-4), so a table under two numbers
        # placed each monster twice, the second set hidden but counted for victory (build 78 fix)
        struct.pack_into('>I', x1, q + 4 * (scenario - 1), qs[k]); struct.pack_into('>I', x1, q + 4 * k, 0)
        sp = rl(rl(B + 0x24) + 8)                  # P+8: per table, its spawn points' flag bytes
        if B <= sp < B + len(x1) and not rl(sp + 4 * (scenario - 1)):
            struct.pack_into('>I', x1, sp - B + 4 * (scenario - 1), rl(sp + 4 * k)); struct.pack_into('>I', x1, sp - B + 4 * k, 0)
        log.append(f'table {k + 1} moved to table {scenario} (scenario {scenario})')
    # the warp section under this scene's number
    if cfg.get('links') is not None:
        wp = struct.pack('>I', scene_no) + b''.join(struct.pack('>I', link_word(l))
                                                      for l in cfg['links']) + struct.pack('>I', 0x1FF)
    else:
        wp = own_warps(x1, num(cfg['base']), scene_no)
    # the scene's own tables and code go past the file and past the memory the battle uses beyond it (literals
    # pointing there: X1BTL301 writes its file end +0, +8, +0x10), else a warp table there was overwritten
    barrels = any('flag' in a_ for a_ in bt.get('add', []))
    x5 = x5lib.X5(src.read(row['x5']), src.name(row['x5']))
    hooks, script_c, smsgs = battle_script(sdir, cfg, x5, bank)
    if hooks and hooks.get('arrive'):                 # [Name arrives] only brings in a reserve
        res = reserve_units(x1)
        for v, line in hooks['arrive']:
            if v not in res:
                raise SystemExit(f'{name}: script line {line}: unit 0x{v:X} is not a reinforcement (tick "a reinforcement" on its '
                                 f'slot, scene.json "reserve": true); reserves here: {", ".join(f"0x{r:X}" for r in sorted(res)) or "none"}')
    first = len(x5.strings)
    if first + len(smsgs) > MSG_LIMIT: raise SystemExit(f'{name}: messages reach 0x{MSG_LIMIT:X} (the battle\'s bank has {MSG_LIMIT - first} free)')
    code = bool(barrels or script_c)
    post = [v for v in (struct.unpack_from('>I', x1, i)[0] for i in range(0, len(x1) - 3, 2)) if B + len(x1) <= v < LIMIT]
    end = (len(x1) + 3) & ~3
    at = (max([B + len(x1)] + post) + 0x103) & ~3
    need = len(wp) + (len(talk_table) * 12 + 12 if talk_table is not None else 0) + (0x100 if code else 0)
    if at + need > LIMIT:
        if talk_table is not None or code: raise SystemExit(f"{name}: no room past the battle's memory for its tables")
        at = B + end; rep.append(f'  note: {name}: the warp table sits where the battle may keep variables (no room past them)')
    x1 += bytes(at - B - len(x1)) + wp
    struct.pack_into('>I', x1, 0x18, at)
    x1 += bytes(-len(x1) % 4)
    if talk_table is not None:                    # header slot 1 with the scene's chests (plan_chests)
        tb = b''.join(talk_table) + struct.pack('>III', 0xFFFF0000, 0, 0)
        if B + len(x1) + len(tb) > LIMIT: raise SystemExit(f'{name}: no room for the talk table')
        struct.pack_into('>I', x1, 0x0C, B + len(x1)); log.append(f'talk table at {B + len(x1):#x} ({len(talk_table)} entries)')
        x1 += tb
    if code:                                      # the script's events and the barrels: header slots 6, 8, 9, 10
        blob, slots_, clog = battle_code(name, x1, hooks, script_c, [(lab, first + i) for i, (lab, _) in enumerate(smsgs)],
                                         barrels, B + len(x1))
        if B + len(x1) + len(blob) > LIMIT: raise SystemExit(f'{name}: no room for its code ({len(blob)} bytes; '
                                                             f'{LIMIT - B - len(x1)} free past the battle\'s memory)')
        at_ = B + len(x1); x1 += blob
        for k, a_ in slots_.items(): struct.pack_into('>I', x1, SLOT_WORD[k], a_)
        log.append(f'code {len(blob)} bytes at {at_:#x} ({LIMIT - B - len(x1)} free): ' + ', '.join(clog))
    strings = bank_names([list(s) for s in x5.strings], mb.names()) + [list(c) for _, c in smsgs]
    if smsgs: log.append(f'{len(smsgs)} messages from 0x{first:X}')
    x5data = x5lib.encode(strings, x5.font_base, x5.font_kanji, check=False)
    if len(x5data) > x5lib.X5_RAM_LIMIT: raise SystemExit(f'{name}: dialogue bank too big ({len(x5data)} bytes)')
    sheet = mb.sheet(src.read(row['chr']), base_tag, ids)
    if len(sheet) > 0x80000: raise SystemExit(f'{name}: sprite sheet {len(sheet)} bytes (512 KB at most, cart/banks.c CHR_MAX)')
    rep.append(f'{name}: bank {bank} battle {scene_no} on {base_tag} row {cfg["base"]} ({src.name(row["x1"])}, battle id '
               f'{row["chp"]:#x}): monsters {", ".join(f"{i:#x}" for i in sorted(ids))}; {", ".join(log) or "no changes"}; '
               f'sheet {src.size(row["chr"])} -> {len(sheet)} bytes')
    return row, bytes(x1), x5data, sheet


def spare(data, limit):
    """the file padded with zeros to its sector's end plus 4 KB (within what its RAM area allows), so the
    scene editor can patch a grown scene into an existing test image in place (tools/disc/quick_patch.py)"""
    n = min(((len(data) + 0x7FF) & ~0x7FF) + 0x1000, limit)
    return bytes(data) + bytes(max(0, n - len(data)))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--base-count', type=int); ap.add_argument('--only')
    ap.add_argument('--skip', help='scene folders to leave out (comma-separated): unfinished ones')
    ap.add_argument('--scenes', default=os.path.join(ROOT, 'scenes')); ap.add_argument('--no-test', action='store_true')
    ap.add_argument('--port', action='append', default=[], help="a port's scenes.json (row mpd 'bankN:row')")
    ap.add_argument('--banks', default=os.path.join(ROOT, 'scenes', 'banks'), help='mixed monster banks (*.json)')
    a = ap.parse_args()
    ITEMS['work'] = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(a.port[0])))) if a.port else None
    iso = Iso(x5lib.DISCS['S3']); files = list(iso.walk()); by = {e['dirindex']: e for e in files}
    x002e = next(e for e in files if e['name'] == 'X002.BIN'); x002 = iso.read(x002e['lba'], x002e['size'])
    base_count = a.base_count or max(by) + 1
    names = sorted(d for d in os.listdir(a.scenes) if os.path.exists(os.path.join(a.scenes, d, 'scene.json')))
    if a.only: names = [n for n in names if n in a.only.split(',')]
    if a.skip: names = [n for n in names if n not in a.skip.split(',')]
    ported, sources, fmaps = {}, {0: S3Source(iso, by, x002)}, {}
    SHOP_TEXT['src'] = sources[0]
    for pj in a.port:
        js_ = json.load(open(pj, encoding='utf-8'))
        for b_, bk in js_.get('banks', {}).items():
            ported[int(b_)] = bk['rows']
            sources[int(b_)] = PortSource(int(b_), bk['rows'], os.path.dirname(os.path.abspath(pj)), sources[0])
        for tag, fm in js_.get('file_maps', {}).items():   # a source disc's file ids -> the merged disc's
            fmaps[tag] = (fm, os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(pj)))))
    extra_maps = {}                                 # 'TAG:NAME' -> (output file name, bytes): maps no port took
    # mixed monster banks (scenes/banks/*.json, tools/monsters/mixbank.py): banks 4 and 5, monsters of any
    # scenario; their scenes take rooms and battles of any bank ("from": the base row's bank)
    mixed = {}
    defs = sorted(f for f in os.listdir(a.banks) if f.endswith('.json')) if os.path.isdir(a.banks) else []
    for f in defs:
        d_ = json.load(open(os.path.join(a.banks, f), encoding='utf-8'))
        if a.no_test and d_.get('test'): continue
        if not mixed:
            sys.path.insert(0, os.path.join(HERE, '..', 'monsters')); sys.path.insert(0, os.path.join(HERE, '..', 'port'))
            import monsters as monlib, mixbank
            work = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(a.port[0])))) if a.port else None
            if not work: raise SystemExit(f'{f}: a mixed bank needs the ports (--port) for its monsters')
            mw = monlib.Work(work); mcat = monlib.catalogue(mw)
        mb = mixbank.MixBank(d_, mw, mcat, f)
        if mb.bank in mixed: raise SystemExit(f'{f}: bank {mb.bank} is defined twice')
        mixed[mb.bank] = mb

    def map_ref(v):
        """a map by name, 'S3:NAME.MPD' / 'S1:...' / 'S2:...' / 'PD:...': its merged-disc file id, or an
        output file name for a map the merged disc doesn't have (copied from its source disc)"""
        tag, name = v.split(':', 1)
        if tag == 'S3':
            e = next((e for e in files if e['name'] == name), None)
            if e is None: raise SystemExit(f'no map {name} on the S3 disc')
            return e['dirindex']
        fm, work = fmaps.get(tag, (None, None))
        if fm is None: raise SystemExit(f'map {v}: needs the {tag} port (--port)')
        src = next((e for e in json.load(open(os.path.join(work, tag, 'files.json'), encoding='utf-8')) if e['name'] == name), None)
        if src is None: raise SystemExit(f'no map {name} on the {tag} disc')
        i = src['dirindex']
        if i < len(fm) and fm[i] != 0xFFFF: return fm[i]
        if v not in extra_maps:                     # converted as the ports convert their maps (port_scenes.py)
            sys.path.insert(0, os.path.join(HERE, '..', 'port')); import mpd as mpdconv
            siso = Iso(x5lib.DISCS[tag]); se = next(e for e in siso.walk() if e['name'] == name)
            d = mpdconv.model_chunk(mpdconv.to_s3(siso.read(se['lba'], se['size'])))[0]   # S2 header; S1 streaming models
            if tag == 'S1': d = mpdconv.clear_backlight(mpdconv.zero_tint(d)[0])[0]        # S1's engine: no tint, no back-light
            extra_maps[v] = (f'_ZM{len(extra_maps):04X}.MPD', d)
        return extra_maps[v][0]

    def colval(k, v):
        if isinstance(v, str) and v.startswith('bank'):             # 'bankN:row': a ported scene's file
            b_, r_ = v[4:].split(':')
            return num(ported[int(b_)][int(r_)][k])
        if isinstance(v, str) and re.fullmatch(r'(S1|S2|S3|PD):\S+\.MPD', v):   # a map by name
            r_ = map_ref(v)
            return fid[r_] if isinstance(r_, str) else r_
        return num(v)
    def read_fid(fid):
        for s_ in sources.values():
            if isinstance(s_, PortSource) and fid in s_.files: return s_.read(fid)
        return sources[0].read(fid)

    def scene_map(cfg, src):
        """the bytes of the map a scene stands on: its row "mpd" override, else its base row's"""
        v = (cfg.get('row') or {}).get('mpd')
        if v is None: return src.read(src.row(num(cfg['base']))['mpd'])
        if isinstance(v, str) and re.fullmatch(r'(S1|S2|S3|PD):\S+\.MPD', v):
            r_ = map_ref(v)
            return extra_maps[v][1] if isinstance(r_, str) else read_fid(r_)
        if isinstance(v, str) and v.startswith('bank'):
            b_, r_ = v[4:].split(':')
            return sources[int(b_)].read(num(ported[int(b_)][int(r_)]['mpd']))
        return read_fid(num(v))

    items_ = {}
    def item_id(v, where):
        """an item by id or by name (the merged item table, tools/items/export_items.py)"""
        if isinstance(v, int) or re.fullmatch(r'(0x[0-9a-fA-F]+|\d+)', str(v)): return num(v)
        if not items_:
            sys.path.insert(0, os.path.join(HERE, '..', 'items')); import export_items
            work_ = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(a.port[0])))) if a.port else ''
            for i, nm in export_items.sf3_items(work_, None)[1].items(): items_.setdefault(nm.lower(), i)
        if str(v).lower() not in items_: raise SystemExit(f'{where}: no item named "{v}"')
        return items_[str(v).lower()]

    sys.path.insert(0, os.path.join(HERE, '..', 'mpd')); import mpd_edit
    built, rep, cfgs, dfr, battle_chr, bank_battles, scene_from = [], [], {}, {}, {}, {}, {}
    map_edits, bank_flags = {}, {}
    for n in names:
        cfg = json.load(open(os.path.join(a.scenes, n, 'scene.json'), encoding='utf-8'))
        if a.no_test and cfg.get('test'): continue
        bank = num(cfg.get('bank', 0))
        if bank >= 4:                                # a mixed bank's scene: on a room or battle of any bank
            if bank not in mixed: raise SystemExit(f'{n}: bank {bank} has no definition in {a.banks}')
            fb = cfg.get('from', 0)
            fb = {v: k for k, v in BANK_NAMES.items()}.get(fb, fb) if isinstance(fb, str) and not fb.isdigit() else num(fb)
            if fb not in sources: raise SystemExit(f'{n}: its base is in bank {fb}, which needs its port (--port)')
            src = sources[fb]
        elif bank not in sources: raise SystemExit(f'{n}: bank {bank} needs its port (--port WORK/port/<tag>bank/scenes.json)')
        else: src = sources[bank]
        chr_ = None
        sc = num(cfg['scene']) if 'scene' in cfg else num(cfg['rows'][0]['scene'])
        # the painters (build 79): chests (talk entries + event cells) and map edits -> the scene's own map
        talk_tab, edits = None, dict(cfg.get('map') or {})
        cells_ = script_cells(os.path.join(a.scenes, n), cfg)
        if cells_ and cfg.get('battle') is not None: raise SystemExit(f'{n}: cell events (on step / examine) are for rooms')
        if cfg.get('chests') or cfg.get('map') or cells_ or any('flag' in a_ for a_ in (cfg.get('battle') or {}).get('add', [])):
            mpd = scene_map(cfg, src)
            if cfg.get('chests'):
                bx1 = src.read(src.row(num(cfg['base']))['x1'])
                ta = struct.unpack_from('>I', bx1, 0x0C)[0] - B; base_talk = []
                while struct.unpack_from('>I', bx1, ta)[0] != 0xFFFF0000: base_talk.append(bx1[ta:ta + 12]); ta += 12
                grid = mpd_edit.read_chunk5(mpd)[0x6000:0x7000]
                talk_tab, ev, fl = plan_chests(n, cfg['chests'], base_talk, grid, item_id)
                mine = edits.get('events') or {}                # painted events may not touch the chests' cells or ids
                ids_ = {v_ & 15 for v_ in ev.values() if v_}
                for k_, v_ in mine.items():
                    kk = ','.join(str(num(t_)) for t_ in str(k_).split(','))
                    if ev.get(kk): raise SystemExit(f"{n}: map event {k_} paints over a chest's cell")
                    if num(v_) >> 4 == 3 and num(v_) & 15 in ids_: raise SystemExit(f"{n}: map event {k_} uses examine id {num(v_) & 15}, a chest's")
                edits['events'] = dict(ev, **mine)
                for f_, w_ in fl: bank_flags.setdefault((bank, f_), []).append(w_)
                ms = mpd_edit.meshes(mpd)
                if ms is not None and any('base' not in c for c in cfg['chests']):
                    need = {1} | ({2} if any(c.get('locked') for c in cfg['chests']) else set())
                    if need - ms: raise SystemExit(f'{n}: the map has no chest model (mesh {sorted(need - ms)}): chests would be invisible')
            if cells_:                                  # on step / examine: their ids and cells (after the chests')
                cfg['cells_plan'] = plan_cells(n, cells_, mpd_edit.read_chunk5(mpd)[0x6000:0x7000], edits)
            for k, a_ in enumerate((cfg.get('battle') or {}).get('add', [])):
                if 'flag' in a_: bank_flags.setdefault((bank, num(a_['flag'])), []).append(f'{n}: battle add[{k}]')
            if any(a_.get('monster') and mixed[bank].id_of(a_['monster']) == BARREL for a_ in (cfg.get('battle') or {}).get('add', [])) if bank in mixed else False:
                ms = mpd_edit.meshes(mpd)
                if ms is not None and 3 not in ms: rep.append(f'  warning: {n}: the map has no barrel model (mesh 3): added barrels are invisible')
            if edits: map_edits[(bank, sc)] = (mpd, edits)
        if cfg.get('battle') is not None:
            if bank < 4: raise SystemExit(f'{n}: "battle" scenes belong to a mixed bank (4, 5)')
            row, x1, x5, chr_ = build_battle(os.path.join(a.scenes, n), cfg, src, rep, bank, mixed[bank],
                                             num(mixed[bank].defn.get('scenario', 3)), talk_tab, item_id); patches = {}
        else:
            row, x1, x5, patches = build_one(os.path.join(a.scenes, n), cfg, src, sources[0], rep, bank,
                                             mixed[bank].names() if bank in mixed else None, talk_tab)
        if (bank, sc) in cfgs: raise SystemExit(f'{n}: bank {bank} scene {sc} is taken by another compiled scene')
        built.append((bank, sc, row, x1, x5)); cfgs[(bank, sc)] = cfg; scene_from[(bank, sc)] = src.bank
        if chr_ is not None:
            battle_chr[(bank, sc)] = chr_
            bid = colval('chp', cfg['row']['chp']) if 'chp' in (cfg.get('row') or {}) else row['chp']
            bank_battles.setdefault(bank, []).append((bid, BANK_NAMES[src.bank], row))
        for fn, ps in patches.items(): dfr.setdefault(fn, []).extend(ps)
    for (b_, f_), ws in sorted(bank_flags.items()):  # chest and barrel flags: one thing each per bank
        if len(ws) > 1: raise SystemExit(f'bank {b_} flag {f_:#x} is used by more than one chest or barrel: {"; ".join(ws)}')
        if not 0xE00 <= f_ <= 0xEFF: rep.append(f'  note: {ws[0]}: flag {f_:#x} is outside 0xE00-0xEFF (free in S3): check nothing else uses it')
    mod = os.path.join(a.out, 'mod'); os.makedirs(mod, exist_ok=True)
    for f in os.listdir(mod): os.remove(os.path.join(mod, f))
    fname = lambda kind, bank, sc: f'_Z{kind}{sc:04X}.BIN' if not bank else f'_Z{kind}{bank:X}{sc:03X}.BIN'
    out_files = {}
    for bank, sc, row, x1, x5 in built:
        out_files[fname('S', bank, sc)] = spare(x1, LIMIT - B); out_files[fname('T', bank, sc)] = spare(x5, x5lib.X5_RAM_LIMIT)
    for cfg in cfgs.values():                        # maps by name that the merged disc lacks: added files
        v = (cfg.get('row') or {}).get('mpd')
        if isinstance(v, str) and re.fullmatch(r'(S1|S2|S3|PD):\S+\.MPD', v): map_ref(v)
    for fn, data in extra_maps.values(): out_files[fn] = data
    edited_maps = {}
    for (bank, sc), (mpd, edits) in map_edits.items():   # the scene's own map (tools/mpd/mpd_edit.py)
        try: data, notes = mpd_edit.apply(mpd, edits)
        except ValueError as e: raise SystemExit(f'bank {bank} scene {sc}: {e}')
        fn = f'_ZN{bank:X}{sc:03X}.MPD'; out_files[fn] = data; edited_maps[(bank, sc)] = fn
        rep.append(f'bank {bank} scene {sc}: its own map {fn} ({len(mpd)} -> {len(data)} bytes; '
                   + ', '.join(f'{len(v)} {k}' for k, v in edits.items() if v) + ')' + ''.join(f'; {x}' for x in notes))
    for (bank, sc), data in battle_chr.items(): out_files[f'_ZC{bank:X}{sc:03X}.CHR'] = data
    for b_, mb in mixed.items():                     # the bank's sprite sets, figures, backgrounds; its data file (ids next)
        mb.set_battles(bank_battles.get(b_, []))
        out_files.update(mb.files()); out_files[mb.names_['data']] = b''
    # monster portraits (the status screen; src/sf3x.c sf3x_face_select, cart/facegen.c face_queue): S3's X017
    # list serves bank 0; the ported banks get their scenario's own list and faces, the mixed banks each
    # monster's from its scenario (build 78)
    portraits = {}
    if a.port:
        if not mixed:
            sys.path.insert(0, os.path.join(HERE, '..', 'monsters')); sys.path.insert(0, os.path.join(HERE, '..', 'port'))
            import monsters as monlib
            mw = monlib.Work(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(a.port[0])))))
        for b_ in sorted(set(ported) & {1, 2, 3}):
            tag = BANK_NAMES[b_]
            mons = [(i, tag, i) for g in monlib.portrait_groups(mw, tag) for i in g]
            portraits[b_] = monlib.bank_portraits(mw, mons)
        for b_, mb in mixed.items(): portraits[b_] = monlib.bank_portraits(mw, mb.portraits())
        for b_, (groups, faces) in portraits.items():
            if groups: out_files[f'_ZP{b_:X}000.DAT'] = faces
    fid = {fn: base_count + k for k, fn in enumerate(sorted(out_files))}
    for b_, mb in mixed.items():
        places = {}
        for (bank, sc), cfg in cfgs.items():           # place names (save slots, the location banner)
            if bank != b_: continue
            if cfg.get('place'): places[sc] = x5lib.text_to_codes(cfg['place'])[:-1]
        origins = {sc: scene_from[(bank, sc)] for (bank, sc) in cfgs if bank == b_}   # each scene's base scenario
        out_files[mb.names_['data']] = mb.data(fid, places, origins)
        rep += mb.report()
    for fn, data in out_files.items(): open(os.path.join(mod, fn), 'wb').write(data)
    for fn, ps in dfr.items():                   # edits of the game's own scene files (wizard DFR format)
        with open(os.path.join(mod, fn + '.DFR'), 'w', encoding='utf-8', newline='\r\n') as fo:
            fo.write(''.join(f'{o:X},{old:08X},{new:08X} ;{c}\n' for o, old, new, c in sorted(ps)))
    rows, bank_rows = [], {}
    for bank, sc, row, x1, x5 in built:
        cfg = cfgs[(bank, sc)]
        for rc in cfg.get('rows') or [dict(scene=sc)]:
            r = dict(row); r['x1'] = fid[fname('S', bank, sc)]; r['x5'] = fid[fname('T', bank, sc)]
            if (bank, sc) in battle_chr: r['chr'] = fid[f'_ZC{bank:X}{sc:03X}.CHR']
            r.update({k: colval(k, v) for k, v in cfg.get('row', {}).items() if k in COLS and k not in ('x1', 'x5')})
            if (bank, sc) in edited_maps: r['mpd'] = fid[edited_maps[(bank, sc)]]
            if 'of' in rc:                       # the room belongs to that scene: its location (no place banner,
                hr = dict(zip(COLS, struct.unpack_from('>8H', x002, S3_TABLE + 16 * num(rc['of']))))   # no
                r.update(location=hr['location'], chr=hr['chr'], music=hr['music'])   # location reset), sprites, music
            if 'location' in rc: r['location'] = num(rc['location'])
            if not num(rc['scene']) < 0x1C0: raise SystemExit(f'scene {rc["scene"]}: 0x1C0 and up are portals')
            out = dict(scene=num(rc['scene']), note=f'compiled scene {num(rc["scene"])}', **r)
            (rows if not bank else bank_rows.setdefault(str(bank), [])).append(out)
    rows.sort(key=lambda r: r['scene'])
    for v in bank_rows.values(): v.sort(key=lambda r: r['scene'])
    # mixed banks: their whole scene tables (rows of compiled scenes; numbers between them copy the first)
    banks_out = {}
    for b_, mb in mixed.items():
        rs = {r['scene']: r for r in bank_rows.pop(str(b_), [])}
        if not rs: raise SystemExit(f'bank {b_}: no scenes')
        first = rs[min(rs)]
        tab = [{k: v for k, v in (rs.get(i) or dict(first, note=f'(padding: scene {i} of bank {b_} is not defined)')).items()
                if k != 'scene'} for i in range(max(rs) + 1)]
        d_ = mb.defn
        if d_.get('battle_flags', 'own') not in ('own', 'shared'): raise SystemExit(f'bank {b_}: battle_flags is "own" or "shared"')
        banks_out[str(b_)] = dict(rows=tab, data=fid[mb.names_['data']], name=d_.get('name', ''),
                                  own_battles=d_.get('battle_flags', 'own') == 'own',
                                  complete={'question': (d_.get('complete') or {}).get('question', ''),
                                            'texts': [x.get('text', '') for x in (d_.get('complete') or {}).get('next', [])]},
                                  **{k: d_[k] for k in ('scenario', 'leader') if k in d_})
    portraits_out = {str(b_): {'file': fid[f'_ZP{b_:X}000.DAT'], 'groups': g} for b_, (g, f) in portraits.items() if g}
    for b_, v in portraits_out.items():
        rep.append(f'monster portraits, bank {b_}: {len(v["groups"])} portraits for {sum(len(x) for x in v["groups"])} monsters (file {v["file"]})')
    # bank_rows: new rows of the ported banks' scene tables; banks: the mixed banks' tables; portraits: the banks'
    # monster portraits (patches/sf3x/build_sf3x.py)
    json.dump({'rows': rows, 'bank_rows': bank_rows, 'banks': banks_out, 'portraits': portraits_out},
              open(os.path.join(a.out, 'scenes.json'), 'w', encoding='utf-8'), indent=1)
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(rep) + '\n')
    print('\n'.join(rep)); print(f'{len(built)} scenes, files {", ".join(f"{k}={v}" for k, v in sorted(fid.items()))}')


if __name__ == '__main__':
    main()
