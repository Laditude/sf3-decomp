"""wide-ids-fixes (2 Dec 2026, review B 12): S3 battle 329's unit88_join / unit88_hold change a monster's type in place, in sh2emu.

    python -I tools/decomp/wide_ids_329_test.py SCENE_ON SCENE_OFF [STATE]

SCENE_ON / SCENE_OFF: X1BTL329.BIN built by scenes.py (SCENES_PACK=1) with HYBRID_EXTRA_CFLAGS=-DOPT_WIDE_MONSTER_IDS=1 and without.
STATE: a real S3 battle state (default: the battle 10 state of the user's states folder). SYNTHETIC: no real state is in battle 329
(Synbios's meeting with the Ally Dragon), so a real battle's engine (X002, X012, X013) holds the scene file written at 0x0605E000 and
the monster unit 0x88's record is planted: type 0x10 (+0x72 = 0x10 as OPT_WIDE_MONSTER_IDS writes it, +0x78 = 0x10).
  switch on : unit88_join -> +0x72 = 0xA5, +0x78 = 0xA5, +0x97 = 1; unit88_hold -> +0x72 = 0x97, +0x78 = 0x97, +0x97 = 0
  switch off: +0x78 as before, +0x72 untouched (0x10)
Exits 1 on any difference.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools'), os.path.join(ROOT, 'tools', 'sh2')]
from beetle import load
from harness import COMMON_STUBS

STATE = 'E:/RetroArch-Win64/states/Beetle Saturn/GS-9203_V1.001 b10.state1'
SCENE, JOIN, HOLD = 0x0605E000, 0x06061690, 0x060616CC
REC88 = 0x0602BAA0 + 0x88 * 0xB0
SP = 0x060FF400


def run(path, state):
    c, _ = load(state)
    c.stubs.update(COMMON_STUBS)
    c.max_steps = 5_000_000
    c.write_bytes(SCENE, open(path, 'rb').read())
    def poke():
        c.write_bytes(REC88 + 0x72, bytes([0x00, 0x10]))     # +0x72 = 0x10 (big-endian halfword)
        c.write_bytes(REC88 + 0x78, bytes([0x10]))
        c.write_bytes(REC88 + 0x97, bytes([0x55]))
    def rec():
        d = c.read_bytes(REC88, 0xB0)
        return d[0x72] << 8 | d[0x73], d[0x78], d[0x97]
    out = {}
    poke(); c.steps = 0; c.call(JOIN, sp=SP); out['join'] = rec()
    poke(); c.steps = 0; c.call(HOLD, sp=SP); out['hold'] = rec()
    return out


def main():
    on, off = sys.argv[1], sys.argv[2]
    state = sys.argv[3] if len(sys.argv) > 3 else STATE
    bad = 0
    for name, path, want in (('on', on, {'join': (0xA5, 0xA5, 1), 'hold': (0x97, 0x97, 0)}),
                             ('off', off, {'join': (0x10, 0xA5, 1), 'hold': (0x10, 0x97, 0)})):
        got = run(path, state)
        ok = got == want
        bad += not ok
        print(f"switch {name}: join (+0x72, +0x78, +0x97) {tuple(hex(x) for x in got['join'])}, hold {tuple(hex(x) for x in got['hold'])} "
              f"{'ok' if ok else 'DIFFERENT, wanted ' + str(want)}  (SYNTHETIC record on a real battle state)")
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
