"""Save states inside each S3 scene, for testing scene files (tools/decomp/scenes.py, emu/scene_test.py); with --disc,
inside each scene row of Scenario 1, 2 or the Premium Disc as the unified image runs them.

    python -I emu/scene_states.py [SCENE[,SCENE...]] [--frames 2400] [--out Work/runs/scenes]
    python -I emu/scene_states.py --disc S1|S2|PD [ROW[,ROW...]] [--image Work/images/unified131] [--start STATE
                                  [--portal P]] [--story DIR] [--frames 2400] [--out Work/decomp_build/<D>/scenes/states]

From the battle debug menu state (Work/runs/x018/dbg_0.state, the menu on Scn; debug mode) each scene row is reached
through X018's scene select (decomp/s3/x018.c x018_scenes): the game state's scene word (+16) is set to the row
first, Saturn A opens the select and Saturn A again picks it (entry 0, mode 999 in the field state), and Saturn B
held closes the debug menu so that the battle loop takes the request (2 Nov 2026: without it nothing loads). Saved:
OUT/sc<N>_load.state at the first frame end with the row's scene file (90% of its bytes, header exact) at
0x0605E000, OUT/sc<N>_end.state FRAMES later (confirm tapped every 40 frames from the load on, so start events
run), and OUT/sc<N>_end.png. Default: every row of S3's scene table (169). About 25 s a scene.

**The other discs** (--disc, 5 Nov 2026). Their scenes run only in the unified image (4 MB cart, scenario banks,
portals: docs/BANKS.md), each in its own bank under its own scene numbers. The rows are those of
Work/decomp_build/<D>/originals/index.json (tools/decomp/scenes.py --disc D: each X1 name's bank file and rows; S2
X1BTL230's per-row copies are X1BTL230_R37...), the originals there, the states in Work/decomp_build/<D>/scenes/states.
Every row starts from OUT/base.state, a state in the disc's bank where X008's field loop runs (it takes a scene
request on the next frame: docs/ENGINE_NOTES.md, scene changes): --start STATE makes it, from a state of the image (a
story_run.py state), with --portal P (a campaign.json portal number, e.g. the new-game portals 0x1CB S1, 0x1CC S2,
0x1CD PD) taken first; the run goes on, confirm tapped every 40 frames (cancel when the field menu opens), until a
probe request is taken within 3 frames; --join IDS then benches the active members and joins those character ids
(emu/smoke_scenes.py join_force): the PD's battles with S1's opening force (Synbios and Dantares) fault in X005's
sprite directory (0x0603D200) about 350 frames in, with Synbios alone (--join 0) they play. A row is then entered as emu/smoke_scenes.py does: game state +0x10/+0x12 =
row and entry 0, field state +4 = 999. Its load state is saved once the request was taken and the row's file is at
0x0605E000 (header exact, 90%; about 30 frames after the request); when that file is the base scene's own (already
in RAM), once the scene area has changed since the request and holds the file again, or, as it doesn't visibly
change (S2 row 48: the area equals the file on every frame), 25 frames after the request, before the reload.
--story DIR (story_run.py --states' folder, NNN_<scene>_<entry>.state): each state whose scene is a row of the disc
and whose file loads within 6,000 frames (no input before, as tools' port_proof did) gives
sc<N>_st<NNN>_load/end.state, the row in the story's own context (its force, flags and entry). OUT/states.txt lists
every row's result.
"""
import os, re, sys, json, time, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
from libretro_host import Host, PAD
from sf3trace import blob_of
from paths import WORK
import x5ranges, x5lib

START = os.path.join(WORK, 'runs', 'x018', 'dbg_0.state')
CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'     # the trace core (sf3trace.py)
BASE = 0x0605E000
PORTS = ('S1', 'S2', 'PD')
UNIFIED = os.path.join(WORK, 'images', 'unified131')   # the image the ports run in (their originals equal its bank files)
GS, FIELD, FIELD_MENU = 0x0602A054, 0x0602A06C, 0x060304BB   # game state (+0x10 scene, +0x12 entry), field state (+4)


def scene_files():
    """{row: X1 file name} of S3's scene table"""
    return {k: x1 for k, loc, x1, x5 in x5ranges.scene_table('S3')}


def port_rows(disc):
    """{bank row: X1 name} of a ported disc's scene files (Work/decomp_build/<D>/originals/index.json, which
    tools/decomp/scenes.py --disc D writes)"""
    idx = json.load(open(os.path.join(WORK, 'decomp_build', disc, 'originals', 'index.json'), encoding='utf-8'))
    return {k: n for n, e in idx.items() for k in e['rows']}


def disc_setup(disc='S3', image=None):
    """the folders and rows of a disc's scene files, for scene_test.py and scene_lockstep.py: dict(rows {row: X1
    name}, originals, build (SCENES_OUT or the disc's build), states, cue)"""
    disc = (disc or 'S3').upper()
    if disc == 'S3':
        return dict(disc='S3', rows=scene_files(), originals=os.path.join(WORK, 'S3', 'scenes'),
                    build=os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', 'S3', 'scenes'),
                    states=os.path.join(WORK, 'runs', 'scenes'), cue=os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue')
    if disc not in PORTS: sys.exit(f'no disc {disc}: S3, {", ".join(PORTS)}')
    d = os.path.join(WORK, 'decomp_build', disc)
    return dict(disc=disc, rows=port_rows(disc), originals=os.path.join(d, 'originals'),
                build=os.environ.get('SCENES_OUT') or os.path.join(d, 'scenes'),
                states=os.path.join(d, 'scenes', 'states'), cue=(image or UNIFIED) + '.cue')


def backup_image(path):
    """a backup RAM image: mednafen .bkr/.bcr as they are, SSF's .bin with every other byte"""
    d = open(path, 'rb').read()
    for img in (d, d[1::2], d[0::2]):
        if img[:16] == b'BackUpRam Format': return img
    sys.exit(f'{path}: not a backup RAM image')


def save_records(path):
    """[(record name, the game's save data)] of a backup RAM image's S3 saves (SFORCE33_*)"""
    sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
    import bram, sf3save
    img = backup_image(path)
    return [(r['name'], sf3save.decode(r['data'])[0]) for r in bram.files(img, 512 if len(img) > 0x10000 else 64)
            if r['name'].startswith('SFORCE33')]


def apply_save(h, buf):
    """a save's game data written into RAM as X002's loader puts it (decomp/s3/x002.c x002_save_data): the game
    state, event flags, 0x060311A0, 0x06030DF0, friendship points, character and monster records (monsters cleared
    first); the scene word is set by the caller"""
    h.write(0x060312A0, bytes(0xA50 * 4))
    for ram, off, n in ((0x06030C50, 12, 0x1A0), (0x06030FA0, 0x1AC, 0x200), (0x060311A0, 0x3AC, 0x100),
                        (0x06030DF0, 0x4AC, 0x100), (0x060304E0, 0x5AC, 0x6EA), (0x06033BE0, 0x35D8, 0x2940),
                        (0x060312A0, 0xC98, 0x2940)):
        h.write(ram, bytes(buf[off:off + n]))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('scenes', nargs='?')
    ap.add_argument('--frames', type=int, default=2400)
    ap.add_argument('--out')
    ap.add_argument('--save', help='FILE:RECORD (e.g. ExternalBackupRAM-Sc3-Ch7.bin:SFORCE33_20): the story progress '
                    'of that save applied first; the states are named sc<N>_<TAG>_load/end (--tag, default the record)')
    ap.add_argument('--tag')
    ap.add_argument('--disc', default='S3', help='S3 (default), or S1, S2, PD in the unified image')
    ap.add_argument('--image', default=UNIFIED, help='the unified image (prefix of IMAGE.cue) for --disc S1|S2|PD')
    ap.add_argument('--start', help='--disc: make OUT/base.state from this state (and --portal)')
    ap.add_argument('--portal', help='--disc --start: a portal (scene number 0x1C0+) taken first')
    ap.add_argument('--story', help="--disc: story_run.py --states' folder: sc<N>_st<NNN>_* from its states")
    ap.add_argument('--join', help='--disc --start: the base\'s active members benched and these character ids joined '
                    '(smoke_scenes.join_force; the PD: 0, Synbios alone)')
    a = ap.parse_args()
    a.disc = a.disc.upper()
    if a.disc != 'S3': return port_main(a)
    a.out = a.out or os.path.join(WORK, 'runs', 'scenes')
    rows = scene_files()
    todo = [int(x, 0) for x in a.scenes.split(',')] if a.scenes else sorted(rows)
    save, tag = None, ''
    if a.save:
        path, rec = a.save.rsplit(':', 1)
        save = dict(save_records(path)).get(rec)
        if save is None: sys.exit(f'{a.save}: no such S3 save')
        tag = '_' + (a.tag or rec)
    os.makedirs(a.out, exist_ok=True)
    originals = os.path.join(WORK, 'S3', 'scenes')
    h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    h.load_game(os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue')
    start = blob_of(START)
    for n in todo:
        t0 = time.time()
        fdata = open(os.path.join(originals, rows[n]), 'rb').read()
        h.load_state(start)
        if save: apply_save(h, save)
        gs = h.r32(0x0602A054)
        h.write(gs + 16, n.to_bytes(2, 'big')); h.write(gs + 18, b'\0\0')
        loaded = None
        for f in range(a.frames + 4000):
            tap = f in range(30, 36) or f in range(126, 132)
            hold = f >= 200 and loaded is None
            if loaded is not None: tap = (f - loaded) % 40 in (0, 1, 2)
            h.buttons = {PAD['B']} if tap else ({PAD['A']} if hold else set())
            h.run(1)
            if loaded is None and f > 100 and h.read(0x0605E000, 0x6C) == fdata[:0x6C] and (
                    sum(x == y for x, y in zip(h.read(0x0605E000, len(fdata)), fdata)) > 0.9 * len(fdata)):
                loaded = f
                h.save_state(os.path.join(a.out, f'sc{n}{tag}_load.state'))
            if loaded is not None and f - loaded >= a.frames: break
        h.save_state(os.path.join(a.out, f'sc{n}{tag}_end.state')); h.screenshot(os.path.join(a.out, f'sc{n}{tag}_end.png'))
        print(f'scene {n}{tag} {rows[n]}: loaded at frame {loaded}, end frame {f}, {time.time() - t0:.0f} s', flush=True)


# --- the other discs (--disc S1|S2|PD) ---

def in_ram(h, fdata):
    """the scene file at 0x0605E000: header exact, 90% of its bytes"""
    if h.read(BASE, 0x6C) != fdata[:0x6C]: return False
    return sum(x == y for x, y in zip(h.read(BASE, len(fdata)), fdata)) > 0.9 * len(fdata)


def request(h, scene, entry=0):
    """a scene change as a scripted one asks for it: game state +0x10/+0x12, then 999 in the field state's +4"""
    gs = h.r32(GS)
    h.write(gs + 0x10, struct.pack('>HH', scene, entry))
    h.write(h.r32(FIELD) + 4, struct.pack('>I', 999))


def taken(h):
    return h.r32(h.r32(FIELD) + 4) != 999


def make_base(h, start, portal, probe, limit=12000):
    """a state where the field loop takes a scene request at once: from START (after PORTAL), confirm tapped every 40
    frames (cancel while the field menu is open) until a probe request (to row PROBE) is taken within 3 frames"""
    h.load_state(start); h.run(2)
    if portal is not None:
        request(h, portal)
        for f in range(limit):
            h.buttons = {PAD['B']} if f % 40 in (0, 1, 2) and not taken(h) else set()
            h.run(1)
            if taken(h): break
        else: sys.exit(f'portal {portal:#x}: the request was never taken')
        print(f'portal {portal:#x} taken at frame {f}', flush=True)
        h.buttons = set(); h.run(300)
    for f in range(0, limit, 40):
        cand = h.state_bytes()
        request(h, probe)
        h.buttons = set(); h.run(3)
        if taken(h):
            h.load_state(cand)
            return cand, f
        h.load_state(cand)
        menu = h.read(FIELD_MENU, 1)[0]
        h.buttons = {PAD['A']} if menu else {PAD['B']}
        h.run(3); h.buttons = set(); h.run(37)
    sys.exit(f'no frame within {limit} where the field loop takes a request')


def row_states(h, blob, n, fdata, out, tag, frames, enter, wait=4000):
    """the row's load and end states from BLOB (enter: the row requested first). Returns (load frame or None, how,
    end frame)"""
    h.load_state(blob)
    req, how, held = None, '', False
    if enter:
        h.run(2)
        held = in_ram(h, fdata)                  # the base scene's own file: wait for the area to change first
        request(h, n)
    loaded = None
    for f in range(frames + wait):
        if loaded is None and f >= wait: break
        if loaded is not None and f - loaded >= frames: break
        h.buttons = {PAD['B']} if loaded is not None and (f - loaded) % 40 in (0, 1, 2) else set()
        h.run(1)
        if loaded is not None: continue
        if enter and req is None:
            if not taken(h): continue
            req = f
        if held:                                 # until the area no longer holds the file, or 25 frames
            if not in_ram(h, fdata): held, how = False, 'same file, reloaded'
            elif f - req >= 24: held, how = False, 'same file: 25 frames after the request'
            else: continue
        if in_ram(h, fdata):
            loaded = f
            h.save_state(os.path.join(out, f'sc{n}{tag}_load.state'))
    if loaded is None:
        h.screenshot(os.path.join(out, f'sc{n}{tag}_fail.png'))
        return None, how, f
    h.save_state(os.path.join(out, f'sc{n}{tag}_end.state')); h.screenshot(os.path.join(out, f'sc{n}{tag}_end.png'))
    return loaded, how, f


def port_main(a):
    if a.disc not in PORTS: sys.exit(f'no disc {a.disc}: S3, {", ".join(PORTS)}')
    rows = port_rows(a.disc)
    out = a.out or os.path.join(WORK, 'decomp_build', a.disc, 'scenes', 'states')
    os.makedirs(out, exist_ok=True)
    originals = os.path.join(WORK, 'decomp_build', a.disc, 'originals')
    todo = [int(x, 0) for x in a.scenes.split(',')] if a.scenes else sorted(rows)
    h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    h.load_game(a.image + '.cue')
    log = open(os.path.join(out, 'states.txt'), 'a', encoding='utf-8', newline='\n')
    def note(s):
        print(s, flush=True); log.write(s + '\n'); log.flush()
    base_p = os.path.join(out, 'base.state')
    if a.start:
        blob, f = make_base(h, blob_of(a.start), int(a.portal, 0) if a.portal else None, min(rows))
        if a.join:                                      # the force the disc's battles need (smoke_scenes.py)
            from smoke_scenes import join_force
            blob = join_force(blob, [int(x, 0) for x in a.join.split(',')])
        h.load_state(blob); h.save_state(base_p); h.screenshot(os.path.join(out, 'base.png'))
        gs = h.r32(GS)
        note(f'# {time.strftime("%Y-%m-%d %H:%M")} base: {a.start}' + (f' portal {a.portal}' if a.portal else '')
             + (f' force {a.join}' if a.join else '')
             + f', field loop ready {f} frames on; scene {h.r16(gs + 0x10)} entry {h.r16(gs + 0x12)}')
    if a.story:
        for p in sorted(os.listdir(a.story)):
            m = re.fullmatch(r'(\d+)_(\d+)_(\d+)\.state', p)
            if not m or int(m.group(2)) not in rows or (a.scenes and int(m.group(2)) not in todo): continue
            n, t0 = int(m.group(2)), time.time()
            fdata = open(os.path.join(originals, rows[n]), 'rb').read()
            loaded, how, f = row_states(h, blob_of(os.path.join(a.story, p)), n, fdata, out, f'_st{m.group(1)}',
                                        a.frames, False, 6000)
            note(f'row {n} st{m.group(1)} {rows[n]}: ' + (f'loaded at frame {loaded}, end frame {f}' if loaded is not None
                 else f'FAILED: the file never loaded ({f} frames)') + f', {time.time() - t0:.0f} s')
        if not a.scenes: return
    if not os.path.exists(base_p) or not os.path.getsize(base_p):
        sys.exit(f'{base_p}: no base state (--start STATE [--portal P])')
    base = blob_of(base_p)
    for n in todo:
        if n not in rows: note(f'row {n}: not a row of {a.disc} (index.json)'); continue
        t0 = time.time()
        fdata = open(os.path.join(originals, rows[n]), 'rb').read()
        loaded, how, f = row_states(h, base, n, fdata, out, '', a.frames, True)
        note(f'row {n} {rows[n]}: ' + (f'loaded at frame {loaded}' + (f' ({how})' if how else '') + f', end frame {f}'
             if loaded is not None else f'FAILED: the file never loaded ({f} frames)') + f', {time.time() - t0:.0f} s')
    log.close()


if __name__ == '__main__':
    main()
