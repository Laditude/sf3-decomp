"""Run every SF3X emulator test (needs a fresh build in patches/sf3x/out).

These tests (harness.py, sf3xenv.py) still read the claude.ai sandbox's RAM dumps
(/home/claude/sf3/states/h<N>.bin, l<N>.bin), which this machine doesn't have, so they don't run here.
Newer checks load Beetle save states instead (beetle.py): church_check.py, ai_turn.py."""
import subprocess, sys
total = 0
for t in ('test_x002.py', 'test_build3.py', 'test_x026.py', 'test_x026_pages.py', 'test_battle.py', 'test_church.py', 'test_x044.py', 'test_save.py', 'test_friend.py', 'test_items.py', 'test_roster.py', 'test_recolour.py', 'test_objects.py', 'test_faces.py'):
    out = subprocess.run([sys.executable, t], capture_output=True, text=True, cwd='/home/claude/sf3/emu').stdout
    lines = out.strip().splitlines()
    fails = sum(1 for l in lines if l.startswith('FAIL') or 'mismatch' in l or 'wrong' in l)
    oks = sum(1 for l in lines if l.startswith('ok:'))
    print(f'{t:16s} {oks} ok, {fails} failed')
    for l in lines:
        if l.startswith('FAIL') or 'mismatch' in l or 'wrong' in l: print('   ', l)
    total += fails
print('TOTAL failures:', total)
