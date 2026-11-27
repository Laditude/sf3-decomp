"""Stamps for derived data the builds and tests read instead of regenerating (O80, 25 Nov 2026).

A folder a tool of the project makes from the discs (the port Work/port/<S>bank, the extracted discs Work/S1 S2 S3, the
scene files' originals Work/decomp_build/<S>/originals, the tables Work/data) carries `.stamp.json`:
    kind        'port' | 'data'
    tools_sha1  SHA-1 over the contents of the generating files (below) when it was made: the test
    commit      the git commit of the tools then, and dirty: the generating files uncommitted then (information, for the message)
    discs       {slot: {size, sha1}} of the input discs (when known)
    made        time

What makes a kind is worked out, not listed: KINDS names the scripts that run, and the generating files are those scripts
plus every project module they import (a static walk of `import` lines through tools/ and emu/), plus the data files
named in EXTRA. check() is stale when the files' contents differ from the stamp's (or there is no stamp); git only names
the newer commits in the message. (The stamp compares contents, not history, so a rebase or a worktree changes nothing.) A builder's from-disc folder has
`.done` and is keyed by the contents of the tools instead (tools/builder/workdisc.py).

    python -I tools/cachestamp.py check [WORK] [--kind port|data] [--scenario S1|S2]   one line per folder, exit 3 if stale
    python -I tools/cachestamp.py adopt DIR KIND      stamp DIR with the current tools (only after verifying it equals a fresh run)

require(WORK, kind, scenario) is what builds call: it exits at once with one line naming the folder, its stamp and the
commits that touched the tools since, unless SF3_ALLOW_STALE=1 (or WORK is a builder's from-disc folder: it has `.done`).
"""
import os, sys, ast, json, time, hashlib, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
STAMP = '.stamp.json'

KINDS = {
    # port_for_banks.py and the scripts it runs (extract, xlate, s1layout, retarget, port_scenes, map_check, sprite_check)
    # and the scene-file analysis that reads the originals (scenes.py)
    'port': dict(roots=['tools/port/port_for_banks.py', 'tools/port/extract.py', 'tools/port/xlate.py', 'tools/port/s1layout.py',
                        'tools/port/retarget.py', 'tools/port/port_scenes.py', 'tools/data/map_check.py',
                        'tools/data/sprite_check.py', 'tools/decomp/scenes.py'], extra=[],
             # scenes.py imports hybrid.py for its compile step only (the port is made from the scene analysis, never compiled):
             # an edit of the compiler driver (the build cache, 25 Nov 2026) must not make every port stale
             skip=['tools/decomp/hybrid.py']),
    'data': dict(roots=['tools/data/extract.py'], extra=['data/overrides', 'data/registry', 'data/pd_standalone']),
}
SEARCH = ['tools', 'emu']


def git(*args, cwd=REPO):
    try:
        r = subprocess.run(['git', '-C', cwd] + list(args), capture_output=True, text=True, timeout=60)
        return r.stdout.strip() if r.returncode == 0 else None
    except (OSError, subprocess.SubprocessError):
        return None


def has_git():
    return os.path.exists(os.path.join(REPO, '.git')) and git('rev-parse', 'HEAD') is not None


_dirs = None
def _search_dirs():
    global _dirs
    if _dirs is None:
        _dirs = []
        for s in SEARCH:
            b = os.path.join(REPO, s)
            for d, subs, _ in os.walk(b):
                subs[:] = [x for x in subs if not x.startswith(('.', '__'))]
                _dirs.append(d)
    return _dirs


def _imports(path):
    try: tree = ast.parse(open(path, encoding='utf-8', errors='replace').read())
    except (OSError, SyntaxError): return []
    names = []
    for n in ast.walk(tree):
        if isinstance(n, ast.Import): names += [a.name for a in n.names]
        elif isinstance(n, ast.ImportFrom) and n.module and not n.level: names.append(n.module)
        elif isinstance(n, ast.ImportFrom) and n.level:
            names += [a.name for a in n.names]
    return names


def closure(roots):
    """repository-relative paths of ROOTS and the project modules they import (statically), sorted"""
    seen, todo, dirs = set(), [os.path.join(REPO, r) for r in roots], _search_dirs()
    while todo:
        p = os.path.normpath(todo.pop())
        if p in seen or not os.path.isfile(p): continue
        seen.add(p)
        for name in _imports(p):
            parts = name.split('.')
            for d in [os.path.dirname(p)] + dirs:
                f = os.path.join(d, *parts) + '.py'
                if os.path.isfile(f): todo.append(f); break
                f = os.path.join(d, *parts, '__init__.py')
                if os.path.isfile(f): todo.append(f); break
    return sorted(os.path.relpath(p, REPO).replace('\\', '/') for p in seen)


def generating(kind):
    k = KINDS[kind]
    return [f for f in closure(k['roots']) if f not in k.get('skip', ())] + list(k['extra'])


def files_sha(kind):
    """SHA-1 over the generating files' contents (line ends normalised; this module itself is left out: it makes no data)"""
    h = hashlib.sha1()
    for f in generating(kind):
        if f == 'tools/cachestamp.py': continue
        p = os.path.join(REPO, f)
        paths = [p] if os.path.isfile(p) else sorted(os.path.join(d, n) for d, _, ns in os.walk(p) for n in ns) if os.path.isdir(p) else []
        for q in paths:
            h.update(os.path.relpath(q, REPO).replace(chr(92), '/').encode())
            h.update(open(q, 'rb').read().replace(bytes([13, 10]), bytes([10])))
    return h.hexdigest()


def dirty_files(kind):
    out = git('status', '--porcelain', '-uno', '--', *generating(kind))
    return [ln.split(None, 1)[-1] for ln in (out or '').splitlines() if ln.strip()]


def quick_sha(path):
    if os.path.isdir(path):                  # an installed disc folder (SF3PC): its files' names and sizes, the system area
        h = hashlib.sha1(); size = 0
        for d, ds, ns in os.walk(path):
            ds.sort()
            for n in sorted(ns):
                q = os.path.join(d, n); size += os.path.getsize(q)
                h.update((os.path.relpath(q, path) + '|' + str(os.path.getsize(q)) + '|').encode())
        with open(os.path.join(path, '_disc', 'system.bin'), 'rb') as f: h.update(f.read(4 << 20))
        return dict(size=size, sha1=h.hexdigest())
    st = os.stat(path)
    h = hashlib.sha1(); h.update(str(st.st_size).encode())
    with open(path, 'rb') as f: h.update(f.read(4 << 20))
    return dict(size=st.st_size, sha1=h.hexdigest())


def disc_ids(discs):
    out = {}
    for slot, path in (discs or {}).items():
        try:
            sys.path.insert(0, os.path.join(HERE, 'text'))
            import x5lib
            out[slot] = quick_sha(os.path.abspath(x5lib.track1(path)))
        except (OSError, ImportError, Exception):
            pass
    return out


def write(folder, kind, discs=None):
    """stamp FOLDER as made now by the current tools"""
    try: os.makedirs(folder, exist_ok=True)
    except OSError: return None
    s = dict(kind=kind, tools_sha1=files_sha(kind), commit=git('rev-parse', 'HEAD') or '?',
             dirty=dirty_files(kind) if git('rev-parse', 'HEAD') else [], discs=disc_ids(discs),
             made=time.strftime('%Y-%m-%d %H:%M:%S'))
    with open(os.path.join(folder, STAMP), 'w', encoding='utf-8') as f: json.dump(s, f, indent=1)
    return s


def read(folder):
    try: return json.load(open(os.path.join(folder, STAMP), encoding='utf-8'))
    except (OSError, ValueError): return None


def check(folder, kind):
    """None when FOLDER was made by the tools as they are now, else one line saying why"""
    s = read(folder)
    if not s:
        return f'{folder} has no stamp (made before stamps existed)'
    if s.get('kind') != kind: return f'{folder}: stamp is of kind {s.get("kind")}, not {kind}'
    cur = files_sha(kind)
    # also_sha1 (27 Nov 2026): newer tools proven to make the same folder byte for byte (the folder regenerated and
    # compared) are added there, so older branches (tools_sha1) and newer ones both pass without a regeneration
    if s.get('tools_sha1') == cur or cur in (s.get('also_sha1') or []): return None
    c = s.get('commit') or '?'
    newer = (git('log', '--format=%h', f'{c}..HEAD', '--', *generating(kind)) or '').split() if c != '?' else []
    return (f'{folder} (stamp: tools of commit {c[:8]}, made {s.get("made", "?")}) differs from the tools that make it now'
            + (f': {len(newer)} newer commit(s) {" ".join(newer[:6])}{" ..." if len(newer) > 6 else ""}' if newer else ''))


def stale_lines(work, kind, scenario=None):
    """the check of the folders of KIND under WORK that a build for SCENARIO reads"""
    scen = [scenario] if scenario else ['S1', 'S2']
    if kind == 'port':
        dirs = [os.path.join(work, 'port', s + 'bank') for s in scen]
    else:
        dirs = [os.path.join(work, 'data')]
    return [m for d in dirs if os.path.isdir(d) for m in [check(d, kind)] if m]


def require(work, kind='port', scenario=None):
    """exit (3) with one line when the folders a build reads are older than the tools that make them. Skipped: no git,
    SF3_ALLOW_STALE=1, a builder's from-disc folder (.done: its key holds the tools' contents)"""
    if os.environ.get('SF3_ALLOW_STALE') == '1' or os.path.isfile(os.path.join(work, '.done')): return
    bad = stale_lines(work, kind, scenario)
    if bad:
        sys.exit('STALE CACHE: ' + bad[0] + '. Regenerate it (tools/port/port_for_banks.py, see docs/OPEN_ISSUES.md O80) '
                 'or set SF3_ALLOW_STALE=1 to use it anyway.')


def main():
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument('op', choices=['check', 'adopt', 'also', 'files'])
    ap.add_argument('arg', nargs='?')
    ap.add_argument('arg2', nargs='?')
    ap.add_argument('--kind', choices=sorted(KINDS))
    ap.add_argument('--scenario')
    a = ap.parse_args()
    if a.op == 'files':
        print('\n'.join(generating(a.arg or 'port'))); return
    if a.op == 'adopt':
        print(write(a.arg, a.arg2)); return
    if a.op == 'also':                      # FOLDER KIND: accept the current tools for FOLDER too (only after the
        st = read(a.arg)                    # folder regenerated by them was shown byte-equal to it)
        if not st or st.get('kind') != a.arg2: sys.exit(f'{a.arg}: no stamp of kind {a.arg2}')
        cur = files_sha(a.arg2); al = st.setdefault('also_sha1', [])
        if cur != st.get('tools_sha1') and cur not in al: al.append(cur)
        with open(os.path.join(a.arg, STAMP), 'w', encoding='utf-8') as f: json.dump(st, f, indent=1)
        print(a.arg, 'also accepts', cur[:12]); return
    sys.path.insert(0, os.path.join(REPO, 'emu'))
    from paths import WORK
    work = a.arg or WORK
    rc = 0
    # (27 Nov 2026) the check without --scenario covers PDbank too (scenes.py's PD units read it; builds still check only
    # the folders they read, through require())
    for kind in ([a.kind] if a.kind else sorted(KINDS)):
        bad = [m for sc in ([a.scenario] if a.scenario else ['S1', 'S2', 'PD']) for m in stale_lines(work, kind, sc)]             if kind == 'port' else stale_lines(work, kind, a.scenario)
        for m in bad: print('STALE', kind, m); rc = 3
        if not bad: print('ok', kind)
    sys.exit(rc)


if __name__ == '__main__':
    main()
