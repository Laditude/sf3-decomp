"""tools/disc/iso_patch.py against patches/sf3x's module (where the checkout has it) and, with an image given, against a disc's own sectors:

    python -I tools/disc/test_iso_patch.py [TRACK1.bin]"""
import importlib.util, os, random, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))


def load(path, name):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


new = load(os.path.join(HERE, 'iso_patch.py'), 'new_iso_patch')
old_py = os.path.join(HERE, '..', '..', 'patches', 'sf3x', 'iso_patch.py')
rnd = random.Random(19)
cases = [(0, b''), (16, b'\x01'), (333000, bytes(2048)), (74 * 4500 + 74, b'\xff' * 2048)] + [(rnd.randrange(330000), rnd.randbytes(rnd.choice((2048, 2048, 700)))) for _ in range(300)]
if os.path.isfile(old_py):
    old = load(old_py, 'old_iso_patch')
    for lba, d in cases:
        assert new.build_sector(lba, d) == old.build_sector(lba, d.ljust(2048, b'\0')), lba
        a, b = bytearray(new.build_sector(lba, d)), bytearray(old.build_sector(lba, d.ljust(2048, b'\0')))
        a[0x81C:] = b[0x81C:] = bytes(2352 - 0x81C)
        for m, s in ((new, a), (old, b)): m.ecc_pq(s, 86, 24, 2, 86, 0x81C); m.ecc_pq(s, 52, 43, 86, 88, 0x8C8)
        assert a == b and new.edc(d) == old.edc(d), lba
    print(f'{len(cases)} sectors as patches/sf3x writes them')
if len(sys.argv) > 1:
    n = os.path.getsize(sys.argv[1]) // 2352
    with open(sys.argv[1], 'rb') as f:
        t0, done = time.time(), 0
        for lba in sorted({0, 16} | {rnd.randrange(n) for _ in range(3000)}):
            f.seek(lba * 2352); s = f.read(2352)
            if s[15] != 1: continue
            assert new.build_sector(lba, s[16:2064]) == s, lba
            done += 1
    print(f"{done} of the disc's own sectors made again, the same ({(time.time() - t0) * 1e6 / max(done, 1):.0f} us each)")
print('OK')
