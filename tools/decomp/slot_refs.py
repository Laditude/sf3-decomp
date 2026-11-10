"""Pointers into the middle of replaced slots (10 Nov 2026): a hybrid build overwrites each replaced function's whole
slot (its C, then nops), so anything else there - a table, a string, a second entry reached through a register (1ST's
variable shift 0x06020C6C inside 0x06020B18's slot, called by five modules and the S1/S2 scenes) - is lost unless
the C file marks it (KEEP for data, ENTRY + ORIG for code). This lists every 32-bit word, in the module itself, every
S3 module and every disc's scene files, that points inside a replaced slot but not at its start.

    python -I tools/decomp/slot_refs.py REPORT.txt [--module NAME]

REPORT.txt: hybrid.py's --report (lines 'ADDR  slot N  C M ...'). Words that are a slot's own literal-pool entries
pointing back into it (a jump table's base) are listed apart. A hit is a lead, not proof: data may hold such a value
by chance; check the original's code at the address.
"""
import os, re, sys, glob, struct, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
WORK = os.path.normpath(os.path.join(ROOT, '..', '..', 'Work'))


def slots(report):
    out = []
    for ln in open(report, encoding='utf-8'):
        m = re.match(r'([0-9A-F]{8})\s+slot\s+(\d+)\s+C\s+(\d+)', ln)
        if m: out.append((int(m.group(1), 16), int(m.group(1), 16) + int(m.group(2)), int(m.group(3))))
    return sorted(set(out))


def files():
    fs = sorted(glob.glob(os.path.join(WORK, 'S3', '*.BIN'))) + sorted(glob.glob(os.path.join(WORK, 'S3', 'scenes', '*.BIN')))
    for d in ('S1', 'S2', 'PD'):
        fs += sorted(glob.glob(os.path.join(WORK, 'decomp_build', d, 'originals', '*.BIN')))
    return fs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('report'); ap.add_argument('--module', default='')
    a = ap.parse_args()
    sl = slots(a.report)
    if not sl: sys.exit('no slots in ' + a.report)
    lo, hi = sl[0][0], sl[-1][1]
    import bisect
    starts = [s for s, e, n in sl]
    hits = {}
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'sh2'))
    from disasm import find_base
    for p in files():
        d = open(p, 'rb').read()
        name = os.path.relpath(p, WORK)
        base = 0x0605E000 if os.path.basename(p).upper().startswith('X1') else (find_base(d) or 0)
        # only words the file's code loads as a 32-bit literal (mov.l @(disp,pc),Rn): data that merely holds such a
        # value by chance is left out
        lits = set()
        for k in range(0, len(d) - 1, 2):
            w = (d[k] << 8) | d[k + 1]
            if w >> 12 == 0xD: lits.add(((base + k) & ~3) + 4 + (w & 0xFF) * 4 - base)
        for k in range(0, len(d) - 3, 2):
            v = struct.unpack_from('>I', d, k)[0] & 0x1FFFFFFF
            if not lo <= v < hi or k not in lits or v & 1: continue
            i = bisect.bisect_right(starts, v) - 1
            if i < 0: continue
            s, e, n = sl[i]
            if s < v < e: hits.setdefault((s, v), set()).add(name)
    for (s, v), names in sorted(hits.items()):
        e, n = next((e, n) for ss, e, n in sl if ss == s)
        where = 'in its C' if v < s + n else 'after its C (nopped)'
        print(f'{v:08X} inside {s:08X}-{e:08X} ({where}): {len(names)} files: ' + ' '.join(sorted(names)[:6])
              + (' ...' if len(names) > 6 else ''))
    print(len(hits), 'pointers into', len({s for s, v in hits}), 'of', len(sl), 'replaced slots')


if __name__ == '__main__':
    main()
