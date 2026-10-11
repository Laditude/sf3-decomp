"""Test image: the user's disc with the current build's changes (relative to build 8) applied.
Writes userdisc/b10/{track1.bin, track2.bin, game.cue}."""
import os, glob, sys, shutil, subprocess
from disc import Disc, IMG
B8 = '/tmp/claude-0/out_build8_backup/'; NEW = sys.argv[1] if len(sys.argv) > 1 else '/home/claude/sf3/patches/sf3x/out/'
OUT = '/home/claude/sf3/userdisc/b10/'
STAGE = '/tmp/claude-0/stage/'
shutil.rmtree(STAGE, ignore_errors=True); os.makedirs(STAGE)
d = Disc()
for f in sorted(glob.glob(NEW + '*.BIN')) + [NEW + 'BIBLIOGR.TXT']:
    n = os.path.basename(f); u = bytearray(d.read(n)); a = open(B8 + n, 'rb').read(); b = open(f, 'rb').read()
    if a == b: continue
    if n == 'BIBLIOGR.TXT':
        nb = bytearray(b); nb[0x20:0x28] = u[0x20:0x28]; out = bytes(nb)
    elif len(a) != len(b) or len(u) != len(a):
        assert bytes(u) == a, n; out = b
    else:
        for i in range(len(a)):
            if a[i] != b[i]:
                assert u[i] == a[i], (n, hex(i)); u[i] = b[i]
        out = bytes(u)
    open(STAGE + n, 'wb').write(out); print('changed', n)
# split the image: track 1 (data) / track 2 (audio, from its pregap)
SPLIT = 215486 * 2352
os.makedirs(OUT, exist_ok=True)
with open(IMG, 'rb') as fh:
    t1 = fh.read(SPLIT); t2 = fh.read()
open(OUT + 'track1_orig.bin', 'wb').write(t1); open(OUT + 'track2.bin', 'wb').write(t2)
subprocess.run([sys.executable, '/home/claude/sf3/patches/sf3x/iso_patch.py', OUT + 'track1_orig.bin', OUT + 'track1.bin'] +
               [STAGE + x for x in sorted(os.listdir(STAGE))], check=True)
os.remove(OUT + 'track1_orig.bin')
open(OUT + 'game.cue', 'w').write('FILE "track1.bin" BINARY\n  TRACK 01 MODE1/2352\n    INDEX 01 00:00:00\n'
                                  'FILE "track2.bin" BINARY\n  TRACK 02 AUDIO\n    INDEX 00 00:00:00\n    INDEX 01 00:02:00\n')
