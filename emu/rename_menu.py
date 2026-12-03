"""Rename characters: the menus of a game started on the renamed image, read from RAM (emu/rename_play.py plays the new game; a
story run's state (emu/story_run.py --states) of a field scene after it is the start here: real play, no byte set).

    python -I emu/rename_menu.py IMAGE.cue STATE OUT --names 0=Mikael,1=Danto --keys "B;B;DOWN;B" [--save-at STEP:FILE]

STATE is loaded and every unit's record name is checked against the image's X5DREAM (as rename_play.py). Then each key step of
--keys (a button, optionally BUTTON:frames held; WAIT:frames) is played with 30 frames after it, and after every step the work RAM is
searched for the names as the u16 codes X003's windows draw (the code buffer (0x0603C660, 256 codes) is emptied before every step, so a hit there is the step's
window expanding the name from the record), with a screenshot. The report lists, per step, which
renamed (and unrenamed) names a window held and where (code buffer 0x0603C660 or elsewhere). Names a window prints straight from the
record (the party list, the status page: x003_print_str on the record's bytes) have no u16 copy to find: for them the evidence is the
record in RAM (checked first and again at the end), the windows open (X003's window table) and the screenshot. --expect UNIT,..
(message lines only) makes a unit's name in the code buffer a check."""
import os, sys, struct, argparse
os.environ.setdefault('SF3_WORK', 'P:/Projects/Modding - SF3 Project/Work')
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import config_page_play as C                       # noqa: E402
import rename_play as RP                           # noqa: E402
from campsel_shots import windows                  # noqa: E402

RAM, SIZE = 0x06000000, 0x100000
FIELD_MENU = 0x060304BB                       # field state +0x0B: 1 while the field menu is open


def u16(codes): return b''.join(struct.pack('>H', c) for c in codes)


def hits(h, names):
    """{unit: [addresses]} where the name's codes (u16) are in work RAM-H"""
    ram = h.read(RAM, SIZE)
    out = {}
    for u, codes in names.items():
        pat, at, found = u16(codes), 0, []
        while True:
            i = ram.find(pat, at)
            if i < 0: break
            found.append(RAM + i); at = i + 1
        out[u] = found
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('cue'); ap.add_argument('state'); ap.add_argument('out')
    ap.add_argument('--names', default='')
    ap.add_argument('--watch', default='', help='more units whose names to look for (comma list): the unrenamed ones, e.g. 7')
    ap.add_argument('--keys', default='B')
    ap.add_argument('--expect', default='')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    ren = {int(k): [ord(c) for c in v] for k, _, v in (x.partition('=') for x in a.names.split(',') if x)}
    base = RP.bank_names(a.cue)
    watch = dict(ren)
    for u in (int(x) for x in a.watch.split(',') if x): watch[u] = ren.get(u, base[u])
    expect = [int(x) for x in a.expect.split(',') if x]
    r = C.Run(a.cue, a.out, 'menu')
    r.h.load_state(a.state)
    r.run(60)
    h = r.h
    w = r.where()
    C.say(f'state {os.path.basename(a.state)}: scene {w[1]:#x}.{w[2]}' if w else 'state: scene unknown')
    got = {u: RP.rec_name(h, u) for u in range(60)}
    want = {u: ren.get(u, base[u]) for u in range(60)}
    C.check(all(got[u] == want[u] for u in ren), f'the records of the renamed units hold the new names: ' +
            ', '.join(f'{u} "{bytes(got[u]).decode("latin1")}"' for u in sorted(ren)))
    seen = {u: [] for u in watch}
    for k, step in enumerate(s for s in a.keys.split(';') if s):
        btn, _, n = step.partition(':')
        h.write(RP.TEXT_BUF, bytes(512))                   # X003's code buffer (256 codes) emptied: a name found in it afterwards was expanded by this step
        if btn == 'WAIT': r.run(int(n or 30))
        elif btn == 'OPEN':                                 # confirm tapped every 45 frames until the field menu is open (field state +0x0B, story_run's FIELD_MENU)
            for _ in range(int(n or 60)):
                if h.read(FIELD_MENU, 1)[0]: break
                r.run(4, ('B',)); r.run(41)
            r.run(40)
            C.say(f'  field menu open: {bool(h.read(FIELD_MENU, 1)[0])} at frame {r.frame}')
        else:
            r.run(int(n or 4), (btn,)); r.run(30)
        r.shot(f's{k:02d}_{btn}')
        found = hits(h, watch)
        line = {u: [hex(x) for x in v][:3] for u, v in found.items() if v}
        C.say(f'step {k} {step}: windows open {len(windows(h))}, field menu {h.read(FIELD_MENU, 1)[0]}; ' + (', '.join(f'{u} "{bytes(watch[u]).decode("latin1")}" at {v}' for u, v in line.items()) or 'no name drawn'))
        for u, v in found.items():
            if v: seen[u].append(k)
    got2 = {u: RP.rec_name(h, u) for u in range(60)}
    C.check(all(got2[u] == want[u] for u in range(60)), "the 60 records still hold the image's names after the menus")
    for u in expect:
        C.check(bool(seen.get(u)), f'unit {u} "{bytes(watch[u]).decode("latin1")}" was drawn by a window (steps {seen.get(u)})')
    ok = all(C.checks)
    C.say('PASS' if ok else 'FAIL')
    open(os.path.join(a.out, 'report.txt'), 'w', encoding='utf-8').write('\n'.join(C.lines) + '\n')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
