"""Summary of a verify_cache lockstep rerun: per disc, the files whose result is not "N states, 0 with different logic"
and the files whose log changed from the previous result (verify_cache keeps <FILE>.prev.txt when a log changes),
with the new differing states and the old and new result lines.

    python -I tools/lockstep_summary.py [--disc S3,S1,S2,PD] [--visit]

Reads <build>/verify_cache/lockstep.json and lockstep/<FILE>.txt (+ .prev.txt) of each disc's build (emu/scene_states
disc_setup; S3: Work/decomp_build/S3/scenes). Exit status 1 when a file has logic differences it didn't have before.
"""
import os, re, sys, json, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'emu'))
import verify_cache as vc

DIFF = re.compile(r'(\d+) states, (\d+) with different logic')


def states(log):
    """{state: its line} of the states whose line doesn't say logic identical"""
    return {l.split(':', 1)[0]: l for l in log.splitlines() if '.state:' in l and 'logic identical' not in l}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--disc', default='S3,S1,S2,PD')
    ap.add_argument('--visit', action='store_true')
    a = ap.parse_args()
    tag = 'lockstep' + ('_visit' if a.visit else '')
    new_diff = 0
    for disc in a.disc.upper().split(','):
        build = vc.setup(disc)['build']
        cp = os.path.join(build, 'verify_cache', tag + '.json')
        if not os.path.exists(cp): print(f'{disc}: no {cp}'); continue
        cache = json.load(open(cp))
        cdir = os.path.join(build, 'verify_cache', tag)
        rd = lambda p: vc.norm(open(p, encoding='utf-8', errors='replace').read()) if os.path.exists(p) else None
        bad = changed = 0
        for f, c in sorted(cache.items()):
            cur, prev = rd(os.path.join(cdir, f + '.txt')), rd(os.path.join(cdir, f + '.prev.txt'))
            m = DIFF.match(c['line'])
            ok = bool(m and m.group(2) == '0') or c['line'].startswith('no ')
            bad += not ok
            if ok and prev is None: continue
            if prev is not None:
                changed += 1
                was = prev.splitlines()[-1] if prev else '?'
                now_s, was_s = states(cur or ''), states(prev)
                fresh = sorted(set(now_s) - set(was_s))
                tagname = 'NEW DIFFERENCE' if fresh else ('changed' if ok else 'still differs')
                new_diff += bool(fresh)
                print(f'{disc} {f:14s} {tagname:14s} {c["line"]}   (was: {was})')
                for s in fresh: print(f'    {now_s[s][:300]}')
            else:
                print(f'{disc} {f:14s} differs        {c["line"]}   (no earlier result kept)')
        print(f'{disc}: {len(cache)} files, {bad} with logic differences, {changed} with a log changed from the previous result')
    sys.exit(1 if new_diff else 0)


if __name__ == '__main__':
    main()
