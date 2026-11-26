"""Read files from the MODE1/2352 track of the user's disc image (ISO 9660 root directory only)."""
import struct
IMG = '/home/claude/sf3/userdisc/GS-9203_V1.001.bin'
class Disc:
    def __init__(self, path=IMG):
        import os
        if os.path.isdir(path): raise ValueError(f'{path}: an installed disc folder; this reads a disc image')
        self.f = open(path, 'rb')
        pvd = self.sector(16)
        root = pvd[156:156 + 34]
        self.root_lba, self.root_size = struct.unpack('<I', root[2:6])[0], struct.unpack('<I', root[10:14])[0]
        self.files = {}
        d = b''.join(self.sector(self.root_lba + i) for i in range((self.root_size + 2047) // 2048))
        o = 0
        while o < len(d):
            ln = d[o]
            if ln == 0: o = (o // 2048 + 1) * 2048; continue
            lba, size = struct.unpack('<I', d[o + 2:o + 6])[0], struct.unpack('<I', d[o + 10:o + 14])[0]
            nl = d[o + 32]; name = d[o + 33:o + 33 + nl].decode('latin1').split(';')[0]
            self.files[name] = (lba, size); o += ln
    def sector(self, lba):
        self.f.seek(lba * 2352 + 16); return self.f.read(2048)
    def read(self, name, off=0, size=None):
        lba, fsize = self.files[name]
        if size is None: size = fsize - off
        first = off // 2048; last = (off + size + 2047) // 2048
        d = b''.join(self.sector(lba + i) for i in range(first, last))
        return d[off - first * 2048:off - first * 2048 + size]
if __name__ == '__main__':
    d = Disc(); print(len(d.files), d.files.get('ENEMYS.CHP'), d.files.get('ENEMYS2.CHP'))
    import hashlib
    print(d.read('ENEMYS.CHP') == open('/home/claude/sf3/discs/s3/ENEMYS.CHP', 'rb').read(), d.read('ENEMYS.CHP') == d.read('ENEMYS2.CHP'))
