"""boot_check.emulator_files (22 Dec 2026, xqc1; PC Native's acceptance finding 1): where the quick check takes its core and
BIOS. Fake folders, each laid out like RetroArch (retroarch.exe, cores\\, system\\, retroarch.cfg); no emulator runs.
  - the developer case: this PC's folder (build_paths.EMU['official_core'], pointed at a fake one here);
  - SF3_NO_DEV_TOOLCHAIN=1 with an emulator set in Settings, and with only detect_retroarch;
  - no core (none, or not Beetle Saturn); no BIOS; retroarch.cfg's system_directory;
  - the BIOS file by the image's region (its IP's area symbols);
  - the player's system folder given to the core is a temporary copy of just the BIOS file;
  - the command line's answer without a core (FAIL line, exit 2), with nothing of this PC's set.
In every NO_DEV case nothing under the developer folder (the fake one, and this PC's real one) is opened, listed or looked at.

    python -I -B tools/builder/test_boot_check_files.py"""
import os, sys, json, shutil, tempfile, subprocess
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
tmp = tempfile.mkdtemp(prefix='bootfiles_', dir=os.environ.get('TMP'))
os.environ['SF3SYNC_BUILDER_DATA'] = os.path.join(tmp, 'data')
saved_nodev = os.environ.pop('SF3_NO_DEV_TOOLCHAIN', None)
import boot_check as bc, testplay, build_paths

REAL_DEV = os.path.normcase(os.path.normpath(os.path.dirname(build_paths.EMU['official_core'])))


def mk(*p, data=b''):
    f = os.path.join(tmp, *p); os.makedirs(os.path.dirname(f), exist_ok=True)
    with open(f, 'wb') as fh: fh.write(data)
    return f


def image(name, areas):
    """a two-file image whose first sector is a Saturn IP with these area symbols (MODE1/2352)"""
    ip = bytearray(0x100); ip[0:16] = b'SEGA SEGASATURN '; ip[0x40:0x50] = areas.ljust(16).encode()
    t1 = mk('img', name + ' (Track 1).bin', data=bytes(16) + bytes(ip) + bytes(2352 - 16 - 0x100))
    cue = mk('img', name + '.cue', data=f'FILE "{os.path.basename(t1)}" BINARY\n  TRACK 01 MODE1/2352\n    INDEX 01 00:00:00\n'.encode())
    return cue


def retroarch(name, bios=('mpr-17933.bin',), core='mednafen_saturn_libretro.dll', cfg=None, sysdir='system'):
    exe = mk(name, 'retroarch.exe')
    c = mk(name, 'cores', core) if core else ''
    for b in bios: mk(name, sysdir, b, data=b'\x5a' * 16)
    if cfg is not None: mk(name, 'retroarch.cfg', data=cfg.encode())
    return exe, c, os.path.join(tmp, name)


# a fake developer folder in build_paths.EMU (restored at the end)
dev_core = mk('dev', 'libretro', 'mednafen_saturn_libretro.dll'); mk('dev', 'libretro', 'system', 'mpr-17933.bin')
DEV = os.path.normcase(os.path.normpath(os.path.dirname(dev_core)))
real_official = build_paths.EMU['official_core']
build_paths.EMU['official_core'] = dev_core.replace('\\', '/')

# what was looked at: an audit hook (open, listdir, scandir...) and the stat-like calls (isfile etc. on Windows bypass os.stat)
seen = []
def _note(p):
    try: seen.append(os.path.normcase(os.path.normpath(os.fspath(p))))
    except TypeError: pass
def hook(ev, args):
    if ev in ('open', 'os.listdir', 'os.scandir', 'os.chdir', 'os.walk') and args and isinstance(args[0], (str, bytes, os.PathLike)):
        _note(args[0] if not isinstance(args[0], bytes) else args[0].decode('latin1'))
sys.addaudithook(hook)
for mod, names in ((os.path, ('isfile', 'isdir', 'exists', 'getsize')), (os, ('stat', 'lstat'))):
    for n in names:
        f = getattr(mod, n)
        def w(p, *a, _f=f, **k):
            _note(p); return _f(p, *a, **k)
        setattr(mod, n, w)


def touched_dev():
    return [p for p in seen if p.startswith(DEV) or p.startswith(REAL_DEV)]


# detect_retroarch only ever sees the folders a case gives it
real_detect = testplay.detect_retroarch
detect_dirs = []
testplay.detect_retroarch = lambda dirs=None: real_detect(list(detect_dirs))
os.environ['APPDATA'] = os.path.join(tmp, 'appdata')        # detect_retroarch's second core folder

us = image('us', 'JTUBKAEL')
jp = image('jp', 'J')
try:
    # the region: the BIOS file Beetle loads
    assert bc.image_areas(us).startswith('JTUBKAEL'), bc.image_areas(us)
    assert bc.bios_for(us) == 'mpr-17933.bin' and bc.bios_for(jp) == 'sega_101.bin'
    assert bc.bios_for(image('eu', 'E')) == 'mpr-17933.bin' and bc.bios_for(image('asia', 'T')) == 'sega_101.bin'
    assert bc.bios_for(mk('img', 'none.cue')) == 'mpr-17933.bin'      # unreadable: Beetle's fallback region (North America)

    # 1. the developer case: as before
    f = bc.emulator_files(us, {'emulator': {}})
    assert f['ok'] and f['source'] == 'developer' and f['core'] == build_paths.EMU['official_core'], f
    assert os.path.normcase(os.path.normpath(f['system'])) == os.path.join(DEV, 'system'), f
    assert bc.check_files(f, os.path.join(tmp, 'run0')) == (f['core'], f['system'])    # no copy for this PC's folder

    # the developer folder missing (a player's PC without the variable): the player's RetroArch
    build_paths.EMU['official_core'] = os.path.join(tmp, 'nodev', 'mednafen_saturn_libretro.dll')
    exe, core, ra = retroarch('RA1')
    f = bc.emulator_files(us, {'emulator': {'kind': 'retroarch', 'path': exe, 'core': core}})
    assert f['ok'] and f['source'] == 'player' and f['core'] == core, f
    build_paths.EMU['official_core'] = dev_core.replace('\\', '/')

    assert touched_dev(), 'the watch did not see the developer case look at its folder'    # the watch works
    os.environ['SF3_NO_DEV_TOOLCHAIN'] = '1'
    seen.clear()

    # 2. NO_DEV, an emulator set in Settings
    f = bc.emulator_files(us, {'emulator': {'kind': 'retroarch', 'path': exe, 'core': core}})
    assert f['ok'] and f['source'] == 'player' and f['core'] == core and f['system'] == os.path.join(ra, 'system'), f
    run = os.path.join(tmp, 'run1'); os.makedirs(run)
    c2, s2 = bc.check_files(f, run)
    assert c2 == core and s2 == os.path.join(run, 'system') and os.listdir(s2) == ['mpr-17933.bin'], (c2, s2)
    # a JP image needs the other file, which RA1 lacks
    f = bc.emulator_files(jp, {'emulator': {'kind': 'retroarch', 'path': exe, 'core': core}})
    assert not f['ok'] and 'sega_101.bin' in f['message'] and os.path.join(ra, 'system') in f['message'], f

    # 3. NO_DEV, only detect_retroarch (no emulator set, or another kind set)
    exe3, core3, ra3 = retroarch('RA3', bios=('mpr-17933.bin', 'sega_101.bin'))
    detect_dirs[:] = [os.path.join(tmp, 'nowhere'), ra3]
    for st in ({}, {'emulator': {'kind': 'mednafen', 'path': exe}}):
        f = bc.emulator_files(jp, st)
        assert f['ok'] and f['core'] == core3 and f['bios'] == 'sega_101.bin' and f['system'] == os.path.join(ra3, 'system'), f
    detect_dirs[:] = []

    # 4. no core: nothing set and nothing found; a set core that is not Beetle Saturn; a set core that is gone
    want = bc.wording.t('msg.check.needs_beetle_core', bios='mpr-17933.bin')
    exe4, core4, ra4 = retroarch('RA4', core='yabasanshiro_libretro.dll')
    for st in ({}, {'emulator': {'kind': 'retroarch', 'path': exe4, 'core': core4}},
               {'emulator': {'kind': 'retroarch', 'path': exe, 'core': os.path.join(ra, 'cores', 'gone_saturn_libretro.dll')}}):
        f = bc.emulator_files(us, st)
        assert not f['ok'] and f['message'] == want, f
    assert 'Beetle Saturn' in want and 'mpr-17933.bin' in want and 'Settings' in want, want

    # 5. no BIOS
    exe5, core5, ra5 = retroarch('RA5', bios=())
    f = bc.emulator_files(us, {'emulator': {'kind': 'retroarch', 'path': exe5, 'core': core5}})
    assert not f['ok'] and f['message'] == bc.wording.t('msg.check.needs_bios', bios='mpr-17933.bin',
                                                         folder=os.path.join(ra5, 'system')), f

    # 6. retroarch.cfg's system_directory: absolute, ':' (RetroArch's own folder), "default"
    bios_dir = os.path.dirname(mk('elsewhere', 'bios', 'mpr-17933.bin'))
    exe6, core6, ra6 = retroarch('RA6', bios=(), cfg=f'video_driver = "gl"\nsystem_directory = "{bios_dir}"\n')
    f = bc.emulator_files(us, {'emulator': {'kind': 'retroarch', 'path': exe6, 'core': core6}})
    assert f['ok'] and f['system'] == bios_dir, f
    exe7, core7, ra7 = retroarch('RA7', sysdir='firmware', cfg='system_directory = ":\\firmware"\n')
    f = bc.emulator_files(us, {'emulator': {'kind': 'retroarch', 'path': exe7, 'core': core7}})
    assert f['ok'] and f['system'] == os.path.join(ra7, 'firmware'), f
    exe8, core8, ra8 = retroarch('RA8', cfg='system_directory = "default"\n')
    f = bc.emulator_files(us, {'emulator': {'kind': 'retroarch', 'path': exe8, 'core': core8}})
    assert f['ok'] and f['system'] == os.path.join(ra8, 'system'), f
    # set but without the BIOS there: the message names the cfg's folder
    exe9, core9, ra9 = retroarch('RA9', cfg=f'system_directory = "{os.path.join(tmp, "emptybios")}"\n')
    f = bc.emulator_files(us, {'emulator': {'kind': 'retroarch', 'path': exe9, 'core': core9}})
    assert not f['ok'] and os.path.join(tmp, 'emptybios') in f['message'], f

    # nothing of the developer folder was looked at in the NO_DEV cases
    assert seen, 'the watch saw nothing'
    assert not touched_dev(), touched_dev()

    # the command line: NO_DEV, no emulator set and nothing to detect (a fresh environment) -> the plain message, exit 2
    env = {k: v for k, v in os.environ.items() if k.upper() in ('SYSTEMROOT', 'WINDIR', 'PATH', 'TMP', 'TEMP', 'SF3_NO_DEV_TOOLCHAIN', 'SF3SYNC_BUILDER_DATA')}
    for k in ('APPDATA', 'LOCALAPPDATA', 'USERPROFILE', 'ProgramFiles', 'ProgramFiles(x86)', 'ProgramW6432'): env[k] = os.path.join(tmp, 'empty', k)
    env['PATH'] = os.path.join(os.environ.get('SYSTEMROOT', r'C:\Windows'), 'System32')
    r = subprocess.run([sys.executable, '-I', '-B', os.path.join(HERE, 'boot_check.py'), us], capture_output=True, text=True, env=env, timeout=120)
    assert r.returncode == 2 and r.stdout.strip() == 'FAIL: ' + want, (r.returncode, r.stdout, r.stderr)
finally:
    build_paths.EMU['official_core'] = real_official
    testplay.detect_retroarch = real_detect
    if saved_nodev is None: os.environ.pop('SF3_NO_DEV_TOOLCHAIN', None)
    else: os.environ['SF3_NO_DEV_TOOLCHAIN'] = saved_nodev
    shutil.rmtree(tmp, ignore_errors=True)
print('OK: boot_check.emulator_files (developer, NO_DEV set/detected, no core, no BIOS, system_directory, region)')
