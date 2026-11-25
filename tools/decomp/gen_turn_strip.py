"""Writes decomp/include/turn_strip_offsets.h from data/turn_order_offsets.csv (the Turn order strip mod, option
TURN_ORDER_STRIP).

    python -I tools/decomp/gen_turn_strip.py [--check]     (--check: exit 1 when the header differs from what would be written)

The CSV (the mockups' round 7, 15 Nov 2026: Work/analysis/mockups_2026-11-15g) gives, per sprite sheet the strip can
show (S1-S3 and the PD: CBP*, CBE*, ENEMYS.CHP), where the sheet's front frame (F0, its first frame) goes against the
strip's 18 x 17 cell: dx, dy (the frame's top-left against the cell's top-left). The game draws the head from the
unit's own first frame, decompressed as X005 does, so the header needs no picture: most rows follow round 6's rule,
which X012's x012_ts_head computes on the frame (the cell's top on the first row with a drawn pixel, its 18 columns centred on the
crown: the middle of the widest run of drawn pixels in each of the first three rows, averaged, rounded half to even
as the mockups' Python did). This tool checks every row against that rule on the extracted frame (Work/data, from
tools/data/sprites.py: game data, never in the repository) and writes the rows the rule doesn't give (the wide
creatures' faces, Jade, the Skeleton) as exceptions keyed by a 32-bit hash of the frame's size and pixels (the same
hash x012_ts_head takes): a table of keys and values in an assembler string (the hybrid linker has no data sections, so X012
puts the table inside the code of the function that reads it). No two frames with other offsets share a key (checked
over every frame in the CSV).

Also written: the sprite ids left blank (no map picture in ENEMYS.CHP: the PD's Iom (first form) 0x143 and Zeon 0x146,
S2's second Hydra 0x151, Bulzome 0x159, Dark Kraken 0x16C, the Ally Dragon 0x17F: 0xC8 + the monster id; the user, 15
Nov 2026: blank for now)."""
import os, sys, csv, json, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
SRC = os.path.join(REPO, 'data', 'turn_order_offsets.csv')
OUT = os.path.join(REPO, 'decomp', 'include', 'turn_strip_offsets.h')
sys.path.insert(0, os.path.join(REPO, 'emu'))
sys.path.insert(0, os.path.join(REPO, 'tools', 'data'))
from paths import WORK                                                     # noqa: E402
import sprites                                                             # noqa: E402

DATA = os.path.join(WORK, 'data')
CELL = 18
BLANK = {0x143: "Iom's first form (PD)", 0x146: 'Zeon (PD)', 0x151: "S2's second Hydra", 0x159: 'Bulzome',
         0x16C: 'Dark Kraken', 0x17F: 'the Ally Dragon'}
_PNG, _MAN = {}, {}


def front_frame(disc, sheet):
    """(w, h, 16-bit pixels) of a sheet's first frame, as the game decompresses it (end codes 0x7FFF kept)"""
    f, n = sheet.split(':')
    if (disc, f) not in _MAN:
        _MAN[(disc, f)] = json.load(open(os.path.join(DATA, disc, 'sprites', 'manifests', f + '.json'), encoding='utf-8'))
    png = 'sprites/%s_%s.png' % (f.replace('.', '_'), n)
    sh = next((s for s in _MAN[(disc, f)]['sheets'] if s['png'] == png), None)
    if sh is None: raise SystemExit(f'turn_order_offsets.csv: no sheet {disc}/{sheet} in {DATA}')
    for e in sh['entries']:
        if sh['tables'][e['frames']][1] != 'F0':
            raise SystemExit(f'{disc}/{sheet}: an entry whose first frame isn\'t F0 (the strip takes the first frame)')
    fr = dict(sh['frames']) if isinstance(sh['frames'], list) else sh['frames']
    x, y, w, h = fr['F0'][:4]
    path = os.path.join(DATA, disc, 'sprites', png)
    if path not in _PNG: _PNG[path] = sprites.png_read(path)
    W, _, px = _PNG[path]
    return w, h, [px[(y + j) * W + x + i] for j in range(h) for i in range(w)]


def rule(w, h, px):
    """(x0, top): round 6's rule as x012_ts_head computes it; None for a frame with no drawn pixel"""
    drawn = lambda x, y: px[y * w + x] & 0x8000
    top = next((y for y in range(h) if any(drawn(x, y) for x in range(w))), None)
    if top is None: return None
    s, n = 0, 0
    for y in range(top, min(top + 3, h)):
        best, mid2, x = -1, 0, 0
        while x < w:
            if not drawn(x, y): x += 1; continue
            a = x
            while x < w and drawn(x, y): x += 1
            if x - a > best: best, mid2 = x - a, a + x - 1
        if best >= 0: s += mid2; n += 1
    q, r = divmod(s - 2 * (CELL // 2) * n, 2 * n)
    if r > n or (r == n and q & 1): q += 1
    return q, top


def key(w, h, px):
    v = (w << 8 | h) & 0xFFFFFFFF
    for p in px: v = ((v ^ p) * 16777619) & 0xFFFFFFFF          # FNV-1a's step over the 16-bit pixels (x012_ts_head)
    return v


def build():
    rows = list(csv.DictReader(open(SRC, encoding='utf-8')))
    exc, keys, n_rule = {}, {}, 0
    for r in rows:
        disc, sheet = r['sheet'].split('/', 1)
        w, h, px = front_frame(disc, sheet)
        x0, top = -int(r['dx']), -int(r['dy'])
        if r['crop rows'] != '%d-%d' % (top, top + 16): raise SystemExit(f'{r["sheet"]}: crop rows {r["crop rows"]} and dy {r["dy"]}')
        k = key(w, h, px)
        if keys.setdefault(k, (x0, top)) != (x0, top): raise SystemExit(f'{r["sheet"]}: key {k:08X} with two offsets')
        if rule(w, h, px) == (x0, top):
            n_rule += 1
            continue
        if not (0 <= x0 < 128 and 0 <= top < 128): raise SystemExit(f'{r["sheet"]}: an exception out of range ({x0}, {top})')
        exc.setdefault(k, [x0, top, []])[2].append(r['sheet'])
    # an exception's key must not be a frame the rule gives (another frame with the same key would take the exception)
    for k in exc:
        if keys[k] != tuple(exc[k][:2]): raise SystemExit(f'key {k:08X}: two offsets')
    items = sorted(exc.items())
    L = ['/* turn_strip_offsets.h: generated by tools/decomp/gen_turn_strip.py from data/turn_order_offsets.csv; edit the CSV, not this',
         ' * file. The Turn order strip (option TURN_ORDER_STRIP, X012\'s helpers): where a unit\'s head is cut from its first',
         ' * frame.',
         ' * %d of the CSV\'s %d sheets follow round 6\'s rule (x012_ts_head computes it); the %d below (%d different frames)'
         % (n_rule, len(rows), len(rows) - n_rule, len(items)),
         ' * don\'t: TS_EXCEPTION_TABLE is %d keys (.long: a hash of the frame\'s width, height and pixels, as x012_ts_head'
         % len(items),
         ' * takes it), then their values (.short: x0 << 8 | top, the frame column and row on the cell\'s top-left). An',
         ' * assembler string, put inside the code of the function that reads it: the hybrid linker has no data sections. */',
         '#ifndef TURN_STRIP_OFFSETS_H', '#define TURN_STRIP_OFFSETS_H', '',
         '#define TS_EXCEPTIONS %d' % len(items), '', '#define TS_EXCEPTION_TABLE \\']
    for k, (x0, top, sheets) in items:
        L.append('    "\\t.long 0x%08X\\n" /* %s */ \\' % (k, ', '.join(sheets[:3]) + (' ...' if len(sheets) > 3 else '')))
    for i in range(0, len(items), 8):
        vals = ','.join('0x%04X' % (x0 << 8 | top) for _, (x0, top, _s) in items[i:i + 8])
        L.append('    "\\t.short %s\\n" \\' % vals)
    L[-1] = L[-1][:-2]
    # the same table as C initialisers for the PC build (PLATFORM_PC: a const array instead of the code's own bytes)
    L += ['', '/* the same keys and offset bytes (x0, top) as C initialisers: PLATFORM_PC\'s const array (x012_ts_table) */',
          '#define TS_EXCEPTION_KEYS \\']
    for i in range(0, len(items), 4):
        L.append('    ' + ' '.join('0x%08Xu,' % k for k, _ in items[i:i + 4]) + ' \\')
    L[-1] = L[-1][:-2]
    L += ['#define TS_EXCEPTION_BYTES \\']
    for i in range(0, len(items), 8):
        L.append('    ' + ' '.join('0x%02X, 0x%02X,' % (x0, top) for _, (x0, top, _s) in items[i:i + 8]) + ' \\')
    L[-1] = L[-1][:-2]
    L += ['', '/* the sprite ids left blank: no map picture in ENEMYS.CHP (0xC8 + the monster id; the user, 15 Nov 2026) */',
          'static inline __attribute__((always_inline)) int ts_blank(int sprite)', '{']
    L.append('    return ' + ' || '.join('sprite == 0x%03X' % s for s in sorted(BLANK)) + ';   /* '
             + ', '.join(BLANK[s] for s in sorted(BLANK)) + ' */')
    L += ['}', '', '#endif', '']
    return '\n'.join(L), n_rule, len(rows), len(items)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    text, n_rule, n, n_exc = build()
    if a.check:
        cur = open(OUT, encoding='utf-8', newline='').read() if os.path.exists(OUT) else None
        if cur != text:
            print('decomp/include/turn_strip_offsets.h differs from data/turn_order_offsets.csv: run tools/decomp/gen_turn_strip.py')
            sys.exit(1)
        print('turn_strip_offsets.h matches the CSV')
        return
    with open(OUT, 'w', encoding='utf-8', newline='\n') as f: f.write(text)
    print(f'wrote {OUT}: {n_rule} of {n} sheets by the rule, {n_exc} frames as exceptions')


if __name__ == '__main__':
    main()
