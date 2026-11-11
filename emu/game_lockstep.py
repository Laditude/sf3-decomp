"""Whole-game lockstep from power-on (11 Nov 2026): every S3 scene row played on the original disc and on an image of
a build, each side from a field state its own image reached from power-on, so a build whose 1ST differs from the
original's (tools/decomp/link_game.py: 1ST linked normally, everything linked against it) can be compared at all: a
state saved on the original disc holds the original 1ST running, and no install can replace it under the game.

    python -I emu/game_lockstep.py base ORIGINAL.cue IMAGE.cue --tag TAG [--boot 5000] [--points early,mid,late]
    python -I emu/game_lockstep.py rows ORIGINAL.cue IMAGE.cue --tag TAG [ROW,...] [--frames 3000] [--jobs 4]
                                   [--relinked DIR ...] [--scenes DIR ...]

**The story points** (POINTS): three saves of Work/incoming/saves_2026-11-02, early (Ch1, the flagship church, 0:35),
mid (Ch4, X1OHRA_C, 19:39) and late (Ch6, X1LECHA, 40:34), each written into an internal backup RAM image
(bkr(): the one-save .bkr there, mednafen_SFORCE33_01.bkr, with that save's bytes in place of its own), named after
each image's cue as the core looks for it.

**base**: for each point, each image booted in a process of its own with that backup RAM and emu/bootstep.py's
title input (--title --auto: confirm tapped every 20 game frames, Start every 120 from 900), which goes through the
logos and the title into Gabriel's room, his talk, X032's file menu (Continue is the choice the cursor starts on with
a save present, the first record the one it starts on) and loads the save, the game's own loader; saved after BOOT
frames, then confirm tapped every 40 frames until the field loop takes a scene request at once
(emu/scene_states.py make_base()): OUT/TAG/base_<side>_<point>.state.

**rows**: each row played from the base of its story point (point_of(): the latest point not after the earliest save
made in the row's scene; a row no save is made in: late), both sides: the base loaded, the random seed set to the same
value, the row asked for (game state +0x10/+0x12, the field state's +4 = 999), FRAMES played with lockstep.py's auto
input (B tapped, characters on the battlefield given the AI flag), the seed written back after every frame. The logic
(lockstep LOGIC, X005's objects, the current message) compared as emu/system_lockstep.py compares it, with the same
verdicts. On the image's side the code pointers of X005's objects are read at the original's layout
(emu/relink_norm.py normalize(), CODE_FIELDS only): --relinked DIR (a manifest of relinked modules, link_game's or
relink_modules'; 1ST's map too where the manifest has it) and --scenes DIR (a scene build whose relink/ holds the
relinked files and their .map: the one at 0x0605E000 each frame). Rows the user keeps uninspected (developer tests,
rows no story reaches: classify_trace.UNUSED and rows 165-168) are played and reported apart. Logs:
OUT/TAG/rows/<row>.txt, OUT/TAG/summary.txt.
"""
import os, re, sys, json, glob, struct, hashlib, argparse, subprocess, tempfile, concurrent.futures
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from paths import WORK

OUT = os.path.join(WORK, 'decomp_build', 'S3', 'game_link', 'lockstep')
SAVES = os.path.join(WORK, 'incoming', 'saves_2026-11-02')
TEMPLATE = 'mednafen_SFORCE33_01.bkr'           # an internal backup RAM image with one S3 save
POINTS = {'early': ('ExternalBackupRAM-Sc3-Ch1.bin', 'SFORCE33_02'),
          'mid': ('ExternalBackupRAM-Sc3-Ch4.bin', 'SFORCE33_03'),
          'late': ('ExternalBackupRAM-Sc3-Ch6.bin', 'SFORCE33_20')}
SEED = b'\x12\x34\x56\x78'                     # the random seed both sides start each row with
ALIGN = 240                                    # frames the image's base may be moved on (align())
WATCH = [(0x060FA000, 0x2440), (0x06023B04, 2)]


def env():
    e = dict(os.environ)
    tmp = os.path.join(WORK, 'tmp', 'main')
    e.update(TMP=tmp, TEMP=tmp, TMPDIR=tmp)
    return e


# ---- the saves -----------------------------------------------------------------------------------------------------
def raw_records(path):
    """{record name: (stored bytes, game save data)} of a backup RAM image's S3 saves"""
    import scene_states, bram, sf3save
    img = scene_states.backup_image(path)
    return {r['name']: (r['data'], sf3save.decode(r['data'])[0])
            for r in bram.files(img, 512 if len(img) > 0x10000 else 64) if r['name'].startswith('SFORCE33')}


def bkr(stored):
    """the template's internal backup RAM image with STORED (a record's bytes, the same size) as its save's data"""
    import bram
    img = bytearray(open(os.path.join(SAVES, TEMPLATE), 'rb').read())
    rec = [r for r in bram.files(bytes(img), 64) if r['name'].startswith('SFORCE33')][0]
    if len(stored) != rec['size']: sys.exit(f'a save of {len(stored)} bytes, the template\'s is {rec["size"]}')
    b0, lst = rec['blocks'][0], rec['blocks'][1:]
    where = list(range(b0 * 64 + 34, b0 * 64 + 64)) + [x for bn in lst for x in range(bn * 64 + 4, bn * 64 + 64)]
    hdr = 2 * (len(lst) + 1)
    for i, v in enumerate(stored): img[where[hdr + i]] = v
    out = bytes(img)
    back = [r for r in bram.files(out, 64) if r['name'].startswith('SFORCE33')][0]
    assert back['data'] == bytes(stored)
    return out


def point_time(p):
    fn, rec = POINTS[p]
    return struct.unpack_from('>I', raw_records(os.path.join(SAVES, fn))[rec][1], 16)[0]


def first_saves():
    """{row: earliest play time (frames) of a save made in the row's scene} over the S3 saves"""
    import scene_states
    rows = scene_states.scene_files()
    best = {}
    for fn in sorted(os.listdir(SAVES)):
        if fn.endswith('.txt') or 'Sc3' not in fn: continue
        try: recs = raw_records(os.path.join(SAVES, fn))
        except BaseException: continue
        for name, (_, buf) in recs.items():
            if len(buf) < 0x20: continue
            scene, t = struct.unpack_from('>H', buf, 28)[0], struct.unpack_from('>I', buf, 16)[0]
            if scene in rows and t < best.get(scene, 1 << 40): best[scene] = t
    return best


def point_of(row, best=None, times=None):
    """the story point a row is played from: the latest one not after the row's earliest save; no save: late"""
    best = first_saves() if best is None else best
    times = times or {p: point_time(p) for p in POINTS}
    if row not in best: return 'late'
    ok = [p for p in POINTS if times[p] <= best[row]]
    return max(ok, key=lambda p: times[p]) if ok else 'early'


# ---- the base states ---------------------------------------------------------------------------------------------
def base(a):
    out = os.path.join(a.out, a.tag); os.makedirs(out, exist_ok=True)
    points = a.points.split(',') if a.points else list(POINTS)
    procs = []
    for p in points:
        fn, rec = POINTS[p]
        img = bkr(raw_records(os.path.join(SAVES, fn))[rec][0])
        d = os.path.join(out, f'bram_{p}'); os.makedirs(d, exist_ok=True)
        for cue in (a.original, a.image):
            open(os.path.join(d, os.path.splitext(os.path.basename(cue))[0] + '.bkr'), 'wb').write(img)
        for side, cue in (('orig', a.original), ('image', a.image)):
            boot = os.path.join(out, f'boot_{side}_{p}.state')
            cmd = [sys.executable, '-I', os.path.abspath(__file__), 'boot', cue, d, str(a.boot), boot]
            procs.append((side, p, cue, boot, subprocess.Popen(cmd, env=env())))
    for side, p, cue, boot, pr in procs:
        if pr.wait(): sys.exit(f'{side} {p}: the boot run failed')
    procs = [(side, p, subprocess.Popen([sys.executable, '-I', os.path.abspath(__file__), 'makebase', cue, boot,
                                         os.path.join(out, f'base_{side}_{p}.state')], env=env()))
             for side, p, cue, boot, _ in procs]
    bad = [f'{side} {p}' for side, p, pr in procs if pr.wait()]
    if bad: sys.exit(f'no field state found: {", ".join(bad)}')
    align(a, points)


def align(a, points=None):
    """the image's base moved to the frame whose logic memory (as play() reads it, normalized) equals the original's
    base, within ALIGN frames of no input: each image reaches its field state on a frame of its own, and the field's
    animated objects (X005's, period 2 and more: the flagship church's candles) then stand at another phase, which
    the next scene inherits (11 Nov 2026: packed12p's X1BTL306 from the early base differed from frame 0 on and its
    battle went otherwise). The base as makebase() found it is kept as base_image_<point>_raw.state."""
    import lockstep, scene_states, relink_norm
    from libretro_host import Host, POKE_CORE
    out = os.path.join(a.out, a.tag)
    points = points or (a.points.split(',') if a.points else list(POINTS))
    ranges = lockstep.LOGIC + WATCH
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'}, saves=tempfile.mkdtemp())
    h.load_game(a.original)
    hb = Host(core=lockstep.second_core(POKE_CORE), options={'beetle_saturn_cart': 'Extended RAM (4MB)'},
              saves=tempfile.mkdtemp())
    hb.load_game(a.image)
    mods, scenes = norm_sources(a)

    # without --relinked/--scenes the code pointers of X005's objects aren't compared (a relinked image's differ by
    # its layout): their bytes masked on both sides
    mask = [] if (a.relinked or a.scenes) else [o + i for o in relink_norm.field_offsets(ranges) for i in range(4)]

    def mem(hh, norm):
        m = b''.join(hh.read(x, n) for x, n in ranges)
        if mask:
            m = bytearray(m)
            for i in mask: m[i] = 0
            return bytes(m)
        if norm:
            res = [x for x in mods if x.resident(hh)]
            s = scenes.get(hh.read(0x0605E000, 64)) if scenes else None
            if s is not None and s.resident(hh): res.append(s)
            if res: m = relink_norm.normalize(m, res, ranges)
        return m
    for p in points:
        h.load_state(open(os.path.join(out, f'base_orig_{p}.state'), 'rb').read())
        ref = mem(h, False)
        path, raw = os.path.join(out, f'base_image_{p}.state'), os.path.join(out, f'base_image_{p}_raw.state')
        if not os.path.exists(raw): os.replace(path, raw)
        hb.load_state(open(raw, 'rb').read())
        o_first = first_taken(h, open(os.path.join(out, f'base_orig_{p}.state'), 'rb').read())
        best, seen = None, []
        hb.load_state(open(raw, 'rb').read())
        for k in range(ALIGN + 1):
            if k: hb.buttons = set(); hb.run(1)
            m = mem(hb, True)
            nd = sum(x != y for x, y in zip(m, ref))
            blob = hb.state_bytes()
            t = first_taken(hb, blob)
            hb.load_state(blob)
            key = (nd, t != o_first, k)                # equal logic first, then the request taken on the same frame
            seen.append((k, nd, t))
            if best is None or key < best[0]: best = (key, blob)
            if nd == 0 and t == o_first: break
        (nd, off, k), blob = best
        if first_taken(hb, blob) is None: sys.exit(f'{p}: the aligned image base ({k} frames on) takes no request')
        open(path, 'wb').write(blob)
        print(f'{p}: the image\'s base {k} frames on, {nd} logic bytes from the original\'s, the request taken '
              f'{"on another frame" if off else "on the same frame"} (original: after {o_first}); tried '
              + ' '.join(f'{k_}:{n_}/{t_}' for k_, n_, t_ in seen[:8]), flush=True)


def first_taken(h, blob, limit=4):
    """frames run after a probe request from BLOB until the field loop takes it (1 = on the first frame), or None"""
    import scene_states
    h.load_state(blob); scene_states.request(h, 4)
    for f in range(1, limit + 1):
        h.buttons = set(); h.run(1)
        if scene_states.taken(h): return f
    return None


def boot(cue, saves, frames, out):
    """power-on to FRAMES with bootstep.py's --title --auto input (counted in game frames, its clock), except that
    Start is tapped only until the save is loaded (the scene word past 1, Gabriel's room): in the field it opens the
    configuration menu"""
    import shutil
    from libretro_host import Host, PAD, POKE_CORE
    import lockstep, scene_states
    d = tempfile.mkdtemp(prefix='bram_')
    for n in os.listdir(saves): shutil.copy(os.path.join(saves, n), d)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'}, saves=d)
    h.load_game(cue)
    g, raw, stall, loaded = 0, None, 0, None
    for f in range(int(frames)):
        gs = h.r32(scene_states.GS)
        scene = h.r16(gs + 0x10) if 0x06000000 <= gs < 0x06100000 else 0
        if loaded is None and g > 900 and scene > 1: loaded = f
        h.buttons = {PAD['B']} if g % 20 in range(10, 13) else set()
        if loaded is None and g > 900 and g % 120 in range(60, 64): h.buttons = h.buttons | {PAD['START']}
        h.run(1)
        cur = h.r32(lockstep.GAME_FRAME)
        dd = 0 if raw is None else (cur - raw) & 0xFFFFFFFF
        raw = cur
        g += dd if dd <= 8 else 1
        stall = 0 if dd else stall + 1
        if stall >= 8 and stall % 2 == 0: g += 1
    h.save_state(out)
    print(f'{out}: scene {scene} from frame {loaded}', flush=True)


def makebase(cue, start, out):
    import scene_states
    from libretro_host import Host
    from sf3trace import blob_of
    from libretro_host import PAD
    h = Host(core=scene_states.CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'}, saves=tempfile.mkdtemp())
    h.load_game(cue)
    # a save made at a priest resumes in his menu, where confirm (scene_states.make_base()'s tap) talks to him again:
    # cancel tapped every 40 frames instead (after 20 tries, confirm every other time) until a probe request is taken
    h.load_state(blob_of(start)); h.run(2)
    for k, f in enumerate(range(0, 12000, 40)):
        blob = h.state_bytes()
        scene_states.request(h, 4)
        h.buttons = set(); h.run(3)
        if scene_states.taken(h): break
        h.load_state(blob)
        h.buttons = {PAD['B']} if k >= 20 and k % 2 else {PAD['A']}
        h.run(3); h.buttons = set(); h.run(37)
    else: sys.exit(f'{out}: no frame within 12000 where the field loop takes a request')
    h.load_state(blob)
    gs = h.r32(scene_states.GS)
    open(out, 'wb').write(blob)
    h.screenshot(out[:-6] + '.png')
    print(f'{out}: the field loop takes a request {f} frames after the boot state (scene {h.r16(gs + 0x10)})', flush=True)


# ---- the rows ------------------------------------------------------------------------------------------------------
def uninspected():
    """the rows the user keeps uninspected: developer tests and files no story reaches (classify_trace.UNUSED), rows
    165-168"""
    import scene_states
    from classify_trace import UNUSED
    return {r for r, f in scene_states.scene_files().items() if f[:-4] in UNUSED['S3'] or 165 <= r <= 168}


def norm_sources(a):
    """the relinked files the image holds: [relink_norm.Relinked] for the modules (and 1ST), and {first 64 bytes:
    Relinked} for the relinked scene files"""
    import relink_norm
    mods, scenes = [], {}
    for d in a.relinked or []:
        for m in json.load(open(os.path.join(d, 'manifest.json'))):
            if not m.get('relinked'): continue
            orig = open(os.path.join(WORK, 'S3', m['module'] + '.BIN'), 'rb').read()
            mods.append(relink_norm.Relinked(m, orig, open(os.path.join(d, m['module'] + '.BIN'), 'rb').read()))
    for d in a.scenes or []:
        for mp in glob.glob(os.path.join(d, 'relink', 'X1*.BIN.map')):
            name = os.path.basename(mp)[:-4]
            lines = open(mp, encoding='utf-8').read().splitlines()
            m0 = re.search(r'linked from ([0-9A-F]{8})(?:.*?), (\d+) of (\d+) bytes', lines[0])
            if not m0: continue
            lo = int(m0.group(1), 16); hi = lo + int(m0.group(3))
            mp_ = [[int(o, 16), int(n, 16), 0] for o, n in re.findall(r'^([0-9A-F]{8}) -> ([0-9A-F]{8})$', '\n'.join(lines), re.M)]
            isl = [[int(s, 16), int(e, 16)] for s, e in re.findall(r'([0-9A-F]{8})-([0-9A-F]{8})', lines[0].split('islands', 1)[-1])]
            orig = open(os.path.join(WORK, 'S3', 'scenes', name), 'rb').read()
            hyb = open(os.path.join(d, 'relink', name), 'rb').read()
            r = relink_norm.Relinked(dict(module=name, base=0x0605E000, lo=lo, hi=hi, map=mp_, islands=isl), orig, hyb)
            scenes[hyb[:64]] = r
    return mods, scenes


def lit(h):
    """the share of the frame's bytes that aren't 0 (a picture with its field map not drawn is mostly black)"""
    if not h.frame: return 0.0
    d = bytes(h.frame[0])
    return 1.0 - d.count(0) / max(1, len(d))


def play(h, blob, row, frames, mods=None, scenes=None, press=None, shot=None):
    """one side of a row: (per-frame logic hashes, each logic byte's values, the frame the request was taken, or None);
    play.lit: the picture's lit share every 250 frames; shot: a screenshot there at frame 1500"""
    import lockstep, scene_states, relink_norm
    if press: lockstep.PRESS = press
    h.load_state(blob)
    h.write(lockstep.RNG_SEED, SEED)
    scene_states.request(h, row)
    ranges = lockstep.LOGIC + WATCH
    logic, traj, prev, taken = [], None, None, None
    lits = play.lit = []
    for f in range(frames):
        h.buttons = lockstep.auto_buttons(h, f)
        if f % 30 == 0:
            for cid in range(60):
                r = 0x06033BE0 + 0xB0 * cid
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82):
                    h.write(r + 0x96, b'\x01')
        h.run(1)
        h.write(lockstep.RNG_SEED, SEED)
        if f % 250 == 249: lits.append(lit(h))
        if shot and f == min(1500, frames - 1):
            try: h.screenshot(shot)
            except Exception: pass
        if taken is None and scene_states.taken(h): taken = f
        mem = b''.join(h.read(x, n) for x, n in ranges)
        if mods is not None:
            res = [m for m in mods if m.resident(h)]
            s = scenes.get(h.read(0x0605E000, 64)) if scenes else None
            if s is not None and s.resident(h): res.append(s)
            if res: mem = relink_norm.normalize(mem, res, ranges)
        logic.append(hashlib.sha1(mem).digest())
        if traj is None: traj = [[v] for v in mem]
        elif mem != prev:
            for i in range(len(mem)):
                if mem[i] != prev[i]: traj[i].append(mem[i])
        prev = mem
    lockstep.PRESS = 3
    return logic, traj, taken


def row_worker(a, row):
    import lockstep, scene_states
    from libretro_host import Host, POKE_CORE
    out = os.path.join(a.out, a.tag)
    point = a.point or point_of(row)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'}, saves=tempfile.mkdtemp())
    h.load_game(a.original)
    hb = Host(core=lockstep.second_core(POKE_CORE), options={'beetle_saturn_cart': 'Extended RAM (4MB)'},
              saves=tempfile.mkdtemp())
    hb.load_game(a.image)
    ba = open(os.path.join(out, f'base_orig_{point}.state'), 'rb').read()
    bb = open(os.path.join(out, f'base_image_{point}.state'), 'rb').read()
    mods, scenes = norm_sources(a)
    os.makedirs(os.path.join(out, 'rows'), exist_ok=True)
    la, ta, ka = play(h, ba, row, a.frames, shot=os.path.join(out, 'rows', f'{row}_orig.png'))
    lit_a = play.lit
    lb, tb, kb = play(hb, bb, row, a.frames, mods, scenes, shot=os.path.join(out, 'rows', f'{row}_image.png'))
    lit_b = play.lit
    # the pictures: the image's lit share against the original's, sample by sample (logic can't see a map not drawn)
    dark = [k for k, (x, y) in enumerate(zip(lit_a, lit_b)) if x > 0.05 and y < 0.6 * x]
    ca, cb = lockstep.changes(la), lockstep.changes(lb)
    ok = ca == cb
    lag = None if ok else lockstep.timing_lag(la, lb)
    odd = None if ok or lag is not None else lockstep.speed_only(ta, tb, len(ca), len(cb))
    stop = None if ok or lag is not None else lockstep.stalled(len(ca), len(cb))
    if stop and not lockstep.bytes_behind(ta, tb): stop = None
    shifted = late = phase = None
    if stop and not odd:                         # later, not behind? half the window again
        ext = play(hb, bb, row, a.frames * 3 // 2, mods, scenes)[0]
        fo, fh = lockstep.reach(la, len(ca)), lockstep.reach(ext, len(ca))
        if fh is not None:
            if fh - fo <= lockstep.LATE_MAX: shifted, stop = fh - fo, None
            else: late = (fh - fo, fh)
    if stop and not odd:                         # the auto input's short presses missed by the frame's phase?
        lo_, to_, _ = play(h, ba, row, a.frames, press=lockstep.PRESS_LONG)
        lh_, th_, _ = play(hb, bb, row, a.frames * 3 // 2, mods, scenes, press=lockstep.PRESS_LONG)
        co = lockstep.changes(lo_)
        if not lockstep.speed_only(to_, th_, len(co), len(lockstep.changes(lh_))):
            fo, fh = lockstep.reach(lo_, len(co)), lockstep.reach(lh_, len(co))
            if fh is not None and fh - fo <= lockstep.LATE_MAX: phase, stop, late = fh - fo, None, None
    addrs = [x for lo, n in lockstep.LOGIC + WATCH for x in range(lo, lo + n)]
    first = next((f for f, (x, y) in enumerate(zip(la, lb)) if x != y), None)
    verdict = ('identical' if ok else f'identical apart from timing (frames {lag})' if lag is not None else
               (f'DIFFERS ({len(odd)} logic bytes take values the other run never does: '
                + ' '.join(f'{addrs[i]:08X} {bytes(x[:6]).hex()}/{bytes(y[:6]).hex()}' for i, x, y in odd[:6]) + ')')
               if odd else
               f'DIFFERS (the image {late[0]} frames later: it reaches the original\'s {len(ca)} states at frame {late[1]})'
               if stop and late else
               f'DIFFERS (the image falls behind and stays behind: {stop})' if stop else
               'the same values apart from speed' + (f' (the image {shifted} frames later)' if shifted else '')
               + (f' (input phase: {phase} frames later with B held {lockstep.PRESS_LONG} frames in 20)' if phase else ''))
    bad = (not ok and lag is None and (bool(odd) or bool(stop))) or len(dark) > len(lit_a) // 2
    line = (f'row {row} {scene_states.scene_files()[row]}: logic {verdict} ({len(ca)}/{len(cb)} states; equal on '
            f'{sum(x == y for x, y in zip(la, lb))}/{a.frames} frames)'
            + (f'; first logic difference at frame {first}' if first is not None and not ok else '')
            + f'; from {point}; request taken at frame {ka}/{kb}'
            + (f'; PICTURE DARKER in {len(dark)} of {len(lit_a)} samples (lit {sum(lit_b) / max(1, len(lit_b)):.2f} '
               f'against {sum(lit_a) / max(1, len(lit_a)):.2f})' if dark else '')
            + ('; UNINSPECTED' if row in uninspected() else ''))
    os.makedirs(os.path.join(out, 'rows'), exist_ok=True)
    open(os.path.join(out, 'rows', f'{row}{"_" + a.point if a.point else ""}.txt'), 'w', encoding='utf-8',
         newline='\n').write(line + '\n')
    print(('BAD ' if bad else 'ok  ') + line, flush=True)


def rows(a):
    import scene_states
    todo = [int(x) for x in a.rows.split(',')] if a.rows else sorted(scene_states.scene_files())
    argv = [x for x in sys.argv[1:] if x != a.rows] if a.rows else sys.argv[1:]
    out = os.path.join(a.out, a.tag)

    def sub(r):
        p = subprocess.run([sys.executable, '-I', os.path.abspath(__file__)] + ['row'] + argv[1:] + ['--row', str(r)],
                           capture_output=True, text=True, env=env())
        return p.stdout.strip() or f'BAD row {r}: FAILED ' + p.stderr.strip()[-300:]
    lines = []
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as ex:
        for ln in ex.map(sub, todo):
            print(ln, flush=True); lines.append(ln)
    un = [ln for ln in lines if 'UNINSPECTED' in ln]
    main_ = [ln for ln in lines if 'UNINSPECTED' not in ln]
    nb = sum(ln.startswith('BAD') for ln in main_)
    summary = (f'{len(main_)} rows, {nb} with different logic or failures; {len(un)} uninspected rows apart, '
               f'{sum(ln.startswith("BAD") for ln in un)} of them with differences')
    name = 'summary' + (f'_{a.point}' if a.point else '') + ('' if not a.rows else '_part') + '.txt'
    open(os.path.join(out, name), 'w', encoding='utf-8', newline='\n').write(
        '\n'.join(sorted(main_, key=lambda s: int(s.split()[2])) + ['', 'uninspected:'] +
                  sorted(un, key=lambda s: int(s.split()[2])) + ['', summary]) + '\n')
    print(summary)


def main():
    if len(sys.argv) > 1 and sys.argv[1] == 'makebase':
        makebase(*sys.argv[2:5]); return
    if len(sys.argv) > 1 and sys.argv[1] == 'boot':
        boot(*sys.argv[2:6]); return
    if len(sys.argv) > 1 and sys.argv[1] == 'points':        # each row's story point
        best = first_saves(); times = {p: point_time(p) for p in POINTS}
        import scene_states
        for r, n in sorted(scene_states.scene_files().items()):
            print(r, n, point_of(r, best, times), best.get(r))
        return
    ap = argparse.ArgumentParser()
    ap.add_argument('cmd', choices=['base', 'align', 'rows', 'row'])
    ap.add_argument('original'); ap.add_argument('image')
    ap.add_argument('rows', nargs='?')
    ap.add_argument('--tag', required=True); ap.add_argument('--out', default=OUT)
    ap.add_argument('--boot', type=int, default=5000); ap.add_argument('--frames', type=int, default=3000)
    ap.add_argument('--points', help='base: the story points to make (default all)')
    ap.add_argument('--point', help='rows: play every row from this point instead of its own')
    ap.add_argument('--jobs', type=int, default=4)
    ap.add_argument('--relinked', action='append'); ap.add_argument('--scenes', action='append')
    ap.add_argument('--row', type=int)
    a = ap.parse_args()
    if a.cmd == 'base': base(a)
    elif a.cmd == 'align': align(a)
    elif a.cmd == 'row': row_worker(a, a.row)
    else: rows(a)


if __name__ == '__main__':
    main()
