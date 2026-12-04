"""The draw of OPT_SINGLE_WEAPON, as compiled: decomp/include/single_weapon.h (the body of X039's x039_single_refuses, which
X002's x002_can_equip calls) against tools/builder/single_weapon.py's draw_type, in tools/sh2emu.py.

    python -I tools/decomp/single_weapon_probe.py

For ten seeds, ids 0-57 in threes plus 59, 60, 100 and 127, and forty records (types at +0x5A-+0x5D with zeros anywhere, accessory types at
+0x5E-+0x61): sw_refuses(r, id, t) is 1 exactly when t is a weapon type (below 100) other than the drawn one, for t in
0, 9-20, 23, 99, 100 and 130; an id of 60 or more and a t of 100 or more are never refused. Exits 1 on any difference (4 Dec 2026, x2r).
"""
import os, sys, random, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'builder'))
import hybrid
import single_weapon as sw
from sh2emu import SH2

PROBE = r'''
#include "sf3.h"
#include "single_weapon.h"
u32 p_refuses(const u8 *r, u32 id, u32 t) { return sw_refuses(r, id, t); }
u32 p_type(const u8 *r, u32 id) { return sw_single_type(r, id); }
'''


def main():
    work = tempfile.mkdtemp()
    bad, n = [], 0
    rnd = random.Random(404)
    for seed in (1, 2, 123456, 4242, 99999, 2147483647, 77, 31337, 1000003, 55555555):
        src, obj, binp = (os.path.join(work, f'p{seed}{e}') for e in ('.c', '.o', '.bin'))
        open(src, 'w').write(PROBE)
        hybrid.run([hybrid.tool('gcc'), *hybrid.CFLAGS, f'-DOPT_SINGLE_WEAPON={seed}', '-I', os.path.join(ROOT, 'decomp', 'include'),
                    '-c', src, '-o', obj])
        hybrid.run([hybrid.tool('objcopy'), '-O', 'binary', '-j', '.text', obj, binp])
        syms = {}
        for ln in hybrid.run([hybrid.tool('nm'), obj]).splitlines():
            p = ln.split()
            if len(p) == 3 and p[1] in 'Tt': syms[p[2].lstrip('_')] = int(p[0], 16)
        cpu = SH2()
        cpu.map(0x06000000, 0x2000, open(binp, 'rb').read())
        cpu.map(0x06010000, 0x1000)
        cpu.map(0x060FF000, 0x1000)
        rec = 0x06010000

        def call(f, *a):
            return cpu.call(0x06000000 + syms[f], *a, sp=0x060FFFF0) & 0xFFFFFFFF
        for tr in range(40):
            own = [rnd.choice([0, 0, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23]) for _ in range(4)]
            if tr < 8: own = [(10 + tr, 0, 0, 0), (0, 0, 0, 0), (11, 12, 0, 13), (0, 14, 15, 16), (10, 11, 12, 13), (0, 0, 0, 17),
                              (17, 0, 0, 0), (0, 0, 18, 0)][tr]
            cpu.write_bytes(rec, bytes(0xB0))
            for k, v in enumerate(own): cpu.wb(rec + 0x5A + k, v)
            for k in range(4): cpu.wb(rec + 0x5E + k, rnd.choice([0, 100, 101, 105]))
            for i in list(range(0, 60, 3)) + [59, 60, 100, 127]:
                want = sw.draw_type(seed, i, [v for v in own if v]) if i < 60 else None
                if i < 60 and call('p_type', rec, i) != want:
                    bad.append(f'seed {seed} id {i} own {own}: C {call("p_type", rec, i)}, python {want}')
                for t in (0, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 23, 99, 100, 130):
                    ref = int(i < 60 and t < 100 and t != want)
                    n += 1
                    if call('p_refuses', rec, i, t) != ref:
                        bad.append(f'seed {seed} id {i} own {own} t {t}: refuses {call("p_refuses", rec, i, t)}, wanted {ref}')
                        break
            if len(bad) > 10: break
    print(f'single_weapon_probe: {n} calls, {len(bad)} differences')
    for b in bad[:10]: print('  ' + b)
    sys.exit(1 if bad else 0)


main()
