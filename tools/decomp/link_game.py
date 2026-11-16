"""The whole-game link for S3 (11 Nov 2026): 1ST's C linked normally in its region, around its islands (SGL's
hand-written routines stay at their addresses under option C), then every engine module and every S3 scene file
built against 1ST's resulting map, so nothing names 1ST by its old addresses. The overlay bases stay as they are;
within each region the code is laid out freely.

    python -I tools/decomp/link_game.py prepare | first | modules | scenes [--base] | fix | image [--base] | all
                                        [--out DIR]

Steps (output in DIR, default Work/decomp_build/S3/game_link):
- **prepare**: a private copy of the repository's decomp/, tools/ and emu/ beside it (SF3Sync/sf3sync_gamelink: the
  tools find Work by their own place, two levels up), with tools/decomp/symbolize_1st.py applied to the copy's scene C
  (FN1ST()), so the shared scene sources stay as they are until a round applies the same rewrite.
- **first**: 1ST relinked (relink_modules.relink, layout_fit: biggest first into the free parts between its
  islands; the C functions its hand-written code branches to keep their addresses) into DIR/game/1ST.BIN, and
  DIR/game/1st_map.h: `#define FN1ST_0x<old> 0x<new>` for each of 1ST's C functions (sf3.h's FN1ST() under
  GAME_LINKED).
- **modules**: the 34 modules relinked against it (GAME_LINKED; words naming 1ST in their data rewritten) into
  DIR/game, with DIR/game/manifest.json.
- **scenes**: the S3 scene files built from the private copy (scenes.py build, packed) and relinked (relink.py
  --all), with GAME_LINKED and 1st_map.h in the build's src/ folder, into DIR/scenes_game; --base: the same without
  GAME_LINKED into DIR/scenes_base (the baseline: the same scene C at 1ST's old addresses).
- **fix**: in every built scene file, a word the file keeps from the original (original code that stays, its data)
  naming a moved function of 1ST gets the new address; a word of the compiled C naming one is listed (a number the C
  still has).
- **image**: the S3 disc (the original, S3JP, since 12 Nov 2026: compare with `emu/bootstep.py S3JP.cue IMAGE.cue
  --title --auto --quiet 600`) with 1ST, the modules and the 169 scene files (each the relinked file where relink.py made
  one, else the packed hybrid) into DIR/images/game; --base: packed 1ST, the relinked modules of
  Work/decomp_build/S3/modules_relinked and DIR/scenes_base into DIR/images/base.
"""
import os, re, sys, json, glob, struct, shutil, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
for p in (HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'disc')):
    if p not in sys.path: sys.path.insert(0, p)
from paths import WORK
import relink_modules, build_modules

OUT = os.path.join(WORK, 'decomp_build', 'S3', 'game_link')
COPY = os.path.normpath(os.path.join(ROOT, '..', 'sf3sync_gamelink'))
PACKED = os.path.join(WORK, 'decomp_build', 'S3', 'game_link', 'packed_after')   # the packed modules' split
RELINKED = os.path.join(WORK, 'decomp_build', 'S3', 'modules_relinked')
ORIGINALS = os.path.join(WORK, 'S3', 'scenes')


def env(extra=None):
    e = dict(os.environ)
    tmp = os.path.join(WORK, 'tmp', 'main')
    e.update(TMP=tmp, TEMP=tmp, TMPDIR=tmp)
    e.update(extra or {})
    return e


def prepare(a):
    """the private copy, its scene C with FN1ST()"""
    for d in ('decomp', 'tools', 'emu'):
        dst = os.path.join(COPY, d)
        if os.path.exists(dst): shutil.rmtree(dst)
        shutil.copytree(os.path.join(ROOT, d), dst, ignore=shutil.ignore_patterns('__pycache__', '*.pyc'))
    r = subprocess.run([sys.executable, '-I', os.path.join(COPY, 'tools', 'decomp', 'symbolize_1st.py'), '--apply',
                        '--root', COPY, os.path.join(COPY, 'decomp', 's3', 'scenes')], capture_output=True, text=True,
                       env=env())
    print(r.stdout.strip().splitlines()[-1] if r.stdout.strip() else r.stderr[-500:])


def first(a):
    relink_modules.PACKED = PACKED
    relink_modules.mods(PACKED)
    out = os.path.join(a.out, 'game')
    e = relink_modules.relink('1ST', out, pins=(), verbose=True, game=dict(map_dir=out, first=None))
    # FN1ST_0x<old> for every C function of 1ST (sf3.h): its address in the linked 1ST
    with open(os.path.join(out, '1st_map.h'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('/* written by tools/decomp/link_game.py: each of 1ST\'s C functions, by its original address, where the '
                'linked 1ST has it */\n')
        for o, n, _ in e['map']: f.write(f'#define FN1ST_0x{o:08X} 0x{n:08X}\n')
    json.dump(e, open(os.path.join(out, '1ST.json'), 'w'), indent=0)
    return e


def first_map(a):
    e = json.load(open(os.path.join(a.out, 'game', '1ST.json')))
    return {o: n for o, n, _ in e['map']}


def modules(a):
    relink_modules.PACKED = PACKED
    relink_modules.mods(PACKED)
    out = os.path.join(a.out, 'game')
    fmap = first_map(a)
    # the PINs from a scan over this packed build, beside the output (S3's in RELINKED follows another packed build),
    # scanned again when older than the C (relink_modules.scan_pins, 16 Nov 2026)
    pins = relink_modules.scan_pins(out)
    man, bad = [json.load(open(os.path.join(out, '1ST.json')))], {}
    for m in sorted(build_modules.MODULES):
        if m == '1ST': continue
        try:
            man.append(relink_modules.relink(m, out, pins.get(m, ()), game=dict(map_dir=out, first=fmap)))
        except relink_modules.RelinkError as ex:
            bad[m] = str(ex); print(f'{m}: NOT RELINKED: {ex}')
    json.dump(man, open(os.path.join(out, 'manifest.json'), 'w'), indent=0)
    print(f'{len(man)} relinked (1ST included), {len(bad)} not')


def scenes(a):
    """the S3 scene files from the private copy: packed (scenes.py build) and relinked (relink.py --all)"""
    out = os.path.join(a.out, 'scenes_base' if a.base else 'scenes_game')
    os.makedirs(os.path.join(out, 'src'), exist_ok=True)
    cache = os.path.join(a.out, 'scenes_cache')
    if not os.path.exists(os.path.join(cache, 'S3')):        # the shared analysis cache as it is now, a copy of one's own
        shutil.copytree(os.path.join(WORK, 'decomp_build', 'S3', 'scenes', 'cache'), os.path.join(cache, 'S3'))
    extra = dict(SCENES_OUT=out, SCENES_CACHE=cache, SCENES_PACK='1')
    if not a.base:
        shutil.copy2(os.path.join(a.out, 'game', '1st_map.h'), os.path.join(out, 'src', '1st_map.h'))
        extra['HYBRID_EXTRA_CFLAGS'] = '-DGAME_LINKED'
    for cmd in (['scenes.py', 'build'], ['relink.py', '--all', '--disc', 'S3']):
        print('running', ' '.join(cmd), flush=True)
        r = subprocess.run([sys.executable, '-I', os.path.join(COPY, 'tools', 'decomp', cmd[0])] + cmd[1:],
                           capture_output=True, text=True, env=env(extra))
        open(os.path.join(out, cmd[0] + '.log'), 'w', encoding='utf-8').write(r.stdout + r.stderr)
        print('\n'.join((r.stdout + r.stderr).strip().splitlines()[-3:]), flush=True)


def scene_files(folder):
    """{name: path}: each S3 scene file's relinked build where there is one, else its packed hybrid"""
    out = {}
    for o in sorted(glob.glob(os.path.join(ORIGINALS, 'X1*.BIN'))):
        n = os.path.basename(o)
        r, p = os.path.join(folder, 'relink', n), os.path.join(folder, n)
        out[n] = r if os.path.exists(r) else p if os.path.exists(p) else None
    return out


def fix(a):
    """words the scene files keep from the original naming a moved function of 1ST: the new address"""
    fm = first_map(a)
    moved = {o: n for o, n in fm.items() if o != n}
    news = set(fm.values())                     # a word of the C equal to one is a function's new address
    folder = os.path.join(a.out, 'scenes_game')
    lines, total, left_all = [], 0, 0
    for n, p in scene_files(folder).items():
        for path in [x for x in (os.path.join(folder, n), os.path.join(folder, 'relink', n)) if os.path.exists(x)]:
            orig = open(os.path.join(ORIGINALS, n), 'rb').read()
            data = bytearray(open(path, 'rb').read())
            if len(data) != len(orig): sys.exit(f'{path}: not the original\'s size')
            done, left = [], []
            for o in range(0, len(data) - 3, 4):
                v = struct.unpack_from('>I', data, o)[0]
                if v not in moved: continue
                if data[o:o + 4] == orig[o:o + 4]:
                    struct.pack_into('>I', data, o, moved[v]); done.append(o)
                elif v not in news:
                    left.append(o)
            if done: open(path, 'wb').write(data)
            total += len(done); left_all += len(left)
            if done or left:
                lines.append(f'{os.path.relpath(path, folder)}: {len(done)} words updated'
                             + (f' ({" ".join(f"{0x0605E000 + o:08X}" for o in done[:8])})' if done else '')
                             + (f'; {len(left)} words of the C name a moved 1ST function: '
                                + ' '.join(f'{0x0605E000 + o:08X}' for o in left[:8]) if left else ''))
    open(os.path.join(folder, 'fix_1st.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    print(f'{total} words naming 1ST updated, {left_all} words of the compiled C naming a moved 1ST function '
          f'(-> {folder}/fix_1st.txt)')


def effect(a):
    """EFFECT.BIN (the spell and attack effect blocks: SH-2 code loaded per slot to 0x06048D00, ENGINE_NOTES) calls 1ST
    by address: every literal word of its code (a mov.l @(disp,PC)'s, within the 32 KB block) naming a moved function
    of 1ST gets the new address -> DIR/game/EFFECT.BIN (11 Nov 2026: the game link's battles stopped at an address
    error in the first attack, block code calling 1ST's old 0x060124BC). On the original disc those are all the words
    of the file naming a moved function (7,684 of 7,684); nothing else on the disc names 1ST's code but by chance"""
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'disc'))
    import x5lib, iso
    moved = {o: n for o, n in first_map(a).items() if o != n}
    d = iso.Iso(x5lib.DISCS[x5lib.original('S3')])      # the original disc (S3JP; EFFECT.BIN the same on both)
    f = next(x for x in d.walk() if x['name'] == 'EFFECT.BIN')
    data = bytearray(d.read(f['lba'], f['size']))
    lits = set()
    for o in range(0, len(data) - 1, 2):
        w = struct.unpack_from('>H', data, o)[0]
        if w >> 12 == 0xD:
            t = ((o + 4) & ~3) + (w & 0xFF) * 4
            if t + 4 <= len(data) and t // 0x8000 == o // 0x8000: lits.add(t)
    done = other = 0
    for o in range(0, len(data) - 3, 4):
        v = struct.unpack_from('>I', data, o)[0]
        if v not in moved: continue
        if o in lits:
            struct.pack_into('>I', data, o, moved[v]); done += 1
        else:
            other += 1
    open(os.path.join(a.out, 'game', 'EFFECT.BIN'), 'wb').write(data)
    print(f'EFFECT.BIN: {done} literal words naming a moved 1ST function updated, {other} other words left')
    return len(data)


def image(a):
    import x5lib, build_disc
    files, sizes = {}, {}
    if a.base:
        files['1ST.BIN'] = os.path.join(PACKED, '1ST.BIN')
        for m in json.load(open(os.path.join(RELINKED, 'manifest.json'))):
            files[m['module'] + '.BIN'] = os.path.join(RELINKED, m['module'] + '.BIN')
        sc, name = scene_files(os.path.join(a.out, 'scenes_base')), 'base'
    else:
        for m in json.load(open(os.path.join(a.out, 'game', 'manifest.json'))):
            files[m['module'] + '.BIN'] = os.path.join(a.out, 'game', m['module'] + '.BIN')
        sizes['EFFECT.BIN'] = effect(a)
        files['EFFECT.BIN'] = os.path.join(a.out, 'game', 'EFFECT.BIN')
        sc, name = scene_files(os.path.join(a.out, 'scenes_game')), 'game'
    missing = [n for n, p in sc.items() if p is None]
    if missing: sys.exit(f'scene files not built: {missing[:6]}')
    files.update(sc)
    for n, p in files.items():
        o = os.path.join(WORK, 'S3', n) if not n.startswith('X1') else os.path.join(ORIGINALS, n)
        if os.path.getsize(p) != (sizes[n] if n in sizes else os.path.getsize(o)):
            sys.exit(f'{p}: not the original\'s size')
    rel = sum(1 for n, p in sc.items() if os.sep + 'relink' + os.sep in p)
    out = os.path.join(a.out, 'images', name, f'SF3 S3 {name}')
    os.makedirs(os.path.dirname(out), exist_ok=True)
    print(f'{name}: {len(files) - len(sc)} engine files, {len(sc)} scene files ({rel} relinked, {len(sc) - rel} packed)')
    build_disc.build(x5lib.cue(x5lib.original('S3')), out, files, {}, repack=False)   # on S3JP (12 Nov 2026)
    print('image:', out + '.cue')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('step', choices=['prepare', 'first', 'modules', 'scenes', 'fix', 'effect', 'image', 'all'])
    ap.add_argument('--out', default=OUT)
    ap.add_argument('--base', action='store_true', help='scenes / image: the baseline (1ST\'s old addresses)')
    a = ap.parse_args()
    steps = dict(prepare=prepare, first=first, modules=modules, scenes=scenes, fix=fix, effect=effect, image=image)
    if a.step == 'all':
        for s in ('prepare', 'first', 'modules', 'scenes', 'fix', 'image'): steps[s](a)
    else:
        steps[a.step](a)


if __name__ == '__main__':
    main()
