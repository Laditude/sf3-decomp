"""Test of tools/data/spells_block.py (Extended Spells phase 3): the repo's CSV builds, the block round-trips (every value read back from
the bytes as registry_spells.h reads it), the waiting ids stay empty, the problems are refused. No disc is read (the PD rows come from a
planted merged table: SYNTHETIC, our own numbers).   python -I tools/data/test_spells_block.py"""
import os, sys, csv, copy, struct, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import spells_block as sb


def planted_merged(d):
    cols = ['sf3sync_id', 'name', 'target', 'kind', 'element', 'formula'] + [f'L{l}_{c}' for l in range(1, 5) for c in ('range_max', 'range_min', 'area', 'mp', 'power')]
    with open(os.path.join(d, 'spells.csv'), 'w', encoding='utf-8', newline='') as f:
        w = csv.DictWriter(f, cols); w.writeheader()
        for sid, nm in ((0x4A, 'Planted A'), (0x4B, 'Planted B'), (0x4C, 'Planted C')):
            r = {c: str(sid % 7 + 1) for c in cols}; r['sf3sync_id'] = hex(sid); r['name'] = nm
            w.writerow(r)


def read_back(d, i):
    """the block as registry_spells.h reads it: (record, extra row) of id i"""
    n = struct.unpack_from('>H', d, sb.OFS_COUNT)[0]
    k = i - sb.FIRST
    assert d[:4] == sb.MAGIC and 0 <= k < n, (i, n)
    return d[sb.OFS_RECS + 20 * k:sb.OFS_RECS + 20 * k + 20], d[sb.OFS_EXTRA + 8 * k:sb.OFS_EXTRA + 8 * k + 8]


def main():
    rows = sb.read_csv()
    data, texts, bad, warn, s = sb.build(rows)
    assert not bad, bad
    assert len(data) % sb.SECTOR == 0 and len(data) <= sb.BLOCK_MAX and s['built'] == 31 and len(s['waiting']) == 5, s
    assert s['top'] == 112 and s['rows'] == 39
    by = {int(r['id']): r for r in rows}
    for i, r in by.items():
        if r['status'] != 'complete':
            rec, x = read_back(data, i)
            assert rec == sb.EMPTY_REC and x == bytes(8), i          # a kept id is an empty row
            continue
        rec, x = read_back(data, i)
        assert rec[:4] == bytes(int(r[c]) for c in ('target', 'kind', 'element', 'formula')), i
        for lv in range(4):
            d, a, mp, p = rec[4 + 4 * lv:8 + 4 * lv]
            assert (d >> 4) * 10 + (d & 15) == int(r[f'L{lv + 1}_distance']), (i, lv)
            assert mp == int(r[f'L{lv + 1}_cost']) and p == int(r[f'L{lv + 1}_damage']), (i, lv)
            assert a == (int(r[f'L{lv + 1}_targets']) or 1), (i, lv)
        assert x[0] == int(r['behaves_as'] or 0) and x[1] == int(r['anim_spell'])
        lv = [int(v) for v in r['anim_levels'].split('/')]
        assert [((x[2] >> 2 * k) & 3) + 1 for k in range(4)] == lv, i
        assert texts[i] == (r['name'], r['description'])
    assert read_back(data, 93)[1][3] >> 1 == 2                          # Bubonic Rot: strong poison in the flags
    assert list(read_back(data, 94)[1][4:]) == [1, 1, 2, 2] and read_back(data, 94)[1][3] == 0   # Toxic Spray: per level
    # the PD's rows 74-76 from a planted merged table
    with tempfile.TemporaryDirectory() as t:
        planted_merged(t)
        d2, tx2, bad2, _, s2 = sb.build(rows, t)
        assert not bad2 and s2['pd_rows'] == 3 and tx2[74][0] == 'Planted A', bad2
        r74 = read_back(d2, 74)
        assert r74[0][:4] == bytes([4 % 7 + 1 if False else (0x4A % 7 + 1)] * 4)[:4] and r74[1][:2] == bytes([34, 74]), r74
        assert read_back(d2, 76)[1][3] == 4 and read_back(d2, 75)[1][2] == 0b11100100
        assert d2[sb.OFS_RECS + 20 * 3:sb.OFS_RECS + 20 * 4] == read_back(d2, 77)[0] == sb.EMPTY_REC     # 77 waits
    # problems
    def worse(**kw):
        rs = copy.deepcopy(rows)
        r = next(x for x in rs if x['id'] == '99'); r.update(kw)
        return sb.build(rs)[2]
    assert worse(L1_distance='41'), 'reach 4'
    assert worse(L2_distance='13'), 'nearest past the reach'
    assert worse(L1_targets='5') and worse(L1_targets='0')
    assert worse(L3_damage='300') and worse(element='9') and worse(kind='7')
    assert worse(behaves_as='17'), 'kind 0 against a heal'
    assert worse(anim_levels='1/2/3'), 'three levels'
    assert worse(after_hit='burning')
    assert worse(name='Café')
    rs = copy.deepcopy(rows); rs.append(dict(rs[0])); assert sb.build(rs)[2], 'a twice'
    rs = copy.deepcopy(rows); rs[0]['id'] = '70'; assert sb.build(rs)[2], 'id 70'
    assert sb.build(rows, None, None, {8: 1})[2], 'an animation level the spell lacks'     # Spider Thread borrows Slow's level 2
    print('PASS: spells_block: 31 rows built, 5 ids kept, round trip, 14 refusals')


if __name__ == '__main__':
    main()
