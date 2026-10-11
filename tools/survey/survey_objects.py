"""Every battle file: object numbers (61..90) and allocator slots passed to the unit lookup, its
address-of, and the X022 script library; with the header entries that reach each call."""
import os, sys, json
from scene import *
rows = []
files = sorted(f for f in os.listdir(DISC) if f.startswith('X1BTL') and f.endswith('.BIN'))
for fn in files:
    try: s = Scene(fn)
    except Exception as e: print(fn, 'ERR', e); continue
    objs = s.static_objects()
    nobj = sum(1 for i in objs if i >= 60)
    alloc = any(t in (ALLOC, ALLOC_PLACE) for c in s.calls.values() for _, t, _ in c)
    refs = []
    for f, c in s.calls.items():
        for a, t, r in c:
            if not (t in (LOOKUP, ADDR_OF) or t in X022_EXPORTS): continue
            for reg in ('r4', 'r5', 'r6', 'r7'):
                v = r[reg]
                hit = (isinstance(v, int) and 61 <= v <= 90) or (isinstance(v, tuple) and (v[0] == 'ret' and v[1] in (ALLOC, ALLOC_PLACE) or v[0] == 'ret+' and isinstance(v[1], tuple) and v[1][1] in (ALLOC, ALLOC_PLACE)))
                if hit:
                    refs.append({'site': hex(a), 'func': hex(f), 'target': hex(t), 'reg': reg,
                                 'value': v if isinstance(v, int) else 'alloc' + (f'+{v[2]}' if v[0] == 'ret+' else ''),
                                 'entries': sorted(s.reach.get(f, ())), 'cutscene': f in s.in_cutscene})
    rows.append({'file': fn, 'static_objects': nobj, 'static_ids': [hex(i) for i in objs], 'allocates': alloc,
                 'actor_placers': [hex(x) for x in sorted(s.places_actors)], 'refs': refs})
json.dump(rows, open('/home/claude/sf3/tools/survey/objects_survey.json', 'w'), indent=1)
for r in rows:
    refs = r['refs']
    bat = [x for x in refs if not x['cutscene']]
    print(f"{r['file']:14} objs {r['static_objects']:2} alloc {int(r['allocates'])} placers {len(r['actor_placers'])} refs {len(refs):3} (outside cutscene fns {len(bat):3})")
