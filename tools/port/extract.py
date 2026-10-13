"""Extract one SF3 disc's code modules, scene files (X1*) and dialogue banks (X5*) for porting work.

    python -I extract.py WORK TAG DISC [--base-from S3] [--wizard PATCHES_DIR]

WORK: a folder outside the repository (it receives game data). TAG: S1, S2, S3 or PD.
Writes
    WORK/TAG/<1ST.BIN, X0nn.BIN>      modules, plus <module>.setup with a BASE line when none exists
                                      (tools/ghidra/prepare.py writes fuller .setup files; this keeps
                                      theirs and only fills in modules prepare.py could not place)
    WORK/TAG/X1/<X1*.BIN>             scene files
    WORK/TAG/X5/<X5*.BIN>             dialogue banks
    WORK/TAG/files.json               every file on the disc: name, dirindex (= GFS file id), lba, size, sha1
Scene files get the SF3Translation wizard's scene fixes for this disc as they are (tools/fixes/wizard.py
SCENE_FIXES, read from the player's wizard install; old bytes checked), so the port carries them.
Module load addresses come from tools/sh2/disasm.find_base; when a module has no jump table to
place it (S2 X019 is data only), the base is taken from the --base-from disc's .setup.
"""
import os, sys, json, hashlib, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, '..', '..')
for p in ('tools/sh2', 'tools/disc', 'tools/fixes'): sys.path.insert(0, os.path.join(ROOT, p))
from disasm import find_base
from iso import Iso
import wizard

FIXED = {'1ST.BIN': 0x06004000}


def setup_base(path):
    if not os.path.exists(path): return None
    for ln in open(path, encoding='utf-8'):
        if ln.startswith('BASE'): return int(ln.split()[1], 16)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('work'); ap.add_argument('tag'); ap.add_argument('disc'); ap.add_argument('--base-from')
    ap.add_argument('--wizard', default=wizard.WIZARD)
    o = ap.parse_args()
    fixes, missing = wizard.scene_fixes(o.tag, o.wizard)
    for m_ in missing: print(f'{o.tag}: wizard scene fix "{m_}" not found in {o.wizard} (left out)')
    dest = os.path.join(o.work, o.tag)
    for sub in ('', 'X1', 'X5'): os.makedirs(os.path.join(dest, sub), exist_ok=True)
    iso = Iso(o.disc); files = []; n = {'mod': 0, 'X1': 0, 'X5': 0}
    for e in iso.walk():
        name = e['name']; data = iso.read(e['lba'], e['size'])
        files.append(dict(name=name, dirindex=e['dirindex'], lba=e['lba'], size=e['size'],
                          sha1=hashlib.sha1(data).hexdigest()))
        if name == '1ST.BIN' or (name.startswith('X0') and name.endswith('.BIN')):
            open(os.path.join(dest, name), 'wb').write(data); n['mod'] += 1
            st = os.path.join(dest, name + '.setup')
            if setup_base(st) is None:
                b = FIXED.get(name)
                if b is None:
                    try: b = find_base(data)
                    except Exception: b = None
                if b is None and o.base_from:
                    b = setup_base(os.path.join(o.work, o.base_from, name + '.setup'))
                if b is not None:
                    open(st, 'w', encoding='utf-8').write(f'BASE {b:08X}\n')
                else:
                    print(f'{name}: load address unknown, no .setup written')
        elif name.startswith('X1') and name.endswith('.BIN'):
            for patch, recs in fixes.get(name, []):
                data = wizard.apply(data, recs, f'{o.tag} {name} ({patch})'); print(f'{o.tag} {name}: {patch}')
            open(os.path.join(dest, 'X1', name), 'wb').write(data); n['X1'] += 1
        elif name.startswith('X5') and name.endswith('.BIN'):
            open(os.path.join(dest, 'X5', name), 'wb').write(data); n['X5'] += 1
    json.dump(files, open(os.path.join(dest, 'files.json'), 'w', encoding='utf-8'), indent=0)
    print(f"{o.tag}: {n['mod']} modules, {n['X1']} scene files, {n['X5']} X5 banks, {len(files)} files -> {dest}")


if __name__ == '__main__':
    main()
