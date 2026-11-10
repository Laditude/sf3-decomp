"""Join a module's C parts into one file (10 Nov 2026). Library modules are decompiled in parts by separate hands
(decomp/s3/x009_p1.c ... _p4.c), each with its own local names: calls to functions of other parts go through
`#define name CALLF(0xADDR, ...)` macros, which collide with the other parts' definitions once the parts are
compiled together (p1's macro mv_set_mode expanding inside p2's definition of mv_set_mode). This writes the joining
file: each part included, then `#undef` for every name that part #defines (not the shared headers' names), so a
part's macros end with it. It also lists the clashes #undef can't solve: one function name defined in two parts at
different addresses (rename one), and one address defined twice.

    python -I tools/decomp/join_parts.py OUT.c PART.c [PART.c ...] [--head "comment text"]
"""
import os, re, sys, argparse

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
INCLUDE_DIRS = [os.path.join(ROOT, 'decomp', 'include')]

DEF = re.compile(r'^\s*#\s*define\s+(\w+)', re.M)
FUNC = re.compile(r'^ORIG\((0x[0-9A-Fa-f]+)\)\s*(?:__attribute__\s*\(\(.*?\)\)\s*)?[\w\s\*]*?\b(\w+)\s*\([^;{]*\)\s*\{',
                  re.M | re.S)
INC = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def header_names(part, seen):
    """macro names the shared headers a part includes define (followed through their own includes)"""
    names = set()
    for inc in INC.findall(open(part, encoding='utf-8').read()):
        for d in [os.path.dirname(part)] + INCLUDE_DIRS:
            p = os.path.normpath(os.path.join(d, inc))
            if os.path.exists(p):
                if p not in seen:
                    seen.add(p)
                    names |= set(DEF.findall(open(p, encoding='utf-8').read())) | header_names(p, seen)
                break
    return names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('parts', nargs='+')
    ap.add_argument('--head', default='')
    a = ap.parse_args()
    out_dir = os.path.dirname(os.path.abspath(a.out))
    shared = set()
    funcs = {}                                           # name -> [(part, addr)]
    addrs = {}                                           # addr -> [(part, name)]
    lines = []
    if a.head:
        lines.append('/* ' + a.head.replace('\n', '\n * ') + ' */\n')
    for p in a.parts:
        shared |= header_names(p, set())
    for p in a.parts:
        t = open(p, encoding='utf-8').read()
        base = os.path.basename(p)
        for addr, name in FUNC.findall(t):
            funcs.setdefault(name, []).append((base, int(addr, 16)))
            addrs.setdefault(int(addr, 16), []).append((base, name))
        own = sorted(set(DEF.findall(t)) - shared)
        rel = os.path.relpath(os.path.abspath(p), out_dir).replace('\\', '/')
        lines.append(f'#include "{rel}"\n')
        if own:
            lines.append('/* the part\'s own names end here */\n')
            lines += [f'#undef {n}\n' for n in own]
    open(a.out, 'w', encoding='utf-8', newline='\n').write(''.join(lines))
    bad = 0
    for name, where in sorted(funcs.items()):
        if len({ad for _, ad in where}) > 1:
            bad += 1
            print(f'name {name} defined at ' + ', '.join(f'{ad:08X} ({b})' for b, ad in where) + ': rename one')
    for ad, where in sorted(addrs.items()):
        if len(where) > 1:
            bad += 1
            print(f'address {ad:08X} defined twice: ' + ', '.join(f'{n} ({b})' for b, n in where))
    print(f'{a.out}: {len(a.parts)} parts, {sum(len(v) for v in funcs.values())} functions, {bad} clashes')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
