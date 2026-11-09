"""A playable S3 image of the decomp (F2b, 9 Nov 2026): the player's S3 disc with 1ST, the 31 engine modules and the
169 scene files replaced by their builds. Modules: the packed hybrids (tools/decomp/build_modules.py --pack
--pack-keep). Scene files: the normally linked one (tools/decomp/relink.py) where its lockstep passed, else the
packed hybrid (tools/decomp/scenes.py, SCENES_PACK=1). Every file keeps its size, so the disc's layout stays.

    python -I tools/decomp/decomp_image.py [--out PREFIX] [--no-relinked] [--stage-only]

Stages the scene files in <S3 scene build>/image: packed hybrids with their reports, relinked ones without, as
emu/system_lockstep.py installs them (SCENES_OUT=<that folder>, --modules <packed modules>). Then writes
PREFIX.cue and its tracks with tools/disc/build_disc.py (default Work/build/decomp_S3/SF3 S3 decomp).
A relinked file counts as passed when its lockstep log (<build>/relink/lockstep/FILE.txt, scene_lockstep run with
SCENES_OUT=<build>/relink) is newer than the file, ends "N states, 0 with different logic", and installed the whole
file (no state "saved inside" it: lockstep then leaves that function's range original, which in a relinked layout
holds other functions' code).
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


def relink_passed(name):
    """the relinked file, if its lockstep passed on these bytes; else None"""
    f, log = os.path.join(SCENES, 'relink', name), os.path.join(SCENES, 'relink', 'lockstep', name + '.txt')
    if not (os.path.exists(f) and os.path.exists(log)) or os.path.getmtime(log) < os.path.getmtime(f): return None
    text = open(log, encoding='utf-8', errors='replace').read()
    last = text.strip().splitlines()[-1:]
    # a state saved with the file's code running (its words on the stack) has part of the file left original
    # (lockstep.install): for a relinked file, whose functions sit elsewhere, that run tests a mix, not the file
    if 'saved inside' in text: return None
    return f if last and re.fullmatch(r'\d+ states, 0 with different logic', last[0]) else None


def stage(relinked=True):
    """{disc name: path} of the scene files, staged in SCENES/image; (relinked names, packed names)"""
    img = os.path.join(SCENES, 'image')
    os.makedirs(img, exist_ok=True)
    for p in glob.glob(os.path.join(img, 'X1*.BIN')) + glob.glob(os.path.join(img, 'X1*.BIN.txt')):
        os.remove(p)                                # the last staging (its test logs, in folders, stay)
    out, rel, pk = {}, [], []
    for o in sorted(glob.glob(os.path.join(ORIGINALS, 'X1*.BIN'))):
        n = os.path.basename(o)
        r = relink_passed(n) if relinked else None
        src = r or os.path.join(SCENES, n)
        if not os.path.exists(src): sys.exit(f'{n}: no build')
        if os.path.getsize(src) != os.path.getsize(o): sys.exit(f'{n}: {os.path.getsize(src)} bytes, the original {os.path.getsize(o)}')
        shutil.copy2(src, os.path.join(img, n))
        if not r and os.path.exists(src + '.txt'): shutil.copy2(src + '.txt', os.path.join(img, n + '.txt'))
        (rel if r else pk).append(n)
        out[n] = os.path.join(img, n)
    return out, rel, pk


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=os.path.join(WORK, 'build', 'decomp_S3', 'SF3 S3 decomp'))
    ap.add_argument('--no-relinked', action='store_true', help='packed hybrids for every scene file')
    ap.add_argument('--stage-only', action='store_true', help='stage the scene files, no image')
    a = ap.parse_args()
    files, rel, pk = stage(not a.no_relinked)
    man = json.load(open(os.path.join(MODULES, 'manifest.json')))
    for m in man:
        n = m['module'] + '.BIN'
        p = os.path.join(MODULES, n)
        if os.path.exists(p + '.ovl'): sys.exit(f'{n}: an overflow file (not a packed build)')
        if os.path.getsize(p) != os.path.getsize(os.path.join(WORK, 'S3', n)): sys.exit(f'{n}: not the original\'s size')
        files[n] = p
    print(f'scene files: {len(rel)} relinked, {len(pk)} packed; modules: {len(man)} packed (staged in '
          f'{os.path.join(SCENES, "image")})')
    if a.stage_only: return
    import build_disc
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    build_disc.build(os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue', a.out, files, {}, repack=False)
    print(f'image: {a.out}.cue')


if __name__ == '__main__':
    main()
