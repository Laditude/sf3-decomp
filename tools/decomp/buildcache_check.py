"""Does the build cache change anything? (25 Nov 2026, tools/decomp/buildcache.py)

    python -I tools/decomp/buildcache_check.py [--discs S3,S1,S2] [--every 6] [--relinks 10] [--jobs 4] [--keep]

For a sample of each disc's scene files (every Nth of the sorted names) it runs `scenes.py build` three times, into folders of
their own: with the cache off, with an empty cache (cold: every result made and stored), and again with that cache (warm: every
result read), then `relink.py` of the first few files that link normally, the same three ways. The built files (+ .ovl), the
reports and the relinked files and maps (with the run's folder name masked) must be byte-identical across the three, and the
warm run must have read what the cold run stored. Prints one line a disc and the times; exit 1 on any difference.
Runs from the repository it is in, with SF3_WORK as the project's Work folder (the discs' originals).
"""
import os, sys, re, time, shutil, argparse, subprocess, tempfile, hashlib
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
PY = sys.executable


def run(args, env, log):
    t = time.time()
    r = subprocess.run([PY, '-I', *args], cwd=ROOT, env=env, capture_output=True, text=True)
    open(log, 'w', encoding='utf-8').write(r.stdout + r.stderr)
    return r.returncode, time.time() - t


def digest(folder, mask):
    """{relative name: sha1} of the build outputs in FOLDER (text files with MASK, the folder's name, replaced)"""
    out = {}
    for d, _, names in os.walk(folder):
        for n in names:
            if n.endswith('.log'): continue
            p = os.path.join(d, n)
            b = open(p, 'rb').read()
            if n.endswith(('.txt', '.map')):
                b = b.decode('utf-8', 'replace').replace(mask, '<out>').replace(mask.replace('\\', '/'), '<out>').encode()
            out[os.path.relpath(p, folder)] = hashlib.sha1(b).hexdigest()
    return out


CHILD = '''
import sys, os
sys.path.insert(0, os.path.join(ROOT_, 'tools', 'decomp'))
import relink
disc, n, files = sys.argv[1], int(sys.argv[2]), sys.argv[3:]
done = 0
for f in sorted(relink.fully_c(disc)):
    if f not in files or done >= n: continue
    done += 1
    try: relink.relink(f, disc, os.path.join(os.environ['SCENES_OUT'], 'relink', f))
    except SystemExit as e: print(f, 'not relinked:', str(e)[:80])
print(done, 'relinks')
'''


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--discs', default='S3,S1,S2')
    ap.add_argument('--every', type=int, default=6)
    ap.add_argument('--relinks', type=int, default=10)
    ap.add_argument('--jobs', default='4')
    ap.add_argument('--keep', action='store_true')
    a = ap.parse_args()
    sys.path.insert(0, HERE)
    import buildcache
    work = buildcache._work()
    if not work: sys.exit('no Work folder (SF3_WORK)')
    base = tempfile.mkdtemp(prefix='bccheck_', dir=os.path.join(work, 'tmp') if os.path.isdir(os.path.join(work, 'tmp')) else None)
    cache = os.path.join(base, 'cache')
    bad = 0
    for disc in a.discs.split(','):
        orig = os.path.join(work, 'S3', 'scenes') if disc == 'S3' else os.path.join(work, 'decomp_build', disc, 'originals')
        files = sorted(f for f in os.listdir(orig) if re.fullmatch(r'X1\w+\.BIN', f))[::a.every]
        res = {}
        for mode in ('off', 'cold', 'warm'):
            out = os.path.join(base, disc + '_' + mode)
            os.makedirs(out)
            env = dict(os.environ, SF3_WORK=work, SCENES_OUT=out, SCENES_PACK='1', SF3_BUILD_JOBS=a.jobs,
                       SF3_BUILD_CACHE='off' if mode == 'off' else cache, SF3_BUILD_CACHE_LOG=os.path.join(base, 'cache.log'))
            env.pop('SF3_BUILD_FRESH', None)
            env['SF3_ALLOW_STALE'] = '1'                      # (the folders' stamps are not what is tested)
            rc, t1 = run(['tools/decomp/scenes.py', *(['--disc', disc] if disc != 'S3' else []), 'build', *files], env,
                         os.path.join(out, 'build.log'))
            # relink.py: the first files of the sample that link normally (fully C), as relink.fully_c finds them
            code = 'ROOT_ = ' + repr(ROOT) + CHILD
            rl = files
            rc2, t2 = run(['-c', code, disc, str(a.relinks), *rl], env, os.path.join(out, 'relink.log'))
            res[mode] = (rc, rc2, t1, t2, digest(out, out))
            print(f'{disc} {mode:4s}: {len(files)} files built in {t1:.0f} s (exit {rc}), {a.relinks} relinks in {t2:.0f} s (exit {rc2})', flush=True)
        same = (res['off'][4] == res['cold'][4] == res['warm'][4] and res['off'][0] == res['cold'][0] == res['warm'][0] == 0
                and res['off'][1] == res['cold'][1] == res['warm'][1] == 0 and len(res['off'][4]) > 2 * len(files))
        n = len(res['off'][4])
        diff = [k for k in set(res['off'][4]) | set(res['cold'][4]) | set(res['warm'][4])
                if not res['off'][4].get(k) == res['cold'][4].get(k) == res['warm'][4].get(k)]
        print(f'{disc}: {n} files compared, ' + ('IDENTICAL off / cold / warm' if same else f'DIFFER: {diff[:6]}'))
        bad += not same
    log = open(os.path.join(base, 'cache.log')).read().splitlines() if os.path.exists(os.path.join(base, 'cache.log')) else []
    hits = sum(' hit ' in x for x in log)
    stores = sum(' store ' in x for x in log)
    print(f'cache: {stores} results stored, {hits} read; cold {sum(r[2] + r[3] for k, r in res.items() if k == "cold"):.0f} s, '
          f'warm {sum(r[2] + r[3] for k, r in res.items() if k == "warm"):.0f} s for the last disc')
    if not a.keep: shutil.rmtree(base, ignore_errors=True)
    else: print('kept', base)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
