"""Phase 5 same-behaviour check of OPT_WIDE_MONSTER_IDS (docs/WIDE_MONSTER_IDS.md section 5): the look tables read through the
bank, in a battle. emu/lockstep.py, as wide_ids_battle_test.py (phase 3, 4), but with SEVERAL switch-on modules installed
in the second run (X005, X007, X008, X012, X013, X014, X017): each is written where RAM holds the original (as lockstep
installs one), again whenever the game reloads it, and their overflow code goes into both runs' states.

    python -I tools/decomp/wide_ids_look_battle_test.py DIR_ON STATE [--frames 600]

DIR_ON: build_modules.py output of the seven modules built with --opt WIDE_MONSTER_IDS (and MON_BANK_FILE the id of a
file the test disc holds the bank in: the cue is the S3 test disc, SF3_CUE). Run 1 plays the originals, run 2 the switch-on
modules; the unit records' +0x72/+0x73 are left out of the comparison (wide_ids_battle_test.Masked).
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'data')]
import wide_ids_battle_test as bt
import lockstep, funcdiff
from common import disc

MODS = {'X005': 0x0603C900, 'X007': 0x06054500, 'X008': 0x06054500, 'X012': 0x06070000, 'X013': 0x06080000,
        'X014': 0x06088000, 'X017': 0x06088000}
EXTRAS = []                       # [(name, base, original, switch-on)] besides X012, which lockstep itself installs


class Multi(bt.Masked):
    def run(self, frames=1):
        super().run(frames)
        for name, base, orig, mod in EXTRAS:          # a module the game reloaded from the disc: the switch-on build again
            if self.read(base, len(orig)) == orig: self.write(base, mod)


real_install = lockstep.install


def install(h, base, module, orig, plan=None):
    left = real_install(h, base, module, orig, plan)
    for name, b, o, m in EXTRAS: left += real_install(h, b, m, o)
    return left


def overflow_all(_):
    out = []
    for name in MODS:
        out += funcdiff.overflow(os.path.join(DIR_ON, name + '.BIN'))
    return out


if __name__ == '__main__':
    DIR_ON = sys.argv[1]
    d3 = disc('S3')
    for name, base in MODS.items():
        if name == 'X012': continue
        EXTRAS.append((name, base, d3.read(name + '.BIN'), open(os.path.join(DIR_ON, name + '.BIN'), 'rb').read()))
    lockstep.Host = Multi
    lockstep.install = install
    lockstep.overflow = overflow_all
    orig12 = os.path.join(os.environ.get('TMP', '.'), 'X012_original.BIN')
    open(orig12, 'wb').write(d3.read('X012.BIN'))
    sys.argv[1:2] = [os.environ.get('SF3_CUE', os.path.join(ROOT, '..', 'GS-9203_V1.001.cue')), orig12,
                     os.path.join(DIR_ON, 'X012.BIN'), '06070000']
    sys.argv += ['--auto', '--freeze-rng']
    try:
        lockstep.main()
    except SystemExit as e:
        code = e.code
    else:
        code = 0
    for tab in bt.RECS:
        s = [n for a, n in bt.seen if a == tab]
        half = len(s) // 2
        print(f'table {tab:08X}: units with +0x72 set, run 1 max {max(s[:half] or [0])}, run 2 max {max(s[half:] or [0])}')
    sys.exit(code)
