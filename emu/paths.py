"""Where the emulator tests find things on this machine (in place of the claude.ai sandbox's
/home/claude/sf3 paths): the repository, the SF3X build output, the Scenario 3 disc and the save states.
Environment overrides: SF3_WORK (the Work folder), SF3X_OUT (a build's out folder), SF3_DISC (the S3
disc's Track 1 .bin)."""
import os
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..'))
TOOLS = os.path.join(ROOT, 'tools')
SF3X = os.path.join(ROOT, 'patches', 'sf3x')


def main_checkout(root):
    """ROOT, or the main checkout when ROOT is a git worktree (its .git is a file 'gitdir: <main>/.git/worktrees/<name>'): the
    project's folders (Work, the discs) sit beside the main checkout, not beside a worktree in D:\\SF3Sync\\wt or Work\\tmp
    (3 Dec 2026: tools run from D: worktrees made a stray D:\\SF3Sync\\Work; jobq.resolve_work has the same rule, O79)"""
    g = os.path.join(root, '.git')
    if not os.path.isfile(g): return root
    try:
        with open(g, encoding='utf-8') as f: line = f.read().strip()
    except OSError: return root
    if not line.startswith('gitdir:'): return root
    gd = os.path.normpath(os.path.join(root, line[7:].strip()))
    main = os.path.dirname(os.path.dirname(os.path.dirname(gd)))
    return main if os.path.basename(os.path.dirname(gd)) == 'worktrees' and os.path.isdir(main) else root


HOME = main_checkout(ROOT)
WORK = os.environ.get('SF3_WORK', os.path.normpath(os.path.join(HOME, '..', '..', 'Work')))
OUT = os.environ.get('SF3X_OUT', os.path.join(WORK, 'build', 'sf3x'))
DISC = os.environ.get('SF3_DISC', os.path.normpath(os.path.join(HOME, '..', 'GS-9203_V1.001.bin')))
STATES = os.path.join(WORK, 'states')
WIZARD = os.environ.get('SF3_WIZARD', os.path.normpath(os.path.join(HOME, '..', '..', 'Translator', 'SF3Translation',
                                                                     'SF3PatchWizardV25.1')))
CROSS = os.environ.get('SH_CROSS', os.path.normpath(os.path.join(HOME, '..', '..', 'Toolchain', 'sh-gcc-14.2.0', 'sh2eb-elf',
                                                                  'bin', 'sh2eb-elf-')))
import tempfile, sys as _sys
TMP = tempfile.gettempdir()
# the interpreter funcdiff runs under (pure-Python SH-2 emulation): PyPy where installed, about 6x faster with the
# same output (5 Nov 2026: X1BTL304's 12 functions 80 s -> 13 s, logs identical); SF3_FAST_PY overrides it
_PYPY = 'P:/sf3-toolchain/pypy/pypy3.12-v8.0.1-win64/pypy3.exe'
FAST_PY = os.environ.get('SF3_FAST_PY') or (_PYPY if os.path.exists(_PYPY) else _sys.executable)

# the sandbox's RAM dumps (states/h<N>.bin, l<N>.bin) were taken in these situations; here they come from
# Beetle save states (emu/beetle.py): the owner's b10 states and a church state made by a test run
LEGACY_STATES = {
    0: os.path.join(STATES, 'GS-9203_V1.001 b10.state5'),   # Battle 2
    3: os.path.join(STATES, 'GS-9203_V1.001 b10.state3'),   # a field scene
    6: os.path.join(STATES, 'church.state'),                # a church, X024 loaded (the Promote list)
    7: os.path.join(STATES, 'GS-9203_V1.001 b10.state7'),   # HQ, the Reserves screen
}

_iso, _files = None, {}
def disc_file(name):
    """a file of the Scenario 3 disc, read from the image"""
    global _iso
    if name not in _files:
        if _iso is None:
            import sys
            sys.path.insert(0, os.path.join(TOOLS, 'disc'))
            from iso import Iso
            _iso = Iso(DISC)
            _iso._ents = {e['name']: e for e in _iso.walk()}
        e = _iso._ents.get(name)
        _files[name] = _iso.read(e['lba'], e['size']) if e else None
    return _files[name]
