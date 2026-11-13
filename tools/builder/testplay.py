"""Test-play (docs/BUILDER_CAPABILITIES.md section 2): start the player's own emulator on a finished image, make a
temporary test copy with the Debug menu on ("Jump to a battle or scene"), and the scene list the player picks from.

The builder ships no emulator, BIOS or core: the player sets the emulator once (Settings, key 'emulator' in
app_paths) and this file builds the command line for it. Test copies are for development and checking: they live in
a temporary folder (TEST_DIR) that is cleared when the builder closes and when the next test copy is made. The
player's own image is never written to.
"""
import os, sys, re, csv, json, shutil, atexit, subprocess, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths

# kind -> label, whether the player must give a core, and whether the command line is checked against the
# emulator's own documentation ('verified') or only taken from its lineage / forum notes ('untested')
KINDS = {
    'retroarch': {'name': 'RetroArch (Beetle Saturn core)', 'core': True, 'status': 'verified',
                  'exe': 'retroarch.exe', 'form': 'retroarch.exe -L <core> <image.cue>',
                  'note': 'The usual choice. The core is the Beetle Saturn core (mednafen_saturn_libretro.dll), '
                          'from RetroArch\'s Online Updater; the Saturn BIOS goes in RetroArch\'s system folder.'},
    'mednafen': {'name': 'Mednafen', 'core': False, 'status': 'verified',
                 'exe': 'mednafen.exe', 'form': 'mednafen.exe <image.cue>',
                 'note': 'Mednafen finds the Saturn module by itself; the BIOS goes in its firmware folder.'},
    'kronos': {'name': 'Kronos', 'core': False, 'status': 'untested',
               'exe': 'kronos.exe', 'form': 'kronos.exe -i <image.cue> -a',
               'note': 'Untested: the form comes from Kronos\'s Yabause lineage (-i image, -a start at once); '
                       'its own documentation lists no command line. If it only opens its window, load the .cue from its menu.'},
    'ssf': {'name': 'SSF', 'core': False, 'status': 'untested',
            'exe': 'SSF.exe', 'form': 'SSF.exe <image.cue>',
            'note': 'Untested: users report SSF takes the .cue path as its argument, but SSF\'s own documentation '
                    'doesn\'t say so. If it only opens its window, drag the .cue onto it.'},
}


def kinds_public():
    return {k: {kk: v[kk] for kk in ('name', 'core', 'status', 'exe', 'form', 'note')} for k, v in KINDS.items()}


# ---------------------------------------------------------------------------------------------------------------
# command lines

def command(kind, exe, core, cue):
    """the argument list that starts the emulator KIND (program EXE, RetroArch's core CORE) on the image CUE"""
    if kind not in KINDS: raise ValueError(f'unknown emulator kind {kind!r}')
    if not exe: raise ValueError('The emulator\'s program isn\'t set.')
    if kind == 'retroarch':
        if not core: raise ValueError('RetroArch needs the Beetle Saturn core\'s path.')
        return [exe, '-L', core, cue]
    if kind == 'mednafen': return [exe, cue]
    if kind == 'kronos': return [exe, '-i', cue, '-a']
    return [exe, cue]                                   # ssf


def emulator_problems(em):
    """what is missing in the emulator settings EM ({kind, path, core}): [] when it can start"""
    out = []
    if not em or em.get('kind') not in KINDS: return ['Choose your emulator in Settings first.']
    if not em.get('path') or not os.path.isfile(em['path']): out.append('The emulator\'s program wasn\'t found at the path in Settings.')
    if KINDS[em['kind']]['core'] and (not em.get('core') or not os.path.isfile(em['core'])):
        out.append('The Beetle Saturn core wasn\'t found at the path in Settings.')
    return out


# ---------------------------------------------------------------------------------------------------------------
# finding RetroArch in its usual Windows places (a fixed list; never the whole disk)

def _retroarch_dirs():
    env = os.environ
    pf = [env.get('ProgramFiles'), env.get('ProgramFiles(x86)'), env.get('ProgramW6432')]
    out = [os.path.join(p, 'RetroArch') for p in pf if p]
    out += [os.path.join(p, 'RetroArch-Win64') for p in pf if p]
    out += [os.path.join(p, 'Steam', 'steamapps', 'common', 'RetroArch') for p in pf if p]
    for r in ('C:\\', 'D:\\'):
        out += [os.path.join(r, 'RetroArch'), os.path.join(r, 'RetroArch-Win64')]
    for base in (env.get('APPDATA'), env.get('LOCALAPPDATA')):
        if base: out += [os.path.join(base, 'RetroArch'), os.path.join(base, 'Programs', 'RetroArch')]
    home = os.path.expanduser('~')
    out += [os.path.join(home, 'RetroArch'), os.path.join(home, 'RetroArch-Win64'), os.path.join(home, 'Documents', 'RetroArch')]
    return out


def detect_retroarch(dirs=None):
    """{found, path, core, cores_dir}: RetroArch's program and the Beetle Saturn core, from the usual places and PATH"""
    seen = set()
    cand = []
    for d in (dirs if dirs is not None else _retroarch_dirs()):
        if d and d not in seen: seen.add(d); cand.append(d)
    w = shutil.which('retroarch') if dirs is None else None
    if w: cand.insert(0, os.path.dirname(w))
    for d in cand:
        exe = os.path.join(d, 'retroarch.exe')
        if os.path.isfile(exe):
            core = ''
            for cd in (os.path.join(d, 'cores'), os.path.join(os.environ.get('APPDATA') or '', 'RetroArch', 'cores')):
                for n in ('mednafen_saturn_libretro.dll',):
                    if os.path.isfile(os.path.join(cd, n)): core = os.path.join(cd, n); break
                if core: break
            return {'found': True, 'path': exe, 'core': core, 'folder': d}
    return {'found': False, 'path': '', 'core': '', 'folder': ''}


# ---------------------------------------------------------------------------------------------------------------
# starting the emulator

def play(em, cue, launcher=None):
    """starts the emulator on CUE; returns {ok, command, status, message}. LAUNCHER(cmd, cwd) is the test hook."""
    probs = emulator_problems(em)
    if probs: return {'ok': False, 'message': ' '.join(probs)}
    if not (cue and cue.lower().endswith('.cue') and os.path.isfile(cue)):
        return {'ok': False, 'message': 'That image\'s .cue file isn\'t there any more.'}
    cmd = command(em['kind'], em['path'], em.get('core', ''), cue)
    k = KINDS[em['kind']]
    (launcher or _launch)(cmd, os.path.dirname(em['path']))
    msg = f'Started {k["name"]}.' + (' This command line is untested for this emulator.' if k['status'] == 'untested' else '')
    return {'ok': True, 'command': cmd, 'status': k['status'], 'message': msg}


def _launch(cmd, cwd):
    flags = (subprocess.DETACHED_PROCESS | subprocess.CREATE_NEW_PROCESS_GROUP) if os.name == 'nt' else 0
    subprocess.Popen(cmd, cwd=cwd, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                     creationflags=flags, close_fds=True)


# ---------------------------------------------------------------------------------------------------------------
# the test copy (Debug menu on)

def test_dir():
    return os.environ.get('SF3SYNC_TEST_DIR') or os.path.join(tempfile.gettempdir(), 'sf3sync-builder-test')


def clear_test_dir():
    """removes the temporary test folder; returns True when it is gone (an emulator still holding a copy open blocks it)"""
    d = test_dir()
    if os.path.isdir(d): shutil.rmtree(d, ignore_errors=True)
    return not os.path.isdir(d)


atexit.register(clear_test_dir)

# the debug byte is set in 1ST's main (docs/DEBUG_FUNCTIONS.md #1). The decomp's 1ST: "mov #0,r1" before the loop that
# clears the work RAM (its value is what the loop fills with and what the three debug bytes are given). The original
# 1ST: "mov #0" at two fixed places (S3 and the PD 0xC1B0/0xC1BC, S1 0xC770/0xC77C, S2 0xC580/0xC58C or 0xC818/0xC824).
_DECOMP = re.compile(rb'\xe1\x00..\x42\x10\x23\x10\x8f\xfc', re.S)
_ORIG = [(0xC1B0, 0xC1BC), (0xC770, 0xC77C), (0xC580, 0xC58C), (0xC818, 0xC824)]


def patch_1st(data):
    """(patched bytes, how) with debug mode switched on in 1ST.BIN's bytes DATA; ValueError when 1ST is not one this knows"""
    b = bytearray(data)
    for lo, hi in ((0xC100, 0xC300),):
        m = [x for x in _DECOMP.finditer(bytes(b[lo:hi]))]
        if len(m) == 1:
            b[lo + m[0].start() + 1] = 1
            return bytes(b), 'the rebuilt game\'s start-up'
    for a, c in _ORIG:
        if len(b) > c + 1 and b[a:a + 2] == b'\xe3\x00' and b[c:c + 2] == b'\xe2\x00':
            b[a + 1] = 1; b[c + 1] = 1
            return bytes(b), 'the original start-up'
        if len(b) > c + 1 and b[a:a + 2] == b'\xe3\x01' and b[c:c + 2] == b'\xe2\x01':
            return bytes(b), 'already on'
    raise ValueError('This image\'s start-up code isn\'t one the builder knows how to switch the Debug menu on in.')


def _build_disc():
    if not app_paths.REPO: raise RuntimeError('Test copies need the SF3Sync project folder.')
    d = os.path.join(app_paths.REPO, 'tools', 'disc')
    if d not in sys.path: sys.path.insert(0, d)
    import build_disc, iso
    return build_disc, iso


def make_test_copy(cue):
    """a copy of the image CUE with the Debug menu on, in the temporary test folder; returns {ok, image, record, how}.
    The original's files are only read."""
    if not (cue.lower().endswith('.cue') and os.path.isfile(cue)): return {'ok': False, 'message': 'That image\'s .cue file isn\'t there.'}
    try: bd, iso = _build_disc()
    except RuntimeError as e: return {'ok': False, 'message': str(e)}
    clear_test_dir()
    base = os.path.splitext(os.path.basename(cue))[0]
    out_dir = test_dir()
    os.makedirs(out_dir, exist_ok=True)
    try:
        t1 = bd.parse_cue(cue)[0]['file']
        im = iso.Iso(t1)
        f = [e for e in im.walk() if e['name'].upper() == '1ST.BIN']
        if not f: return {'ok': False, 'message': 'This image has no 1ST.BIN: it isn\'t a Shining Force III disc.'}
        data = im.read(f[0]['lba'], f[0]['size'])
        im.f.close()
        patched, how = patch_1st(data)
        tmp = os.path.join(out_dir, '1ST.BIN')
        with open(tmp, 'wb') as fh: fh.write(patched)
        prefix = os.path.join(out_dir, base + ' (test, Debug menu)')
        bd.build(cue, prefix, {'1ST.BIN': tmp}, {}, repack=False)
        os.remove(tmp)
    except ValueError as e:
        return {'ok': False, 'message': str(e)}
    except SystemExit as e:
        return {'ok': False, 'message': f'The copy couldn\'t be made: {e}'}
    rec = _write_test_record(cue, prefix)
    return {'ok': True, 'image': prefix + '.cue', 'record': rec, 'how': how, 'folder': out_dir}


def _write_test_record(src_cue, prefix):
    """the test copy's build record: the original's, with the Debug menu among its mods"""
    src = os.path.splitext(src_cue)[0] + '.sf3sync.json'
    try: rec = json.load(open(src, encoding='utf-8'))
    except (OSError, ValueError): rec = {'format': 1, 'template': None, 'mods': [], 'switches': [], 'settings': {}}
    rec['image'] = os.path.basename(prefix) + '.cue'
    rec['mods'] = sorted(set(rec.get('mods') or []) | {'debug-menu'})
    rec['test_copy_of'] = os.path.basename(src_cue)
    rec['test_copy'] = True
    p = prefix + '.sf3sync.json'
    with open(p, 'w', encoding='utf-8', newline='\n') as f: json.dump(rec, f, indent=1)
    return p


# ---------------------------------------------------------------------------------------------------------------
# the scene list

def scene_list(discs):
    """[{disc, scene, hex, place, battle, file, label}] for the scenarios in DISCS, from Work/data/<disc>/scenes.csv.
    SCENE is the row number the debug menu's Scn tool counts; a row with a battle id is a battle"""
    out = []
    if not app_paths.WORK: return out
    multi = len(discs) > 1
    for d in discs:
        p = os.path.join(app_paths.WORK, 'data', d, 'scenes.csv')
        if not os.path.isfile(p): continue
        for r in csv.DictReader(open(p, encoding='utf-8-sig', newline='')):
            try: n = int(r['row'])
            except (KeyError, ValueError): continue
            bat = int(r.get('battle') or '0', 0)
            place = r.get('place') or ''
            kind = f'battle {bat}' if bat else 'scene'
            out.append({'disc': d, 'scene': n, 'hex': f'0x{n:X}', 'place': place, 'battle': bat, 'file': r.get('x1_name', ''),
                        'label': f'{d} {kind}, {place}' if bat else f'{d} {place}'})
    return out


HOW_TO = [
    'Start a new game or load a save, until you can walk around on the field (or are in a battle).',
    'Press Start. The Debug menu opens in place of the options window (in a battle, press Cancel first to get the free cursor).',
    'Choose Scn. Left and Right change the scene number by 1, L and R by 5; Up and Down switch between scene and entry; A goes there.',
]
