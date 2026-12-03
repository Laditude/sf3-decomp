"""Unbroken Music, Continues in towns (options.h OPT_UNBROKEN_MUSIC_HQ / _BLACKSMITH / _PUB / _CHURCH; X002 x002_town_keep, the
HELPER at 0x0602AF60 that x002_main's scene arrival asks before it sends the scene's own music request): the function itself in
sh2emu, every scene row of S3's table (Work/data/S3/scenes.csv: the row's X1 file at +2, music +8, map +10, as X002 reads them)
against a model written from the csv's map and file names, on the user's real-play Beetle state b10.state3 (a ship's cabin, X002
resident; the call's inputs are SYNTHETIC: the row bytes planted from the csv, the song playing (0x06023850) and the nibble of
game state +0x118 set for each case).

    python -I emu/towns_music_test.py [--out DIR] [--no-build]

Three builds of X002 (tools/decomp/build_modules.py --pack): all four places off by default (value 1), all on by default (2), and
only the HQ (value 1; the others not built: their bits must never keep a song). The model:
  place = blacksmith if the file is one of X1DLROOM X1FUTTIN X1GLRM01 X1HOWIN X1LEMIN2 X1OH_RM X1SHOP_T; pub X1GL_BAR X1BEER
  X1BEERIN; else HQ on S3HONJ.MPD, church on S3CHUR.MPD or DECHA.MPD; none otherwise.
  kept = built place and (nibble bit XOR build default) and a song plays (not -1) and it is not the scene's own.
Writes OUT/report.txt; exit 0 when every case passes."""
import os, sys, csv, json, struct, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'sh2')]
from beetle import load                      # noqa: E402
from harness import COMMON_STUBS             # noqa: E402

W = os.environ.get('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
STATE = W + '/states/GS-9203_V1.001 b10.state3'
BASE, GSP, SND_CUR, ROW = 0x0602A000, 0x0602A054, 0x06023850, 0x060FE000
SMITH = {'X1DLROOM', 'X1FUTTIN', 'X1GLRM01', 'X1HOWIN', 'X1LEMIN2', 'X1OH_RM', 'X1SHOP_T'}
PUB = {'X1GL_BAR', 'X1BEER', 'X1BEERIN'}
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def place(r):
    n = r['x1_name'][:-4]
    if n in SMITH: return 2
    if n in PUB: return 4
    if r['mpd_name'] == 'S3HONJ.MPD': return 1
    if r['mpd_name'] in ('S3CHUR.MPD', 'DECHA.MPD'): return 8
    return 0


def build(out, name, opts):
    d = os.path.join(out, name)
    env = dict(os.environ, SF3_WORK=W)
    p = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'build_modules.py'), '--pack', '--opt', ','.join(opts),
                        '--out', d, 'X002'], cwd=ROOT, env=env, capture_output=True, text=True)
    say(f'build {name}: ' + (p.stdout.strip().splitlines() or ['?'])[-1])
    if p.returncode: say(p.stdout[-1500:] + p.stderr[-1500:]); sys.exit(2)
    man = json.load(open(os.path.join(d, 'manifest.json')))
    x = [e for e in man if e['module'] == 'X002'][0]
    code = [f[2] for f in x['funcs'] if f[0] == 0x0602AF60][0]       # where the helper's code is (it may be moved)
    return d, code, x['free']


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='D:/SF3Sync/runs/umt/towns_test')
    ap.add_argument('--no-build', action='store_true')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    rows = list(csv.DictReader(open(W + '/data/S3/scenes.csv', encoding='utf-8')))
    say(f'{len(rows)} scene rows; places: ' + ', '.join(f'{k}={sum(1 for r in rows if place(r) == v)}' for k, v in
                                                          (('HQ', 1), ('Blacksmith', 2), ('Pub', 4), ('Church', 8))))
    c, _ = load(STATE)
    c.stubs.update(COMMON_STUBS)
    gs = c.rl(GSP)
    builds = [('off', ['CONFIG_PAGE', 'UNBROKEN_MUSIC_HQ=1', 'UNBROKEN_MUSIC_BLACKSMITH=1', 'UNBROKEN_MUSIC_PUB=1', 'UNBROKEN_MUSIC_CHURCH=1'], 0xF, 0),
              ('on', ['CONFIG_PAGE', 'UNBROKEN_MUSIC_HQ=2', 'UNBROKEN_MUSIC_BLACKSMITH=2', 'UNBROKEN_MUSIC_PUB=2', 'UNBROKEN_MUSIC_CHURCH=2'], 0xF, 0xF),
              ('hq', ['UNBROKEN_MUSIC_HQ=1'], 0x1, 0)]
    snap = None
    for name, opts, present, default in builds:
        d, code, free = build(a.out, name, opts)
        c.write_bytes(BASE, open(os.path.join(d, 'X002.BIN'), 'rb').read())
        n = bad = 0
        kept_n = 0
        for r in rows:
            f, mus, mpd, p = int(r['x1'], 16), int(r['music'], 16), int(r['mpd'], 16), place(r)
            # the row's fields: +0 area, +2 file, +4 battle, +6 text, +8 music, +10 map
            c.write_bytes(ROW, struct.pack('>hhhhhhhh', 0, f, 0, 0, mus, mpd, 0, 0))
            for cur in (-1, mus, 0x0E if mus != 0x0E else 0x0F):
                for nib in range(16):
                    c.wb(gs + 0x118, nib << 4 | 0x2)         # (the low nibble Text Pause's, untouched by the test)
                    c.write_bytes(SND_CUR, struct.pack('>i', cur))
                    got = c.call(code, ROW, sp=0x060FF400)
                    want = 1 if (p & present) and cur != -1 and cur != mus and (((nib ^ default) & p) != 0) else 0
                    n += 1
                    kept_n += want
                    if got != want:
                        bad += 1
                        if bad <= 8: say(f'  FAIL {name} {r["x1_name"]} cur={cur} nibble={nib:X}: got {got} want {want}')
        say(f'{"ok  " if not bad else "FAIL"}  {name}: {n} calls (scenes x songs x nibbles), {kept_n} keep the song, {bad} different from the model;'
            f' X002 free {free}, helper at {code:#x}')
        checks.append(bad == 0)
    open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(lines) + '\n')
    sys.exit(0 if all(checks) else 1)


main()
