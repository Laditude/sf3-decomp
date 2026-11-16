"""The HQ Bestiary's "met so far" test (switch OPT_HQ_BESTIARY; docs/BESTIARY.md): a monster counts as met when a battle
it is placed in has been won (battle-won flag 0x380 + the battle's id, which the save keeps). The expected list comes
from the save's flags and the data block (tools/data/bestiary.py); the game's from the overlay's own array (bst_met,
its address in bestiary.map) while the Bestiary is open.

    python -I emu/bestiary_test.py states [STATE ...]
        per chapter, the entries the save's flags make met (default: every S3 save state of the user's)
    python -I emu/bestiary_test.py game CUE OUT [--state S] [--enter] [--won 0x53,0x54] [--build DIR]
        the game on the image CUE (built with the switch: the HQ scene, X004.BIN): the state (the user's JP state 7, in
        the HQ; --enter: state 3 at Destonia's port, through its exit 12 into the HQ, which loads the HQ's scene and
        map from the image), the leader placed behind the bookcase facing it, C pressed; the overlay's array compared
        with the flags' (--won: battle ids whose won flags are set first: a SYNTHETIC state, labelled so); a
        screenshot of each chapter's list (OUT/met_chapterN.png). Exit 1 when they differ."""
import os, sys, glob, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from paths import WORK                                      # noqa: E402

BUILD = os.path.join(WORK, 'decomp_build', 'S3', 'bestiary')
FLAGS = 0x06030FA0                                          # X002's story flags: flag f in byte f >> 3, bit f & 7
STATES = ['E:/RetroArch-Win64/states/Beetle Saturn/Shining Force III - Scenario 3 - Hyouheki no Jashinguu (Japan).state*',
          'E:/RetroArch-Win64/states/Beetle Saturn/GS-9203_V1.001.state*']
STATE7 = STATES[0][:-1] + '7'
STATE3 = STATES[0][:-1] + '3'


def block(build=BUILD):
    """[[(monster id, [battle ids])] per chapter] from the data block"""
    b = open(os.path.join(build, 'bestiary_data.bin'), 'rb').read()
    magic, ver, nch, n = struct.unpack_from('>IBBH', b, 0)
    assert magic == 0x42535459, 'not a Bestiary block'
    counts = list(b[8:8 + nch])
    p = 8 + nch + ((8 + nch) & 1)
    out = []
    for c in counts:
        ch = []
        for _ in range(c):
            ch.append((b[p], list(b[p + 2:p + 2 + b[p + 1]])))
            p += 2 + b[p + 1]
        out.append(ch)
    return out


def won(flagbytes, battle):
    f = 0x380 + (battle & 0x7F)
    return bool(flagbytes[(f >> 3) - 0x70] >> (f & 7) & 1)


def expected(chapters, flagbytes):
    return [[int(any(won(flagbytes, b) for b in bs)) for _, bs in ch] for ch in chapters]


def names():
    import csv
    p = os.path.join(WORK, 'data', 'S3', 'monsters.csv')
    return {int(r['id'], 16): r['name'] for r in csv.DictReader(open(p, encoding='utf-8'))}


def states_main(paths):
    import state_patch as sp
    ch, nm = block(), names()
    for path in paths or [p for g in STATES for p in sorted(glob.glob(g)) if not p.endswith('.png')]:
        b = sp.load_blob(path)
        fb = sp.read(b, FLAGS + 0x70, 16, sp.offsets(b))
        battles = [k + 220 for k in range(0x51, 0x80) if won(fb, k)]      # S3's battle id 0x51 is battle 301
        exp = expected(ch, fb)
        print('%s: battles won %s' % (os.path.basename(path), ' '.join(map(str, battles)) or '-'))
        for k, (c, e) in enumerate(zip(ch, exp)):
            if any(e):
                print('   chapter %d: %d of %d met: %s' % (k + 1, sum(e), len(e),
                                                       ', '.join(nm.get(i, hex(i)) for (i, _), m in zip(c, e) if m)))


def install_scene(h, cue):
    """the image's build of the HQ scene the state is in (X1DST_J) written into RAM where RAM holds the disc's file"""
    sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'disc'))
    from iso import Iso
    from build_disc import parse_cue
    iso = Iso(parse_cue(cue)[0]['file'])
    e = {x['name']: x for x in iso.walk()}['X1DST_J.BIN']
    new = iso.read(e['lba'], e['size'])
    orig = open(os.path.join(WORK, 'S3', 'scenes', 'X1DST_J.BIN'), 'rb').read()
    ram = h.read(0x0605E000, len(orig))
    for i in range(0, len(orig), 2):
        if ram[i:i + 2] == orig[i:i + 2] != new[i:i + 2]:
            h.write(0x0605E000 + i, new[i:i + 2])


def game_main(o):
    from libretro_host import Host, POKE_CORE
    nm_map = {p[2]: int(p[0], 16) for p in (ln.split() for ln in open(os.path.join(o.build, 'bestiary.map'))) if len(p) == 3}
    met_at = nm_map['_bst_met']
    ch = block(o.build)
    os.makedirs(o.out, exist_ok=True)
    h = Host(core=POKE_CORE, options={'beetle_saturn_cart': 'Auto Detect'})
    h.load_game(o.cue)
    h.load_state(o.state or (STATE3 if o.enter else STATE7))
    h.run(5)
    if o.enter:
        h.write(h.r32(0x0602A06C) + 4, struct.pack('>I', 12))
        h.run(420)
    else:                                       # a state saved in the HQ holds the disc's scene file: the image's
        install_scene(h, o.cue)                 # build written over it (bytes the state holds as the disc's)
    for b in o.won:
        f = 0x380 + (b & 0x7F)
        v = h.read(FLAGS + (f >> 3), 1)[0] | 1 << (f & 7)
        h.write(FLAGS + (f >> 3), bytes([v]))
    gs = h.r32(0x0602A054)
    lead = h.r32(0x0605C5B0 + 4 * h.read(gs + 0x100, 1)[0])
    h.write(lead + 12, struct.pack('>i', 944 << 16))           # behind the bookcase (cells 28-29, 29), facing it
    h.write(lead + 20, struct.pack('>i', 975 << 16))
    h.write(lead + 8, struct.pack('>H', 0x8000))
    h.run(10)
    h.hold('R', 4, 4)                                          # Saturn C: examine
    h.run(300)
    fb = h.read(FLAGS + 0x70, 16)
    exp = expected(ch, fb)
    got, k = [], 0
    raw = h.read(met_at, sum(len(c) for c in ch))
    for c in ch:
        got.append(list(raw[k:k + len(c)]))
        k += len(c)
    bad = [(i + 1, j) for i, (e, g) in enumerate(zip(exp, got)) for j, (x, y) in enumerate(zip(e, g)) if x != y]
    label = 'SYNTHETIC (battle-won flags set by hand: %s)' % ', '.join('%d' % (b + 220) for b in o.won) if o.won else 'real play'
    print('%s, %s: battles won %s' % (os.path.basename(o.state or (STATE3 if o.enter else STATE7)), label,
                                      ' '.join('%d' % (k + 220) for k in range(0x51, 0x80) if won(fb, k)) or '-'))
    for i, (e, g) in enumerate(zip(exp, got)):
        print('   chapter %d: expected %d of %d met, the game %d' % (i + 1, sum(e), len(e), sum(g)))
    for i in range(len(ch)):
        h.screenshot(os.path.join(o.out, 'met_chapter%d.png' % (i + 1)))     # the core's 330 x 224 frame
        h.hold('RIGHT', 4, 4)
        h.run(200)
    h.close()
    print('differences: %s' % (bad or 'none'))
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    s = sub.add_parser('states'); s.add_argument('paths', nargs='*')
    g = sub.add_parser('game'); g.add_argument('cue'); g.add_argument('out')
    g.add_argument('--state'); g.add_argument('--enter', action='store_true')
    g.add_argument('--won', default='', type=lambda v: [int(x, 0) for x in v.split(',') if x])
    g.add_argument('--build', default=BUILD)
    o = ap.parse_args()
    if o.cmd == 'states': return states_main(o.paths)
    return game_main(o)


if __name__ == '__main__':
    sys.exit(main() or 0)
