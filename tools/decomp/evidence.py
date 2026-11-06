"""What vouches for each scene function in C, per disc: the function tests (funcdiff on the grid's made-up arguments,
and the real calls captured in play), and whether lockstep's plays run it at all. No emulator: it reads the last
results (emu/scene_test.py's logs in <build>/test/, emu/scene_cover.py's <build>/cover/, the generated sources in
<build>/src/). 6 Nov 2026: planted faults showed the function tests catching faults lockstep never reached (a battle
event past lockstep's 3,000 frames; a sound command, which lockstep doesn't watch), so how much C rests on the grid
alone is the number to watch.

    python -I tools/decomp/evidence.py [--disc D] [--files]

A function is counted once per source block: a library block compiled into many files is one function, its
evidence the union of its copies' (tested in any copy's file, real calls in any, run by lockstep in any).
Classes, strongest first:
  played+calls  lockstep's plays run it, and real calls captured in play agree
  played        lockstep runs it; the function test had the grid only
  calls         real calls agree; no lockstep state runs it
  grid          the grid's made-up arguments only
  differs       the grid differs (each such case reproduced as a test artifact or left for a fixer: decomp/README.md)
  untested      no function test (a base library copy: tested by the library's own tests) and no lockstep run
Writes <build>/evidence.txt (the summary, then a line per file with --files) and <build>/evidence.json.
"""
import os, re, sys, json, glob, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'emu'))
sys.path.insert(0, os.path.join(HERE, '..', 'text'))
import verify_cache

LINE = re.compile(r'([0-9A-F]{8}): (?:same in (?:all )?(\d+)(?: of (\d+))? runs \((\d+) captured calls?\)|(DIFFERS))')
ORDER = ['played+calls', 'played', 'calls', 'grid', 'differs', 'untested']


def blocks_of(text, file):
    """{ORIG address: block key}: a library block by (source file, line), a scene's own function by (file, address)"""
    out, path, line = {}, '', 0
    for ln in text.splitlines():
        m = re.match(r'#line (\d+) "(.*)"', ln)
        if m: path, line = os.path.basename(m.group(2)).lower(), int(m.group(1)) - 1; continue
        line += 1
        m = re.match(r'ORIG\(0x([0-9A-Fa-f]+)\)', ln)
        if m:
            a = m.group(1).upper().zfill(8)
            out[a] = (file, a) if path.startswith('x1') or not path else (path, line)
    return out


CAPTURE = os.path.join(verify_cache.WORK, 'runs', 'capture')


def captured(disc):
    """{FILE: {function start: real calls captured}}: the captures the pipeline (and S3's earlier batches) compared
    original and C on before merging (Work/runs/capture/scenes_*: <FILE>/.../captures.json). scene_test doesn't
    replay them, so they vouch for the C as merged, not for later builds."""
    other = {'S1': 'scenes_pipe_S1', 'S2': 'scenes_pipe_S2', 'PD': 'scenes_pipe_PD'}
    roots = [other[disc]] if disc in other else [d for d in os.listdir(CAPTURE) if d.startswith('scenes_')
                                                 and d not in other.values()]
    out = collections.defaultdict(collections.Counter)
    for r in roots:
        for p in glob.glob(os.path.join(CAPTURE, r, '**', 'captures.json'), recursive=True):
            parts = os.path.relpath(p, os.path.join(CAPTURE, r)).split(os.sep)
            f = next((x.upper() for x in parts if x.upper().startswith('X1')), None)
            if not f: continue
            f = f.split('_SC')[0] if '_SC' in f and not os.path.exists(os.path.join(CAPTURE, r, f)) else f
            try:
                for c in json.load(open(p)): out[f + '.BIN'][c['pc'].upper()] += 1
            except (ValueError, KeyError, OSError):
                pass
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--disc', default=os.environ.get('SCENES_DISC') or 'S3')
    ap.add_argument('--files', action='store_true', help='a line per file as well')
    a = ap.parse_args()
    disc = a.disc.upper()
    build = verify_cache.setup(disc)['build']
    caps = captured(disc)
    ev = {}                                   # block -> dict(tested, runs, calls, differs, played, files)
    per_file = {}
    long_cover = []
    for src in sorted(glob.glob(os.path.join(build, 'src', 'x1*.c'))):
        file = os.path.basename(src)[:-2].upper() + '.BIN'
        blocks = blocks_of(open(src, encoding='utf-8', errors='replace').read(), file)
        if not blocks: continue
        tests = {}
        tp = os.path.join(build, 'test', file + '.txt')
        if os.path.exists(tp):
            for ln in open(tp, encoding='utf-8', errors='replace'):
                m = LINE.match(ln)
                if not m: continue
                d = tests.setdefault(m.group(1), dict(calls=0, differs=False))
                if m.group(5): d['differs'] = True
                else: d['calls'] = max(d['calls'], int(m.group(4)))
        cover = {}
        cp = os.path.join(build, 'cover', file + '.json')
        if os.path.exists(cp):
            j = json.load(open(cp))
            cover = j.get('funcs', {})
            if any(s[1] > 3000 for s in j.get('states', [])): long_cover.append(file)
        for addr, b in blocks.items():
            e = ev.setdefault(b, dict(tested=False, calls=0, differs=False, played=False, files=set(), kind=
                                      'own' if b[0] == file else 'scene library' if b[0].startswith('lib_scn') else 'base library'))
            e['files'].add(file)
            t = tests.get(addr)
            if t:
                e['tested'] = True; e['calls'] = max(e['calls'], t['calls']); e['differs'] |= t['differs']
            if cover.get(addr): e['played'] = True
            e['calls'] = max(e['calls'], caps.get(file, {}).get(addr, 0))
            per_file.setdefault(file, []).append(b)

    def cls(e):
        if e['differs']: return 'differs'
        if e['played'] and e['calls']: return 'played+calls'
        if e['played']: return 'played'
        if e['calls']: return 'calls'
        if e['tested']: return 'grid'
        return 'untested'
    total = collections.Counter(cls(e) for e in ev.values())
    by_kind = collections.defaultdict(collections.Counter)
    for e in ev.values(): by_kind[e['kind']][cls(e)] += 1
    n = len(ev)
    pct = lambda c, m: f'{c:6d} {100 * c / max(m, 1):5.1f}%'
    out = [f'{disc}: {n} functions in C (a library block counted once), {len(per_file)} files',
           '  ' + ' | '.join(f'{k} {total[k]} ({100 * total[k] / max(n, 1):.1f}%)' for k in ORDER)]
    for kind in ('own', 'scene library', 'base library'):
        c = by_kind[kind]; m = sum(c.values())
        if m: out.append(f'  {kind:13s} {m:6d}: ' + ', '.join(f'{k} {c[k]}' for k in ORDER if c[k]))
    if long_cover:
        out.append(f'  (coverage measured past lockstep\'s 3,000 frames, so "played" overstates: {", ".join(long_cover)})')
    if a.files:
        out.append('')
        for file in sorted(per_file):
            c = collections.Counter(cls(ev[b]) for b in set(per_file[file]))
            out.append(f'{file:14s} {sum(c.values()):4d}  ' + '  '.join(f'{k} {c[k]}' for k in ORDER if c[k]))
    text = '\n'.join(out)
    print(text)
    open(os.path.join(build, 'evidence.txt'), 'w', encoding='utf-8', newline='\n').write(text + '\n')
    json.dump({f'{b[0]}:{b[1]}': dict(cls=cls(e), calls=e['calls'], kind=e['kind'], files=sorted(e['files']))
               for b, e in ev.items()}, open(os.path.join(build, 'evidence.json'), 'w'), indent=0)


if __name__ == '__main__':
    main()
