"""Minimal ISO9660 reader for Saturn MODE1/2352 (or 2048) track images."""
import os, struct, hashlib

class Iso:
    def __init__(self, path):
        self.path = path
        self.f = open(path, 'rb')
        size = os.path.getsize(path)
        # detect raw 2352 vs cooked 2048
        self.f.seek(0)
        sync = self.f.read(12)
        if sync == b'\x00' + b'\xff' * 10 + b'\x00':
            self.ss, self.off = 2352, 16
        else:
            self.ss, self.off = 2048, 0
        self.nsect = size // self.ss

    def sector(self, lba, n=1):
        out = bytearray()
        for i in range(n):
            self.f.seek((lba + i) * self.ss + self.off)
            out += self.f.read(2048)
        return bytes(out)

    def read(self, lba, size):
        n = (size + 2047) // 2048
        if self.ss == 2048:
            self.f.seek(lba * 2048)
            return self.f.read(size)
        return self.sector(lba, n)[:size]

    def pvd(self):
        d = self.sector(16)
        assert d[1:6] == b'CD001', 'no PVD'
        root = d[156:156 + 34]
        vol_space = struct.unpack('<I', d[80:84])[0]
        return root, vol_space, d

    def walk(self):
        root, _, _ = self.pvd()
        lba = struct.unpack('<I', root[2:6])[0]
        size = struct.unpack('<I', root[10:14])[0]
        yield from self._dir(lba, size, '')

    def _dir(self, lba, size, prefix):
        data = self.read(lba, size)
        i = 0
        idx = 0
        while i < len(data):
            ln = data[i]
            if ln == 0:
                i = ((i // 2048) + 1) * 2048
                continue
            rec = data[i:i + ln]
            elba = struct.unpack('<I', rec[2:6])[0]
            esize = struct.unpack('<I', rec[10:14])[0]
            flags = rec[25]
            nl = rec[32]
            name = rec[33:33 + nl]
            i += ln
            if name in (b'\x00', b'\x01'):
                idx += 1
                continue
            nm = name.decode('ascii', 'replace').split(';')[0]
            if flags & 2:
                yield from self._dir(elba, esize, prefix + nm + '/')
            else:
                yield dict(name=prefix + nm, lba=elba, size=esize, dirindex=idx)
            idx += 1

    def dir_records(self):
        """Raw root directory records in order (index = position incl. . and ..)."""
        root, _, _ = self.pvd()
        lba = struct.unpack('<I', root[2:6])[0]
        size = struct.unpack('<I', root[10:14])[0]
        return lba, size
