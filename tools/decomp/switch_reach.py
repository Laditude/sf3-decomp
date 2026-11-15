"""Which build switches reach a scenario build made by banks_build.py (15 Nov 2026; docs/SCENARIO_BANKS.md, "Switches in the
scenario builds").

    python -I tools/decomp/switch_reach.py [PRESET]       the table for a preset file (default decomp/presets/definitive.txt)

For each switch (option_index.py says which C tests it) and each of S1, S2, PD:
  yes     the scenario image's build carries it: engine modules (the relinked set, 1ST packed), the disc's scene files,
          the effect blocks (EFFECT.BIN), the sound driver (SOUND.ENV)
  -       nothing of that disc's C tests it (no change to make)
  no PD   banks_build.py has no PD scenario yet (SCENARIOS holds S1 and S2): the engine part would carry over, the
          PD's own scene files would need the PD scenario
"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import option_index

BUILT = ('S1', 'S2')                                # the scenarios banks_build.py builds (SCENARIOS)
NOT_RELINKED = ()                                   # engine modules the scenario image takes packed, not relinked (1ST: packed, option-on)


def preset_switches(path):
    out = []
    for ln in open(path, encoding='utf-8'):
        ln = ln.split('#')[0].strip()
        if ln: out.append(ln)
    return out


def reach(name, idx):
    """{disc: (reaches, why)} for the switch NAME (no =value)"""
    r = idx.get(name)
    res = {}
    for d in ('S1', 'S2', 'PD'):
        parts = []
        if r:
            if r['modules']: parts.append('engine ' + ' '.join(r['modules']))
            if r['scenes'].get(d): parts.append(f'{len(r["scenes"][d])} scene file(s)')
            if r['effects']: parts.append('effect ' + ' '.join(r['effects']))
            if any(p.startswith('drv68k/') for p in r['other']): parts.append('sound driver')
            if r['libs']: parts.append('scene library')
        if not r or not (r['modules'] or r['effects'] or r['libs'] or r['scenes'].get(d) or
                         any(p.startswith('drv68k/') for p in r['other'])):
            res[d] = (None, 'only another disc\'s scenes test it' if r and r['scenes'] else 'no C tests it')
        elif d not in BUILT:
            res[d] = (False, 'no PD scenario in banks_build.py (' + ', '.join(parts) + ')')
        else:
            res[d] = (True, ', '.join(parts))
    return res


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'decomp', 'presets', 'definitive.txt')
    idx = option_index.index()
    n = {d: 0 for d in ('S1', 'S2', 'PD')}
    rows = []
    for sw in preset_switches(path):
        name = sw.split('=')[0]
        res = reach(name, idx)
        rows.append((sw, res))
        for d, (ok, _) in res.items(): n[d] += ok is True
    print(f'{len(rows)} switches in {os.path.relpath(path, ROOT)}')
    for sw, res in rows:
        print(f'{sw:28s}' + ' '.join(f'{d}:{"yes" if res[d][0] else "-" if res[d][0] is None else "NO"}' for d in res)
              + '  ' + res['S1'][1])
    print('reach (yes): ' + ', '.join(f'{d} {n[d]}' for d in n))


if __name__ == '__main__':
    main()
