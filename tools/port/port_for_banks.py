"""The port of Scenario 1 or 2 for the Definitive Standalone builds, made from the player's discs into a work folder
(22 Nov 2026; tools/builder/workdisc.py runs it for the builder).

    python -I port_for_banks.py WORK S1|S2

WORK: a folder of the run's own (it receives game data read from the discs, never the repository). The discs are the
ones tools/text/x5lib.py names: the player's, when SF3_DISCS gives them (the builder does). The steps are the ones
tools/build_unified.py ran for the project's own ports, with the same arguments:

    extract.py WORK S3, S1, S2        modules, scene files, text banks, file lists            WORK/S3, S1, S2
    xlate.py WORK --src SCEN          the engine address table                               WORK/port/xlate_<S>_S3.json
    s1layout.py WORK                  (S1) the scene files in S3's layout                     WORK/S1/X1S3
    retarget.py WORK --src SCEN ...   every scene file of the scenario's scene table          WORK/port/<S>
    port_scenes.py WORK --src SCEN    the bank's files and rows                              WORK/port/<S>bank
    map_check.py, sprite_check.py     the bank's maps load; its field scenes' actors find their sprites (else stop)

Nothing here holds game data of its own: every file is read from the discs and written to WORK. The file ids the port
files are numbered from (--base-count) follow the project's ports: S3's file count for Scenario 2, and for Scenario 1
the files of Scenario 2's port and the Premium Disc's before it (BASE_AFTER), as build_unified.py numbered them.

The other part of a disc's content the builds read, S3's ITEM_CG.DAT (the items' icons), is written beside the
modules as WORK/S3/ITEM_CG.DAT.
"""
import os, sys, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.normpath(os.path.join(HERE, '..'))
sys.path.insert(0, TOOLS); sys.path.insert(0, os.path.join(TOOLS, 'disc')); sys.path.insert(0, os.path.join(TOOLS, 'text'))
import build_unified as bu
import x5lib
from iso import Iso

FALLBACK = {'S1': '128', 'S2': '62'}              # the fallback rows build_unified.py used
BASE_AFTER = {'S2': 0, 'S1': 639 + 207}           # files the ports before it added (S2's 639, the PD's 207): 1186 -> 2032
S3_FILES = ('ITEM_CG.DAT',)                       # S3 files besides the modules, scene files and text banks the builds read


def run(args):
    print('>', ' '.join(os.path.basename(a) if os.path.isabs(a) and a.endswith('.py') else a for a in args), flush=True)
    subprocess.run([sys.executable, '-I'] + args, check=True)


def main():
    if len(sys.argv) != 3 or sys.argv[2] not in FALLBACK: sys.exit(__doc__)
    W, tag = os.path.abspath(sys.argv[1]), sys.argv[2]
    port = os.path.join(TOOLS, 'port')
    for t in ('S3', 'S1', 'S2'):
        if not os.path.exists(os.path.join(W, t, 'files.json')):
            run([os.path.join(port, 'extract.py'), W, t, x5lib.DISCS[t]] + ([] if t == 'S3' else ['--base-from', 'S3']))
    iso = Iso(x5lib.DISCS['S3'])
    files = {e['name']: e for e in iso.walk()}
    for n in S3_FILES:
        if n in files: open(os.path.join(W, 'S3', n), 'wb').write(iso.read(files[n]['lba'], files[n]['size']))
    if not os.path.exists(os.path.join(W, 'port', f'xlate_{tag}_S3.json')):
        run([os.path.join(port, 'xlate.py'), W, '--src', tag])
    base = max(e['dirindex'] for e in files.values()) + 1 + BASE_AFTER[tag]
    rows, names = bu.scene_rows(tag)
    if tag == 'S1':
        run([os.path.join(port, 's1layout.py'), W])
        names = [n for n in names if os.path.exists(os.path.join(W, 'S1', 'X1S3', n))]
    run([os.path.join(port, 'retarget.py'), W, '--src', tag] + names)
    out = os.path.join(W, 'port', f'{tag}bank')
    run([os.path.join(port, 'port_scenes.py'), W, '--src', tag, '--rows', ','.join(map(str, rows)),
         '--fallback-row', FALLBACK[tag], '--base-count', str(base), '--out', out])
    # every map the bank holds must load on S3's engine without leaving its backdrop buffer (tools/data/map_check.py:
    # x006's backdrop chunks inside the file, each decoding to at most 64 KB); a map that doesn't stops the port here
    run([os.path.join(TOOLS, 'data', 'map_check.py'), os.path.join(out, 'mod')])
    # every actor a ported field scene places must find its sprite on S3's engine as it does on the source's
    # (tools/data/sprite_check.py: the sheets and character sets the scene loads; O60, S2's epilogue): one that doesn't
    # stops the port here
    run([os.path.join(TOOLS, 'data', 'sprite_check.py'), out, '--src', tag, '--work', W])
    # the scene files' originals as scenes.py reads them (S3's from the disc to WORK/S3/scenes; the scenario's from the
    # port, with the translation's changes undone, to WORK/decomp_build/<S>/originals): the bank step reads their index
    # even when a build's scene files come from the builder's cache
    env = dict(os.environ, SF3_WORK=W, SF3_ALLOW_STALE='1')     # (the folder is being made: stamped below, after this step)
    code = ('import sys; sys.path.insert(0, %r); import scenes; scenes.originals("S3"); scenes.set_disc(%r); '
            'scenes.originals(%r)' % (os.path.join(TOOLS, 'decomp'), tag, tag))
    subprocess.run([sys.executable, '-I', '-c', code], check=True, env=env)
    # the stamp (tools/cachestamp.py): the commit of the tools and the discs this folder was made by; a build that reads
    # the dev's Work folder (SF3_WORK_COPIES=1, the nightly) stops when the tools changed since
    import cachestamp
    cachestamp.write(out, 'port', x5lib.DISCS)
    print(f'{tag}: port written to {out}', flush=True)


if __name__ == '__main__':
    main()
