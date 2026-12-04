"""(3 Dec 2026) tools/builder/growth_randomizer.py: totals kept, the caps (7 per stat per level, 15 per promotion stat), the same result
for the same seed (and the module copies), seed 0 and the switch off identical, the catalog's switches; on the local disc files
(skipped without them) the S3 class rows of X033, X031 and X046."""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, "..", "data")); sys.path.insert(0, os.path.join(HERE, ".."))
import growth_randomizer as g, catalog


def synth():
    """a small made-up table in S3's layout: characters 0-3, a tier 0, 1 and 2 row each (classes 0/1, 32/33, 72/73); a caster (MP) and
    non-casters; an end mark"""
    rows = bytearray()
    for ch in range(4):
        for cls, t in ((ch % 2, 0), (32 + ch % 2, 1), (72 + ch % 2, 2)):
            r = bytearray(g.ROW)
            r[0], r[1] = ch, cls
            lv = g.P_LEVELS if t else g.U_LEVELS
            for s in range(5):
                if s == 1 and ch % 2: continue                         # odd characters: no MP
                base = 8 + 3 * s + ch
                for k in range(7):
                    r[3 + 8 * s + k] = base + (lv[k] - 1) * (1 + (s + ch) % 3) // 6 if t else base + (lv[k] - 1) * (1 + (s + ch) % 3) // 4
                if t: r[2 + 8 * s] = (3 + s + ch) if not (s == 1 and ch % 2) else 0
            rows += r
    return bytearray(b'\x00' * 16) + rows + b'\xff' * 8, 16


def gains(d, p, s, tag='S3'):
    """a stat's six segments' rises (a fall counts 0)"""
    c = [d[p + 3 + 8 * s + k] for k in range(7)]
    return [max(0, c[k + 1] - c[k]) for k in range(6)]


def checks(d0, at, label, tag='S3'):
    offs = g.row_offsets(d0, at)
    assert offs, label
    for method, scope in ((g.BUDGET, g.BRACKET), (g.SHUFFLE, g.BRACKET), (g.SHUFFLE, g.TIER)):
        lab = f'{label} method {method} scope {scope}'
        d = bytearray(d0)
        assert g.randomize(d, at, 0, method, tag=tag, scope=scope) is not None and d == d0, 'seed 0 changes nothing'
        d = bytearray(d0); rep = g.randomize(d, at, 777, method, tag=tag, scope=scope)
        d2 = bytearray(d0); g.randomize(d2, at, 777, method, tag=tag, scope=scope)
        assert d == d2, 'same seed, same result'
        d3 = bytearray(d0); g.randomize(d3, at, 778, method, tag=tag, scope=scope)
        assert d3 != d, 'another seed differs'
        assert len(d) == len(d0) and d[:at] == d0[:at] and d[at + g.ROW * len(offs):] == d0[at + g.ROW * len(offs):], 'only the class rows change'
        for p in offs:                                                 # nothing but curves 2-7 and the promotion bytes of a row
            for i in range(g.ROW):
                if d[p + i] != d0[p + i]:
                    assert any(i == 2 + 8 * s or 4 + 8 * s <= i <= 9 + 8 * s for s in range(5)), (lab, p, i)
        old, new = {}, {}
        mp_old, mp_new = {}, {}
        for p in offs:
            key = g.tier(d[p + 1], tag)
            lv = g.P_LEVELS if key else g.U_LEVELS
            for s in range(5):
                cs = [d[p + 3 + 8 * s + k] for k in range(7)]
                assert all(cs[k + 1] >= cs[k] for k in range(6)), (lab, 'non-decreasing curve', p)
                for k in range(6):                                     # the cap per level
                    assert cs[k + 1] - cs[k] <= g.LEVEL_CAP * (lv[k + 1] - lv[k]) or cs[k + 1] - cs[k] == gains(d0, p, s)[k], (lab, 'level cap')
                assert d[p + 3 + 8 * s] == d0[p + 3 + 8 * s], 'curve value 1 (the joining stat) stays'
                if not any(d0[p + 3 + 8 * s:p + 10 + 8 * s]): assert not any(d[p + 3 + 8 * s:p + 10 + 8 * s]), 'no MP for a non-caster'
                g0, g1 = gains(d0, p, s), gains(d, p, s)
                # GR2: the final bracket of the tier keeps its own growth (unless the curve hit 255)
                assert g1[5] == g0[5] or d[p + 9 + 8 * s] == 255, (lab, 'final bracket untouched', p, s, g0, g1)
                for k in range(5):
                    old.setdefault((key, s), 0); new.setdefault((key, s), 0)
                    old[(key, s)] += g0[k]; new[(key, s)] += g1[k]
            b0 = [d0[p + 2 + 8 * s] for s in range(5)]; b1 = [d[p + 2 + 8 * s] for s in range(5)]
            assert sum(b0) - b0[1] == sum(b1) - b1[1] and max(b1) <= g.PROMO_CAP, (lab, 'promotion bonuses', b0, b1)
            assert b1[1] == 0 or any(d[p + 3 + 8:p + 10 + 8]), 'GR6: MP promotion bonus only on a row that has MP'
            mp_old[key] = mp_old.get(key, 0) + b0[1]; mp_new[key] = mp_new.get(key, 0) + b1[1]
            if method == g.BUDGET:                                     # GR1 B: hp + attack + defence + agility pooled; MP its own total
                for who, st in (('pool', (0, 2, 3, 4)), ('mp', (1,))):
                    t0 = sum(sum(gains(d0, p, s)[:5]) for s in st); t1 = sum(sum(gains(d, p, s)[:5]) for s in st)
                    assert t0 == t1, (lab, who, 'budget: the pool / MP total kept', t0, t1, rep)
        for key in mp_old:                                             # GR6 B: the tier's MP bonuses are one total, dealt again
            assert key == 0 and mp_old[key] == mp_new[key] or 0 <= mp_old[key] - mp_new[key] <= rep['cut'], (lab, 'MP promotion total per tier', mp_old, mp_new, rep)
        if method == g.SHUFFLE:
            # (kept per tier and stat in the first five brackets; a value past 255 is cut (clipped), and over the cap counted in 'cut')
            lost = sum(old.values()) - sum(new.values())
            assert 0 <= lost <= rep['clipped'] + rep['cut'], (lab, 'shuffle: totals kept', old, new, rep)
        else:
            assert rep['cut'] == 0 and rep['clipped'] == 0, rep
    return rep


d, at = synth()
checks(d, at, 'synthetic')
# the caps bite when set low: a budget under cap 1 is cut, and counted
small = bytearray(d)
rep = g.randomize(small, at, 5, g.BUDGET, level_cap=1, promo_cap=2)
assert rep['cut'] > 0 and max(small[p + 2 + 8 * s] for p in g.row_offsets(small, at) for s in (0, 2, 3, 4)) <= 2
def blocks(x, offs, t):
    """per row of tier t: the hp / attack / defence / agility rises of brackets 1-5 as one tuple"""
    return {p: tuple(tuple(gains(x, p, s)[:5]) for s in (0, 2, 3, 4)) for p in offs if g.tier(x[p + 1]) == t}


def scope_check(x0, at, label):
    """GR3: TIER scope swaps whole curves (every row's five brackets are some row's of the tier); BRACKET scope swaps each bracket on
    its own (every bracket is some row's of the tier, and some row's five brackets match no row's whole curve)"""
    offs = g.row_offsets(x0, at)
    xt, xb = bytearray(x0), bytearray(x0)
    g.randomize(xt, at, 31, g.SHUFFLE, scope=g.TIER); g.randomize(xb, at, 31, g.SHUFFLE, scope=g.BRACKET)
    mixed = 0
    for t in (0, 1, 2):
        b0 = blocks(x0, offs, t)
        if len(b0) < 3: continue
        whole = set(b0.values())
        for p, v in blocks(xt, offs, t).items():
            assert v in whole or any(xt[p + 9 + 8 * s] == 255 for s in range(5)), (label, 'tier scope: a whole curve of the tier', p)
        for k in range(5):
            single = {tuple(st[k] for st in v) for v in b0.values()}
            for p in b0:
                got = tuple(gains(xb, p, s)[k] for s in (0, 2, 3, 4))
                assert got in single or any(xb[p + 9 + 8 * s] == 255 for s in range(5)), (label, 'bracket scope: a bracket of the tier', p, k)
        mixed += sum(1 for v in blocks(xb, offs, t).values() if v not in whole)
    assert mixed, (label, 'bracket scope mixes brackets of different donors')
    return mixed


# a table that is no class table is refused; another module is not ours
assert g.randomize(bytearray(1000), 0, 5) is None and g.apply_to_module('X002.BIN', bytearray(10), 5) is None
# the draw is the same on every copy of the table (the three modules hold the same rows)
a, b = bytearray(d), bytearray(b'\x00' * 40) + d[at:]
g.randomize(a, at, 99); g.randomize(b, 40, 99)
assert a[at:] == b[40:]

# the catalog: seed + method + caps -> GROWTH_* switches; seed off (none) = no switch
cat = catalog.load() if hasattr(catalog, 'load') else None
if cat is not None:
    m = cat.items['growth-randomizer']
    assert catalog.item_switches(m, {'seed': 77}) == ['GROWTH_RANDOMIZER=77', 'GROWTH_METHOD=1', 'GROWTH_SCOPE=1', 'GROWTH_LEVEL_CAP=7', 'GROWTH_PROMO_CAP=15'], catalog.item_switches(m, {'seed': 77})
    assert catalog.item_switches(m, {'seed': 77, 'method': 'shuffle', 'shuffle_scope': 'tier', 'level_cap': '5', 'promo_cap': '20'}) == \
        ['GROWTH_RANDOMIZER=77', 'GROWTH_METHOD=2', 'GROWTH_SCOPE=2', 'GROWTH_LEVEL_CAP=5', 'GROWTH_PROMO_CAP=20']
    raw = json.load(open(os.path.join(HERE, 'catalog', 'packages', 'randomizers', 'growth-randomizer.json'), encoding='utf-8'))
    bad = [e for e in catalog.check_manifest(raw) if not e.startswith('! name')]
    assert not bad, bad
    # the pass (hybrid.py) reads the same switches
    sys.path.insert(0, os.path.join(HERE, '..', 'decomp'))
    import hybrid
    opts = hybrid.options(None, ['GROWTH_RANDOMIZER=77', 'GROWTH_METHOD=2', 'GROWTH_SCOPE=2', 'GROWTH_LEVEL_CAP=5', 'GROWTH_PROMO_CAP=20'])
    assert hybrid.growth_args(opts) == (77, 2, 5, 20, 2) and hybrid.growth_args([]) == (0, 1, 7, 15, 1), hybrid.growth_args(opts)
print('synthetic table: seed 0 identical, same seed same result, pooled totals kept, MP out of the pool, final brackets untouched, caps 7 / 15 held, no MP for a non-caster (budget, shuffle by bracket, shuffle by tier)')
print('synthetic table: shuffle scope: tier = whole curves swapped, bracket = each bracket on its own;', scope_check(d, at, 'synthetic'), 'rows mixed')

# the local disc files: S3's and the PD's class rows in X033, X031, X046
W = os.path.normpath(os.path.join(HERE, '..', '..', '..', '..', 'Work'))
W = os.environ['SF3_WORK'] if os.environ.get('SF3_WORK') else W
if os.path.exists(os.path.join(W, 'S3', 'X033.BIN')):
    rd = lambda t, n: open(os.path.join(W, t, n + '.BIN'), 'rb').read()
    base = None
    for name, at in g.MODULES.items():
        x = rd('S3', name[:-4])
        offs = g.row_offsets(x, at)
        assert len(offs) == 142, (name, len(offs))
        rows = b''.join(x[p:p + g.ROW] for p in offs)
        assert base is None or rows == base, name + ' differs from X033 on the disc'
        base = rows
        rep = checks(bytearray(x), at, 'S3 ' + name)
    print('S3: X033, X031, X046 hold the same 142 class rows; both methods keep totals and caps (budget: cut 0, clipped 0)')
    results = []
    for name, at in g.MODULES.items():
        x = bytearray(rd('S3', name[:-4]))
        g.apply_to_module(name, x, 4242, g.SHUFFLE)
        results.append(bytes(x[at:at + 142 * g.ROW]))
    assert len(set(results)) == 1, 'the three copies disagree after the pass'
    print('S3: the pass gives the three copies identical rows')
    print('S3: shuffle scope on the real rows: tier = whole curves, bracket = each bracket on its own;', scope_check(bytearray(rd('S3', 'X033')), 0x1030, 'S3 X033'), 'rows mixed')
    pd = rd('PD', 'X033')
    pdat = 0x1204                                                       # the PD's own layout (its bank's tables are S3's offsets)
    n = len(g.row_offsets(pd, pdat))
    assert n == 143, n
    checks(bytearray(pd), pdat, 'PD X033 (own layout)')
    print('PD: the 143 class rows of its X033: both methods keep totals and caps')

    # (grz2) S1's and S2's own discs: the same rows at their own places, every proof of checks() on each module's copy; the three copies agree
    for tag, nrows in (('S1', 32), ('S2', 65)):
        res = []
        for name, at in g.SCENARIO_MODULES[tag].items():
            x = rd(tag, name[:-4])
            assert len(g.row_offsets(x, at)) == nrows, (tag, name)
            checks(bytearray(x), at, f'{tag} {name}', tag)
            y = bytearray(x); r = g.apply_to_module(name, y, 4242, g.SHUFFLE, tag=tag)
            assert r and r['curves'], (tag, name)
            res.append(bytes(y[at:at + nrows * g.ROW]))
        assert len(set(res)) == 1, tag + ': the three copies disagree after the pass'
        print(f'{tag}: {nrows} class rows in X033, X031, X046: both methods keep totals and caps, seed 0 identical, same seed same bytes; the three copies agree')
    # the Definitive's S1 / S2 banks and the Standalones run S3's rows: the pass on S3's X033 is the pass of every scenario of that image
    assert [r for r in (g.tier(c, 'S1') for c in range(0, 52))] == [g.tier(c) for c in range(0, 52)], 'S1/S2 rule = S3 rule for classes 0-51'
    print('S1/S2 tier rule gives the same tiers as S3 for every class id that exists on their discs (0-51)')
