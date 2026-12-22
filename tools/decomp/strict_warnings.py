"""Strict-warnings pass over the decomp's C: compile every file only (no link) with the project's own flags plus
GCC's strict checks, and list the hits per file and warning class (candidate bugs of the original game; the C
reproduces its behaviour). Hits need a hand check; the noise classes (style only) are counted but marked.

    python -I tools/decomp/strict_warnings.py [--out DIR] [--group engine|scenes|effects|drv68k|all] [--analyzer]
                                              [--jobs N] [FILE...]

Output: DIR/warnings.txt (every warning, de-duplicated: group, class, file:line, message), DIR/summary.txt, and the
counts on stdout. Scratch DIR defaults to Work/tmp/warnings/run (nothing is written into the repo).
Scene and effect C is generated first (tools/decomp/scenes.py, effects.py; needs Work/decomp_build's analysis cache).
--analyzer adds GCC's -fanalyzer: about 30 minutes for the engine modules (X007 alone several), so it is optional.
Toolchains and flags: tools/decomp/hybrid.py (SH-2 GCC, CFLAGS), tools/drv68k/build_driver.py (m68k GCC)."""
import os, re, sys, glob, argparse, subprocess, collections
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
from hybrid import TC, CFLAGS as HY_CFLAGS

DEC = os.path.join(ROOT, 'decomp')
LF = chr(10)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'drv68k'))
from paths_drv import TOOLBIN, MINGW_BIN
M68K = os.path.join(TOOLBIN, 'm68k-elf-gcc.exe')
MINGW = MINGW_BIN
STRICT = ['-Wall', '-Wextra', '-Warray-bounds=2', '-Wuninitialized', '-Wmaybe-uninitialized', '-Wsign-compare',
          '-Wshift-overflow=2', '-Wnull-dereference', '-Wimplicit-fallthrough', '-Wstringop-overflow', '-O2',
          '-fdiagnostics-plain-output']
BASE = [f for f in HY_CFLAGS if f != '-Os']        # the project's flags, -Os replaced by -O2 (STRICT)
# class -> why it is only style (counted, not a bug candidate)
NOISE = {'unused-parameter': 'decompiled signatures keep every argument', 'unused-variable': 'style',
         'unused-but-set-variable': 'style', 'unused-value': 'style', 'sign-compare': 'byte/word compares of decompiled code',
         'type-limits': 'compare idioms of the original', 'missing-field-initializers': 'style',
         'cast-function-type': 'style', 'pointer-sign': 'style', 'unused-label': 'style', 'empty-body': 'style',
         'old-style-declaration': 'style', 'implicit-int': 'style', 'int-conversion': 'style',
         'parentheses': 'style', 'macro-redefined': 'a library macro defined by two scene files', 'call-through-other-type': 'decompiled calls through casted pointers',
         'dangling-else': 'style', 'overflow': 'constants stored into 16-bit fields as negatives', 'misleading-indentation': 'style', 'comment': 'style', 'pragmas': 'style'}
WARN_RE = re.compile(r'^(?P<file>.+?):(?P<line>\d+):(?:\d+:)? (?P<kind>warning|error): (?P<msg>.*?)(?: \[(?P<cls>-W[\w=+-]+)\])?$')


def generate(group, out):
    """the scene and effect C is compiled as tools/decomp/scenes.py and effects.py generate it (the library blocks and
    the file's own C joined, #line pointing back at the real files): write those sources to OUT/gen, return the paths"""
    gen = os.path.join(out, 'gen', group); os.makedirs(gen, exist_ok=True)
    os.environ['SCENES_OUT'] = os.environ['EFFECT_OUT'] = gen     # (read at import: nothing of the shared build is touched)
    import scenes as sc_mod
    res = []
    if group == 'effects':
        import effects as ef_mod              # (rebases scenes.py's globals to the effect blocks: scenes are generated first)
        bl, lib = ef_mod.Blocks(), ef_mod.Library()
        for block in sorted(bl.data):
            present, syms, problems, kept = ef_mod.resolve(bl, lib, block)
            if problems or (not present and not ef_mod.own_source(block)): continue
            c = os.path.join(gen, block + '.c')
            text = sc_mod.aligned_syms(ef_mod.source(bl, lib, block, present), syms)
            open(c, 'w', encoding='utf-8', newline=LF).write(text)
            res.append(c)
        return res
    for disc in sc_mod.DISCS:
        sc_mod.set_disc(disc)
        s, lib = sc_mod.Scenes(), sc_mod.Library()
        for file in sorted(s.data):
            present, syms, problems, kept = sc_mod.resolve(s, lib, file)
            if problems or (not present and not sc_mod.own_source(file, s.disc)): continue
            c = os.path.join(gen, disc + '_' + file[:-4] + '.c')
            try: text = sc_mod.aligned_syms(sc_mod.source(s, lib, file, present), syms)
            except Exception as e:
                print(f'{disc} {file}: no source generated ({e})'); continue
            open(c, 'w', encoding='utf-8', newline=LF).write(text)
            res.append(c)
    return res


def files(group):
    g = lambda *p: sorted(glob.glob(os.path.join(DEC, *p)))
    allc = g('s3', '*.c') + g('s3', 'effect', '*.c') + g('drv68k', '*.c') + [f for d in ('s3', 's1', 's2', 'pd') for f in g(d, 'scenes', '*.c')]
    inc = set()                                   # fragments that another .c file #includes: compiled inside it only
    for f in allc:
        for m in re.finditer(r'^#include "([^"]+\.c)"', open(f, encoding='utf-8', errors='replace').read(), re.M):
            inc.add(os.path.normpath(os.path.join(os.path.dirname(f), m.group(1))))
    if group in ('scenes', 'effects'): return None
    r = {'engine': g('s3', '*.c'), 'effects': g('s3', 'effect', '*.c'), 'drv68k': g('drv68k', '*.c'),
         'scenes': [f for d in ('s3', 's1', 's2', 'pd') for f in g(d, 'scenes', '*.c')]}[group]
    return [f for f in r if os.path.normpath(f) not in inc]


def compile_one(job):
    group, f, out, analyzer = job
    o = os.path.join(out, 'obj', os.path.relpath(f, DEC).replace(os.sep, '_') + '.o')
    os.makedirs(os.path.dirname(o), exist_ok=True)
    if group == 'drv68k':
        cmd = [M68K, '-m68000', '-ffreestanding', '-fno-builtin', '-nostdlib', '-fno-tree-loop-distribute-patterns', '-fno-fold-mem-offsets',
               *STRICT, '-I', os.path.dirname(f), '-c', f, '-o', o]
        path = os.pathsep.join([MINGW, os.environ.get('PATH', '')])
    else:
        cmd = [os.path.join(TC, 'sh2eb-elf-gcc.exe'), *BASE, *STRICT, '-I', os.path.join(DEC, 'include'),
               '-I', os.path.dirname(f)] + [x for d in ('s3', 's1', 's2', 'pd') for x in ('-I', os.path.join(DEC, d, 'scenes'))]               + ['-I', os.path.join(DEC, 's3', 'effect'), '-c', f, '-o', o]
        path = os.pathsep.join([TC, os.path.join(TC, '..', '..', 'msys2', 'usr', 'bin'), os.environ.get('PATH', '')])
    if analyzer: cmd.append('-fanalyzer')
    env = dict(os.environ, PATH=path, TMP=out, TEMP=out, TMPDIR=out)
    r = subprocess.run(cmd, capture_output=True, text=True, env=env)
    return group, f, r.returncode, r.stderr


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='*')
    ap.add_argument('--out', default=os.path.join(ROOT, '..', '..', 'Work', 'tmp', 'warnings', 'run'))
    ap.add_argument('--group', default='all')
    ap.add_argument('--analyzer', action='store_true')
    ap.add_argument('--jobs', type=int, default=4)
    a = ap.parse_args()
    out = os.path.normpath(a.out); os.makedirs(out, exist_ok=True)
    groups = ['engine', 'scenes', 'effects', 'drv68k'] if a.group == 'all' else [a.group]
    jobs = [(g, os.path.abspath(f), out, a.analyzer) for g in groups for f in (a.files or files(g) or generate(g, out))]
    seen, counts, failed, lines = set(), collections.Counter(), [], []
    with ThreadPoolExecutor(a.jobs) as ex:
        for g, f, rc, err in ex.map(compile_one, jobs):
            fn = ''
            for ln in err.splitlines():
                mf = re.search(r"In function '([^']+)'", ln)
                if mf: fn = mf.group(1)
                m = WARN_RE.match(ln.strip())
                if not m: continue
                if m['kind'] == 'error':
                    failed.append(f'{os.path.relpath(f, DEC)}: {ln.strip()}'); continue
                key = (g, m['file'], m['line'], m['msg'])
                if key in seen: continue           # header hits repeat in every file that includes them
                seen.add(key)
                cls = (m['cls'] or '-W?')[2:].rstrip('=')
                if cls == '?':                      # GCC prints no [-W...] tag for these: classify by the message
                    cls = ('macro-redefined' if m['msg'].endswith('redefined') else
                           'call-through-other-type' if 'non-compatible type' in m['msg'] else '?')
                counts[(g, cls)] += 1
                lines.append((g, cls, os.path.relpath(m['file'], ROOT) if os.path.isabs(m['file']) else m['file'],
                              int(m['line']), (f'[{fn}] ' if fn else '') + m['msg']))
            if rc and not any(x.startswith(os.path.relpath(f, DEC) + ':') for x in failed):
                failed.append(f'{os.path.relpath(f, DEC)}: compiler returned {rc}')
    lines.sort()
    open(os.path.join(out, 'warnings.txt'), 'w', encoding='utf-8', newline='\n').write(
        ''.join(f'{g}\t{c}\t{f}:{n}\t{m}\n' for g, c, f, n, m in lines))
    summ = [f'{g:8} {c:34} {n:6}' + ('   (noise: ' + NOISE[c] + ')' if c in NOISE else '')
            for (g, c), n in sorted(counts.items())]
    summ += [f'files that failed to compile: {len(failed)}'] + failed[:60]
    open(os.path.join(out, 'summary.txt'), 'w', encoding='utf-8', newline='\n').write('\n'.join(summ) + '\n')
    print('\n'.join(summ)); print(f'total {sum(counts.values())} warnings -> {out}')


if __name__ == '__main__':
    main()
