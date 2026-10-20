"""Run the older SF3X emulator tests (sh2emu): python test_all.py

They were written in the claude.ai sandbox against original-disc RAM dumps; here harness.py loads the
Beetle save states named in paths.LEGACY_STATES, which hold an SF3X build, and sf3xenv.py writes this
build (paths.OUT, default Work/build/sf3x) into them. emu/test_states.py is the main regression suite."""
import subprocess, sys, os
HERE = os.path.dirname(os.path.abspath(__file__))
total = 0
for t in ('test_x002.py', 'test_build3.py', 'test_x026.py', 'test_x026_pages.py', 'test_battle.py', 'test_church.py', 'test_x044.py', 'test_save.py', 'test_friend.py', 'test_items.py', 'test_roster.py', 'test_recolour.py', 'test_objects.py', 'test_faces.py'):
    p = subprocess.run([sys.executable, t], capture_output=True, text=True, cwd=HERE, encoding='utf-8', errors='replace')
    err = p.stderr.strip().splitlines()[-1] if p.stderr.strip() else ''
    out = p.stdout + (f'\nFAIL: exit status {p.returncode}: {err}' if p.returncode else '')
    lines = out.strip().splitlines()
    fails = sum(1 for l in lines if l.startswith('FAIL') or 'mismatch' in l or 'wrong' in l)
    oks = sum(1 for l in lines if l.startswith('ok:'))
    print(f'{t:16s} {oks} ok, {fails} failed')
    for l in lines:
        if l.startswith('FAIL') or 'mismatch' in l or 'wrong' in l: print('   ', l)
    total += fails
print('TOTAL failures:', total)
