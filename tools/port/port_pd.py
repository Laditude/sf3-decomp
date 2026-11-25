"""The port of the Premium Disc for the PD Standalone builds, made from the player's discs into a work folder (O82,
25 Nov 2026): port_for_banks.py's steps for the PD, written beside it so that the S1 and S2 ports' stamps (a content hash
over port_for_banks.py and what it runs) stay as they are.

    python -I port_pd.py WORK

WORK: a folder of the run's own. Steps as build_unified.py ran them for the PD (--src PD, fallback row 0, the file ids from
S3's count + 638: the PD's files are 1824-2031 on the merged directory, after Scenario 2's), then the checks and the stamp
(tools/cachestamp.py) port_for_banks.py gives S1 and S2:

    extract.py WORK S3, PD     modules, scene files, text banks, file lists    WORK/S3, PD
    xlate.py WORK --src PD     the engine address table                        WORK/port/xlate_PD_S3.json
    retarget.py WORK --src PD  every scene file of the PD's scene table        WORK/port/PD
    port_scenes.py WORK --src PD   the bank's files and rows                   WORK/port/PDbank
    map_check.py
    scenes.originals('S3'), ('PD')   the scene files' originals                WORK/S3/scenes, WORK/decomp_build/PD/originals
"""
import os, sys, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import port_for_banks as pb
from port_for_banks import run, TOOLS, x5lib, bu, Iso

FALLBACK = '0'
BASE_AFTER = 638                                  # S2's files before the PD's on the merged directory (1186 -> 1824)


def main():
    if len(sys.argv) != 2: sys.exit(__doc__)
    W = os.path.abspath(sys.argv[1])
    port = os.path.join(TOOLS, 'port')
    for t in ('S3', 'PD'):
        if not os.path.exists(os.path.join(W, t, 'files.json')):
            run([os.path.join(port, 'extract.py'), W, t, x5lib.DISCS[t]] + ([] if t == 'S3' else ['--base-from', 'S3']))
    iso = Iso(x5lib.DISCS['S3'])
    files = {e['name']: e for e in iso.walk()}
    for n in pb.S3_FILES:
        if n in files: open(os.path.join(W, 'S3', n), 'wb').write(iso.read(files[n]['lba'], files[n]['size']))
    if not os.path.exists(os.path.join(W, 'port', 'xlate_PD_S3.json')):
        run([os.path.join(port, 'xlate.py'), W, '--src', 'PD'])
    base = max(e['dirindex'] for e in files.values()) + 1 + BASE_AFTER
    rows, names = bu.scene_rows('PD')
    run([os.path.join(port, 'retarget.py'), W, '--src', 'PD'] + names)
    out = os.path.join(W, 'port', 'PDbank')
    run([os.path.join(port, 'port_scenes.py'), W, '--src', 'PD', '--rows', ','.join(map(str, rows)),
         '--fallback-row', FALLBACK, '--base-count', str(base), '--out', out])
    run([os.path.join(TOOLS, 'data', 'map_check.py'), os.path.join(out, 'mod')])
    # (sprite_check.py has a leader per scenario for S1 and S2 only: no PD check, as build_unified.py ran none)
    env = dict(os.environ, SF3_WORK=W, SF3_ALLOW_STALE='1')     # (the folder is being made: stamped below)
    code = ('import sys; sys.path.insert(0, %r); import scenes; scenes.originals("S3"); scenes.set_disc("PD"); '
            'scenes.originals("PD")' % os.path.join(TOOLS, 'decomp'))
    subprocess.run([sys.executable, '-I', '-c', code], check=True, env=env)
    import cachestamp
    cachestamp.write(out, 'port', x5lib.DISCS)
    print(f'PD: port written to {out}', flush=True)


if __name__ == '__main__':
    main()
