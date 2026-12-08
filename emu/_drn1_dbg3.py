"""drn1: bisect: orig X013 with ONE decomp function's slot spliced in, Drain level 2. usage: ROOT"""
import sys, os, re
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'tools', 'decomp'))
os.environ['XS5_OUT'] = sys.argv[1]
import ext_spells_behaviour_test as T
rig = T.Rig(); rec = T.rec_of(rig)
rows = T.Rows([dict(rec=16)], rec)
pl = T.units_plant()
R = rig.R
B = T.MODS['X013']
orig, new = rig.orig['X013'], rig.on['X013']
src = open(os.path.join(HERE, '..', 'decomp', 's3', 'x013.c'), encoding='utf-8').read()
starts = sorted({int(x, 16) for x in re.findall(r'ORIG\((0x[0-9A-Fa-f]+)\)', src)} | {int(x, 16) for x in re.findall(r'ENTRY\((0x[0-9A-Fa-f]+)\)', src)})
starts = [s for s in starts if B <= s < B + len(orig)]
print(len(starts), 'functions')

def go(data, extra):
    rig.setup(rows, 0, [T.action(16, 2, [31, 6])] + pl)
    R.base = B; R.end = B + len(data); R.extra = extra; R.loads = []
    return R.run(data, T.X013_ACTION, (3, T.CA))

base = go(orig, [])
print('base', base[0], len(base[1][0]))
bad = []
for i, s in enumerate(starts):
    e = starts[i + 1] if i + 1 < len(starts) else B + len(orig)
    a, b = s - B, e - B
    if orig[a:b] == new[a:b]: continue
    d = bytearray(orig); d[a:b] = new[a:b]
    r = go(bytes(d), rig.ovl['X013'])
    ok = T.rig_same(base, r, True)
    if not ok:
        print('DIFF at', hex(s), r[0], len(r[1][0])); bad.append(s)
print('bad', [hex(x) for x in bad])
