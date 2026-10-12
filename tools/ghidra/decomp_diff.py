"""Decompiled-C diff of every function that changed in one module between two discs.

    python decomp_diff.py WORK PROJECT_DIR MODULE [--a S3] [--b PD] [--out DIR] [--all]

Needs both discs prepared (prepare.py) and imported (import_all.py). Pairs functions with
moddiff.compare, exports the changed pairs' decompiled C from Ghidra (ExportDecomp.java, read-only)
and writes OUT/<MODULE>_<A>_vs_<B>.diff, with Ghidra's address-based names (FUN_, DAT_, LAB_ …)
and work-RAM constants masked so only real changes remain. --all includes identical functions'
pairs too (no diff output for them, but their C is exported).
"""
import os, re, sys, argparse, subprocess, difflib, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', 'sh2'))
from moddiff import compare
from disasm import Module, find_base
from import_all import find

FIXED = {'1ST.BIN': 0x06004000, 'X001.BIN': 0x060F6000}
MASK = re.compile(r'\b(FUN|DAT|LAB|PTR|UNK|SUB|switchD|caseD|BYTE|WORD|DWORD)_[0-9a-fA-F]{6,8}\b|\b0x0?6[0-9a-f]{6}\b|\b0x002[0-9a-f]{5}\b')


def load(path, name, other):
    d = open(path, 'rb').read()
    base = FIXED.get(name) or find_base(d) or find_base(open(other, 'rb').read())
    m = Module(d, base); m.find_functions(); return m


def export(ghidra, java, project_dir, tag, module, addrs, out):
    """addrs: function addresses, or 'all' for every function in the module"""
    os.makedirs(out, exist_ok=True)
    lst = 'all'
    if addrs != 'all':
        lst = os.path.join(out, f'{tag}_{module}.list')
        open(lst, 'w', encoding='utf-8').write('\n'.join(f'{a:08X}' for a in addrs) + '\n')
    env = dict(os.environ, JAVA_HOME=java, PATH=os.path.join(java, 'bin') + os.pathsep + os.environ['PATH'])
    cmd = [os.path.join(ghidra, 'support', 'analyzeHeadless.bat'), os.path.abspath(project_dir), f'SF3/{tag}',
           '-process', module, '-noanalysis', '-readOnly', '-scriptPath', HERE,
           '-postScript', 'ExportDecomp.java', os.path.join(out, tag), lst]
    r = subprocess.run(cmd, env=env, stdin=subprocess.DEVNULL, capture_output=True, text=True)
    if 'ExportDecomp:' not in r.stdout + r.stderr:
        sys.exit(f'export failed for {tag}/{module}:\n' + (r.stdout + r.stderr)[-2000:])
    folder = os.path.join(out, tag, module)
    return {int(f[:8], 16): open(os.path.join(folder, f)).read() for f in os.listdir(folder) if f.endswith('.c')}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('project_dir'); ap.add_argument('module')
    ap.add_argument('--a', default='S3'); ap.add_argument('--b', default='PD')
    ap.add_argument('--out', default=None); ap.add_argument('--all', action='store_true')
    ap.add_argument('--ghidra', default=find('ghidra')); ap.add_argument('--java', default=find('jdk'))
    o = ap.parse_args()
    out = o.out or os.path.join(o.work, 'decomp')
    os.makedirs(out, exist_ok=True)
    pa, pb = (os.path.join(o.work, t, o.module) for t in (o.a, o.b))
    ma, mb = load(pa, o.module, pb), load(pb, o.module, pa)
    pairs, only_a, only_b, sa, sb = compare(ma, mb)
    changed = [(e, c) for e, (c, r) in sorted(pairs.items()) if o.all or r < 1.0]
    ca = export(o.ghidra, o.java, o.project_dir, o.a, o.module, [e for e, _ in changed] + only_a, out)
    cb = export(o.ghidra, o.java, o.project_dir, o.b, o.module, [c for _, c in changed] + only_b, out)
    norm = lambda s: [MASK.sub('<addr>', l.rstrip()) for l in s.splitlines()]
    report = [f'# {o.module}: {o.a} vs {o.b}, decompiled; addresses masked as <addr>', '']
    for e, c in changed:
        a, b = ca.get(e, ''), cb.get(c, '')
        d = list(difflib.unified_diff(norm(a), norm(b), f'{o.a} {e:08X}', f'{o.b} {c:08X}', n=3, lineterm=''))
        if d: report += d + ['']
    for e in only_a: report += [f'## only in {o.a}: {e:08X}', ca.get(e, ''), '']
    for e in only_b: report += [f'## only in {o.b}: {e:08X}', cb.get(e, ''), '']
    path = os.path.join(out, f'{o.module}_{o.a}_vs_{o.b}.diff')
    open(path, 'w').write('\n'.join(report) + '\n')
    print(f'{o.module}: {len(changed)} changed pairs, {len(only_a)} only {o.a}, {len(only_b)} only {o.b} -> {path}')


if __name__ == '__main__':
    main()
