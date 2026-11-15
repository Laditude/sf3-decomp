"""Phase 3 same-behaviour check of OPT_WIDE_MONSTER_IDS (docs/WIDE_MONSTER_IDS.md section 5): emu/lockstep.py with the unit
records' +0x72/+0x73 left out of the compared logic memory (the switch-on writer fills +0x72, the original leaves it 0),
and a count of the units whose +0x72 is set in each run.

    python -I tools/decomp/wide_ids_battle_test.py ORIGINAL_X012.BIN HYBRID_X012.BIN STATE [--frames 600]

Same arguments after the module files as lockstep.py (cue is the S3 test disc, base 06070000, --auto --freeze-rng).
Run 1 plays the original X012, run 2 the switch-on hybrid.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'emu'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'text'))
import lockstep, libretro_host

RECS = (0x060312A0, 0x06033BE0)     # the two record tables of LOGIC (monsters from unit 0x80, characters), 60 each
seen = []                           # per LOGIC read of a record table: how many records had +0x72 set (unmasked)


class Masked(libretro_host.Host):
    def read(self, addr, n):
        d = super().read(addr, n)
        if addr in RECS and n == 60 * 0xB0:
            b = bytearray(d)
            seen.append((addr, sum(1 for i in range(60) if b[i * 0xB0 + 0x72] or b[i * 0xB0 + 0x73])))
            for i in range(60): b[i * 0xB0 + 0x72] = b[i * 0xB0 + 0x73] = 0
            return bytes(b)
        return d


lockstep.Host = Masked
if __name__ == '__main__':
    sys.argv[1:1] = [os.environ.get('SF3_CUE', os.path.join(ROOT, '..', 'GS-9203_V1.001.cue'))]
    sys.argv[4:4] = ['06070000']
    sys.argv += ['--auto', '--freeze-rng']
    try:
        lockstep.main()
    except SystemExit as e:
        code = e.code
    else:
        code = 0
    for tab in RECS:
        s = [n for a, n in seen if a == tab]
        half = len(s) // 2
        print(f'table {tab:08X}: units with +0x72 set, run 1 max {max(s[:half] or [0])}, run 2 max {max(s[half:] or [0])}')
    sys.exit(code)
