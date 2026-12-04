"""Unbroken Music, Continues in towns (options.h OPT_UNBROKEN_MUSIC_HQ / _BLACKSMITH / _PUB / _CHURCH; X002 x002_town_song, the
HELPER at 0x0602AF60 that x002_main's scene arrival asks for the song to request): the function itself in sh2emu against a model,
for every scene row of all four discs' tables (Work/data/<disc>/scenes.csv; the row's music at +8, battle id +4, as X002 reads
them; the table's pointer 0x06030260 set to a planted copy of the disc's rows) and, for a church, the warp section of the scene
(Work/data/<disc>/warps.csv encoded as the scene file's table, pointer 0x0605E018). Runs on the user's real-play Beetle state
b10.state3 (X002 resident); the inputs (rows, the table, the song playing 0x06023850, the nibble of game state +0x118, guard
flags) are SYNTHETIC: planted from the csvs.

    python -I emu/towns_music_test.py [--out DIR] [--no-build]

(4 Dec 2026, x2s: the helper moved to X039, x039_town_song; the test compiles town_song.h's body as a probe with the same flags, the
state's own X002 supplying the flag function at 0x0602A090.) Three builds: the four places off by default (value 1), all on by default (2), and
only the HQ (value 1; the others not built: their bits must never keep a song). The model (written from the csv, not the C):
  place by the row's song: 0x1C HQ, 0x1D Blacksmith, 0x1E Pub, 0x13 Church; none otherwise.
  place on = built and (nibble bit XOR build default). Result: the row's own song, except
  - on, a song plays that is not the scene's own: -1 (kept);
  - on, nothing plays (-1) and the place is the church: the song of the first warp of exit 1 (or 63) in the scene's section whose
    guard flag is clear (0xFFF / 0x7FF none) and whose scene has no battle id and starts no place's song (0x1C 0x1D 0x1E 0x13: Foothill's
    X1MAYA2), when there is one.
Writes OUT/report.txt; exit 0 when every case passes."""
import os, sys, csv, json, struct, argparse, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'sh2'), os.path.join(ROOT, 'tools', 'decomp')]
from beetle import load                      # noqa: E402
from harness import COMMON_STUBS             # noqa: E402

W = os.environ.get('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
STATE = W + '/states/GS-9203_V1.001 b10.state3'
BASE, GSP, SND_CUR, TABLE, WARPS = 0x0602A000, 0x0602A054, 0x06023850, 0x060E0000, 0x060F0000
PTR_ROWS, PTR_WARP, FLAG_SET, FLAG_CLEAR = 0x06030260, 0x0605E018, 0x0602A09C, 0x0602A0D4
PLACE = {0x1C: 1, 0x1D: 2, 0x1E: 4, 0x13: 8}
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


PROBE = '''#include "sf3.h"
#include "town_song.h"
s32 p_song(const u8 *row) { return cfg_town_song(row); }
'''
CODE = 0x060E8000


def build(out, name, opts):
    """the body of town_song.h (X039's x039_town_song, which X002's x002_main calls since 4 Dec 2026, x2s) as compiled with the
    build's flags: a probe's object, its .text -> (folder, the code, 0)"""
    import hybrid
    d = os.path.join(out, name)
    os.makedirs(d, exist_ok=True)
    src, obj, binp = (os.path.join(d, 'probe' + e) for e in ('.c', '.o', '.bin'))
    open(src, 'w').write(PROBE)
    fl = [f'-DOPT_{o}' if '=' in o else f'-DOPT_{o}=1' for o in opts]
    hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, *fl, '-I', os.path.join(ROOT, 'decomp', 'include'), '-c', src, '-o', obj])
    hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.text', obj, binp])
    code = open(binp, 'rb').read()
    say(f'build {name}: probe {len(code)} bytes')
    return d, code, 0


def warp_words(wr, scene):
    """the scene file's table for SCENE: a decoy section (the previous scene's), then SCENE's section, the end word"""
    out = []
    for sec in sorted({int(r['from_scene']) for r in wr if int(r['from_scene']) in (scene - 1, scene)}):
        out.append(sec)
        for r in wr:
            if int(r['from_scene']) != sec: continue
            g = int(r['guard'], 16)
            out.append(int(r['scene']) | (int(r['exit']) & 63) << 9 | (g & 0xFFF) << 15 | (int(r['entry']) & 31) << 27)
    out.append(0x1FF)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default='D:/SF3Sync/runs/um2/towns_test')
    ap.add_argument('--no-build', action='store_true')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    discs = {}
    for dn in ('S1', 'S2', 'S3', 'PD'):
        rows = list(csv.DictReader(open(f'{W}/data/{dn}/scenes.csv', encoding='utf-8')))
        wr = list(csv.DictReader(open(f'{W}/data/{dn}/warps.csv', encoding='utf-8')))
        discs[dn] = (rows, wr)
        cnt = {k: sum(1 for r in rows if PLACE.get(int(r['music'], 16)) == v) for k, v in (('HQ', 1), ('Blacksmith', 2), ('Pub', 4), ('Church', 8))}
        say(f'{dn}: {len(rows)} scene rows; scenes by the song they start: ' + ', '.join(f'{k} {v}' for k, v in cnt.items()))
    c, _ = load(STATE)
    c.stubs.update(COMMON_STUBS)
    gs = c.rl(GSP)
    builds = [('off', ['CONFIG_PAGE', 'UNBROKEN_MUSIC_HQ=1', 'UNBROKEN_MUSIC_BLACKSMITH=1', 'UNBROKEN_MUSIC_PUB=1', 'UNBROKEN_MUSIC_CHURCH=1'], 0xF, 0),
              ('on', ['CONFIG_PAGE', 'UNBROKEN_MUSIC_HQ=2', 'UNBROKEN_MUSIC_BLACKSMITH=2', 'UNBROKEN_MUSIC_PUB=2', 'UNBROKEN_MUSIC_CHURCH=2'], 0xF, 0xF),
              ('hq', ['UNBROKEN_MUSIC_HQ=1'], 0x1, 0)]
    for name, opts, present, default in builds:
        d, code, free = build(a.out, name, opts)
        c.write_bytes(CODE, code)
        code = CODE
        n = bad = kept_n = town_n = 0
        for dn, (rows, wr) in discs.items():
            tab = b''.join(struct.pack('>hhhhhhhh', int(r['location']), int(r['x1'], 16), int(r['battle'], 16), 0, int(r['music'], 16),
                                       int(r['mpd'], 16), 0, 0) for r in rows)
            c.write_bytes(TABLE, tab)
            c.wl(PTR_ROWS, TABLE)
            for r in rows:
                sc, own, p = int(r['row']), int(r['music'], 16), PLACE.get(int(r['music'], 16), 0)
                words = warp_words(wr, sc)
                c.write_bytes(WARPS, b''.join(struct.pack('>I', x) for x in words))
                c.wl(PTR_WARP, WARPS)
                c.ww(gs + 16, sc)
                # the model's town song: this scene's section, entries in order
                guards = sorted({int(x['guard'], 16) for x in wr if int(x['from_scene']) == sc and int(x['guard'], 16) not in (0xFFF, 0x7FF)})
                for gset in ([False, True] if p == 8 and guards else [False]):
                    for g in guards:
                        a_, m_ = 0x06030FA0 + ((g & 0xFFF) >> 3), 1 << (g & 7)       # event flag g (x002_flag: FLAGS[g >> 3] bit g & 7)
                        c.wb(a_, (c.rb(a_) | m_) if gset else (c.rb(a_) & ~m_ & 0xFF))
                    town = None
                    for x in wr:
                        if int(x['from_scene']) != sc or int(x['exit']) not in (1, 63): continue
                        g = int(x['guard'], 16)
                        if g not in (0xFFF, 0x7FF) and gset: continue
                        t = rows[int(x['scene'])]
                        if int(t['battle'], 16) == 0 and int(t['music'], 16) not in PLACE:     # (a place's song: not a town)
                            town = int(t['music'], 16); break
                    for cur in (-1, own, 0x0E if own != 0x0E else 0x0F):
                        for nib in range(16):
                            c.wb(gs + 0x118, nib << 4 | 0x2)         # (the low nibble Text Pause's, untouched by the test)
                            c.write_bytes(SND_CUR, struct.pack('>i', cur))
                            got = c.call(code, TABLE + sc * 16, sp=0x060FF400)
                            got = got - (1 << 32) if got >= 1 << 31 else got
                            on = bool(p & present) and (((nib ^ default) & p) != 0)
                            want = own
                            exempt = int(r['x1'], 16) in (0x24A, 0x24B, 0x260)       # (r85 TM5: no building within a town)
                            if exempt: on = False
                            if on and cur != -1 and cur != own: want = -1
                            if on and cur == -1 and p == 8 and town is not None: want = town; town_n += 1
                            n += 1
                            kept_n += want == -1
                            if got != want:
                                bad += 1
                                if bad <= 8: say(f'  FAIL {name} {dn} row {sc} {r["x1_name"]} cur={cur} nibble={nib:X} guards set={gset}: got {got} want {want}')
                    for g in guards:
                        a_ = 0x06030FA0 + ((g & 0xFFF) >> 3)
                        c.wb(a_, c.rb(a_) & ~(1 << (g & 7)) & 0xFF)
        say(f'{"ok  " if not bad else "FAIL"}  {name}: {n} calls, {kept_n} keep the town song, {town_n} church loads play the town song, {bad} different from the model;'
            f' the helper compiled from town_song.h')
        checks.append(bad == 0)
    open(os.path.join(a.out, 'report.txt'), 'w').write('\n'.join(lines) + '\n')
    sys.exit(0 if all(checks) else 1)


main()
