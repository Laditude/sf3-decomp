"""List every file on one or more SF3 discs with its size and SHA-1, and report the space a merged
disc needs after removing identical files.

    python survey.py out.json TAG=disc.bin [TAG=disc.bin ...]

TAG is a short name (S1, S2, S3, PD). The JSON keeps each disc's directory order (dirindex), which
is also the game's file id.
"""
import sys, os, json, hashlib, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from iso import Iso

VIDEO = lambda n: n.upper().endswith('.CPK') or n.upper() == 'EDCPK.DAT'
SECT = lambda s: (s + 2047) // 2048 * 2048
MIB = 1 / 1048576


def main():
    out, discs = sys.argv[1], [a.split('=', 1) for a in sys.argv[2:]]
    res = {}
    for tag, path in discs:
        iso = Iso(path); _, volspace, pvd = iso.pvd(); files = []
        for e in iso.walk():
            e['sha1'] = hashlib.sha1(iso.read(e['lba'], e['size'])).hexdigest(); files.append(e)
        res[tag] = dict(image=os.path.basename(path), volspace=volspace, files=files)
        print(f'{tag}: {len(files)} files, {sum(SECT(f["size"]) for f in files) * MIB:.1f} MiB')
    json.dump(res, open(out, 'w'), indent=1)
    seen, uniq = set(), collections.Counter()
    for tag in res:
        for f in res[tag]['files']:
            if f['sha1'] in seen: continue
            seen.add(f['sha1']); uniq['video' if VIDEO(f['name']) else 'other'] += SECT(f['size'])
    print(f"unique content: {sum(uniq.values()) * MIB:.1f} MiB, of which video {uniq['video'] * MIB:.1f} MiB, "
          f"other {uniq['other'] * MIB:.1f} MiB (80-minute CD: 703 MiB)")


if __name__ == '__main__':
    main()
