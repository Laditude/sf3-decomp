"""Where the builder finds its own files, the project, and the player's settings.

The builder is meant to run three ways, and every path in it comes from here so the three stay one app:
- from the repo (today): python tools/builder/server.py, builder.bat;
- in a desktop window (pywebview, later): the same server in a thread, the window pointed at it;
- packaged as one executable (PyInstaller, later): APP_DIR is the unpacked bundle (sys._MEIPASS), REPO is None
  until the build steps run in-process.

APP_DIR   static/ and catalog/ (shipped with the app)
REPO      the SF3Sync repo when the app runs from it (decomp/include/options.h found), else None
WORK      the project's Work folder (emu/paths.py's rule: SF3_WORK, else REPO/../../Work), else None
DATA_DIR  the player's settings and the user mods folder: SF3SYNC_BUILDER_DATA, else WORK/builder from the repo,
          else %APPDATA%/SF3Sync Builder (~/.sf3sync-builder elsewhere)
"""
import os, sys, json, threading

FROZEN = getattr(sys, 'frozen', False)
APP_DIR = getattr(sys, '_MEIPASS', None) or os.path.dirname(os.path.abspath(__file__))
STATIC = os.path.join(APP_DIR, 'static')
CATALOG = os.path.join(APP_DIR, 'catalog')
VERSION = '0.2 (design pass 2)'


def _repo():
    r = os.path.normpath(os.path.join(APP_DIR, '..', '..'))
    return r if os.path.isfile(os.path.join(r, 'decomp', 'include', 'options.h')) else None


def _main_checkout(repo):
    """REPO, or the main checkout when REPO is a git worktree (emu/paths.py main_checkout: Work sits beside the main checkout)"""
    g = os.path.join(repo, '.git')
    try:
        with open(g, encoding='utf-8') as f: line = f.read().strip()
    except OSError: return repo                       # a folder (the main checkout) or no .git
    if not line.startswith('gitdir:'): return repo
    gd = os.path.normpath(os.path.join(repo, line[7:].strip()))
    main = os.path.dirname(os.path.dirname(os.path.dirname(gd)))
    return main if os.path.basename(os.path.dirname(gd)) == 'worktrees' and os.path.isdir(main) else repo


REPO = None if FROZEN else _repo()
WORK = (os.environ.get('SF3_WORK') or os.path.normpath(os.path.join(_main_checkout(REPO), '..', '..', 'Work'))) if REPO else None
if WORK and not os.path.isdir(WORK): WORK = None


def _data_dir():
    d = os.environ.get('SF3SYNC_BUILDER_DATA')
    if d: return d
    if WORK: return os.path.join(WORK, 'builder')
    base = os.environ.get('APPDATA')
    return os.path.join(base, 'SF3Sync Builder') if base else os.path.join(os.path.expanduser('~'), '.sf3sync-builder')


DATA_DIR = _data_dir()
SETTINGS_FILE = os.path.join(DATA_DIR, 'settings.json')
USER_MODS = os.path.join(DATA_DIR, 'mods')
THEME_ROOT = os.path.join(DATA_DIR, 'theme')       # the theme generator's cache (theme.py): <THEME_ROOT>/<disc hash>/, made from the player's own S3 disc


def theme_dir(disc_hash=None):
    """the theme folder of a disc (THEME_ROOT/<hash>); without a hash the folder of the linked S3 disc's current theme (the
    manifest's `dir`, what /theme/ serves), or None when there is no theme (no S3 disc, or the cut failed). pcapp reads it
    through ctx.app_paths.theme_dir()."""
    if disc_hash:
        return os.path.join(THEME_ROOT, disc_hash)
    import theme                                   # lazy: theme.py is a leaf, this module is imported first
    m = theme.current(disc_paths().get('S3', ''), THEME_ROOT)
    return m.get('dir') if m.get('ready') else None


def repo_path(*p):
    """a file of the repo, or None when the app doesn't run from it"""
    return os.path.join(REPO, *p) if REPO else None


def _no_dev_defaults():
    """SF3_NO_DEV_DISCS=1 (a caller such as SF3PC's test runs from an export): none of the developer's defaults (the
    disc list, the translation's Patches folder) is used, only what the caller gives"""
    return os.environ.get('SF3_NO_DEV_DISCS', '').strip().lower() not in ('', '0', 'false', 'no')


def default_discs():
    """{slot: path} the builder suggests before the player picks: the repo's tools/text/x5lib.py DISCS (the
    translated discs the project's tools read), when the app runs from the repo. SF3_NO_DEV_DISCS=1 (a caller such as
    SF3PC's test runs from an export) turns the list off: no slot gets a suggestion, only the discs given are used"""
    if not REPO or _no_dev_defaults(): return {}
    sys.path.insert(0, os.path.join(REPO, 'tools', 'text'))
    try:
        import x5lib
        return {k: os.path.normpath(x5lib.DISCS[k]) for k in ('S1', 'S2', 'S3', 'PD') if k in x5lib.DISCS}
    except Exception:
        return {}
    finally:
        sys.path.pop(0)


def env_patch_folder():
    """SF3_PATCH_FOLDER (9 Dec 2026, a run without the page, SF3PC's installer): the translation's Patches folder, or the folder
    above it (discs.patch_folder takes either), that is used before the settings' patch_folder; '' when not set"""
    return os.path.expanduser(os.environ.get('SF3_PATCH_FOLDER', '').strip().strip('"'))


def default_patch_folder():
    """the SF3 Translation Project's Patches folder: SF3_PATCH_FOLDER when set, else (emu/paths.py WIZARD) the developer's, when
    the app runs from the repo; none with SF3_NO_DEV_DISCS=1 and no variable (SF3PC, 28 Nov 2026: an install uses only the
    Patches folder the player gives, none when none)"""
    if env_patch_folder(): return env_patch_folder()
    if not REPO or _no_dev_defaults(): return ''
    w = os.environ.get('SF3_WIZARD') or os.path.normpath(os.path.join(REPO, '..', '..', 'Translator', 'SF3Translation',
                                                                       'SF3PatchWizardV25.1'))
    p = os.path.join(w, 'Patches')
    return p if os.path.isdir(p) else ''


def effective_patch_folder(settings=None):
    """the translation's patch folder a build uses: SF3_PATCH_FOLDER, else the settings' patch_folder, else default_patch_folder()"""
    s = settings if settings is not None else load_settings()
    return env_patch_folder() or s.get('patch_folder') or default_patch_folder()


# ---------------------------------------------------------------------------------------------------------------
# the player's settings: discs, folders, the last selection. One JSON file; unknown keys are kept.

_lock = threading.Lock()
DEFAULTS = {
    'discs': {},                 # slot -> path the player chose (empty: default_discs())
    'patch_folder': '',          # '' -> default_patch_folder()
    'earth_tile': '',            # the Negate tile PNG for the Earth element icon ('' -> SF3_EARTH_TILE, else none: the default is the S3 Mithril stand-in; tools/text/earth_icon.py)
    'shop_inventories': '',      # (14 Dec 2026) the owner's shop inventories workbook for Extended shop lists ('' -> SF3_SHOP_INVENTORIES as the Builder starts, else none: the disc's lists; tools/data/shop_inventory.py)
    'output_dir': '',            # where builds go ('' -> WORK/builder/output from the repo)
    'scan_dir': '',              # the folder "Find discs" looked in last
    'selection': {},             # {template, enabled: [ids], settings: {id: {key: value}}}  (older: preset or edition for template)
    'platform': 'saturn',         # 'saturn' or 'pc': what the page opened on last (10 Dec 2026; the PC's own selection is its profile's, the selection above is the Saturn's)
    'theme': 'auto',
    'show_developer': False,     # show the Developer folder of the Build tab's tree
    'emulator': {'kind': '', 'path': '', 'core': ''},   # test-play: retroarch | mednafen | kronos | ssf, its program, RetroArch's core
}


# template ids renamed on 15 Nov 2026 (the Complete editions became Definitive): saved settings and build records may still hold the old ones
TEMPLATE_RENAMES = {'complete-s1': 'definitive-s1', 'complete-s2': 'definitive-s2', 'complete-s3': 'definitive-s3', 'complete-pd': 'definitive-pd'}


def migrate_selection(sel):
    """a saved selection with the old template ids mapped to the new ones (the template and the per-template maps)"""
    if not isinstance(sel, dict): return sel
    sel = dict(sel)
    for k, v in list(sel.items()):
        if k in ('template', 'edition', 'preset') and v in TEMPLATE_RENAMES: sel[k] = TEMPLATE_RENAMES[v]
        elif k.endswith(('_by_template', '_by_edition', '_by_preset')) and isinstance(v, dict):
            sel[k] = {TEMPLATE_RENAMES.get(a, a): b for a, b in v.items() if not (a in TEMPLATE_RENAMES and TEMPLATE_RENAMES[a] in v)}
    return sel


def load_settings():
    s = json.loads(json.dumps(DEFAULTS))
    try:
        with open(SETTINGS_FILE, encoding='utf-8') as f:
            s.update(json.load(f))
    except (OSError, ValueError):
        pass
    s['selection'] = migrate_selection(s.get('selection'))
    if not s.get('output_dir'):
        s['output_dir'] = os.path.join(WORK, 'builder', 'output') if WORK else os.path.join(os.path.expanduser('~'), 'SF3Sync builds')
    return s


def save_settings(changes):
    """merges CHANGES (top-level keys) into the settings file; returns the settings"""
    with _lock:
        s = load_settings()
        for k, v in changes.items():
            if k in DEFAULTS or k in s: s[k] = v
        os.makedirs(DATA_DIR, exist_ok=True)
        tmp = SETTINGS_FILE + '.tmp'
        with open(tmp, 'w', encoding='utf-8', newline='\n') as f:
            json.dump(s, f, indent=1)
        os.replace(tmp, SETTINGS_FILE)
        return s


def disc_paths(settings=None):
    """{slot: path}: the player's choice, else the default"""
    s = settings or load_settings()
    d = default_discs()
    d.update({k: v for k, v in (s.get('discs') or {}).items() if v})
    return d
