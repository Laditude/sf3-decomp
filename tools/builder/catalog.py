"""The builder's mod catalog: one small JSON manifest per mod or template under catalog/ (and the player's own mods
folder), the folder tree the app shows, and the build plan for a selection. The format is docs/BUILDER_MODS.md.

    python -I tools/builder/catalog.py --check     every manifest checked (exit 1 on a problem)
    python -I tools/builder/catalog.py --tree      the tree as the app shows it

A selection is {template: id, enabled: [mod ids], settings: {mod id: {setting: value}}}. plan() turns it into what the
Build tab shows: the mods that are on, problems (requirements, conflicts, planned items, discs), the discs needed and
their state, the limits (characters per save, disc space ...) and whether the Build button can run.
"""
import os, re, sys, json

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths

FORMAT = 2                      # the format written today; FORMATS are the ones read (1: pass 1, no data files)
FORMATS = (1, 2)
KINDS = ('mod', 'template', 'preset', 'edition')     # 'preset' and 'edition' are the old names of 'template': read, never written
TEMPLATE_KINDS = ('template', 'preset', 'edition')
LEGACY_IDS = {'reference': 'base'}            # the Base template's id before 13 Nov 2026


def is_template(m):
    return m.get('kind') in TEMPLATE_KINDS
STATUSES = ('available', 'planned')
SLOTS = ('S1', 'S2', 'S3', 'PD')
SLOT_NAMES = {'S1': 'Scenario 1', 'S2': 'Scenario 2', 'S3': 'Scenario 3', 'PD': 'Premium Disc'}
FORMS = ('original', 'translated', 'either')
SETTING_TYPES = ('bool', 'choice', 'int', 'seed', 'text', 'folder')
ID_RE = re.compile(r'[a-z0-9][a-z0-9-]{0,63}')
TARGETS = {
    # what a build is for. ram: the budget the limits panel measures against (bytes). saves: where it may save
    'none': {'name': 'No cartridge', 'ram': 20480, 'saves': ('internal', 'external'),
             'text': 'A Saturn without the 4 MB RAM cartridge. Every template has to work here unless it says otherwise. The cartridge slot is free, so saves can go to an external backup cartridge.',
             'ram_note': "About 20 KB of the Saturn's main memory is free in every scene we measured; an estimate until the game's memory use is traced."},
    'cart': {'name': '4 MB RAM cartridge', 'ram': 20480 + 4194304, 'saves': ('internal',),
             'text': 'A Saturn with the 4 MB RAM cartridge in its slot. The cartridge holds no saves and fills the only slot, so saves go to the internal memory.',
             'ram_note': "The cartridge's 4 MB on top of the same estimated 20 KB."},
    'emulator': {'name': 'Emulator', 'ram': 20480 + 4194304, 'saves': ('internal', 'external'),
                 'text': 'An emulator with its 4 MB cartridge option on. For play on a computer, where the limits are pushed. You choose where it saves: the internal memory or an emulated external backup cartridge.',
                 'ram_note': "Assumes the emulator's 4 MB cartridge option is on."},
}
SAVE_TARGETS = {
    # where a save goes: the file size it has to fit (bytes)
    'internal': {'name': 'Internal memory', 'bytes': 29548, 'estimate': False,
                 'text': "The Saturn's own memory: one save has to fit 510 blocks, 29,548 bytes."},
    'external': {'name': 'External backup cartridge', 'bytes': 524288, 'estimate': True,
                 'text': "A backup cartridge (512 KB, about 524,288 bytes; an estimate), real or emulated. On a real Saturn it takes the cartridge slot, so it can't be used with the 4 MB RAM cartridge."},
}
FILE_CATEGORIES = {      # what a player mod's data file may replace or add
    'text': 'Script text and menu text', 'names': 'Names (characters, places, items)', 'tables': 'Stat, price and item tables',
    'portraits': 'Portraits', 'art': 'Other pictures', 'sprites': 'Field and battle sprites', 'models': 'Combat models',
    'music': 'Songs', 'sounds': 'Sound effects and voices', 'maps': 'Maps',
}
FILE_ACTIONS = ('replaces', 'adds')
CODE_EXT = {'.exe', '.dll', '.com', '.bat', '.cmd', '.ps1', '.psm1', '.vbs', '.vbe', '.wsf', '.js', '.mjs', '.jse', '.py', '.pyw',
            '.pyc', '.sh', '.bash', '.jar', '.msi', '.scr', '.lnk', '.c', '.h', '.cpp', '.s', '.asm', '.so', '.dylib', '.app',
            '.apk', '.cs', '.rb', '.pl', '.lua'}
FILE_MAX_MIB = 64
BADGES = ('SF3Sync', 'Premium Disc', 'Translation patcher')
FIELDS = {'format', 'id', 'kind', 'name', 'category', 'summary', 'description', 'changes', 'discs', 'disc_forms',
          'applies_to', 'patch_data', 'switches', 'options', 'settings', 'status', 'requires', 'conflicts', 'notes', 'source',
          'limits', 'order', 'includes', 'defaults', 'accepts', 'recipe', 'output_name', 'author', 'version', 'files',
          'built_in', 'scenarios', 'excludes', 'targets', 'target', 'target_notes', 'developer', 'save_target',
          'setting_ranges', 'adds_characters', 'fixed_cast', 'known_issues', 'needs_extensions', 'auto', 'adds', 'needs_linked',
          'multi_campaign', 'default'}
LINKS = SLOTS + ('patch',)      # what a mod's needs_linked can name: a disc, or the translation patch folder
ADDS = ('items', 'characters')  # what a mod can say it adds (an Extension's auto rule names one)
FOLDER_FILE = 'folder.json'
MOD_FILE = 'mod.json'


def lock_state(folders, path):
    """(locked, optional_core) for a folder path. A folder's `locked` (true or false) sets it for everything under it, and
    the deepest folder that says anything wins: Core is locked, but Quality of life under it says false. locked = Core: on,
    the player can't switch it off. optional_core = in Core's scope but unlocked: on by default, the player can switch it off"""
    marks = [folders.get(tuple(path[:i + 1]), {}).get('locked') for i in range(len(path))]
    said = [x for x in marks if x is not None]
    locked = bool(said and said[-1])
    # a folder with "default_off": true (Quality of life > Ease of use, 15 Nov 2026) is unlocked and off by default:
    # its items are ordinary choices, though they sit under Core
    if not locked and any(folders.get(tuple(path[:i + 1]), {}).get('default_off') for i in range(len(path))):
        return False, False
    return locked, bool(any(marks) and not locked)


def option_names():
    """the build switch names decomp/include/options.h defines (its OPT_ macros) (None when the app doesn't run from the repo)"""
    p = app_paths.repo_path('decomp', 'include', 'options.h')
    if not p or not os.path.isfile(p): return None
    return set(re.findall(r'#define\s+OPT_([A-Z0-9_]+)\s', open(p, encoding='utf-8').read()))


option_index = None


def option_tests():
    """decomp/'s switch index (tools/decomp/option_index.py), or None when the app doesn't run from the repo"""
    global option_index
    d = app_paths.repo_path('tools', 'decomp')
    if not d or not os.path.isfile(os.path.join(d, 'option_index.py')): return None
    if option_index is None:
        if d not in sys.path: sys.path.append(d)
        import option_index as oi
        option_index = oi
    cache = os.path.join(app_paths.WORK, 'builder', 'option_index.json') if app_paths.WORK else None
    return option_index.index(cache)


class Catalog:
    def __init__(self, items, folders, problems):
        self.items = items              # id -> manifest (+ _file, _root, _user)
        self.folders = folders          # tuple(category path) -> {name, order, description}
        self.problems = problems        # [str]

    def templates(self):
        return sorted((m for m in self.items.values() if m['kind'] == 'template'), key=lambda m: (m.get('order', 50), m['name']))

    def default_template(self):
        """the template the builder starts on: the one marked "default", else the first ordinary one (not a developer item)"""
        ts = self.templates()
        return next((m for m in ts if m.get('default')), None) or next((m for m in ts if not m['developer']), None) or (ts[0] if ts else None)

    def sections(self):
        """the load sections, top to bottom: [(name, order)] of the top-level folders marked "section" that load (the
        Templates folder does not). A section's place in this list is its load order (1, 2, ...)"""
        s = [(meta.get('order', 50), path[0]) for path, meta in self.folders.items()
             if len(path) == 1 and meta.get('section') and meta.get('load', True)]
        return [(n, o) for o, n in sorted(s)]

    def load_order(self, m):
        """the load order of an item: its section's place in sections() (1 is first); 0 for a template (not loaded)"""
        if m['kind'] == 'template': return 0
        names = [n for n, _ in self.sections()]
        return names.index(m['category'][0]) + 1 if m['category'] and m['category'][0] in names else len(names) + 1

    def tree(self):
        """[{type: 'folder', name, path, description, children}, {type: 'item', id}], templates first. A folder with a
        folder.json shows even with nothing in it (an empty section)"""
        root = {'children': {}, 'items': []}
        def node_at(path):
            node = root
            for i, part in enumerate(path):
                node = node['children'].setdefault(part, {'children': {}, 'items': [], 'path': list(path[:i + 1])})
            return node
        for path in self.folders: node_at(path)
        for m in self.items.values():
            node_at(m['category'])['items'].append(m)
        load = {n: i + 1 for i, (n, _) in enumerate(self.sections())}

        def out(node):
            folders = []
            for name, ch in node['children'].items():
                meta = self.folders.get(tuple(ch['path']), {})
                top = len(ch['path']) == 1
                folders.append((meta.get('order', 50), name, {'type': 'folder', 'name': name, 'path': ch['path'],
                                                             'description': meta.get('description', ''),
                                                             'developer': bool(meta.get('developer')),
                                                             'collapsed': bool(meta.get('collapsed')),
                                                             'locked': lock_state(self.folders, ch['path'])[0], 'optional_core': lock_state(self.folders, ch['path'])[1],
                                                             'section': bool(meta.get('section')), 'package': bool(meta.get('package')),
                                                             'load_order': load.get(name, 0) if top else 0,
                                                             'children': out(ch)}))
            items = sorted(node['items'], key=lambda m: (m['kind'] != 'template', m.get('order', 50), m['name'].lower()))
            return [f for _, _, f in sorted(folders, key=lambda x: (x[0], x[1].lower()))] + \
                   [{'type': 'item', 'id': m['id']} for m in items]
        return out(root)

    def public(self):
        """what the page gets: the items (without private keys), the tree, the problems"""
        items = {k: {kk: vv for kk, vv in m.items() if not kk.startswith('_') or kk in ('_file', '_user')}
                 for k, m in self.items.items()}
        return {'items': items, 'tree': self.tree(), 'problems': self.problems, 'slots': SLOT_NAMES,
                'sections': [n for n, _ in self.sections()],
                'targets': {k: {'name': t['name'], 'text': t['text'], 'saves': list(t['saves'])} for k, t in TARGETS.items()},
                'save_targets': {k: {'name': t['name'], 'text': t['text'], 'bytes': t['bytes']} for k, t in SAVE_TARGETS.items()},
                'file_categories': FILE_CATEGORIES}


def _folder_meta(root, d):
    p = os.path.join(d, FOLDER_FILE)
    if os.path.isfile(p):
        try: return json.load(open(p, encoding='utf-8'))
        except ValueError: return {}
    return {}


def _folder_path(root, d):
    """the display names of D's folders below ROOT (folder.json "name", else the folder's own name)"""
    rel = os.path.relpath(d, root)
    if rel == '.': return []
    parts, cur, out = rel.split(os.sep), root, []
    for p in parts:
        cur = os.path.join(cur, p)
        out.append(_folder_meta(root, cur).get('name') or ('Templates' if p == 'editions' else p.replace('-', ' ').capitalize()))   # "editions": the old folder name
    return out


def roots():
    """(folder, is the player's own) the catalog is read from"""
    r = [(app_paths.CATALOG, False)]
    if os.path.isdir(app_paths.USER_MODS): r.append((app_paths.USER_MODS, True))
    return r


def load():
    items, folders, problems = {}, {}, []
    opts = option_names()
    for root, user in roots():
        for d, dirs, files in os.walk(root):
            dirs.sort()
            mod_dir = user and d != root and MOD_FILE in files      # a player's mod: its own folder, mod.json + data files
            if mod_dir: dirs[:] = []
            fpath = [] if mod_dir else _folder_path(root, d)
            meta = {} if mod_dir else _folder_meta(root, d)
            if fpath and meta: folders[tuple(fpath)] = meta
            for f in sorted(files):
                if not f.endswith('.json') or f == FOLDER_FILE: continue
                if mod_dir and f != MOD_FILE: continue
                p = os.path.join(d, f)
                rel = os.path.relpath(p, root).replace(os.sep, '/')
                try:
                    m = json.load(open(p, encoding='utf-8'))
                except ValueError as ex:
                    problems.append(f'{rel}: not valid JSON ({ex})'); continue
                if not isinstance(m, dict):
                    problems.append(f'{rel}: not a JSON object'); continue
                errs = check_manifest(m, opts, d if user else None, mod_dir)
                if errs:
                    problems += [f'{rel}: {e}' for e in errs]
                    if any(e.startswith('!') for e in errs): continue
                m = normalise(m, fpath, user)
                if m['category'] != fpath and fpath:
                    problems.append(f'{rel}: category {" / ".join(m["category"])} isn\'t its folder\'s ({" / ".join(fpath)})')
                if m['id'] in items:
                    problems.append(f'{rel}: id {m["id"]} is also {items[m["id"]]["_file"]}'); continue
                m['_file'] = ('mods/' if user else '') + rel
                m['_user'] = user
                m['_dir'] = d
                items[m['id']] = m
    for m in items.values():                # developer items: in a developer folder, or marked
        m['developer'] = bool(m.get('developer')) or any(
            folders.get(tuple(m['category'][:i + 1]), {}).get('developer') for i in range(len(m['category'])))
    names = {p[0] for p, meta in folders.items() if len(p) == 1 and meta.get('section')}
    for m in items.values():                # a player's mod whose category isn't one of the sections goes under Mods
        if m['_user'] and m['category'] and m['category'][0] not in names:
            m['category'] = ['Mods'] + m['category']
    for m in items.values():                # Core: in a locked folder (always on; the player can't switch it off)
        m['core'], m['optional_core'] = lock_state(folders, m['category'])
        m['extension'] = bool(m.get('auto'))
        m['section'] = m['category'][0] if m['category'] else ''
        m['_sort'] = tuple(folders.get(tuple(m['category'][:i + 1]), {}).get('order', 50) for i in range(len(m['category']))) + (m.get('order', 50),)
    for m in items.values():                # references between items
        for key in ('requires', 'conflicts', 'includes', 'defaults', 'excludes', 'needs_extensions'):
            for x in m.get(key, []):
                if x not in items: problems.append(f'{m["_file"]}: {key} names {x}, which isn\'t in the catalog')
                elif key in ('includes', 'defaults', 'excludes', 'needs_extensions') and items[x]['kind'] != 'mod':
                    problems.append(f'{m["_file"]}: {key} names {x}, a template')
                elif key == 'needs_extensions' and not items[x]['extension']:
                    problems.append(f'{m["_file"]}: needs_extensions names {x}, which is not an Extension (it has no "auto")')
    if opts is not None:                    # a switch no C tests changes nothing
        idx = option_tests()
        for m in items.values():
            for o in m['switches']:
                if o in opts and idx is not None and not option_index.tested(idx, o):
                    problems.append(f'{m["_file"]}: switch {o} is tested by no C, so it changes nothing')
    cat = Catalog(items, folders, problems)
    for m in items.values():
        if m['kind'] == 'template' or not m['category']: continue
        top = tuple(m['category'][:1])
        if not m['_user'] and not folders.get(top, {}).get('section'):
            problems.append(f'{m["_file"]}: its top folder {top[0]} is not a section (folder.json "section": true)')
        if m['extension'] and not m['core']:
            problems.append(f'{m["_file"]}: an Extension (it has "auto") belongs in Core')
    for m in items.values():
        for x in (m.get('setting_ranges') or {}):
            if x not in items: problems.append(f'{m["_file"]}: setting_ranges names {x}, which is not in the catalog')
    return cat


def check_manifest(m, opts=None, base=None, mod_dir=False):
    """problems of one manifest; a problem starting with '!' means it can't be used at all. BASE is the manifest's
    folder when its data files can be looked at (a player's mod)"""
    e = []
    if m.get('format', FORMAT) not in FORMATS:
        e.append(f'! format {m.get("format")}: this builder reads formats {", ".join(map(str, FORMATS))}')
    if not isinstance(m.get('id'), str) or not ID_RE.fullmatch(m['id']):
        e.append('! id: lowercase letters, digits and dashes, starting with a letter or digit')
    if m.get('kind', 'mod') not in KINDS: e.append(f'! kind: one of {", ".join(KINDS)}')
    if not isinstance(m.get('name'), str) or not m['name'].strip(): e.append('! name: missing')
    if m.get('status', 'planned') not in STATUSES: e.append(f'status: one of {", ".join(STATUSES)}')
    for k in m:
        if k not in FIELDS and not k.startswith('x-'): e.append(f'unknown field {k} (custom fields start with x-)')
    for k in ('discs', 'applies_to'):
        for s in m.get(k, []):
            if s not in SLOTS: e.append(f'{k}: {s} isn\'t a disc ({", ".join(SLOTS)})')
    for s, f in (m.get('disc_forms') or {}).items():
        if s not in SLOTS or f not in FORMS: e.append(f'disc_forms: {s}: {f} (discs {", ".join(SLOTS)}; {", ".join(FORMS)})')
    if opts is not None:
        for o in m.get('switches', []) + m.get('options', []):       # "options" is the old name of "switches"
            if o not in opts: e.append(f'switches: {o} isn\'t in decomp/include/options.h')
    for s in m.get('settings', []):
        if not isinstance(s, dict) or not s.get('id') or s.get('type') not in SETTING_TYPES:
            e.append(f'settings: each needs an id and a type ({", ".join(SETTING_TYPES)})'); continue
        if s['type'] == 'choice' and not s.get('choices'): e.append(f'settings: {s["id"]}: a choice needs choices')
    if is_template(m) and m.get('accepts', 'all') not in ('all', 'none'):
        e.append('accepts: all or none')
    for s in m.get('scenarios', []):
        if s not in SLOTS: e.append(f"scenarios: {s} isn't a disc ({', '.join(SLOTS)})")
    for t in m.get('targets', []):
        if t not in TARGETS: e.append(f"targets: {t} isn't a target ({', '.join(TARGETS)})")
    if m.get('target') is not None and (m['target'] not in TARGETS or
                                        (m.get('targets') and m['target'] not in m['targets'])):
        e.append(f"target: {m['target']} must be one of the targets ({', '.join(m.get('targets') or TARGETS)})")
    for t in (m.get('target_notes') or {}):
        if t not in TARGETS: e.append(f"target_notes: {t} isn't a target ({', '.join(TARGETS)})")
    if m.get('save_target') is not None and m['save_target'] not in SAVE_TARGETS:
        e.append(f"save_target: {m['save_target']} isn't a save target ({', '.join(SAVE_TARGETS)})")
    rng = m.get('setting_ranges')
    if rng is not None:
        if not is_template(m) or not isinstance(rng, dict): e.append("setting_ranges: a template's {mod id: {setting: {min, max}}}")
        else:
            for mid, ss in rng.items():
                if not isinstance(ss, dict) or any(not isinstance(v, dict) or set(v) - {'min', 'max'} for v in ss.values()):
                    e.append(f'setting_ranges: {mid}: {{setting: {{min, max}}}}')
    if m.get('built_in') and m.get('kind', 'mod') != 'mod': e.append('built_in: only a mod can be built in')
    if 'adds_characters' in m:
        n = m['adds_characters']
        if m.get('kind', 'mod') != 'mod': e.append('adds_characters: only a mod adds characters')
        elif not isinstance(n, int) or isinstance(n, bool) or not 1 <= n <= CHAR_MAX - ORIGINAL_CHARS:
            e.append(f'adds_characters: a whole number from 1 to {CHAR_MAX - ORIGINAL_CHARS} (the original {ORIGINAL_CHARS} plus what mods add can not pass {CHAR_MAX})')
    if 'fixed_cast' in m and (not is_template(m) or not isinstance(m['fixed_cast'], bool)):
        e.append('fixed_cast: true or false, on a template')
    is_mod = m.get('kind', 'mod') == 'mod'
    if 'needs_extensions' in m and (not is_mod or not isinstance(m['needs_extensions'], list)):
        e.append('needs_extensions: the list of Extension ids it needs')
    if 'adds' in m and (not is_mod or not isinstance(m['adds'], list) or any(x not in ADDS for x in m['adds'])):
        e.append(f'adds: the list of what it adds ({", ".join(ADDS)})')
    if 'needs_linked' in m and (not is_mod or m['needs_linked'] not in LINKS):
        e.append(f'needs_linked: one of {", ".join(LINKS)} (the mod shows only when that disc or the patch folder is linked)')
    if 'multi_campaign' in m and (not is_mod or not isinstance(m['multi_campaign'], bool)):
        e.append('multi_campaign: true or false, on a mod')
    if 'default' in m and (not is_template(m) or not isinstance(m['default'], bool)):
        e.append('default: true or false, on a template')
    if 'auto' in m:
        a = m['auto']
        if (not is_mod or not isinstance(a, dict) or set(a) - {'when', 'adds'} or not isinstance(a.get('when'), str)
                or a.get('adds', ADDS[0]) not in ADDS):
            e.append(f'auto: the Extension rule {{"when": plain words, "adds": optional, one of {", ".join(ADDS)}}}')
    ki = m.get('known_issues')
    if ki is not None and (not isinstance(ki, list) or any(not isinstance(x, str) or not x.strip() for x in ki)):
        e.append('known_issues: a list of plain-words texts')
    src = m.get('source')
    if src is not None and not isinstance(src, dict): e.append('source: an object {type, item, ...}')
    elif src and src.get('badge') is not None and not (isinstance(src['badge'], str) and 0 < len(src['badge']) <= 24):
        e.append('source.badge: short text (24 letters at most)')
    for lim in m.get('limits', []):
        if not isinstance(lim, dict) or not lim.get('id'): e.append('limits: each needs an id')
        elif 'cost' in lim: e.append('limits: cost is gone: a character mod says adds_characters instead')
    e += check_files(m, base, mod_dir)
    return e


def check_files(m, base, mod_dir):
    """the checks of a player mod's data files (format 2): the list, each file's place and category, and no code"""
    e = []
    files = m.get('files')
    if files is None and not mod_dir: return e
    if files is not None and m.get('format', FORMAT) < 2: e.append('files: data files need "format": 2')
    if files is not None and not isinstance(files, list):
        return e + ['files: a list of {path, category, action, what}']
    if is_template(m) and files: e.append('files: only mods have data files')
    seen = set()
    for f in files or []:
        if not isinstance(f, dict) or not isinstance(f.get('path'), str):
            e.append("files: each needs a path (a file in the mod's folder)"); continue
        p = f['path']
        parts = p.replace('\\', '/').split('/')
        if p.startswith(('/', '\\')) or re.match(r'[A-Za-z]:', p) or '..' in parts or '' in parts:
            e.append(f"files: {p}: a path inside the mod's folder, with no '..', like data/names.csv"); continue
        if p in seen: e.append(f'files: {p} is listed twice')
        seen.add(p)
        ext = os.path.splitext(p)[1].lower()
        if ext in CODE_EXT:
            e.append(f"! files: {p}: mods can't contain code ({ext})"); continue
        if f.get('category') not in FILE_CATEGORIES:
            e.append(f"files: {p}: category is one of {', '.join(FILE_CATEGORIES)}")
        if f.get('action', 'replaces') not in FILE_ACTIONS: e.append(f'files: {p}: action is replaces or adds')
        if not isinstance(f.get('what'), str) or not f['what'].strip():
            e.append(f'files: {p}: "what" says in plain words what it replaces or adds')
        for k in f:
            if k not in ('path', 'category', 'action', 'what'): e.append(f'files: {p}: unknown field {k}')
        if base:
            full = os.path.join(base, *parts)
            if not os.path.isfile(full): e.append(f"files: {p} isn't in the mod's folder")
            elif os.path.getsize(full) > FILE_MAX_MIB * 2 ** 20: e.append(f'files: {p} is over {FILE_MAX_MIB} MiB')
    if base and (files or mod_dir):                 # nothing in the mod's folder may be code
        for d, _, names in os.walk(base):
            for n in names:
                if os.path.splitext(n)[1].lower() in CODE_EXT:
                    rel = os.path.relpath(os.path.join(d, n), base).replace(os.sep, '/')
                    e.append(f"! the mod's folder holds {rel}: mods can't contain code")
    return e


def normalise(m, fpath, user=False):
    m = dict(m)
    if m.get('kind') in ('preset', 'edition'): m['kind'] = 'template'
    if 'options' in m:                      # the old name of "switches" (the build switches of decomp/include/options.h)
        m['switches'] = list(dict.fromkeys(list(m.get('switches', [])) + list(m.pop('options'))))
    m.setdefault('kind', 'mod'); m.setdefault('status', 'planned'); m.setdefault('summary', '')
    m['category'] = ['Templates' if x == 'Editions' else x for x in (m.get('category') or fpath or (['Mods'] if user else []))]
    if isinstance(m.get('description'), list): m['description'] = '\n\n'.join(m['description'])
    m.setdefault('description', '')
    for k in ('changes', 'discs', 'applies_to', 'switches', 'settings', 'requires', 'conflicts', 'includes', 'defaults',
              'limits', 'excludes', 'files', 'known_issues', 'needs_extensions', 'adds'):
        m.setdefault(k, [])
    m.setdefault('disc_forms', {}); m.setdefault('patch_data', False); m.setdefault('built_in', False)
    m.setdefault('multi_campaign', False); m.setdefault('needs_linked', None)
    m.setdefault('target_notes', {})
    if m['kind'] == 'mod':
        m.setdefault('adds_characters', 0)
        if m['adds_characters']:
            n = m['adds_characters']
            m['changes'] = list(m['changes']) + [f'Adds {n} character{"" if n == 1 else "s"} to the force']
    if m['kind'] == 'template':
        m.setdefault('fixed_cast', False)
        m.setdefault('accepts', 'all'); m.setdefault('recipe', None); m.setdefault('setting_ranges', {})
        m['save_target'] = m.get('save_target') or 'internal'
        m['targets'] = list(m.get('targets') or TARGETS)
        m['target'] = m.get('target') if m.get('target') in m['targets'] else m['targets'][0]
        m['scenarios'] = list(m.get('scenarios') or m['discs'])
    else:
        src = m.get('source') or {}
        m['badge'] = None if user else src.get('badge') or (
            'Translation patcher' if src.get('type') == 'translation-patcher' else 'SF3Sync')
    return m


# ---------------------------------------------------------------------------------------------------------------
# the plan for a selection

def setting_range(s, ranges):
    """the setting's (min, max), narrowed by the template's setting_ranges ({setting: {min, max}})"""
    r = (ranges or {}).get(s['id']) or {}
    lo, hi = s.get('min'), s.get('max')
    if r.get('min') is not None: lo = r['min'] if lo is None else max(lo, r['min'])
    if r.get('max') is not None: hi = r['max'] if hi is None else min(hi, r['max'])
    return lo, hi


def setting_values(m, given, ranges=None):
    """the mod's settings with the player's values where valid, else the defaults. RANGES: the template's
    narrower limits for them ({setting: {min, max}})"""
    out = {}
    for s in m.get('settings', []):
        lo, hi = setting_range(s, ranges)
        v, d = (given or {}).get(s['id'], s.get('default')), s.get('default')
        t = s['type']
        try:
            if t == 'bool': v = bool(v)
            elif t in ('int', 'seed'):
                v = int(v) if v not in (None, '') else d
                if v is not None and lo is not None: v = max(lo, v)
                if v is not None and hi is not None: v = min(hi, v)
            elif t == 'choice':
                if v not in [c['value'] for c in s['choices']]: v = d
            else: v = '' if v is None else str(v)
        except (TypeError, ValueError):
            v = d
        out[s['id']] = v
    return out


# ---------------------------------------------------------------------------------------------------------------
# characters: the cast is the original 60 plus what the chosen mods add (a mod's `adds_characters`), up to the engine's
# 126. What a cast costs for a target. Figures: docs/SAVE_FORMAT.md section 0 and docs/SAVES_AND_CAPACITY.md. The
# compact save and the extra characters are designed, not built yet, so these figures are estimates.

ORIGINAL_CHARS = 60             # the original game's characters
CHAR_MAX = 126                  # the engine's character limit: unit ids are one byte (more needs two-byte ids, a later Enhanced/PC change)
RECORD_BYTES = 93               # the compact save's fixed record per character (SAVE_FORMAT.md section 3.1)
ENEMY_RECORDS = 60 * 176        # a battle save always carries 60 enemy slots


def extra_ram(n):
    """bytes of main memory the characters above 60 take: 176 for a record, a friendship byte per partner already
    there, a half byte for the force list"""
    return 176 * (n - 60) + (n * (n - 1) // 2 - 60 * 59 // 2) + (n - 60 + 1) // 2


def compact_field_save(n):
    """the field save of the compact layout: 3,396 bytes of fixed blocks, the force nibbles, the friendship triangle
    and a fixed 93-byte record per character (the same in every game state)"""
    return 3396 + (n + 1) // 2 + n * (n - 1) // 2 + RECORD_BYTES * n


def compact_worst_save(n):
    """a battle save: the field save plus the 60 enemy slots every battle save carries (the biggest save there is)"""
    return compact_field_save(n) + ENEMY_RECORDS


def save_blocks(b):
    return -(-(b + 32) // 58)


def characters_that_fit(save_max):
    n = ORIGINAL_CHARS
    while n < CHAR_MAX and compact_worst_save(n + 1) <= save_max: n += 1
    return n


def character_costs(n, target):
    """(limit changes, issues) of a cast of N characters (above 60) on TARGET"""
    worst, field = compact_worst_save(n), compact_field_save(n)
    ram = extra_ram(n)
    fit_int = characters_that_fit(SAVE_TARGETS['internal']['bytes'])
    changes = [
        {'id': 'characters', 'set': n, 'max': CHAR_MAX, 'estimate': False,
         'note': f'The engine holds up to {CHAR_MAX} characters. Every character has friendship with every other. The tighter save '
                 f'holds up to {fit_int} characters in the internal memory (battle save) and all {CHAR_MAX} in an external backup cartridge.'},
        {'id': 'save', 'set': worst, 'estimate': True, 'unit': 'bytes',
         'note': f"A battle save always holds 60 enemy slots: {worst:,} bytes, {save_blocks(worst)} of the internal memory's 510 blocks. "
                 f'In the field it is always {field:,} bytes ({save_blocks(field)} blocks), whatever has happened.'},
        {'id': 'ram', 'add': ram, 'estimate': True},
    ]
    issues = []
    spare = TARGETS['none']['ram']
    if target == 'none' and ram >= spare * 0.25:
        issues.append({'level': 'warn', 'fix': {'target': 'cart'},
                       'tech': f'characters: {n} -> about {ram:,} bytes of {spare:,} spare (target none)',
                       'text': f"{n} characters take about {ram:,} bytes of the roughly {spare:,} bytes of spare memory a Saturn "
                               f"without the cartridge is sure to have (an estimate). The data files that grow with them aren't "
                               f"counted yet. The 4 MB cartridge removes the worry."})
    return changes, issues


# ---------------------------------------------------------------------------------------------------------------
# hardware readiness (capability 7): can the build run on a real Saturn, and with what. No hardware testing is
# possible, so the verdict comes from what the plan already tracks (target, memory, save, image size, region).

CD_MIB = {74: 650, 80: 703}     # what a 74- and an 80-minute CD-R hold (333,000 and 360,000 sectors of 2,048 bytes)
DISC_FULL_MIB = {'S1': 203, 'S2': 252, 'S3': 420, 'PD': 461}   # each disc's files, videos included (docs/DISC_BUDGET.md)
DISC_ALL_MIB = 540                                              # all four discs' game data, repeats and videos left out
EMULATOR_ONLY = [
    # What only works in an emulator today. A row goes when real-hardware support lands for it. `when` is a fact of the
    # build: needs_cart (it uses the 4 MB RAM cartridge, by need or by target), emulator_target
    {'id': 'cartridge-bus', 'when': 'needs_cart', 'name': 'The 4 MB RAM cartridge',
     'text': "the cartridge's bus set-up for real hardware isn't done yet, so a build that needs the cartridge is not yet on real hardware"},
    {'id': 'emulator-target', 'when': 'emulator_target', 'name': 'The emulator target',
     'text': "it is built for the emulator, which assumes the emulator's own cartridge and storage options"},
]


def estimate_disc_mib(slots):
    """a rough image size (MiB) from docs/DISC_BUDGET.md: the included discs' files, but never more than all four
    discs' game data without repeats and videos (540). An estimate, used only when the plan has no size of its own"""
    n = sum(DISC_FULL_MIB[s] for s in set(slots) if s in DISC_FULL_MIB)
    return min(n, DISC_ALL_MIB) or None


def hardware_verdict(f):
    """the verdict from F, the plan's facts: target, needs_cart, japanese_multi, save_bytes, fits_internal, save_target,
    disc_mib (value, estimate), regions, over (what already exceeds a limit). {runs, line, because, with, details}"""
    det, because, using = [], [], []
    def add(id, label, text, level='ok'): det.append({'id': id, 'label': label, 'text': text, 'level': level})
    tn = TARGETS[f['target']]['name']
    # the RAM cartridge
    if f['japanese_multi']:
        add('ram', 'Memory', 'The 4 MB RAM cartridge: the original Japanese text leaves no spare main memory for a build of several scenarios.', 'warn')
    elif f['ram_over_none']:
        add('ram', 'Memory', 'The 4 MB RAM cartridge: the build needs more spare memory than a Saturn without one has.', 'warn')
    elif f['target'] == 'cart':
        add('ram', 'Memory', 'Built for the 4 MB RAM cartridge.', 'warn')
    else:
        add('ram', 'Memory', 'No RAM cartridge needed.')
        using.append('no RAM cartridge')
    # the saves
    need_backup = f['fits_internal'] is False
    if f['fits_internal'] is None:
        add('save', 'Saves', 'The save size is not known for this build.', 'info')
        using.append('internal memory saves')
    elif need_backup:
        add('save', 'Saves', f'The biggest save ({f["save_bytes"]:,} bytes) does not fit the internal memory ({SAVE_TARGETS["internal"]["bytes"]:,}): '
            f'it needs an external backup cartridge (about {SAVE_TARGETS["external"]["bytes"]:,} bytes, an estimate).', 'warn')
        using.append('a backup cartridge')
    else:
        add('save', 'Saves', f'The biggest save ({f["save_bytes"]:,} bytes, {save_blocks(f["save_bytes"])} of 510 blocks) fits the internal memory.')
        using.append('internal memory saves')
    if f['needs_cart'] and need_backup:
        because.append("it needs both the RAM cartridge and a backup cartridge, and the Saturn has one cartridge slot")
        det[-1]['level'] = 'bad'
    # the disc
    mib, est = f['disc_mib'], f['disc_estimate']
    about = 'about ' if est else ''
    if mib is None:
        add('disc', 'Disc', 'The image size is not known yet (it shows once the disc is found).', 'info')
        using.append('a CD-R')
    elif mib > CD_MIB[80]:
        add('disc', 'Disc', f'The image is {about}{mib:,.0f} MiB: more than an 80-minute CD-R holds ({CD_MIB[80]} MiB).', 'bad')
        because.append(f'the image ({about}{mib:,.0f} MiB) is more than an 80-minute CD-R holds')
    elif mib > CD_MIB[74]:
        add('disc', 'Disc', f'The image is {about}{mib:,.0f} MiB: it needs an 80-minute CD-R (a 74-minute one holds {CD_MIB[74]} MiB).' + (' An estimate from the disc budget.' if est else ''))
        using.append('an 80-minute CD-R')
    else:
        add('disc', 'Disc', f'The image is {about}{mib:,.0f} MiB: it fits a 74-minute CD-R ({CD_MIB[74]} MiB) and an 80-minute one.' + (' An estimate from the disc budget.' if est else ''))
        using.append('a CD-R')
    # the region
    regs = sorted(f['regions'])
    if regs:
        jp = 'Japan' in regs
        add('region', 'Region', 'The image boots as a ' + ('Japanese' if jp else regs[0]) + ' disc'
            + (' (the translation and the original Scenario 2, Scenario 3 and Premium Disc are Japanese); a Saturn of another region needs a region adaptor' if jp else '') + '.', 'info')
    # what already exceeds a limit, and what is emulator-only today
    for t in f['over']: because.append(t)
    for feat in EMULATOR_ONLY:
        if f.get(feat['when']):
            because.append(feat['text'])
            add('emulator-' + feat['id'], 'Emulator only', f'{feat["name"]}: {feat["text"]}.', 'bad')
    runs = not because
    if runs:
        line = 'Runs on a Saturn with: ' + ', '.join(using) + '.'
    else:
        line = 'Emulator only, because: ' + '; '.join(because) + '.'
    return {'runs': runs, 'line': line, 'with': using, 'because': because, 'details': det, 'target': tn}


# ---------------------------------------------------------------------------------------------------------------
# known issues (capability 8): the original bugs a build still has (docs/bugs.csv) and what its mods declare

BUG_STATUSES = ('fixed-by-option', 'left', 'candidate', 'parked')
_bugs_cache = {}


def bug_list():
    """docs/bugs.csv's rows [{id, title, scenarios, status, option: [..], notes, anchor}] ([] when the app doesn't run from the repo)"""
    p = app_paths.repo_path('docs', 'bugs.csv')
    if not p or not os.path.isfile(p): return []
    mt = os.path.getmtime(p)
    if _bugs_cache.get('mt') != mt:
        import csv
        with open(p, encoding='utf-8', newline='') as f:
            rows = list(csv.DictReader(f))
        for r in rows:
            r['scenarios'] = [x for x in r['scenarios'].split(';') if x]
            r['option'] = [x for x in r['option'].split(';') if x]
        _bugs_cache.update(mt=mt, rows=rows)
    return _bugs_cache['rows']


def original_bugs_present(scenarios, options):
    """the bugs of docs/bugs.csv that the build still has: its scenarios hold the bug, and no fix is on. Each is
    {id, title, status, why, notes, anchor}"""
    on, out = set(options), []
    for r in bug_list():
        if not set(r['scenarios']) & set(scenarios): continue
        if r['status'] == 'fixed-by-option':
            if not r['option'] or all(o in on for o in r['option']): continue
            why = 'its fix is off (' + ', '.join(o for o in r['option'] if o not in on) + ')'
        else:
            why = {'left': 'kept as the original', 'candidate': 'no fix is built yet', 'parked': 'parked: waiting on something else'}[r['status']]
        out.append({'id': r['id'], 'title': r['title'], 'status': r['status'], 'why': why, 'notes': r['notes'], 'anchor': r['anchor']})
    return out


def unavailable_for(cat, template):
    """{mod id: why not}: the mods this template can't take (its own list, and mods for scenarios it doesn't include)"""
    out = {}
    if template['accepts'] == 'none': return out
    scen = set(template['scenarios'])
    for m in cat.items.values():
        if m['kind'] != 'mod' or m['id'] in template['includes']: continue
        if m['id'] in template['excludes']:
            out[m['id']] = f'{template["name"]} doesn\'t have this.'
        elif m['adds_characters'] and template['fixed_cast']:
            out[m['id']] = f'{template["name"]} keeps the original {ORIGINAL_CHARS} characters.'
        elif m['multi_campaign'] and len(scen) < 2:
            out[m['id']] = f'It joins more than one campaign, and {template["name"]} has one.'
        elif m['applies_to'] and not scen & set(m['applies_to']):
            out[m['id']] = (f'It changes {" and ".join(SLOT_NAMES[s] for s in m["applies_to"])}, '
                            f'which {template["name"]} doesn\'t include.')
    return out


def linked_set(env):
    """what is linked: the discs the player's images identify (S1, S2, S3, PD) and 'patch' (the translation patch folder)"""
    out = {s for s, d in (env.get('discs') or {}).items() if d.get('state') in ('ok', 'other-version') and d.get('slot') == s}
    if (env.get('patch') or {}).get('state') == 'ok': out.add('patch')
    return out


def core_for(cat, template, unavailable, linked, optional=False):
    """the Core mods a template has on: every mod in a locked folder that the template can take (not excluded, not for a
    campaign it hasn't), is linked where it needs a disc or the patch folder, and is no Extension (those turn on by need).
    The template that accepts nothing (Base) has none. OPTIONAL: the unlocked items of Core's scope instead (Quality of
    life): on by default, the player can switch each off"""
    if template['accepts'] == 'none': return []
    return [m['id'] for m in sorted(cat.items.values(), key=lambda m: m['_sort'])
            if m['kind'] == 'mod' and m['optional_core' if optional else 'core'] and not m['extension'] and not m['built_in'] and m['id'] not in unavailable
            and m['id'] not in template['includes'] and (not m.get('needs_linked') or m['needs_linked'] in linked)]


def extensions_of(cat):
    return sorted((m for m in cat.items.values() if m['extension']), key=lambda m: m['_sort'])


def _names(ms):
    n = [m['name'] for m in ms]
    return n[0] if len(n) == 1 else ', '.join(n[:-1]) + ' and ' + n[-1] if len(n) <= 3 else ', '.join(n[:2]) + f' and {len(n) - 2} more'


def extension_reason(cat, x, mods):
    """why the Extension X is needed by MODS (manifests): None, or (a sentence start, the reason): mods that name it in
    needs_extensions, and mods that add what its auto rule watches (items, characters)"""
    wants = [m for m in mods if x['id'] in m['needs_extensions']]
    what = (x.get('auto') or {}).get('adds')
    adders = [m for m in mods if what and m['id'] != x['id'] and (what in m['adds'] or (what == 'characters' and m['adds_characters']))]
    parts = []
    if adders:
        parts.append(f'{_names(adders)} {"adds" if len(adders) == 1 else "add"} {what}')
    if wants:
        parts.append(f'{_names(wants)} {"needs" if len(wants) == 1 else "need"} it')
    return None if not parts else (f'{x["name"]} is needed: ' + ' and '.join(parts), ' and '.join(parts))


def plan(cat, sel, env):
    """ENV: {discs: {slot: discs.identify() result}, patch: discs.patch_folder() result, output_dir,
    recipes: {name: check(plan) -> [problems]}}"""
    sel = sel or {}
    templates = cat.templates()
    tid = sel.get('template') or sel.get('edition') or sel.get('preset')     # the old names of the key
    template = cat.items.get(LEGACY_IDS.get(tid, tid))
    if not template or template['kind'] != 'template':
        template = cat.default_template()
    issues, reasons = [], []
    if template is None:
        return {'template': None, 'on': [], 'issues': [{'level': 'bad', 'text': 'The catalog has no templates.'}],
                'can_build': False, 'reasons': ['The catalog has no templates.'], 'discs': [], 'limits': []}
    target = sel.get('target') if sel.get('target') in template['targets'] else template['target']
    save_targets = list(TARGETS[target]['saves'])         # where this target can save; the player picks one
    save_target = sel.get('save_target') if sel.get('save_target') in save_targets else (
        template['save_target'] if template['save_target'] in save_targets else save_targets[0])
    unavailable = unavailable_for(cat, template)
    linked = linked_set(env)
    not_linked = [i for i, m in cat.items.items() if m['kind'] == 'mod' and m.get('needs_linked') and m['needs_linked'] not in linked]
    core = core_for(cat, template, unavailable, linked)
    locked = [i for i in template['includes'] if i in cat.items] + [i for i in core if i not in template['includes']]
    optional = core_for(cat, template, unavailable, linked, optional=True)       # Core's unlocked items: on unless the player turned them off
    disabled = {i for i in (sel.get('disabled') or []) if isinstance(i, str)}
    optional_on = [i for i in optional if i not in disabled and i not in locked]
    built_in = [i for i, m in cat.items.items() if m['built_in'] and m['kind'] == 'mod']
    asked = [i for i in sel.get('enabled', []) if i in cat.items and cat.items[i]['kind'] == 'mod' and i not in locked
             and i not in unavailable and i not in built_in and i not in not_linked and not cat.items[i]['extension']
             and i not in optional]
    ignored = []
    if template['accepts'] == 'none':
        ignored, asked = asked, []
        if ignored:
            issues.append({'level': 'info', 'text': f'{template["name"]} keeps the original game, so '
                                                    + ('the mod you ticked isn\'t used.' if len(ignored) == 1 else
                                                       f'the {len(ignored)} mods you ticked aren\'t used.')})
    on = locked + optional_on + [i for i in asked if i not in locked]
    # Extensions: on automatically, exactly the ones the chosen mods need, each with its reason
    auto = {}
    for x in extensions_of(cat):
        why = extension_reason(cat, x, [cat.items[i] for i in on])
        if not why: continue
        if x['id'] in unavailable:
            issues.append({'level': 'bad', 'item': x['id'],
                           'text': f"{x['name']} is needed ({why[1]}), but {template['name']} doesn't have it."})
            continue
        on.append(x['id']); locked.append(x['id']); auto[x['id']] = f'on because {why[1]}'
    on.sort(key=lambda i: cat.load_order(cat.items[i]))           # the load order: Core, Gaiden, Sync, Characters, Packages, Mods, Tweaks
    onset = set(on)
    for i in on:
        m = cat.items[i]
        for r in m['requires']:
            if r in cat.items and r not in onset:
                issues.append({'level': 'bad', 'text': f'{m["name"]} needs {cat.items[r]["name"]}.', 'fix': {'enable': r},
                               'item': i, 'other': r, 'tech': f'requires: {i} -> {r} (not on)'})
        for c in m['conflicts']:
            if c in onset and (c > i or i not in cat.items[c]['conflicts']):
                off = i if i not in locked else c if c not in locked else None      # the side the player can turn off
                issues.append({'level': 'bad', 'text': f'{m["name"]} can\'t be used with {cat.items[c]["name"]}.',
                               'fix': {'disable': off} if off else None, 'item': i, 'other': c,
                               'tech': f'conflicts: {i} <-> {c} (both on)'})
        if m['target_notes'].get(target):
            issues.append({'level': 'warn', 'item': i, 'text': f'{m["name"]}: {m["target_notes"][target]}',
                           'tech': f'target_notes: {i} with target {target}'})
    planned = [i for i in on if cat.items[i]['status'] == 'planned']
    content = set(template['scenarios']) | {s for i in on for s in cat.items[i]['discs']}
    for i in on:
        m = cat.items[i]
        if m['applies_to'] and not content & set(m['applies_to']):
            issues.append({'level': 'info', 'item': i, 'text': f'{m["name"]} changes '
                           + ', '.join(SLOT_NAMES[s] for s in m['applies_to']) + ', which this build doesn\'t include.'})
    # discs: the template's and every mod's; the form (original or translated) the strictest asks
    need, forms = {}, {}
    for m in [template] + [cat.items[i] for i in on]:
        for s in m['discs']:
            need.setdefault(s, []).append(m['id'])
        for s, f in m['disc_forms'].items():
            if f != 'either':
                if forms.get(s, f) != f:
                    issues.append({'level': 'bad', 'text': f'{SLOT_NAMES[s]}: one choice needs the original disc, '
                                                           f'another the translated one.'})
                forms[s] = f
    dl, japanese_original = [], []
    for s in SLOTS:
        if s not in need: continue
        d = (env.get('discs') or {}).get(s) or {'state': 'missing', 'message': 'No disc chosen.'}
        want = forms.get(s, 'either')
        got = 'translated' if d.get('translated') else 'original' if d.get('state') in ('ok', 'other-version') else None
        ok = d.get('state') == 'ok' and d.get('slot') == s and (want == 'either' or want == got)
        why = '' if ok else (d.get('message') or (f'This is {d.get("game") or "another disc"}.' if d.get('slot') != s else
                             f'This build needs the {"English translation" if want == "translated" else "original"} '
                             f'of {SLOT_NAMES[s]}.'))
        if d.get('state') == 'ok' and d.get('slot') != s: why = f'This is {d.get("game")}, not {SLOT_NAMES[s]}.'
        if ok and got == 'original' and d.get('region') == 'Japan': japanese_original.append(s)
        dl.append({'slot': s, 'name': SLOT_NAMES[s], 'form': want, 'have': got, 'ok': ok, 'why': why, 'game': d.get('game'),
                   'path': d.get('path'), 'for': need[s], 'region': d.get('region')})
    patch = None
    if any(cat.items[i]['patch_data'] for i in on):
        p = env.get('patch') or {'state': 'missing'}
        names = set(p.get('items', []))
        def patcher_items(m):               # the patcher folders an item reads (a merged item may read several)
            return [x for x in [(m.get('source') or {}).get('item')] + list(m.get('x-patcher-items') or []) if x]
        missing = [cat.items[i]['name'] for i in on if cat.items[i]['patch_data'] and
                   any(x not in names for x in patcher_items(cat.items[i]))]
        patch = {'ok': p.get('state') == 'ok' and not missing, 'path': p.get('path'), 'message': p.get('message'),
                 'missing': missing}
    # an original Japanese disc builds in Japanese unless the translation is linked (the user, 13 Nov 2026: the translation
    # is not a mod; linked = the build takes its English text and the engine changes the text needs, nothing else from the
    # patcher; unlinked = not done)
    translation_linked = (env.get('patch') or {}).get('state') == 'ok'
    japanese_text = []
    for s_ in japanese_original:
        if not translation_linked:
            japanese_text.append(s_)
            issues.append({'level': 'info', 'text': f'{SLOT_NAMES[s_]} is the original Japanese disc and the English translation '
                                                    f'isn\'t linked (Discs tab), so it builds in Japanese.'})
    # Japanese text in a build that changes the game leaves no spare main memory: it needs the 4 MB cartridge (Q49, 13 Nov 2026)
    japanese_multi = bool(japanese_text) and template['accepts'] != 'none'
    if japanese_multi and target == 'none':
        issues.append({'level': 'warn', 'fix': {'target': 'cart'} if 'cart' in template['targets'] else None,
                       'tech': 'japanese text + changed build + target none: no spare main memory',
                       'text': 'This build keeps the original Japanese text, which leaves no spare main memory for the extra data a '
                               'changed or multi-scenario build needs: it needs the 4 MB RAM cartridge.'})
    # limits: the template's, then each mod's changes in order, then the target's budgets
    limits, order, tinfo = {}, [], TARGETS[target]
    for lim in template['limits']:
        limits[lim['id']] = dict(lim); order.append(lim['id'])
    settings = {i: setting_values(cat.items[i], (sel.get('settings') or {}).get(i), template['setting_ranges'].get(i))
                for i in on}
    def apply(changes, by):
        for ch in changes:
            cur = limits.get(ch['id'])
            if cur is None:
                cur = limits[ch['id']] = {'id': ch['id'], 'label': ch.get('label', ch['id'])}; order.append(ch['id'])
            if 'set' in ch: cur['value'] = ch['set']
            if 'add' in ch and isinstance(cur.get('value'), (int, float)): cur['value'] = cur['value'] + ch['add']
            for k in ('max', 'text', 'note', 'unit', 'label', 'estimate'):
                if k in ch: cur[k] = ch[k]
            cur.setdefault('by', []).extend(by)
    for i in on:
        apply(cat.items[i]['limits'], [cat.items[i]['name']])
    # the cast: the original 60 plus what the chosen mods add (no fixed count); the list grows to fit
    char_mods = [i for i in on if cat.items[i]['adds_characters']]
    added, tight = sum(cat.items[i]['adds_characters'] for i in char_mods), False
    total = ORIGINAL_CHARS + added
    if added:
        more, more_issues = character_costs(total, target)
        apply(more, [cat.items[i]['name'] for i in char_mods])
        for x in more_issues: issues.append(dict(x, item=char_mods[0]))
        tight = bool(more_issues)
    characters = {'base': ORIGINAL_CHARS, 'added': added, 'total': total, 'max': CHAR_MAX, 'mods': char_mods}
    if 'ram' in limits:                                   # the target's budgets
        limits['ram'].update(max=tinfo['ram'], unit='bytes', estimate=True)
        limits['ram']['note'] = (limits['ram'].get('note', '') + ' ' + tinfo['ram_note']).strip()
    sinfo = SAVE_TARGETS[save_target]
    fits_internal = None
    if 'save' in limits:                                  # the chosen save target's budget: save size is a limit like RAM
        sv = limits['save']
        if isinstance(sv.get('value'), (int, float)):
            sv['max'] = sinfo['bytes']; sv['unit'] = 'bytes'
            if sinfo['estimate']: sv['estimate'] = True
            sv['note'] = (sv.get('note', '') + ' ' + sinfo['text']).strip()
            fits_internal = sv['value'] <= SAVE_TARGETS['internal']['bytes']
            where = sinfo['name']
            if fits_internal and save_target == 'internal': detail = f'fits, {save_blocks(sv["value"])} of 510 blocks'
            elif fits_internal: detail = 'it would fit the internal memory too'
            elif save_target == 'external': detail = "needed: it doesn't fit the internal memory"
            else: detail = "doesn't fit: needs the external backup cartridge"
            limits['save_where'] = {'id': 'save_where', 'label': 'Saves to', 'text': f'{where} ({detail})'}
            order.insert(order.index('save') + 1, 'save_where')
    ram_used = limits.get('ram', {}).get('value') or 0
    needs_cart = ram_used > TARGETS['none']['ram']
    wants_cart = needs_cart or japanese_multi
    cart_text = {'none': 'Not used' if not wants_cart else 'Needed, and this target has none',
                 'cart': 'Needed' if wants_cart else 'Not needed',
                 'emulator': 'Turn the emulator\'s on' if wants_cart else 'Not needed'}[target]
    limits['cart'] = {'id': 'cart', 'label': '4 MB RAM cartridge', 'text': cart_text}
    if 'cart' not in order: order.append('cart')
    if added and total <= CHAR_MAX and 'save' in limits:        # the effect of the cast, in plain words
        issues.append({'level': 'info', 'item': char_mods[0], 'text': (
            f'{total} characters (the original {ORIGINAL_CHARS} and {added} added): '
            f'about {extra_ram(total):,} bytes more main memory, and the biggest save (a battle, with its 60 enemy slots) is '
            f'{limits["save"]["value"]:,} bytes, '
            + ('so it fits the internal memory' if fits_internal else 'so it needs the external backup cartridge, not the internal memory')
            + f'. The 4 MB RAM cartridge is {"needed" if needs_cart else "not needed" + (", though advised (see the warning)" if tight else "")}. The engine holds up to {CHAR_MAX} characters.')})
    lout = []
    for k in order:
        lim = dict(limits[k])
        src = lim.pop('from_disc', None)
        if src:
            d = (env.get('discs') or {}).get(src) or {}
            lim['value'] = d.get('mib') if d.get('state') == 'ok' else None
            if lim['value'] is None: lim['note'] = (lim.get('note', '') + ' Shown once your ' + SLOT_NAMES[src] + ' disc is found.').strip()
        v, mx = lim.get('value'), lim.get('max')
        lim['over'] = isinstance(v, (int, float)) and isinstance(mx, (int, float)) and v > mx
        if lim['over']:
            if k == 'ram':
                cart_fix = {'target': 'cart'} if 'cart' in template['targets'] else None
                issues.append({'level': 'bad', 'fix': cart_fix,
                               'text': f'This build needs more spare memory than {tinfo["name"].lower()} has '
                                       f'({v:,.0f} of {mx:,.0f} bytes).' + (' Choose the 4 MB cartridge.' if cart_fix and target == 'none' else '')})
            elif k == 'characters':
                issues.append({'level': 'bad', 'item': char_mods[0] if char_mods else None,
                               'text': f'The character mods you chose bring the force to {v:,.0f} characters. '
                                       f'The engine holds up to {CHAR_MAX} characters; turn off some character mods.'})
            elif k == 'save':
                where = sinfo['name'].lower()
                if save_target == 'internal' and 'external' in save_targets:
                    fix = {'save_target': 'external'}
                    why = (f"The save ({v:,.0f} bytes) doesn't fit the {where} ({mx:,.0f} bytes). It needs the external "
                           f'backup cartridge: choose it under "Saves to", or use fewer characters.')
                elif save_target == 'internal':
                    fix = None
                    why = (f"The save ({v:,.0f} bytes) doesn't fit the {where} ({mx:,.0f} bytes), and this target has no slot for "
                           f"an external backup cartridge (the 4 MB RAM cartridge takes it). Use fewer characters, or build for "
                           f"No cartridge or the emulator.")
                else:
                    fix = None
                    why = f"The save ({v:,.0f} bytes) doesn't fit the {where} ({mx:,.0f} bytes)."
                issues.append({'level': 'bad', 'text': why, 'fix': fix})
            else:
                issues.append({'level': 'bad', 'text': f'{lim["label"]}: {v:,.0f} is more than the {mx:,.0f} that fit.'})
        lout.append(lim)
    # hardware readiness and known issues (capabilities 7 and 8)
    mib_lim = next((x for x in lout if x['id'] == 'disc'), None) or {}
    mib, mib_est = mib_lim.get('value'), bool(mib_lim.get('estimate'))
    if not isinstance(mib, (int, float)):
        mib, mib_est = estimate_disc_mib(content), True
    base = 'S3' if any(x['slot'] == 'S3' for x in dl) else dl[0]['slot'] if dl else None
    regions = {d['region'] for d in dl if d['slot'] == base and d.get('region')}
    hw = hardware_verdict({
        'target': target, 'needs_cart': wants_cart or target == 'cart', 'japanese_multi': japanese_multi,
        'ram_over_none': needs_cart, 'save_bytes': limits.get('save', {}).get('value'), 'fits_internal': fits_internal,
        'disc_mib': mib, 'disc_estimate': mib_est, 'regions': regions, 'emulator_target': target == 'emulator',
        'over': [f'{x["label"].lower()} is over its limit' for x in lout if x.get('over') and x['id'] not in ('ram', 'save', 'disc')]})
    opts_on = sorted({o for i in on for o in cat.items[i]['switches']})
    known = {'original': original_bugs_present(content, opts_on),
             'mods': [{'mod': i, 'name': cat.items[i]['name'], 'text': t} for i in on for t in cat.items[i]['known_issues']]}
    # can it build?
    if template['status'] != 'available': reasons.append(f'{template["name"]} is planned: it can\'t be built yet.')
    if planned:
        reasons.append(f'{cat.items[planned[0]]["name"]} is planned, not ready yet.' if len(planned) == 1 else
                       f'{len(planned)} of the chosen changes are planned, not ready yet (marked in the list).')
    recipe = template.get('recipe')
    recipes = env.get('recipes') or {}
    if template['status'] == 'available' and recipe not in recipes:
        reasons.append(f'This builder can\'t make {template["name"]} yet.')
    for d in dl:
        if not d['ok']: reasons.append(f'{d["name"]}: {d["why"]}')
    if patch and not patch['ok']:
        reasons.append('The translation\'s patch folder: ' + (patch['message'] if patch['missing'] == [] else
                       'it lacks ' + ', '.join(patch['missing'][:4])))
    reasons += [x['text'] for x in issues if x['level'] == 'bad']
    if not env.get('output_dir'): reasons.append('Choose a folder for the finished disc image.')
    files = [dict(f, mod=i) for i in on for f in cat.items[i]['files']]
    result = {'template': template['id'], 'on': on, 'locked': locked, 'ignored': ignored, 'planned': planned,
              'core': [i for i in on if cat.items[i]['core'] and not cat.items[i]['extension']], 'auto': auto,
              'optional_core': optional_on, 'optional_off': [i for i in optional if i not in optional_on],
              'not_linked': not_linked, 'load_order': {i: cat.load_order(cat.items[i]) for i in on},
              'sections': [n for n, _ in cat.sections()],
              'built_in': built_in, 'unavailable': unavailable, 'target': target, 'targets': template['targets'],
              'needs_cart': needs_cart, 'save_target': save_target, 'save_targets': save_targets,
              'fits_internal': fits_internal, 'needs_backup': fits_internal is False,
              'setting_ranges': template['setting_ranges'], 'characters': characters,
              'issues': issues, 'discs': dl, 'patch': patch, 'limits': lout, 'files': files,
              'switches': opts_on,
              'settings': settings, 'hardware': hw, 'known_issues': known,
              'recipe': recipe, 'output_dir': env.get('output_dir'), 'output_name': template.get('output_name') or template['name']}
    if not reasons and recipe in recipes:
        reasons += recipes[recipe](result)
    result['reasons'] = list(dict.fromkeys(reasons))
    result['can_build'] = not result['reasons']
    return result


def template_switches(cat, template_id):
    """the build switches a template has on before the player changes anything: those of its locked mods and its defaults"""
    m = cat.items[template_id]
    un, links = unavailable_for(cat, m), set(LINKS)                      # every disc and the patch folder taken as linked
    core = core_for(cat, m, un, links) + core_for(cat, m, un, links, optional=True)     # Core's unlocked items are on by default
    return sorted({o for i in list(m['includes']) + list(m['defaults']) + core if i in cat.items for o in cat.items[i]['switches']})


preset_options = template_switches        # the old name (before 13 Nov 2026), kept for the project's other tools


def main():
    cat = load()
    if '--tree' in sys.argv:
        def show(nodes, ind=0):
            for n in nodes:
                if n['type'] == 'folder':
                    print('  ' * ind + f'[{n["name"]}]'); show(n['children'], ind + 1)
                else:
                    m = cat.items[n['id']]
                    print('  ' * ind + f'{"(o)" if m["kind"] == "template" else "[ ]"} {m["name"]}  ({m["status"]})')
        show(cat.tree())
    n = len(cat.items)
    print(f'{n} manifests ({sum(m["kind"] == "template" for m in cat.items.values())} templates, '
          f'{sum(m["status"] == "available" for m in cat.items.values())} available); {len(cat.problems)} problems')
    for p in cat.problems: print('  ' + p)
    return 1 if cat.problems else 0


if __name__ == '__main__':
    sys.exit(main())
