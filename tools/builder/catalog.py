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
import wording

FORMAT = 2                      # the format written today; FORMATS are the ones read (1: pass 1, no data files)
FORMATS = (1, 2)
KINDS = ('mod', 'template', 'preset', 'edition')     # 'preset' and 'edition' are the old names of 'template': read, never written
TEMPLATE_KINDS = ('template', 'preset', 'edition')
LEGACY_IDS = {'reference': 'base',            # the Base template's id before 13 Nov 2026
              'complete-s1': 'definitive-s1', 'complete-s2': 'definitive-s2', 'complete-s3': 'definitive-s3', 'complete-pd': 'definitive-pd'}   # renamed 15 Nov 2026


def is_template(m):
    return m.get('kind') in TEMPLATE_KINDS
STATUSES = ('available', 'planned')
SLOTS = ('S1', 'S2', 'S3', 'PD')
SLOT_NAMES = wording.names('slot.', SLOTS)                       # the discs' names, read live from wording.xlsx
FORMS = ('original', 'translated', 'either')
SETTING_TYPES = ('bool', 'choice', 'int', 'seed', 'text', 'folder', 'names')   # names: {character id: name} (Rename characters: renames.py)
ID_RE = re.compile(r'[a-z0-9][a-z0-9-]{0,63}')


TARGETS = {
    # what a build is for. ram: the budget the limits panel measures against (bytes). saves: where it may save.
    # The words (name, text, ram_note) are target.<id>.* in wording.xlsx
    'none': wording.Record('target.none.', ('name', 'text', 'ram_note'), {'ram': 20480, 'saves': ('internal', 'external')}),
    'cart': wording.Record('target.cart.', ('name', 'text', 'ram_note'), {'ram': 20480 + 4194304, 'saves': ('internal',)}),
    'emulator': wording.Record('target.emulator.', ('name', 'text', 'ram_note'), {'ram': 20480 + 4194304, 'saves': ('internal', 'external')}),
}
CART_USER_SWITCHES = {'CART_CODE', 'CART_CODE_TEST', 'SPECIALS_CART', 'BANK_DIR_ON_CART', 'EXTENDED_CHARS', 'EXTENDED_ITEMS'}     # engine switches that read or run from the cartridge: no use without it (the read cache is safe: it checks the ID)
SAVE_TARGETS = {
    # where a save goes: the file size it has to fit (bytes). The words (name, text) are save_target.<id>.* in wording.xlsx
    'internal': wording.Record('save_target.internal.', ('name', 'text'), {'bytes': 29548, 'estimate': False}),
    'external': wording.Record('save_target.external.', ('name', 'text'), {'bytes': 524288, 'estimate': True}),
}
FILE_CATEGORIES = wording.names('file_category.', ('text', 'names', 'tables', 'portraits', 'art', 'sprites', 'models', 'music', 'sounds', 'maps'))
FILE_ACTIONS = ('replaces', 'adds', 'changes')    # (16 Dec 2026) changes: a table's override rows (tables only: table_changes_problems)
CODE_EXT = {'.exe', '.dll', '.com', '.bat', '.cmd', '.ps1', '.psm1', '.vbs', '.vbe', '.wsf', '.js', '.mjs', '.jse', '.py', '.pyw',
            '.pyc', '.sh', '.bash', '.jar', '.msi', '.scr', '.lnk', '.c', '.h', '.cpp', '.s', '.asm', '.so', '.dylib', '.app',
            '.apk', '.cs', '.rb', '.pl', '.lua'}
FILE_MAX_MIB = 64
BADGES = ('SF3Sync', 'Premium Disc', 'Translation patcher')
FIELDS = {'format', 'id', 'kind', 'name', 'category', 'summary', 'description', 'changes', 'discs', 'disc_forms',
          'applies_to', 'patch_data', 'switches', 'off_switches', 'setting_switches', 'options', 'settings', 'status', 'requires', 'conflicts', 'notes', 'source',
          'limits', 'order', 'includes', 'defaults', 'accepts', 'recipe', 'output_name', 'author', 'version', 'files',
          'built_in', 'scenarios', 'excludes', 'targets', 'target', 'target_notes', 'developer', 'save_target',
          'setting_ranges', 'adds_characters', 'fixed_cast', 'known_issues', 'needs_extensions', 'auto', 'adds', 'needs_linked', 'steps', 'adds_battles', 'adds_specials', 'adds_items',
          'keeps_fields', 'component_of', 'default_off', 'unlocked', 'hidden', 'guest_characters',
          'shown_unlinked', 'multi_campaign', 'default', 'standalone_of', 'preset_of', 'text_choice', 'with_extension', 'cart_only', 'cart_safe_without', 'cart_in', 'with_mods', 'starts_off', 'pc_only'}
LINKS = SLOTS + ('patch', 'jp-original')      # what a mod's (or a choice's) needs_linked can name: a disc, the translation patch folder, or an original Japanese disc (jpfont.find_japanese_disc, 10 Dec 2026)
ADDS = ('items', 'characters', 'specials', 'battles', 'gaidens', 'rounds', 'fields')  # what a mod can say it adds (an Extension's auto rule names one)
# (14 Dec 2026, round 102 SH4) what a Builder setting can give an Extension's auto rule ("given"): on whenever the setting is given
# (the plan's env 'given': {setting: value}, server.make_plan); shop_inventories: the owner's shop inventories workbook (recipes.shop_workbook)
GIVEN = ('shop_inventories',)
# (23 Nov 2026, the Storage Extension, save stage h; the user: "Certain mods which affect those 'removed' areas of character
# storage would necessitate bringing them back", then "We need to spit out resistances, and elemental damage bonuses, and
# weapon type also") the field groups the unified save leaves out and rebuilds, which a mod that changes them names in
# its "keeps_fields": {group: (the switch, bytes in the save)}. Keep equal to save_unified.h SU_KEEP and
# tools/save_unified.py KEEP_GROUPS (57 non-heroes' names, 60 characters for the others)
KEEP_FIELDS = {'names': ('SAVE_KEEP_NAMES', 57 * 15), 'specials': ('SAVE_KEEP_SPECIALS', 60 * 12),
               'turns_regen': ('SAVE_KEEP_TURNS_REGEN', 60 * 3), 'resistances': ('SAVE_KEEP_RESISTANCES', 60 * 8),
               'element': ('SAVE_KEEP_ELEMENT', 60 * 1), 'weapon_types': ('SAVE_KEEP_WEAPON_TYPES', 60 * 4),
               'accessory_types': ('SAVE_KEEP_ACCESSORY_TYPES', 60 * 4), 'class_rest': ('SAVE_KEEP_CLASS_REST', 60 * 11)}
# (26 Nov 2026, round 37: "A), unless the character (Domaric/Melinda/Rogan) has been added by a mod, in which case they're
# treated as a full party member for their temporary stint"; 3 Dec 2026, round 84, DK1 ADDS: "There should be an individual
# tweak for all of the mentioned characters. If the player also installs the relevant character mod, that mod would need to
# prevent its related Tweak switch from turning on.") the guests a mod can add as a character of its own, in its manifest's
# "guest_characters": {guest: the character's engine id}, each with its control Tweak and the engine switch: a mod ON naming
# the guest sets GUEST_CHAR_<GUEST> = id + 1 (that character is a full member while the game deploys it as a computer-controlled
# guest, decomp/include/options.h), and that mod with the guest's Tweak is a conflict (guest_blocks(): a "bad" plan issue on the
# Tweak with a Turn off). The Royal Guards are no character, so not here
GUEST_CHARACTERS = {'domaric': ('control-domaric', 'GUEST_CHAR_DOMARIC'), 'rogan': ('control-rogan', 'GUEST_CHAR_ROGAN'),
                    'melinda': ('control-melinda', 'GUEST_CHAR_MELINDA'), 'donhort': ('control-donhort', 'GUEST_CHAR_DONHORT'),
                    'kahn': ('control-kahn', 'GUEST_CHAR_KAHN')}
GUEST_CHAR_IDS = range(0, 127)  # engine character ids (registry_chars.h: 0-126; 60 the leader alias, 127 the scratch record)
STORAGE_HEAD = 4                # the storage block's head in the save
SAVE_UNIFIED_BYTES = 18876      # the unified save without blocks (save_unified.h SU_BLOCKS_AT; 24 Nov 2026: + the place's name)
CAMPAIGN_BLOCK = 2652           # the campaign block, the all-in-one templates (the Synchronology; battle numbering off)
BESTIARY_BLOCK = 4750           # the Bestiary Trackers' block (save_unified.h SU_BT_BLOCK: 4 + 339 x 14; tools/save_unified.py BLOCKS 'bestiary_trackers')
SKILL_BLOCK = 544               # the Skill Tree's block (save_unified.h SU_SKILL_BLOCK: 4 + 540; tools/save_unified.py BLOCKS 'skill_tree')
CONT_BLOCK = 3204               # (22 Dec 2026, wfw1: the owner's WX3 A) the Synchronology's continuation block (save_unified.h SU_CONT_BLOCK:
                                # 4 + the waiting battle's record 1,600 + the waterfall's restart copy 1,600; the item 'chronological-cut')
X032_SAVE_BUF = 24344           # X032's save buffer (save_unified.h SU_BUF_BYTES, 0x0609075C-0x06096673)
X032_BUFFER = 26428             # (wfw1) the most a save can be: with a save larger than the buffer the build moves the file menu's
                                # list memory (place names, order, directory, new name) into the chapter sector and the buffer runs
                                # to the file records at 0x06096E98 (save_unified.h SU_BIG, SU_ROOM; SAVE_FORMAT.md 11.5.4). Until this
                                # date 24,344 + 1,024 here: the 1,024 bytes behind the buffer were taken as free, but x032_list keeps
                                # the place names there (SU_PLACES, 1,008 bytes), so they were not
RENAME_ITEM = 'rename-characters'   # the hidden item behind the Characters tab (renames.py, static/js/pages/characters.js)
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
    # (10 Dec 2026, notes row 4) a section with "optional_core": true (Features) is Core's scope without Core's lock: its
    # items are on by default and the player can switch each off, as Quality of life was under Core
    scoped = any(marks) or any(folders.get(tuple(path[:i + 1]), {}).get('optional_core') for i in range(len(path)))
    return locked, bool(scoped and not locked)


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
        self.config = {'cats': [], 'rows': []}      # the Config page's rows (data/config_rows.json, see load_config)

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
                                                             'framework': bool(meta.get('framework')), 'section': bool(meta.get('section')), 'package': bool(meta.get('package')),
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
        return {'items': items, 'tree': self.tree(), 'problems': self.problems, 'slots': SLOT_NAMES.asdict(),
                'sections': [n for n, _ in self.sections()],
                'targets': {k: {'name': t['name'], 'text': t['text'], 'saves': list(t['saves'])} for k, t in TARGETS.items()},
                'save_targets': {k: {'name': t['name'], 'text': t['text'], 'bytes': t['bytes']} for k, t in SAVE_TARGETS.items()},
                'file_categories': FILE_CATEGORIES.asdict(), 'config': self.config}


BUILD_STEP_SWITCHES = {'FIX_MAP_ANIMS', 'PD_PORTRAITS', 'FIX_SPRITES', 'JANE_PD_DATA', 'GROWTH_RANDOMIZER', 'GROWTH_METHOD', 'GROWTH_LEVEL_CAP',
                      'GROWTH_PROMO_CAP', 'GROWTH_SCOPE', 'EFFECTS_FROM_C', 'SPECIALS_TABLE', 'S1_TOWN_GUIDE', 'EXTENDED_ITEMS_TEST'}
                                             # switches a build step tests, not C (the check below; S1_HQ_BOOKCASE until
                                             # X008 tested it, 24 Nov 2026; LEADERS_SPEAK until S1's scene C tested it for
                                             # the answer's line, 26 Nov 2026, round 39; FIX_TITLE_COLUMN until S3's title
                                             # scene X1OPMOV tested it, 15 Dec 2026: now in BUILD_DATA_SWITCHES; EXTENDED_ITEMS_TEST,
                                             # 22 Dec 2026, xit2: the item block's SYNTHETIC test rows, tools/data/items_block.py)
# switches whose DATA a build step makes beyond the C (a build made with the switch on differs in data from one made with it off, though the C
# is a run-time test or the same): a launcher or installer that turns one of these on for an install made without it has to say so (SF3PC's
# launcher warns from this list; review rev3 P3, 10 Dec 2026). A sibling of BUILD_STEP_SWITCHES, which only exempts switches no C tests from
# the check above; these may be C-tested too. POISON_ELEMENT: the ninth (Poison) icon, the monster rows' and X019 records' Poison
# resistance, the relink-time poison pass (tools/builder/banks_build.py poison_modules); ROGAN_JOINS: S2 X5BTL63's lines 0x9B9 / 0x9BA
# (tools/text/added_lines.py), his class rows and the relink-time rogan pass (rogan_modules); SPECIALS_RAM / SPECIALS_CART: the specials block's
# layout (tools/data/specials_block.py), baked at setup from the switches; BATTLE_PREP (12 Dec 2026): the screen's file (tools/decomp/bprep_build.py);
# SYNC_EMBLEM (13 Dec 2026): the switch emblem's file (tools/decomp/emblem_build.py) and the PC's large pictures; BOOKCASE_SECTIONS (15 Dec
# 2026, found by SF3PC's test 47): X025's section rows (tools/builder/bookcase_sections.py -> bookcase_sections_gen.h, made from the discs) and,
# with FIX_S2_BOOKCASE, Scenario 2's _S2X025.BIN and _2TBOOK.BIN labels (tools/decomp/banks_build.py s2_book_sections); FIX_TITLE_COLUMN
# (15 Dec 2026, from BUILD_STEP_SWITCHES once S3's title scene X1OPMOV tested it): S3's LOGO.SPR mended (tools/disc/title_logo.py) and the
# Campaign select's Scenario 3 banner made from it
BUILD_DATA_SWITCHES = {'BATTLE_PREP', 'POISON_ELEMENT', 'ROGAN_JOINS', 'SPECIALS_RAM', 'SPECIALS_CART', 'SYNC_EMBLEM', 'BOOKCASE_SECTIONS',
                       'FIX_TITLE_COLUMN'}
WORDING_FIELDS = ('summary', 'description', 'changes', 'notes', 'known_issues')     # item.<id>.<field> in wording.xlsx, besides name
WORDING_LINES = ('changes', 'known_issues')                  # a list: one line per entry
STRAY_FIELDS = ('name', 'summary', 'description', 'changes', 'notes', 'known_issues', 'target_notes')


def apply_wording(m):
    """a project item with its display text from wording.xlsx, the only place it lives (an item's JSON holds none):
    item.<id>.name, .summary, .description, .changes, .notes, .known_issues, .target_notes.<target>, .auto_when,
    .setting.<setting id>.label / .help / .choice.<value>, .limit.<limit id>.label / .note / .text"""
    i = m.get('id')
    if not isinstance(i, str): return m
    W, p, m = wording.load(), f'item.{i}.', dict(m)
    for f in ('name',) + WORDING_FIELDS:
        if p + f in W: m[f] = wording.lines(p + f) if f in WORDING_LINES else W[p + f]
    tn = {t: W[f'{p}target_notes.{t}'] for t in TARGETS if f'{p}target_notes.{t}' in W}
    if tn: m['target_notes'] = tn
    if p + 'auto_when' in W and isinstance(m.get('auto'), dict): m['auto'] = dict(m['auto'], when=W[p + 'auto_when'])
    if isinstance(m.get('settings'), list):
        out = []
        for st in m['settings']:
            if isinstance(st, dict) and isinstance(st.get('id'), str):
                sp = f'{p}setting.{st["id"]}.'
                st = dict(st)
                for f in ('label', 'help'):
                    if sp + f in W: st[f] = W[sp + f]
                if isinstance(st.get('choices'), list):
                    st['choices'] = [dict(c, label=W[f'{sp}choice.{c["value"]}']) if isinstance(c, dict) and f'{sp}choice.{c.get("value")}' in W else c
                                     for c in st['choices']]
            out.append(st)
        m['settings'] = out
    if isinstance(m.get('limits'), list):
        out = []
        for lim in m['limits']:
            if isinstance(lim, dict) and isinstance(lim.get('id'), str):
                lp = f'{p}limit.{lim["id"]}.'
                lim = dict(lim, **{f: W[lp + f] for f in ('label', 'note', 'text') if lp + f in W})
            out.append(lim)
        m['limits'] = out
    return m


def stray_text(m):
    """the display fields a project item's JSON still holds (they belong in wording.xlsx: wording.set_text)"""
    out = [k for k in STRAY_FIELDS if k in m]
    out += [f'settings {s["id"]} {k}' for s in m.get('settings') or [] if isinstance(s, dict) for k in ('label', 'help') if k in s]
    out += [f'limits {l["id"]} {k}' for l in m.get('limits') or [] if isinstance(l, dict) and 'id' in l for k in ('label', 'note', 'text') if k in l]
    return out


def _folder_meta(root, d):
    p = os.path.join(d, FOLDER_FILE)
    meta = {}
    if os.path.isfile(p):
        try: meta = json.load(open(p, encoding='utf-8'))
        except ValueError: return {}
    rel = os.path.relpath(d, root)
    if meta and rel != '.' and os.path.normpath(root) == os.path.normpath(app_paths.CATALOG):     # the project's own folders: the words are in wording.xlsx
        base = 'folder.' + rel.replace(os.sep, '.') + '.'
        W = wording.load()
        for f in ('name', 'description'):
            if base + f in W: meta[f] = W[base + f]
    return meta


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


# ---- editions (10 Dec 2026, the owner: Base | Definitive | Enhanced, then each edition's four single-scenario discs)
# `preset_of` (Enhanced): a template that is another template's build with its own defaults. It takes the base's discs, scenarios, accepts,
# includes, excludes, targets, recipe, limits, status, save target and the like (what the file leaves out), and its `defaults` are the base's
# plus its own, so everything that tests "is this the Definitive" tests `base_template(t)`. Its name, summary, description, order and
# output_name stay its own (wording.xlsx item.<id>.*). The Base edition (`base-edition`) is a template of its own, not a preset: it leaves out
# Core items the Definitive locks, through its own `excludes` (unavailable_for: an excluded Core item is not on and cannot be ticked).
# The edition standalones are generated, not written twice: <edition>-s1 ... -pd copy the Definitive's single-scenario template and take
# `standalone_of` = the edition (excludes of both, defaults of both), so the catalog check compares them as for the Definitive's own.
PRESET_TAKES = ('discs', 'disc_forms', 'accepts', 'includes', 'excludes', 'starts_off', 'targets', 'target', 'recipe', 'limits', 'status', 'save_target',
                'scenarios', 'fixed_cast', 'multi_campaign', 'setting_ranges', 'target_notes', 'cart_only', 'cart_safe_without', 'developer', 'default_off')
EDITIONS = ('base-edition', 'enhanced')                      # the editions with single-scenario discs besides the Definitive's own
STANDALONE_SCENARIOS = ('s1', 's2', 's3', 'pd')


def base_template(t):
    """the id of the template whose build T is: its `preset_of` (Enhanced -> definitive), else its own id"""
    return t.get('preset_of') or t['id']


def derive_templates(items, problems):
    import copy
    for m in list(items.values()):
        b = m.get('preset_of')
        if m['kind'] != 'template' or not b: continue
        if b not in items or items[b]['kind'] != 'template':
            problems.append(f'{m["_file"]}: preset_of names {b}, which is not a template in the catalog'); continue
        src = items[b]
        for k in PRESET_TAKES:
            if k in src: m[k] = copy.deepcopy(src[k])
        m['defaults'] = list(dict.fromkeys(list(src['defaults']) + list(m['defaults'])))
        m['targets'] = list(src['targets'])
    for ed in EDITIONS:
        e = items.get(ed)
        if not e: continue
        for sc in STANDALONE_SCENARIOS:
            src = items.get(f'definitive-{sc}')
            if not src: continue
            g = copy.deepcopy(src)
            g['id'] = f'{ed}-{sc}'
            g['standalone_of'] = ed
            g['_file'] = f'generated:{g["id"]}'
            g['order'] = e['order'] + 1 + STANDALONE_SCENARIOS.index(sc) / 10
            g['excludes'] = list(dict.fromkeys(list(src['excludes']) + list(e['excludes'])))
            g['starts_off'] = list(dict.fromkeys(list(src.get('starts_off', [])) + list(e.get('starts_off', []))))
            g['defaults'] = list(dict.fromkeys(list(src['defaults']) + list(e['defaults'])))
            g['name'] = wording.t('template.standalone_name', edition=wording.t('template.edition_short.' + ed), scenario=wording.t('template.scenario.' + sc))
            g['summary'] = wording.t('template.standalone_summary', edition=wording.t('template.edition_short.' + ed), scenario=wording.t('template.scenario.' + sc))
            g['description'] = g['summary']
            g['changes'] = []
            g['output_name'] = wording.t('template.standalone_output', edition=wording.t('template.edition_short.' + ed), scenario=wording.t('template.scenario.' + sc))
            if ed == 'enhanced': g['preset_of'] = src['id']
            g['default'] = False
            items[g['id']] = g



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
                if not user:
                    stray = stray_text(m)
                    m = apply_wording(m)
                    if stray: problems.append(f'{rel}: {", ".join(stray)} belong in wording.xlsx (item.{m.get("id")}.*), not in the JSON: use wording.set_text')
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
    derive_templates(items, problems)
    for m in items.values():                # developer items: in a developer folder, or marked
        m['developer'] = bool(m.get('developer')) or any(
            folders.get(tuple(m['category'][:i + 1]), {}).get('developer') for i in range(len(m['category'])))
    names = {p[0] for p, meta in folders.items() if len(p) == 1 and meta.get('section')}
    for m in items.values():                # a player's mod whose category isn't one of the sections goes under Mods
        if m['_user'] and m['category'] and m['category'][0] not in names:
            m['category'] = ['Mods'] + m['category']
    for m in items.values():                # Core: in a locked folder (always on; the player can't switch it off)
        m['core'], m['optional_core'] = lock_state(folders, m['category'])
        if m.get('unlocked'): m['core'], m['optional_core'] = False, True           # (10 Dec 2026, notes row 1) in a locked folder, but optional and on by default (Leaders Speak in Unification)
        if m.get('default_off'): m['core'], m['optional_core'] = False, False       # an ordinary choice, off until ticked
        m['framework'] = any(folders.get(tuple(m['category'][:i + 1]), {}).get('framework') for i in range(len(m['category'])))
        m['extension'] = bool(m.get('auto'))
        m['section'] = m['category'][0] if m['category'] else ''
        m['_sort'] = tuple(folders.get(tuple(m['category'][:i + 1]), {}).get('order', 50) for i in range(len(m['category']))) + (m.get('order', 50),)
    for m in items.values():                # references between items
        if m.get('component_of') and m['component_of'] not in items:
            problems.append(f'{m["_file"]}: component_of names {m["component_of"]}, which is not in the catalog')
        for key in ('requires', 'conflicts', 'includes', 'defaults', 'excludes', 'needs_extensions', 'with_mods', 'starts_off'):
            for x in m.get(key, []):
                if x not in items: problems.append(f'{m["_file"]}: {key} names {x}, which isn\'t in the catalog')
                elif key in ('includes', 'defaults', 'excludes', 'needs_extensions', 'with_mods', 'starts_off') and items[x]['kind'] != 'mod':
                    problems.append(f'{m["_file"]}: {key} names {x}, a template')
                elif key == 'needs_extensions' and not items[x]['extension']:
                    problems.append(f'{m["_file"]}: needs_extensions names {x}, which is not an Extension (it has no "auto")')
        w = m.get('with_extension')
        if w and (w not in items or not items[w]['extension'] or not (items[w].get('auto') or {}).get('adds')):
            problems.append(f'{m["_file"]}: with_extension names {w}, which is not an Extension with an "adds" rule')
        elif w and not m['framework']:
            problems.append(f'{m["_file"]}: with_extension is for a Framework item (Core > Framework)')
        if m.get('pc_only') and not wording.load().get(f'item.{m["id"]}.pc_only_why'):
            problems.append(f'{m["_file"]}: pc_only needs its reason for the Saturn\'s cards, item.{m["id"]}.pc_only_why in wording.xlsx')
    if opts is not None:                    # a switch no C tests changes nothing
        idx = option_tests()
        for m in items.values():
            for o in m['switches'] + m['off_switches'] + [v['switch'] for v in (m.get('setting_switches') or {}).values() if isinstance(v, dict)] + [ex['switch'] for v in (m.get('setting_switches') or {}).values() if isinstance(v, dict) for ex in v.get('also') or []]:
                # (the films' FILM_* switches: the image step places the files, tools/disc/films.py; no C tests them;
                # BUILD_STEP_SWITCHES: a build step's own, as S1_HQ_BOOKCASE's map, tools/decomp/banks_build.py)
                if o in opts and idx is not None and not option_index.tested(idx, o) and not o.startswith('FILM_') \
                        and o not in BUILD_STEP_SWITCHES:
                    problems.append(f'{m["_file"]}: switch {o} is tested by no C, so it changes nothing')
    cat = Catalog(items, folders, problems)
    for m in items.values():
        if m['kind'] == 'template' or not m['category']: continue
        top = tuple(m['category'][:1])
        if not m['_user'] and not folders.get(top, {}).get('section'):
            problems.append(f'{m["_file"]}: its top folder {top[0]} is not a section (folder.json "section": true)')
        if m['extension'] and not m['core']:
            problems.append(f'{m["_file"]}: an Extension (it has "auto") belongs in Core')
        if m['framework'] and (m['category'][0] != 'System' or m['extension'] or m['core']):
            problems.append(f'{m["_file"]}: a Framework item belongs in the Framework folder (unlocked, no "auto")')
    for m in items.values():
        for x in (m.get('setting_ranges') or {}):
            if x not in items: problems.append(f'{m["_file"]}: setting_ranges names {x}, which is not in the catalog')
        so = m.get('standalone_of')
        if so and (so not in items or items[so]['kind'] != 'template'):
            problems.append(f'{m["_file"]}: standalone_of names {so}, which is not a template in the catalog')
    problems += standalone_problems(cat)
    cat.config = load_config(items, problems)
    return cat


CONFIG_FILE = os.path.join(app_paths.APP_DIR, 'data', 'config_rows.json')
CONFIG_KINDS = ('menu', 'feature', 'pc', 'preset', 'own')      # own (10 Dec 2026): a row of the page's own on both platforms, no item (the Colours window's, In development)
CONFIG_TYPES = ('toggle', 'list', 'slider', 'action', 'info')


def load_config(items, problems):
    """(10 Dec 2026, OS3) the Config page's rows, as data: data/config_rows.json. A row is one line of the page: a Features or Menu item
    (`item`: the same switch and the same Options as in the Mods tree), one of the PC's own settings (kind pc: no item, shown only on PC) or
    a Preset row. Its texts are in wording.xlsx (ui.config.row.<key>.label / .help / .choice.<n>; ui.config.cat.<id>, ui.config.group.<id>).
    Returns {cats: [{id, icon}], rows: [...]}; what is wrong with the file goes to PROBLEMS"""
    try:
        d = json.load(open(CONFIG_FILE, encoding='utf-8'))
    except (OSError, ValueError) as ex:
        problems.append(f'data/config_rows.json: {ex}')
        return {'cats': [], 'rows': []}
    cats = {c.get('id') for c in d.get('cats', [])}
    seen = set()
    for r in d.get('rows', []):
        k = r.get('key')
        where = f'data/config_rows.json row {k}'
        if not isinstance(k, str) or k in seen: problems.append(f'{where}: the key is missing or used twice')
        seen.add(k)
        if r.get('cat') not in cats: problems.append(f'{where}: cat {r.get("cat")} is not one of the cats')
        if r.get('kind') not in CONFIG_KINDS: problems.append(f'{where}: kind is one of {", ".join(CONFIG_KINDS)}')
        if not isinstance(r.get('group'), str): problems.append(f'{where}: no group')
        if r.get('kind') in ('menu', 'feature'):
            m = items.get(r.get('item'))
            if not m or m['kind'] != 'mod': problems.append(f'{where}: item {r.get("item")} is not a mod in the catalog')
        elif r.get('item'): problems.append(f'{where}: only a menu or feature row has an item')
        # setting: the item's Option drawn as the row's one control in place of the item's switch; setting_off: its value that is the item off
        if r.get('setting') is not None or r.get('setting_off') is not None:
            st = next((s for s in (items.get(r.get('item')) or {}).get('settings') or [] if s.get('id') == r.get('setting')), None)
            if r.get('kind') != 'feature' or not st or ('setting_off' in r or not items[r['item']]['core']) and r.get('setting_off') not in [c.get('value') for c in st.get('choices') or []]:
                problems.append(f'{where}: setting names a choice Option of the row\'s item, setting_off one of its values (left out only for an item that is always on)')
        if r.get('gate') is not None and not (r.get('kind') == 'own' and r['gate'] in items):
            problems.append(f'{where}: gate is the item an own row\'s start switch needs (kind own), a catalog item')
        # (12 Dec 2026, the owner's Config sheets) saturn_only: not on the PC (a menu row; 24 Dec 2026, the owner's "A)": or a feature row whose
        # switches the PC's C leaves out, the Saturn's Widescreen: decomp/include/widescreen.h); pc_n: the PC has only the first pc_n choices; pair: the list as two lists
        # ([first][second] = the value, each value once); inline: the item's Options on one line; more: the details window's own text;
        # paras: how many paragraphs of the item's description the details window shows (1 when left out; a blank line ends a paragraph)
        if r.get('saturn_only') and (r.get('pc_only') or r.get('kind') not in ('menu', 'feature')): problems.append(f'{where}: saturn_only is for a menu or feature row')
        if r.get('pc_n') is not None and not (r.get('t') == 'list' and isinstance(r['pc_n'], int) and 0 < r['pc_n'] < (r.get('n') or 0) and (r.get('d') or 0) < r['pc_n']):
            problems.append(f'{where}: pc_n is fewer than n, with the default d inside it')
        if r.get('pair') is not None and not (r.get('t') == 'list' and isinstance(r['pair'], list) and sorted(v for g in r['pair'] for v in g) == list(range(r.get('n') or 0))):
            problems.append(f'{where}: pair holds every value of the list once')
        if r.get('inline') and not r.get('item'): problems.append(f'{where}: inline is for a row with an item')
        if r.get('paras') is not None and not (r.get('item') and not r.get('more') and isinstance(r['paras'], int) and r['paras'] > 1):
            problems.append(f'{where}: paras is 2 or more, for a row that shows its item\'s description')
        if r.get('pc_only') and r.get('kind') != 'pc': problems.append(f'{where}: pc_only is for the PC\'s own rows (kind pc)')
        if r.get('kind') == 'pc' and not r.get('pc_only'): problems.append(f'{where}: a kind pc row is pc_only')
        if r.get('t') is not None and r['t'] not in CONFIG_TYPES: problems.append(f'{where}: t is one of {", ".join(CONFIG_TYPES)}')
        if r.get('t') == 'list' and not (isinstance(r.get('n'), int) and isinstance(r.get('d'), int) and 0 <= r['d'] < r['n']):
            problems.append(f'{where}: a list row needs n and a default d inside it')
        if r.get('pc_key') is not None and not (r.get('kind') == 'pc' and isinstance(r['pc_key'], str) and re.fullmatch(r'[a-z_]+\.[a-z_]+', r['pc_key'])):
            problems.append(f'{where}: pc_key is the sf3pc.ini section.key of a PC row')
        if r.get('pc_values') is not None and not (r.get('t') in ('list', 'toggle') and isinstance(r['pc_values'], list) and len(r['pc_values']) == (r.get('n') if r['t'] == 'list' else 2)):
            problems.append(f'{where}: pc_values holds one ini value per choice of a list row (off, on for a toggle)')
        if r.get('pc_key') is not None and r.get('t') in ('list', 'toggle') and r.get('pc_values') is None:
            problems.append(f'{where}: a list or toggle row with a pc_key needs pc_values (the ini value of each choice; off, on for a toggle)')
        for v in r.get('pc_values') or []:
            if not isinstance(v, str): problems.append(f'{where}: a pc_values entry is a string')
            elif v.startswith('@') and not any(o.get('pc_key') == v[1:] for o in d.get('rows', [])):
                problems.append(f'{where}: pc_values {v} names no row\'s pc_key ("@key" is the value of that key)')
        if r.get('t') == 'slider' and not (isinstance(r.get('range'), list) and len(r['range']) >= 3):
            problems.append(f'{where}: a slider row needs range [low, high, step]')
        if r.get('start_switch') is not None:
            if not (r.get('kind') in ('menu', 'own') and r.get('t') in ('toggle', 'list', 'slider') and re.fullmatch(r'CFG_START_[A-Z0-9_]+', str(r['start_switch']))):
                problems.append(f'{where}: start_switch (CFG_START_NAME) is for a menu row (or an own row with a `gate` item) with a value')
            elif config_value_of(r, r.get('o')) is None or config_value_of(r, r.get('d')) is None:
                problems.append(f'{where}: a row with a start_switch needs its original value o and its default d, both values of the row')
    return d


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
        for o in m.get('off_switches', []):
            if o not in opts: e.append(f'off_switches: {o} isn\'t in decomp/include/options.h')
    if m.get('off_switches') and m.get('kind', 'mod') != 'mod': e.append('off_switches: only a mod has them')
    for sid, v in (m.get('setting_switches') or {}).items():
        st = next((s for s in m.get('settings', []) if isinstance(s, dict) and s.get('id') == sid), None)
        if st and st.get('type') == 'seed':        # a seed setting's number is the switch's value: {"switch": NAME, "seed": true}
            if not isinstance(v, dict) or not isinstance(v.get('switch'), str) or v.get('seed') is not True:
                e.append(f'setting_switches: {sid} (a seed) needs {{"switch": NAME, "seed": true}}')
            elif opts is not None and v['switch'] not in opts: e.append(f'setting_switches: {v["switch"]} is not in decomp/include/options.h')
            if st and st.get('min', 0) < 1: e.append(f'setting_switches: {sid}: the seed minimum is 1 (0 is the switch off)')
            continue
        if not st or st.get('type') != 'choice': e.append(f'setting_switches: {sid} is not a choice setting of this item'); continue
        if not isinstance(v, dict) or not isinstance(v.get('switch'), str) or not isinstance(v.get('values'), dict):
            e.append(f'setting_switches: {sid} needs {{"switch": NAME, "values": {{choice: number}}}}'); continue
        if opts is not None and v['switch'] not in opts: e.append(f'setting_switches: {v["switch"]} is not in decomp/include/options.h')
        have = {c['value'] for c in st.get('choices', []) if isinstance(c, dict)}
        if set(v['values']) != have or not all(isinstance(n, int) and n >= 0 for n in v['values'].values()):
            e.append(f'setting_switches: {sid}: values must give each choice ({", ".join(sorted(have))}) a whole number')
        for ex in v.get('also') or []:        # (8 Dec 2026) more switches the same choice sets: {"switch": NAME, "values": {choice: number}}
            if not isinstance(ex, dict) or not isinstance(ex.get('switch'), str) or not isinstance(ex.get('values'), dict):
                e.append(f'setting_switches: {sid}: "also" is a list of {{"switch": NAME, "values": {{choice: number}}}}'); continue
            if opts is not None and ex['switch'] not in opts: e.append(f'setting_switches: {ex["switch"]} is not in decomp/include/options.h')
            if set(ex['values']) != have or not all(isinstance(n, int) and n >= 0 for n in ex['values'].values()):
                e.append(f'setting_switches: {sid}: "also" {ex["switch"]} must give each choice a whole number')
    for s in m.get('settings', []):
        if not isinstance(s, dict) or not s.get('id') or s.get('type') not in SETTING_TYPES:
            e.append(f'settings: each needs an id and a type ({", ".join(SETTING_TYPES)})'); continue
        if s['type'] == 'choice' and not s.get('choices'): e.append(f'settings: {s["id"]}: a choice needs choices')
        for c in s.get('choices') or []:        # (10 Dec 2026, jf1) a choice that needs a disc: greyed out, and refused by the plan, while it isn't linked
            if isinstance(c, dict) and 'needs_linked' in c and c['needs_linked'] not in LINKS:
                e.append(f'settings: {s["id"]}: choice {c.get("value")}: needs_linked: one of {", ".join(LINKS)}')
    if 'text_choice' in m:
        st = next((s for s in m.get('settings', []) if isinstance(s, dict) and s.get('id') == m['text_choice']), None)
        if not st or st.get('type') != 'choice' or {c.get('value') for c in st.get('choices', []) if isinstance(c, dict)} != {'translation', 'japanese'}:
            e.append('text_choice: the id of a choice setting of this item whose choices are translation and japanese')
        elif not m.get('applies_to'): e.append('text_choice: needs applies_to (the discs whose text it picks)')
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
    if 'with_mods' in m and (not is_mod or not isinstance(m['with_mods'], list) or not m['with_mods'] or any(not isinstance(x, str) for x in m['with_mods'])):
        e.append('with_mods: the list of ids of the mods this Menu row (or item) belongs to (it is on whenever one of them is)')
    if 'starts_off' in m and (not is_template(m) or not isinstance(m['starts_off'], list)):
        e.append('starts_off: the list of Core item ids a template leaves off to start with (the player can tick any of them), on a template')
    if 'with_extension' in m and (not is_mod or not isinstance(m['with_extension'], str)):
        e.append('with_extension: the id of the Extension whose content turns this Framework item on')
    if 'steps' in m:
        st = m['steps']
        if (not is_mod or 'auto' not in m or not isinstance(st, list) or not st or
                any(not isinstance(x, dict) or not isinstance(x.get('id'), str) or not isinstance(x.get('fits', 0), int)
                    or not isinstance(x.get('cartridge', False), bool) or any(f not in ADDS for f in x.get('provides', [])) for x in st)):
            e.append('steps: the list of the Extension steps, [{"id": text, "fits": a whole number, "provides": [what it covers], "cartridge": true when it needs the 4 MB cartridge}], smallest first')
    if 'adds_battles' in m and (not is_mod or not isinstance(m['adds_battles'], int) or m['adds_battles'] < 1):
        e.append('adds_battles: a whole number from 1 (the new battles the mod adds to the numbering)')
    if 'adds_specials' in m and (not is_mod or not isinstance(m['adds_specials'], int) or isinstance(m['adds_specials'], bool) or m['adds_specials'] < 1):
        e.append('adds_specials: a whole number from 1 (the new special attacks past 255 the mod adds)')
    if 'adds_items' in m and (not is_mod or not isinstance(m['adds_items'], int) or isinstance(m['adds_items'], bool) or m['adds_items'] < 1):
        e.append('adds_items: a whole number from 1 (the new items past the merged 318 the mod adds)')
    if 'adds' in m and (not is_mod or not isinstance(m['adds'], list) or any(x not in ADDS for x in m['adds'])):
        e.append(f'adds: the list of what it adds ({", ".join(ADDS)})')
    if 'keeps_fields' in m and (not is_mod or not isinstance(m['keeps_fields'], list) or not m['keeps_fields']
                                or any(x not in KEEP_FIELDS for x in m['keeps_fields'])):
        e.append(f'keeps_fields: the list of the left-out save fields the mod changes ({", ".join(KEEP_FIELDS)})')
    if 'guest_characters' in m and (not is_mod or not isinstance(m['guest_characters'], dict) or not m['guest_characters'] or any(
            g not in GUEST_CHARACTERS or not isinstance(c, int) or isinstance(c, bool) or c not in GUEST_CHAR_IDS or c == 60
            for g, c in m['guest_characters'].items())):
        e.append(f'guest_characters: {{guest: the engine id of the character the mod adds for that guest (0-126, not 60)}}; guests: {", ".join(GUEST_CHARACTERS)}')
    if 'needs_linked' in m and (not is_mod or m['needs_linked'] not in LINKS):
        e.append(f'needs_linked: one of {", ".join(LINKS)} (the mod shows only when that disc or the patch folder is linked)')
    # (20 Nov 2026, the Films section: "invalid if ... the FMV doesn't belong to that disc") shown_unlinked: the mod is
    # still shown when its needs_linked isn't linked, greyed out and not selectable, instead of left out
    if 'shown_unlinked' in m and (not is_mod or not isinstance(m['shown_unlinked'], bool) or 'needs_linked' not in m):
        e.append('shown_unlinked: true or false, on a mod with needs_linked')
    # (23 Nov 2026, the user's catalog restructure) component_of: the id of the item this one is a part of (shown beneath it);
    # default_off: an item of Core's quality of life that is off until the player ticks it (revised-soundtrack, hq-bestiary)
    if 'component_of' in m and (not is_mod or not isinstance(m['component_of'], str) or not ID_RE.fullmatch(m['component_of'])):
        e.append('component_of: the id of the item this one is a component of')
    if 'default_off' in m and (not is_mod or not isinstance(m['default_off'], bool)):
        e.append('default_off: true or false, on a mod')
    if 'multi_campaign' in m and (not is_mod or not isinstance(m['multi_campaign'], bool)):
        e.append('multi_campaign: true or false, on a mod')
    if 'cart_only' in m and (not is_mod or not isinstance(m['cart_only'], bool)):
        e.append('cart_only: true or false, on a mod ("4MB only": it works only with the 4 MB RAM cartridge, and does nothing without one)')
    if 'cart_safe_without' in m and (not is_mod or not isinstance(m['cart_safe_without'], bool) or not m.get('cart_only')):
        e.append('cart_safe_without: true or false, on a cart_only mod (6 Dec 2026: it only does nothing without the cartridge, so the plan warns; without this a cart_only mod is refused on the no-cartridge target)')
    if 'cart_in' in m and (not is_mod or not isinstance(m['cart_in'], list) or not all(isinstance(t, str) and ID_RE.fullmatch(t) for t in m['cart_in'])):
        e.append('cart_in: a list of template ids, on a mod (17 Dec 2026: the templates whose Saturn build has its code in the cartridge code block, so there it brings CART_CODE and needs the 4 MB cartridge)')
    if 'pc_only' in m and (not is_mod or not isinstance(m['pc_only'], bool)):
        e.append('pc_only: true or false, on a mod (16 Dec 2026, BT1: offered on the PC\'s cards only; a Saturn plan lists it as unavailable with its reason, item.<id>.pc_only_why)')
    if 'default' in m and (not is_template(m) or not isinstance(m['default'], bool)):
        e.append('default: true or false, on a template')
    if 'standalone_of' in m and (not is_template(m) or not isinstance(m['standalone_of'], str) or len(m.get('scenarios') or ()) != 1):
        e.append('standalone_of: on a single-scenario template, the id of the all-in-one template it is the standalone of')
    if 'auto' in m:
        a = m['auto']
        if (not is_mod or not isinstance(a, dict) or set(a) - {'when', 'adds', 'free', 'flags', 'given'} or not isinstance(a.get('when'), str)
                or a.get('given', GIVEN[0]) not in GIVEN
                or a.get('adds', ADDS[0]) not in ADDS or not isinstance(a.get('free', 0), int)
                or any(f not in ADDS for f in a.get('flags', []))):
            e.append(f'auto: the Extension rule {{"when": plain words, "adds": optional, one of {", ".join(ADDS)}; "free": what the numbering holds without a step, "flags": what steps provide; "given": optional, a Builder setting, one of {", ".join(GIVEN)}}}')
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
        if f.get('action', 'replaces') not in FILE_ACTIONS: e.append(f'files: {p}: action is replaces, adds or changes')
        elif f.get('action') == 'changes':
            e += [f'files: {p}: {x}' for x in table_changes_problems(f, parts, os.path.join(base, *parts) if base else None)]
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


def table_changes_problems(f, parts, full=None):
    """(16 Dec 2026, the data editor's edit sets: docs/BUILDER_MODS.md) a file with the action "changes": override rows for
    one merged table (columns sf3sync_id, the columns it changes, note), in tables/<table>.csv; FULL (a player's mod's file)
    has its columns checked by tools/data/merge.py override_problems, the rules the merge applies them by"""
    if f.get('category') != 'tables': return ['the action changes is for tables only']
    if len(parts) != 2 or parts[0] != 'tables' or not parts[1].endswith('.csv'): return ['a table\'s changes are tables/<table>.csv']
    d = app_paths.repo_path('tools', 'data')
    if not full or not os.path.isfile(full) or not d or not os.path.isfile(os.path.join(d, 'merge.py')): return []
    if d not in sys.path: sys.path.insert(0, d)
    import csv, merge                           # (only for a mod with changes: merge imports every table's module)
    try: head = next(csv.reader(open(full, encoding='utf-8-sig', newline='')), [])
    except (OSError, UnicodeDecodeError) as ex: return [f'could not be read ({ex})']
    return merge.override_problems(parts[1][:-4], head)


def normalise(m, fpath, user=False):
    m = dict(m)
    if m.get('kind') in ('preset', 'edition'): m['kind'] = 'template'
    if 'options' in m:                      # the old name of "switches" (the build switches of decomp/include/options.h)
        m['switches'] = list(dict.fromkeys(list(m.get('switches', [])) + list(m.pop('options'))))
    m.setdefault('kind', 'mod'); m.setdefault('status', 'planned'); m.setdefault('summary', '')
    m['category'] = ['Templates' if x == 'Editions' else x for x in (m.get('category') or fpath or (['Mods'] if user else []))]
    if isinstance(m.get('description'), list): m['description'] = '\n\n'.join(m['description'])
    m.setdefault('description', '')
    m.setdefault('setting_switches', {})
    for k in ('changes', 'discs', 'applies_to', 'switches', 'off_switches', 'settings', 'requires', 'conflicts', 'includes', 'defaults',
              'limits', 'excludes', 'starts_off', 'files', 'known_issues', 'needs_extensions', 'adds', 'steps', 'with_mods'):
        m.setdefault(k, [])
    m.setdefault('adds_battles', 0); m.setdefault('adds_specials', 0); m.setdefault('adds_items', 0); m.setdefault('keeps_fields', [])
    m.setdefault('disc_forms', {}); m.setdefault('patch_data', False); m.setdefault('built_in', False)
    m.setdefault('multi_campaign', False); m.setdefault('pc_only', False); m.setdefault('cart_only', False); m.setdefault('cart_safe_without', False); m.setdefault('needs_linked', None); m.setdefault('shown_unlinked', False)
    m.setdefault('target_notes', {})
    if m['kind'] == 'mod':
        m.setdefault('adds_characters', 0)
        if m['adds_characters']:
            n = m['adds_characters']
            m['changes'] = list(m['changes']) + [wording.t('msg.plan.adds_n_character_to_the_force_one' if n == 1 else 'msg.plan.adds_n_characters_to_the_force', n=n)]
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


def item_switches(m, values=None):
    """the build switches of one item: its "switches", plus a valued switch "NAME=N" for each "setting_switches" entry whose
    setting (VALUES {setting: value}, else its default) maps to a number other than 0 (0 is the switch's default: it stays out,
    so the build is the same as with no switch). tools/decomp/hybrid.py options() turns NAME=N into -DOPT_NAME=N"""
    out = list(m['switches'])
    for sid, v in (m.get('setting_switches') or {}).items():
        st = next((s for s in m.get('settings', []) if s.get('id') == sid), None)
        if not st: continue
        val = (values or {}).get(sid, st.get('default'))
        if v.get('seed'):                         # (3 Dec 2026) the seed itself: NAME=seed (min 1, so never 0)
            try: n = int(val)
            except (TypeError, ValueError): n = int(st.get('default') or 0)
            if n >= 1: out.append(f'{v["switch"]}={n}')
            continue
        for sw in [v] + list(v.get('also') or []):          # the setting's switch, then the ones it sets besides (8 Dec 2026)
            n = sw['values'].get(val, sw['values'].get(st.get('default'), 0))
            if n: out.append(f'{sw["switch"]}={n}')
    return out


def off_switches(cat, template, on):
    """(23 Nov 2026) the switches the build has on because an item is NOT on: an item's "off_switches" (a Tweak that keeps
    original code which every changed build otherwise leaves out: the retail debug mode, STRIP_DEBUG; the user, round 22:
    "strip debug by default, but it would be a Tweak the user can enable if desired"), for every template that takes mods
    and every such item it could take (not unavailable_for it). The template that accepts nothing (Base) gets none: it is
    the original"""
    if template['accepts'] == 'none': return []
    un, onset = unavailable_for(cat, template), set(on)
    return sorted({o for i, m in cat.items.items() if m['kind'] == 'mod' and m['off_switches'] and i not in onset
                   and i not in un for o in m['off_switches']})


def guest_switches(cat, on):
    """(26 Nov 2026, restored 3 Dec 2026) GUEST_CHAR_<GUEST>=id+1 for each guest an item ON names in its "guest_characters"
    (the first such item, in the order given; guest_clashes() reports a second); no Tweak is needed: the character the mod adds
    is a full member for its stint whether or not the Tweak is wanted (the Tweak is then blocked, guest_blocks())"""
    out = []
    for g, (ctl, sw) in GUEST_CHARACTERS.items():
        ids = [cat.items[i]['guest_characters'][g] for i in on if g in (cat.items[i].get('guest_characters') or {})]
        if ids: out.append(f'{sw}={ids[0] + 1}')
    return out


def guest_clashes(cat, on):
    """[(guest, [item names])] for a guest more than one item ON adds as its own character"""
    out = []
    for g in GUEST_CHARACTERS:
        who = [cat.items[i]['name'] for i in on if g in (cat.items[i].get('guest_characters') or {})]
        if len(who) > 1: out.append((g, who))
    return out


def guest_blocks(cat, on):
    """(3 Dec 2026, round 84, DK1) [(guest, its control Tweak's id, [the names of the items ON that add the guest as a character
    of their own])] for each guest whose Tweak is ON while such an item is: a mod for the same character prevents its Tweak"""
    onset, out = set(on), []
    for g, (ctl, sw) in GUEST_CHARACTERS.items():
        who = [cat.items[i]['name'] for i in on if g in (cat.items[i].get('guest_characters') or {})]
        if ctl in onset and who: out.append((g, ctl, who))
    return out


def soundtrack_switches(on):
    """(28 Nov 2026) RS_GARVIN_SONG=N when Revised Soundtrack is ON and the CSV's one code row (S2 X1BTL228's song inside the tank
    after Mad Garvin arrives) names another song than the original's 0x09: the C reads it as a valued switch (the other rows
    go into the tables, tools/music/revised_soundtrack.py). A CSV the tool refuses adds nothing here: the build's own step stops"""
    if 'revised-soundtrack' not in on: return []
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'music'))
    try:
        import revised_soundtrack
        g = revised_soundtrack.garvin_switch()
    except Exception:
        return []
    return [g] if g else []


def config_value_of(r, v):
    """(CF1, 10 Dec 2026) the Config row R's value V as the whole number its start switch takes (a toggle 0 / 1, a list's choice, a slider's
    number), or None when V is no value of the row"""
    t = r.get('t')
    if t == 'toggle': return int(v) if isinstance(v, bool) else None
    if t == 'list' and isinstance(v, bool): v = int(v)      # (13 Dec 2026, review) a row that was a toggle (R3's Battle Skip): off 0, on 1
    if isinstance(v, bool) or not isinstance(v, (int, float)) or v != int(v): return None
    v = int(v)
    if t == 'list': return v if 0 <= v < r.get('n', 0) else None
    if t == 'slider': return v if r['range'][0] <= v <= r['range'][1] else None
    return None


def config_start_switches(cat, on, config_values=None):
    """(CF1, 10 Dec 2026, the owner: the Config page's values become the image's starting values) CFG_START_<ROW>=v for each Saturn menu row
    (config_rows.json, `start_switch`) whose item is ON and whose value (CONFIG_VALUES {row key: value}, the selection's `config_values`; a row
    with none, or a value that is no value of the row, has the row's `d`, the Definitive's) differs from the original's (`o`). The switch's default
    in decomp/include/options.h is the original's, so the rest stay out and a build with no choice is the same as before. `start_plus1`: the
    switch is the value + 1, 0 being "the game's own" (Sound Channel: the Saturn's setting)"""
    vals = config_values if isinstance(config_values, dict) else {}
    out, on = [], set(on)
    for r in ((getattr(cat, 'config', None) or {}).get('rows') or []):
        sw = r.get('start_switch')
        if not sw or (r.get('gate') or r.get('item')) not in on: continue      # (an own row's `gate`: PWC1's Colours rows need scenario-window-colours)
        n = config_value_of(r, vals.get(r['key'], r['d']))
        if n is None: n = config_value_of(r, r['d'])
        if n == config_value_of(r, r['o']): continue
        out.append(f'{sw}={n + (1 if r.get("start_plus1") else 0)}')
    return out


def build_switches(cat, template, on, settings=None, config_values=None, cart=()):
    """the build switches of the items ON (with their SETTINGS) in TEMPLATE: theirs, guest_switches(), soundtrack_switches(), off_switches(), and
    the Config rows' starting values (config_start_switches; CONFIG_VALUES the selection's `config_values`). CART: the items whose code the
    plan puts in the cartridge code block (cart_in_items): CART_CODE with any"""
    return sorted({o for i in on for o in item_switches(cat.items[i], (settings or {}).get(i))} | set(guest_switches(cat, on)) | set(soundtrack_switches(on))
                  | set(off_switches(cat, template, on)) | set(config_start_switches(cat, on, config_values)) | ({'CART_CODE'} if cart else set()))


def cart_in_items(cat, template, on, env=None):
    """(17 Dec 2026, snow7) the items ON whose code TEMPLATE's Saturn build has in the cartridge code block: an item's "cart_in" names the
    templates (base_template ids) whose modules have no room for its code (Changing Weather in the Definitive: the lead's G1 A, under the
    owner's 10 Dec rule that a Tweak's code goes into the cartridge code block when its module is full; decomp/include/weather.h WX_CART).
    There the item brings CART_CODE and needs the 4 MB cartridge as the cartridge-only items do. A PC plan (env 'platform' not 'saturn':
    the PC has no cartridge code) has none"""
    if (env or {}).get('platform') != 'saturn': return []
    b = base_template(template)
    return [i for i in on if b in (cat.items[i].get('cart_in') or ())]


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
            elif t == 'names':
                import renames
                v = renames.clean(v)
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
CHAR_MAX = 126                  # the engine's character limit: unit ids are one byte (more needs two-byte ids, a later PC change)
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
         'note': wording.t('msg.plan.the_engine_holds_up_to_char', char_max=CHAR_MAX, fit_int=fit_int)},
        {'id': 'save', 'set': worst, 'estimate': True, 'unit': 'bytes',
         'note': wording.t('msg.plan.a_battle_save_always_holds_60', worst=format(worst, ','), blocks=save_blocks(worst), field=format(field, ','), field_blocks=save_blocks(field))},
        {'id': 'ram', 'add': ram, 'estimate': True},
    ]
    issues = []
    spare = TARGETS['none']['ram']
    if target == 'none' and ram >= spare * 0.25:
        issues.append({'level': 'warn', 'fix': {'target': 'cart'},
                       'tech': f'characters: {n} -> about {ram:,} bytes of {spare:,} spare (target none)',
                       'text': wording.t('msg.plan.n_characters_take_about_ram_bytes', characters=n, bytes=format(ram, ','), spare=format(spare, ','))})
    return changes, issues


# ---------------------------------------------------------------------------------------------------------------
# hardware readiness (capability 7): can the build run on a real Saturn, and with what. No hardware testing is
# possible, so the verdict comes from what the plan already tracks (target, memory, save, image size, region).

CD_MIB = {74: 650, 80: 703}     # what a 74- and an 80-minute CD-R hold (333,000 and 360,000 sectors of 2,048 bytes)
DISC_FULL_MIB = {'S1': 203, 'S2': 252, 'S3': 420, 'PD': 461}   # each disc's files, videos included (docs/DISC_BUDGET.md)
DISC_ALL_MIB = 540                                              # all four discs' game data, repeats and videos left out
EMULATOR_ONLY = [
    # What only works in an emulator today. A row goes when real-hardware support lands for it. `when` is a fact of the
    # build: needs_cart (it uses the 4 MB RAM cartridge, by need or by target), emulator_target. The words are
    # emulator_only.<id>.name and .text in wording.xlsx
    {'id': 'cartridge-bus', 'when': 'needs_cart'},
    {'id': 'emulator-target', 'when': 'emulator_target'},
]


DISC_VIDEO_MIB = {'S1': 87, 'S2': 25, 'S3': 199, 'PD': 0}   # the films each disc carries (tools/disc/films.py SIZES); the Premium Disc's dropped
FILM_FORMS = ('original', 'compact', 'none')                  # a film's form the player can ask for ("auto" = no override)


def _films_mod():
    """tools/disc/films.py (which switch is which film, their sizes, the forms)"""
    d = app_paths.repo_path('tools', 'disc') or os.path.join(os.path.dirname(HERE), 'disc')
    if d not in sys.path: sys.path.insert(0, d)
    import films
    return films


def game_mib(slots):
    """the estimate (MiB) of the included discs' files without their films (docs/DISC_BUDGET.md): the discs' files, but never
    more than all four discs' game data without repeats (540), which leaves the videos out"""
    n = sum(DISC_FULL_MIB[s] - DISC_VIDEO_MIB[s] for s in set(slots) if s in DISC_FULL_MIB)
    return min(n, DISC_ALL_MIB) if n else None


def films_plan(on_switches, content, sel):
    """(26 Nov 2026, docs/DECISIONS.md round 35: "compact versions used only if no disc space. A 'No FMV' option can be ticked.
    These should be automated but overridable"). The films the plan keeps and in which form: SEL's 'film_forms' {film switch:
    'original' | 'compact' | 'none'} are the player's overrides; the films with none are 'auto': the disc's own, unless the image
    is over the disc the player chose (SEL's 'disc_minutes', 74 or 80, default 80), when the largest auto films are compacted
    until it fits. -> {switches: ON_SWITCHES with each film's form, rows: [{switch, size_mib, compact_mib, form, auto}],
    mib: the estimate or None, cap: the disc's MiB, minutes, over: True when even compact doesn't fit, auto_compact: [switch]}"""
    f = _films_mod()
    minutes = sel.get('disc_minutes') if sel.get('disc_minutes') in CD_MIB else 80
    cap = CD_MIB[minutes]
    forms = {k: v for k, v in (sel.get('film_forms') or {}).items() if k in f.SWITCHES and v in FILM_FORMS}
    nofmv = f.NONE_SWITCH in {o.split('=')[0] for o in on_switches}
    names = [o.split('=')[0] for o in on_switches]
    films = [] if nofmv else [n for n in names if n in f.SWITCHES and forms.get(n) != 'none']
    form = {n: (1 if forms.get(n) in (None, 'original') else f.FORM_COMPACT) for n in films}
    auto = {n for n in films if n not in forms}
    base = game_mib(content)
    mib = lambda: None if base is None else base + sum(f.size_of(n, form[n] == f.FORM_COMPACT) / 2**20 for n in films)
    auto_compact = []
    if base is not None and not nofmv:
        for n in sorted(auto, key=lambda n: -f.size_of(n)):
            if mib() <= cap: break
            if n.startswith('FILM_LOGO'): continue
            form[n] = f.FORM_COMPACT; auto_compact.append(n)
    sw = []
    for o in on_switches:
        n = o.split('=')[0]
        if n in f.SWITCHES:
            if n in films: sw.append(f'{n}=2' if form[n] == f.FORM_COMPACT else n)
        else:
            sw.append(o)
    rows = [{'switch': n, 'size_mib': f.SIZES[n] / 2**20, 'compact_mib': f.size_of(n, True) / 2**20,
             'form': 'compact' if form[n] == f.FORM_COMPACT else 'original', 'auto': n in auto} for n in films]
    for n in names:
        if n in f.SWITCHES and n not in films:
            rows.append({'switch': n, 'size_mib': f.SIZES[n] / 2**20, 'compact_mib': f.size_of(n, True) / 2**20,
                         'form': 'none', 'auto': False})
    m = mib()
    return {'switches': sw, 'rows': rows, 'mib': m, 'cap': cap, 'minutes': minutes, 'nofmv': nofmv,
            'over': m is not None and m > cap, 'auto_compact': auto_compact}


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
        add('ram', wording.t('msg.plan.memory'), wording.t('msg.plan.the_4_mb_ram_cartridge_the'), 'warn')
    elif f['ram_over_none']:
        add('ram', wording.t('msg.plan.memory'), wording.t('msg.plan.the_4_mb_ram_cartridge_the_2'), 'warn')
    elif f['target'] == 'cart':
        add('ram', wording.t('msg.plan.memory'), wording.t('msg.plan.built_for_the_4_mb_ram'), 'warn')
    else:
        add('ram', wording.t('msg.plan.memory'), wording.t('msg.plan.no_ram_cartridge_needed'))
        using.append(wording.t('msg.plan.no_ram_cartridge'))
    # the saves
    need_backup = f['fits_internal'] is False
    if f['fits_internal'] is None:
        add('save', wording.t('msg.plan.saves'), wording.t('msg.plan.the_save_size_is_not_known'), 'info')
        using.append(wording.t('msg.plan.internal_memory_saves'))
    elif need_backup:
        add('save', wording.t('msg.plan.saves'), wording.t('msg.plan.the_biggest_save_save_bytes_bytes', save_bytes=format(f["save_bytes"], ','), internal_bytes=format(SAVE_TARGETS["internal"]["bytes"], ','), external_bytes=format(SAVE_TARGETS["external"]["bytes"], ',')), 'warn')
        using.append(wording.t('msg.plan.a_backup_cartridge'))
    else:
        add('save', wording.t('msg.plan.saves'), wording.t('msg.plan.the_biggest_save_save_bytes_bytes_2', save_bytes=format(f["save_bytes"], ','), blocks=save_blocks(f["save_bytes"])))
        using.append(wording.t('msg.plan.internal_memory_saves'))
    if f['needs_cart'] and need_backup:
        because.append(wording.t('msg.plan.it_needs_both_the_ram_cartridge'))
        det[-1]['level'] = 'bad'
    # the disc
    mib, est = f['disc_mib'], f['disc_estimate']
    about = 'about ' if est else ''
    if mib is None:
        add('disc', wording.t('msg.plan.disc'), wording.t('msg.plan.the_image_size_is_not_known'), 'info')
        using.append(wording.t('msg.plan.a_cd_r'))
    elif mib > CD_MIB[80]:
        add('disc', wording.t('msg.plan.disc'), wording.t('msg.plan.the_image_is_about_mib_mib', about=about, mib=format(mib, ',.0f'), cd_mib=CD_MIB[80]), 'bad')
        because.append(wording.t('msg.plan.the_image_about_mib_mib_is', about=about, mib=format(mib, ',.0f')))
    elif mib > CD_MIB[74]:
        add('disc', wording.t('msg.plan.disc'), wording.t('msg.plan.the_image_is_about_mib_mib_2', about=about, mib=format(mib, ',.0f'), cd_mib=CD_MIB[74], estimate_note=(' ' + wording.t('msg.plan.an_estimate_from_the_disc_budget')) if est else ''))
        using.append(wording.t('msg.plan.an_80_minute_cd_r'))
    else:
        add('disc', wording.t('msg.plan.disc'), wording.t('msg.plan.the_image_is_about_mib_mib_3', about=about, mib=format(mib, ',.0f'), cd_mib=CD_MIB[74], estimate_note=(' ' + wording.t('msg.plan.an_estimate_from_the_disc_budget')) if est else ''))
        using.append(wording.t('msg.plan.a_cd_r'))
    # the region
    regs = sorted(f['regions'])
    if regs:
        jp = 'Japan' in regs
        add('region', wording.t('msg.plan.region'), wording.t('msg.plan.the_image_boots_as_a_region', region=wording.t('msg.plan.japanese') if jp else regs[0], adaptor_note=(' ' + wording.t('msg.plan.the_translation_and_the_original_scenario')) if jp else ''), 'info')
    # what already exceeds a limit, and what is emulator-only today
    for t in f['over']: because.append(t)
    for feat in EMULATOR_ONLY:
        if f.get(feat['when']):
            because.append(wording.t(f'emulator_only.{feat["id"]}.text'))
            add('emulator-' + feat['id'], wording.t('msg.plan.emulator_only'), wording.t('msg.plan.emulator_only_item', name=wording.t(f'emulator_only.{feat["id"]}.name'), text=wording.t(f'emulator_only.{feat["id"]}.text')), 'bad')
    runs = not because
    if runs:
        line = wording.t('msg.plan.runs_on_a_saturn_with_using', using=', '.join(using))
    else:
        line = wording.t('msg.plan.emulator_only_because_because', because='; '.join(because))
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
            why = wording.t('msg.plan.its_fix_is_off_options', options=', '.join(o for o in r['option'] if o not in on))
        else:
            why = {'left': wording.t('msg.plan.kept_as_the_original'), 'candidate': wording.t('msg.plan.no_fix_is_built_yet'), 'parked': wording.t('msg.plan.parked_waiting_on_something_else')}[r['status']]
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
            out[m['id']] = wording.t('msg.plan.name_doesn_t_have_this', name=template["name"])
        elif m['adds_characters'] and template['fixed_cast']:
            out[m['id']] = wording.t('msg.plan.name_keeps_the_original_original_chars', name=template["name"], original_chars=ORIGINAL_CHARS)
        elif m['multi_campaign'] and len(scen) < 2:
            out[m['id']] = wording.t('msg.plan.it_joins_more_than_one_campaign', name=template["name"])
        elif m['applies_to'] and not scen & set(m['applies_to']):
            out[m['id']] = (wording.t('msg.plan.it_changes_discs_which_name_doesn', discs=_and().join(SLOT_NAMES[s] for s in m["applies_to"]), name=template["name"]))
    return out


def linked_set(env):
    """what is linked: the discs the player's images identify (S1, S2, S3, PD), 'patch' (the translation patch folder) and
    'jp-original' (an original Japanese disc among them)"""
    out = {s for s, d in (env.get('discs') or {}).items() if d.get('state') in ('ok', 'other-version') and d.get('slot') == s}
    if (env.get('patch') or {}).get('state') == 'ok': out.add('patch')
    import jpfont
    if jpfont.find_japanese_disc(env.get('discs')): out.add('jp-original')       # (10 Dec 2026) an original Japanese S3, S2 or Premium Disc: the Japanese English font's source
    return out


def core_for(cat, template, unavailable, linked, optional=False):
    """the Core mods a template has on: every mod in a locked folder that the template can take (not excluded, not for a
    campaign it hasn't), is linked where it needs a disc or the patch folder, and is no Extension (those turn on by need).
    The template that accepts nothing (Base) has none. OPTIONAL: the unlocked items of Core's scope instead (Quality of
    life): on by default, the player can switch each off"""
    if template['accepts'] == 'none': return []
    return [m['id'] for m in sorted(cat.items.values(), key=lambda m: m['_sort'])
            if m['kind'] == 'mod' and m['optional_core' if optional else 'core'] and not m['extension'] and not m.get('framework') and not m['built_in'] and m['id'] not in unavailable
            and m['id'] not in template['includes'] and m['id'] not in template.get('starts_off', ()) and (not m.get('needs_linked') or m['needs_linked'] in linked)]


def extensions_of(cat):
    return sorted((m for m in cat.items.values() if m['extension']), key=lambda m: m['_sort'])


def _and():
    return ' ' + wording.t('msg.plan.and') + ' '


def _names(ms):
    n = [m['name'] for m in ms]
    return n[0] if len(n) == 1 else ', '.join(n[:-1]) + _and() + n[-1] if len(n) <= 3 else wording.t('msg.plan.names_and_count_more', names=', '.join(n[:2]), count=len(n) - 2)


STEP_COUNT = {'specials': 'adds_specials', 'characters': 'adds_characters', 'items': 'adds_items'}      # what an Extension's steps count (else adds_battles)
STEP_FLAG_TEXT = {'items': wording.key('msg.plan.step_flag_items'), 'gaidens': wording.key('msg.plan.step_flag_gaidens'), 'rounds': wording.key('msg.plan.step_flag_rounds')}


def extension_step(x, mods):
    """(the step of the Extension X that MODS (manifests) need, the reasons), by its steps (the user, 20 and 22 Nov 2026: "all
    extensions should be in the Extensions section of Core where they automatically adjust based on the mods installed"; "Yes,
    this behaviour should be characteristic of any module of the Extension type"): the smallest step whose "fits" (how many new
    battles it holds) and "provides" (what it covers: the auto rule's flags, e.g. Gaidens, rounds per scenario) cover what the
    mods add; None when the numbering as it is (auto "free" new battles, no flag) holds it. A mod adds `adds_battles`
    new battles, and says in `adds` which flags it needs. The last step when none is enough"""
    a, steps = x.get('auto') or {}, x.get('steps') or []
    others = [m for m in mods if m['id'] != x['id']]
    count = STEP_COUNT.get(a.get('adds'), 'adds_battles')      # what the steps count: new specials past 255, characters past the original 60, or new battles
    total = sum(m[count] for m in others)
    flags = {f for f in a.get('flags', []) if any(f in m['adds'] for m in others)}
    why = []
    for f in sorted(flags):
        who = [m for m in others if f in m['adds']]
        why.append(wording.t(STEP_FLAG_TEXT[f], names=_names(who)))
    if total > a.get('free', 0):
        who = [m for m in others if m[count]]
        if count == 'adds_specials': why.append(wording.t('msg.plan.step_specials', names=_names(who), n=total))
        elif count == 'adds_items': why.append(wording.t('msg.plan.step_items', names=_names(who), n=total))
        elif count == 'adds_characters': why.append(wording.t('msg.plan.step_characters', names=_names(who), n=total))
        else: why.append(wording.t('msg.plan.step_battles', names=_names(who), n=total, free=a.get('free', 0)))
    if not why: return None, []
    if count == 'adds_specials':                           # (8 Dec 2026) the specials' steps hold exact bytes, not a count: see specials_step_need
        return specials_step_need(steps, total) or (steps[-1] if steps else None), why
    for st in steps:
        if total <= st.get('fits', 0) and flags <= set(st.get('provides', [])): return st, why
    return (steps[-1] if steps else None), why


def extension_reason(cat, x, mods, picked=None, given=None):
    """why the Extension X is needed by MODS (manifests): None, or (a sentence start, the reason): mods that name it in
    needs_extensions, and mods that add what its auto rule watches (items, characters); an Extension with steps by the step
    its mods need (extension_step), or the step the player picked (PICKED: its id)"""
    wants = [m for m in mods if x['id'] in m['needs_extensions']]
    what = (x.get('auto') or {}).get('adds')
    parts = []
    if x.get('steps'):
        st, why = extension_step(x, mods)
        if why: parts.append(wording.t('msg.plan.step_at', step=st['id'], why=_and().join(why)))
        elif picked and picked != 'auto' and any(t['id'] == picked for t in x['steps']):
            parts.append(wording.t('msg.plan.step_picked', step=picked))
    else:
        adders = [m for m in mods if what and m['id'] != x['id'] and (what in m['adds'] or (what == 'characters' and m['adds_characters'])
                                                                     or (what == 'fields' and m['keeps_fields']))]
        if adders:
            parts.append(f'{_names(adders)} {"adds" if len(adders) == 1 else "add"} {what}')
    if wants:
        parts.append(wording.t('msg.plan.names_needs_it_one' if len(wants) == 1 else 'msg.plan.names_need_it', names=_names(wants)))
    g = (x.get('auto') or {}).get('given')            # (14 Dec 2026, SH4) a Builder setting that is given (GIVEN)
    if g and (given or {}).get(g): parts.append(wording.t('msg.plan.given.' + g))
    return None if not parts else (wording.t('msg.plan.name_is_needed_reason', name=x["name"], reason=_and().join(parts)), _and().join(parts))


def extension_steps(cat, on, picks=None):
    """{Extension id: {needed, picked, effective, why, steps: [{id, label, cost}]}} for the Extensions with steps among the items
    ON (manifests via cat.items): the step the content needs, the player's pick ('auto' or a step id, PICKS {id: pick}), and the
    one built: the larger of the two (steps are listed smallest first). Each step's label and cost are in wording.xlsx
    (item.<id>.step.<step>.label / .cost)"""
    out = {}
    mods = [cat.items[i] for i in on]
    for x in extensions_of(cat):
        if not x['steps'] or x['id'] not in on: continue
        ids = [t['id'] for t in x['steps']]
        st, why = extension_step(x, mods)
        pick = (picks or {}).get(x['id']) if (picks or {}).get(x['id']) in ids else 'auto'
        need = ids.index(st['id']) if st and why else -1
        eff = max(need, ids.index(pick) if pick != 'auto' else -1)
        count = STEP_COUNT.get((x.get('auto') or {}).get('adds'), 'adds_battles')
        total = sum(m[count] for m in mods if m['id'] != x['id'])
        over = total > max(t.get('fits', 0) for t in x['steps'])
        if count == 'adds_specials':                 # (8 Dec 2026) the block is always there with the Extension on: the smallest step that holds the
            # build's own specials, weapon and animation rows and the mods' (exact bytes); a pick is kept when it holds them too (a full-table one too)
            fit = specials_step_need(x['steps'], total)
            need = ids.index(fit['id']) if fit else len(ids) - 1
            over = fit is None
            eff = ids.index(pick) if pick != 'auto' and specials_step_holds(x['steps'][ids.index(pick)], total) else need
            total += specials_content()[0]
        out[x['id']] = {'count': total, 'over': over, 'needed': ids[need] if need >= 0 else None, 'picked': pick, 'effective': ids[eff] if eff >= 0 else None,
                        'why': _and().join(why), 'cartridge': bool(eff >= 0 and x['steps'][eff].get('cartridge')),
                        'steps': [{'id': t['id'], 'cartridge': bool(t.get('cartridge')), 'fits': t.get('fits', 0), 'label': wording.load().get(f'item.{x["id"]}.step.{t["id"]}.label', t['id']),
                                                            'cost': wording.load().get(f'item.{x["id"]}.step.{t["id"]}.cost', '')} for t in x['steps']]}
    return out


def storage_groups(cat, on, picked=None):
    """(23 Nov 2026, the Storage Extension) {group: [names of the mods that change it]} of the field groups the save keeps:
    those the chosen mods (ON) name in keeps_fields, and those the player set 'on' (PICKED: the item's settings)"""
    out = {}
    for i in on:
        for g in cat.items[i].get('keeps_fields') or []: out.setdefault(g, []).append(cat.items[i]['name'])
    for g, v in (picked or {}).items():
        if g in KEEP_FIELDS and v == 'on': out.setdefault(g, [])
    return {g: out[g] for g in KEEP_FIELDS if g in out}


def storage_bytes(groups):
    """the storage block's bytes in the save for GROUPS (0 without one)"""
    return STORAGE_HEAD + sum(KEEP_FIELDS[g][1] for g in groups) if groups else 0


def auto_extensions(cat, on, unavailable, picks=None, given=None):
    """the Extensions the items ON need, in load order (each one on counts for the next): ([(id, why)] of those turned on,
    [(id, why)] of those the template can't take); WHY as extension_reason gives it. PICKS {Extension id: step id}: the step the
    player chose for an Extension with steps (it is on at that step even when nothing needs it)"""
    on, got, blocked = list(on), [], []
    for x in extensions_of(cat):
        why = extension_reason(cat, x, [cat.items[i] for i in on], (picks or {}).get(x['id']), given)
        if not why: continue
        if x['id'] in unavailable:
            # (14 Dec 2026, SH4) a Builder setting is given for every build: a template that can't take the Extension (the Premium
            # Disc for the shop lists) builds without it; only what a chosen mod needs is a problem
            if not extension_reason(cat, x, [cat.items[i] for i in on], (picks or {}).get(x['id'])): continue
            blocked.append((x['id'], why)); continue
        on.append(x['id']); got.append((x['id'], why))
    return got, blocked


def frameworks_of(cat):
    return sorted((m for m in cat.items.values() if m.get('framework')), key=lambda m: m['_sort'])


def extension_adders(cat, ext, on):
    """the items of ON (ids) that add what the Extension EXT's auto rule watches (characters, items, ...): the content that
    turns it on, as extension_reason counts it"""
    x = cat.items.get(ext) or {}
    what = (x.get('auto') or {}).get('adds')
    if not what: return []
    return [cat.items[i] for i in on if i != ext and (what in cat.items[i]['adds'] or (what == 'characters' and cat.items[i]['adds_characters'])
                                                     or (what == 'fields' and cat.items[i]['keeps_fields']))]


def auto_frameworks(cat, on, unavailable):
    """(23 Nov 2026, the user: "'Framework' types should follow Extensions behaviour and automatically enable if required by
    a mod, but also be available for people who are using the editors as part of the asset library") the Framework items
    (Core > Framework) the items ON need: a Framework item that an item on names in `requires` (or `needs_extensions`) is
    turned on, and what it requires in turn, until nothing new is needed. (26 Nov 2026, the user, round 41: Reserves always
    accessible "should be a Framework mod that's only switched on if any character mods have been added, linked to the
    Character extension") A Framework item with `with_extension` is also on whenever an item on adds what that Extension's
    auto rule watches (reserves-always-accessible: extended-characters, a mod that adds characters). Any Framework item can
    also be ticked by hand (nothing needs it then). Returns ([(id, why)] turned on, [(id, why)] the template can't take);
    WHY as extension_reason gives it: (a sentence, the reason)"""
    on, got, blocked = list(on), [], []
    fw = frameworks_of(cat)
    while True:
        new = False
        for x in fw:
            if x['id'] in on or any(b == x['id'] for b, _ in blocked): continue
            wants = [cat.items[i] for i in on if x['id'] in cat.items[i]['requires'] or x['id'] in cat.items[i]['needs_extensions']]
            adders = extension_adders(cat, x['with_extension'], on) if x.get('with_extension') else []
            if not wants and not adders: continue
            parts = []
            if adders:
                what = cat.items[x['with_extension']]['auto']['adds']
                parts.append(wording.t('msg.plan.names_adds_what_one' if len(adders) == 1 else 'msg.plan.names_add_what',
                                       names=_names(adders), what=what))
            if wants:
                parts.append(wording.t('msg.plan.names_needs_it_one' if len(wants) == 1 else 'msg.plan.names_need_it', names=_names(wants)))
            reason = _and().join(parts)
            why = (wording.t('msg.plan.name_is_needed_reason', name=x['name'], reason=reason), reason)
            new = True
            if x['id'] in unavailable: blocked.append((x['id'], why))
            else: on.append(x['id']); got.append((x['id'], why))
        if not new: return got, blocked


def auto_belongs(cat, on, unavailable):
    """(10 Dec 2026, the owner, D8: "a Menu row is ticked automatically when the mod it belongs to is on, as Framework items are,
    and it can't be ticked alone") the Menu rows (items with `with_mods`) that belong to a mod in ON: on, and fixed, while one of
    those mods is on. (22 Dec 2026, the owner's EF1 "A": "Sprite portraits turns this fix on with it") An item with `with_mods` that
    is not hidden (sprite-resize-fix) is the same while one of its mods is on, and an ordinary choice otherwise; its reason is that
    the mod needs it, not that it belongs to it. Returns ([(id, why)] the rows to switch on or lock, [(id, why)] the template can't
    take); WHY as auto_frameworks gives it: (a sentence, the reason)"""
    got, blocked = [], []
    for x in sorted((m for m in cat.items.values() if m.get('with_mods')), key=lambda m: m['_sort']):
        owners = [cat.items[i] for i in x['with_mods'] if i in on and i != x['id']]
        if not owners: continue
        if x.get('hidden'):
            reason = wording.t('msg.plan.belongs_to_one' if len(owners) == 1 else 'msg.plan.belongs_to_many', names=_names(owners))
        else:
            reason = wording.t('msg.plan.names_needs_it_one' if len(owners) == 1 else 'msg.plan.names_need_it', names=_names(owners))
        why = (wording.t('msg.plan.name_is_needed_reason', name=x['name'], reason=reason), reason)
        if x['id'] in unavailable: blocked.append((x['id'], why))
        else: got.append((x['id'], why))
    return got, blocked


# ---------------------------------------------------------------------------------------------------------------
# code space (16 Nov 2026; the user: "show each module's code space like the RAM/Storage bars" and "when space runs out,
# Core and Extensions always get theirs and the builder names the optional item that doesn't fit"): each engine module's
# room for C against the code the switches add, estimated from data/codespace.json (codespace.py). Nothing is ever turned
# off by the builder: an over-full module is a warning naming what the player can turn off (the pause dialog's "Build
# without"), and the real build stays the final word (recipes.py reports its own refusal the same way).

def unit_name(u):
    """a code space unit's name in plain words: msg.codespace.unit.<UNIT> (an EFFECT.BIN block: msg.codespace.effect_block)"""
    if u.startswith('E') and u[1:].isdigit(): return wording.t('msg.codespace.effect_block', block=int(u[1:]))
    if '/' in u: return wording.t('msg.codespace.scene_file', disc=SLOT_NAMES[u.split('/')[0]])   # a scene file: DISC/NAME
    return wording.t('msg.codespace.unit.' + u)


def space_groups(cat, on, locked, settings):
    """(the switches of what always keeps its place: Core, its quality of life too (the user, 16 Nov 2026: "QoL takes
    priority"; Ease of use, off by default, is part of it), the Extensions, the template's own items; [(item id,
    [switches], [off switches])] of the optional sections' items that are on (Gaiden, Sync, Characters, Packages, Mods,
    Tweaks): the only items the code space advice names. (15 Dec 2026, cs7) An item's off switches come on when it is turned
    off: the Retail debug mode keeps X003's debug code by keeping STRIP_DEBUG off, so turning it off is what frees X003)"""
    # (10 Dec 2026, notes row 4) the sections that keep their place: System (Core's old name: locked) and Features (optional, on by default)
    kept = {p[0] for p, meta in cat.folders.items() if len(p) == 1 and meta.get('section') and (meta.get('locked') or meta.get('optional_core'))}
    keeps = lambda i: i in locked or cat.items[i]['section'] in kept
    sw = lambda i: item_switches(cat.items[i], (settings or {}).get(i))
    # (23 Nov 2026) and the off switches of the items not on (off_switches(): every template with code space takes mods).
    # (cs7) An item on with off switches (the retail debug mode) is named for turning off like any other: its cost is the
    # code its off switch would remove (codespace.cost), where X003's over-full verdict used to be blamed on the project
    fixed = sorted({o for i in on if keeps(i) for o in sw(i)} |
                   {o for i, m in cat.items.items() if m['kind'] == 'mod' and i not in set(on) for o in m['off_switches']})
    optional = [(i, sw(i), list(cat.items[i]['off_switches'])) for i in on if not keeps(i) and cat.items[i]['kind'] == 'mod']
    return fixed, optional


def space_advice(cat, unit, on, locked, settings, real=False, layout=None, strict=False, target=None):
    """(kind, [item ids]) for an over-full UNIT (codespace.advise). REAL: the build itself refused, so when the estimate
    thinks it fits (or can't judge), the chosen items that add code to the unit are named instead ('any', largest first).
    LAYOUT 'relinked': the Definitive builds' layout (codespace.relinked_estimate; TARGET: which build's,
    codespace.relink_target); STRICT: a tight unit counts as over"""
    import codespace
    fixed, optional = space_groups(cat, on, locked, settings)
    kind, ids = codespace.advise(unit, fixed, optional, layout=layout, strict=strict, target=target)
    if kind in ('fits', 'unknown') and real:
        rec = (codespace.data().get('units') or {}).get(unit) or {}
        rel = [(i, codespace.keys_for(rec, sw)[0], codespace.keys_for(rec, off)[0]) for i, sw, off in optional]
        ids = [i for i, ks, offs in sorted(rel, key=lambda x: -codespace.cost(unit, x[1], off_keys=x[2])) if ks or offs]
        kind = 'any' if ids else 'core'
    return kind, ids


def code_space(cat, on, locked, settings, switches, layout=None, discs=None, target=None):
    """the plan's code space: {measured, estimate, layout, stale: [units], units: [{id, name, touched, fits, taken, spare,
    room, free, largest, fill, switches, by: [item ids that add code to it], advice}], issues}. LAYOUT 'relinked' (the
    template's recipe lays the engine out afresh: the Definitive builds, recipes.layouts; 16 Nov 2026): the modules
    estimated as the relink lays them out (codespace.relinked_estimate, from data/codespace_relinked.json; TARGET: which
    build's layout, codespace.relink_target), the spell effect blocks packed; without that measurement no units and no
    warnings (the build checks the room). (17 Nov 2026) A scene file (unit DISC/NAME, kind 'scene', its file name in `code`)
    is listed only when the choices add code to it and its disc is one of DISCS (the template's scenarios): none for most
    choices. (15 Dec 2026, cs7) A unit that can't be judged (fits None: a switch its C tests has no sizes) is a warning
    naming the items whose switches those are"""
    import codespace
    d = codespace.data()
    relinked = layout == 'relinked'
    rd = codespace.relinked_layout(codespace.relinked_data(), target) if relinked else {}
    out = {'measured': bool(d.get('units')) and (not relinked or bool(rd.get('units'))), 'estimate': True,
           'made': rd.get('made') if relinked else d.get('made'), 'units': [], 'issues': [], 'layout': layout or 'packed',
           'stale': codespace.stale(option_tests) if d.get('units') else []}
    if relinked: out['target'] = target
    if not out['measured']: return out
    est = codespace.relinked_estimate(switches, d, target=target) if relinked else codespace.estimate(switches, d)
    rec = d['units']
    # (cs7) an item adds code to a unit by its switches, or by its off switches (kept off while it is on: the Retail debug mode)
    sw_of = {i: item_switches(cat.items[i], (settings or {}).get(i)) + list(cat.items[i]['off_switches']) for i in on}
    src = f'data/codespace_relinked.json {target or "ALL"}, {rd.get("made")}' if relinked else f'data/codespace.json, {d.get("made")}'
    for u, r in est.items():
        if r['kind'] == 'scene' and (not r['touched'] or (discs is not None and u.split('/')[0] not in discs)): continue
        row = {k: r[k] for k in ('touched', 'fits', 'taken', 'spare', 'room', 'free', 'largest', 'fill', 'switches', 'unknown', 'need')}
        row.update(id=u, name=unit_name(u), kind=r['kind'], stuck=[f'{a:08X}' for a in r['stuck']],
                   by=[i for i in on if any(codespace.keys_for(rec[u], sw_of[i], codespace.tested(u))) and
                       (r['kind'] != 'scene' or set(codespace.keys_for(rec[u], sw_of[i])[0]) & set(r['switches']))],
                   code=u.split('/')[-1])
        row['layout'] = r.get('layout', 'packed')
        if r['fits'] is None and r.get('unknown'):
            # (cs7) can't judge: the text names the items whose switches have no sizes for this unit; the first of them the
            # advice may name (space_groups: not Core's, Features' or an Extension's) is the one the pause dialog offers to
            # build without, as for an over-full unit. Only kept items: no item, so the dialog lets the build go ahead. A switch
            # no chosen item sets (the build's own: SCENARIO_BANKS, the Campaign select's) is never named to the player: with
            # no item at all the text names the part alone (msg.codespace.cant_judge_part; the switches in `tech`)
            unk = {k.split('=')[0] for k in r['unknown']}
            ids = [i for i in on if unk & {k.split('=')[0] for k in sw_of[i]}]
            _, optional = space_groups(cat, on, locked, settings)
            opt = [i for i in ids if i in {x[0] for x in optional}]
            row['advice'] = {'kind': 'unknown', 'items': ids}
            tech = (f'code space: {u} ({src}): no sizes for {", ".join(r["unknown"])} (its C tests them; the measurement has '
                    f'none, or its build failed), so the estimate can\'t judge it; switches {", ".join(r["switches"])}')
            issue = {'level': 'warn', 'codespace': u, 'tech': tech,
                     'text': wording.t('msg.codespace.cant_judge', unit=u, name=row['name'],
                                       items=', '.join(cat.items[i]['name'] for i in ids)) if ids else
                     wording.t('msg.codespace.cant_judge_part', unit=u, name=row['name'])}
            if opt: issue.update(item=opt[0], fix={'disable': opt[0]})
            out['issues'].append(issue)
        elif r['fits'] is False:
            kind, ids = space_advice(cat, u, on, locked, settings, layout=layout, target=target)
            row['advice'] = {'kind': kind, 'items': ids}
            names = ', '.join(cat.items[i]['name'] for i in ids)
            tech = (f'code space: {u} relinked estimate ({src}): its code needs {r["need"]:,} bytes more than its room for '
                    f'code ({r["room"]:,})' + (f', counting {r["loss"]:,} lost to relaxation in a layout of its own'
                                               if r.get('loss') else '') + (f'; its layout: {r["placed"]}' if r.get('placed') else '')
                    + f'; switches {", ".join(r["switches"])}'
                    if r.get('layout') == 'relinked' else
                    f'code space: {u} estimate ({src}): the switches take {r["taken"]:,} of its '
                    f'{r["spare"]:,} spare bytes; {", ".join(row["stuck"]) or "-"} carry switch code and find no place '
                    f'(hybrid.py --pack-keep refuses); switches {", ".join(r["switches"])}')
            if kind == 'core':
                out['issues'].append({'level': 'warn', 'codespace': u, 'tech': tech,
                                      'text': wording.t('msg.codespace.over_core', unit=u, name=row['name'])})
            elif ids:
                out['issues'].append({'level': 'warn', 'codespace': u, 'item': ids[0], 'fix': {'disable': ids[0]}, 'tech': tech,
                                      'text': wording.t('msg.codespace.over_one' if kind == 'one' and len(ids) > 1 else
                                                        'msg.codespace.over_this' if len(ids) == 1 else 'msg.codespace.over_all',
                                                        unit=u, name=row['name'], items=names)})
        elif r.get('tight'):
            # (x13r, 4 Dec 2026) the estimate fits only on the measured layout's relaxation (codespace.relinked_result)
            row['tight'] = True
            kind, ids = space_advice(cat, u, on, locked, settings, layout=layout, strict=True, target=target)
            row['advice'] = {'kind': kind, 'items': ids}
            names = ', '.join(cat.items[i]['name'] for i in ids)
            tech = (f'code space: {u} relinked estimate ({src}): {r["free"]:,} bytes free after the {r.get("loss", 0):,} a '
                    f'layout of its own loses to relaxation (its code does not fit unrelaxed), under the {r["margin"]:,} the '
                    f'loss varies by; switches {", ".join(r["switches"])}')
            if ids and kind not in ('core', 'unknown'):
                out['issues'].append({'level': 'warn', 'codespace': u, 'item': ids[0], 'fix': {'disable': ids[0]}, 'tech': tech,
                                      'text': wording.t('msg.codespace.tight_one' if len(ids) > 1 and kind == 'one' else
                                                        'msg.codespace.tight_this' if len(ids) == 1 else 'msg.codespace.tight_all',
                                                        unit=u, name=row['name'], items=names)})
            else:
                out['issues'].append({'level': 'warn', 'codespace': u, 'tech': tech,
                                      'text': wording.t('msg.codespace.tight_core', unit=u, name=row['name'])})
        out['units'].append(row)
    out['units'].sort(key=lambda x: (not x['touched'], -x['fill'], x['id']))
    return out


# ---------------------------------------------------------------------------------------------------------------
# the specials past 255 (16 Nov 2026; the Extension "Extended specials list", docs/EXTENDED_SPECIALS.md 3.5): the
# specials block on the disc holds the build's specials past 255 with their names, at most SPEC_ROWS_MAX_NAMED (75). The
# limits show "W of 75" and the names, from the same tables the block is written from (Work/data/merged/specials.csv)

_SPB = {}


def specials_block_tool():
    """tools/data/specials_block.py, imported once (its room, ROWS_MAX_NAMED, and its first id); None without the repo"""
    if 'm' not in _SPB:
        saved = list(sys.path)
        try:
            d = app_paths.repo_path('tools', 'data')
            if not d: raise ImportError('no repo')
            sys.path.insert(0, d)
            import specials_block
            _SPB['m'] = specials_block
        except Exception:
            _SPB['m'] = None
        finally:
            sys.path[:] = saved
    return _SPB['m']


def wide_specials():
    """[(id, name)] of the specials past 255 the block holds (the merged tables' rows from 0x100, dense: the block has a
    row for every id up to the last), or None when the tables aren't made yet"""
    import csv
    sb = specials_block_tool()
    p = os.path.join(app_paths.WORK, 'data', 'merged', 'specials.csv') if app_paths.WORK else None
    if not sb or not p or not os.path.isfile(p): return None
    try:
        rows = {}
        for r in csv.DictReader(open(p, encoding='utf-8-sig', newline='')):
            i = sb.num(r.get('sf3sync_id'))
            if i >= sb.FIRST_WIDE: rows[i] = (r.get('name') or '').strip()
    except (OSError, ValueError, KeyError):
        return None
    return [(i, rows.get(i, '')) for i in range(sb.FIRST_WIDE, max(rows) + 1)] if rows else []


_SPC = {}


def specials_content():
    """(named, weapon rows, animation rows) of the specials block the merged tables write (8 Dec 2026): the specials past 255 the build
    has before any mod's `adds_specials`, the weapon specials past 255 of the items (kind 22's rows) and the attack animation rows
    (Demon Call's). The Definitive's own (2, 1, 1) when the tables aren't made yet. Cached by the files' times"""
    sb = specials_block_tool()
    root = os.path.join(app_paths.WORK, 'data', 'merged') if app_paths.WORK else None
    files = [os.path.join(root, n) for n in ('specials.csv', 'items.csv')] if root else []
    if not sb or not files or not all(os.path.isfile(f) for f in files): return (2, 1, 1)
    key = tuple((os.path.getmtime(f), os.path.getsize(f)) for f in files)
    if _SPC.get('key') != key:
        w = wide_specials()
        try: weapons = len(sb.weapon_specials(root))
        except (OSError, ValueError, KeyError): weapons = 1
        ids = {i for i, _ in w or []}
        _SPC.update(key=key, val=(len(w or []), weapons, sum(len(lst) for sp, lst in sb.DISC_ANIMS.items() if sp in ids)))
    return _SPC['val']


def specials_step_holds(t, added=0):
    """whether the specials step T (a manifest's step) holds the build's specials block with ADDED more named specials, by exact bytes
    (specials_block.step_fits: the header, 42 B a named special, the weapon rows or the 512 B of a full table, 6 B an animation, the
    characters' 384 B)"""
    sb, (named, weapons, anims) = specials_block_tool(), specials_content()
    if not sb: return named + added <= t.get('fits', 0)
    return sb.step_fits(sb.step_by_id(t['id']), named + added, weapons, anims)


def specials_step_need(steps, added=0):
    """the smallest step (the list's order, by block size) that holds the specials block with ADDED more named specials, a full-table step
    only when picked (the build knows its weapon rows, so the lean step of the same size holds what the full-table one does): None when
    no step does"""
    return next((t for t in steps if not t.get('table') and specials_step_holds(t, added)), None)


def specials_limit(extra=0, fits=None):
    """the limits row of the specials past 255: {id, label, value: W, max: what the step holds (75 in work RAM-H; the cartridge steps'
    124 / 319 / 514: FITS), note: their names}. EXTRA: the new specials the chosen mods add (their `adds_specials`) beside the merged
    tables' own"""
    sb, w = specials_block_tool(), wide_specials()
    lim = {'id': 'specials', 'label': wording.t('msg.plan.specials_past_255')}
    if fits: lim['max'] = fits
    elif sb: lim['max'] = sb.ROWS_MAX_NAMED
    if w is None:
        lim['value'] = None
        lim['note'] = wording.t('msg.plan.specials_past_255_unknown')
        return lim
    lim['value'] = len(w) + extra
    lim['note'] = wording.t('msg.plan.specials_past_255_names', names=', '.join(f'{n or "?"} ({i:#x})' for i, n in w)) if w \
        else wording.t('msg.plan.specials_past_255_none')
    return lim


_SPLB = {}


def spells_block_tool():
    """tools/data/spells_block.py, imported once; None without the repo"""
    if 'm' not in _SPLB:
        saved = list(sys.path)
        try:
            d = app_paths.repo_path('tools', 'data')
            if not d: raise ImportError('no repo')
            sys.path.insert(0, d)
            import spells_block
            _SPLB['m'] = spells_block
        except Exception:
            _SPLB['m'] = None
        finally:
            sys.path[:] = saved
    return _SPLB['m']


def spells_limit():
    """the limits row of the Extended Spells (docs/EXTENDED_SPELLS.md 7, 9 phase 3): {id, label, value: the new ids built, max: 51 (ids 77-127),
    note: the ids kept for the owner's values, the block's bytes, the file's problems}. Read from data/spells/extended_spells.csv, the
    block's own checks (tools/data/spells_block.py; the names' widths are measured against the font when the image is built)"""
    sb = spells_block_tool()
    lim = {'id': 'spells', 'label': wording.t('msg.plan.spells_new_ids')}
    if not sb:
        lim['value'] = None
        lim['note'] = wording.t('msg.plan.spells_unknown')
        return lim
    lim['max'] = sb.LAST - sb.NEW_FIRST + 1
    try:
        _, _, bad, _, s = sb.build(sb.read_csv(), None)
    except Exception as e:
        lim['value'] = None
        lim['note'] = wording.t('msg.plan.spells_unreadable', why=str(e))
        return lim
    lim['value'] = s['built']
    lim['note'] = wording.t('msg.plan.spells_note', built=s['built'], waiting=', '.join(s['waiting']) or wording.t('msg.plan.spells_none_waiting'),
                            bytes=format(s['bytes'], ','), room=format(sb.SECTOR, ','))
    if bad: lim['note'] += ' ' + wording.t('msg.plan.spells_problems', count=len(bad), first=bad[0])
    lim['problems'] = bad
    return lim


# the disc's files (17 Nov 2026): a Definitive Standalone S1 / S2 image's GFS directory table holds a fixed number of
# entries (Scenario 2 without the cartridge 1,536, after its tight text bank; Scenario 1 1,621), and switches add files
# (the HQ Bestiary's, the specials block). The limits show "Files on the disc: N of M" with what the choices add
# (recipes.disc_room, from banks_build's own plan); past it a warning, and the build's own check stays the final word

def files_limit(cat, room, on, settings):
    """the limits row of the disc's files: {id, label, value, max, note} from ROOM (recipes.disc_room), and the names of the
    chosen items that add files ({switch: [item names]} resolved from ON)"""
    lim = {'id': 'files', 'label': wording.t('msg.plan.disc_files')}
    scen = SLOT_NAMES.get(room['scenario'], room['scenario'])
    if room.get('files') is None:
        lim['value'] = None
        lim['note'] = wording.t('msg.plan.disc_files_unknown_disc') if room.get('why') == 'disc' else \
            wording.t('msg.plan.disc_files_unknown', scenario=scen)
        return lim, []
    count, names = 0, []
    for sw, files in room['added']:
        count += len(files)
        names += [cat.items[i]['name'] for i in on if sw in {o.split('=')[0] for o in item_switches(cat.items[i], settings.get(i))}
                  and cat.items[i]['name'] not in names]
    lim['value'], lim['max'] = room['files'], room['room']
    added = wording.t('msg.plan.disc_files_added_none') if not count else \
        wording.t('msg.plan.disc_files_added_one', items=', '.join(names)) if count == 1 else \
        wording.t('msg.plan.disc_files_added', count=count, items=', '.join(names))
    lim['note'] = wording.t('msg.plan.disc_files_note_cart' if room['place'] == 'cart' else 'msg.plan.disc_files_note',
                            room=format(room['room'], ','), spare=format(max(0, room['room'] - room['files']), ','), added=added)
    return lim, names


_BANKS = {}
def text_bank_sizes(track1):
    """[(name, bytes)] of the text banks (the X5*.BIN files) of the disc image's first track, [] when it can't be read: the
    original Japanese text's banks are 47-60 KB, which is why that text needs the 4 MB cartridge (PD_STANDALONE.md 9.1)"""
    if not track1 or not app_paths.REPO: return []
    try:
        key = (track1, os.path.getmtime(track1), os.path.getsize(track1))
        if key not in _BANKS:
            d = app_paths.repo_path('tools', 'disc')
            if d not in sys.path: sys.path.append(d)
            from iso import Iso
            _BANKS[key] = sorted((r['name'], r['size']) for r in Iso(track1).walk() if re.match(r'X5.*\.BIN$', r['name']))
        return _BANKS[key]
    except Exception:
        return []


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
        return {'template': None, 'on': [], 'issues': [{'level': 'bad', 'text': wording.t('msg.plan.the_catalog_has_no_templates')}],
                'can_build': False, 'reasons': [wording.t('msg.plan.the_catalog_has_no_templates')], 'discs': [], 'limits': []}
    target = sel.get('target') if sel.get('target') in template['targets'] else template['target']
    save_targets = list(TARGETS[target]['saves'])         # where this target can save; the player picks one
    save_target = sel.get('save_target') if sel.get('save_target') in save_targets else (
        template['save_target'] if template['save_target'] in save_targets else save_targets[0])
    unavailable = unavailable_for(cat, template)
    # (16 Dec 2026, the owner's BT1: "Make trackers PC exclusive for now") a pc_only mod is offered on the PC's cards only: a Saturn plan
    # (env 'platform' 'saturn': server.make_plan, which the page's Saturn cards, build.py and fitcheck use) lists it as unavailable with its
    # reason. The PC's plans (pcapp: catalog.plan, or make_plan inside a PC hook) don't say 'saturn', so it is offered there
    saturn = env.get('platform') == 'saturn'
    if saturn and template['accepts'] != 'none':
        for i, m in cat.items.items():
            if m['kind'] == 'mod' and m.get('pc_only') and i not in unavailable and i not in template['includes']:
                unavailable[i] = wording.t(f'item.{i}.pc_only_why')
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
            issues.append({'level': 'info', 'text': wording.t('msg.plan.name_keeps_the_original_game_so', name=template["name"], ignored_note=wording.t('msg.plan.the_mod_you_ticked_isn_t') if len(ignored) == 1 else
                                                       wording.t('msg.plan.the_count_mods_you_ticked_aren', count=len(ignored)))})
    # (10 Dec 2026, notes row 6) Rename characters is the Characters tab, not a row of the Mods tree: the hidden item that holds
    # its names switches itself on as soon as a name is set
    rn = ((sel.get('settings') or {}).get(RENAME_ITEM) or {}).get('names')
    if rn and RENAME_ITEM in cat.items and RENAME_ITEM not in unavailable and RENAME_ITEM not in asked and RENAME_ITEM not in locked \
            and template['accepts'] != 'none':
        import renames
        if renames.clean(rn): asked.append(RENAME_ITEM)
    on = locked + optional_on + [i for i in asked if i not in locked]
    # (10 Dec 2026, the owner's U1) An item still "In development" can't be chosen: with the Developer Template off (env include_planned false) a
    # planned mod the player ticked by hand is left out of the plan (listed in planned_held). Core, locked and template-included planned items
    # stay in: the template is made of them, and the planned refusal below stays the answer for them, as with --developer off on main.
    planned_held = []
    if not env.get('include_planned'):
        planned_held = [i for i in on if cat.items[i]['status'] == 'planned' and (not cat.items[i]['core'] or i in template.get('starts_off', ())) and i not in locked]
        if planned_held:
            held = set(planned_held)
            on = [i for i in on if i not in held]
            optional_on = [i for i in optional_on if i not in held]
    auto = {}
    # (10 Dec 2026, D8) the Menu rows that belong to a mod on: on and fixed with it, as Framework items are
    for xid, why in auto_belongs(cat, on, unavailable)[1]:
        issues.append({'level': 'bad', 'item': xid,
                       'text': wording.t('msg.plan.name_is_needed_why_but_name', name=cat.items[xid]['name'], why=why[1], template=template['name'])})
    for xid, why in auto_belongs(cat, on, unavailable)[0]:
        if xid in locked: continue                      # (EF1: a Core item the template has on already, the Definitive's sprite-resize-fix: Core's lock and reason)
        if xid not in on: on.append(xid)
        locked.append(xid)
        auto[xid] = wording.t('msg.plan.on_because_why', why=why[1])
    # Framework items (Core > Framework): on automatically when a chosen item requires one, as the Extensions are
    fw_got, fw_blocked = auto_frameworks(cat, on, unavailable)
    for xid, why in fw_blocked:
        x = cat.items[xid]
        issues.append({'level': 'bad', 'item': xid,
                       'text': wording.t('msg.plan.name_is_needed_why_but_name', name=x['name'], why=why[1], template=template['name'])})
    for xid, why in fw_got:
        on.append(xid); locked.append(xid); auto[xid] = wording.t('msg.plan.on_because_why', why=why[1])
    # (17 Nov 2026) Core's unlocked items are on by default; one whose requirement isn't chosen is off by itself, with the
    # reason (Bestiary Trackers without the HQ Bestiary, a Tweak off by default), instead of a problem that blocks every
    # default plan. It is back on as soon as the requirement is chosen (unless the player switched it off)
    unmet = unmet_optional(cat, on, optional_on)
    auto_off = {i: wording.t('msg.plan.off_because_needs', needed=_names([cat.items[r] for r in rs])) for i, rs in unmet.items()}
    on = [i for i in on if i not in unmet]
    optional_on = [i for i in optional_on if i not in unmet]
    # Extensions: on automatically, exactly the ones the chosen mods need, each with its reason
    picks = {x: ((sel.get('settings') or {}).get(x) or {}).get('step') for x, m in cat.items.items() if m['steps']}     # the step the player picked
    got, blocked = auto_extensions(cat, on, unavailable, picks, env.get('given') if template['accepts'] != 'none' else None)    # (Base, the original game: no setting turns one on)
    for xid, why in blocked:
        x = cat.items[xid]
        issues.append({'level': 'bad', 'item': xid,
                       'text': wording.t('msg.plan.name_is_needed_why_but_name', name=x['name'], why=why[1], template=template['name'])})
    for xid, why in got:
        on.append(xid); locked.append(xid); auto[xid] = wording.t('msg.plan.on_because_why', why=why[1])
    on.sort(key=lambda i: cat.load_order(cat.items[i]))           # the load order: Core, Gaiden, Sync, Characters, Packages, Mods, Tweaks
    onset = set(on)
    for i in on:
        m = cat.items[i]
        for r in m['requires']:
            if r in cat.items and r not in onset:
                issues.append({'level': 'bad', 'text': wording.t('msg.plan.name_needs_name_2', name=m["name"], needed=cat.items[r]["name"]), 'fix': {'enable': r},
                               'item': i, 'other': r, 'tech': f'requires: {i} -> {r} (not on)'})
        for c in m['conflicts']:
            if c in onset and (c > i or i not in cat.items[c]['conflicts']):
                off = i if i not in locked else c if c not in locked else None      # the side the player can turn off
                issues.append({'level': 'bad', 'text': wording.t('msg.plan.name_can_t_be_used_with', name=m["name"], other_name=cat.items[c]["name"]) + (' ' + m['notes'] if m.get('notes') else ''),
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
            issues.append({'level': 'info', 'item': i, 'text': wording.t('msg.plan.name_changes_discs_which_this_build', name=m["name"], discs=', '.join(SLOT_NAMES[s] for s in m['applies_to']))})
    # discs: the template's and every mod's; the form (original or translated) the strictest asks
    need, forms = {}, {}
    for m in [template] + [cat.items[i] for i in on]:
        for s in m['discs']:
            need.setdefault(s, []).append(m['id'])
        for s, f in m['disc_forms'].items():
            if f != 'either':
                if forms.get(s, f) != f:
                    issues.append({'level': 'bad', 'text': wording.t('msg.plan.slot_one_choice_needs_the_original', slot=SLOT_NAMES[s])})
                forms[s] = f
    for s in (env.get('recipe_discs') or {}).get(template.get('recipe')) or []:   # read by the recipe itself (recipes.py)
        need.setdefault(s, []).append(template['id'])
    dl, japanese_original = [], []
    for s in SLOTS:
        if s not in need: continue
        d = (env.get('discs') or {}).get(s) or {'state': 'missing', 'message': wording.t('msg.plan.no_disc_chosen')}
        want = forms.get(s, 'either')
        got = 'translated' if d.get('translated') else 'original' if d.get('state') in ('ok', 'other-version') else None
        ok = d.get('state') == 'ok' and d.get('slot') == s and (want == 'either' or want == got)
        why = '' if ok else (d.get('message') or (wording.t('msg.plan.this_is_game', game=d.get("game") or "another disc") if d.get('slot') != s else
                             wording.t('msg.plan.this_build_needs_the_english_translation' if want == "translated" else 'msg.plan.this_build_needs_the_original_of', slot=SLOT_NAMES[s])))
        if d.get('state') == 'ok' and d.get('slot') != s: why = wording.t('msg.plan.this_is_game_not_slot', game=d.get("game"), slot=SLOT_NAMES[s])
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
            issues.append({'level': 'info', 'text': wording.t('msg.plan.slot_is_the_original_japanese_disc', slot=SLOT_NAMES[s_])})
    # the player's pick of the text (an item's `text_choice`: its choice setting, "translation" or "japanese", for the
    # discs it applies to; the user, 17 Nov 2026, the Premium Disc Standalone: "player picks in builder"): the original
    # Japanese needs the original Japanese disc, and its text counts as Japanese text below (the 4 MB cartridge); the
    # translation needs the translated image or the patch folder
    for i in on:
        sid = cat.items[i].get('text_choice')
        if not sid: continue
        pick = setting_values(cat.items[i], (sel.get('settings') or {}).get(i), template['setting_ranges'].get(i)).get(sid)
        for d in dl:
            if d['slot'] not in cat.items[i]['applies_to'] or not d['ok']: continue
            if pick == 'japanese':
                if d['have'] == 'original' and d.get('region') == 'Japan':
                    if d['slot'] not in japanese_text: japanese_text.append(d['slot'])
                    banks = text_bank_sizes(((env.get('discs') or {}).get(d['slot']) or {}).get('track1'))
                    if banks:        # the plan shows the banks that put GFS's directory table on the cartridge (3 Dec 2026)
                        big = max(banks, key=lambda b: b[1])
                        issues.append({'level': 'info', 'item': i, 'tech': 'japanese text banks: ' + ', '.join(f'{n} {z}' for n, z in banks),
                                       'text': wording.t('msg.plan.text_choice_bank_sizes', slot=d['name'], count=len(banks),
                                                         small=f'{min(z for n, z in banks):,}', large=f'{big[1]:,}', largest=big[0])})
                else:
                    issues.append({'level': 'bad', 'item': i, 'text': wording.t('msg.plan.text_choice_needs_the_japanese_disc', slot=d['name'])})
            elif d['slot'] in japanese_text:
                issues.append({'level': 'bad', 'item': i, 'text': wording.t('msg.plan.text_choice_needs_the_translation', slot=d['name'])})
    # Japanese text in a build that changes the game leaves no spare main memory: it needs the 4 MB cartridge (Q49, 13 Nov 2026)
    japanese_multi = bool(japanese_text) and template['accepts'] != 'none'
    if japanese_multi and target == 'none':
        issues.append({'level': 'warn', 'fix': {'target': 'cart'} if 'cart' in template['targets'] else None,
                       'tech': 'japanese text + changed build + target none: no spare main memory',
                       'text': wording.t('msg.plan.this_build_keeps_the_original_japanese')})
    # limits: the template's, then each mod's changes in order, then the target's budgets
    limits, order, tinfo = {}, [], TARGETS[target]
    for lim in template['limits']:
        limits[lim['id']] = dict(lim); order.append(lim['id'])
    settings = {i: setting_values(cat.items[i], (sel.get('settings') or {}).get(i), template['setting_ranges'].get(i))
                for i in on}
    if RENAME_ITEM in on:          # (1 Dec 2026) the names the player chose: each must fit the font and the windows (renames.py)
        import renames
        for who, why in renames.problems(settings['rename-characters'].get('names'), env.get('discs')):
            issues.append({'level': 'bad', 'item': 'rename-characters',
                           'text': wording.t('msg.rename.plan_name', name=cat.items['rename-characters']['name'], who=who if who is not None else '', why=why)})
    for i in on:                       # (10 Dec 2026, jf1) a chosen choice that needs a disc that isn't linked (the Japanese English font)
        for st in cat.items[i].get('settings') or []:
            if st.get('type') != 'choice': continue
            ch = next((c for c in st['choices'] if c['value'] == settings[i].get(st['id'])), None)
            if ch and ch.get('needs_linked') and ch['needs_linked'] not in linked:
                issues.append({'level': 'bad', 'item': i, 'tech': f'{i}.{st["id"]} = {ch["value"]}: needs_linked {ch["needs_linked"]}',
                               'text': wording.t('msg.plan.choice_needs_linked', name=cat.items[i]['name'], choice=ch.get('label') or str(ch['value']),
                                                 link=wording.t('msg.plan.link_jp_original') if ch['needs_linked'] == 'jp-original' else SLOT_NAMES.get(ch['needs_linked'], ch['needs_linked']))})
    ext_steps = extension_steps(cat, on, picks)         # an Extension with steps is built at the larger of the step its content needs and the one picked
    for x, info in ext_steps.items():
        if info['over']:
            issues.append({'level': 'bad', 'item': x, 'text': wording.t('msg.plan.step_over_the_largest', name=cat.items[x]['name'], n=info['count'],
                                                                         fits=max(t['fits'] for t in info['steps']))})
    step_cart = [cat.items[x]['name'] for x, info in ext_steps.items() if info['cartridge']]     # a cartridge-only step is built (the specials list's 120 / 300 / 512)
    cart_items = cart_in_items(cat, template, on, env)       # (17 Dec 2026) the items whose code this template has in the cartridge code block
    only_cart = [cat.items[x]['name'] for x in on if cat.items[x].get('cart_only') or x in cart_items]          # "4MB only" mods: they work only with the cartridge
    # (6 Dec 2026, round 93) a cart-only item refused on the no-cartridge target ('bad': it would break, or leave the engine reading a
    # cartridge that is not there), except the ones that only do nothing without it (cart_safe_without: the read cache, a warning)
    cart_break = [cat.items[x]['name'] for x in on if cat.items[x].get('cart_only') and not cat.items[x].get('cart_safe_without')
                  or (set(cat.items[x].get('switches') or []) & CART_USER_SWITCHES and not cat.items[x].get('cart_safe_without')) or x in cart_items]
    cart_warn = [n for n in only_cart if n not in cart_break]
    if cart_break and target == 'none':
        issues.append({'level': 'bad', 'fix': {'target': 'cart'} if 'cart' in template['targets'] else None,
                       'tech': 'a cartridge-only mod + target none: refused',
                       'text': wording.t('msg.plan.cart_only_refused', names=_and().join(cart_break))})
    if cart_warn and target == 'none':
        issues.append({'level': 'warn', 'fix': {'target': 'cart'} if 'cart' in template['targets'] else None,
                       'tech': 'a 4MB-only mod + target none',
                       'text': wording.t('msg.plan.cart_only_needs_the_cartridge', names=_and().join(cart_warn))})
    player_settings = {i: dict(v) for i, v in settings.items()}
    for xid, info in ext_steps.items():
        settings[xid] = dict(settings.get(xid) or {}, step=info['effective'] or 'auto')
    kept = storage_groups(cat, on, settings.get('storage-extension')) if 'storage-extension' in onset else {}
    if 'storage-extension' in onset:                    # each group on by the mods that change it (or the player's pick)
        settings['storage-extension'] = {g: 'on' if g in kept else 'auto' for g in KEEP_FIELDS}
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
    if 'extended-specials' in onset:                       # the specials block's rows (the Extension's own limit)
        sx = ext_steps.get('extended-specials') or {}
        fits = next((t['fits'] for t in sx.get('steps', []) if t['id'] == (sx.get('effective') or sx['steps'][0]['id'])), None) if sx.get('steps') else None
        limits['specials'] = dict(specials_limit(sum(cat.items[i]['adds_specials'] for i in on), fits), by=[cat.items['extended-specials']['name']])
        if 'specials' not in order: order.append('specials')
    if 'extended-spells' in onset:                         # the spells' block: the new ids built, the ones kept for the owner's values
        limits['spells'] = dict(spells_limit(), by=[cat.items['extended-spells']['name']])
        if 'spells' not in order: order.append('spells')
    if 'unified-save' in onset and 'save' in limits:   # (stage h) the unified save, its blocks, the storage groups' bytes
        sv = limits['save']
        campaign = CAMPAIGN_BLOCK if template.get('multi_campaign') or base_template(template) in ('definitive', 'base-edition') else 0
        # (16 Dec 2026, BT1) the PC's game save has no Trackers' block (save_unified.h under PLATFORM_PC: the counters are in the .sf3sav
        # container's wide key), so only a Saturn plan counts it
        bt_block = BESTIARY_BLOCK if 'bestiary-trackers' in onset and saturn else 0
        # (22 Dec 2026, wfw1) the Synchronology's continuation block (the waiting battle's record and, the owner's WX3 A, the waterfall's
        # restart copy): built with it (banks_build --sync: OPT_SPLIT_BATTLE), so counted with it (until this date it was left out)
        cont = CONT_BLOCK if 'chronological-cut' in onset and campaign else 0
        sv['value'] = SAVE_UNIFIED_BYTES + campaign + cont + storage_bytes(kept) + (SKILL_BLOCK if 'skill-tree' in onset else 0) + bt_block
        sv['estimate'] = False
        sv['note'] = wording.t('msg.plan.save_unified', blocks=save_blocks(sv['value']))
        if kept:
            sv.setdefault('by', []).append(cat.items['storage-extension']['name'])
            sv['note'] = wording.t('msg.plan.storage_groups', groups='; '.join(
                wording.t('msg.plan.storage_group', group=wording.t(f'item.storage-extension.setting.{g}.label'),
                          bytes=format(KEEP_FIELDS[g][1], ','), mods=_names([{'name': n} for n in who]) if who else wording.t('msg.plan.storage_picked'))
                for g, who in kept.items()), bytes=format(storage_bytes(kept), ',')) + ' ' + sv['note']
        if sv['value'] > X032_BUFFER and bt_block:          # (8 Dec 2026, fu3) the Trackers' block takes the all-in-one past the buffer: not buildable
            issues.append({'level': 'bad', 'item': 'bestiary-trackers',
                           'tech': f'bestiary trackers: unified save {sv["value"]} bytes > the file menu\'s room ({X032_BUFFER})',
                           'text': wording.t('msg.plan.trackers_buffer', bytes=format(sv['value'], ','), room=format(X032_BUFFER, ','))})
        elif sv['value'] > X032_BUFFER:                     # (wfw1) a build over the room is refused (save_unified.h asserts it)
            issues.append({'level': 'bad', 'item': 'storage-extension' if kept else 'unified-save',
                           'tech': f'unified save {sv["value"]} bytes > the file menu\'s room ({X032_BUFFER})',
                           'text': wording.t('msg.plan.storage_buffer', bytes=format(sv['value'], ','), room=format(X032_BUFFER, ','))})
        elif sv['value'] > X032_SAVE_BUF:                   # (wfw1, WX3 A) the larger-save layout: said on the page
            issues.append({'level': 'info', 'item': 'chronological-cut' if cont else 'storage-extension' if kept else 'unified-save',
                           'tech': f'unified save {sv["value"]} bytes > X032\'s buffer ({X032_SAVE_BUF}): the file menu\'s lists moved (SU_BIG), room {X032_BUFFER}',
                           'text': wording.t('msg.plan.save_large_layout', bytes=format(sv['value'], ','), buffer=format(X032_SAVE_BUF, ','),
                                             room=format(X032_BUFFER, ','))})
    opts_on = build_switches(cat, template, on, settings, sel.get('config_values'), cart_items)
    for g, who in guest_clashes(cat, on):                  # (26 Nov 2026) two mods adding the same guest as a character
        issues.append({'level': 'bad', 'item': GUEST_CHARACTERS[g][0], 'tech': f'guest_characters {g}: {who}',
                       'text': wording.t('msg.plan.guest_character_clash', name=cat.items[GUEST_CHARACTERS[g][0]]['name'], mods=_and().join(who))})
    for g, ctl, who in guest_blocks(cat, on):              # (3 Dec 2026, round 84 DK1) a mod adding the guest as a character blocks its Tweak
        # (14 Dec 2026, round 101 CM1) a pair an explicit conflict already reports (Control Rogan, Rogan joins Medion's force): one message
        adders = [i for i in on if g in (cat.items[i].get('guest_characters') or {})]
        if all(a in cat.items[ctl]['conflicts'] or ctl in cat.items[a]['conflicts'] for a in adders): continue
        issues.append({'level': 'bad', 'item': ctl, 'fix': {'disable': ctl}, 'tech': f'guest_characters {g}: {who} <-> {ctl} (both on)',
                       'text': wording.t('msg.plan.guest_character_block', name=cat.items[ctl]['name'], mods=_and().join(who))})
    fsel = dict(sel, disc_minutes=int((settings.get('film-space') or {}).get('disc') or 80) if 'film-space' in on else 80,
                film_forms={m['switches'][0]: (settings.get(i) or {}).get('form') for i, m in cat.items.items()
                            if i in on and m['switches'] and m['switches'][0] in _films_mod().SWITCHES
                            and (settings.get(i) or {}).get('form') in ('original', 'compact')})
    fp = films_plan(opts_on, content, fsel)                       # the films' forms (compact when the disc is full) and No FMV
    opts_on = fp['switches']
    if fp['auto_compact']:
        names = ', '.join(next((m['name'] for m in cat.items.values() if n in m['switches']), n) for n in fp['auto_compact'])
        issues.append({'level': 'info', 'item': None, 'text': wording.t('msg.plan.films_compacted', films=names,
                       mib=format(fp['mib'], ',.0f'), cap=fp['cap'], minutes=fp['minutes'])})
    if fp['over'] and not fp['nofmv']:
        issues.append({'level': 'warn', 'item': None, 'text': wording.t('msg.plan.films_still_over', mib=format(fp['mib'], ',.0f'),
                       cap=fp['cap'], minutes=fp['minutes'])})
    if fp['nofmv']:
        issues.append({'level': 'info', 'item': None, 'text': wording.t('msg.plan.films_none')})
    # the disc's files (Definitive Standalone S1 / S2: GFS's directory table, recipes.disc_room)
    room = env['disc_room'](template.get('recipe'), opts_on, env.get('discs')) if env.get('disc_room') else None
    room_names, files_cart = [], False
    if room:
        limits['files'], room_names = files_limit(cat, room, on, settings)
        if 'files' not in order: order.append('files')
        files_cart = room['files'] is not None and room['place'] != 'cart' and room['room'] < room['files'] <= room['cart_room']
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
            if fits_internal and save_target == 'internal': detail = wording.t('msg.plan.fits_blocks_of_510_blocks', blocks=save_blocks(sv["value"]))
            elif fits_internal: detail = wording.t('msg.plan.it_would_fit_the_internal_memory')
            elif save_target == 'external': detail = wording.t('msg.plan.needed_it_doesn_t_fit_the')
            else: detail = wording.t('msg.plan.doesn_t_fit_needs_the_external')
            limits['save_where'] = {'id': 'save_where', 'label': wording.t('msg.plan.saves_to'), 'text': f'{where} ({detail})'}
            order.insert(order.index('save') + 1, 'save_where')
    ram_used = limits.get('ram', {}).get('value') or 0
    needs_cart = ram_used > TARGETS['none']['ram']
    wants_cart = needs_cart or japanese_multi or files_cart or bool(step_cart) or bool(only_cart)      # (files_cart: the directory table goes on the cartridge; step_cart: an Extension's cartridge-only step)
    if step_cart and target == 'none':
        issues.append({'level': 'bad', 'fix': {'target': 'cart'} if 'cart' in template['targets'] else None,
                       'tech': 'an Extension step that needs the 4 MB cartridge + target none',
                       'text': wording.t('msg.plan.step_needs_the_cartridge', names=_and().join(step_cart))})
    cart_text = {'none': wording.t('msg.plan.not_used') if not wants_cart else wording.t('msg.plan.needed_and_this_target_has_none'),
                 'cart': wording.t('msg.plan.needed') if wants_cart else wording.t('msg.plan.not_needed'),
                 'emulator': wording.t('msg.plan.turn_the_emulator_s_on') if wants_cart else wording.t('msg.plan.not_needed')}[target]
    limits['cart'] = {'id': 'cart', 'label': wording.t('msg.plan.4_mb_ram_cartridge'), 'text': cart_text}
    if 'cart' not in order: order.append('cart')
    if added and total <= CHAR_MAX and 'save' in limits:        # the effect of the cast, in plain words
        cart_key = 'msg.plan.cart_needed' if needs_cart else 'msg.plan.cart_not_needed_advised' if tight else 'msg.plan.cart_not_needed'
        issues.append({'level': 'info', 'item': char_mods[0], 'text': wording.t(
            'msg.plan.cast_effect', total=total, original_chars=ORIGINAL_CHARS, added=added, extra_ram=format(extra_ram(total), ','),
            save_bytes=format(limits['save']['value'], ','), char_max=CHAR_MAX,
            fit=wording.t('msg.plan.so_it_fits_the_internal_memory' if fits_internal else 'msg.plan.so_it_needs_the_external_backup'),
            cart=wording.t(cart_key))})
    lout = []
    for k in order:
        lim = dict(limits[k])
        src = lim.pop('from_disc', None)
        if src:
            d = (env.get('discs') or {}).get(src) or {}
            lim['value'] = d.get('mib') if d.get('state') == 'ok' else None
            if lim['value'] is None: lim['note'] = (wording.t('msg.plan.note_shown_once_your_slot_disc', note=lim.get('note', ''), slot=SLOT_NAMES[src])).strip()
        v, mx = lim.get('value'), lim.get('max')
        lim['over'] = isinstance(v, (int, float)) and isinstance(mx, (int, float)) and v > mx
        if lim['over']:
            if k == 'ram':
                cart_fix = {'target': 'cart'} if 'cart' in template['targets'] else None
                issues.append({'level': 'bad', 'fix': cart_fix,
                               'text': wording.t('msg.plan.this_build_needs_more_spare_memory', target=tinfo["name"].lower(), needed=format(v, ',.0f'), limit=format(mx, ',.0f'), advice=(' ' + wording.t('msg.plan.choose_the_4_mb_cartridge')) if cart_fix and target == 'none' else '')})
            elif k == 'files':                     # (17 Nov 2026) a warning: the build's own check is the final word
                scen = SLOT_NAMES.get(room['scenario'], room['scenario'])
                off = next((i for i in on if cat.items[i]['name'] in room_names and i not in locked), None)
                issues.append({'level': 'warn', 'item': off, 'fix': {'disable': off} if off else None,
                               'tech': f'files: {v} directory entries, the table holds {mx} ({room["place"]}), '
                                       f'{room["cart_room"]} on the cartridge; added {room["added"]}',
                               'text': wording.t('msg.plan.disc_files_over_room' if files_cart else 'msg.plan.disc_files_over',
                                                 scenario=scen, files=format(v, ','), room=format(mx, ','),
                                                 items=', '.join(room_names) or wording.t('msg.plan.disc_files_added_nothing'))})
            elif k == 'characters':
                issues.append({'level': 'bad', 'item': char_mods[0] if char_mods else None,
                               'text': wording.t('msg.plan.the_character_mods_you_chose_bring', characters=format(v, ',.0f'), char_max=CHAR_MAX)})
            elif k == 'save':
                where = sinfo['name'].lower()
                if save_target == 'internal' and 'external' in save_targets:
                    fix = {'save_target': 'external'}
                    why = (wording.t('msg.plan.the_save_v_bytes_doesn_t', save=format(v, ',.0f'), where=where, limit=format(mx, ',.0f')))
                elif save_target == 'internal':
                    fix = None
                    why = (wording.t('msg.plan.the_save_v_bytes_doesn_t_2', save=format(v, ',.0f'), where=where, limit=format(mx, ',.0f')))
                else:
                    fix = None
                    why = wording.t('msg.plan.the_save_v_bytes_doesn_t_3', save=format(v, ',.0f'), where=where, limit=format(mx, ',.0f'))
                issues.append({'level': 'bad', 'text': why, 'fix': fix})
            else:
                issues.append({'level': 'bad', 'text': wording.t('msg.plan.label_v_is_more_than_the', label=lim["label"], amount=format(v, ',.0f'), limit=format(mx, ',.0f'))})
        lout.append(lim)
    # hardware readiness and known issues (capabilities 7 and 8)
    mib_lim = next((x for x in lout if x['id'] == 'disc'), None) or {}
    mib, mib_est = mib_lim.get('value'), bool(mib_lim.get('estimate'))
    if not isinstance(mib, (int, float)):
        mib, mib_est = fp['mib'] if fp['mib'] is not None else estimate_disc_mib(content), True
    base = 'S3' if any(x['slot'] == 'S3' for x in dl) else dl[0]['slot'] if dl else None
    regions = {d['region'] for d in dl if d['slot'] == base and d.get('region')}
    hw = hardware_verdict({
        'target': target, 'needs_cart': wants_cart or target == 'cart', 'japanese_multi': japanese_multi,
        'ram_over_none': needs_cart, 'save_bytes': limits.get('save', {}).get('value'), 'fits_internal': fits_internal,
        'disc_mib': mib, 'disc_estimate': mib_est, 'regions': regions, 'emulator_target': target == 'emulator',
        'over': [wording.t('msg.plan.label_is_over_its_limit', label=x["label"].lower()) for x in lout if x.get('over') and x['id'] not in ('ram', 'save', 'disc', 'files')]})
    # (cs7) the relinked layout of this template's build: the all-in-one's with or without the Synchronology
    # ('chronological-cut': recipes.SYNC_ITEM)
    import codespace
    space = code_space(cat, on, locked, settings, opts_on, (env.get('layouts') or {}).get(template.get('recipe')),
                       template['scenarios'], codespace.relink_target(template.get('recipe'), 'chronological-cut' in on))
    issues += space.pop('issues')
    known = {'original': original_bugs_present(content, opts_on),
             'mods': [{'mod': i, 'name': cat.items[i]['name'], 'text': t} for i in on for t in cat.items[i]['known_issues']]}
    # can it build?
    if template['status'] != 'available': reasons.append(wording.t('msg.plan.name_is_planned_it_can_t', name=template["name"]))
    # (4 Dec 2026) Developer on (the page's checkbox, settings show_developer): a build may include items still marked planned,
    # as build.py --force does for them; they stay listed, as a warning, so the build is known for a test build
    if planned and env.get('include_planned'):
        issues.append({'level': 'warn', 'text': wording.t('msg.plan.developer_includes_planned', count=len(planned),
                                                          list=', '.join(cat.items[i]['name'] for i in planned)),
                       'tech': 'include_planned: Developer on, planned items: ' + ', '.join(planned)})
    elif planned:
        reasons.append(wording.t('msg.plan.name_is_planned_not_ready_yet', name=cat.items[planned[0]]["name"]) if len(planned) == 1 else
                       wording.t('msg.plan.count_of_the_chosen_changes_are', count=len(planned)))
    recipe = template.get('recipe')
    recipes = env.get('recipes') or {}
    if template['status'] == 'available' and recipe not in recipes:
        reasons.append(wording.t('msg.plan.this_builder_can_t_make_name', name=template["name"]))
    for d in dl:
        if not d['ok']: reasons.append(f'{d["name"]}: {d["why"]}')
    if patch and not patch['ok']:
        reasons.append(wording.t('msg.plan.the_translation_s_patch_folder_value', why=patch['message'] if patch['missing'] == [] else
                       wording.t('msg.plan.it_lacks_list', list=', '.join(patch['missing'][:4]))))
    reasons += [x['text'] for x in issues if x['level'] == 'bad']
    if not env.get('output_dir'): reasons.append(wording.t('msg.plan.choose_a_folder_for_the_finished'))
    files = [dict(f, mod=i) for i in on for f in cat.items[i]['files']]
    result = {'template': template['id'], 'on': on, 'locked': locked, 'ignored': ignored, 'planned': planned, 'planned_held': planned_held,
              'planned_included': bool(planned and env.get('include_planned')),
              'core': [i for i in on if cat.items[i]['core'] and not cat.items[i]['extension']], 'auto': auto,
              'optional_core': optional_on, 'optional_off': [i for i in optional if i not in optional_on], 'auto_off': auto_off,
              'not_linked': not_linked, 'linked': sorted(linked), 'load_order': {i: cat.load_order(cat.items[i]) for i in on},
              'sections': [n for n, _ in cat.sections()],
              'built_in': built_in, 'unavailable': unavailable, 'target': target, 'targets': template['targets'],
              'needs_cart': needs_cart, 'save_target': save_target, 'save_targets': save_targets,
              'fits_internal': fits_internal, 'needs_backup': fits_internal is False,
              'setting_ranges': template['setting_ranges'], 'characters': characters,
              'issues': issues, 'discs': dl, 'patch': patch, 'limits': lout, 'files': files,
              'switches': opts_on, 'films': fp['rows'], 'disc_minutes': fp['minutes'], 'code_space': space,
              'settings': player_settings, 'extension_steps': ext_steps, 'hardware': hw, 'known_issues': known,
              'recipe': recipe, 'output_dir': env.get('output_dir'), 'output_name': template.get('output_name') or template['name']}
    if not reasons and recipe in recipes:
        reasons += recipes[recipe](result)
    result['reasons'] = list(dict.fromkeys(reasons))
    result['can_build'] = not result['reasons']
    return result


def default_on(cat, template):
    """the items TEMPLATE (a manifest) has on before the player changes anything, every disc and the patch folder taken as
    linked: its own items and defaults, Core's (its quality of life too: on by default), and the Extensions those need
    (16 Nov 2026: a standalone's campaign brings its Extensions, as on the Definitive)"""
    un, links = unavailable_for(cat, template), set(LINKS)
    optional = core_for(cat, template, un, links, optional=True)
    core = core_for(cat, template, un, links) + optional
    # (14 Dec 2026, EM15) a default the template can't take (unavailable_for: e.g. a Synchronology item, multi_campaign, on a single scenario's
    # campaign) is left out, as plan() leaves it out
    on = list(dict.fromkeys(i for i in list(template['includes']) + [d for d in template['defaults'] if d not in un] + core if i in cat.items))
    on += [x for x, _ in auto_belongs(cat, on, un)[0] if x not in on]       # (10 Dec 2026, D8) the Menu rows that belong to an item on
    on += [x for x, _ in auto_frameworks(cat, on, un)[0]]       # (23 Nov 2026) the Framework items the items on require
    unmet = unmet_optional(cat, on, optional)                    # (17 Nov 2026: as plan(): off by themselves)
    on = [i for i in on if i not in unmet]
    return on + [x for x, _ in auto_extensions(cat, on, un)[0]]


def unmet_optional(cat, on, optional):
    """(17 Nov 2026) the items of OPTIONAL (Core's unlocked items: on by default) in ON whose requirement isn't in ON, the
    others left out again until none is: {id: [the requirements not chosen]}. plan() and default_on() leave them off"""
    off = {}
    while True:
        onset = set(on) - set(off)
        drop = {i: [r for r in cat.items[i]['requires'] if r in cat.items and r not in onset] for i in optional if i in onset}
        drop = {i: rs for i, rs in drop.items() if rs}
        if not drop: return off
        off.update(drop)


def template_switches(cat, template_id):
    """the build switches a template has on before the player changes anything: those of default_on (its locked mods,
    its defaults, Core's quality of life and the Extensions they need), and the off switches of the items it leaves off"""
    t = cat.items[template_id]
    return build_switches(cat, t, default_on(cat, t))


# ---- the standalones (the user, 16 Nov 2026: "Use unified numbering, the idea is that the standalones are the same exact
# experience as that specific campaign on the Definitive Edition Synchronology disc, and that they're all stable. We aim to
# get everything compatible across all scenarios."). A single-scenario template names the all-in-one template it is the
# standalone of ("standalone_of": "definitive"); its items are that template's narrowed to its scenario by the same rules
# as any template (unavailable_for: applies_to, multi_campaign): its campaign (each campaign applies to its own
# scenario) with the Extensions the campaign needs (needs_extensions), its fixes and quality of life. Nothing is listed
# twice by hand; the catalog check compares the two.

def campaign_of(cat, template):
    """the standalone TEMPLATE's campaign as its all-in-one template has it: that template narrowed to TEMPLATE's
    scenarios (a manifest for default_on)"""
    return dict(cat.items[template['standalone_of']], scenarios=list(template['scenarios']))


def standalone_problems(cat):
    """[problem] for each standalone template whose default switches differ from its campaign's on the all-in-one
    template (campaign_of): what only one of them has"""
    out = []
    for m in cat.items.values():
        if m['kind'] != 'template' or not m.get('standalone_of') or m['standalone_of'] not in cat.items: continue
        # (20 Nov 2026) the films are the disc's own, not the campaign's: a standalone plays its own scenario's, the
        # all-in-one its (the user: "Only S3 ending FMV would be played during Synchronology campaign")
        own = lambda sw: {o for o in sw if not o.startswith('FILM_')}
        mine = own(template_switches(cat, m['id']))
        c = campaign_of(cat, m)
        theirs = own(build_switches(cat, c, default_on(cat, c)))
        if mine != theirs:
            out.append(f'{m["_file"]}: its default switches are not {m["standalone_of"]}\'s {"/".join(m["scenarios"])} '
                       f'campaign\'s: only here {", ".join(sorted(mine - theirs)) or "-"}; only there '
                       f'{", ".join(sorted(theirs - mine)) or "-"}')
    return out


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
