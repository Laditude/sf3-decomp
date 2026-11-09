"""Original discs (9 Nov 2026): the battle editor on the player's own disc, as it is, for that disc's own engine (no
SF3Sync engine changes). A project per disc, original/<DISC>/battles.json: {"battles": {row: {"battle": {...}}}}, the
scene editor's battle schema (docs/SCENE_EDITOR.md "Battle events", "The Battle tab"; tools/scenes/build_scenes.py
build_battle): "enemies" {base monster id: monster}, "slots" {"table:slot": {monster, x, y, facing, remove, reserve,
ally, ai, still, until_flag, favours, revenge}}, "add" [{table, monster, x, y, like, item, facing, ai, ...} or
{table, force: true, x, y, facing}]. Monsters are the disc's own ("S3:0xA8"): their sprites, models and records are on
it. A battle's tables keep their size (0x1022 bytes, 52 slots), so its scene file keeps its size and the build
patches it into a copy of the player's image in place (tools/disc/quick_patch.py): Work/original/<DISC>/<DISC>
edited.cue. S3 first; the PD, S1 (72-slot tables) and S2 next.

The same edits as build_battle makes for a mixed bank's battle, without the bank: the base battle's own monsters stay
as they are, a swap names another monster of the disc by its own id.
"""
import os, re, sys, json, shutil, struct
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
for d in ('tools/scenes', 'tools/disc', 'tools/text', 'emu'): sys.path.insert(0, os.path.join(ROOT, d))
import build_scenes, x5lib
from build_scenes import battle_tables, apply_ai, apply_ai_extras, facing_bits, TOKENS, RESERVE_OFF, BARREL
from paths import WORK

PROJ = os.path.join(ROOT, 'original')
DISCS = ('S3',)                             # the discs this version builds for (the PD, S1, S2 to come)
# a state of each disc for Run in game: the row is asked for from it (a town with the player in control)
STATES = {'S3': os.path.join(WORK, 'runs', 'scenes', 'sc56_end.state')}

# New battles (docs/BATTLE_EDITOR_ORIGINAL.md "New battles"). The scene table can't grow without engine work, so a new
# battle takes a row the game never reaches: S3's developer rooms, which only the debug menu's scene select opens (no
# warp, scene change or new game leads to them; each row's file serves that row alone).
FREE_ROWS = {'S3': (165, 166, 167, 168)}    # X1KANSHO, X1SAMPLE, X1SHOP_T, X1RYUTA
# Battle ids. The engine sets flag 0x380 + id when a battle is won (X007 0x0605AF48); an S2 save brings S1's won flags
# and S3's brings S2's (X002 0x0602B28C, 0x0602B3D4), so a new id must be one no scenario's battle has: S1 0x01-0x21
# and 0x79-0x7B, S2 0x29-0x4F, S3 0x51-0x77. X012 treats ids above 109 as the bonus battles' (one active table, game
# state +0x102: 0x06075F0C), so a story-like battle takes one of the first list and a copy of a bonus battle (rows
# 33-42) one of the second.
IDS = {'S3': ((0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x50), (0x78, 0x7C, 0x7D, 0x7E, 0x7F))}
# a battle file's header hooks that are its story: the start (4, 5), each turn and action (6, 7, 8), the victory, defeat
# and retreat scenes (9, 10, 11). A new battle runs the base's with these off unless asked (its "keep" list); its
# setup (0-3), deployment (26, 27), AI (19, 20, 33, 34) and rounds (31) hooks stay.
STORY_HOOKS = (4, 5, 6, 7, 8, 9, 10, 11)
HOOKS_JSON = os.path.join(HERE, 'orig_hooks_S3.json')     # their descriptions (tools/editor/orig_hooks.py)
SCENE_BASE, SCENE_END = 0x0605E000, 0x06068000    # the scene window (X011 / X021 load at 0x06068000)
VAR_MARGIN = 0x200          # room left above the highest address a scene's data points at (its variables)
RET0 = b'\x00\x0b\xe0\x00'  # rts / mov #0, r0
BATTLE_ENTRY = 1            # the entry the story's warps into a battle give (S3: every one)


def check_disc(disc):
    if disc not in DISCS: raise ValueError(f'{disc}: not an original disc this version builds for ({", ".join(DISCS)})')
    return disc


def project_path(disc): return os.path.join(PROJ, check_disc(disc), 'battles.json')


def load(disc):
    p = project_path(disc)
    return json.load(open(p, encoding='utf-8')) if os.path.exists(p) else {'battles': {}}


def write(disc, pj):
    os.makedirs(os.path.dirname(project_path(disc)), exist_ok=True)
    with open(project_path(disc), 'w', encoding='utf-8', newline='\n') as f:
        json.dump(pj, f, indent=2, ensure_ascii=False); f.write('\n')


def save_battle(disc, row, battle):
    """a battle's edits (an empty one drops the battle from the project)"""
    pj = load(disc)
    if battle and any(battle.get(k) for k in ('enemies', 'slots', 'add')): pj['battles'][str(int(row))] = {'battle': battle}
    else: pj['battles'].pop(str(int(row)), None)
    write(disc, pj)
    return pj['battles'].get(str(int(row)), {}).get('battle', {})


class Source:
    """the disc's files and scene table (build_scenes.S3Source over the player's image)"""
    def __init__(self, disc):
        from iso import Iso
        self.disc = check_disc(disc)
        self.iso = Iso(x5lib.DISCS[disc])
        self.files = list(self.iso.walk())
        self.by = {e['dirindex']: e for e in self.files}
        x = next(e for e in self.files if e['name'] == 'X002.BIN')
        self.src = build_scenes.S3Source(self.iso, self.by, self.iso.read(x['lba'], x['size']))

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
        if int(row) not in cache:
            name, x1 = self.file(row)
            if not x1 or struct.unpack_from('>I', x1, 0)[0] != 0xD001402B: cache[int(row)] = []
            else: cache[int(row)] = [fields(w) for w in section(warp_table(x1)[1], int(row))]
        return cache[int(row)]

    def place_names(self):
        """{row: the place's name} from the dialogue bank (S3: string 0x20A + row of row 78's bank)"""
        if not hasattr(self, '_places'):
            try:
                f = self.src.row(78)['x5']; x5 = x5lib.X5(self.src.read(f), self.by[f]['name'])
                clean = lambda codes: re.sub(r'\{[^}]*\}', '', x5lib.codes_to_text(codes)).strip()
                self._places = {n: clean(x5.strings[0x20A + n]) for n in range(self.src.nrows()) if 0x20A + n < len(x5.strings)}
            except Exception:
                self._places = {}
        return self._places


# ---- warp tables (header +0x18: words entry << 27 | guard << 15 | exit << 9 | scene, sections headed by a scene
# number, 0x1FF ends; X002 0x0602C6F8 takes the first word of the current scene's section for the exit whose guard
# flag is clear, 0xFFF none) ----
def warp_table(x1):
    """(offset, words with the closing 0x1FF) of a scene file's warp table"""
    at = o = struct.unpack_from('>I', x1, 0x18)[0] - SCENE_BASE
    out = []
    while True:
        w = struct.unpack_from('>I', x1, o)[0]; o += 4; out.append(w)
        if w == 0x1FF: return at, out


def section(words, scene):
    """the words of a scene's section"""
    out, cur = [], None
    for w in words:
        if w & 0xFFFFFE00 == 0: cur = w; continue
        if cur == scene: out.append(w)
    return out


def fields(w): return ((w >> 9) & 0x3F, w & 0x1FF, w >> 27, (w >> 15) & 0xFFF)


def put_table(x1, words, where):
    """the scene file with this warp table: in the old one's place when it is no longer, else at the top of the scene
    window above the highest address the file's data points at (the scene's variables live past its end, so the file
    grows to reach the table; the zeros it brings in land on variables the scene sets up itself)"""
    x1 = bytearray(x1)
    at, old = warp_table(x1)
    data = b''.join(struct.pack('>I', w) for w in words)
    if len(words) <= len(old):
        x1[at:at + len(data)] = data
        return bytes(x1)
    top = max([v for o in range(0, len(x1) - 3, 2) for v in [struct.unpack_from('>I', x1, o)[0]]
               if SCENE_BASE <= v < SCENE_END], default=SCENE_BASE)
    start = (SCENE_END - len(data)) & ~0xF
    low = max(top, SCENE_BASE + len(x1))
    if start - low < VAR_MARGIN:
        raise ValueError(f'{where}: the scene has no room for a longer warp table (its data reaches {top:08X}): '
                         'lead the story in through another scene')
    x1 += bytes(start - SCENE_BASE - len(x1)) + data
    struct.pack_into('>I', x1, 0x18, start)
    return bytes(x1)


def insert_words(x1, inserts, where):
    """warp words put first among a scene's words for an exit: [(scene, exit, word)]"""
    at, ws = warp_table(x1)
    ws = list(ws)
    for scene, exit_, w in inserts:
        cur, pos = None, None
        for i, v in enumerate(ws):
            if v & 0xFFFFFE00 == 0:
                if cur == scene and pos is None: pos = i       # the section's end: no word for the exit yet
                cur = v
                if cur == 0x1FF: break
                continue
            if cur == scene and fields(v)[0] == exit_: pos = i; break
        if pos is None: raise ValueError(f'{where}: scene {scene} has no section in its file')
        ws.insert(pos, w)
    return put_table(x1, ws, where)


# ---- new battles: project "new" {row: {base, battle_id, from: {scene, exit}, lost: {scene, entry}, keep: [hook]}} ----
def hooks_of(name):
    """{hook: description} of a battle file's hooks (orig_hooks_S3.json)"""
    try: return json.load(open(HOOKS_JSON, encoding='utf-8')).get(name, {})
    except OSError: return {}


def free_rows(disc, pj=None):
    used = (pj or load(disc)).get('new', {})
    return [r for r in FREE_ROWS[check_disc(disc)] if str(r) not in used]


def free_ids(disc, bonus, pj=None):
    taken = {nb['battle_id'] for nb in (pj or load(disc)).get('new', {}).values()}
    return [i for i in IDS[check_disc(disc)][1 if bonus else 0] if i not in taken]


def default_lost(src, scene, exit_):
    """where a lost or left new battle sends the force: back to the scene it came from, at the entry the scene it was
    heading for uses for the way back (else the first entry any warp gives that scene, else 0)"""
    ws = [w for w in src.words(scene) if w[0] == exit_]
    if ws:
        back = [w for w in src.words(ws[0][1]) if w[1] == scene]
        if back: return {'scene': scene, 'entry': back[0][2]}
    for n in range(src.src.nrows()):
        back = [w for w in src.words(n) if w[1] == scene and n != scene]
        if back: return {'scene': scene, 'entry': back[0][2]}
    return {'scene': scene, 'entry': 0}


def create_new(disc, src, row, base, frm, keep=(), lost=None):
    """a new battle in a free row: a copy of battle row `base`, led into from scene frm['scene']'s exit frm['exit']
    the first times (until it is won)"""
    pj = load(disc)
    row, base = int(row), int(base)
    if row not in free_rows(disc, pj): raise ValueError(f'row {row} is not a free row of {disc} ({", ".join(map(str, free_rows(disc, pj)))})')
    if str(base) in pj.get('new', {}) or not src.src.row(base)['chp']: raise ValueError(f'row {base} is not one of the disc\'s battles')
    scene, exit_ = int(frm['scene']), int(frm['exit'])
    if not any(w[0] == exit_ for w in src.words(scene)): raise ValueError(f'scene {scene} has no exit {exit_}')
    if str(scene) in pj.get('new', {}) or scene in FREE_ROWS[disc]: raise ValueError('lead in from one of the game\'s own scenes')
    if lost: lost = {'scene': int(lost['scene']), 'entry': int(lost['entry'])}
    ids = free_ids(disc, src.src.row(base)['chp'] > 109, pj)
    if not ids: raise ValueError(f'no battle id left for a new battle like row {base}')
    nb = {'base': base, 'battle_id': ids[0], 'from': {'scene': scene, 'exit': exit_},
          'lost': lost or default_lost(src, scene, exit_), 'keep': sorted(int(k) for k in keep if int(k) in STORY_HOOKS)}
    pj.setdefault('new', {})[str(row)] = nb
    write(disc, pj)
    return nb


def update_new(disc, src, row, changes):
    """a new battle's way in, where a loss sends the force, or the base's story hooks it keeps"""
    pj = load(disc)
    nb = pj.get('new', {}).get(str(int(row)))
    if not nb: raise ValueError(f'row {row} is not a new battle')
    if 'from' in changes:
        scene, exit_ = int(changes['from']['scene']), int(changes['from']['exit'])
        if not any(w[0] == exit_ for w in src.words(scene)): raise ValueError(f'scene {scene} has no exit {exit_}')
        if str(scene) in pj['new'] or scene in FREE_ROWS[disc]: raise ValueError('lead in from one of the game\'s own scenes')
        nb['from'] = {'scene': scene, 'exit': exit_}
    if 'lost' in changes: nb['lost'] = {'scene': int(changes['lost']['scene']), 'entry': int(changes['lost']['entry'])}
    if 'keep' in changes: nb['keep'] = sorted(int(k) for k in changes['keep'] if int(k) in STORY_HOOKS)
    write(disc, pj)
    return nb


def delete_new(disc, row):
    pj = load(disc)
    pj.get('new', {}).pop(str(int(row)), None); pj['battles'].pop(str(int(row)), None)
    write(disc, pj)


def make_new(src, disc, row, nb, battle):
    """a new battle's scene file and its scene table row (8 words)"""
    where = f'{disc} new battle row {row}'
    name, x1 = src.x1(nb['base'])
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
    x1, log = apply_battle(bytes(x1), battle or {}, disc, where)
    log = ([f'story hooks {", ".join(map(str, off))} off'] if off else []) + log
    scene, exit_ = nb['from']['scene'], nb['from']['exit']
    win = [w for w in src.words(scene) if w[0] == exit_]
    words = [row] + [build_scenes.warp_word(en, 1, sc, g) for _, sc, en, g in win]
    words += [build_scenes.warp_word(int(nb['lost']['entry']), d, int(nb['lost']['scene'])) for d in (2, 62)] + [0x1FF]
    x1 = put_table(x1, words, where)
    r = dict(src.src.row(nb['base'])); r['x1'] = src.src.row(row)['x1']; r['chp'] = nb['battle_id']
    log.append(f'battle {nb["battle_id"]:#x}, a copy of row {nb["base"]} ({name}); won: as scene {scene} exit {exit_}; '
               f'lost: scene {nb["lost"]["scene"]} entry {nb["lost"]["entry"]}')
    return x1, [r[c] for c in build_scenes.COLS], log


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
    tabs = dict(battle_tables(x1))
    for k, a in enumerate(bt.get('add', [])):           # after each table's slots, in order (unit numbers follow)
        t = num(a.get('table', next(iter(tabs))))
        if t not in tabs: raise ValueError(f'{where}: "add" {k}: the battle has no table {t}')
        off = tabs[t]; n = struct.unpack_from('>h', x1, off)[0]
        if n >= 52: raise ValueError(f'{where}: "add" {k}: table {t} has 52 slots already')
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
        if 'ai' in a: apply_ai(x1, off, so, a['ai'], f'{where}: "add" {k}')
        if any(q in a for q in ('still', 'until_flag', 'favours', 'revenge')): apply_ai_extras(x1, so, a, f'{where}: "add" {k}')
        if a.get('reserve'): x1[so + 13] = (x1[so + 13] & 0x80) | 2
        if a.get('ally'): x1[so + 17] = 0
        if 'facing' in a: x1[so + 16] = (x1[so + 16] & 0x1F) | facing_bits(a['facing'], f'{where}: "add" {k}')
        struct.pack_into('>h', x1, off, n + 1); log.append(f'{t}:{n} added {mid:#x}')
    done = set()
    for t, off in battle_tables(x1):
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
                if 'ai' in v: apply_ai(x1, off, so, v['ai'], f'{where}: "slots" {t}:{i}'); log.append(f'{t}:{i} AI')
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
    return bytes(x1), log


def image_prefix(disc): return os.path.join(WORK, 'original', disc, f'{disc} edited')


def build_files(disc, src=None):
    """every scene file (and X002) the project changes: ({name: bytes}, log lines)"""
    src, pj, out = src or Source(disc), load(disc), []
    files, new = {}, pj.get('new', {})
    for row, b in sorted(pj['battles'].items(), key=lambda kv: int(kv[0])):
        if row in new: continue                           # a new battle's edits go on its copy below
        name, x1 = src.x1(int(row))
        x1 = files.get(name, x1)                          # rows sharing a scene file: their edits in turn
        data, log = apply_battle(x1, b['battle'], disc, f'{disc} row {row} ({name})')
        files[name] = data
        out.append(f'row {row} {name}: ' + (', '.join(log) or 'no change'))
    if new:
        x002 = bytearray(src.src.x002)
        links = {}                                        # scene file -> [(scene, exit, detour word)]
        for row, nb in sorted(new.items(), key=lambda kv: int(kv[0])):
            name = src.file(int(row))[0]
            data, cols, log = make_new(src, disc, int(row), nb, pj['battles'].get(row, {}).get('battle'))
            files[name] = data
            struct.pack_into('>8H', x002, build_scenes.S3_TABLE + 16 * int(row), *cols)
            sc = nb['from']['scene']
            links.setdefault(src.file(sc)[0], []).append(
                (sc, nb['from']['exit'], build_scenes.warp_word(BATTLE_ENTRY, nb['from']['exit'], int(row), 0x380 + (nb['battle_id'] & 0x7F))))
            out.append(f'row {row} {name}: new battle: ' + ', '.join(log))
        files['X002.BIN'] = bytes(x002)
        for name, ins in links.items():
            x1 = files.get(name) or src.iso.read(*next((e['lba'], e['size']) for e in src.files if e['name'] == name))
            files[name] = insert_words(x1, ins, f'{disc} {name}')
            out.append(f'{name}: ' + '; '.join(f'scene {s} exit {e} leads into row {w & 0x1FF} until its battle is won' for s, e, w in ins))
    return files, out


def table_rows(disc, src=None):
    """{row: its 16 bytes} of the new battles' scene table rows. X002 is read once at boot, so a state saved on the
    player's disc holds the old table: Run in game writes these over it (the table's address: the word at 0x06030260)"""
    src, out = src or Source(disc), {}
    for row, nb in load(disc).get('new', {}).items():
        r = dict(src.src.row(nb['base'])); r['x1'] = src.src.row(int(row))['x1']; r['chp'] = nb['battle_id']
        out[int(row)] = struct.pack('>8H', *[r[c] for c in build_scenes.COLS])
    return out


def build(disc):
    """a fresh copy of the player's image with the project's battles in: {ok, output, image}. Files that keep their
    sectors are patched into a copy of the image in place; when one grows (a new battle, a scene with a longer warp
    table) the image is rebuilt around them (tools/disc/build_disc.py: Track 1 and Track 2 files)"""
    import io, contextlib, quick_patch, build_disc
    src = Source(disc)
    files, out = build_files(disc, src)
    pre = image_prefix(disc)
    os.makedirs(os.path.dirname(pre), exist_ok=True)
    bin_src = x5lib.DISCS[disc]; cue_src = os.path.splitext(bin_src)[0] + '.cue'
    size = {e['name']: e['size'] for e in src.files}
    grows = [n for n, d in files.items() if (len(d) + 2047) // 2048 > (size[n] + 2047) // 2048]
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
    rep = {}
    for n, d in files.items():
        rep[n] = os.path.join(fdir, n)
        open(rep[n], 'wb').write(d)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf): build_disc.build(cue_src, pre, rep, {})
    out += [l for l in buf.getvalue().splitlines() if l.strip()]
    out.append(f'image: {pre}.cue (rebuilt: {", ".join(grows)} grew)')
    return {'ok': True, 'output': '\n'.join(out), 'image': pre}
