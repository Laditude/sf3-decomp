"""MENU_SMART_TARGET as "S1 targeting" (2 Dec 2026; docs/ENGINE_NOTES.md "S1 targeting vs S3 targeting"): X012 x012_mark_spell_range
(export 14, 0x06072088) -> x012_spell_mark -> x012_hurt_first, a healing spell's candidate list, row On (S3 targeting, the default)
against Off (S1's rule), sh2emu with funcdiff's Runner on a real battle state (Work/states/GS-9203_V1.001 b10.state5, the S3 JP's
battle 10). Builds (S1T_BUILDS the folder, default Work/tmp/targeting/t; the module builds need SF3_WORK):
    python -I tools/decomp/build_modules.py --pack --out $T/s1t_off X012
    python -I tools/decomp/build_modules.py --pack --opt CONFIG_PAGE --opt MENU_SMART_TARGET --out $T/s1t_on X012
    python -I emu/s1_targeting_test.py
Heal (spell 0x11) at level 3 (reach 3) from each force member standing on the field; the flag byte 0x3A (field bits 0-1: 0 the
default = On, 1 = Off, 2 = On). Checks, per caster (and per SYNTHETIC HP poke set; the game itself could produce those):
 - the original (smt switch off build): the wounded first, lowest HP first, then the rest in the collector's order;
 - the build with the row, row default and On: the same list as the original, byte for byte;
 - the row Off: the unsorted collector's order (S1's), worked out here from the state's records and the diamond table (0x0607B97C:
   the far diamond's squares in table order, a unit at the first square it stands on, the caster last), the same set of units.
Exit 0 when every check passes."""
import sys, os
ROOT = os.environ.get('SF3SYNC_ROOT', os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
os.environ['SF3SYNC_ROOT'] = ROOT
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv, _argv = sys.argv[:1], sys.argv
os.environ['TMP'] = os.environ.get('S1T_BUILDS') or 'P:/Projects/Modding - SF3 Project/Work/tmp/targeting/t'
from fixbatch_test import Case, SCR, be                      # noqa: E402

RECS = {}


def REC(u):
    """a unit's record through X002's own export 11 (0x0602A084; ids 60 and up are not in the plain character table)"""
    if u not in RECS:
        os.environ['FIX_OFF'], os.environ['FIX_ON'] = 's1t_off', 's1t_on'
        RECS[u] = Case('X012', 0x06070000).run(0x0602A084, (u,))[0][0][1]
    return RECS[u]


FLAG3A, ATTR, SPELL, LEVEL = 0x06030FA0 + 0x3A, 0x060B6000, 0x11, 3
checks = []


def check(ok, what):
    checks.append(ok)
    print(('ok   ' if ok else 'FAIL ') + what)


def run(off_dir, on_dir, caster, field, pokes=()):
    os.environ['FIX_OFF'], os.environ['FIX_ON'] = off_dir, on_dir
    c = Case('X012', 0x06070000)
    for a, (hp, mx) in pokes:
        c.plant(REC(a) + 0x82, be(hp, 2)); c.plant(REC(a) + 0x10, be(mx, 2))
    c.plant(FLAG3A, bytes([field]))
    lst = SCR + 0x5000
    ro, rh = c.run(0x06072088, (caster, SPELL, LEVEL, lst, 0, ATTR))
    out = []
    for r in (ro, rh):
        m = r[1][0]
        ids, n = [], r[0][1] & 0xFFFF if r[0][0] == 'ret' else -1
        for i in range(max(n, 0) + 1):
            a = [m.get(lst + 2 * i + k) for k in (0, 1)]
            v = None if None in a else (a[0] << 8) | a[1]
            if v is None or v == 0xFFFF:
                break
            ids.append(v)
        out.append((n, ids))
    return out[0], out[1], c.R.c


def scan_order(R, caster, ids):
    """S1's order: the units of ids by the first square of the far diamond (radius 3) they stand on, the caster last"""
    cx, cy = R.rb(REC(caster) + 0x7C), R.rb(REC(caster) + 0x7E)
    ptr, cnt = R.rl(0x0607B97C + 3 * 8), R.rb(0x0607B97C + 3 * 8 + 4)
    sq = []
    for k in range(cnt):
        dx, dy = R.rb(ptr + 3 * k), R.rb(ptr + 3 * k + 1)
        sq.append((dx - 256 if dx > 127 else dx, dy - 256 if dy > 127 else dy))
    pos = {u: (R.rb(REC(u) + 0x7C) - cx, R.rb(REC(u) + 0x7E) - cy) for u in ids}
    key = lambda u: (u == caster, sq.index(pos[u]) if pos[u] in sq else 999)
    return sorted(ids, key=key)


def force_on_field():
    """the force's units on the active front: X012 x012_side_units (0x060747EC) for side 0 (ids 7, 31, 69, 70 in this state)"""
    os.environ['FIX_OFF'], os.environ['FIX_ON'] = 's1t_off', 's1t_on'
    c = Case('X012', 0x06070000)
    front = c.R.c.rb(c.R.c.rl(0x0602A054) + 0x101) if hasattr(c.R, 'c') else 3
    ro, _ = c.run(0x060747EC, (SCR + 0x6000, 0, front))
    m, ids = ro[1][0], []
    for i in range(ro[0][1]):
        ids.append((m[SCR + 0x6000 + 2 * i] << 8) | m[SCR + 0x6000 + 2 * i + 1])
    return ids


def main():
    _, _, R = run('s1t_off', 's1t_on', 0, 0)
    force = force_on_field()
    print('force members on the field (id, HP, max, x, y):', [(u, R.rw(REC(u) + 0x82), R.rw(REC(u) + 0x10), R.rb(REC(u) + 0x7C),
                                                          R.rb(REC(u) + 0x7E)) for u in force])
    sets = [('real HP', ())]
    if len(force) >= 3:
        a, b, d = force[:3]
        sets += [('SYNTHETIC: first 40/50, second 10/50, third 25/50 (every other one full)', tuple((u, (40, 50)) for u in [a]) +
                  ((b, (10, 50)), (d, (25, 50)))),
                 ('SYNTHETIC: the last of the list the most hurt', tuple((u, (50, 50)) for u in force) + ((force[-1], (3, 50)),))]
    shown_diff = 0
    for name, pokes in sets:
        for caster in force:
            o, on_def, _ = run('s1t_off', 's1t_on', caster, 0, pokes)[0:3]
            _, on_off, R = run('s1t_off', 's1t_on', caster, 1, pokes)
            _, on_on, _ = run('s1t_off', 's1t_on', caster, 2, pokes)
            ids = o[1]
            if len(ids) < 2:
                continue
            tag = f'[{name}] caster {caster}, list {ids}'
            check(o[0] == len(ids), f'{tag}: the original lists {o[0]} units')
            check(on_def[1] == ids and on_on[1] == ids, f'{tag}: row default / On = the original ({on_def[1]} / {on_on[1]})')
            want = scan_order(R, caster, ids)
            check(on_off[1] == want, f'{tag}: row Off = S1 order {on_off[1]}, expected {want}')
            check(sorted(on_off[1]) == sorted(ids), f'{tag}: row Off: the same units')
            if on_off[1] != ids:
                shown_diff += 1
    check(shown_diff > 0, f'at least one case where S3 and S1 targeting start on different units ({shown_diff})')
    print('PASS' if checks and all(checks) else 'FAIL')
    return 0 if checks and all(checks) else 1


if __name__ == '__main__':
    sys.exit(main())
