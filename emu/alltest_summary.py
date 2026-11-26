"""The all-switches battle sweep's results (emu/alldrive.py, one JSON a row and tag in a folder): the table of the on and
the off (baseline) runs, and the verdict.

    python -I emu/alltest_summary.py RUN_DIR [--tags on off]

Rows of the on run that crashed, stalled for 900 frames or more, or failed in the driver are problems; one the off run has
as well is the engine's own (listed, not counted). A stall alldrive recorded as `cd_queue_stall` (1ST's CD load queue
paused for good while 1ST in memory is the start state's, not the image's: the original engine's deadlock, which
FIX_CD_STALL in the image's 1ST would lift) is the engine's too: shown in the table, listed, not counted (17 Nov 2026).
verdict(run_dir) -> (ok, one-line reason, table text).
(16 Nov 2026 as Work/tmp/alltest/summarize.py; in emu/ 17 Nov 2026.)"""
import json, glob, os, re, sys


def load(run_dir, tag):
    out = {}
    for p in glob.glob(os.path.join(run_dir, f'{tag}_r*.json')):
        m = re.search(r'_r(\d+)\.json$', p)
        if m: out[int(m.group(1))] = json.load(open(p))
    return out


def problems(d):
    """the serious findings of a row: crash, stall, driver error"""
    if d is None: return ['not run']
    out = []
    if d.get('error'): out.append('ERROR: ' + d['error'][:80])
    if d.get('crashed'): out.append('CRASH ' + ','.join(str(e.get('pc')) for e in d.get('crash_events', [])[:2]))
    if d.get('max_no_progress', 0) >= 900 and not d.get('cd_queue_stall'): out.append(f'STALL {d["max_no_progress"]}f')
    return out


def fmt(d):
    if d is None: return 'not run'
    bits = problems(d)
    q = d.get('cd_queue_stall')
    if q: bits.append(f'engine CD queue stall {d.get("max_no_progress")}f (1ST paused, {q.get("read_ahead_sectors")} sectors read ahead; the start state\'s 1ST)')
    if d.get('odd'): bits.append('odd: ' + ', '.join(f'{k} x{v[0]}' for k, v in d['odd'].items()))
    if d.get('slack_violation_count'): bits.append(f'slack writes {d["slack_violation_count"]}')
    return '; '.join(bits) if bits else 'clean'


def table(on, off):
    lines = ['| row | battle file | frames (on / off) | rounds | combat scenes | probes ok/tried | ON result | baseline (all off) result |',
             '|---|---|---|---|---|---|---|---|']
    for r in sorted(set(on) | set(off)):
        a, b = on.get(r), off.get(r)
        nm = (a or b).get('name', '?')
        lines.append(f'| {r} | {nm} | {a.get("frames_run") if a else "-"} / {b.get("frames_run") if b else "-"} | '
                     f'{a.get("rounds_max") if a else "-"} / {b.get("rounds_max") if b else "-"} | '
                     f'{a.get("combats") if a else "-"} / {b.get("combats") if b else "-"} | '
                     f'{(str(a.get("probe_successes")) + "/" + str(a.get("probe_attempts"))) if a else "-"} | {fmt(a)} | {fmt(b)} |')
    return '\n'.join(lines)


def verdict(run_dir, tags=('on', 'off'), expect=None):
    """-> (ok, reason, table); expect: the rows that should have a result (a missing one is a problem)"""
    on, off = load(run_dir, tags[0]), load(run_dir, tags[1])
    if not on: return False, 'no result of the on run', ''
    rows = sorted(set(expect or on) | set(on))
    def kind(d): return ((d or {}).get('start_turn') or [None, None, None])[2]
    def dep(r):     # (O113) a stall alone, from runs whose start states led with a player unit in one and not the other
        a, b = on.get(r), off.get(r)
        return (bool(a) and bool(b) and kind(a) and kind(b) and kind(a) != kind(b)
                and all(x.startswith('STALL') for x in problems(a) + problems(b)))
    startdep = [r for r in rows if problems(on.get(r)) and dep(r)]
    new = [r for r in rows if problems(on.get(r)) and not (r in off and problems(off[r])) and r not in startdep]
    own = [r for r in rows if problems(on.get(r)) and r in off and problems(off[r])]
    ok = not new
    reason = f'{len(rows)} battles on, {len(off)} off: ' + (f'{len(new)} new problem rows {new[:8]}' if new else 'no new problem')
    if own: reason += f'; {len(own)} also in the baseline {own[:6]}'
    if startdep: reason += (f'; {len(startdep)} stall rows {startdep[:6]} not compared: the {tags[0]} and {tags[1]} runs started from different '
                            f'leftover turns (player vs monster unit), which the old probe turned into a stall (O113)')
    eng = [r for r in rows if (on.get(r) or {}).get('cd_queue_stall')]
    if eng: reason += f'; {len(eng)} engine CD queue stalls {eng[:6]} (not counted)'
    return ok, reason, table(on, off)


if __name__ == '__main__':
    if len(sys.argv) < 2: sys.exit(__doc__)
    ok, why, tab = verdict(sys.argv[1])
    print(tab); print(); print(('OK: ' if ok else 'PROBLEM: ') + why)
    sys.exit(0 if ok else 1)
