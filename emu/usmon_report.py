"""The table of emu/usmon_proof.py's results (Work/tmp/usmon/out/*.json).

    python -I emu/usmon_report.py [OUT_DIR]

Per disc: the real saves (rebuilt set-up against the user's own battle saves) and the AI-played rows. "Outside" = bytes that
differ and are neither in the continuation coder's 41 fields (splitbtl.c), nor in the 16 current-stat bytes, nor in usmon_proof.EXTRA
(+0x00-+0x08, the 12 item bytes +0x2C-+0x37 and the action slots +0x54-+0x59): what the proposed record would fail to carry."""
import os, sys, json, glob, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import usmon_proof as U

OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(U.WORK, 'tmp', 'usmon', 'out')
KEPT = set(U.K) | U.STATS


def outside(unc):
    return {o: v for o, v in unc.items() if int(o, 16) not in KEPT}


def main():
    res = [json.load(open(p)) for p in sorted(glob.glob(os.path.join(OUT, '*.json')))]
    for disc in ('S1', 'S2', 'S3', 'PD'):
        saves = [r for r in res if r['disc'] == disc and 'vs_save' in r]
        rows = [r for r in res if r['disc'] == disc and 'vs_save' not in r]
        print(f'=== {disc}: {len(saves)} real battle saves, {len(rows)} played rows')
        bad = [r for r in saves if 'error' in r]
        saves = [r for r in saves if 'error' not in r]
        if bad: print('  no set-up seen in', [r['name'] for r in bad])
        by = collections.defaultdict(list)
        for r in saves: by[r['battle']].append(r)
        print('  real saves by battle: n saves | set-up units | units in both | late units | stale | outside-offsets | model bytes max')
        unc_all = collections.Counter()
        for b in sorted(by):
            rs = by[b]
            o = set(); late = 0; stale = 0; both = 0; units = 0; gone = 0
            for r in rs:
                v = r['vs_save']
                for off, sl in outside(v['uncoded']).items(): o.add(off); unc_all[off] += len(sl)
                late = max(late, len(v['late'])); stale = max(stale, len(v['stale'])); both = max(both, v['units_both']); units = max(units, len(r['m0_units'])); gone += len(v['gone'])
            print(f'    battle {b:3d} row {rs[0]["row"]:3d}: {len(rs):2d} | {units:2d} | {both:2d} | {late} | {stale:2d} | {sorted(o) or "-"} | {max(r["vs_save"]["model_bytes"] for r in rs)}'
                  + (f' | GONE {gone}' if gone else ''))
        if saves:
            allv = [r['vs_save'] for r in saves]
            exact = sum(1 for v in allv if not outside(v['uncoded']) and not v['late'] and not v['gone'])
            print(f'  saves rebuilt exactly (outside nothing, no late, none gone): {exact}/{len(saves)}; late units in {sum(1 for v in allv if v["late"])} saves; '
                  f'largest model record {max(v["model_bytes"] for v in allv)} bytes')
            kinds = collections.Counter()
            for v in allv:
                for off, sl in v['uncoded'].items(): kinds[off] += len(sl)
            print('  uncoded offsets seen (all, in units):', dict(sorted(kinds.items(), key=lambda kv: int(kv[0], 16))))
            print('  outside the model:', dict(unc_all) or 'none')
            lates = [(r['name'], r['battle'], v) for r in saves for v in [r['vs_save']] if v['late']]
            for n, b, v in lates[:40]: print(f'    late: {n} battle {b}: ' + ', '.join(f'slot {i} mid {d["mid"]} side {d["side"]} nz {d["nonzero"]}' for i, d in v['late'].items()))
        if rows:
            print('  played rows: row | battle | set-up units | late-seen-in-play | slots changed at the end | outside offsets after play')
            for r in sorted(rows, key=lambda r: r['row']):
                if 'error' in r: print(f'    row {r["row"]}: {r["error"]}'); continue
                last = r['vs_later'][-1] if r['vs_later'] else {}
                cr = sorted({i for x in r['vs_later'] for i in x.get('created', [])})
                o = set()
                for x in r['vs_later']: o |= set(outside(x['uncoded']))
                print(f'    row {r["row"]:3d} battle {r["battle"]:3d}: {len(r["m0_units"]):2d} units, changed slots {last.get("slots")}, created in play {cr or "-"}, outside {sorted(o) or "-"}')


if __name__ == '__main__':
    main()
