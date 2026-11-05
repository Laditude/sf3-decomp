"""Synthetic test states: variants of a scene's load states, written beside them, so that scene_lockstep.py,
scene_cover.py and the function tests reach code the plain states don't (5 Nov 2026: lockstep ran 34.6% of S3's
distinct scene C). The rule (the user's): only what the game itself could produce, so that a difference found in
one is one a player could meet. Each variant is named sc<N>[_<base>]_syn<kind>_load.state, `syn` marking it
synthetic: a fault of the *original* in one is noise, not a finding, and "identical in real play" stays the headline.

    python -I emu/state_variants.py KIND [ROW|FILE ...] [--disc S1|S2|PD] [--list]

KIND
  boost   battles: the player's deployed units (on the field, side 0) get max HP and HP 400, attack, defence and
          agility 200 and move 9, in the bases (+0x10, +0x14-+0x17; X002's recompute rebuilds the current stats from
          them at every turn end) and the current values (+0x82, +0x85-+0x88), as levels and stat items could; message
          speed Fastest (the options menu's, game state +0xFC = 3). The AI plays both sides (lockstep --auto), so a
          battle reaches its end, its boss's death and its aftermath within a longer run. Rows whose load state has
          no deployed unit (field scenes) are skipped.
Without ROW/FILE: every row of the disc with a load state.
"""
import os, re, sys, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'text'))
from libretro_host import Host
from sf3trace import blob_of
import scene_states, x5lib

CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll'
RECORDS, STRIDE = 0x06033BE0, 0xB0
GS_PTR = 0x0602A054


def boost(h):
    """True when the state has deployed player units (then changed)"""
    n = 0
    for cid in range(60):
        r = RECORDS + STRIDE * cid
        if h.read(r + 0x99, 1)[0] and h.read(r + 0x97, 1)[0] == 0:
            h.write(r + 0x10, (400).to_bytes(2, 'big'))          # max HP
            h.write(r + 0x82, (400).to_bytes(2, 'big'))          # HP
            h.write(r + 0x14, bytes([200, 200, 200, 9]))          # attack, defence, agility, move (bases)
            h.write(r + 0x85, bytes([200, 200, 200, 9]))          # and current
            n += 1
    if n:
        gs = h.r32(GS_PTR)
        h.write(gs + 0xFC, b'\x03')                               # message speed: Fastest
    return n


KINDS = {'boost': boost}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('kind', choices=sorted(KINDS))
    ap.add_argument('rows', nargs='*')
    ap.add_argument('--disc', default='S3')
    ap.add_argument('--list', action='store_true', help='only list what would be made')
    a = ap.parse_args()
    disc = a.disc.upper()
    if disc == 'S3':
        rows, states = scene_states.scene_files(), os.path.join(scene_states.WORK, 'runs', 'scenes')
        cue = os.path.splitext(x5lib.DISCS['S3'])[0] + '.cue'
    else:
        s = scene_states.disc_setup(disc)
        rows, states, cue = s['rows'], s['states'], s['cue']
    want = set()
    for x in a.rows:
        if x.isdigit(): want.add(int(x))
        else:
            f = x.upper() if x.upper().endswith('.BIN') else x.upper() + '.BIN'
            want |= {n for n, g in rows.items() if g == f}
    bases = []
    for fn in sorted(os.listdir(states)):
        mo = re.fullmatch(r'sc(\d+)((?:_\w+?)?)_load\.state', fn)
        if not mo or '_syn' in fn or (want and int(mo.group(1)) not in want): continue
        bases.append((int(mo.group(1)), mo.group(2), fn))
    if a.list:
        for n, tag, fn in bases: print(n, rows.get(n), fn)
        return
    h = Host(core=CORE, options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
    h.load_game(cue)
    made = 0
    for n, tag, fn in bases:
        h.load_state(blob_of(os.path.join(states, fn)))
        k = KINDS[a.kind](h)
        out = f'sc{n}{tag}_syn{a.kind}_load.state'
        if not k:
            continue
        h.save_state(os.path.join(states, out))
        made += 1
        print(f'{fn} -> {out} ({k} units)' if a.kind == 'boost' else f'{fn} -> {out}', flush=True)
    print(f'{made} {a.kind} states made from {len(bases)} load states')


if __name__ == '__main__':
    main()
