"""Disc images of the decomp (F2b, 9 Nov 2026). S3: the original S3 disc (S3JP since 12 Nov 2026) with 1ST, the 31 engine modules and the 169
scene files replaced by their builds. S1, S2, PD (--disc, 9 Nov 2026): the unified image (Work/images/unified131)
with that disc's scene files (its bank files, decomp_build/<D>/originals/index.json) replaced; the engine is the
unified image's. Modules: the packed hybrids (tools/decomp/build_modules.py --pack --pack-keep). Scene files: the
normally linked one (tools/decomp/relink.py) where its test passed, else the packed hybrid (tools/decomp/scenes.py,
SCENES_PACK=1). Every file keeps its size, so the disc's layout stays.

    python -I tools/decomp/decomp_image.py [--disc D] [--out PREFIX] [--no-relinked] [--original NAMES] [--test]
                                           [--stage-only] [--modules DIR] [--scenes DIR] [--file NAME=PATH]
                                           [--film NAME=PATH] [--add NAME=PATH] [--title-column]

Stages the scene files in <scene build>/image (--test: image_test): packed hybrids with their reports, relinked ones
without. Then writes PREFIX.cue and its tracks with tools/disc/build_disc.py (default Work/build/decomp_<D>/SF3 <D>
decomp; --test Work/build/decomp_<D>_test/SF3 <D> scenes test).
A relinked file counts as passed when its pre-load lockstep log (<build>/relink/lockstep_preload/FILE.txt:
emu/scene_lockstep.py --preload run on a --test image with SCENES_OUT=<build>/relink) is newer than the file and ends
"N states, 0 with different logic" (9 Nov 2026: not the lockstep that installs the file into a state saved with it
loaded: its verdict let runs that stopped pass as slower, and S2's states were saved inside the files).
--scenes DIR (13 Nov 2026, the builder's options builds): scene files rebuilt with options on (X1*.BIN, packed
hybrids with their reports, or (26 Nov 2026) relinked ones with their .map where the packed build kept functions
original); a file there replaces the project's relinked or packed one, the others stay as above.
--test: every relinked file, tested or not, the others packed, and no engine module replaced (a difference is the
scene files'): the image emu/scene_lockstep.py --preload tests relinked files on.
--add NAME=PATH (16 Nov 2026, the builder's specials block _SPBK.BIN): a file added after the disc's own (file 1186 on
S3); its id is printed before the image is written (build_disc.added_ids). Without it the image is as before.
--file NAME=PATH: a disc file replaced by one of the same size (refused otherwise, 15 Nov 2026 review). --film NAME=PATH
(26 Nov 2026, compact-films): a film (.CPK) replaced by one of any size (check_film says why that is safe).
--title-column (15 Dec 2026, R6 P27; the switch FIX_TITLE_COLUMN): S3's title picture LOGO.SPR with each row's dot 0 as dot 1
(tools/disc/title_logo.py), made from the image's own file (after the files above and the translation's English ones).
"""
import os, re, sys, glob, json, shutil, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [os.path.join(ROOT, 'tools', 'disc'), os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'emu')]
from paths import WORK
import x5lib

SCENES = os.path.join(WORK, 'decomp_build', 'S3', 'scenes')
MODULES = os.path.join(WORK, 'decomp_build', 'S3', 'modules_packed')
ORIGINALS = os.path.join(WORK, 'S3', 'scenes')
OVERLAY = None                                                # --scenes: a folder of rebuilt scene files that win
UNIFIED = os.path.join(WORK, 'images', 'unified131')          # the image S1, S2 and the PD's scenes run in


def set_disc(disc, test=False):
    """points SCENES and ORIGINALS at DISC's; returns (the base image's cue, {X1 name: its name on that disc}). S3: the
    original disc (S3JP, 12 Nov 2026: docs/TRANSLATION_CHANGES.md); a test image (TEST) the image the saved-state
    test corpus was made on (x5lib.TEST_DISC: the translated S3 image until the corpus is remade), whose layout the
    states' cached file directory needs (the scene files are the same on both)"""
    global SCENES, ORIGINALS
    SCENES = os.environ.get('SCENES_OUT') or os.path.join(WORK, 'decomp_build', disc, 'scenes')     # (SCENES_OUT: a build kept elsewhere)
    if disc == 'S3':
        ORIGINALS = os.path.join(WORK, 'S3', 'scenes')
        return x5lib.cue(x5lib.TEST_DISC if test else x5lib.original('S3')), {}
    ORIGINALS = os.path.join(WORK, 'decomp_build', disc, 'originals')
    index = json.load(open(os.path.join(ORIGINALS, 'index.json')))
    return UNIFIED + '.cue', {n: os.path.basename(v['file'].replace('\\', '/')) for n, v in index.items()}


def relink_passed(name):
    """the relinked file, if its pre-load lockstep passed on these bytes; else None"""
    f, log = os.path.join(SCENES, 'relink', name), os.path.join(SCENES, 'relink', 'lockstep_preload', name + '.txt')
    if not (os.path.exists(f) and os.path.exists(log)) or os.path.getmtime(log) < os.path.getmtime(f): return None
    last = open(log, encoding='utf-8', errors='replace').read().strip().splitlines()[-1:]
    return f if last and re.fullmatch(r'\d+ states, 0 with different logic', last[0]) else None


def kept_original(path):
    """the packed build at PATH keeps functions as the original's code (its report says "kept original")"""
    return os.path.exists(path + '.txt') and 'kept original (no place)' in open(path + '.txt', encoding='utf-8', errors='replace').read()


def is_grown(path):
    """a relinked file that goes on past the original's end (relink.py GROW: its map's "grown:" line)"""
    return os.path.exists(path + '.map') and '\ngrown: ' in open(path + '.map', encoding='utf-8', errors='replace').read()


def grown(name, img):
    """NAME relinked by tools/decomp/relink.py from the same packed build (its source and report in SCENES) into
    IMG/relink_kept/, or None where it can't be (24 Nov 2026: no function kept original on an image; the 7 battle files
    whose C outgrew their region go on past their end, relink.py GROW)"""
    if HERE not in sys.path: sys.path.insert(0, HERE)  # (run through tools/builder/run_decomp_image.py too)
    import relink
    out = os.path.join(img, 'relink_kept', name)
    try:
        relink.relink(name, DISC, out)
    except (SystemExit, Exception) as e:
        print(f'{name}: kept functions original, not relinked: {e}')
        return None
    return out


DISC = 'S3'


def stage(relinked=True, original=(), every=False, img=None):
    """{X1 name: path} of the scene files, staged in SCENES/image (or IMG); (relinked names, packed names).
    ORIGINAL: names left as the disc has them (a build under investigation); EVERY: every relinked file, tested or
    not (a test image)"""
    img = img or os.path.join(SCENES, 'image')
    os.makedirs(img, exist_ok=True)
    for p in glob.glob(os.path.join(img, 'X1*.BIN')) + glob.glob(os.path.join(img, 'X1*.BIN.txt')):
        os.remove(p)                                # the last staging (its test logs, in folders, stay)
    out, rel, pk = {}, [], []
    for o in sorted(glob.glob(os.path.join(ORIGINALS, 'X1*.BIN'))):
        n = os.path.basename(o)
        if n in original: continue
        r = relink_passed(n) if relinked and not every else None
        if every and os.path.exists(os.path.join(SCENES, 'relink', n)): r = os.path.join(SCENES, 'relink', n)
        if OVERLAY and os.path.exists(os.path.join(OVERLAY, n)):     # (26 Nov 2026: a relinked one carries its .map,
            src = os.path.join(OVERLAY, n)                            # recipes.relink_scene)
            r = src if os.path.exists(src + '.map') else None
        else: src = r or os.path.join(SCENES, n)
        if not os.path.exists(src): sys.exit(f'{n}: no build')
        if not r and relinked and not every and src == os.path.join(SCENES, n) and kept_original(src):    # (24 Nov 2026, O17) a packed build keeping functions original:
            g = grown(n, img)                            # relinked instead, grown past its end where its C needs it
            if g: r = src = g
        if os.path.getsize(src) != os.path.getsize(o) and not (os.path.getsize(src) > os.path.getsize(o) and is_grown(src)):
            sys.exit(f'{n}: {os.path.getsize(src)} bytes, the original {os.path.getsize(o)}')
        shutil.copy2(src, os.path.join(img, n))
        if not r and os.path.exists(src + '.txt'): shutil.copy2(src + '.txt', os.path.join(img, n + '.txt'))
        (rel if r else pk).append(n)
        out[n] = os.path.join(img, n)
    return out, rel, pk


def sound_driver(track1, switches, work):
    """SOUND.ENV built from decomp/drv68k with SWITCHES on (tools/drv68k/build_driver.py), from the base image's own
    SOUND.ENV (TRACK1: its track 1 file); returns the built file's path"""
    import subprocess
    os.makedirs(work, exist_ok=True)
    iso, ents = x5lib.disc_files(track1)
    e = next((e for e in ents if e['name'].upper().split(';')[0] == 'SOUND.ENV'), None)
    if e is None: sys.exit('the base image has no SOUND.ENV')
    src, out = os.path.join(work, 'SOUND.ENV.orig'), os.path.join(work, 'SOUND.ENV')
    open(src, 'wb').write(iso.read(e['lba'], e['size']))
    if os.environ.get('SF3_DATA_ONLY') == '1':              # (dataonly.py) the 68K driver is code: the original's file stands for it
        import shutil
        shutil.copyfile(src, out)
        return out
    tool = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'drv68k', 'build_driver.py')
    r = subprocess.run([sys.executable, '-I', tool, src, out, '--work', os.path.join(work, 'build'), '--opt', ','.join(switches)])
    if r.returncode or not os.path.isfile(out): sys.exit('building the sound driver failed')
    if os.path.getsize(out) != e['size']: sys.exit('the built SOUND.ENV is not the original\'s size')
    return out


def check_file_size(track1, name, path):
    """exits unless the file at PATH is the size of the base image's file NAME (the image is built with repack off: a
    larger file would run over the next file's sectors)"""
    iso, ents = x5lib.disc_files(track1)
    e = next((e for e in ents if e['name'].upper().split(';')[0] == name.strip().upper()), None)
    if e is None: sys.exit(f'--file {name}: the base image has no such file')
    if os.path.getsize(path) != e['size']:
        sys.exit(f'--file {name}: {os.path.getsize(path)} bytes, the disc file {e["size"]} (the image is not repacked)')


def check_film(track1, name):
    """(26 Nov 2026, compact-films) exits unless NAME is a film (.CPK) of the base image. A film may have any size: the
    players (X002's export 71 -> X009, X1ENDING -> X049) open it by file id and read the size the directory gives
    (ENGINE_NOTES, the films), and build_disc keeps a smaller file in its place and moves a larger one to Track 1's end
    (with --layout every file is placed again, without gaps). S3's ending is the one film read at fixed offsets: a
    re-encoded F33ED.CPK needs X1ENDING built with its offsets (films.end_flags), which --file's check can't see either"""
    n = name.strip().upper()
    if not n.endswith('.CPK'): sys.exit(f'--film {name}: not a film (.CPK); other files go through --file (same size)')
    iso, ents = x5lib.disc_files(track1)
    if not any(e['name'].upper().split(';')[0] == n for e in ents): sys.exit(f'--film {name}: the base image has no such file')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--disc', default='S3', help='S3 (default), or S1, S2, PD in the unified image')
    ap.add_argument('--out', help='PREFIX of the image (default Work/build/decomp_<D>/SF3 <D> decomp)')
    ap.add_argument('--no-relinked', action='store_true', help='packed hybrids for every scene file')
    ap.add_argument('--modules', help='DIR of the packed engine modules + manifest.json (default '
                    'Work/decomp_build/S3/modules_packed); a build with options on passes a merged folder')
    ap.add_argument('--scenes', help='DIR of scene files rebuilt with options on (X1*.BIN): they replace the project ones')
    ap.add_argument('--stage-only', action='store_true', help='stage the scene files, no image')
    ap.add_argument('--original', default='', help='NAME[,NAME...]: scene files left as the disc has them')
    ap.add_argument('--test', action='store_true', help='a test image: every relinked file, tested or not, the others '
                    'packed, no engine module replaced (so a difference is the scene files\'); staged in <build>/image_test')
    ap.add_argument('--sound-switches', default='', help='NAME[,NAME...]: FIX_SND_* switches; the sound driver (SOUND.ENV) '
                    'is built from decomp/drv68k with them on (tools/drv68k/build_driver.py, from the base image\'s own '
                    'SOUND.ENV) and replaces the disc\'s')
    ap.add_argument('--file', action='append', default=[], help='NAME=PATH: a disc file replaced by PATH (same size, e.g. '
                    'EFFECT.BIN rebuilt with switches on)')
    ap.add_argument('--bigger', action='append', default=[], help='NAME=PATH (1 Dec 2026, core-pd): a disc file (not a film) replaced '
                    'by PATH of any size: a data file that gained a sector (tools/data/pd_art.py: CBF01.CHP); build_disc keeps a '
                    'smaller file in its place and moves a larger one to the end of the track, or with --layout places every file again')
    ap.add_argument('--film', action='append', default=[], help='NAME=PATH (26 Nov 2026): a film (.CPK) replaced by PATH of '
                    'any size (another disc\'s film in S3\'s place, a compact copy, No FMV\'s placeholder: tools/disc/films.py '
                    'placement)')
    ap.add_argument('--layout', action='store_true', help='P13 (25 Nov 2026): the files placed where their reads happen '
                    '(tools/disc/layout.py; the base order, a grown file in its place); without it a grown file goes to the end')
    ap.add_argument('--item-text', default='', help='the text step (24 Nov 2026, tools/text/item_text.py): "icons" (the '
                    'element icon block in every text bank: RESISTANCE_ICONS) or 1 / 2 (WEAPON_TEXT: the item descriptions '
                    'shortened, the block too); each bank within its sectors')
    ap.add_argument('--s1-disc', help='the Scenario 1 disc (.cue) the element icons are read from (default the player\'s '
                    'S1, tools/text/x5lib.py DISCS)')
    ap.add_argument('--title-column', action='store_true', help='(15 Dec 2026, R6 P27; FIX_TITLE_COLUMN) S3\'s title picture '
                    'LOGO.SPR with each row\'s dot 0 as dot 1 (tools/disc/title_logo.py), from the image\'s own file')
    ap.add_argument('--add', action='append', default=[], help='NAME=PATH: a file added after the disc\'s own (a name '
                    'that sorts after them, e.g. _SPBK.BIN, the specials block); its file id is printed ("NAME: added as '
                    'file N", build_disc.added_ids)')
    a = ap.parse_args()
    global MODULES, OVERLAY
    if a.modules: MODULES = os.path.abspath(a.modules)
    if a.scenes: OVERLAY = os.path.abspath(a.scenes)
    disc = a.disc.upper()
    cue, names = set_disc(disc, a.test)
    global DISC
    DISC = disc
    orig = {x.strip().upper() + ('' if x.strip().upper().endswith('.BIN') else '.BIN') for x in a.original.split(',') if x.strip()}
    a.out = a.out or (os.path.join(WORK, 'build', f'decomp_{disc}_test', f'SF3 {disc} scenes test') if a.test
                      else os.path.join(WORK, 'build', f'decomp_{disc}', f'SF3 {disc} decomp'))
    # (13 Dec 2026, review) an image's scene files staged in a folder of its own (PREFIX.scenes, deleted once the image is written), not
    # in the shared SCENES/image, where two builds at once took each other's files; --stage-only keeps SCENES/image
    own = None if a.test or a.stage_only else a.out + '.scenes'
    if own: shutil.rmtree(own, ignore_errors=True)
    staged, rel, pk = stage(not a.no_relinked, orig, a.test, os.path.join(SCENES, 'image_test') if a.test else own)
    files = {names.get(n, n): p for n, p in staged.items()}
    man = [] if a.test or disc != 'S3' else json.load(open(os.path.join(MODULES, 'manifest.json')))
    for m in man:
        n = m['module'] + '.BIN'
        p = os.path.join(MODULES, n)
        if os.path.exists(p + '.ovl'): sys.exit(f'{n}: an overflow file (not a packed build)')
        # (x018room, 25 Nov 2026) a relinked module whose code needed its extension (relink_modules.EXT: X018) is longer;
        # build_disc moves a file that outgrew its sectors to the track's end
        if os.path.getsize(p) != os.path.getsize(os.path.join(WORK, 'S3', n)) and not (m.get('ext') and os.path.getsize(p) == m['size']):
            sys.exit(f'{n}: not the original\'s size')
        files[n] = p
    print(f'{disc} scene files: {len(rel)} relinked, {len(pk)} packed, {len(orig)} original ({" ".join(sorted(orig))}); '
          f'modules: {len(man)} ({sum(1 for m in man if m.get("relinked"))} relinked, the others packed)')
    import build_disc
    snd = [n.strip() for n in a.sound_switches.split(',') if n.strip()]
    if snd:
        files['SOUND.ENV'] = sound_driver(build_disc.parse_cue(cue)[0]['file'], snd, a.out + '.sound')
        print(f'sound driver: built from its C with {", ".join(snd)} on')
    for x in a.file:
        n, _, p = x.partition('=')
        if not n or not os.path.isfile(p): sys.exit(f'--file {x}: NAME=PATH of an existing file')
        check_file_size(build_disc.parse_cue(cue)[0]['file'], n, p)
        files[n.strip().upper()] = os.path.abspath(p)
        print(f'{n.strip().upper()}: replaced by {p}')
    for x in a.bigger:
        n, _, p = x.partition('=')
        if not n or not os.path.isfile(p): sys.exit(f'--bigger {x}: NAME=PATH of an existing file')
        iso, ents = x5lib.disc_files(build_disc.parse_cue(cue)[0]['file'])
        if not any(e['name'].upper().split(';')[0] == n.strip().upper() for e in ents): sys.exit(f'--bigger {n}: the base image has no such file')
        files[n.strip().upper()] = os.path.abspath(p)
        print(f'{n.strip().upper()}: replaced by {p} ({os.path.getsize(p):,} bytes)')
    for x in a.film:
        n, _, p = x.partition('=')
        if not n or not os.path.isfile(p): sys.exit(f'--film {x}: NAME=PATH of an existing file')
        check_film(build_disc.parse_cue(cue)[0]['file'], n)
        files[n.strip().upper()] = os.path.abspath(p)
        print(f'{n.strip().upper()}: replaced by the film {p} ({os.path.getsize(p):,} bytes)')
    if a.item_text:
        import item_text                            # the text banks: each may grow within its sectors (in place)
        banks, rep = item_text.image_banks(cue, a.item_text, a.out + '.text', a.s1_disc)
        files.update(banks)
        print('\n'.join(rep))
    import rename_names                             # Rename characters (1 Dec 2026): the names of SF3_RENAMES in S3's room text, X5DREAM
    names = rename_names.env_names()
    if names:
        data = open(files['X5DREAM.BIN'], 'rb').read() if 'X5DREAM.BIN' in files else rename_names._x5dream(cue)
        new, rep = rename_names.apply(data, names)
        print(*rep, sep='\n')
        if new != data:
            os.makedirs(a.out + '.rename', exist_ok=True)
            files['X5DREAM.BIN'] = os.path.join(a.out + '.rename', 'X5DREAM.BIN')
            open(files['X5DREAM.BIN'], 'wb').write(new)
    add = {}
    for x in a.add:
        n, _, p = x.partition('=')
        if not n or not os.path.isfile(p): sys.exit(f'--add {x}: NAME=PATH of an existing file')
        add[n.strip().upper()] = os.path.abspath(p)
    # (9 Dec 2026) the base is the original disc; when the translation's Patches folder is linked and the disc is an original it has patches
    # for, x5lib.DISCS[disc] is the folder of its English files (tools/disc/patch_view.py): the files the translation changes (the text
    # banks, the modules' and scenes' text) go in as the base's, unless this build sets the file itself (the lines above)
    view = x5lib.DISCS.get(disc)
    if view and x5lib.is_folder(view) and not x5lib.is_folder(build_disc.parse_cue(cue)[0]['file']):
        import patch_view
        ov = {n: p for n, p in patch_view.patched_files(view).items() if n not in files}
        files.update(ov)
        print(f'{disc}: {len(ov)} files of the English files made from the Patches folder added to the original base ({view})')
    if a.title_column:                              # (15 Dec 2026, R6 P27; FIX_TITLE_COLUMN, tools/disc/title_logo.py) S3's title picture with
        import title_logo                           # each row's dot 0 as dot 1, made from the image's own LOGO.SPR: this build's, the English
        n = title_logo.NAME                         # one (the lines above), else the base's; written beside the staged scene files (deleted
        if disc != 'S3': sys.exit('--title-column: S3\'s title picture (the S3 image only)')    # with them once the image is written)
        if n in files:
            data = open(files[n], 'rb').read()
        else:
            iso, ents = x5lib.disc_files(build_disc.parse_cue(cue)[0]['file'])
            e = next((e for e in ents if e['name'].upper().split(';')[0] == n), None)
            if e is None: sys.exit(f'--title-column: the base image has no {n}')
            data = iso.read(e['lba'], e['size'])
        try:
            files[n], line = title_logo.write(data, os.path.join(own, '_title') if own else a.out + '.title')
        except ValueError as ex:
            sys.exit(f'--title-column: {ex}')
        print(line)
    # (10 Dec 2026, jf1; tools/builder/jpfont.py) the Japanese English text font: SF3_JP_FONT names the player's JP block (the builder makes it from
    # the Japanese disc); every English text bank of the image, the ones above and the base's own, gets its base font block replaced (same size)
    jpf = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'builder')
    sys.path.insert(0, os.path.abspath(jpf))
    import jpfont
    block = jpfont.load_block()
    if block is not None:
        n, rep = jpfont.apply_to_files(files, a.out + '.jpfont', block, build_disc.parse_cue(cue)[0]['file'])
        print(*rep, sep='\n')
    for n, i in (build_disc.added_ids(cue, list(add)) if add else {}).items():
        print(f'{n}: added as file {i}')
    if a.stage_only: return
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    build_disc.build(cue, a.out, files, add, repack=False, layout=a.layout)
    if own: shutil.rmtree(own, ignore_errors=True)
    print(f'image: {a.out}.cue')


if __name__ == '__main__':
    main()
