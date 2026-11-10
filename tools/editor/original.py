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

# New battles (docs/BATTLE_EDITOR_ORIGINAL.md "New battles"). The scene table can't grow without engine work, so a new
# battle takes a row the game never reaches: developer rooms only a debug menu opens (no warp, scene change, menu or
# new game leads to them; each row's file serves that row alone).
FREE_ROWS = {'S3': (165, 166, 167, 168),    # X1KANSHO, X1SAMPLE, X1SHOP_T, X1RYUTA
             'PD': (29,),                   # X1SHOP_T
             # X1SHOP_T, X1TMAP01, X1TEST01, X1TM_OC, X1AMIDA, X1T_KABE, X1LVD_A, X1LVD_B, X1HOR (203 and 205 share
             # X1SAMPLE with row 0; 200 X1T_MIZU is reached from row 188)
             'S2': (1, 195, 196, 197, 198, 199, 201, 202, 204),
             # none on S1: its exits are one table in X002 (0x0602DBB8, a literal points at it, data follows it), so a new
             # battle's exits and a way in have nowhere to go without engine work; its own battles are edited in place
             'S1': ()}
# Battle ids. The engine sets flag 0x380 + id when a battle is won (X007 0x0605AF48); an S2 save brings S1's won flags
# and S3's brings S2's (X002 0x0602B28C, 0x0602B3D4), so a new id must be one no scenario's battle has: S1 0x01-0x21
# and 0x79-0x7B, S2 0x29-0x4F, S3 0x51-0x77. X012 treats ids above 109 as the bonus battles' (one active table, game
# state +0x102: 0x06075F0C), so a story-like battle takes one of the first list and a copy of a bonus battle (S3 rows
# 33-42; the PD's 0x79-0x7F battles, rows 4-10) one of the second. The PD's own are 0x23-0x25 and 0x79-0x7F, and it can
# read an S3 record (X1F3BKUP), so its new ids avoid S3's too.
IDS = {'S3': ((0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x50), (0x78, 0x7C, 0x7D, 0x7E, 0x7F)),
       'PD': ((0x22, 0x26, 0x27, 0x28, 0x50, 0x78), ()),
       'S2': ((0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x50, 0x78, 0x7C, 0x7D, 0x7E, 0x7F), ()),
       'S1': ((), ())}
# the ids above which X012 plays a battle as a bonus battle; the PD's X012 has no such rule (no compare with 109: its own
# battles are 0x79-0x7F), so there any free id serves and a multi-front copy is cut to the force's front as on S3
BONUS_ABOVE = {'S3': 109, 'PD': None, 'S2': None, 'S1': None}       # (S2's X012 has no compare with 109 either)


def bonus(disc, battle_id):
    return BONUS_ABOVE[disc] is not None and battle_id > BONUS_ABOVE[disc]
# a battle file's header hooks that are its story: the start (4, 5), each turn and action (6, 7, 8), the victory, defeat
# and retreat scenes (9, 10, 11). A new battle runs the base's with these off unless asked (its "keep" list); its
# setup (0-3), deployment (26, 27), AI (19, 20, 33, 34) and rounds (31) hooks stay.
STORY_HOOKS = (4, 5, 6, 7, 8, 9, 10, 11)
FORCE_GROUP = {'S3': 3, 'PD': 1, 'S2': 2, 'S1': 1}     # the force's group on the disc (game state +0x102): its battles' own table
# story hooks a copy always keeps: X1BTL324's and X1BTL327's setup (hook 27) puts force members on the enemy side
# (their AI and side bytes, +0x96 +0x97: the possessed, the members kept in flag bytes 0xD08 on) and only their victory
# hook (9) puts them back: off, those characters would stay so after the battle
ALWAYS_KEEP = {'X1BTL324.BIN': {9: 'puts back the party members its setup turned into enemies'},
               'X1BTL327.BIN': {9: 'puts back the party members its setup turned into enemies'}}
def HOOKS_JSON(disc): return os.path.join(HERE, f'orig_hooks_{disc}.json')    # descriptions (tools/editor/orig_hooks.py)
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


def save_battle(disc, row, battle, script=None):
    """a battle's edits and its script (a new battle's own story, or events beside a game battle's own); an empty
    battle without a script drops out of the project"""
    pj = load(disc)
    script = (script or '').strip('\n')
    if script and check_disc(disc) not in EVENT_DISCS:
        raise ValueError(f"battle scripts are built for {', '.join(EVENT_DISCS)} (S1: its engine's calls are not mapped yet)")
    keep = battle and any(battle.get(k) for k in ('enemies', 'slots', 'add', 'light', 'weather'))
    if keep or script:
        pj['battles'][str(int(row))] = dict({'battle': battle or {}}, **({'script': script + '\n'} if script else {}))
    else: pj['battles'].pop(str(int(row)), None)
    write(disc, pj)
    return pj['battles'].get(str(int(row)), {}).get('battle', {})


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
    """{hook: description} of a battle's story hooks that do something: orig_hooks_<disc>.json's words, else (a disc
    without them yet: the PD's scene C is Ghidra's drafts) each hook that isn't an empty one"""
    name, x1 = src.x1(base)
    try: known = json.load(open(HOOKS_JSON(src.disc), encoding='utf-8')).get(name, {})
    except OSError: known = {}
    out = {}
    for s in range(64):
        if x1[12 * s:12 * s + 4] != b'\xd0\x01\x40\x2b': continue
        t = struct.unpack_from('>I', x1, 12 * s + 8)[0] - SCENE_BASE
        if str(s) in known: out[str(s)] = known[str(s)]
        elif s in STORY_HOOKS and 0 <= t < len(x1) - 3 and x1[t:t + 4] != RET0: out[str(s)] = '(not described yet)'
    return out


def free_rows(disc, pj=None):
    used = (pj or load(disc)).get('new', {})
    return [r for r in FREE_ROWS[check_disc(disc)] if str(r) not in used]


def free_ids(disc, bonus, pj=None):
    taken = {nb['battle_id'] for nb in (pj or load(disc)).get('new', {}).values()}
    return [i for i in IDS[check_disc(disc)][1 if bonus else 0] if i not in taken]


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


def set_options(disc, src, pj, nb, ch):
    """a new battle's settings from the page: "from" {scene, exit}, "lost" {scene, entry}, "keep" [hooks], "after" (a
    story flag before which the way in leads where it always did; 0 or none: from the start), "name" (its place
    name in the save files; empty: its base's)"""
    if 'from' in ch:
        scene, exit_ = int(ch['from']['scene']), int(ch['from']['exit'])
        if not any(w[0] == exit_ for w in src.words(scene)): raise ValueError(f'scene {scene} has no exit {exit_}')
        if str(scene) in pj.get('new', {}) or scene in FREE_ROWS[disc]: raise ValueError('lead in from one of the game\'s own scenes')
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


def create_new(disc, src, row, base, ch):
    """a new battle in a free row: a copy of battle row `base`, led into from scene ch['from']['scene']'s exit
    ch['from']['exit'] until it is won (set_options for the rest)"""
    pj = load(disc)
    row, base = int(row), int(base)
    if row not in free_rows(disc, pj): raise ValueError(f'row {row} is not a free row of {disc} ({", ".join(map(str, free_rows(disc, pj)))})')
    if str(base) in pj.get('new', {}) or not src.src.row(base)['chp']: raise ValueError(f'row {base} is not one of the disc\'s battles')
    ids = free_ids(disc, bonus(disc, src.src.row(base)['chp']), pj)
    if not ids: raise ValueError(f'no battle id left for a new battle like row {base}')
    nb = {'base': base, 'battle_id': ids[0], 'keep': []}
    set_options(disc, src, pj, nb, ch)
    if 'from' not in nb: raise ValueError('a new battle needs its way in (a scene and its exit)')
    pj.setdefault('new', {})[str(row)] = nb
    write(disc, pj)
    return nb


def update_new(disc, src, row, changes):
    """a new battle's settings changed (set_options)"""
    pj = load(disc)
    nb = pj.get('new', {}).get(str(int(row)))
    if not nb: raise ValueError(f'row {row} is not a new battle')
    set_options(disc, src, pj, nb, changes)
    write(disc, pj)
    return nb


def delete_new(disc, row):
    pj = load(disc)
    pj.get('new', {}).pop(str(int(row)), None); pj['battles'].pop(str(int(row)), None)
    write(disc, pj)


def make_new(src, disc, row, nb, battle, script=None, appends=None):
    """a new battle's scene file and its scene table row (8 words); with a script, its events compiled in and its
    lines added to `appends` ({dialogue bank file id: [codes]}, the bank's new strings in order)"""
    where = f'{disc} new battle row {row}'
    name, x1 = src.x1(nb['base'])
    base_x1 = x1
    x1 = bytearray(x1)
    stubs = [12 * s + 8 for s in range(64) if x1[12 * s:12 * s + 4] == b'\xd0\x01\x40\x2b']
    ret0 = next((t for t in (struct.unpack_from('>I', x1, o)[0] for o in stubs)
                 if 0 <= t - SCENE_BASE < len(x1) - 3 and x1[t - SCENE_BASE:t - SCENE_BASE + 4] == RET0), None)
    off = []
    for s in STORY_HOOKS:
        if s in nb.get('keep', []) or s in ALWAYS_KEEP.get(name, {}) or x1[12 * s:12 * s + 4] != b'\xd0\x01\x40\x2b': continue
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
    x1 = put_table(x1, words + lost + [0x1FF], where)
    ex = battle_extras(src, disc, base_x1, x1, battle or {}, where)
    x1, elog = with_code(src, disc, r['x5'], x1, base_x1, script, ex, appends, where)
    log += elog
    log.append(f'battle {nb["battle_id"]:#x}, a copy of row {nb["base"]} ({name}); won: as scene {scene} exit {exit_}; '
               f'lost: scene {nb["lost"]["scene"]} entry {nb["lost"]["entry"]}')
    return x1, [r[c] for c in build_scenes.COLS], log


def new_row(src, row, nb):
    """a new battle's scene table row (the base's columns, the free row's file, its id) and, when it plays its first
    front only, the base's fronts (else []). A battle of several fronts moves the force between them in its turn and
    action hooks (6, 8: ruins entrances, gates), which carry its story too: with both off, the other fronts' monsters
    would count for victory out of reach, so the copy keeps them off the field and its row is single-front (+12 = 0).
    Copies of S3's bonus battles (ids above 109) keep theirs: X012 uses the active group's table only."""
    r = dict(src.src.row(nb['base'])); r['x1'] = src.src.row(int(row))['x1']; r['chp'] = nb['battle_id']
    if bonus(src.disc, nb['battle_id']) or {6, 8} & set(nb.get('keep', [])): return r, []
    fronts = [t for t, _ in disc_tables(src.disc, src.x1(nb['base'])[1]) if 1 <= t <= 4]
    if len(fronts) < 2: return r, []
    # modes 1-3 switch fronts (X007 0x06056D68); 4 (X1BTL324, X1BTL327, the bonus battles) is another thing: the
    # scene's own units (header slot 42) added to the sprite sheets X007 loads, kept
    if r['unknown'] in (1, 2, 3): r['unknown'] = 0
    # the front kept is the force's own: a single-front battle is fought on the group's front (game state +0x102),
    # S3's force is group 3 (X1BTL328's tables 1-3 are the three scenarios' forces)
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


def add_events(x1, base_x1, hooks, c_src, msg_defs, where, extras=None, disc='S3'):
    """the compiled events (and extras) placed at the top of the scene window, below a warp table moved there, above
    the battle's variables (as put_table); header slots 6, 8, 9, 10 (with extras 0, 11, 27) pointed at them -> (x1, log)"""
    name = where
    x1 = bytearray(x1)
    code = lambda origin: build_scenes.battle_code(name, bytes(x1), hooks, c_src, msg_defs, False, origin, extras, disc)
    blob, _, _ = code(SCENE_END - 0x8000)                                      # its size
    B = layout(disc)['base']                                                  # (S1's scenes load at 0x0605F000)
    table_at = struct.unpack_from('>I', x1, 0x18)[0] if disc != 'S1' else 0  # (S1's +0x18 is P: no warps in its files)
    ceiling = table_at if table_at >= B + len(base_x1) else SCENE_END        # a moved table sits at the top
    origin = (ceiling - len(blob) - 0x10) & ~0xFF
    low = max(data_top(base_x1, B), B + len(base_x1))
    if origin - low < VAR_MARGIN:
        raise ValueError(f'{where}: no room for the events\' code ({len(blob)} bytes) above the battle\'s data '
                         f'({low:08X}): shorten the script')
    blob, slots, clog = code(origin)
    if len(x1) < origin - B: x1 += bytes(origin - B - len(x1))
    end = origin - B + len(blob)
    if len(x1) < end: x1 += bytes(end - len(x1))
    x1[origin - B:end] = blob
    for k, a in slots.items(): struct.pack_into('>I', x1, build_scenes.slot_word(disc, k), a)
    return bytes(x1), [f'code {len(blob)} bytes at {origin:#x}: ' + ', '.join(clog)]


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


def with_code(src, disc, x5f, x1, base_x1, script, ex, appends, where):
    """a battle file with its script's events (and its extras, battle_extras) compiled in, at the top of the scene
    window: (x1, log). The script's lines go after the dialogue bank's own strings (`appends`: {bank file id: [codes]},
    each bank's new strings in order, which build_files writes)"""
    log, done = [], False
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
                x1, elog = add_events(bytes(x1), base_x1, hooks, c_src, [(lab, first + i) for i, (lab, _) in enumerate(msgs)],
                                      where, ex, disc)
            except SystemExit as e:                  # build_scenes' compile errors
                raise compile_error(where, e)
            done = True
            appends.setdefault(x5f, []).extend(c for _, c in msgs)
            log += elog + ([f'{len(msgs)} lines from 0x{first:X} in {src.by[x5f]["name"]}'] if msgs else [])
    if ex and not done:
        try:
            x1, elog = add_events(bytes(x1), base_x1, None, None, [], where, ex, disc)
        except SystemExit as e:
            raise compile_error(where, e)
        log += elog
    return x1, log


def battle_extras(src, disc, base_x1, x1, bt, where):
    """a battle's extras for build_scenes.extras_header (or None): the units with stats of their own ("stats" on a
    "slots" entry or an "add" entry: {level, hp, mp, attack, defence, agility, move, luck}, each the number the unit
    shows on Normal; numbered as X012 deploys them, on the edited file), "light" {screen: [r, g, b] (the colour the
    screen fades in to, -255..255), level (the map light's brightness, percent), tint: [r, g, b] (added to its colours,
    -31..31), angles: [about x, about y] (degrees)} and "weather" (rain, snow, storm)"""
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
    if not (stats or screen or light or build_scenes.WEATHER[weather]): return None
    if disc not in EXTRAS_DISCS: raise ValueError(f'{where}: units\' own stats, light and weather are built for '
                                                  f'{", ".join(EXTRAS_DISCS)} so far')
    return {'stats': stats, 'screen': screen, 'light': light, 'weather': weather}


def detour_words(src, row, nb):
    """the words a new battle puts among its way in's: into the battle while its won flag is clear; with "after" (a
    story flag) the exit's usual way first, while that flag is clear"""
    out = []
    if nb.get('after'):
        plain = next((w for w in src.words(nb['from']['scene']) if w[0] == nb['from']['exit'] and w[3] == 0xFFF), None)
        if plain: out.append(build_scenes.warp_word(plain[2], plain[0], plain[1], int(nb['after'])))
    out.append(build_scenes.warp_word(BATTLE_ENTRY, nb['from']['exit'], int(row), 0x380 + (nb['battle_id'] & 0x7F)))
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
    return bytes(x1), log


def image_prefix(disc): return os.path.join(os.environ.get('SF3_ORIG_OUT') or os.path.join(WORK, 'original'), disc, f'{disc} edited')


def build_files(disc, src=None):
    """every scene file (and X002) the project changes: ({name: bytes}, log lines)"""
    src, pj, out = src or Source(disc), load(disc), []
    files, new, coded = {}, pj.get('new', {}), {}
    appends = {}                                          # dialogue bank -> the scripts' lines
    for row, b in sorted(pj['battles'].items(), key=lambda kv: int(kv[0])):
        if row in new: continue                           # a new battle's edits go on its copy below
        name, x1 = src.x1(int(row))
        base_x1, x1 = x1, files.get(name, x1)             # rows sharing a scene file: their edits in turn
        where = f'{disc} row {row} ({name})'
        data, log = apply_battle(x1, b['battle'], disc, where)
        ex = battle_extras(src, disc, base_x1, data, b['battle'], where)
        data, elog = with_code(src, disc, src.src.row(int(row))['x5'], data, base_x1, b.get('script'), ex, appends, where)
        if elog:                                          # (the code sits at the window's top: once a file)
            if name in coded: raise ValueError(f'{disc} rows {coded[name]} and {row} share {name}: give a script, stats, '
                                               f'light or weather on one of them (they are one battle file)')
            coded[name] = row
        log += elog
        files[name] = data
        out.append(f'row {row} {name}: ' + (', '.join(log) or 'no change'))
    if new:
        x002 = bytearray(src.src.x002)
        links = {}                                        # scene file -> [(scene, exit, detour word)]
        for row, nb in sorted(new.items(), key=lambda kv: int(kv[0])):
            name = src.file(int(row))[0]
            data, cols, log = make_new(src, disc, int(row), nb, pj['battles'].get(row, {}).get('battle'),
                                       pj['battles'].get(row, {}).get('script'), appends)
            files[name] = data
            struct.pack_into('>8H', x002, TABLE[disc][0] + 16 * int(row), *cols)
            sc = nb['from']['scene']
            ok, why = way_in(disc, sc)
            if not ok: raise ValueError(f'new battle row {row}: scene {sc} can\'t lead into it ({why}): pick another way in')
            links.setdefault(src.file(sc)[0], []).append((sc, nb['from']['exit'], detour_words(src, row, nb)))
            out.append(f'row {row} {name}: new battle: ' + ', '.join(log))
        files['X002.BIN'] = bytes(x002)
        for name, ins in links.items():
            x1 = files.get(name) or src.iso.read(*next((e['lba'], e['size']) for e in src.files if e['name'] == name))
            files[name] = insert_words(x1, ins, f'{disc} {name}')
            out.append(f'{name}: ' + '; '.join(f'scene {s} exit {e} leads into row {w[-1] & 0x1FF} until its battle is won'
                                               for s, e, w in ins))
    if new or appends: files.update(place_banks(src, new, out, appends))
    return files, out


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
        for row, nb in new.items():
            if base + int(row) < len(x5.strings): strings[base + int(row)] = place_names_codes(src, nb, x5)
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
    """{row: its 16 bytes} of the new battles' scene table rows. X002 is read once at boot, so a state saved on the
    player's disc holds the old table: Run in game writes these over it (the table's address: the word at TABLE_PTR)"""
    src, out = src or Source(disc), {}
    for row, nb in load(disc).get('new', {}).items():
        r = new_row(src, row, nb)[0]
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
