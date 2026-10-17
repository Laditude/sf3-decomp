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
  row "mpd"  may name a ported scene's map: "bank2:157" (that bank's row 157 in a --port scenes.json)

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

TOOLCHAIN = os.environ.get('SF3_TOOLCHAIN', 'P:/Projects/Modding - SF3 Project/Toolchain/sh-gcc-14.2.0')
CC = os.path.join(TOOLCHAIN, 'sh2eb-elf', 'bin', 'sh2eb-elf-')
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
    return x5lib.text_to_codes(text.replace('{pause}', '{0005}') + '{0002}')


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


def compile_script(sdir, cfg, x5):
    """scenes/<name>/script.sfs -> (messages [(label, codes)], C source); merges its start and talk
    events into cfg (tools/scenes/screenplay.py)"""
    path = os.path.join(sdir, cfg.get('script', 'script.sfs'))
    if not os.path.exists(path): return [], None
    sc = screenplay.parse(open(path, encoding='utf-8').read(),
                          {a['name']: num(a['sprite']) for a in cfg.get('actors', [])}, character_names(x5))
    if sc.errors:
        raise SystemExit(f'{path}:\n' + '\n'.join(f'  line {l}: {m}' for l, m in sc.errors))
    msgs, src = screenplay.c_source(sc, path=os.path.basename(path))
    on, talks = screenplay.scene_hooks(sc)
    if on:
        if cfg.get('on_enter'): raise SystemExit(f'{path}: scene.json already has on_enter {cfg["on_enter"]}')
        cfg['on_enter'] = on
    cfg['talk'] = cfg.get('talk', []) + [{'actor': a, 'call': f} for a, f in talks]
    return [(lab, message_codes(lines)) for lab, lines in msgs], src


def warp_word(entry, exit_, scene, guard=0xFFF): return entry << 27 | guard << 15 | exit_ << 9 | scene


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


CHAR_SPRITES = 0x06075EE0 - 0x06070000    # X022: 60 x 28 bytes {u16 char, u16 file, 6 x {u16 sector, u16 size / 16}}
SPRITE_LIMIT = 0x00290000                  # load_char_sprites' bound for destinations below 0x2D0000
SHEET = 0x00210000                         # the room's sprite sheet (CHR) loads here


def char_sprites(name, codes, iso, by, row):
    """(destination, variant, bytes) for the scene's character actors' sprite sets: X022 slot 4 loads each
    character's set for its promotion tier (variant 1 = the full set, 0 = a smaller one) into low RAM; the
    room's sheet loads at 0x210000, so they go after it, below 0x290000 (X1DST_C loads its four at its
    sheet's end the same way). The full sets if they fit (for any tier), else the small ones."""
    x022e = next(e for e in by.values() if e['name'] == 'X022.BIN')
    x022 = iso.read(x022e['lba'], x022e['size'])
    sizes = {}
    for i in range(60):
        o = CHAR_SPRITES + 28 * i
        c = struct.unpack_from('>H', x022, o)[0]
        parts = [struct.unpack_from('>HH', x022, o + 4 + 4 * k)[1] * 16 for k in range(6)]
        sizes[c] = (max(parts[0::2]), max(parts[1::2]))   # (variant 0, variant 1) over the three tiers
    for c in codes:
        if c not in sizes: raise SystemExit(f'{name}: character {c} has no field sprites (X022 0x06075EE0)')
    dest = (SHEET + by[row['chr']]['size'] + 0x7FF) & ~0x7FF
    for variant in (1, 0):
        total = sum((sizes[c][variant] + 0x7FF) & ~0x7FF for c in codes)
        if dest + total <= SPRITE_LIMIT: return dest, variant, total
    raise SystemExit(f'{name}: no room for {len(codes)} characters\' sprites after the room\'s sheet '
                     f'(0x{dest:06X}..0x{SPRITE_LIMIT:06X}); place fewer characters')


def build_one(sdir, cfg, iso, by, x002, rep):
    name = os.path.basename(sdir)
    scene_no = num(cfg['scene']) if 'scene' in cfg else num((cfg.get('rows') or [{}])[0].get('scene', 0))
    s3row = lambda n: dict(zip(COLS, struct.unpack_from('>8H', x002, S3_TABLE + 16 * n)))
    row = dict(zip(COLS, struct.unpack_from('>8H', x002, S3_TABLE + 16 * num(cfg['base']))))
    x1 = bytearray(iso.read(by[row['x1']]['lba'], by[row['x1']]['size']))
    x5 = x5lib.X5(iso.read(by[row['x5']]['lba'], by[row['x5']]['size']), by[row['x5']]['name'])
    rl = lambda a: struct.unpack_from('>I', x1, a - B)[0]
    if rl(B) != 0xD001402B: raise SystemExit(f'{name}: base scene {cfg["base"]} has no field header')
    end = B + len(x1)
    # the base scene's tables
    talk_at, actor_at = rl(B + 0x0C), rl(B + 0x24)
    talk = []
    a = talk_at
    while rl(a) != 0xFFFF0000: talk.append(x1[a - B:a - B + 12]); a += 12
    actors, a = [], actor_at
    while struct.unpack_from('>h', x1, a - B)[0] != -1: actors.append(x1[a - B:a - B + 24]); a += 24
    base_script = struct.unpack_from('>I', actors[0], 4)[0] if actors else 0
    start5 = rl(B + 0x3C + 8)                        # header slot 5 (stub at +0x3C): the scene-start event
    # memory the base scene uses past its file (its zero-initialised data): literals pointing there
    post = [v for v in (struct.unpack_from('>I', x1, i)[0] for i in range(0, len(x1) - 3, 2)) if end <= v < LIMIT]
    origin = ((max([end] + post) + 0x400) + 0xFF) & ~0xFF
    # actor ids: the base list's non-character entries are 61, 62...; then ours
    next_id = 61 + sum(1 for e in actors if struct.unpack_from('>h', e, 0)[0] > 59)
    ids, new_actors, char_actors = {}, [], []
    for ac in cfg.get('actors', []):
        code = num(ac['sprite'])
        if code <= 59: ids[ac['name']] = code
        else: ids[ac['name']] = next_id; next_id += 1
        scr = base_script if ac.get('script', 'base') == 'base' else num(ac['script'])
        rec = struct.pack('>hHIiiiHH', code, num(ac.get('cond', 0xFFFF)), scr, num(ac['x']),
                          num(ac.get('y', 0)), num(ac['z']), num(ac.get('angle', 0)), 0)
        (char_actors if code <= 59 else new_actors).append(rec)
    chars = char_sprites(name, [struct.unpack_from('>h', r, 0)[0] for r in char_actors], iso, by, row) if char_actors else None
    # messages: the text file's, then the screenplay's (its events join the talk table and start event)
    tpath = os.path.join(sdir, cfg.get('text', 'text.txt')) if cfg.get('text', 'text.txt') else None
    msgs = text_messages(tpath) if tpath and os.path.exists(tpath) else []
    cfg = dict(cfg)
    smsgs, script_c = compile_script(sdir, cfg, x5)
    msgs += smsgs
    first = len(x5.strings)
    if first + len(msgs) > MSG_LIMIT:
        raise SystemExit(f'{name}: messages 0x{first:X}..0x{first + len(msgs) - 1:X} reach 0x{MSG_LIMIT:X}, where SF3X\'s '
                         f'virtual names start (the base room\'s bank has {MSG_LIMIT - first} free): fewer messages')
    strings = [list(s) for s in x5.strings] + [list(c) for _, c in msgs]
    x5data = x5lib.encode(strings, x5.font_base, x5.font_kanji, check=False)
    if len(x5data) > x5lib.X5_RAM_LIMIT: raise SystemExit(f'{name}: dialogue bank too big ({len(x5data)} bytes)')
    # generated sources
    tmp = tempfile.mkdtemp(prefix='sf3scene_')
    try:
        h = ['/* generated by tools/scenes/build_scenes.py from scene.json and the text file */', '#pragma once']
        h += [f'#define ACTOR_{n} {v}' for n, v in ids.items()]
        h += [f'#define MSG_{lab} 0x{first + i:X}' for i, (lab, _) in enumerate(msgs)]
        open(os.path.join(tmp, 'scene_gen.h'), 'w').write('\n'.join(h) + '\n')
        calls = sorted({t['call'] for t in cfg.get('talk', [])} | ({cfg['on_enter']} if cfg.get('on_enter') else set()))
        words = lambda b: ', '.join(f'0x{x:08X}' for x in struct.unpack(f'>{len(b) // 4}I', b))
        g = ['#include "sf3.h"', '#include "scene_gen.h"'] + [f'extern void {c}(void);' for c in calls]
        g += ['#define TBL __attribute__((section(".text.tables"), aligned(4), used))',
              'const u32 scene_talk_table[] TBL = {']
        g += ['    ' + words(e) + ',' for e in talk]
        for t in cfg.get('talk', []):
            g.append(f'    ACTOR_{t["actor"]}, 0x{num(t.get("cond", 0xFFFF)):04X}0000, (u32)&{t["call"]},')
        for d in cfg.get('doors', []):           # door sound (talk key type 1, high half 0x0101): exit = door
            g.append(f'    0x0101{num(d):04X}, 0xFFFF0000, {num(d)},')
        g += ['    0xFFFF0000, 0, 0', '};', 'const u32 scene_actor_table[] TBL = {']
        g += ['    ' + words(e) + ',' for e in actors + new_actors]
        g += ['    0xFFFF0000, 0, 0, 0, 0, 0', '};']
        if chars:                                # characters: their sprite sets, then the actors (X1DST_C's way)
            dest, variant, _ = chars
            g += ['static const s16 scene_char_list[] TBL = {',
                  '    ' + ', '.join(f'{struct.unpack_from(">h", r, 0)[0]}, {variant}' for r in char_actors) + ', -1, 0', '};',
                  'static const u32 scene_char_table[] TBL = {']
            g += ['    ' + words(e) + ',' for e in char_actors]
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
                for l in r['links']: wp += struct.pack('>I', warp_word(num(l['to'][1]), num(l['door']), num(l['to'][0])))
            wp += struct.pack('>I', 0x1FF)
            g += ['const u32 scene_warp_table[] TBL = {', '    ' + words(wp), '};']
        else:                                    # the base room's doors, under this scene's number
            g += ['const u32 scene_warp_table[] TBL = {', '    ' + words(own_warps(x1, num(cfg['base']), scene_no)), '};']
        if cfg.get('on_enter') or chars:         # header slot 5 (scene start): the base's, then ours
            g += [f'void scene_start(void) {{ ((void (*)(void))0x{start5:08X})(); '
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
    if cfg.get('on_enter') or chars: struct.pack_into('>I', x1, 0x3C + 8, syms['scene_start'])
    if cfg.get('entries'): struct.pack_into('>I', x1, 0x30, syms['scene_entry_table'])
    struct.pack_into('>I', x1, 0x18, syms['scene_warp_table'])
    # links: the other side's doors lead here (DFR edits of their scene files' warp words, old bytes checked)
    patches = {}
    for r in cfg.get('rows', []):
        for l in r['links']:
            sc, ex = num(l['from'][0]), num(l['from'][1])
            fe = by[s3row(sc)['x1']]
            fx = iso.read(fe['lba'], fe['size'])
            o = find_warp(fx, sc, ex)
            if o is None: raise SystemExit(f'{name}: scene {sc} has no warp for exit {ex}')
            old = struct.unpack_from('>I', fx, o)[0]
            new = old & (0xFFF << 15) | num(l['door']) << 27 | ex << 9 | num(r['scene'])
            patches.setdefault(fe['name'], []).append(
                (o, old, new, f'{name}: scene {sc} exit {ex} -> scene {num(r["scene"])} entry {num(l["door"])} '
                              f'(was {old & 0x1FF}.{old >> 27})'))
    rep += [f'  {fn} {o:#06x}: {c}' for fn, ps in patches.items() for o, old, new, c in ps]
    rep.append(f'{name}: scene {cfg.get("scene", cfg.get("rows", [{}])[0].get("scene"))} from S3 row {cfg["base"]} ({by[row["x1"]]["name"]}, {by[row["x5"]]["name"]}); '
               f'code at 0x{origin:08X}..0x{origin + len(blob):08X} ({len(blob)} bytes, {LIMIT - origin - len(blob)} free); '
               f'{len(new_actors) + len(char_actors)} actors ({", ".join(f"{k}={v}" for k, v in ids.items())}), '
               + (f'character sprites at 0x{chars[0]:06X} (variant {chars[1]}, {chars[2]} bytes), ' if chars else '')
               + f'{len(cfg.get("talk", []))} talk entries, {len(msgs)} messages from 0x{first:X} ({len(x5data)} bytes)')
    return row, bytes(x1), x5data, patches


def spare(data, limit):
    """the file padded with zeros to its sector's end plus 4 KB (within what its RAM area allows), so the
    scene editor can patch a grown scene into an existing test image in place (tools/disc/quick_patch.py)"""
    n = min(((len(data) + 0x7FF) & ~0x7FF) + 0x1000, limit)
    return bytes(data) + bytes(max(0, n - len(data)))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out'); ap.add_argument('--base-count', type=int); ap.add_argument('--only')
    ap.add_argument('--scenes', default=os.path.join(ROOT, 'scenes')); ap.add_argument('--no-test', action='store_true')
    ap.add_argument('--port', action='append', default=[], help="a port's scenes.json (row mpd 'bankN:row')")
    a = ap.parse_args()
    iso = Iso(x5lib.DISCS['S3']); files = list(iso.walk()); by = {e['dirindex']: e for e in files}
    x002e = next(e for e in files if e['name'] == 'X002.BIN'); x002 = iso.read(x002e['lba'], x002e['size'])
    base_count = a.base_count or max(by) + 1
    names = sorted(d for d in os.listdir(a.scenes) if os.path.exists(os.path.join(a.scenes, d, 'scene.json')))
    if a.only: names = [n for n in names if n in a.only.split(',')]
    ported = {}
    for pj in a.port:
        for b_, bk in json.load(open(pj, encoding='utf-8')).get('banks', {}).items(): ported[int(b_)] = bk['rows']

    def colval(k, v):
        if isinstance(v, str) and v.startswith('bank'):             # 'bankN:row': a ported scene's file
            b_, r_ = v[4:].split(':')
            return num(ported[int(b_)][int(r_)][k])
        return num(v)
    built, rep, cfgs, dfr = [], [], {}, {}
    for n in names:
        cfg = json.load(open(os.path.join(a.scenes, n, 'scene.json'), encoding='utf-8'))
        if a.no_test and cfg.get('test'): continue
        row, x1, x5, patches = build_one(os.path.join(a.scenes, n), cfg, iso, by, x002, rep)
        sc = num(cfg['scene']) if 'scene' in cfg else num(cfg['rows'][0]['scene'])
        built.append((sc, row, x1, x5)); cfgs[sc] = cfg
        for fn, ps in patches.items(): dfr.setdefault(fn, []).extend(ps)
    mod = os.path.join(a.out, 'mod'); os.makedirs(mod, exist_ok=True)
    for f in os.listdir(mod): os.remove(os.path.join(mod, f))
    out_files = {}
    for sc, row, x1, x5 in built:
        out_files[f'_ZS{sc:04X}.BIN'] = spare(x1, LIMIT - B); out_files[f'_ZT{sc:04X}.BIN'] = spare(x5, x5lib.X5_RAM_LIMIT)
    fid = {fn: base_count + k for k, fn in enumerate(sorted(out_files))}
    for fn, data in out_files.items(): open(os.path.join(mod, fn), 'wb').write(data)
    for fn, ps in dfr.items():                   # edits of the game's own scene files (wizard DFR format)
        with open(os.path.join(mod, fn + '.DFR'), 'w', encoding='utf-8', newline='\r\n') as fo:
            fo.write(''.join(f'{o:X},{old:08X},{new:08X} ;{c}\n' for o, old, new, c in sorted(ps)))
    rows = []
    for sc, row, x1, x5 in built:
        cfg = cfgs[sc]
        for rc in cfg.get('rows') or [dict(scene=sc)]:
            r = dict(row); r['x1'] = fid[f'_ZS{sc:04X}.BIN']; r['x5'] = fid[f'_ZT{sc:04X}.BIN']
            r.update({k: colval(k, v) for k, v in cfg.get('row', {}).items() if k in COLS and k not in ('x1', 'x5')})
            if 'of' in rc:                       # the room belongs to that scene: its location (no place banner,
                hr = dict(zip(COLS, struct.unpack_from('>8H', x002, S3_TABLE + 16 * num(rc['of']))))   # no
                r.update(location=hr['location'], chr=hr['chr'], music=hr['music'])   # location reset), sprites, music
            if 'location' in rc: r['location'] = num(rc['location'])
            if not num(rc['scene']) < 0x1C0: raise SystemExit(f'scene {rc["scene"]}: 0x1C0 and up are portals')
            rows.append(dict(scene=num(rc['scene']), note=f'compiled scene {num(rc["scene"])}', **r))
    rows.sort(key=lambda r: r['scene'])
    json.dump({'rows': rows}, open(os.path.join(a.out, 'scenes.json'), 'w', encoding='utf-8'), indent=1)
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(rep) + '\n')
    print('\n'.join(rep)); print(f'{len(built)} scenes, files {", ".join(f"{k}={v}" for k, v in sorted(fid.items()))}')


if __name__ == '__main__':
    main()
