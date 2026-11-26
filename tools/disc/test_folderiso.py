"""FolderIso (tools/disc/iso.py) against Iso on a small made-up disc (SYNTHETIC: no disc data): the same walk and bytes from
the image and from its folder, a sector in no file stopping with FolderGap, and x5lib.cue refusing a folder.
python -I tools/disc/test_folderiso.py"""
import os, struct, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', 'text')]
import iso, x5lib


def rec(name, lba, size, flags=0):
    n = name.encode() + (b';1' if name not in ('\0', '\1') else b'')
    r = bytearray(33 + len(n)); r[0] = len(r) + (len(r) & 1) * 0
    r[2:6] = struct.pack('<I', lba); r[6:10] = struct.pack('>I', lba)
    r[10:14] = struct.pack('<I', size); r[14:18] = struct.pack('>I', size)
    r[25] = flags; r[32] = len(n); r[33:] = n
    if len(r) & 1: r += b'\0'
    r[0] = len(r)
    return bytes(r)


def make():
    files = {'A.BIN': os.urandom(5000), 'B.BIN': os.urandom(2048), 'C.BIN': os.urandom(100)}
    lbas = {'A.BIN': 20, 'B.BIN': 24, 'C.BIN': 30}                        # gaps at 23 and 25-29 (no data)
    d = rec('\0', 18, 2048, 2) + rec('\1', 18, 2048, 2) + b''.join(rec(n, lbas[n], len(b)) for n, b in files.items())
    sysb = bytearray(20 * 2048)
    sysb[16 * 2048:16 * 2048 + 8] = b'\x01CD001\x01\x00'
    sysb[16 * 2048 + 156:16 * 2048 + 156 + 34] = rec('\0', 18, len(d), 2)[:34]
    sysb[18 * 2048:18 * 2048 + len(d)] = d
    track = bytearray(sysb) + bytes(11 * 2048)
    for n, b in files.items():
        track[lbas[n] * 2048:lbas[n] * 2048 + len(b)] = b
    return bytes(track[:31 * 2048]), files, sysb


def main():
    track, files, sysb = make()
    with tempfile.TemporaryDirectory() as t:
        img, fol = os.path.join(t, 'a.iso'), os.path.join(t, 'F')
        open(img, 'wb').write(track)
        os.makedirs(os.path.join(fol, '_disc'))
        open(os.path.join(fol, '_disc', 'system.bin'), 'wb').write(sysb)
        open(os.path.join(fol, 'layout.txt'), 'w').write('SF3PC-DISC 1\nDATA 1 MODE1/2352 0 31\nSYSTEM 20 _disc/system.bin\nLEADOUT 31\n')
        for n, b in files.items(): open(os.path.join(fol, n), 'wb').write(b)
        a, b = iso.Iso(img), iso.Iso(fol)
        assert type(b) is iso.FolderIso and type(a) is iso.Iso
        assert list(a.walk()) == list(b.walk()) and a.dir_records() == b.dir_records() and a.pvd()[1:] == b.pvd()[1:]
        for e in a.walk(): assert a.read(e['lba'], e['size']) == b.read(e['lba'], e['size'])
        assert a.sector(0, 20) == b.sector(0, 20) and a.sector(20, 3) == b.sector(20, 3)
        assert iso.content_sha1(a) == iso.content_sha1(b)
        for lba, n in ((23, 1), (22, 2), (26, 1), (31, 1), (24, 3)):
            try: b.sector(lba, n)
            except iso.FolderGap as ex: assert 'no file' in str(ex)
            else: raise AssertionError(f'sector {lba} x{n} read')
        a.f.close()
        try: x5lib.cue(fol)
        except FileNotFoundError as ex: assert 'no .cue' in str(ex)
        else: raise AssertionError('cue(folder)')
    print('folderiso: ok')


main()
