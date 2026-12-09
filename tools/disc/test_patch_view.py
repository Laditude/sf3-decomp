"""tools/disc/patch_view.py on a small made-up disc and patch folder (SYNTHETIC: no disc data): the product and version folders,
DFR edits with their old bytes checked, whole files, a file that grows (moved to the end of the data track), the items the
translation does not own left alone, a mismatch stopping with the file's name, and the cached view.
python -I tools/disc/test_patch_view.py"""
import os, struct, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE]
import patch_view as pv
from iso import Iso, FolderIso


def rec(name, lba, size, flags=0):
    n = name.encode() + (b';1' if name not in ('\0', '\1') else b'')
    r = bytearray(33 + len(n))
    r[2:6] = struct.pack('<I', lba); r[6:10] = struct.pack('>I', lba)
    r[10:14] = struct.pack('<I', size); r[14:18] = struct.pack('>I', size)
    r[25] = flags; r[32] = len(n); r[33:] = n
    if len(r) & 1: r += b'\0'
    r[0] = len(r)
    return bytes(r)


def disc(version=b'V1.001'):
    files = {'A.BIN': bytes(range(256)) * 20, 'B.BIN': b'b' * 2048, 'C.BIN': b'c' * 100}
    lbas = {'A.BIN': 20, 'B.BIN': 24, 'C.BIN': 30}
    d = rec('\0', 18, 2048, 2) + rec('\1', 18, 2048, 2) + b''.join(rec(n, lbas[n], len(b)) for n, b in files.items())
    sysb = bytearray(20 * 2048)
    sysb[0x20:0x30] = b'GS-0000   ' + version
    sysb[16 * 2048:16 * 2048 + 8] = b'\x01CD001\x01\x00'
    sysb[16 * 2048 + 156:16 * 2048 + 156 + 34] = rec('\0', 18, len(d), 2)[:34]
    sysb[18 * 2048:18 * 2048 + len(d)] = d
    track = bytearray(sysb) + bytes(11 * 2048)
    for n, b in files.items(): track[lbas[n] * 2048:lbas[n] * 2048 + len(b)] = b
    return bytes(track[:31 * 2048]), files


def w(path, data, mode='wb'):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, mode) as fh: fh.write(data)


def main():
    track, files = disc()
    with tempfile.TemporaryDirectory() as t:
        img, pat = os.path.join(t, 'a.iso'), os.path.join(t, 'Patches')
        w(img, track)
        T, A = os.path.join(pat, 'English Translation Sc1'), os.path.join(pat, 'English Translation Sc2-PD')
        w(os.path.join(T, 'GS-0000', 'A.BIN.DFR'), '; a comment\r\n0004,04050607,AABBCCDD ;edit\r\n\r\n0100,00,01\r\n', 'w')
        w(os.path.join(T, 'GS-0000', 'V1.001', 'C.BIN.DFR'), '0000,6363,6464\r\n', 'w')
        w(os.path.join(T, 'GS-0000', 'V1.009', 'C.BIN.DFR'), '0000,FFFF,0000\r\n', 'w')      # another version: not applied
        w(os.path.join(A, 'GS-0000', 'B.BIN'), b'B' * 5000)                                    # grows: 1 sector -> 3
        w(os.path.join(pat, 'English Artwork PD', 'GS-0000', 'C.BIN'), b'art')                  # the artwork items: not applied
        w(os.path.join(pat, 'Enable Debug Mode', 'GS-0000', 'C.BIN'), b'no')                   # not the translation's: never read
        w(os.path.join(T, 'metadata.json'), '{}', 'w')
        out = os.path.join(t, 'out')
        r = pv.make(img, pat, out, log=lambda *a: None)
        assert (r['product'], r['version']) == ('GS-0000', 'V1.001') and r['patched'] == ['A.BIN', 'B.BIN', 'C.BIN'] and r['moved'] == ['B.BIN'], r
        f = FolderIso(out)
        e = {x['name']: x for x in f.walk()}
        a = bytearray(files['A.BIN']); a[4:8] = bytes.fromhex('AABBCCDD'); a[0x100] = 1
        assert f.read(e['A.BIN']['lba'], e['A.BIN']['size']) == bytes(a)
        assert f.read(e['B.BIN']['lba'], e['B.BIN']['size']) == b'B' * 5000 and e['B.BIN']['lba'] >= 31
        assert f.read(e['C.BIN']['lba'], e['C.BIN']['size']) == b'dd' + b'c' * 98
        assert e['A.BIN']['lba'] == 20 and e['C.BIN']['lba'] == 30
        # the disc is not the version the edit is for: stop, naming the file
        bad = os.path.join(t, 'bad')
        w(os.path.join(bad, 'English Translation Sc1', 'GS-0000', 'A.BIN.DFR'), '0000,FF,00\r\n', 'w')
        try: pv.make(img, bad, os.path.join(t, 'out2'), log=lambda *a: None)
        except pv.PatchError as ex: assert 'A.BIN' in str(ex) and 'version' in str(ex), ex
        else: raise AssertionError('a wrong old byte was written')
        # a patches folder that is not the translation's: no view
        assert pv.view_for(img, os.path.join(t, 'none_here'), os.path.join(t, 'v')) is None
        # the view: made once, then found
        v1 = pv.view_for(img, pat, os.path.join(t, 'views'))
        v2 = pv.view_for(img, pat, os.path.join(t, 'views'))
        assert v1 == v2 and os.path.isfile(os.path.join(v1, '.done')) and os.path.isfile(os.path.join(v1, 'layout.txt'))
        # a disc the patcher made is not an original
        sysb = bytearray(track[:20 * 2048]); sysb[0x20:0x30] = b'SF3TRANS  V25.1 '
        img2 = os.path.join(t, 'b.iso'); w(img2, bytes(sysb) + track[20 * 2048:])
        assert pv.view_for(img2, pat, os.path.join(t, 'views')) is None
    print('patch_view: ok')


main()
