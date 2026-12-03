"""inputs_hash of every unit (module, scene, effect) is equal from two checkouts of one commit: independent of the checkout
path and of the line endings core.autocrlf gives it.  python -I tools/decomp/test_codespace_hash.py [OTHER_CHECKOUT]
(default OTHER: the first `git worktree list` entry, i.e. the main checkout; run it from a worktree)"""
import os, sys, subprocess, importlib.util

mine = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))


def load(root, tag):
    """THIS checkout's codespace.py run as if it lived in ROOT (so the code under test is hashed over both trees)"""
    f = os.path.join(root, 'tools', 'decomp', 'codespace.py')
    sys.path.insert(0, os.path.join(root, 'tools', 'decomp'))
    src = open(os.path.join(mine, 'tools', 'decomp', 'codespace.py'), encoding='utf-8').read()
    m = type(sys)('cs_' + tag); m.__file__ = f
    exec(compile(src, f, 'exec'), m.__dict__); return m


other = sys.argv[1] if len(sys.argv) > 1 else subprocess.check_output(
    ['git', '-C', mine, 'worktree', 'list', '--porcelain'], text=True).split('\n')[0].split(' ', 1)[1]
other = os.path.normpath(other)
assert other.lower() != mine.lower(), 'run from a worktree, or pass a second checkout'
a, b = load(mine, 'a'), load(other, 'b')
units = a.load()['units']
for u, rec in units.items():
    assert a.inputs_hash(u, rec['kind']) == b.inputs_hash(u, rec['kind']), (u, rec['kind'])
assert {r['kind'] for r in units.values()} >= {'module', 'scene', 'effect'}
print('OK', len(units), 'units')
