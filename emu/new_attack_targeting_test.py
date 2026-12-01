"""NEW_ATTACK_TARGETING (X012's reach diamonds of radius 4 and 5; 1 Dec 2026; docs/ENGINE_NOTES.md "New attack targeting"),
off against on, sh2emu with funcdiff's Runner on a real battle state (Work/states/GS-9203_V1.001 b10.state5: the S3 JP's battle 10):
    python -I tools/decomp/build_modules.py --pack --out $TMP/off X012
    python -I tools/decomp/build_modules.py --pack --opt NEW_ATTACK_TARGETING --out $TMP/on X012
    TMP=... FIX_OFF=off FIX_ON=on python -I emu/new_attack_targeting_test.py
Each case plants a weapon's range byte (item row +5) on the item a unit wields and runs x012_mark_weapon_range (0x06071FA8, the
player's reach and target list: the collector 0x06071AEC) for it, on the state's own map (attributes 0x060B6000, range map 0x060B9000).
The cells the run marks 2 are compared with the plan's pattern worked out here: the plain |dx| + |dy| diamond of radius max, less the
diamond of radius min - 1 (heights as the tables: radius 1-3 the original's squares, read from the module; radius 4 and 5 38 + 9 (R -
distance), rounded; terrain 0 and off-map cells never). Ranges up to 3 must write exactly what the off build writes (the original's
weapons unchanged). A MOD BUILD's state: the 4 and 5 ranges are planted, no original weapon has them."""
import sys, os, math
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv, _argv = sys.argv[:1], sys.argv
from fixbatch_test import Case, F, SCR                      # noqa: E402

REC = lambda u: 0x06033BE0 + u * 0xB0 if u < 60 else 0x0602BAA0 + u * 0xB0
RANGE, ATTR = 0x060B9000, 0x060B6000


def be(v, n=4):
    return (v & ((1 << (8 * n)) - 1)).to_bytes(n, 'big')


def dh(R, x, y):
    return int(math.floor(38 + 9 * (R - math.hypot(x, y)) + 0.5))


def table(off, r):
    """radius r's squares {(dx, dy): largest height difference}: 0-3 from the module's table, 4-5 the formula"""
    if r >= 4:
        return {(x, y): (0 if not (x or y) else dh(r, x, y)) for y in range(-r, r + 1) for x in range(-r, r + 1) if abs(x) + abs(y) <= r}
    base = 0x06070000
    ent = 0x0607B97C + 8 * r - base
    ptr = int.from_bytes(off[ent:ent + 4], 'big')
    n = off[ent + 4]
    out = {}
    for k in range(n):
        o = ptr - base + 3 * k
        out[(int.from_bytes(off[o:o + 1], 'big', signed=True), int.from_bytes(off[o + 1:o + 2], 'big', signed=True))] = off[o + 2]
    return out


def main():
    c = Case('X012', 0x06070000)
    R = c.R.c
    # a unit on the field with a weapon: records' +0x99 on the field, +0x2C the weapon, +0x7C / +0x7E its cell
    ITEM = lambda i: R.call(0x0602A1EC, i)                  # X002's item row getter (this state's rows are at 0x060F6740, not 0x0602D54C)
    units = [u for u in list(range(60)) + list(range(0x80, 0xBC)) if R.rb(REC(u) + 0x99) and R.rb(REC(u) + 0x2D) | R.rb(REC(u) + 0x2C)]
    cand = [(u, (R.rw(REC(u) + 0x2C) & 0x1FF), R.rb(REC(u) + 0x7C), R.rb(REC(u) + 0x7E)) for u in units if u < 60]
    print('units with a weapon on the field (id, item, x, y):', cand[:8])
    u, item, ux, uy = cand[0]
    h0 = lambda x, y: (int.from_bytes(bytes(R.rb(ATTR + 2 * (y * 64 + x) + i) for i in (0, 1)), 'big') >> 8)
    terr = lambda x, y: int.from_bytes(bytes(R.rb(ATTR + 2 * (y * 64 + x) + i) for i in (0, 1)), 'big') & 15
    bad = 0
    for rng in (0x11, 0x22, 0x32, 0x13, 0x33, 0x14, 0x24, 0x44, 0x41, 0x54, 0x51, 0x52, 0x55, 0x53, 0x15, 0x66):
        c.R.fixed = [(a, b) for a, b in c.R.fixed if not (ITEM(item) <= a < ITEM(item) + 24)]
        c.plant(ITEM(item) + 5, bytes([rng]))
        lst = SCR + 0x400
        ro, rh = c.run(0x06071FA8, (u, lst, RANGE, ATTR))
        far, near = rng >> 4, rng & 15
        marked = lambda res: {(i & 63, i >> 6) for i in range(4096) if res[1][0].get(RANGE + i) == 2}
        mo, mh = marked(ro), marked(rh)
        exp = set()
        if far <= 5:
            fr = table(c.off, far)
            nr = table(c.off, max(near - 1, 0)) if near - 1 > 0 else {}
            for (dx, dy), d in fr.items():
                x, y = ux + dx, uy + dy
                if not (0 <= x < 64 and 0 <= y < 64) or terr(x, y) == 0:
                    continue
                dd = abs(h0(ux, uy) - h0(x, y))
                if dd > d or ((dx, dy) in nr and dd <= nr[(dx, dy)]):
                    continue
                exp.add((x, y))
        n_on = rh[0][1] if rh[0][0] == 'ret' else rh[0]
        same_off = F.same(ro, rh)
        if near > far:                       # min above max: no weapon (the off build marks the radius-max cells: its empty near diamond cuts nothing)
            ok = mh == exp
            note = f'min > max, off marks {len(mo)}'
        elif far <= 3:
            ok = same_off and mh == exp
            note = 'on == off' if same_off else 'on != off'
        else:
            ok = mh == exp and (not mo or mo != mh)
            note = f'off marks {len(mo)}'
        bad += not ok
        print(f'range {rng:#04x} (max {far}, min {near}): on marks {len(mh)} cells, expected {len(exp)}; {note}; count {n_on}: '
              f'{"PASS" if ok else "FAIL"}' + ('' if ok else f' (on - exp {sorted(mh - exp)[:6]}, exp - on {sorted(exp - mh)[:6]})'))
    print('RESULT', 'PASS' if not bad else f'FAIL ({bad})')
    return bad


if __name__ == '__main__':
    sys.exit(1 if main() else 0)
