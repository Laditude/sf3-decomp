"""The functions a packed scene build kept original (hybrid.py --pack-keep: no place for their C), as fixer lists for
the shrink round (8 Nov 2026; Work/decomp_build/BRIEF_SHRINK.md): each function's source and line, its C and slot
bytes, and for a library block every copy (one edit shortens them all). Library blocks first (most copies first),
then a scene's own functions (least over first).

    python -I tools/decomp/shrink_list.py BUILD_DIR --disc D [--lib-max 64] [--own-max 16] [--per 8] [--out DIR]

BUILD_DIR: a packed build (scenes.py --pack: <FILE>.txt reports and src/). Without --out, prints the list.
"""
import os, re, sys, glob, argparse, collections

KEPT = re.compile(r'^([0-9A-F]{8})\s+slot\s+(\d+)\s+C\s+(\d+)\s+\S+\s+-> kept original', re.M)


def where(text, addr):
    """(source path, line, function name) of ORIG(addr) in a generated source, by its #line markers"""
    m = re.search(r'^ORIG\(0x0*%X\)\s+[^(]*?(\w+)\s*\(' % addr, text, re.M | re.I)
    if not m: return None, None, None
    best = None
    for b in re.finditer(r'^#line (\d+) "([^"]+)"', text[:m.start()], re.M): best = b
    if not best: return None, None, m.group(1)
    return best.group(2), int(best.group(1)) + text[best.end():m.start()].count('\n') - 1, m.group(1)


def collect(build):
    """[(file, addr, slot, c, src, line, name)] of every kept function in the build"""
    out = []
    for p in sorted(glob.glob(os.path.join(build, 'X1*.BIN.txt'))):
        file = os.path.basename(p)[:-4]
        rep = open(p, encoding='utf-8').read()
        ks = [(int(m.group(1), 16), int(m.group(2)), int(m.group(3))) for m in KEPT.finditer(rep)]
        if not ks: continue
        text = open(os.path.join(build, 'src', file[:-4] + '.c'), encoding='utf-8').read()
        for a, slot, c in ks:
            src, ln, name = where(text, a)
            out.append((file, a, slot, c, src, ln, name))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('build'); ap.add_argument('--disc', required=True)
    ap.add_argument('--lib-max', type=int, default=64); ap.add_argument('--own-max', type=int, default=16)
    ap.add_argument('--per', type=int, default=8); ap.add_argument('--out')
    a = ap.parse_args()
    ks = collect(a.build)
    libs = collections.defaultdict(list)
    own = []
    for k in ks:
        file, addr, slot, c, src, ln, name = k
        if src and os.path.basename(src).startswith('lib'): libs[(src, ln, name)].append(k)
        else: own.append(k)
    lines, skipped = [], 0
    for (src, ln, name), cs in sorted(libs.items(), key=lambda kv: (-len(kv[1]), max(c - s for _, _, s, c, *_ in kv[1]))):
        over = max(c - s for _, _, s, c, *_ in cs)
        if over > a.lib_max: skipped += len(cs); continue
        lines.append(f'LIB {src}:{ln} {name}  C {max(c for *_, c, _, _, _ in [(x[2], x[3], 0, 0, 0) for x in cs])} '
                     f'over by {over} (the tightest copy)  copies: '
                     + ', '.join(f'{f} {ad:08X} (slot {s})' for f, ad, s, *_ in cs))
    for file, addr, slot, c, src, ln, name in sorted(own, key=lambda k: (k[3] - k[2], k[0])):
        if c - slot > a.own_max: skipped += 1; continue
        lines.append(f'{file} {addr:08X} {src}:{ln} {name}  C {c} slot {slot} over by {c - slot}')
    print(f'{a.disc}: {len(ks)} kept; {len(lines)} list entries ({sum(len(v) for v in libs.values())} library copies in '
          f'{len(libs)} blocks, {len(own)} own); {skipped} functions left for later (over the limits)')
    if not a.out:
        print('\n'.join(lines)); return
    # every source file in one list only, so that two fixers working at once never edit the same file: the entries
    # grouped by their source (a library file's blocks together, a scene's own functions together), the groups
    # packed into lists of about --per entries
    groups = collections.OrderedDict()
    for ln in lines:
        src = re.search(r'(?:^LIB |^\S+ [0-9A-F]{8} )(.+?):\d+ ', ln).group(1)
        groups.setdefault(src, []).append(ln)
    lists, cur = [], []
    for src, ls in groups.items():
        if cur and len(cur) + len(ls) > a.per: lists.append(cur); cur = []
        cur += ls
    if cur: lists.append(cur)
    os.makedirs(a.out, exist_ok=True)
    for old in glob.glob(os.path.join(a.out, 'shrink_*.txt')): os.remove(old)
    for i, ls in enumerate(lists):
        open(os.path.join(a.out, f'shrink_{i + 1:02d}.txt'), 'w', encoding='utf-8', newline='\n').write(
            f'# disc {a.disc}\n' + '\n'.join(ls) + '\n')
    print(f'{len(lists)} lists in {a.out} (each source file in one list)')


if __name__ == '__main__':
    main()
