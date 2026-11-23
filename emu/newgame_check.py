"""(23 Nov 2026, playtest P4; docs/ENGINE_NOTES.md "A new game run twice")

    python -I emu/newgame_check.py STATE X033.BIN

STATE: a Beetle state just after a new game; X033.BIN: the bank's X033 build (or the disc's X033). Every start row of
the X033 (0x0607D4E6, 32-byte rows: the character, class, level) checked against the character's record: the
class (+0x78) and level (+0x13) the row's, and max HP, MP, attack, defence, agility (+0x10 u16, +0x12, +0x14-+0x16) inside
what ONE run of X033 export 0 (x033_new_game 0x0607807C) on a cleared record can give: the class row's first values
(curve[1], x033_level_up at level 1 with HP 0) plus, for each level 1 .. lv-1, a gain (d + r1 + r2) / 256 with r1, r2 in
0..127 (x033_growth / x033_growth_promoted, the caps 999 / 250). A record outside that range had X033 run on it twice
(or on another scenario's record). Prints one line per row and a verdict; exit 1 when any row is outside."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from beetle import load
B, CH = 0x06078000, 0x06033BE0
st, xf = sys.argv[1], sys.argv[2]
x = open(xf, 'rb').read()
c = load(st)
if isinstance(c, tuple): c = c[0]
CL, ST = 0x06079030 - B, 0x0607D4E6 - B


def row(ch, cls):
    p = CL
    while x[p] != 0xFF:
        if x[p] == ch and x[p + 1] == cls: return p
        p += 123
    return None


def d_of(lv, cv, promoted):
    """x033_growth_promoted / x033_growth's d (integer, as the C: s32 arithmetic, division toward zero)"""
    def div(a, b): return int(a / b)
    if promoted:
        if lv <= 4: return (cv[2] - cv[1]) << 6
        if lv <= 9: return div((cv[3] - cv[2]) << 8, 5)
        if lv <= 14: return div((cv[4] - cv[3]) << 8, 5)
        if lv <= 19: return div((cv[5] - cv[4]) << 8, 5)
        if lv <= 29: return div((cv[6] - cv[5]) << 8, 10)
        return div((cv[7] - cv[6]) << 8, 69)
    if lv <= 4: return (cv[2] - cv[1]) << 6
    if lv <= 9: return div((cv[3] - cv[2]) << 8, 5)
    if lv <= 11: return (cv[4] - cv[3]) << 7
    if lv <= 13: return (cv[5] - cv[4]) << 7
    if lv <= 16: return div((cv[6] - cv[5]) << 8, 3)
    return div((cv[7] - cv[6]) << 8, 13)


def rng(cls, lv, cv, cap):
    lo = hi = cv[1]
    for l in range(1, lv):
        d = d_of(l, cv, cls > 31)
        glo, ghi = int(d / 256), int((d + 254) / 256)
        lo, hi = min(lo + glo, cap), min(hi + ghi, cap)
    return lo, hi


bad = 0
e = ST
while x[e] != 0xFF:
    ch, cls, lv = x[e], x[e + 1], x[e + 2]
    r = CH + 0xB0 * ch
    have = [c.rw(r + 0x10), c.rb(r + 0x12), c.rb(r + 0x14), c.rb(r + 0x15), c.rb(r + 0x16)]
    w = row(ch, cls)
    rc, rl = c.rb(r + 0x78), c.rb(r + 0x13)
    probs = []
    if rc != cls: probs.append(f'class {rc:#x} (row {cls:#x})')
    if rl != lv: probs.append(f'level {rl} (row {lv})')
    ranges = []
    if w is None:
        probs.append('no class row')
    else:
        for k, name in enumerate(('hp', 'mp', 'att', 'def', 'agi')):
            cv = x[w + 2 + 8 * k: w + 10 + 8 * k]
            lo, hi = rng(cls, lv, cv, 999 if k == 0 else 250)
            ranges.append(f'{name} {have[k]} [{lo}-{hi}]')
            if not lo <= have[k] <= hi: probs.append(f'{name} {have[k]} outside {lo}-{hi}')
    bad += bool(probs)
    print(f'{ch:2d} cls {cls:#04x} lv {lv:2d}: ' + ', '.join(ranges) + ('  <-- ' + '; '.join(probs) if probs else '  ok'))
    e += 32
print(f'{os.path.basename(st)}: {bad} of the start rows outside one X033 run' if bad else
      f'{os.path.basename(st)}: every start row inside one X033 run (class, level, five stats)')
sys.exit(1 if bad else 0)
