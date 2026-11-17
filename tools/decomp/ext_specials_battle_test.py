"""Same-behaviour check of OPT_EXTENDED_SPECIALS in real play (docs/EXTENDED_SPECIALS.md section 6, phases 2 and 6):
emu/lockstep.py with the switch-on modules that read or write a record's specials installed in the second run (X013, the
readers; X003, their helpers; X002, the block's loader; X031 and X033, the weapon-skill writers), each written where RAM
holds the original and again whenever the game reloads it, and the specials block the loader would leave in RAM planted in
both runs at each state's load (the merged tables' block, tools/data/specials_block.py: no character has a class special
past 255, so the game must play as the original).

    python -I tools/decomp/ext_specials_battle_test.py DIR_ON STATE... [--frames 4000]

DIR_ON: build_modules.py --pack output of X002 X003 X013 X031 X033 built with --opt EXTENDED_SPECIALS. Run 1 plays the
originals, run 2 the switch-on modules; --auto --freeze-rng (the autobattle: criticals and counters pick their specials
through x013_specials and x013_special_side).
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [HERE, os.path.join(ROOT, 'emu'), os.path.join(ROOT, 'tools', 'text'), os.path.join(ROOT, 'tools', 'data')]
import lockstep, funcdiff, libretro_host
import specials_block
from common import disc

MODS = {'X013': 0x06080000, 'X002': 0x0602A000, 'X003': 0x06036800, 'X031': 0x0604C800, 'X033': 0x06078000}
BLOCK_ADDR = int(__import__('re').search(r'define SPEC_BLOCK_ADDR\s+(0x[0-9A-Fa-f]+)',
            open(os.path.join(ROOT, 'decomp', 'include', 'registry_specials.h')).read()).group(1), 16)   # registry_specials.h SPEC_BLOCK_ADDR
EXTRAS = []                                            # [(name, base, original, switch-on)] besides X013, lockstep's own
BLOCK = specials_block.block_bytes(*specials_block.from_merged()[:2])[0]


class Multi(libretro_host.Host):
    on = False                                         # the switch-on run (install_extras sets it; each state load clears it)

    def load_state(self, *a, **k):
        r = super().load_state(*a, **k)
        self.on = False
        self.write(BLOCK_ADDR, BLOCK)                  # as x002_main's loader leaves it at boot (both runs: the original never reads it)
        return r

    def run(self, frames=1):
        super().run(frames)
        if not self.on: return
        for name, base, orig, mod in EXTRAS:           # a module the game reloaded from the disc: the switch-on build again
            if self.read(base, len(orig)) == orig: self.write(base, mod)


real_install, real_install_funcs = lockstep.install, lockstep.install_funcs
HELPERS = (0x06038600, 0x060386D0)                     # X003's x003_spec_full and x003_spec_row (registry_specials.h)


def install_extras(h):
    """each other module a slot at a time (lockstep.install_funcs: a packed hybrid; a slot RAM doesn't hold as the
    original, or that a stack word points into, stays original, and so do the functions whose code sits in it). X013's
    calls need X003's two helpers: a state saved inside x003_task's original code (the helpers' place) can't take them,
    and is reported"""
    left = []
    h.on = True
    for name, b, o, m in EXTRAS:
        funcs = lockstep.packed_funcs(os.path.join(DIR_ON, name + '.BIN'))
        left += real_install_funcs(h, b, m, o, funcs) if funcs else real_install(h, b, m, o)
    x3 = next(m for name, b, o, m in EXTRAS if name == 'X003')
    lo, hi = HELPERS
    if h.read(lo, hi - lo) != x3[lo - 0x06036800:hi - 0x06036800]:
        print('  X003\'s helpers could not be installed in this state (saved inside x003_task\'s original code)', flush=True)
    return left


def install(h, base, module, orig, plan=None):
    return real_install(h, base, module, orig, plan) + install_extras(h)


def install_funcs(h, base, module, orig, funcs, plan=None):
    return real_install_funcs(h, base, module, orig, funcs, plan) + install_extras(h)


def overflow_all(_):
    out = []
    for name in MODS: out += funcdiff.overflow(os.path.join(DIR_ON, name + '.BIN'))
    return out


if __name__ == '__main__':
    DIR_ON = sys.argv[1]
    d3 = disc('S3')
    for name, base in MODS.items():
        if name == 'X013': continue
        EXTRAS.append((name, base, d3.read(name + '.BIN'), open(os.path.join(DIR_ON, name + '.BIN'), 'rb').read()))
    lockstep.Host = Multi
    lockstep.install = install
    lockstep.install_funcs = install_funcs
    lockstep.overflow = overflow_all
    orig13 = os.path.join(os.environ.get('TMP', '.'), 'X013_original.BIN')
    open(orig13, 'wb').write(d3.read('X013.BIN'))
    sys.argv[1:2] = [os.environ.get('SF3_CUE', os.path.join(ROOT, '..', 'GS-9203_V1.001.cue')), orig13,
                     os.path.join(DIR_ON, 'X013.BIN'), '06080000']
    sys.argv += ['--auto', '--freeze-rng']
    lockstep.main()
