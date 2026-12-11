"""PWC1/PWC2 (10/11 Dec 2026): per-scenario window colours in real play on the all-in-one Definitive built with OPT_SCENARIO_COLOURS and different
start colours (build.py definitive --developer --config colour_s1=3 --config colour_s2=12 --config colour_s3=7 --config colour_pd=21).

    python -I emu/pwc1_play.py IMAGE.cue OUT [--colours 1:3,2:12,3:21,0:7]

New games (the Campaign select's routes of emu/campsel_routes.py, the user's own flow: power-on, Start, Scenario 1 / 2 / 3, Begin, the name
entry): for each scenario the game state's +0xF5 is its start colour, and the windows' palette in work RAM (0x060BC000, 0x240 bytes: what
X003 export 41 writes to colour RAM 0x25F00E00 / 0x25F001C0) is the base palette (the scenario whose start colour is 12, the original's, is
identity: (12 + 12) % 24 = 0) turned by that colour (x003.c x003_window_colours), so the text graphics' palette was made again. One
screenshot per scenario in OUT.
Writes OUT/report.txt; exit 0 when every check passes."""
import os, sys, subprocess, argparse, struct, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'data'), os.path.join(ROOT, 'tools', 'disc'), os.path.join(ROOT, 'tools', 'text')]
GSP, TABLE, PAL, TAB = 0x0602A054, 0x06030260, 0x060BC000, 0x0603B30C
ROUTE = {1: 's1', 2: 's2', 0: 's3'}
lines, checks = [], []


def say(t):
    lines.append(t); print(t, flush=True)


def check(ok, what):
    say(('ok    ' if ok else 'FAIL  ') + what); checks.append(bool(ok))


def turn(words, k, add, tab):
    """x003_window_colours' loop over the 288 colours (555 words) for hue step k"""
    out = []
    for c in words:
        r, g, b = c & 31, c >> 5 & 31, c >> 10 & 31
        t0, t1, t2 = tab[k % 96], tab[(k + 32) % 96], tab[(k + 64) % 96]
        x = (t0 * r + t2 * g + t1 * b) // 31 + add
        y = (t1 * r + t0 * g + t2 * b) // 31 + add
        z = (t2 * r + t1 * g + t0 * b) // 31 + add
        x, y, z = (max(0, min(31, v)) for v in (x, y, z))
        out.append(z << 10 | y << 5 | x)
    return out


def main():
    from libretro_host import Host, POKE_CORE
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--colours', default='1:3,2:12,3:21,0:7', help='bank:start colour (0 S3, 1 S1, 2 S2, 3 PD)')
    ap.add_argument('--bright', type=int, help='the generic start brightness (+0xF6); default: equal across the scenarios')
    ap.add_argument('--trans', type=int, help='the generic start transparency (+0xF9); default: equal across the scenarios')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    want = {int(x.split(':')[0]): int(x.split(':')[1]) for x in a.colours.split(',')}
    got = {}
    for bank, route in ROUTE.items():
        d = os.path.join(a.out, route)
        r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'campsel_routes.py'), a.cue, d, '--route', route], capture_output=True, text=True)
        res = open(os.path.join(d, 'result.txt'), encoding='utf-8').read() if os.path.exists(os.path.join(d, 'result.txt')) else r.stdout[-500:]
        check(r.returncode == 0, f'{route}: the route to the new game ran (campsel_routes {res.strip().splitlines()[-1] if res.strip() else "no result"})')
        states = sorted((f for f in os.listdir(d) if f.startswith('scene_') and f.endswith('.state')), key=lambda f: int(f[6:-6]))
        if not states: continue
        h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'None'}, saves=tempfile.mkdtemp(prefix='bram_', dir=os.environ.get('TMP')))
        h.load_game(a.cue)
        h.load_state(open(os.path.join(d, states[-1]), 'rb').read()); h.run(30)
        g = h.r32(GSP)
        c = h.read(g + 0xF5, 1)[0]
        pal = struct.unpack('>288H', h.read(PAL, 0x240))
        tab = list(h.read(TAB, 96))
        bright = h.read(g + 0xF6, 1)[0]
        trans = h.read(g + 0xF9, 1)[0]
        got[bank] = (c, pal, tab, bright, trans)
        h.screenshot(os.path.join(a.out, f'{route}_new_game_colour{c}.png'))
        say(f'{route}: scene {h.r16(g + 0x10):#x}, +0xF5 = {c}, brightness {bright}, transparency {trans}, palette[0..3] {[hex(x) for x in pal[:4]]}')
        h.close()
    for bank, (c, pal, tab, bright, trans) in sorted(got.items()):    # (PWC2, WC4 B) brightness +0xF6 and transparency +0xF9 start from the generic start values for every scenario
        check(bright == got[0 if 0 in got else bank][3] if a.bright is None else bright == a.bright, f'{ROUTE[bank]} new game: brightness (+0xF6) {bright} is the generic start value')
        check(trans == got[0 if 0 in got else bank][4] if a.trans is None else trans == a.trans, f'{ROUTE[bank]} new game: transparency (+0xF9) {trans} is the generic start value')
        check(c == want[bank], f'{ROUTE[bank]} new game: window colour {c} (its start colour {want[bank]})')
    base = [b for b, w in want.items() if w == 12 and b in got]
    if base:
        b0 = got[base[0]]
        for bank, (c, pal, tab, bright, trans) in sorted(got.items()):
            exp = turn(b0[1], (c + 12) % 24 * 4, bright - 8, tab)
            check(list(pal) == exp, f'{ROUTE[bank]}: the windows\' palette is the base palette turned by colour {c} (x003_window_colours)')
        for bank, (c, pal, tab, bright, trans) in sorted(got.items()):
            if bank != base[0]:
                check(list(pal) != list(b0[1]), f'{ROUTE[bank]}: its palette differs from {ROUTE[base[0]]}\'s')
    else:
        say('(no scenario starts with 12: the palette is only compared between scenarios)')
        pals = {b: tuple(v[1]) for b, v in got.items()}
        check(len(set(pals.values())) == len(pals), 'the scenarios\' palettes differ')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    return 0 if all(checks) else 1


if __name__ == '__main__':
    sys.exit(main())
