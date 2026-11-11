"""Numbers in the C that name one of 1ST's C functions, written as names (11 Nov 2026, the whole-game link): in 1ST's
own C as FN(0xADDR) (the file's own function), everywhere else as FN1ST(0xADDR) (decomp/include/sf3.h). In a slotted
or packed build both are the number itself, so every packed build stays byte-identical; in the whole-game link
(tools/decomp/link_game.py: -DGAME_LINKED, and 1ST's own relink with FN_LINKED) they are each function's address in
the linked 1ST. The counterpart of tools/decomp/symbolize.py (FN() for the scene files' own functions).

    python -I tools/decomp/symbolize_1st.py [--apply] [--root DIR] [PATH ...]

PATH: C files or folders (default: decomp/s3's module C, 1ST's included). Without --apply it only counts. A number
counts when it is a 4-aligned or 2-aligned address that is the start of a function 1ST's C defines (ORIG in 1st.c and
the files it includes); comments, #if lines, the marker macros (ORIG, ENTRY, KEEP...) and numbers already inside FN()
or FN1ST() are left alone. Addresses of 1ST's original code (SGL's hand-written routines, which stay where they are
under option C) and of its data are not function starts here and stay numbers. --root: another copy of the repository
(link_game.py's private one).
"""
import os, re, sys, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
COMMENT_RE = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)
MARKER_CALL_RE = re.compile(r'\b(ORIG|ORIG_KEPT|ENTRY|KEEP|KEEPR0|MIDDLE|SAVEMAC|LIB|LIBSYM|LIBTAIL|TAIL)\s*\([^)]*\)')
ORIG_RE = re.compile(r'(?<![\w.])(?:ORIG|ORIG_KEPT)\(\s*(0x[0-9A-Fa-f]+)\s*\)')
NUM_RE = re.compile(r'(?<![\w.])0[xX]([0-9A-Fa-f]{6,8})(?![\w.])')


def includes_of(c_file):
    """the C file and the files it includes with "..." from its folder, recursively"""
    out, todo = [], [os.path.normpath(c_file)]
    while todo:
        p = todo.pop(0)
        if p in out or not os.path.exists(p): continue
        out.append(p)
        for n in re.findall(r'^\s*#\s*include\s+"([^"]+)"', open(p, encoding='utf-8').read(), re.M):
            todo.append(os.path.normpath(os.path.join(os.path.dirname(p), n)))
    return out


def blank(text):
    """comments and marker macros as spaces (offsets kept)"""
    t = COMMENT_RE.sub(lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text)
    return MARKER_CALL_RE.sub(lambda m: ' ' * len(m.group(0)), t)


def first_starts(root):
    """the starts of 1ST's C functions (ORIG / ORIG_KEPT in 1st.c and its includes) and 1ST's own source files"""
    files = includes_of(os.path.join(root, 'decomp', 's3', '1st.c'))
    starts = set()
    for p in files:
        depth = 0                                  # inside an `#if 0` block (and the conditionals nested in it)
        for line in COMMENT_RE.sub(' ', open(p, encoding='utf-8').read()).splitlines():
            s = line.strip()
            if depth:
                if re.match(r'#\s*if', s): depth += 1
                elif re.match(r'#\s*endif', s): depth -= 1
                continue
            if re.match(r'#\s*if\s+0\b', s): depth = 1; continue
            if not s.startswith('#'): starts |= {int(x, 16) for x in ORIG_RE.findall(line)}
    return starts, {os.path.normcase(p) for p in files}


def rewrite(text, starts, own):
    """(the text with each number naming a start of 1ST's C wrapped, [(line, address)])"""
    b = blank(text)
    out, last, hits = [], 0, []
    line_starts = [0] + [i + 1 for i, ch in enumerate(text) if ch == '\n']
    import bisect
    for m in NUM_RE.finditer(b):
        v = int(m.group(1), 16)
        if v not in starts: continue                            # (a cache-through 0x2... address stays a number)
        ls = b.rfind('\n', 0, m.start()) + 1
        if re.match(r'\s*#\s*(if|elif)\b', b[ls:]): continue
        before = b[max(0, m.start() - 6):m.start()]
        if before.endswith('FN(') or before.endswith('FN1ST('): continue
        word = 'FN' if own else 'FN1ST'                # one spelling (0x and 8 upper-case digits): the name pasted
        out.append(text[last:m.start()] + f'{word}(0x{v:08X})')      # from it must be one link_game.py defines
        last = m.end()
        hits.append((bisect.bisect_right(line_starts, m.start()), v))
    out.append(text[last:])
    return ''.join(out), hits


def c_files(paths):
    for p in paths:
        if os.path.isdir(p):
            for d, _, fs in os.walk(p):
                for f in sorted(fs):
                    if f.endswith(('.c', '.h')): yield os.path.join(d, f)
        else:
            yield p


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('paths', nargs='*')
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--root', default=os.path.normpath(os.path.join(HERE, '..', '..')))
    a = ap.parse_args()
    root = os.path.abspath(a.root)
    starts, own_files = first_starts(root)
    paths = a.paths or [os.path.join(root, 'decomp', 's3', f) for f in sorted(os.listdir(os.path.join(root, 'decomp', 's3')))
                        if f.endswith(('.c', '.h'))]
    total, per = 0, collections.Counter()
    for p in c_files(paths):
        text = open(p, encoding='utf-8').read()
        new, hits = rewrite(text, starts, os.path.normcase(os.path.normpath(p)) in own_files)
        if not hits: continue
        total += len(hits)
        rel = os.path.relpath(p, root).replace('\\', '/')
        per[rel] = len(hits)
        if a.apply and new != text:
            open(p, 'w', encoding='utf-8', newline='\n').write(new)
    for f, n in sorted(per.items()): print(f'{n:5d} {f}')
    print(f'{total} numbers naming 1ST\'s C functions in {len(per)} files' + (' written as names' if a.apply else
                                                                              ' (not changed: --apply)'))


if __name__ == '__main__':
    main()
