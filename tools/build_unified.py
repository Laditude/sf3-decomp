"""Build the unified test disc: Scenario 3 + SF3X + every portable Scenario 2 (bank 2), Premium Disc
(bank 3) and Scenario 1 field scene (bank 1, docs/PORT_S1.md).

    python -I build_unified.py WORK OUT_IMAGE [--s3-src S3_SRC] [--test-roster] [--debug-patch DIR]
                               [--patches DIR] [--steps extract,xlate,retarget,port,scenes,music,sf3x,fixes,video,image]
                               [--keep-videos] [--gaiden PORTAL] [--skip-scenes A,B]

--skip-scenes A,B: build without these scene folders (unfinished scenes that would stop the build).

--gaiden PORTAL: a Gaiden disc: New Game starts that new-game portal's story (a mixed bank's,
campaign.json) at once, without Gabriel's scenario question (build_sf3x.py --only-choice).

WORK: a folder outside the repository (receives game data extracted from your discs). OUT_IMAGE:
image prefix to write (OUT_IMAGE.cue and its tracks). The translated discs are the ones named in
tools/text/x5lib.py DISCS (S2 GS-9188 V2.000, S3 GS-9203 V1.001, PD 6106979 V1.000). S3_SRC: the disc build_sf3x.py
reads modules from (default: the translated S3 image).

Steps (each skipped when its output exists, unless named in --steps):
  extract   tools/port/extract.py WORK S3 / S2 / PD (modules, scene files, dialogue banks, file lists)
  xlate     tools/port/xlate.py WORK --src S2 / PD (engine address tables to S3)
  retarget  tools/port/retarget.py WORK [--src PD] <every scene file in the disc's scene table>
  port      tools/port/port_scenes.py WORK [--src PD] --rows <all rows> --out WORK/port/S2bank, PDbank
            (PD file ids follow S2's: --base-count)
  sf3x      patches/sf3x/build_sf3x.py S3_SRC WORK/build/sf3x --port <S2bank>/scenes.json --port
            <PDbank>/scenes.json --patcher WORK/build/stage  (plus --test-roster)
  scenes    tools/scenes/build_scenes.py WORK/scenes (the event compiler: scenes/), after the ports' files
  fixes     tools/fixes/build_fixes.py WORK/build/fixes: SF3Sync's own versions of the fixes and options
            it carries from other patch sets (PD portraits, ...), made from the player's discs
  music     tools/music/stha.py WORK/build/music --stha STHA: Shining the Holy Ark's songs as new music
            ids 0x48.. (only with the player's StHA disc; build_sf3x.py gets --music and the files' first id)
  video     tools/video/placeholders.py WORK/build/video/GS-9203: S3's opening and ending movies as
            generated black clips, X1ENDING's clip offsets (not with --keep-videos)
  image     emu/make_image.py <S3 cue> OUT_IMAGE <SF3X Engine (Test Roster)/GS-9203> [debug patch]
            [video placeholders] WORK/port/S2bank/mod WORK/port/PDbank/mod ... (the disc builder repacks
            Track 1: the space the movies gave up is filled from the end)
In the game: S3 plays as before; campaign.json's portals (scene numbers 0x1C0+) lead into S2's bank
(the test roster build includes test portals 0x1C0 -> S2 Balsamo, 0x1C2 -> a quiet S2 room).
"""
import os, re, sys, json, struct, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..')
sys.path.insert(0, os.path.join(HERE, 'disc')); sys.path.insert(0, os.path.join(HERE, 'text'))
from iso import Iso
import x5lib

PY = [sys.executable, '-I']


def run(args, cwd=None):
    print('>', ' '.join(os.path.basename(a) if os.path.isabs(a) and a.endswith('.py') else a for a in args), flush=True)
    subprocess.run(PY + args, check=True, cwd=cwd)


TABLES = {'S2': (0x4BD8, 206), 'PD': (0x58BC, 30), 'S1': (0x47A4, 173)}     # scene table: X002 offset, rows


def scene_rows(tag):
    """(rows, X1 names) of a disc's scene table, without X1BTL99 (an older engine's test battle)."""
    s2 = Iso(x5lib.DISCS[tag]); e = list(s2.walk()); f = {x['name']: x for x in e}; by = {x['dirindex']: x for x in e}
    x002 = s2.read(f['X002.BIN']['lba'], f['X002.BIN']['size'])
    rows, names = [], []
    off, n = TABLES[tag]
    for k in range(n):
        nm = by.get(struct.unpack_from('>8H', x002, off + 16 * k)[1], {}).get('name', '')
        if nm.startswith('X1') and nm != 'X1BTL99.BIN':
            rows.append(k)
            if nm not in names: names.append(nm)
    return rows, names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('image')
    ap.add_argument('--s3-src', default=x5lib.DISCS['S3']); ap.add_argument('--test-roster', action='store_true')
    ap.add_argument('--debug-patch'); ap.add_argument('--steps', default='')
    ap.add_argument('--skip-scenes', help='scene folders the scenes step leaves out (comma-separated)')
    ap.add_argument('--gaiden', help='a Gaiden disc: New Game starts this new-game portal (campaign.json) at once')
    ap.add_argument('--keep-videos', action='store_true', help="S3's own movies (no placeholders)")
    ap.add_argument('--stha', default=os.path.join(ROOT, '..', 'Shining the Holy Ark (USA).bin'),
                    help="the player's Shining the Holy Ark disc (its music; skipped when absent)")
    a = ap.parse_args()
    W = os.path.abspath(a.work); force = set(filter(None, a.steps.split(',')))
    port = os.path.join(HERE, 'port')
    need = lambda step, path: step in force or not os.path.exists(path)
    if need('extract', os.path.join(W, 'S2', 'files.json')):
        run([os.path.join(port, 'extract.py'), W, 'S3', x5lib.DISCS['S3']])
        run([os.path.join(port, 'extract.py'), W, 'S2', x5lib.DISCS['S2'], '--base-from', 'S3'])
    if need('extract', os.path.join(W, 'PD', 'files.json')):
        run([os.path.join(port, 'extract.py'), W, 'PD', x5lib.DISCS['PD'], '--base-from', 'S3'])
    if need('extract', os.path.join(W, 'S1', 'files.json')):
        run([os.path.join(port, 'extract.py'), W, 'S1', x5lib.DISCS['S1'], '--base-from', 'S3'])
    for tag in ('S2', 'PD', 'S1'):
        if need('xlate', os.path.join(W, 'port', f'xlate_{tag}_S3.json')):
            run([os.path.join(port, 'xlate.py'), W, '--src', tag])
    base = max(e['dirindex'] for e in Iso(x5lib.DISCS['S3']).walk()) + 1
    outs = []
    if 'retarget' in force or not os.path.exists(os.path.join(W, 'S1', 'X1S3', 'report.txt')):
        run([os.path.join(port, 's1layout.py'), W])           # S1 field scenes in S3's layout (docs/PORT_S1.md)
    for tag, fallback in (('S2', '62'), ('PD', '0'), ('S1', '128')):
        rows, names = scene_rows(tag)
        if tag == 'S1':                                       # converted scenes only (battles not yet)
            names = [n for n in names if os.path.exists(os.path.join(W, 'S1', 'X1S3', n))]
        if 'retarget' in force or any(not os.path.exists(os.path.join(W, 'port', tag, n)) for n in names):
            run([os.path.join(port, 'retarget.py'), W, '--src', tag] + names)
        out = os.path.join(W, 'port', f'{tag}bank')
        if need('port', os.path.join(out, 'scenes.json')):
            run([os.path.join(port, 'port_scenes.py'), W, '--src', tag, '--rows', ','.join(map(str, rows)),
                 '--fallback-row', fallback, '--base-count', str(base), '--out', out])
        base += len(os.listdir(os.path.join(out, 'mod')))      # the next disc's files sort after these
        outs.append(out)
    # compiled scenes (scenes/, tools/scenes/build_scenes.py): their files sort after the ports'
    out = os.path.join(W, 'scenes')
    if 'scenes' in force or 'port' in force or not os.path.exists(os.path.join(out, 'scenes.json')):
        run([os.path.join(HERE, 'scenes', 'build_scenes.py'), out, '--base-count', str(base)]
            + sum((['--port', os.path.join(o, 'scenes.json')] for o in outs), [])    # ported maps by row
            + ([] if a.test_roster else ['--no-test']) + (['--skip', a.skip_scenes] if a.skip_scenes else []))
    outs.append(out)
    base += sum(1 for f in os.listdir(os.path.join(out, 'mod')) if not f.upper().endswith('.DFR'))   # files only
    # Shining the Holy Ark's music (tools/music/stha.py), when the player has the disc: its files sort
    # after the compiled scenes' (prefix _ZZH), so they take the ids from `base` on
    # and the audio editor's songs (music/*.json, tools/music/custom.py), ids 0x80 on; made again when a recipe is newer
    music = os.path.join(W, 'build', 'music')
    stha = bool(a.stha and os.path.exists(a.stha))
    rdir = os.path.join(ROOT, 'music')
    recipes = [os.path.join(rdir, f) for f in os.listdir(rdir) if f.endswith('.json')] if os.path.isdir(rdir) else []
    mj = os.path.join(music, 'music.json')
    stale = recipes and (not os.path.exists(os.path.join(music, 'report_custom.txt'))
                         or max(os.path.getmtime(f) for f in recipes) > os.path.getmtime(mj))
    if stha or recipes:
        if need('music', mj) or stale:
            if stha: run([os.path.join(HERE, 'music', 'stha.py'), music, '--stha', a.stha])
            if recipes or stha: run([os.path.join(HERE, 'music', 'custom.py'), music] + ([] if stha else ['--fresh']))
    else: music = None
    stage = os.path.join(W, 'build', 'stage')
    if need('sf3x', os.path.join(stage, 'SF3X Engine' + (' Test Roster' if a.test_roster else ''))):
        os.makedirs(stage, exist_ok=True)
        sf3x = os.path.join(ROOT, 'patches', 'sf3x')
        run([os.path.join(sf3x, 'build_sf3x.py'), a.s3_src, os.path.join(W, 'build', 'sf3x'), os.path.join(sf3x, 'items_ext.json'),
             '--patcher', stage] + sum((['--port', os.path.join(o, 'scenes.json')] for o in outs), [])
            + (['--music', os.path.join(music, 'music.json'), '--music-base', str(base)] if music else [])
            + (['--test-roster'] if a.test_roster else []) + (['--only-choice', a.gaiden] if a.gaiden else []), cwd=sf3x)
    fixes = os.path.join(W, 'build', 'fixes')
    if need('fixes', os.path.join(fixes, 'report.txt')):
        run([os.path.join(HERE, 'fixes', 'build_fixes.py'), fixes])
    video = os.path.join(W, 'build', 'video', 'GS-9203')
    if not a.keep_videos and need('video', os.path.join(video, 'F33ED.CPK')):
        run([os.path.join(HERE, 'video', 'placeholders.py'), video])
    if 'image' in force or not os.path.exists(a.image + '.cue'):
        mods = [os.path.join(stage, 'SF3X Engine' + (' Test Roster' if a.test_roster else ''), 'GS-9203'),
                os.path.join(fixes, 'GS-9203')]
        if a.debug_patch: mods.append(a.debug_patch)
        if not a.keep_videos: mods.append(video)
        mods += [os.path.join(o, 'mod') for o in outs]
        if music: mods.append(os.path.join(music, 'GS-9203'))
        cue = os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue'
        run([os.path.join(ROOT, 'emu', 'make_image.py'), cue, a.image] + mods)
        # every ported file must sit at the id its scene rows use: the disc's ids follow name order, so
        # each port's file prefix has to sort after the previous port's (S2 _2, PD _P, S1 _S, scenes _Z)
        ids = {x['dirindex']: x['name'] for x in Iso(a.image + ' (Track 1).bin').walk()}
        if music:
            js = json.load(open(os.path.join(music, 'music.json'), encoding='utf-8'))
            names = sorted({n for x in js['songs'] for n in (x['seq'], x['ton'])})
            for i, n in enumerate(names):
                if ids.get(base + i) != n:
                    raise SystemExit(f'music file {n} is id {[k for k, v in ids.items() if v == n]} on the disc, '
                                     f'expected {base + i} (build_sf3x --music-base)')
        for o in outs[:-1]:
            for line in open(os.path.join(o, 'report.txt'), encoding='utf-8'):
                m = re.match(r'file (\d+) (\S+) \d+', line)
                if m and ids.get(int(m.group(1))) != m.group(2):
                    raise SystemExit(f'{o}: file {m.group(2)} is id {m.group(1)} in the port but '
                                     f'{ids.get(int(m.group(1)))} on the disc (file prefixes out of order?)')
    print('unified test disc:', a.image + '.cue')


if __name__ == '__main__':
    main()
