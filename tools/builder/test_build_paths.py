"""tools/build_paths.py (21 Dec 2026, sat1): the order a build's compilers are looked up in, set by set: the variable, the
install's saturn_toolchain folder (beside SF3PC_INSTALLER's folder), this PC's folders (off with SF3_NO_DEV_TOOLCHAIN=1); a set
found nowhere is a name that is no folder; recipes.build_tool_dirs and the build's own modules read the same function; the
manifest's files and the copy into an install's layout; no other file of a build names this PC's toolchain folders.

    python -I -B tools/builder/test_build_paths.py"""
import os, sys, json, shutil, tempfile, importlib, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.append(os.path.join(ROOT, 'tools'))
import build_paths as bp

VARS = ('SF3_SH2_TOOLCHAIN', 'SF3_TOOLCHAIN', 'SF3_M68K_TOOLCHAIN', 'SF3_MINGW_BIN', 'SF3PC_INSTALLER', 'SF3_NO_DEV_TOOLCHAIN')
saved = {k: os.environ.pop(k, None) for k in VARS}
tmp = tempfile.mkdtemp(prefix='build_paths_')
try:
    def touch(*p):
        f = os.path.join(tmp, *p); os.makedirs(os.path.dirname(f), exist_ok=True); open(f, 'wb').close(); return os.path.dirname(f)
    # an install: <setup>\installer (SF3PC_INSTALLER) and <setup>\saturn_toolchain\<set>\bin
    inst_sh2 = touch('setup', 'saturn_toolchain', 'sh2eb-elf', 'bin', 'sh2eb-elf-gcc' + bp.EXE)
    inst_m68k = touch('setup', 'saturn_toolchain', 'm68k-elf', 'bin', 'm68k-elf-gcc' + bp.EXE)
    inst_mingw = touch('setup', 'saturn_toolchain', 'mingw64', 'bin', bp.SETS['mingw'][1])
    os.makedirs(os.path.join(tmp, 'setup', 'installer'))
    var_sh2 = touch('var', 'sh2', 'sh2eb-elf-gcc' + bp.EXE)
    dev = {k: touch('dev', k, bp.SETS[k][1]) for k in bp.SETS}
    real_dev = dict(bp.THIS_PC)
    bp.THIS_PC.update(dev)
    try:
        # 3. this PC's folders
        assert bp.find('sh2') == (dev['sh2'], 'this PC') and bp.dirs() == dev, bp.dirs()
        # 2. the install's folder wins over this PC's
        os.environ['SF3PC_INSTALLER'] = os.path.join(tmp, 'setup', 'installer')
        assert bp.find('sh2') == (inst_sh2, 'install') and bp.find('m68k') == (inst_m68k, 'install') and bp.find('mingw') == (inst_mingw, 'install')
        # an install without a set's program: that set falls through to this PC's
        os.remove(os.path.join(inst_m68k, 'm68k-elf-gcc' + bp.EXE))
        assert bp.find('m68k') == (dev['m68k'], 'this PC'), bp.find('m68k')
        # 1. the variable wins over both; it is used as it is, also when its folder has no compiler (the tests' missing compiler)
        os.environ['SF3_SH2_TOOLCHAIN'] = var_sh2
        assert bp.find('sh2') == (var_sh2, 'variable SF3_SH2_TOOLCHAIN')
        os.environ['SF3_SH2_TOOLCHAIN'] = os.path.join(tmp, 'no_such_folder')
        assert bp.folder('sh2') == os.path.join(tmp, 'no_such_folder')
        del os.environ['SF3_SH2_TOOLCHAIN']
        os.environ['SF3_TOOLCHAIN'] = os.path.join(tmp, 'old')               # the older form: the folder above sh2eb-elf\bin
        assert bp.find('sh2') == (os.path.join(tmp, 'old', 'sh2eb-elf', 'bin'), 'variable SF3_TOOLCHAIN')
        del os.environ['SF3_TOOLCHAIN']
        # SF3_NO_DEV_TOOLCHAIN=1: this PC's folders are never used; a set found nowhere is no folder and no PATH lookup
        os.environ['SF3_NO_DEV_TOOLCHAIN'] = '1'
        assert bp.find('sh2') == (inst_sh2, 'install')
        d, w = bp.find('m68k')
        assert w == 'missing' and d == bp.MISSING('m68k') and not os.path.exists(d) and os.path.isabs(d) is False, d
        assert not os.path.isfile(os.path.join(d, 'm68k-elf-gcc' + bp.EXE))
        del os.environ['SF3PC_INSTALLER']
        assert all(bp.find(k)[1] == 'missing' for k in bp.SETS)
        assert bp.fast_work_default() == '', 'a setup build never uses this PC\'s fast work folder'
        del os.environ['SF3_NO_DEV_TOOLCHAIN']
        # recipes.build_tool_dirs reads the same function (the Build step's check and the build agree)
        import recipes
        assert recipes.build_tool_dirs() == bp.dirs(), (recipes.build_tool_dirs(), bp.dirs())
        os.environ['SF3_NO_DEV_TOOLCHAIN'] = '1'
        assert recipes.toolchain_problems({'switches': ['FIX_SND_ONE']}), 'nothing found: the Build step reports the compilers'
        del os.environ['SF3_NO_DEV_TOOLCHAIN']
    finally:
        bp.THIS_PC.clear(); bp.THIS_PC.update(real_dev)
    # the build's modules take their folders from build_paths, in a process of their own (the variables as a build sets them)
    env = {k: v for k, v in os.environ.items() if k not in VARS}
    env.update(SF3_SH2_TOOLCHAIN=var_sh2, SF3_M68K_TOOLCHAIN=os.path.join(tmp, 'm68k'), SF3_MINGW_BIN=os.path.join(tmp, 'mingw'))
    code = ('import sys; sys.path[:0] = [r"%s", r"%s", r"%s"]; import hybrid, paths_drv, paths; '
            'print(hybrid.TC); print(paths_drv.TOOLBIN); print(paths_drv.MINGW_BIN); print(paths.CROSS)') % (
        os.path.join(ROOT, 'tools', 'decomp'), os.path.join(ROOT, 'tools', 'drv68k'), os.path.join(ROOT, 'emu'))
    out = subprocess.run([sys.executable, '-I', '-B', '-c', code], env=env, capture_output=True, text=True, timeout=120)
    assert out.returncode == 0, out.stderr
    assert out.stdout.splitlines() == [var_sh2, os.path.join(tmp, 'm68k'), os.path.join(tmp, 'mingw'), os.path.join(var_sh2, 'sh2eb-elf-')], out.stdout
    # the manifest: every set has its install folder (SETS), a program folder and files with size and SHA-1; its programs are there
    m = bp.manifest()
    assert set(m['sets']) == set(bp.SETS), m['sets'].keys()
    for k, s in m['sets'].items():
        assert s['root'] == bp.SETS[k][2] and s['bin'] == bp.SETS[k][3], (k, s['root'], s['bin'])
        names = [f[0] for f in s['files']]
        assert len(names) == len(set(names)) and all(len(f) == 3 and isinstance(f[1], int) and len(f[2]) == 40 for f in s['files']), k
        assert s['bin'] + '/' + bp.SETS[k][1] in names, (k, 'its program is in the list')
    # the copy: from a folder laid out as this PC's into an install's layout, each file checked (a changed file is refused)
    src = os.path.join(tmp, 'src')
    fake = {'sets': {}}
    for k in bp.SETS:
        root = os.path.join(src, k)
        files = []
        for rel in (bp.SETS[k][3] + '/' + bp.SETS[k][1], 'lib/x.txt'):
            p = os.path.join(root, *rel.split('/')); os.makedirs(os.path.dirname(p), exist_ok=True)
            open(p, 'wb').write(rel.encode()); files.append([rel, os.path.getsize(p), bp.sha1(p)])
        fake['sets'][k] = {'root': bp.SETS[k][2], 'bin': bp.SETS[k][3], 'files': files}
        os.environ[bp.SETS[k][0]] = os.path.join(root, bp.SETS[k][3])
    real_manifest = bp.manifest
    bp.manifest = lambda: fake
    try:
        dest = os.path.join(tmp, 'setup2', 'saturn_toolchain')
        assert bp.copy(dest, out=lambda *a: None) == 6
        os.makedirs(os.path.join(tmp, 'setup2', 'installer'))
        for k in bp.SETS: del os.environ[bp.SETS[k][0]]
        os.environ['SF3PC_INSTALLER'] = os.path.join(tmp, 'setup2', 'installer'); os.environ['SF3_NO_DEV_TOOLCHAIN'] = '1'
        assert all(bp.find(k)[1] == 'install' for k in bp.SETS), {k: bp.find(k) for k in bp.SETS}
        del os.environ['SF3PC_INSTALLER'], os.environ['SF3_NO_DEV_TOOLCHAIN']
        open(os.path.join(src, 'sh2', 'lib', 'x.txt'), 'ab').write(b'!')
        os.environ['SF3_SH2_TOOLCHAIN'] = os.path.join(src, 'sh2', 'bin')
        try:
            bp.copy(os.path.join(tmp, 'setup3'), ['sh2'], out=lambda *a: None); raise AssertionError('a changed file was copied')
        except SystemExit as e:
            assert 'not the manifest' in str(e), e
        del os.environ['SF3_SH2_TOOLCHAIN']
    finally:
        bp.manifest = real_manifest
    # no other file of a build names this PC's toolchain folders (the folders' own names, as THIS_PC spells them)
    hits = []
    for sub in ('tools/builder', 'tools/decomp', 'tools/drv68k', 'tools/disc', 'tools/port', 'tools/text', 'tools/scenes'):
        for dp, dn, fn in os.walk(os.path.join(ROOT, *sub.split('/'))):
            dn[:] = [d for d in dn if d not in ('__pycache__', 'testdata', 'static', 'catalog')]
            for f in fn:
                if not f.endswith('.py') or f == os.path.basename(__file__): continue
                t = open(os.path.join(dp, f), encoding='utf-8', errors='replace').read().replace('\\\\', '/').replace('\\', '/').lower()
                if any(n in t for n in ('p:/sf3-toolchain/m68k', 'p:/sf3-toolchain/msys64', 'p:/sf3-toolchain/sh2eb-elf',
                                        'modding - sf3 project/toolchain/sh-gcc')):
                    hits.append(os.path.relpath(os.path.join(dp, f), ROOT))
    assert not hits, 'a build file names this PC\'s toolchain folders: ' + ', '.join(hits)
    # (22 Dec 2026) an export (a setup's sf3sync_src: no .git) takes its commit from its stamp and starts no git from PATH
    import recipes
    exp = os.path.join(tmp, 'export')
    os.makedirs(os.path.join(exp, 'tools', 'builder'))
    with open(os.path.join(exp, 'tools', 'builder', 'COMMIT'), 'w', encoding='ascii') as f: f.write('ab' * 20)
    started, real_run = [], subprocess.run
    subprocess.run = lambda cmd, *a, **k: (started.append(cmd), real_run(cmd, *a, **k))[1]
    try: facts = recipes.source_facts(exp)
    finally: subprocess.run = real_run
    assert (facts.get('commit'), facts.get('commit_from')) == ('ab' * 20, 'COMMIT') and not started, (facts, started)
finally:
    for k, v in saved.items():
        if v is None: os.environ.pop(k, None)
        else: os.environ[k] = v
    shutil.rmtree(tmp, ignore_errors=True)
print('OK')
