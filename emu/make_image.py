"""Build a test disc image: a translated disc plus patch-wizard mod folders (DFR edits and whole
files), the way SF3PatchWizard applies them, written with tools/disc/build_disc.py.

    python make_image.py BASE.cue OUT_NAME MOD_FOLDER [MOD_FOLDER ...]

BASE.cue is the translated disc (e.g. GS-9203_V1.001.cue); each MOD_FOLDER is a scenario folder of
a wizard mod (e.g. ".../stage14/SF3X Engine Test Roster/GS-9203" or the wizard's
"Patches/Enable Debug Mode/GS-9203"). Every DFR record's old bytes are checked. A record with an
empty old column appends (zero-padded to its offset), as the wizard does. Writes OUT_NAME.cue and
its tracks, and the patched files in OUT_NAME_files/. A whole file whose name is not on the disc is
added (build_disc's rules: the name must sort after every existing one, e.g. a leading '_').
"""
import os, sys, json, shutil, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
DISC = os.path.join(HERE, '..', 'tools', 'disc')
sys.path.insert(0, DISC)
from iso import Iso


def dfr_records(path):
    for ln in open(path, encoding='utf-8-sig'):
        ln = ln.split(';')[0].strip()
        if not ln: continue
        o, a, b = [x.strip() for x in ln.split(',')]
        yield int(o, 16), bytes.fromhex(a), bytes.fromhex(b)


def main():
    if len(sys.argv) < 4: print(__doc__); sys.exit(1)
    cue, out, mods = sys.argv[1], sys.argv[2], sys.argv[3:]
    track1 = os.path.join(os.path.dirname(cue), next(
        ln.split('"')[1] for ln in open(cue, encoding='utf-8') if ln.startswith('FILE')))
    iso = Iso(track1); files = {e['name']: e for e in iso.walk()}
    outd = out + '_files'; os.makedirs(outd, exist_ok=True)
    edits, whole = {}, {}
    for m in mods:
        for fn in sorted(os.listdir(m)):
            p = os.path.join(m, fn)
            if fn.upper().endswith('.DFR'): edits.setdefault(fn[:-4], []).extend(dfr_records(p))
            else: whole[fn] = p
    rep, add = {}, {}
    for name, ed in edits.items():
        e = files[name]; d = bytearray(iso.read(e['lba'], e['size']))
        for o, a, b in ed:
            if not a:
                if len(d) < o: d.extend(b'\0' * (o - len(d)))
            elif d[o:o + len(a)] != a: raise SystemExit(f'{name} +{o:X}: old bytes differ')
            d[o:o + len(b)] = b
        open(os.path.join(outd, name), 'wb').write(d); rep[name] = name
    for name, p in whole.items():
        shutil.copy(p, os.path.join(outd, name)); (rep if name in files else add)[name] = name
    man = os.path.join(outd, 'manifest.json')
    json.dump({'replace': rep, 'add': add}, open(man, 'w', encoding='utf-8'), indent=1)
    print(len(rep), 'files patched,', len(add), 'added')
    subprocess.run([sys.executable, '-I', os.path.join(DISC, 'build_disc.py'), cue, out, '--manifest', man], check=True)


if __name__ == '__main__':
    main()
