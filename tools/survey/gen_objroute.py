"""objroute.json for build_sf3x.py: the X022 frame table (call sites that can reach the unit lookup)
and, per battle file with widened character loops, the loop functions whose lookups mean
characters. Derived from the disc's code addresses; build_sf3x.py checks X022's SHA-1."""
import json, hashlib, struct, sys, os, importlib.util
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
sys.path.insert(0, HERE)
from x022frames import frames
from scene import Scene, DISC, X022_EXPORTS, LOOKUP, ADDR_OF
spec = importlib.util.spec_from_file_location('b', os.path.join(ROOT, 'patches', 'sf3x', 'build_sf3x.py'))
b = importlib.util.module_from_spec(spec); spec.loader.exec_module(b)
x022 = open(DISC + 'X022.BIN', 'rb').read()
t, bad = frames(); assert not bad
out = {'x022_sha1': hashlib.sha1(x022).hexdigest(), 'x022_sig': struct.unpack('>I', x022[8:12])[0],
       'x022_end': 0x06070000 + len(x022), 'frames': sorted([a, o, f] for a, (o, f) in t.items()), 'scenes': {}}
sp_ = os.path.join(HERE, 'objects_survey.json')
survey = {r['file']: r for r in json.load(open(sp_))} if os.path.exists(sp_) else {}   # survey_objects.py
for fn, addr, c in b.SCENE_WIDEN:
    if not fn.startswith('X1BTL'): continue
    s = Scene(fn); f = s.func_of(addr)
    nxt = min([g for g in s.funcs if f is not None and g > f] + [s.end])
    if f is None or addr - f > 0x400:          # not found: bounds from the surrounding rts
        k = s.at[addr]
        while s.ins[k][1] != 'rts': k -= 1
        k += 2
        while not ('@-r15' in s.ins[k][2]): k += 1
        f = s.ins[k][0]
        k = s.at[addr]
        while not (s.ins[k][1] == 'rts' and s.ins[k - 1][2] == '@r15+,pr' or s.ins[k][1] == 'rts' and 'pr' in s.ins[k - 4][2]): k += 1
        nxt = s.ins[k + 2][0]
    d = s.data
    fp = [struct.unpack('>I', d[o:o + 4])[0] for o in (8, 0xC, 0x18, 0x180)]
    e = out['scenes'].setdefault(fn, {'fingerprint': fp, 'char_ranges': []})
    e['char_ranges'].append([f, nxt])
    for r in survey.get(fn, {}).get('refs', []):
        assert not (f <= int(r['site'], 16) < nxt), (fn, r)
json.dump(out, open(os.path.join(ROOT, 'patches', 'sf3x', 'objroute.json'), 'w'), indent=1)
print(len(out['frames']), 'frames;', {k: [[hex(a), hex(z)] for a, z in v['char_ranges']] for k, v in out['scenes'].items()})
