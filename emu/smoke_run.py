"""Smoke run of any SF3 disc image (S1, S2, S3, PD; no SF3X needed): cold boot; through the title and the file
menu Start then confirm, 100 frames apart (S2's title takes nothing else); then confirm tapped every 40 frames and
Start every 240 (the name entry: Start is Done, and the story's dialogue), logging every scene change and, with
--states, saving a state there; a screenshot every 3000 frames. Battles are left to the AI: the player's units get
the AI flag (record +0x96) every 30 frames (records: S1 0x06032030, the others 0x06033BE0).

    python -I smoke_run.py IMAGE.cue OUT_DIR [--frames 60000] [--states]

For comparing a randomized image with its original: both reach the same scenes in the same order when the
randomizer changed nothing the story's flow depends on. Logged: frame, scene, entry. The scene comes from the
game-state pointer (S1 0x06028854, the others 0x0602A054; +0x10 scene, +0x12 entry), the disc from its battle
files."""
import os, sys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
from libretro_host import Host
from iso import Iso

GS = {'S1': 0x06028854, 'S2': 0x0602A054, 'S3': 0x0602A054, 'PD': 0x0602A054}
RECORDS = {'S1': 0x06032030, 'S2': 0x06033BE0, 'S3': 0x06033BE0, 'PD': 0x06033BE0}   # character records (0xB0 each)
BATTLE = {'S1': 'X1BTL101.BIN', 'S2': 'X1BTL201.BIN', 'S3': 'X1BTL301.BIN', 'PD': 'X1BTLP01.BIN'}


def track1(cue):
    d = os.path.dirname(os.path.abspath(cue))
    return os.path.join(d, next(ln.split('"')[1] for ln in open(cue, encoding='utf-8') if ln.startswith('FILE')))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('out')
    ap.add_argument('--frames', type=int, default=60000); ap.add_argument('--states', action='store_true')
    ap.add_argument('--shots', help='A-B:N: a screenshot every N frames from frame A to B (besides one every 3000)')
    a = ap.parse_args()
    lo, hi, every = 0, -1, 1
    if a.shots:
        span, every = a.shots.split(':'); lo, hi = (int(x) for x in span.split('-')); every = int(every)
    names = {e['name'] for e in Iso(track1(a.cue)).walk()}
    tag = next(t for t, f in BATTLE.items() if f in names)
    sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'randomizer'))
    import scenario, s3_swap
    rows = scenario.Game(s3_swap.Disc(track1(a.cue))).scene_rows()
    battle = {r['row'] for r in rows if (r['x1'] or '').startswith('X1BTL')}   # AI flags only there: elsewhere
                                                                              # (S2's title) that memory is other data
    os.makedirs(a.out, exist_ok=True)
    bram = os.path.join(a.out, 'bram'); os.makedirs(bram, exist_ok=True)
    for n in os.listdir(bram): os.remove(os.path.join(bram, n))
    h = Host(saves=bram); h.load_game(a.cue)
    log = open(os.path.join(a.out, 'smoke.log'), 'w', encoding='utf-8')

    def say(t):
        print(t, flush=True); log.write(t + '\n'); log.flush()
    last, n = None, 0
    say(f'# {tag} {a.cue}')
    for f in range(a.frames):
        if f < 8000 and (last is None or last[0] in (0, 2, 3, 4)):      # boot: S2's title wants Start, then confirm
            h.buttons = ({3} if f % 200 in range(50, 56) else {0} if f % 200 in range(150, 156) else set()) if f > 900 else set()
        else:
            h.buttons = {0} if f % 40 in range(20, 24) else {3} if f % 240 in range(120, 124) else set()
        if RECORDS[tag] and f % 30 == 0 and last and last[0] in battle:
            for c in range(60):
                r = RECORDS[tag] + 0xB0 * c
                if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0 and h.r16(r + 0x82): h.write(r + 0x96, b'\x01')
        h.run(1)
        g = h.r32(GS[tag])
        cur = (h.r16(g + 0x10), h.r16(g + 0x12)) if 0x06000000 <= g < 0x06100000 else None
        if cur != last:
            last = cur; n += 1
            say(f'frame {f}: scene {cur}')
            if cur and n % 1 == 0:
                tagname = f'{n:03d}_{cur[0]}_{cur[1]}'
                if a.states: h.save_state(os.path.join(a.out, tagname + '.state'))
        if f % 3000 == 2999 or lo <= f + 1 <= hi and (f + 1 - lo) % every == 0:
            h.screenshot(os.path.join(a.out, f'f{f + 1:06d}.png'))
    say(f'# {a.frames} frames, {n} scene changes')


if __name__ == '__main__':
    main()
