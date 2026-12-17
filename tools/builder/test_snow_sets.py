"""The snow ground (16 Dec 2026, SNW1-SNW9): python -I tools/builder/test_snow_sets.py (prints OK)

  - made-up textures (no disc): SNW9, a grass texture's role gives it no snow at all and the grass part of a path texture keeps
    its colours; every drawn texel stays drawn (bit 15) and see-through texels stay as they were; the same seed gives the same
    texture; the plane: grass colours and entry 0 kept, earth colours partly snow
  - the noise is numpy's default_rng(seed).uniform (snow4's), checked on known values
  - the set file round trip (write_set / read_set)
  - the data files: every map of the list has a known category, every hand role is one of the roles
  - with the discs (skipped without them): the snow colour measured on the Scenario 3 disc; S1 BTL06 and RINO: grass left as
    it is, the snow twin made through the map writer has the set's textures and the same size limits as the original; one map
    each of S2, S3 and the Premium Disc's list makes its set; BTL06 in the port's form (chunk 1 -> 20) gives the twin in that form
  - the port's chunk directory undone and done again (port_models_undo / port_models_redo; made-up directories)"""
import os, sys, tempfile, shutil, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import snow_sets as S
SG = S.SG

# scratch files (the maps' files are read out there): SF3_TEST_TMP, else the project's D: scratch when it is there
SCR = os.environ.get('SF3_TEST_TMP') or next((d for d in (r'D:\SF3Sync\tmp',) if os.path.isdir(d)), None)
ramp = [(min(255, L - 4.0), min(255, L + 0.0), min(255, L + 6.0)) for L in range(256)]   # a made-up blue-white ramp


def tex(w, h, f):
    """a made-up texture: f(x, y) -> (r, g, b) in 5-bit levels or None (see-through)"""
    words = []
    for y in range(h):
        for x in range(w):
            c = f(x, y)
            words.append(0 if c is None else 0x8000 | c[2] << 10 | c[1] << 5 | c[0])
    return SG.Tex(w, h, words)


grass = tex(16, 16, lambda x, y: (6 + (x * y) % 3, 16 + (x + y) % 4, 4))
path = tex(16, 16, lambda x, y: (6, 17, 4) if x < 4 or x > 11 else (17 + (x + y) % 3, 13, 8))
holey = tex(16, 16, lambda x, y: None if (x + y) % 5 == 0 else (17 + (x + y) % 3, 14, 9))
ref = {'green': 120.0, 'road': 115.0, 'earth': 115.0}

# ---- SNW9: grass gets no snow
w, info = SG.convert(grass, 'grass', ref, ramp, 7, 0.0, False, grass=False)
assert w == grass.words, 'a grass texture under SNW9 keeps every texel'
w, info = SG.convert(path, 'road', ref, ramp, 7, 0.0, False, grass=False)
for i in range(16 * 16):
    x = i % 16
    if x < 3 or x > 12: assert w[i] == path.words[i], f'the grass edge of a path texture keeps its colour (texel {i})'
assert w != path.words, 'the path itself changes'
w2, _ = SG.convert(path, 'road', ref, ramp, 7, 0.0, False, grass=False)
assert w2 == w, 'the same seed gives the same texture'
wg, _ = SG.convert(grass, 'grass', ref, ramp, 7, 0.0, False, grass=True)
assert wg != grass.words, "grass=True (snow4's look) does snow the grass"
# ---- drawn texels stay drawn, see-through stays see-through, 15-bit colours
for role in ('road', 'hill', 'rock', 'sand', 'paving'):
    w, _ = SG.convert(holey, role, ref, ramp, 3, 0.5, role == 'road', grass=False)
    for a, b in zip(holey.words, w):
        assert bool(a & 0x8000) == bool(b & 0x8000), role
        if not a & 0x8000: assert a == b, role
for words in (SG.roof(holey, ramp), SG.dust_all(holey, ramp), SG.roof(holey, ramp, SG.eave_keep(16, 16, 2))):
    for a, b in zip(holey.words, words):
        assert bool(a & 0x8000) == bool(b & 0x8000) and (a & 0x8000 or a == b)
# ---- the plane's palette: grass colours and entry 0 kept, earth partly snow
pal = [(0, 0, 0), (49, 123, 41), (57, 140, 49), (140, 115, 74), (148, 123, 82), (90, 123, 165)]
cnt = [0, 30, 30, 20, 20, 10]
out, share, pinfo = SG.palette([tuple(float(v) for v in c) for c in pal], [float(c) for c in cnt], ref, ramp, grass=False)
assert share[1] == share[2] == 0 and share[5] == 0, 'grass and water colours keep theirs'
assert 0 < share[3] < 1 and 0 < share[4] < 1, 'earth colours partly snow'
# ---- numpy's default_rng(seed).uniform(0, 1): known values (numpy 2.4, PCG64 is stream-stable)
r = SG.Rng(12345).uniform(0, 1, 3)
assert [round(v, 12) for v in r] == [0.227336022467, 0.31675833971, 0.797365457333], r
r = SG.Rng(0).uniform(-1, 1, 2)
assert [round(v, 12) for v in r] == [0.273923374643, -0.460426572472], r
# ---- the set file
tmp = tempfile.mkdtemp(prefix='snowtest', dir=SCR)
try:
    st = dict(textures={(6, 3): path.words, (21, 9): grass.words}, frames={4: holey.words}, plane=[tuple(SG.E5[i % 32] for _ in range(3)) for i in range(256)],
              freeze={0, 3, 9, 255})
    p = os.path.join(tmp, 'X.snw')
    S.write_set(p, st)
    back = S.read_set(p)
    assert back['textures'] == st['textures'] and back['frames'] == st['frames'] and back['plane'] == st['plane']
    assert back['freeze'] == st['freeze']
    # the twin's Snow Freeze list (SN2 A): directory entry 31, the header area's last 32 bytes (17 Dec 2026: no longer the file's end,
    # which X006's buffers overwrite); the file keeps its length
    fake = bytearray(0x2100 + 8)
    struct.pack_into('>II', fake, 0x2000, SG.BASE + 0x2100, 6)
    tw = SG.with_freeze(bytes(fake), {3, 200})
    assert len(tw) == 0x2108 and SG.freeze_of(tw) == {3, 200} and SG.with_freeze(bytes(fake), ()) == bytes(fake)
    assert struct.unpack_from('>II', tw, 0x2000 + 8 * SG.FREEZE_CHUNK) == (SG.BASE + 0x1FE0, 32) and SG.FREEZE_AT == 0x1FE0
    assert tw[0x1FE0] == 1 << 3 and tw[0x1FE0 + 25] == 1 << 0
    assert SG.without_freeze(tw) == bytes(fake)
    fake[0x1FF0] = 1                                   # a map whose header area holds something there: refused
    try: SG.with_freeze(bytes(fake), {3}); raise AssertionError('with_freeze over header bytes')
    except ValueError: pass
finally:
    shutil.rmtree(tmp, ignore_errors=True)
# ---- the data files
ml = SG.map_list()
assert {r['category'] for r in ml.values()} <= {'tiles', 'models', 'kept', 'indoor', 'void', 'volcano'}
assert ml[('S1', 'MGMA01')]['category'] == 'volcano' and ml[('S2', 'MGMA02')]['category'] == 'volcano', 'SNW6 A: no snow on the volcano maps'
for r in ml.values():
    assert (r['plane'] != '') == (r['category'] in ('tiles', 'models')), r
hd = SG.hand_data()
for d, maps in hd['tiles'].items():
    for m, texs in maps.items():
        for k, v in texs.items(): assert v['role'] in SG.ROLES, (d, m, k, v)
for d, maps in hd['models'].items():
    for m, texs in maps.items():
        for k, v in texs.items(): assert v['cls'] in ('ground', 'foliage', 'roof', 'wall', 'other', 'cloth'), (d, m, k, v)

# ---- with the discs
try:
    discs = {t: S.common.Disc(t) for t in SG.TAGS}
except (OSError, KeyError):
    discs = {}
if len(discs) == 4:
    tmp = tempfile.mkdtemp(prefix='snowtest', dir=SCR)
    try:
        ramp = SG.make_ramp(discs['S3'], tmp)
        assert len(ramp) == 256 and all(b >= r for r, g, b in ramp[150:]), 'Scenario 3 snow: blue at least red'
        for tag, m in (('S1', 'BTL06'), ('S1', 'RINO')):
            row = ml[(tag, m)]
            st = SG.make_set(discs[tag], row, ramp, tmp)
            left = [r for r in st['rows'] if 'grass (SNW9)' in r['did']]
            assert st['textures'] and (left if m == 'BTL06' else st['plane']), m      # (RINO's grass is its ground plane's)
            if m == 'BTL06':                                  # SN1 A (the default): only mostly-green textures left; None: all of grass
                st0 = SG.make_set(discs[tag], row, ramp, tmp, grass_min=None)
                left0 = [r for r in st0['rows'] if 'grass (SNW9)' in r['did']]
                assert len(left) < len(left0) and all(r['green'] >= SG.GRASS_MIN for r in left), (len(left), len(left0))
                for r in st0['rows']:
                    if r['role'] == 'grass' and r['source'] == 'tile': assert 'grass (SNW9)' in r['did'], (m, r)
                # SN2 A: the Snow Freeze list is the tile textures at least half snow
                fz = {int(r['texture']) for r in st['rows'] if r['source'] == 'tile' and r['did'] == 'snow' and r['cover'] >= SG.FREEZE_COVER}
                assert fz and st['freeze'] == fz, (sorted(fz), sorted(st['freeze']))
            for r in st['rows']:
                if r['role'] == 'grass' and r['source'] == 'tile' and 'grass (SNW9)' not in r['did']:
                    assert r['did'] in ('snow', 'unchanged by the rules') or r['did'].startswith('kept'), (m, r)
            b = discs[tag].read(m + '.MPD')
            t = SG.twin(tag, m + '.MPD', b, st, tmp)
            z = SG.sizes(b, t)
            assert z['fits'], (m, z)
            assert SG.freeze_of(t) == st['freeze'] and not SG.freeze_of(b), m     # the twin's list (directory entry 31), none on the disc's
            if m == 'BTL06':     # (17 Dec 2026) the port's form of the map (tools/port/mpd.py model_chunk: chunk 20 = chunk 1, chunk 1 size 0):
                a1, s1 = struct.unpack_from('>II', b, 0x2008)     # its twin is the disc twin in the port's form
                pb = bytearray(b); struct.pack_into('>II', pb, 0x2000 + 8 * 20, a1, s1); struct.pack_into('>II', pb, 0x2008, a1, 0)
                tp = SG.twin(tag, m + '.MPD', bytes(pb), st, tmp)
                assert tp == SG.with_freeze(SG.port_models_redo(SG.without_freeze(t), 1), st['freeze']), m
            # the twin read back holds the set's textures
            mf = SG.MapFiles(tag, m + '.MPD', SG.without_freeze(t), tmp)
            try:
                files = mf.tex_files()
                for (c, k), w in st['textures'].items():
                    assert SG.png_read(os.path.join(mf.dir, 'textures', files[(c, k)]))[2] == w, (m, c, k)
            finally:
                mf.remove()
        for tag, m in (('S2', 'BTL42'), ('S3', 'IWAOKA'), ('PD', 'HNSNOP')):
            if (tag, m) in ml and ml[(tag, m)]['category'] in ('tiles', 'models'):
                SG.make_set(discs[tag], ml[(tag, m)], ramp, tmp)
        print('with the discs: the snow colour, S1 BTL06 and RINO sets and twins, one map each of S2, S3, PD')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
else:
    print('(no discs: the disc checks skipped)')

# (17 Dec 2026) the port's chunk directory of S1's streaming maps (tools/port/mpd.py model_chunk) undone for the map reader and done again
def _dir(ents):
    d = bytearray(0x2100 + 0x100)
    for k, (a, n) in ents.items(): struct.pack_into('>II', d, 0x2000 + 8 * k, a, n)
    return d
orig = {k: (0x292100 + (0x40 if k > 1 else 0), 0x40 if k in (1, 2) else 0) for k in range(20)}
port = dict(orig); port[20] = orig[1]; port[1] = (orig[1][0], 0)             # chunk 1 -> 20
u, k = SG.port_models_undo('S1', bytes(_dir(port)))
assert k == 1 and u == bytes(_dir(orig)) and SG.port_models_redo(u, 1) == bytes(_dir(port)), 'chunk 1 -> 20'
port19 = dict(orig); port19[19] = (0x292180, 0x40); port19[20] = port19[19]  # chunk 19 -> 20 (flag 0x80)
u, k = SG.port_models_undo('S1', bytes(_dir(port19)))
assert k == 19 and SG.port_models_redo(u, 19) == bytes(_dir(port19)), 'chunk 19 -> 20'
assert SG.port_models_undo('S2', bytes(_dir(port)))[1] is None and SG.port_models_undo('S1', bytes(_dir(orig)))[1] is None
try:
    SG.port_models_redo(bytes(_dir(port)), 1); raise AssertionError('redo over a chunk 20 already there')
except ValueError:
    pass
print('OK')
