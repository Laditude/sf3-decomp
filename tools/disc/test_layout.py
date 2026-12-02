"""Tests for tools/disc/layout.py and build_disc.build(layout=): python -I tools/disc/test_layout.py (no disc needed).

A small Mode 1 image is made, files are added and replaced with layout on, and the test checks that every file reads back
byte for byte, every sector's EDC/ECC is valid, no record's size or place in the directory changed, that a grown file of
the base stays between its neighbours, and that the same input gives the same bytes twice.
"""
import re, os, sys, struct, hashlib, tempfile, random
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', '..', 'patches', 'sf3x'))
import build_disc as B, layout as L
from iso_patch import build_sector


def make_base(d, names_sizes, pre=20):
    """a Track 1 with a PVD at 16, the root directory at 20 (2 sectors), the files after; Track 2 empty; -> cue path"""
    rnd = random.Random(7)
    secs = {}
    pos = 24 + pre
    recs = [B.make_record(bytes(34), '\0', 20, 4096), B.make_record(bytes(34), '\1', 20, 4096)]
    tmpl = None
    data = {}
    for n, sz in names_sizes:
        data[n] = bytes(rnd.getrandbits(8) for _ in range(sz))
    dir_secs = []
    entries = []
    for n, sz in names_sizes:
        entries.append((n, pos, sz)); pos += (sz + 2047) // 2048
    t = bytearray(bytes(34)); t[0] = 34
    root = bytearray(34); root[0] = 34; root[25] = 2; root[32] = 1
    root = B.set_extent_size(bytes(root), 20, 4096)
    drecs = [B.set_extent_size(bytes(root), 20, 4096), B.set_extent_size(bytes(root), 20, 4096)]
    for n, e, sz in entries:
        drecs.append(B.make_record(bytes(34), B.iso_name(n) + ';1', e, sz))
    # make_record wants an ISO name with ';1' appended by the caller (build_disc does the same: iso_name + ';1')
    dsecs = B.pack_dir(drecs)
    raw = bytearray()
    total = pos
    for lba in range(total):
        payload = b''
        if lba == 16:
            pvd = bytearray(2048); pvd[0] = 1; pvd[1:6] = b'CD001'
            pvd[156:190] = B.set_extent_size(bytes(root), 20, 2048 * len(dsecs))[:34]
            pvd[80:88] = struct.pack('<I', total) + struct.pack('>I', total)
            payload = bytes(pvd)
        elif 20 <= lba < 20 + len(dsecs): payload = dsecs[lba - 20]
        else:
            for n, e, sz in entries:
                if e <= lba < e + (sz + 2047) // 2048: payload = data[n][(lba - e) * 2048:(lba - e + 1) * 2048]
        raw += build_sector(lba, payload)
    open(os.path.join(d, 'base (Track 1).bin'), 'wb').write(raw)
    open(os.path.join(d, 'base.cue'), 'w').write('FILE "base (Track 1).bin" BINARY\n  TRACK 01 MODE1/2352\n    INDEX 01 00:00:00\n')
    return os.path.join(d, 'base.cue'), data


def read_back(prefix):
    t1 = B.Track1(prefix + ' (Track 1).bin', os.path.getsize(prefix + ' (Track 1).bin'))
    root = t1.user(16)[156:190]
    recs = B.records(t1, B.rec_extent(root), B.rec_size(root))[2:]
    out = {B.rec_name(r).split(b';')[0].decode(): (B.rec_extent(r), B.rec_size(r), t1.read_file(B.rec_extent(r), B.rec_size(r))) for r in recs}
    return t1, out


def main():
    rnd = random.Random(1)
    blob = lambda n: bytes(rnd.getrandbits(8) for _ in range(n))
    # shift_sector against build_sector
    for a, b in [(10, 20), (1000, 1075), (299999, 300001), (5, 5 + 75 * 60 * 3), (333, 334), (218000, 3)]:
        s = build_sector(a, blob(2048))
        assert L.shift_sector(s, a, b) == build_sector(b, s[16:16 + 2048]), (a, b)
    # roles
    assert L.role_of('_2C047A.CHR', False)[0] == 'S2' and L.role_of('_SS01AB.BIN', False)[0] == 'S1'
    assert L.role_of('_S1X017.BIN', False)[0] == 'pcore' and L.role_of('_FEND01.CPK', False)[0] == 'rest'
    assert L.role_of('X1FNKA01.BIN', True)[0] == 'S3' and L.role_of('X8PC781.BIN', True)[0] == 'tail'
    base_files = [('LOGO.SPR', 5000), ('1ST.BIN', 100000), ('X001.BIN', 3000), ('X049.BIN', 5000), ('X1SCENE.BIN', 9000),
                  ('X5SCENE.BIN', 30000), ('SC1.CHR', 50000), ('SC1.MPD', 40000), ('CBW00.CHP', 60000), ('X8PC001.BIN', 20000)]
    with tempfile.TemporaryDirectory() as d:
        cue, data = make_base(d, base_files)
        grown, add = blob(34000), {'_2S0001.BIN': blob(7000), '_2C0001.CHR': blob(90000), '_S2X017.BIN': blob(5000),
                                   '_SPBK.BIN': blob(2100), '_FOPEN2.CPK': blob(200000), '_2M0001.MPD': blob(30000)}
        for k, v in add.items(): open(os.path.join(d, k), 'wb').write(v)
        open(os.path.join(d, 'g.bin'), 'wb').write(grown)
        outs = []
        for tag in ('a', 'b'):
            B.build(cue, os.path.join(d, tag), {'X5SCENE.BIN': os.path.join(d, 'g.bin')},
                    {k: os.path.join(d, k) for k in add}, repack=False, layout=True)
            outs.append(hashlib.sha1(open(os.path.join(d, tag + ' (Track 1).bin'), 'rb').read()).hexdigest())
        assert outs[0] == outs[1], 'not deterministic'
        t1, got = read_back(os.path.join(d, 'a'))
        for n, v in data.items():
            if n == 'X5SCENE.BIN': assert got[n][2] == grown and got[n][1] == len(grown)
            else: assert got[n][2] == v, n
        for k, v in add.items(): assert got[k][2] == v, k
        for lba in range(t1.nsect()):
            sec = bytes(t1.raw[lba * 2352:(lba + 1) * 2352])
            assert build_sector(lba, sec[16:16 + 2048]) == sec, lba
        # the grown file stays between its neighbours (S3 only order for X1/X5/CHR/MPD; here a scenario is present)
        ext = {n: got[n][0] for n in got}
        assert ext['1ST.BIN'] < ext['X001.BIN'] < ext['_S2X017.BIN'] < ext['X049.BIN'] or ext['_S2X017.BIN'] > ext['X049.BIN']
        assert ext['_S2X017.BIN'] > ext['X049.BIN'], 'the port module after the base module run'
        assert ext['_FOPEN2.CPK'] > ext['_2C0001.CHR'], 'unknown names last'
        print('one scenario: order', sorted(ext, key=ext.get))
        # both scenarios (the all-in-one, ORDER_ALL, 26 Nov 2026): the films first, then the base's files in the base order
        # with nothing between them, then S2's modules, the banks, S1's F files, S2 by type (F K M S T C), S1's modules, S1
        add2 = dict(add, **{'_SS0001.BIN': blob(3000), '_SF0001.DAT': blob(4000), '_SC0001.CHR': blob(9000),
                            '_S1X017.BIN': blob(5000), '_2F0001.DAT': blob(3000), '_BANK1.BIN': blob(1000)})
        for k, v in add2.items(): open(os.path.join(d, k), 'wb').write(v)
        B.build(cue, os.path.join(d, 'e'), {'X5SCENE.BIN': os.path.join(d, 'g.bin')},
                {k: os.path.join(d, k) for k in add2}, repack=False, layout=True)
        t1, got = read_back(os.path.join(d, 'e'))
        for k, v in add2.items(): assert got[k][2] == v, k
        for lba in range(t1.nsect()):
            sec = bytes(t1.raw[lba * 2352:(lba + 1) * 2352])
            assert build_sector(lba, sec[16:16 + 2048]) == sec, lba
        seq = [n for n in sorted(got, key=lambda n: got[n][0])]
        print('two scenarios: order', seq)
        base_after = [n for n, _ in base_files if n != 'LOGO.SPR']
        i = seq.index('1ST.BIN')
        # (29 Nov 2026, load2) the port's modules and banks sit right after the base's last module, then the base goes on in order
        port = ['_BANK1.BIN', '_S1X017.BIN', '_S2X017.BIN']
        k = max(j for j, n in enumerate(base_after) if re.match(r'^X\d{3}\.BIN$', n)) + 1
        assert seq[i:i + k] == base_after[:k], 'the base block keeps its order up to its last module'
        assert seq[i + k:i + k + 4] == port + ['_SPBK.BIN'], seq[i + k:i + k + 5]
        rest = [n for n in seq[i + k:] if n not in port + ['_SPBK.BIN']]
        assert rest[:len(base_after) - k] == base_after[k:], 'then the base order, nothing else inside'
        assert seq[0] == '_FOPEN2.CPK' and seq[1] == 'LOGO.SPR', 'the films, then the files before 1ST.BIN'
        tail = rest[len(base_after) - k:]
        assert tail[0] == '_SF0001.DAT' and tail[1:5] == ['_2F0001.DAT', '_2M0001.MPD', '_2S0001.BIN', '_2C0001.CHR'], tail
        assert tail[5:] == ['_SS0001.BIN', '_SC0001.CHR'], tail
        km = max(j for j, n in enumerate(base_after) if re.match(r'^X\d{3}\.BIN$', n)) + 1
        # (30 Nov 2026, zones) ORDER_ALL_ZONES: the banks after the base's modules, then each scenario as one run: its modules, then its data
        B.build(cue, os.path.join(d, 'z'), {'X5SCENE.BIN': os.path.join(d, 'g.bin')},
                {k: os.path.join(d, k) for k in add2}, repack=False, layout=L.ORDER_ALL_ZONES)
        t1, got = read_back(os.path.join(d, 'z'))
        for nm, v in add2.items(): assert got[nm][2] == v, nm
        for lba in range(t1.nsect()):
            sec = bytes(t1.raw[lba * 2352:(lba + 1) * 2352])
            assert build_sector(lba, sec[16:16 + 2048]) == sec, lba
        seq = [n for n in sorted(got, key=lambda n: got[n][0])]
        print('zones: order', seq)
        i = seq.index('1ST.BIN')
        mods = seq[i + km:i + km + 6]
        assert set(mods[:3]) == {'_BANK1.BIN', '_SPBK.BIN', '_S2X017.BIN'} and '_S1X017.BIN' not in mods, mods
        zs = seq[i + km:]
        s1, s2 = zs.index('_S1X017.BIN'), zs.index('_S2X017.BIN')
        assert zs[s2 + 1:s2 + 5] != [] and s1 > s2, zs
        assert zs.index('_2F0001.DAT') < zs.index('_2M0001.MPD') < zs.index('_2S0001.BIN') < zs.index('_2C0001.CHR') < s1, zs
        assert zs[s1 + 1:s1 + 4] == ['_SS0001.BIN', '_SF0001.DAT', '_SC0001.CHR'], zs      # S2: base layout, data in front; S1: its zone, S T F K M C
        # (2 Dec 2026, loadlay) ORDER_ALL_NEAR: S2's battle scenes' files (L.S2_NEAR) between the films / pre files and the base block, by type
        # K S T C M, the rest of S2 as in ORDER_ALL_ZONES; with S2_NEAR empty the same bytes as ORDER_ALL_ZONES
        L.S2_NEAR = {'_2M0001.MPD', '_2S0001.BIN', '_2C0001.CHR'}
        try:
            B.build(cue, os.path.join(d, 'n'), {'X5SCENE.BIN': os.path.join(d, 'g.bin')},
                    {k: os.path.join(d, k) for k in add2}, repack=False, layout=L.ORDER_ALL_NEAR)
        finally:
            L.S2_NEAR = set()
        t1, got = read_back(os.path.join(d, 'n'))
        for nm, v in add2.items(): assert got[nm][2] == v, nm
        for lba in range(t1.nsect()):
            sec = bytes(t1.raw[lba * 2352:(lba + 1) * 2352])
            assert build_sector(lba, sec[16:16 + 2048]) == sec, lba
        seq = [n for n in sorted(got, key=lambda n: got[n][0])]
        print('near: order', seq)
        assert seq[:5] == ['_FOPEN2.CPK', 'LOGO.SPR', '_2S0001.BIN', '_2C0001.CHR', '_2M0001.MPD'] and seq[5] == '1ST.BIN', seq[:7]
        assert seq.index('_2F0001.DAT') > seq.index('X049.BIN'), 'the rest of S2 stays behind the base'
        B.build(cue, os.path.join(d, 'n0'), {'X5SCENE.BIN': os.path.join(d, 'g.bin')},
                {k: os.path.join(d, k) for k in add2}, repack=False, layout=L.ORDER_ALL_NEAR)
        assert open(os.path.join(d, 'n0 (Track 1).bin'), 'rb').read() == open(os.path.join(d, 'z (Track 1).bin'), 'rb').read(), 'no S2_NEAR: the zones order'
        # the zones' pure parts (zones.py): the names a scenario directory holds are picked, shared / unsafe extents are not, the copies go
        # in front of the scenario's first scene file and its directory in front of its first module
        import zones as Z
        rec = lambda name, ext, size: B.make_record(bytes(34), B.iso_name(name) + ';1', ext, size)
        dirs = {'S1': [bytes(34), bytes(34), rec('X012.BIN', 100, 4096), rec('KAO001.DAT', 200, 2048), rec('KAO002.DAT', 300, 2048),
                       rec('_S1X017.BIN', 900, 2048), rec('_SS0001.BIN', 1000, 2048), rec('SC1.CHR', 400, 2048)],
                'S2': [bytes(34), bytes(34)]}
        hot = {'S1': ['X012.BIN', 'KAO001.DAT', 'KAO002.DAT', 'NOPE.DAT'], 'S2': ['X012.BIN']}
        size = {100: 2, 200: 1, 300: 1, 900: 1, 1000: 1, 400: 1}
        got_ex = Z.pick(dirs, hot, lambda e: None if e == 300 else (e, size[e]), log=lambda *a: None)
        assert got_ex == {'S1': {100: (100, 2), 200: (200, 1)}, 'S2': {}}, got_ex
        pc, sc = Z.anchors(dirs['S1'], 'S1')
        assert (pc, sc) == (900, 1000), (pc, sc)
        seg = [[100, 2, None], [200, 1, None], [900, 1, None], [1000, 1, None], [1500, 4, None]]
        add_n = Z.insert(seg, 'S1', got_ex['S1'], [50, 1, ('dir', 'S1')], pc, sc)
        assert add_n == 3 and [x[0] for x in seg] == [100, 200, 50, 900, ('z', 'S1', 100), ('z', 'S1', 200), 1000, 1500], [x[0] for x in seg]
        assert [x[2] for x in seg[4:6]] == [('copy', 100), ('copy', 200)]
        assert Z.load_hot()['S1'] and 'S2' not in Z.load_hot(), 'the checked-in list: S1 only (S2 has no zone)'
        # S3 only (no S1 / S2 files): the base order, the grown file in its place
        B.build(cue, os.path.join(d, 'c'), {'X5SCENE.BIN': os.path.join(d, 'g.bin')}, {}, repack=False, layout=True)
        t1, got = read_back(os.path.join(d, 'c'))
        assert [n for n, _ in sorted(((n, v[0]) for n, v in got.items()), key=lambda x: x[1])] == [n for n, _ in base_files]
        for n, v in data.items():
            if n != 'X5SCENE.BIN': assert got[n][2] == v, n
        assert got['X5SCENE.BIN'][2] == grown
    print('ok')


if __name__ == '__main__':
    main()
