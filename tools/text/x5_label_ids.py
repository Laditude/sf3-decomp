"""What every text bank holds at the debug scene labels (message 0x2B3 + scene row, 0x2B3-0x35B in S3's numbering) and at
the ids EXTENDED_SPELLS takes over (0x2D1-0x33C: names of spells 74-127 from 0x2D1, descriptions from 0x307;
docs/EXTENDED_SPELLS.md 4.1). Phase 1's proof, 5 Dec 2026.

    python -I tools/text/x5_label_ids.py [--out FILE] [--sources S3,S3JP,S1bank,S2bank,PDbank]

Sources: the S3 discs' X5 files (translated S3 and the original S3JP, read from the image) and the port's banks of S1, S2
and the PD (Work/port/<S1|S2|PD>bank/mod/_?T*.BIN: the banks the S1 / S2 / PD content of every build loads, in S3's
numbering). Per bank: the string count, the layout (regular: 0x2B3-0x35B are scene labels as the reference bank has them;
outlier: shifted tables), and for 0x2D1-0x33C how many strings equal the reference bank's (the S3 disc's X5SAMPLE for the
translated discs, the disc's own first regular bank otherwise), how many are empty, and what the others hold. The test of a
label: the string at 0x2B3 + row of a regular S3 bank names that row's scene file or place (X018's list), and the strings
around it are the location names (0x20A + row) before and the spell descriptions (0x35C + spell) after."""
import os, sys, glob, argparse, collections

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import x5lib

WORK = x5lib.PROJECT + 'Work/'
LO, HI = 0x2D1, 0x33C          # the ids EXTENDED_SPELLS takes (inclusive)
LAB_LO, LAB_HI = 0x2B3, 0x35B  # S3's debug scene labels


def text(x, i):
    return x5lib.codes_to_text(x.strings[i]) if i < len(x.strings) else '<none>'


def banks(src):
    if src in ('S3', 'S3JP', 'S1', 'S2', 'PD', 'S1US', 'S2JP', 'PDJP'):
        for name, _, data in x5lib.iter_x5(src):
            yield name, data
    else:
        for p in sorted(glob.glob(os.path.join(WORK, 'port', src, 'mod', '_?T*.BIN'))):
            yield os.path.basename(p), open(p, 'rb').read()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out')
    ap.add_argument('--sources', default='S3,S3JP,S1bank,S2bank,PDbank')
    a = ap.parse_args()
    L = []
    P = lambda s='': (L.append(s), print(s, flush=True))
    total = collections.Counter()
    for src in a.sources.split(','):
        xs = []
        for name, data in banks(src):
            try: xs.append((name, x5lib.X5(data, name)))
            except Exception as e: P(f'{src} {name}: not read ({e})')
        if not xs: P(f'{src}: no banks'); continue
        ref = next((x for n, x in xs if n == 'X5SAMPLE.BIN'), None) or xs[0][1]
        refname = next((n for n, x in xs if x is ref), '?')
        # a regular bank: its 0x20A + row strings and its 0x35C + spell strings are the reference's (the tables around the
        # labels are where the reference has them)
        P(f'== {src}: {len(xs)} banks; reference {refname}')
        P(f'   reference labels 0x2B3.. : ' + ' | '.join(text(ref, i)[:24] for i in range(LAB_LO, LAB_LO + 4)) + ' ...')
        P(f'   reference at 0x2D1-0x2D3: ' + ' | '.join(text(ref, i)[:24] for i in range(LO, LO + 3)) +
          f'; 0x33C: {text(ref, HI)[:30]}; 0x35C (spell 0 desc): {text(ref, 0x35C)[:30]}')
        kinds = collections.Counter()
        for name, x in xs:
            same = sum(1 for i in range(LO, HI + 1) if i < len(x.strings) and x.strings[i] == ref.strings[i])
            empty = sum(1 for i in range(LO, HI + 1) if i < len(x.strings) and not [c for c in x.strings[i] if c])
            regular = all(i < len(x.strings) and x.strings[i] == ref.strings[i] for i in (0x20A, 0x2B3, 0x35C, 0x4D2))
            other = [i for i in range(LO, HI + 1) if i < len(x.strings) and x.strings[i] != ref.strings[i] and
                     [c for c in x.strings[i] if c]]
            k = ('regular' if regular else 'OUTLIER') + (', all ' if same == HI - LO + 1 else f', {same} same, ') + \
                f'{empty} empty, {len(other)} other'
            kinds[k] += 1
            total[(src, 'regular' if regular else 'outlier')] += 1
            if not regular or other:
                P(f'   {name} ({len(x.strings)} strings): {k}' +
                  (': ' + '; '.join(f'0x{i:03X} {text(x, i)[:28]!r}' for i in other[:6]) if other else '') +
                  (f'; its 0x2B3 {text(x, 0x2B3)[:24]!r}, 0x35C {text(x, 0x35C)[:24]!r}, 0x4D2 {text(x, 0x4D2)[:24]!r}' if not regular else ''))
        for k, v in sorted(kinds.items()): P(f'   {v:3d} banks: {k}')
    P('totals: ' + ', '.join(f'{k[0]} {k[1]} {v}' for k, v in sorted(total.items())))
    if a.out: open(a.out, 'w', encoding='utf-8', newline='\n').write('\n'.join(L) + '\n')


if __name__ == '__main__':
    main()
