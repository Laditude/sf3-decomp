"""Where a build finds its programs, and this PC's folders (21 Dec 2026, sat1; SF3PC's decision A2: the PC setup builds Saturn
images too). THE ONE PLACE: every compiler and tool a Saturn image build runs is looked up here, and no other file of a build
names a folder of this machine.

The sets (each set's files: tools/saturn_toolchain.json, the list a setup copies; `copy` below):
  sh2    the SH-2 GCC 14.2.0 and binutils 2.43 (sh2eb-elf-*): the game's code. The folder of sh2eb-elf-gcc.
  m68k   the 68000 GCC 14.2.0 and binutils 2.43 (m68k-elf-*; tools/drv68k/build_toolchain.sh): the sound driver (the FIX_SND_
         switches). The folder of m68k-elf-gcc.
  mingw  the MinGW-w64 runtime DLLs the m68k-elf programs load (the build puts this folder first on their PATH).

Each set is looked for in this order; the first place that names it wins:
  1. its environment variable: SF3_SH2_TOOLCHAIN (the sh2eb-elf-* folder; SF3_TOOLCHAIN, the older form, names the folder
     above sh2eb-elf\\bin), SF3_M68K_TOOLCHAIN, SF3_MINGW_BIN. A variable that is set is used as it is, also when its folder
     holds no compiler: a test points one at a missing folder, and the build then reports the compiler missing.
  2. the toolchain folder of an install: <the setup folder>\\saturn_toolchain\\<the set's folder, INSTALL below>, where the
     setup folder is the one above SF3PC_INSTALLER (SF3PC's front door sets SF3PC_INSTALLER to the setup's installer folder).
     Used when the folder holds the set's program.
  3. this PC's folders (THIS_PC below: the developer's computer, the folders the build used before 21 Dec 2026), when they hold
     the set's program. SF3_NO_DEV_TOOLCHAIN=1 turns this step off: a build then sees only the toolchain named in 1 or 2.
When no place has a set, its folder is a name that is no folder (MISSING): the Build step's check (tools/builder/recipes.py
toolchain_problems) reports it, and a program is never taken from the PATH instead.

    python -I tools/build_paths.py [--json]                 each set's folder and the step it came from
    python -I tools/build_paths.py copy DEST [--from-this-pc] [--sets sh2,m68k,mingw]
        the manifest's files into DEST (DEST\\sh2eb-elf\\..., DEST\\m68k-elf\\..., DEST\\mingw64\\...: the layout of step 2), each
        file's size and SHA-1 checked; read from each set's folder as resolved here (--from-this-pc: from THIS_PC only)
"""
import os, sys, json, hashlib, shutil

HERE = os.path.dirname(os.path.abspath(__file__))
EXE = '.exe' if os.name == 'nt' else ''
MANIFEST = os.path.join(HERE, 'saturn_toolchain.json')
INSTALL_DIR = 'saturn_toolchain'                    # the toolchain folder in a setup folder (beside sf3pc-launcher.exe)
NO_DEV = 'SF3_NO_DEV_TOOLCHAIN'

# set: (its variable, the program that says the set is there, the set's root folder inside INSTALL_DIR, its program folder below that root)
SETS = {
    'sh2': ('SF3_SH2_TOOLCHAIN', 'sh2eb-elf-gcc' + EXE, 'sh2eb-elf', 'bin'),
    'm68k': ('SF3_M68K_TOOLCHAIN', 'm68k-elf-gcc' + EXE, 'm68k-elf', 'bin'),
    'mingw': ('SF3_MINGW_BIN', 'libwinpthread-1.dll', 'mingw64', 'bin'),
}

# ---- this PC's folders (the developer's computer). The only place a build names them.
THIS_PC = {
    'sh2': r'P:\sf3-toolchain\sh2eb-elf-14.2.0\bin',                                        # (tools/build_toolchain_sh2.sh's install: 22 Dec 2026)
    'm68k': r'P:\sf3-toolchain\m68k-elf-14.2.0-stripped\bin',                               # (build_toolchain.sh's install, its 13 files stripped: 22 Dec 2026)
    'mingw': r'P:\sf3-toolchain\msys64\mingw64\bin',                                        # (MSYS2's mingw64 runtime)
}
FAST_WORK = r'D:\SF3Sync\build_work'      # a build's temporary work folder on the fast disk (recipes.fast_work_root: used when D:\SF3Sync is there)
DEV_SCRATCH = 'D:/SF3Sync/tmp'             # the developer tools' scratch on the fast disk (dev_scratch: used when D:/SF3Sync is there)
PYPY = r'P:\sf3-toolchain\pypy\pypy3.12-v8.0.1-win64\pypy3.exe'    # funcdiff's faster interpreter (emu/paths.py FAST_PY; tests only)
# this PC's emulator files: the trace and check tools' (emu/classify_trace.py, which the relink imports for its UNUSED list);
# no image build opens them
EMU = {
    'reads_core': 'P:/sf3-toolchain/beetle-saturn-reads/mednafen_saturn_reads_libretro.dll',     # the core with the read log
    'official_core': 'P:/Projects/Modding - SF3 Project/Toolchain/libretro/mednafen_saturn_libretro.dll',
    'play_states': 'E:/RetroArch-Win64/states/Beetle Saturn',                                     # RetroArch's own save states (read only)
}


def MISSING(name):
    return f'<{name}: no toolchain found ({SETS[name][0]}, {INSTALL_DIR}, this PC)>'


def _flag(v):
    return (v or '').strip().lower() not in ('', '0', 'false', 'no')


def install_root():
    """the install's toolchain folder (<the folder above SF3PC_INSTALLER>\\saturn_toolchain), or None when SF3PC_INSTALLER is not set"""
    inst = os.environ.get('SF3PC_INSTALLER', '').strip().strip('"')
    return os.path.join(os.path.dirname(os.path.abspath(inst)), INSTALL_DIR) if inst else None


def find(name):
    """(the set's program folder, the step it came from: 'variable NAME', 'install', 'this PC' or 'missing')"""
    var, prog, root, sub = SETS[name]
    v = os.environ.get(var, '').strip().strip('"')
    if v: return os.path.normpath(v), 'variable ' + var
    if name == 'sh2':
        old = os.environ.get('SF3_TOOLCHAIN', '').strip().strip('"')
        if old: return os.path.normpath(os.path.join(old, 'sh2eb-elf', 'bin')), 'variable SF3_TOOLCHAIN'
    ir = install_root()
    if ir:
        d = os.path.join(ir, root, sub)
        if os.path.isfile(os.path.join(d, prog)): return d, 'install'
    if not _flag(os.environ.get(NO_DEV)):
        d = THIS_PC[name]
        if os.path.isfile(os.path.join(d, prog)): return d, 'this PC'
    return MISSING(name), 'missing'


def folder(name):
    """the folder of the set's programs (sh2: sh2eb-elf-*, m68k: m68k-elf-*, mingw: the DLLs)"""
    return find(name)[0]


def dirs():
    """{'sh2': ..., 'm68k': ..., 'mingw': ...}: each set's folder (recipes.build_tool_dirs)"""
    return {k: folder(k) for k in SETS}


def fast_work_default():
    """this PC's fast work folder for builds, '' on a computer without its parent folder (never a player's D: drive), and ''
    with SF3_NO_DEV_TOOLCHAIN=1 (22 Dec 2026, PC Native's finding: a setup's build on this PC used, and cleaned stale folders
    in, the decomp's own D:\\SF3Sync\\build_work; with the variable a build sees nothing of this PC's, as on a player's)"""
    if os.environ.get(NO_DEV) == '1': return ''
    return FAST_WORK if os.path.isdir(os.path.dirname(FAST_WORK)) else ''


def dev_scratch(name):
    """DEV_SCRATCH/NAME, '' on a computer without its parent folder (codespace.py's measurements, patch_view.py prove)"""
    return DEV_SCRATCH + '/' + name if os.path.isdir(os.path.dirname(DEV_SCRATCH)) else ''


def pypy():
    """this PC's PyPy when it is there, else None"""
    return PYPY if os.path.exists(PYPY) else None


def sha1(p):
    h = hashlib.sha1()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 20), b''): h.update(b)
    return h.hexdigest()


def manifest():
    with open(MANIFEST, encoding='utf-8') as f: return json.load(f)


def copy(dest, sets=None, this_pc=False, out=print):
    """the manifest's files of SETS into DEST in the install's layout (step 2); each file's size and SHA-1 checked against the
    manifest. Returns the number of files; raises SystemExit naming the first file that is missing or different."""
    m = manifest()
    n = 0
    for name in sets or list(SETS):
        s = m['sets'][name]
        src_bin = THIS_PC[name] if this_pc else folder(name)
        src_root = os.path.normpath(os.path.join(src_bin, *(['..'] * len(s['bin'].split('/'))))) if s['bin'] else src_bin
        dst_root = os.path.join(dest, s['root'])
        for rel, size, digest in s['files']:
            src = os.path.join(src_root, *rel.split('/'))
            dst = os.path.join(dst_root, *rel.split('/'))
            if not os.path.isfile(src): raise SystemExit(f'{name}: {src} is missing')
            if os.path.getsize(src) != size or sha1(src) != digest:
                raise SystemExit(f'{name}: {src} is not the manifest\'s file (size or SHA-1)')
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copyfile(src, dst)
            n += 1
        out(f'{name}: {len(s["files"])} files from {src_root} into {dst_root}')
    return n


def main(argv):
    if argv[:1] == ['copy']:
        import argparse
        ap = argparse.ArgumentParser(prog='build_paths.py copy')
        ap.add_argument('dest'); ap.add_argument('--from-this-pc', action='store_true'); ap.add_argument('--sets')
        a = ap.parse_args(argv[1:])
        n = copy(a.dest, a.sets.split(',') if a.sets else None, a.from_this_pc)
        print(f'{n} files copied')
        return 0
    got = {k: find(k) for k in SETS}
    if '--json' in argv:
        print(json.dumps({k: {'folder': d, 'from': w} for k, (d, w) in got.items()}, indent=1))
    else:
        for k, (d, w) in got.items(): print(f'{k:6} {w:28} {d}')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
