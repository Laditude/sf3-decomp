"""Markdown tables for docs/PORT_S2.md from the translation table and the coverage run.

    python -I tables.py WORK > tables.md

Reads WORK/port/xlate_S2_S3.json (xlate.py) and WORK/port/S2/coverage.json (retarget.py --all).
Prints addresses and counts only (no game data).
"""
import os, sys, json, collections

def runs(pairs):
    """[(k, kk)] -> 'a-b +d' runs of equal shift."""
    out, cur = [], None
    for k, kk in pairs:
        d = kk - k
        if cur and cur[2] == d and k == cur[1] + 1: cur[1] = k
        else:
            if cur: out.append(cur)
            cur = [k, k, d]
    if cur: out.append(cur)
    return ', '.join((f'{a}' if a == b else f'{a}-{b}') + f' {d:+d}' for a, b, d in out)


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    work = sys.argv[1]
    x = json.load(open(os.path.join(work, 'port', 'xlate_S2_S3.json'), encoding='utf-8'))
    cov = json.load(open(os.path.join(work, 'port', 'S2', 'coverage.json'), encoding='utf-8'))
    uses = collections.defaultdict(lambda: collections.Counter())
    for t in cov['targets']: uses[t['module']][t['status']] += t['uses']
    use_at = collections.Counter(); scenes_at = collections.Counter()
    for t in cov['targets']: use_at[(t['module'], t['src'])] += t['uses']; scenes_at[(t['module'], t['src'])] = max(scenes_at[(t['module'], t['src'])], t['scenes'])

    print('### Modules\n')
    print('| Module | S2 base | S3 base | file id S2→S3 | slots: same / moved / data / unexported / none | functions: bytes / identical / shape / similar / none | scene refs (code literals) |')
    print('|---|---|---|---|---|---|---|')
    for n, m in sorted(x['modules'].items()):
        sl = collections.Counter(r[6] for r in x['slots'].get(n, []))
        fn = collections.Counter(r[2] for r in x['functions'].get(n, []))
        u = uses.get(n)
        us = f"{sum(u.values())}" + (f" ({', '.join(f'{k} {v}' for k, v in sorted(u.items()) if k not in ('rewritten', 'unchanged'))})" if u and any(k not in ('rewritten', 'unchanged') for k in u) else '') if u else '–'
        fid = f"{m['src_file_id']:#x}→{m['dst_file_id']:#x}" if m['src_file_id'] is not None and m['dst_file_id'] is not None else '–'
        print(f"| {n} | {m['src_base']} | {m['dst_base']} | {fid} | {sl['same']} / {sl['moved']} / {sl['data']} / {sl['unexported']} / {sl['none']} "
              f"| {fn['bytes']} / {fn['identical']} / {fn['shape']} / {fn['similar']} / {fn['none']} | {us} |")
    print(f"\nRAM outside modules: {sum(uses['RAM'].values())} scene refs ({', '.join(f'{k} {v}' for k, v in sorted(uses['RAM'].items()))})\n")

    print('### Jump-table slots that do not stay in place\n')
    print('Slot numbers S2 → S3 ("26-70 +2" = slots 26 to 70 move up by 2). Uses = code literals in S2 scenes.\n')
    print('| Module | moved (runs) | unexported in S3 (S2 slot → S3 function, uses) | no S3 counterpart (slot, uses) |')
    print('|---|---|---|---|')
    for n, rows in sorted(x['slots'].items()):
        mv = [(r[0], r[3]) for r in rows if r[6] == 'moved']
        ux = [f"{r[0]}→{r[5]} ({use_at[(n, r[1])]})" for r in rows if r[6] == 'unexported']
        no = [f"{r[0]} ({use_at[(n, r[1])]})" for r in rows if r[6] == 'none']
        if mv or ux or no:
            print(f"| {n} | {runs(mv) or '–'} | {', '.join(ux) or '–'} | {', '.join(no) or '–'} |")

    print('\n### Engine functions S2 scenes call that are not byte-identical in S3\n')
    print('Behaviour may differ: check before trusting a ported scene. Sorted by uses.\n')
    print('| Module | S2 | S3 | match | uses | scenes |')
    print('|---|---|---|---|---|---|')
    rows = []
    for t in cov['targets']:
        if t['status'] not in ('rewritten', 'unchanged', 'low-confidence'): continue
        if t['kind'] not in ('slot', 'func'): continue
        m = t['method']
        if '(bytes)' in m or 'function (bytes)' in m or 'data slot' in m: continue
        rows.append((t['uses'], t))
    agg = {}
    for u, t in rows:
        k = (t['module'], t['src'], t['dst'])
        if k in agg: agg[k][0] += u; agg[k][1]['scenes'] = max(agg[k][1]['scenes'], t['scenes'])
        else: agg[k] = [u, dict(t)]
    for u, t in sorted(agg.values(), key=lambda v: -v[0])[:45]:
        print(f"| {t['module']} | {t['src']} | {t['dst']} | {t['method'].replace(' +scene-confirmed', ' ✓scene')} | {u} | {t['scenes']} |")

    print('\n### Not mapped\n')
    print('| Module | S2 address | uses | scenes | example | why |')
    print('|---|---|---|---|---|---|')
    for r in cov['unmapped'] + cov['low_confidence']:
        print(f"| {r['module']} | {r['address']} | {r['uses']} | {r['scenes']} | {r['example']} | {r['how']} |")


if __name__ == '__main__':
    main()
