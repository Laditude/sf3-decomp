"""F2b (9 Nov 2026): numbers in a scene's C that name the start of one of its own functions, written FN(0x...)
(decomp/include/sf3.h): the linker gives the function's address in either layout (its original address in a
slotted build, its new one in a normally linked one, tools/decomp/relink.py), so that the code can move. The
header, the data and the data islands stay where they are when a file is relinked, so numbers naming them stay.

    python -I tools/decomp/symbolize.py [--disc D] [FILE ...] [--apply]

Reads a disc's packed build (generated sources and reports); edits a scene's own source (decomp/<d>/scenes/x1*.c)
at each number, by its #line position. A number in a library block (lib*.c) names a different place in each copy:
listed, not changed. A number inside a function but not at its start: listed.
"""
import os, re, sys, glob, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import relink, call_args
BASE = 0x0605E000


def scan(disc, files):
    """[(file, address, source, line, token, kind)] for every number in a file's generated source naming a place in
    its code; kind: 'start' (a function's start), 'inside'"""
    srcd, origd, cache = call_args.folders(disc)
    build = os.path.dirname(srcd)
    out = []
    for p in sorted(glob.glob(os.path.join(srcd, 'X1*.c'))):
        file = os.path.basename(p)[:-2].upper() + '.BIN'
        if files and file not in files: continue
        op = os.path.join(origd, file)
        if not os.path.exists(op): continue
        rep = open(os.path.join(build, file + '.txt'), encoding='utf-8').read()
        slots = [(int(m.group(1), 16), int(m.group(2))) for m in re.finditer(r'^([0-9A-F]{8})\s+slot\s+(\d+)', rep, re.M)]
        starts = {a for a, n in slots}
        text = open(p, encoding='utf-8').read()
        end = BASE + os.path.getsize(op)
        lines = text.split('\n')
        marker = re.compile(r'\b(ORIG|LIB|LIBSYM|LIBTAIL|ENTRY|TAIL|MIDDLE|KEEP|KEEPR0|ORIG_KEPT|FN)\s*\([^)]*\)')
        in_comment = False
        cur_src, cur_ln = None, 0
        for i, raw in enumerate(lines):
            m = re.match(r'#line (\d+) "([^"]+)"', raw)
            if m: cur_src, cur_ln = m.group(2), int(m.group(1)); continue
            ln = cur_ln; cur_ln += 1
            # the line without comments (block comments may span lines) and without the markers
            s, j, code = raw, 0, ''
            while j < len(s):
                if in_comment:
                    k = s.find('*/', j)
                    if k < 0: j = len(s); break
                    in_comment, j = False, k + 2
                else:
                    k = s.find('/*', j); c = s.find('//', j)
                    if c >= 0 and (k < 0 or c < k): code += s[j:c]; break
                    if k < 0: code += s[j:]; break
                    code += s[j:k]; in_comment, j = True, k + 2
            code = marker.sub('', code)
            for t in re.finditer(r'\b0x0*(6[0-9a-fA-F]{6})\b', code):
                a = int(t.group(1), 16)
                if not (BASE <= a < end) or not any(s0 <= a < s0 + n for s0, n in slots): continue
                out.append((file, a, cur_src, ln, t.group(0), 'start' if a in starts else 'inside'))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*'); ap.add_argument('--disc', action='append'); ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    files = {f.upper() if f.upper().endswith('.BIN') else f.upper() + '.BIN' for f in a.files}
    for disc in [d.upper() for d in (a.disc or ['S3', 'S1', 'S2', 'PD'])]:
        found = scan(disc, files)
        own = [x for x in found if x[5] == 'start' and x[2] and not os.path.basename(x[2]).startswith('lib')]
        lib = [x for x in found if x[5] == 'start' and x[2] and os.path.basename(x[2]).startswith('lib')]
        inside = [x for x in found if x[5] == 'inside']
        print(f'{disc}: {len(found)} numbers naming a place in the code: {len(own)} function starts in a scene\'s own C, '
              f'{len(lib)} in library blocks (left), {len(inside)} inside a function (left)')
        for x in (lib + inside)[:8]: print(f'    {x[0]} {x[1]:08X} {os.path.basename(x[2] or "?")}:{x[3]} {x[5]}')
        if not a.apply: continue
        edits = collections.defaultdict(lambda: collections.defaultdict(set))
        for file, addr, src, ln, tok, kind in own: edits[src][ln].add((tok, addr))
        done = 0
        for src, by_line in edits.items():
            L = open(src, encoding='utf-8').read().split('\n')
            for ln, toks in by_line.items():
                if ln > len(L): continue
                for tok, addr in toks:
                    new, n = re.subn(r'\b' + re.escape(tok) + r'\b', f'FN(0x{addr:08X})', L[ln - 1])
                    if n: L[ln - 1] = new; done += n
                    else: print(f'  {src}:{ln}: {tok} not found')
            open(src, 'w', encoding='utf-8', newline='\n').write('\n'.join(L))
        print(f'  written: {done} in {len(edits)} files')


if __name__ == '__main__':
    main()
