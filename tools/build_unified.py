"""Build the unified test disc: Scenario 3 + SF3X + every portable Scenario 2 scene (bank 2).

    python -I build_unified.py WORK OUT_IMAGE [--s3-src S3_SRC] [--test-roster] [--debug-patch DIR]
                               [--patches DIR] [--steps extract,xlate,retarget,port,sf3x,image]

WORK: a folder outside the repository (receives game data extracted from your discs). OUT_IMAGE:
image prefix to write (OUT_IMAGE.cue and its tracks). The translated discs are the ones named in
tools/text/x5lib.py DISCS (S2 GS-9188 V2.000, S3 GS-9203 V1.001). S3_SRC: the disc build_sf3x.py
reads modules from (default: the translated S3 image).

Steps (each skipped when its output exists, unless named in --steps):
  extract   tools/port/extract.py WORK S3 / S2 (modules, scene files, dialogue banks, file lists)
  xlate     tools/port/xlate.py WORK (S2 -> S3 engine address table)
  retarget  tools/port/retarget.py WORK <every S2 scene file in S2's scene table>
  port      tools/port/port_scenes.py WORK --rows <all S2 rows> --out WORK/port/S2bank
  sf3x      patches/sf3x/build_sf3x.py S3_SRC WORK/build/sf3x --port WORK/port/S2bank/scenes.json
            --patcher WORK/build/stage  (plus --test-roster)
  image     emu/make_image.py <S3 cue> OUT_IMAGE <SF3X Engine (Test Roster)/GS-9203> [debug patch]
            WORK/port/S2bank/mod
In the game: S3 plays as before; campaign.json's portals (scene numbers 0x1C0+) lead into S2's bank
(the test roster build includes test portals 0x1C0 -> S2 Balsamo, 0x1C2 -> a quiet S2 room).
"""
import os, sys, json, struct, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..')
sys.path.insert(0, os.path.join(HERE, 'disc')); sys.path.insert(0, os.path.join(HERE, 'text'))
from iso import Iso
import x5lib

PY = [sys.executable, '-I']


def run(args, cwd=None):
    print('>', ' '.join(os.path.basename(a) if os.path.isabs(a) and a.endswith('.py') else a for a in args), flush=True)
    subprocess.run(PY + args, check=True, cwd=cwd)


def s2_scene_rows():
    """(rows, X1 names) of S2's scene table, without X1BTL99 (an older engine's test battle)."""
    s2 = Iso(x5lib.DISCS['S2']); e = list(s2.walk()); f = {x['name']: x for x in e}; by = {x['dirindex']: x for x in e}
    x002 = s2.read(f['X002.BIN']['lba'], f['X002.BIN']['size'])
    rows, names = [], []
    for k in range(206):
        nm = by.get(struct.unpack_from('>8H', x002, 0x4BD8 + 16 * k)[1], {}).get('name', '')
        if nm.startswith('X1') and nm != 'X1BTL99.BIN':
            rows.append(k)
            if nm not in names: names.append(nm)
    return rows, names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('image')
    ap.add_argument('--s3-src', default=x5lib.DISCS['S3']); ap.add_argument('--test-roster', action='store_true')
    ap.add_argument('--debug-patch'); ap.add_argument('--steps', default='')
    a = ap.parse_args()
    W = os.path.abspath(a.work); force = set(filter(None, a.steps.split(',')))
    port = os.path.join(HERE, 'port')
    need = lambda step, path: step in force or not os.path.exists(path)
    if need('extract', os.path.join(W, 'S2', 'files.json')):
        run([os.path.join(port, 'extract.py'), W, 'S3', x5lib.DISCS['S3']])
        run([os.path.join(port, 'extract.py'), W, 'S2', x5lib.DISCS['S2'], '--base-from', 'S3'])
    if need('xlate', os.path.join(W, 'port', 'xlate_S2_S3.json')):
        run([os.path.join(port, 'xlate.py'), W])
    rows, names = s2_scene_rows()
    if 'retarget' in force or any(not os.path.exists(os.path.join(W, 'port', 'S2', n)) for n in names):
        run([os.path.join(port, 'retarget.py'), W] + names)
    out = os.path.join(W, 'port', 'S2bank')
    if need('port', os.path.join(out, 'scenes.json')):
        run([os.path.join(port, 'port_scenes.py'), W, '--rows', ','.join(map(str, rows)), '--fallback-row', '62', '--out', out])
    stage = os.path.join(W, 'build', 'stage')
    if need('sf3x', os.path.join(stage, 'SF3X Engine' + (' Test Roster' if a.test_roster else ''))):
        os.makedirs(stage, exist_ok=True)
        sf3x = os.path.join(ROOT, 'patches', 'sf3x')
        run([os.path.join(sf3x, 'build_sf3x.py'), a.s3_src, os.path.join(W, 'build', 'sf3x'), os.path.join(sf3x, 'items_ext.json'),
             '--patcher', stage, '--port', os.path.join(out, 'scenes.json')] + (['--test-roster'] if a.test_roster else []), cwd=sf3x)
    if 'image' in force or not os.path.exists(a.image + '.cue'):
        mods = [os.path.join(stage, 'SF3X Engine' + (' Test Roster' if a.test_roster else ''), 'GS-9203')]
        if a.debug_patch: mods.append(a.debug_patch)
        mods.append(os.path.join(out, 'mod'))
        cue = os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue'
        run([os.path.join(ROOT, 'emu', 'make_image.py'), cue, a.image] + mods)
    print('unified test disc:', a.image + '.cue')


if __name__ == '__main__':
    main()
