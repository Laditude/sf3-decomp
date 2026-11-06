"""Switch the decomp's builds to the safe flags and rebuild everything: -fno-strict-aliasing -fwrapv. Ghidra-style C
reads memory through mismatched pointer types everywhere; -Os lets GCC assume that never happens (strict aliasing)
and that signed arithmetic never wraps, and 431 of the 2,417 module functions (17.8%) compile to other code without
those assumptions (5 Nov 2026), while the whole-system lockstep gave identical results with the safe build. Adds the
flags to hybrid.py's CFLAGS (idempotent), then rebuilds the 32 modules (build_modules.py) and every disc's scene files
(scenes.py build --disc D).

    python -I tools/decomp/safe_flags.py
"""
import os, sys, re, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
SAFE = ['-fno-strict-aliasing', '-fwrapv']
p = os.path.join(HERE, 'hybrid.py')
t = open(p, encoding='utf-8').read()
m = re.search(r"CFLAGS = \[([^\]]*)\]", t)
if not all(f"'{f}'" in m.group(1) for f in SAFE):
    new = m.group(0)[:-1] + ''.join(f", '{f}'" for f in SAFE if f"'{f}'" not in m.group(1)) + ']'
    t = t.replace(m.group(0), new + "\n# -fno-strict-aliasing -fwrapv (6 Nov 2026): the C reads memory through mismatched pointer types and"
                  "\n# relies on wrapping arithmetic; without these GCC may assume neither happens (17.8% of module functions differed)", 1)
    open(p + '.next', 'w', encoding='utf-8', newline='\n').write(t)
    os.replace(p + '.next', p)
    print('hybrid.py: CFLAGS +', ' '.join(SAFE), flush=True)
py = sys.executable
bad = 0
r = subprocess.run([py, '-I', os.path.join(HERE, 'build_modules.py')]); bad += r.returncode != 0
for d in ('S3', 'S1', 'S2', 'PD'):
    r = subprocess.run([py, '-I', os.path.join(HERE, 'scenes.py'), 'build', '--disc', d])
    print(f'{d}: scenes rebuilt ({r.returncode})', flush=True); bad += r.returncode != 0
sys.exit(1 if bad else 0)
