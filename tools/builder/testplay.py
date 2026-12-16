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
import wording

# kind -> label, whether the player must give a core, and whether the command line is checked against the
# emulator's own documentation ('verified') or only taken from its lineage / forum notes ('untested')
KINDS = {      # the name and note of each are emulator.<kind>.name and .note in wording.xlsx
    'retroarch': wording.Record('emulator.retroarch.', ('name', 'note'), {'core': True, 'status': 'verified',
                                'exe': 'retroarch.exe', 'form': 'retroarch.exe -L <core> <image.cue>'}),
    'mednafen': wording.Record('emulator.mednafen.', ('name', 'note'), {'core': False, 'status': 'verified',
                               'exe': 'mednafen.exe', 'form': 'mednafen.exe <image.cue>'}),
    'kronos': wording.Record('emulator.kronos.', ('name', 'note'), {'core': False, 'status': 'untested',
                             'exe': 'kronos.exe', 'form': 'kronos.exe -i <image.cue> -a'}),
    'ssf': wording.Record('emulator.ssf.', ('name', 'note'), {'core': False, 'status': 'untested',
                          'exe': 'SSF.exe', 'form': 'SSF.exe <image.cue>'}),
}


def kinds_public():
    return {k: {kk: v[kk] for kk in ('name', 'core', 'status', 'exe', 'form', 'note')} for k, v in KINDS.items()}


# ---------------------------------------------------------------------------------------------------------------
# command lines

def command(kind, exe, core, cue):
    """the argument list that starts the emulator KIND (program EXE, RetroArch's core CORE) on the image CUE"""
    if kind not in KINDS: raise ValueError(f'unknown emulator kind {kind!r}')
    if not exe: raise ValueError(wording.t('msg.testplay.the_emulator_s_program_isn_t'))
    if kind == 'retroarch':
        if not core: raise ValueError(wording.t('msg.testplay.retroarch_needs_the_beetle_saturn_core'))
        return [exe, '-L', core, cue]
    if kind == 'mednafen': return [exe, cue]
    if kind == 'kronos': return [exe, '-i', cue, '-a']
    return [exe, cue]                                   # ssf


def emulator_problems(em):
    """what is missing in the emulator settings EM ({kind, path, core}): [] when it can start"""
    out = []
    if not em or em.get('kind') not in KINDS: return [wording.t('msg.testplay.choose_your_emulator_in_settings_first')]
    if not em.get('path') or not os.path.isfile(em['path']): out.append(wording.t('msg.testplay.the_emulator_s_program_wasn_t'))
    if KINDS[em['kind']]['core'] and (not em.get('core') or not os.path.isfile(em['core'])):
        out.append(wording.t('msg.testplay.the_beetle_saturn_core_wasn_t'))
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
        return {'ok': False, 'message': wording.t('msg.testplay.that_image_s_cue_file_isn')}
    cmd = command(em['kind'], em['path'], em.get('core', ''), cue)
    k = KINDS[em['kind']]
    (launcher or _launch)(cmd, os.path.dirname(em['path']))
    msg = wording.t('msg.testplay.started_name_value', name=k["name"], note=(' ' + wording.t('msg.testplay.this_command_line_is_untested_for')) if k['status'] == 'untested' else '')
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
            return bytes(b), wording.t('msg.testplay.the_rebuilt_game_s_start_up')
    for a, c in _ORIG:
        if len(b) > c + 1 and b[a:a + 2] == b'\xe3\x00' and b[c:c + 2] == b'\xe2\x00':
            b[a + 1] = 1; b[c + 1] = 1
            return bytes(b), wording.t('msg.testplay.the_original_start_up')
        if len(b) > c + 1 and b[a:a + 2] == b'\xe3\x01' and b[c:c + 2] == b'\xe2\x01':
            return bytes(b), wording.t('msg.testplay.already_on')
    raise ValueError(wording.t('msg.testplay.this_image_s_start_up_code'))


def _build_disc():
    if not app_paths.REPO: raise RuntimeError(wording.t('msg.testplay.test_copies_need_the_sf3sync_project'))
    d = os.path.join(app_paths.REPO, 'tools', 'disc')
    if d not in sys.path: sys.path.insert(0, d)
    import build_disc, iso
    return build_disc, iso


def _has_switch(cue, name):
    """the image CUE's build record lists the engine switch NAME (False without a readable record)"""
    try: rec = json.load(open(os.path.splitext(cue)[0] + '.sf3sync.json', encoding='utf-8'))
    except (OSError, ValueError): return False
    return any(str(s).split('=')[0] == name for s in rec.get('switches') or [])


def stripped_debug(cue):
    """(23 Nov 2026) the image CUE was built with STRIP_DEBUG (its build record's switches): the debug code the test copy's
    Debug menu is was left out (the Tweak "Retail debug mode" keeps it)"""
    return _has_switch(cue, 'STRIP_DEBUG')


def debug_at_start(cue):
    """(15 Dec 2026, dbg7) the image CUE was built with DEBUG_PAD1 (the Tweak "Retail debug mode"): its 1ST switches debug mode
    on at start-up itself (decomp/s3/1st.c s1st_main), so the test copy's 1ST is left as it is (its start-up code is not
    the shape patch_1st knows)"""
    return _has_switch(cue, 'DEBUG_PAD1')


def make_test_copy(cue):
    """a copy of the image CUE with the Debug menu on, in the temporary test folder; returns {ok, image, record, how}.
    The original's files are only read."""
    if not (cue.lower().endswith('.cue') and os.path.isfile(cue)): return {'ok': False, 'message': wording.t('msg.testplay.that_image_s_cue_file_isn_2')}
    if stripped_debug(cue): return {'ok': False, 'message': wording.t('msg.testplay.built_without_debug_mode')}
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
        if not f: return {'ok': False, 'message': wording.t('msg.testplay.this_image_has_no_1st_bin')}
        data = im.read(f[0]['lba'], f[0]['size'])
        im.f.close()
        if debug_at_start(cue): patched, how = data, wording.t('msg.testplay.already_on')
        else: patched, how = patch_1st(data)
        tmp = os.path.join(out_dir, '1ST.BIN')
        with open(tmp, 'wb') as fh: fh.write(patched)
        prefix = os.path.join(out_dir, base + ' (test, Debug menu)')
        bd.build(cue, prefix, {'1ST.BIN': tmp}, {}, repack=False)
        os.remove(tmp)
    except ValueError as e:
        return {'ok': False, 'message': str(e)}
    except SystemExit as e:
        return {'ok': False, 'message': wording.t('msg.testplay.the_copy_couldn_t_be_made', e=e)}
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
            kind = wording.t('msg.testplay.battle_bat', bat=bat) if bat else 'scene'
            out.append({'disc': d, 'scene': n, 'hex': f'0x{n:X}', 'place': place, 'battle': bat, 'file': r.get('x1_name', ''),
                        'label': f'{d} {kind}, {place}' if bat else f'{d} {place}'})
    return out


def how_to():
    """the steps of the Debug menu, in plain words (read live from wording.xlsx)"""
    return [wording.t('msg.testplay.start_a_new_game_or_load'),
            wording.t('msg.testplay.press_start_the_debug_menu_opens'),
            wording.t('msg.testplay.choose_scn_left_and_right_change')]
