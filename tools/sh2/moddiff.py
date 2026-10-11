"""Function-level comparison of two builds of the same SF3 code module.

    python moddiff.py A.BIN B.BIN [--base HEX] [--list]

Functions are found from the module's jump table, calls and code pointers (disasm.Module).
Signatures mask addresses that move between builds (RAM, the module itself), so a function
counts as identical when only its callees' or data's addresses moved. Pairs are made by
identical signature first, then by similarity in address order.
"""
import sys, difflib, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from disasm import Module, find_base


def load(path, base=None):
    d = open(path, 'rb').read()
    m = Module(d, base if base is not None else find_base(d))
    m.find_functions()
    return m


def compare(a, b, threshold=0.55):
    sa = {e: a.signature(e) for e in a.funcs}
    sb = {e: b.signature(e) for e in b.funcs}
    pairs = {}                              # a entry -> (b entry, ratio)
    free_b = set(sb)
    by_sig = {}
    for e in sorted(sb): by_sig.setdefault(tuple(sb[e]), []).append(e)
    for e in sorted(sa):
        cand = by_sig.get(tuple(sa[e]))
        if cand:
            cand = [c for c in cand if c in free_b]
            if cand:
                c = min(cand, key=lambda x: abs((x - b.base) - (e - a.base)))
                pairs[e] = (c, 1.0); free_b.discard(c)
    # similarity pass over the rest, closest relative position first
    rest_a = [e for e in sorted(sa) if e not in pairs]
    for e in rest_a:
        best = None
        for c in free_b:
            if abs(len(sb[c]) - len(sa[e])) > max(len(sa[e]), len(sb[c])) * 0.6: continue
            r = difflib.SequenceMatcher(None, sa[e], sb[c], autojunk=False).ratio()
            if r >= threshold and (best is None or r > best[1] or
                                   (r == best[1] and abs(c - b.base - (e - a.base)) < abs(best[0] - b.base - (e - a.base)))):
                best = (c, r)
        if best:
            pairs[e] = best; free_b.discard(best[0])
    removed = [e for e in sorted(sa) if e not in pairs]
    added = sorted(free_b)
    return pairs, removed, added, sa, sb


def summary(name, a, b):
    pairs, removed, added, sa, sb = compare(a, b)
    same = sum(1 for e, (c, r) in pairs.items() if r == 1.0)
    changed = [(e, c, r) for e, (c, r) in sorted(pairs.items()) if r < 1.0]
    size = lambda m, e: len(m.funcs[e]['code']) * 2
    return dict(name=name, fa=len(sa), fb=len(sb), same=same, changed=changed, removed=removed, added=added,
                bytes_removed=sum(size(a, e) for e in removed), bytes_added=sum(size(b, e) for e in added),
                bytes_changed=sum(size(a, e) for e, _, _ in changed))


if __name__ == '__main__':
    args = [x for x in sys.argv[1:] if not x.startswith('--')]
    base = int(sys.argv[sys.argv.index('--base') + 1], 16) if '--base' in sys.argv else None
    a, b = load(args[0], base), load(args[1], base)
    s = summary(os.path.basename(args[0]), a, b)
    print(f"{s['name']}: A {s['fa']} functions, B {s['fb']}; identical {s['same']}, changed {len(s['changed'])}, "
          f"only in A {len(s['removed'])}, only in B {len(s['added'])}")
    if '--list' in sys.argv:
        for e, c, r in s['changed']: print(f'  changed  A {e:08X} -> B {c:08X}  similarity {r:.2f}  ({len(a.funcs[e]["code"])*2} bytes)')
        for e in s['removed']: print(f'  only A   {e:08X}  ({len(a.funcs[e]["code"])*2} bytes)')
        for e in s['added']: print(f'  only B   {e:08X}  ({len(b.funcs[e]["code"])*2} bytes)')
