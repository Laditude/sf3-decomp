"""Unbroken Music, Continues in towns, script starts (um3, round 84 TM1 "anywhere that plays them"): 1ST's s1st_sound
(0x060128E8, with s1st_town_keep) against a model, on the user's real-play Beetle state b10.state3 (1ST resident, its code
replaced by the build under test). For the songs 0x1C, 0x1D, 0x1E, 0x13 and some others (0x0E, 0x32, 0xF0, 0x103, 0x225), the
song playing on slot 0 (0x06023850: -1, the song itself, another), the nibble of game state +0x118 (16 values), the battle flag
0x103 set / clear: whether the request is queued (the music queue's write index 0x06023874 advances, the id at 0x06023880) or
not (an effect id goes on the effect queue 0x0602387C). Inputs SYNTHETIC (planted values).

    python -I emu/towns_music_script_test.py [--out DIR] [--no-build]

Builds of 1ST (build_modules.py --pack --pack-keep): the places off by default (1), all on by default (2), HQ only (1; the others
not built), no places (the original's behaviour: every request queued but the one equal to the song playing).
Model: place by the song (0x1C HQ 1, 0x1D Blacksmith 2, 0x1E Pub 4, 0x13 Church 8); on = built and (nibble bit XOR default);
dropped when the id is the song playing, or when on and a song plays (not -1) and the battle flag is clear. Else queued."""
import os, sys, json, struct, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'sh2')]
from beetle import load                      # noqa: E402
from harness import COMMON_STUBS             # noqa: E402
import funcdiff as F                         # noqa: E402

W = os.environ.get('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
STATE = W + '/states/GS-9203_V1.001 b10.state3'
BASE, GSP, SND_CUR, MW, MQ, EW, FLAGS = 0x06004000, 0x0602A054, 0x06023850, 0x06023874, 0x06023880, 0x0602387C, 0x06030FA0
PLACE = {0x1C: 1, 0x1D: 2, 0x1E: 4, 0x13: 8}
SCENES = (44, 45, 54, 110, 165)     # S3 rows (the state's table): X1FNKA01 x2, a church, X1FNKA6, X1KANSHO; 54 and 44's neighbours are not exempt
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def build(out, name, opts):
    d = os.path.join(out, name)
    env = dict(os.environ, SF3_WORK=W)
    p = subprocess.run([sys.executable, '-I', os.path.join(ROOT, 'tools', 'decomp', 'build_modules.py'), '--pack', '--pack-keep',
                        '--opt', ','.join(opts), '--out', d, '1ST'], cwd=ROOT, env=env, capture_output=True, text=True)
    say(f'build {name}: ' + (p.stdout.strip().splitlines() or ['?'])[-1])
    if p.returncode: say(p.stdout[-1500:] + p.stderr[-1500:]); sys.exit(2)
    man = json.load(open(os.path.join(d, 'manifest.json')))
    x = [e for e in man if e['module'] == '1ST'][0]
    code = [f[2] for f in x['funcs'] if f[0] == 0x060128E8][0]
    return d, code, x['free']


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='D:/SF3Sync/runs/um3/script_test')
    ap.add_argument('--no-build', action='store_true')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    base = ['CONFIG_PAGE']
    builds = [('none', base, 0, 0),
              ('off', base + ['UNBROKEN_MUSIC_HQ=1', 'UNBROKEN_MUSIC_BLACKSMITH=1', 'UNBROKEN_MUSIC_PUB=1', 'UNBROKEN_MUSIC_CHURCH=1'], 0xF, 0),
              ('on', base + ['UNBROKEN_MUSIC_HQ=2', 'UNBROKEN_MUSIC_BLACKSMITH=2', 'UNBROKEN_MUSIC_PUB=2', 'UNBROKEN_MUSIC_CHURCH=2'], 0xF, 0xF),
              ('hq', base + ['UNBROKEN_MUSIC_HQ=1'], 0x1, 0)]
    c, _ = load(STATE)
    c.stubs.update(COMMON_STUBS)
    gs = c.rl(GSP)
    ok_all = True
    for name, opts, present, default in builds:
        d, code, free = build(a.out, name, opts)
        p = os.path.join(d, '1ST.BIN')
        c.write_bytes(BASE, open(p, 'rb').read())
        for ad, data in F.overflow(p): c.write_bytes(ad, data)
        n = bad = dropped = 0
        for scn in SCENES:
          c.ww(gs + 16, scn)
          x1 = struct.unpack('>h', c.read_bytes(c.rl(0x06030260) + 16 * scn + 2, 2))[0]
          exempt = x1 in (0x24A, 0x24B)                            # (r85 TM5: S3's X1FNKA01, X1FNKA6, the scenes whose scripts start a place's song; X1KANSHO has none)
          for song in (0x1C, 0x1D, 0x1E, 0x13, 0x0E, 0x32, 0xF0, 0x103, 0x225):
            pl = PLACE.get(song, 0)
            for cur in (-1, song, 0x0F if song != 0x0F else 0x10):
                for nib in range(16):
                    for battle in (0, 1):
                        c.wb(gs + 0x118, nib << 4 | 0x2)
                        b = c.rb(FLAGS + 0x20)
                        c.wb(FLAGS + 0x20, b | 8 if battle else b & ~8 & 0xFF)
                        c.write_bytes(SND_CUR, struct.pack('>i', cur))
                        for q in (MW, EW): c.wl(q, 0)
                        c.wl(0x06023878, 0)
                        c.stubs.pop(code, None)
                        c.steps, c.max_steps = 0, 2_000_000
                        c.call(code, song, sp=0x060FF400)
                        got = c.rl(MW if song <= 0xFF else EW)
                        on = bool(pl & present) and (((nib ^ default) & pl) != 0) and not exempt
                        queued = not (song <= 0xFF and (song == cur or (on and cur != -1 and not battle)))
                        n += 1
                        dropped += (not queued)
                        if got != (1 if queued else 0):
                            bad += 1
                            if bad <= 8: say(f'  FAIL {name} song {song:#x} cur={cur} nibble={nib:X} battle={battle}: queued={got} want {int(queued)}')
        say(f'{"ok  " if not bad else "FAIL"}  {name}: {n} requests, {dropped} dropped, {bad} different from the model; 1ST free {free}, s1st_sound at {code:#x}')
        ok_all &= bad == 0
    open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(lines) + '\n')
    sys.exit(0 if ok_all else 1)


main()
