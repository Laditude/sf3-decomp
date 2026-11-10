"""Survey a 68000 sound driver image in Ghidra (headless): vectors and functions (tools/ghidra/DriverSetup.java), the
computed jumps decoded (jumptables.py) and fed back until no new ones turn up, then the function list
(DriverList.java), a full listing (DriverListing.java) and Ghidra's draft C per function (ExportDecomp.java).
10 Nov 2026.

    python -I tools/drv68k/survey.py IMAGE [--out Work/sound_driver]

IMAGE: the driver as it sits in sound RAM from address 0 (e.g. SOUND.ENV's first 0x7E00 bytes). Writes OUT/export/
<image name>_functions.txt, _listing.txt, <image name>/<address>_<name>.c, OUT/<image name>_refs.txt and a Ghidra
project in OUT/gh_proj.
"""
import os, sys, subprocess, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'emu'))
from paths import WORK
TOOLCHAIN = os.path.join(os.path.dirname(WORK), 'Toolchain')


def find(prefix):
    for d in sorted(os.listdir(TOOLCHAIN)):
        if d.lower().startswith(prefix): return os.path.join(TOOLCHAIN, d)


def ghidra(img, out, refs):
    g, j = find('ghidra'), find('jdk')
    env = dict(os.environ, JAVA_HOME=j, PATH=os.path.join(j, 'bin') + os.pathsep + os.environ['PATH'])
    exp = os.path.join(out, 'export')
    cmd = [os.path.join(g, 'support', 'analyzeHeadless.bat'), os.path.join(out, 'gh_proj'), 'DRV', '-import', img,
           '-processor', '68000:BE:32:default', '-loader', 'BinaryLoader', '-loader-baseAddr', '0', '-overwrite',
           '-scriptPath', os.path.join(ROOT, 'tools', 'ghidra'), '-preScript', 'DriverSetup.java'] \
        + ([refs] if os.path.exists(refs) else []) \
        + ['-postScript', 'DriverList.java', exp, '-postScript', 'DriverListing.java', exp,
           '-postScript', 'ExportDecomp.java', exp, 'all']
    # stdin closed: the .bat ends with "pause" on errors and would wait for a key
    r = subprocess.run(cmd, env=env, stdin=subprocess.DEVNULL, capture_output=True, text=True, errors='replace')
    for ln in (r.stdout + r.stderr).splitlines():
        if any(k in ln for k in ('DriverSetup: ', 'DriverList: ', 'ERROR')): print(ln.split('> ', 1)[-1][:200])
    if r.returncode: sys.exit(f'Ghidra failed ({r.returncode})')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image')
    ap.add_argument('--out', default=os.path.join(WORK, 'sound_driver'))
    a = ap.parse_args()
    img = os.path.abspath(a.image)
    name = os.path.basename(img)
    os.makedirs(os.path.join(a.out, 'export'), exist_ok=True)
    os.makedirs(os.path.join(a.out, 'gh_proj'), exist_ok=True)
    refs = os.path.join(a.out, name + '_refs.txt')
    if os.path.exists(refs): os.remove(refs)
    for p in range(6):
        ghidra(img, a.out, refs)
        listing = os.path.join(a.out, 'export', name + '_listing.txt')
        old = open(refs).read() if os.path.exists(refs) else ''
        cmd = [sys.executable, '-I', os.path.join(HERE, 'jumptables.py'), img, listing, refs] + (['--old', refs] if old else [])
        r = subprocess.run(cmd, capture_output=True, text=True)
        print(r.stdout.strip().splitlines()[-1])
        if open(refs).read() == old: break


if __name__ == '__main__':
    main()
