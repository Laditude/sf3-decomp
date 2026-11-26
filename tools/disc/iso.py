"""Minimal ISO9660 reader for Saturn MODE1/2352 (or 2048) track images."""
import os, struct, hashlib

class Iso:
    def __new__(cls, path=None, *a, **k):
        # a folder (SF3PC's installed disc: files + _disc/system.bin + layout.txt) is read by FolderIso
        if cls is Iso and path is not None and os.path.isdir(path): cls = FolderIso
        return object.__new__(cls)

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


class FolderGap(IOError):
    """a read of sectors the folder does not hold"""


class _NoFile:
    def close(self): pass


class FolderIso(Iso):
    """An installed disc folder (SF3PC docs/INSTALL.md "A disc folder"): the root directory's files under their own
    names, `_disc/system.bin` (the data track's first sectors: system area, volume descriptors, directory) and
    `layout.txt` (DATA / SYSTEM lines read here; AUDIO lines are not used). Same methods and bytes as Iso on the disc's
    image. A sector is served from system.bin or from the file whose directory entry covers it (zeros past the file's
    end, inside its last sector); a sector in no file and not in system.bin is a FolderGap, never zeros. Audio tracks
    are not read."""
    def __init__(self, path):
        self.path = path = os.path.abspath(path)
        self.f = _NoFile()
        self.ss, self.off = 2048, 0
        lay = os.path.join(path, 'layout.txt')
        if not os.path.isfile(lay): raise FileNotFoundError(f'{path}: not a disc folder (no layout.txt)')
        self.nsect = self.sys_sectors = None
        sysname = '_disc/system.bin'
        with open(lay, encoding='ascii') as fh:
            if fh.readline().strip() != 'SF3PC-DISC 1': raise ValueError(f'{lay}: not a disc layout (SF3PC-DISC 1)')
            for ln in fh:
                w = ln.split()
                if w and w[0] == 'DATA': self.nsect = int(w[4])
                elif w and w[0] == 'SYSTEM': self.sys_sectors, sysname = int(w[1]), w[2]
        if self.nsect is None or self.sys_sectors is None: raise ValueError(f'{lay}: no DATA / SYSTEM line')
        with open(os.path.join(path, sysname), 'rb') as fh: self.system = fh.read()
        if len(self.system) != self.sys_sectors * 2048: raise ValueError(f'{sysname}: not {self.sys_sectors} sectors long')
        self.extents = {}                                   # sector -> (first LBA, path, size)
        for e in self._entries():
            if e['size'] == 0 or e['lba'] >= self.nsect: continue
            ext = (e['lba'], os.path.join(path, e['name']), e['size'])
            for s in range(e['lba'], e['lba'] + (e['size'] + 2047) // 2048): self.extents.setdefault(s, ext)

    def _entries(self):
        """the root directory's file entries: the walk, read from the system sectors only"""
        for e in self.walk():
            if '/' in e['name']: raise ValueError(f'{self.path}: a subdirectory ({e["name"]}): not an installed disc folder')
            yield e

    def _gap(self, lba):
        return FolderGap(f'{self.path}: sector {lba} is in no file of the folder and not in _disc/system.bin '
                         f'(system {self.sys_sectors} sectors, data track {self.nsect})')

    def _locate(self, lba):
        if lba < 0 or lba >= self.nsect: raise self._gap(lba)
        if lba < self.sys_sectors: return None
        ext = self.extents.get(lba)
        if ext is None: raise self._gap(lba)
        return ext

    def sector(self, lba, n=1):
        return self.read(lba, n * 2048)

    def read(self, lba, size):
        out, cur, end = bytearray(), lba, lba + (size + 2047) // 2048
        while cur < end:
            ext = self._locate(cur)
            if ext is None:                                  # system.bin
                last = min(end, self.sys_sectors)
                out += self.system[cur * 2048:last * 2048]
                cur = last
                continue
            first, fpath, fsize = ext
            last = cur
            while last < end and self.extents.get(last) == ext: last += 1
            a, b = (cur - first) * 2048, (last - first) * 2048
            with open(fpath, 'rb') as fh:
                fh.seek(a)
                chunk = fh.read(min(b, fsize) - a) if a < fsize else b''
            if len(chunk) != min(b, fsize) - a: raise IOError(f'{fpath}: shorter than the directory says ({fsize} bytes)')
            out += chunk + bytes((b - a) - len(chunk))
            cur = last
        return bytes(out[:size])


def content_sha1(iso):
    """SHA-1 of a disc's content as SF3PC's installer defines it (tools/installer/discid.py): the system area (sectors
    0-15), then each file of the walk as 'dirindex name size sha1'. The same for any image of the disc and for its
    installed folder."""
    h = hashlib.sha1(iso.sector(0, 16))
    for e in iso.walk():
        s = hashlib.sha1(iso.read(e['lba'], e['size'])).hexdigest()
        h.update(f"{e['dirindex']} {e['name']} {e['size']} {s}\n".encode())
    return h.hexdigest()
