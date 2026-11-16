"""A header that a switch-off build must not change (an Extension's phase 1, EXTENDED_SPECIALS.md section 6): every C file
of decomp/ preprocessed with the header's body and without it (its include guard defined first), compared as text. The
same text is the same compiler input, so every module, effect block and scene file builds to the same bytes.

    python -I tools/decomp/header_pp_check.py GUARD [-D NAME=VALUE ...]

GUARD is the header's include guard (REGISTRY_SPECIALS_H); -D adds a definition to both runs (a switch's value).
Exits 1 when any file's text differs. Uses hybrid.py's compiler and flags.
"""
import os, sys, argparse, subprocess, concurrent.futures as cf
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import hybrid

INC = [os.path.join(ROOT, 'decomp', p) for p in ('include', 's3', os.path.join('s3', 'scenes'), os.path.join('s3', 'effect'))]
ENV = dict(os.environ, PATH=os.pathsep.join([hybrid.TC, os.path.join(hybrid.TC, '..', '..', 'msys2', 'usr', 'bin'),
                                             os.environ.get('PATH', '')]))


def c_files():
    out = []
    for dp, dn, fn in os.walk(os.path.join(ROOT, 'decomp')):
        dn[:] = [d for d in dn if d not in ('drv68k', 'presets')]
        out += [os.path.join(dp, f) for f in fn if f.endswith('.c')]
    return sorted(out)


def pp(path, extra):
    cmd = [hybrid.tool('gcc'), '-E', '-P', *hybrid.CFLAGS, *extra, '-I', os.path.dirname(path)]
    for i in INC: cmd += ['-I', i]
    r = subprocess.run(cmd + [path], capture_output=True, text=True, env=ENV)
    return r.returncode, r.stdout, r.stderr.strip().splitlines()[-1:] if r.stderr else []


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('guard')
    ap.add_argument('-D', dest='defs', action='append', default=[])
    a = ap.parse_args()
    defs = ['-D' + d for d in a.defs]
    files = c_files()

    def one(path):
        return path, pp(path, defs + ['-D' + a.guard]), pp(path, defs)
    bad, failed = [], []
    with cf.ThreadPoolExecutor(8) as ex:
        for path, x, y in ex.map(one, files):
            if x[0] or y[0]: failed.append((path, x[2] or y[2]))
            if x[:2] != y[:2]: bad.append(path)
    print(f'{len(files)} C files; the text differs in {len(bad)}; the preprocessor failed in {len(failed)}')
    for p in bad[:20]: print('  differs:', os.path.relpath(p, ROOT))
    for p, e in failed[:10]: print('  failed:', os.path.relpath(p, ROOT), e)
    sys.exit(1 if bad or failed else 0)


if __name__ == '__main__':
    main()
