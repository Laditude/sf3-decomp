"""Patch files into an existing test image in place (the scene editor's quick Run in game).

    python quick_patch.py IMAGE.cue FILE [FILE ...]

Each FILE replaces the root-directory file of the same name when it fits in the sectors that file
already has (its size rounded up to whole 2048-byte sectors): its sectors are rewritten (EDC/ECC by
patches/sf3x/iso_patch.build_sector, as tools/disc/build_disc.py writes them) and its directory record
gets the new size (and so does every other record that shares its sectors: identical files kept once by build_disc.py
--dedupe are one file, replaced for every record that points at it). Files that are identical are skipped. Exit status 2 (or quick_patch() -> False) when
a file is missing or doesn't fit: rebuild the image instead (tools/build_unified.py --steps image).
"""
import os, sys, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, '..', '..', 'patches', 'sf3x'))
from iso_patch import build_sector, SECTOR, DATA
from build_disc import parse_cue


def quick_patch(cue, files, log=print):
    """files: {NAME: bytes}. True when every file was written (or already matched), False when the image
    must be rebuilt; nothing is written then."""
    tr = parse_cue(cue)[0]
    path, base = tr['file'], tr['index1'] or 0
    with open(path, 'r+b') as f:
        def user(lba):
            f.seek(base + lba * SECTOR + 16); return f.read(DATA)
        pvd = user(16)
        assert pvd[1:6] == b'CD001', 'no ISO9660 PVD'
        root = pvd[156:156 + 34]
        rlba, rsize = struct.unpack('<I', root[2:6])[0], struct.unpack('<I', root[10:14])[0]
        recs = {}                                           # NAME -> (dir sector, offset, extent, size)
        for s in range((rsize + DATA - 1) // DATA):
            sec = user(rlba + s); p = 0
            while p < DATA and sec[p]:
                ln = sec[p]; nl = sec[p + 32]
                nm = sec[p + 33:p + 33 + nl].decode('ascii', 'replace').split(';')[0]
                recs[nm] = (rlba + s, p, struct.unpack('<I', sec[p + 2:p + 6])[0], struct.unpack('<I', sec[p + 10:p + 14])[0])
                p += ln
        plan = []
        for name, data in files.items():
            if name not in recs: log(f'{name}: not on the image'); return False
            dsec, off, lba, size = recs[name]
            have = (size + DATA - 1) // DATA
            if (len(data) + DATA - 1) // DATA > have:
                log(f'{name}: {len(data)} bytes no longer fit its {have} sectors'); return False
            cur = b''.join(user(lba + i) for i in range(have))[:size]
            if cur == data: continue
            plan.append((name, dsec, off, lba, have, data))
        for name, dsec, off, lba, have, data in plan:
            for i in range((len(data) + DATA - 1) // DATA):
                f.seek(base + (lba + i) * SECTOR)
                f.write(build_sector(lba + i, data[i * DATA:(i + 1) * DATA]))
            # (23 Nov 2026) the records that share this file's sectors (identical files kept once, build_disc.py
            # --dedupe) are the same file: each gets the new size too, so every record that points at it reads it whole
            tw = [(n, d_, o_) for n, (d_, o_, l_, s_) in recs.items() if n != name and l_ == lba and s_ and n != 'CDDA2']
            for n, d_, o_ in [(name, dsec, off)] + tw:
                sec = bytearray(user(d_))
                sec[o_ + 10:o_ + 18] = struct.pack('<I', len(data)) + struct.pack('>I', len(data))
                f.seek(base + d_ * SECTOR); f.write(build_sector(d_, bytes(sec)))
            log(f'{name}: {len(data)} bytes written at sector {lba}' + (f' (also for {", ".join(n for n, _, _ in tw)}, '
                                                                          'which share its sectors)' if tw else ''))
        if not plan: log('the image already has these files')
    return True


def main():
    if len(sys.argv) < 3: print(__doc__); sys.exit(1)
    files = {os.path.basename(p).upper(): open(p, 'rb').read() for p in sys.argv[2:]}
    sys.exit(0 if quick_patch(sys.argv[1], files) else 2)


if __name__ == '__main__':
    main()
