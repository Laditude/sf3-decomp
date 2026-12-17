"""The data editor (16 Dec 2026; the owner's answers, round 115): the merged tables in tabs, each a grid of all rows and a
form for the selected row, the edits kept in named edit sets (docs/DATA_EDITOR.md).

An edit set is a player mod (docs/BUILDER_MODS.md, format 2) in the builder's data folder:

    <DATA_DIR>/mods/<set>/mod.json                 the manifest; "x-edit-set" marks it as the editor's
    <DATA_DIR>/mods/<set>/tables/<table>.csv       override rows in data/overrides' columns (docs/DATA_TABLES.md section 6);
                                                   files entry action 'changes'
    <DATA_DIR>/mods/<set>/tables/shop_inventories.csv   the shop lists in the Extended shop lists' terms (scenario, shop,
                                                   the Definitive's item ids: tools/data/shop_inventory.py); action 'replaces'

so the builder's Mods step lists it ("Yours") and the build record names it as it names any mod; a build applies it
when it is ticked (docs/DATA_EDITOR.md "Builds"). The set the editor works on is <DATA_DIR>/editor.json.

The values shown are the merged tables (data/merged: the discs' tables with data/overrides applied); a set's cells are
on top of them. An edit changes every scenario (Q4 A); a scenario's own value is the column <column>@<disc>.
Which merged tables (17 Dec 2026, the lead: the data editor from the setup): the editor server's Work folder's (--work,
the developer's P:/.../Work) when it has them; else the newest folder the builder made from the player's discs
(<DATA_DIR>/from_disc/<key>, tools/builder/workdisc.py), looked for again at each request (a build may make one while
the editor is open). Those folders hold no item icons or portraits: the page shows empty boxes in their place.
"""
import os, sys, json, re, time, shutil, threading, importlib.util, builtins

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
_DATA_TOOLS = os.path.join(ROOT, 'tools', 'data')

# (17 Dec 2026, the lead's review) tools/data's modules under their own names. extract, items, mpd and monsters are also
# tools/port's and tools/monsters' modules, which the editor server's Monsters page imports by those names: with both
# through sys.path, whichever page came first took the names (merge.tables() got the port's extract, monlib.Work the
# data's monsters) until the server restarted. Each tools/data module is loaded by its file as sf3data__<name>, with an
# __import__ of its own that gives tools/data's modules for their names (any import in it, at the top or in a function);
# every other import is the normal one. tools/data is not left on sys.path (its modules put it there when they load).
_DATA_NAMES = frozenset(f[:-3] for f in os.listdir(_DATA_TOOLS) if f.endswith('.py'))
_DATA_KEY = 'sf3data__'
_data_lock = threading.RLock()


def _data_import(name, globals=None, locals=None, fromlist=(), level=0):
    if level == 0 and name in _DATA_NAMES: return data_module(name)
    return builtins.__import__(name, globals, locals, fromlist, level)


_DATA_BUILTINS = dict(vars(builtins), __import__=_data_import)


def _on_path():
    """how often tools/data is on sys.path now"""
    me = os.path.normcase(os.path.abspath(_DATA_TOOLS))
    return sum(os.path.normcase(os.path.abspath(q or '.')) == me for q in sys.path)


def _off_path(had):
    """tools/data's entries that its modules put on sys.path (they insert it when they load or run) taken off again, the
    first ones first, down to HAD (the entries a caller of its own had: a test, a tool)"""
    me = os.path.normcase(os.path.abspath(_DATA_TOOLS))
    extra = _on_path() - had
    out = []
    for q in sys.path:
        if extra > 0 and os.path.normcase(os.path.abspath(q or '.')) == me: extra -= 1; continue
        out.append(q)
    sys.path[:] = out


def data_module(name):
    """tools/data/NAME.py, loaded once as sf3data__NAME (see above)"""
    key = _DATA_KEY + name
    with _data_lock:
        m = sys.modules.get(key)
        if m is not None: return m
        spec = importlib.util.spec_from_file_location(key, os.path.join(_DATA_TOOLS, name + '.py'))
        m = importlib.util.module_from_spec(spec)
        m.__builtins__ = _DATA_BUILTINS
        sys.modules[key] = m
        had = _on_path()
        try:
            spec.loader.exec_module(m)
        except BaseException:
            sys.modules.pop(key, None)
            raise
        finally:
            _off_path(had)
        return m


def _load(name, path):
    """a module by its file (tools/builder has a server.py of its own: it is not put on sys.path)"""
    spec = importlib.util.spec_from_file_location(name, path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


app_paths = _load('builder_app_paths', os.path.join(ROOT, 'tools', 'builder', 'app_paths.py'))   # the builder's data folder
wording = _load('builder_wording', os.path.join(ROOT, 'tools', 'builder', 'wording.py'))   # (an edit set's text on the Mods step)
_common = data_module('common')
read_csv, from_csv, to_csv, number, EFFECTIVE, TAGS = (_common.read_csv, _common.from_csv, _common.to_csv, _common.number,
                                                        _common.EFFECTIVE, _common.TAGS)

SET_MARK = 'x-edit-set'
SET_FORMAT = 1
EXPORT_KIND = 'sf3sync-edit-set'
SLUG = re.compile(r'[a-z0-9][a-z0-9-]{0,47}')

# the tabs: (table, label, group). BUILT: tabs with a grid and a form; the others are listed with the order they come in
# (the owner's Q6: Items, Shops, then spells and skills, characters and classes, the rest)
TABS = [('items', 'Items', 'Equipment'), ('weapon_types', 'Weapon types', 'Equipment'),
        ('weapon_ranks', 'Weapon ranks', 'Equipment'), ('weapon_spells', 'Weapon spells', 'Equipment'),
        ('shop_lists', 'Shops', 'Shops'), ('shop_deals', 'Deals', 'Shops'), ('shop_rare', 'Rare items', 'Shops'),
        ('spells', 'Spells', 'Magic'), ('specials', 'Specials', 'Magic'), ('special_effects', 'Special effects', 'Magic'),
        ('characters', 'Characters', 'Force'), ('classes', 'Classes', 'Force'),
        ('character_classes', 'Growth and spells', 'Force'), ('promotions', 'Promotions', 'Force'),
        ('hero_list', 'Hero list', 'Force'), ('friendship_pairs', 'Pairs', 'Friendship'),
        ('support_bonuses', 'Support bonuses', 'Friendship'), ('friendship_levels', 'Levels', 'Friendship'),
        ('monster_types', 'Monsters', 'Monsters'), ('battle_units', 'Units', 'Battles'),
        ('battle_ai_orders', 'AI orders', 'Battles'), ('battle_terrain', 'Terrain', 'Battles')]
BUILT = {'items', 'shop_lists'}
LATER = {'spells': 'next', 'specials': 'next', 'special_effects': 'next',
         'shop_deals': 'The Shops tab shows each scenario\'s deals (read only). Changing them is not built yet.',
         'shop_rare': 'The Shops tab shows each scenario\'s rare items (read only). Changing them is not built yet.'}
# the editors that become tabs of the one window (Q2 A): (label, page)
EDITORS = [('Scenes', '/'), ('Maps', '/maps'), ('Monsters (sets)', '/monsters'), ('Audio', '/audio'),
           ('Spell looks', '/looks'), ('Weapons', '/weapons'), ('Campaign map', '/campaign')]

# the id ranges builds hold today, and the project's plan (docs/REGISTRY.md 1.3; decomp/include/registry_items.h)
ID_RANGES = {'items': {'max': 0x1FF, 'built': 0x13D,
                       'new': 'Builds hold 318 items (0x000-0x13D): new items need build work that is not done yet. '
                              'Changes to the existing items work now.'}}
REF_TABLE = {'monsters': 'monster_types'}

# the Shops tab: a set's shop lists are kept in the Extended shop lists' terms (tools/data/shop_inventory.py, 14 Dec 2026):
# scenario, the shop's name ('Weapons N', 'Items 1NN'), the Definitive's item ids. A list named there replaces the bank's
# list; the others stay. The Premium Disc opens no shops (its X023 lists are S3's)
SHOP_FILE = 'shop_inventories'
SHOP_HEAD = ['scenario', 'shop', 'items', 'note']
SHOP_TAGS = ('S1', 'S2', 'S3')
SHOP_EXTENSION = 'extended-shop-lists'


def _si():
    return data_module('shop_inventory')        # tools/data/shop_inventory.py (standard library only)


def _merge():
    return data_module('merge')                     # imports every table's module: only when a table is opened


def has_tables(work):
    return bool(work) and os.path.isfile(os.path.join(work, 'data', 'merged', 'items.csv'))


def builder_tables():
    """(17 Dec 2026) the newest work folder the builder made from the player's discs whose merged tables are there
    (<DATA_DIR>/from_disc/<key> with its .done, which each build touches at its start: workdisc.prepare), or None"""
    root = os.path.join(app_paths.DATA_DIR, 'from_disc')
    try: names = os.listdir(root)
    except OSError: return None
    best = None
    for n in names:
        d = os.path.join(root, n)
        try: t = os.path.getmtime(os.path.join(d, '.done'))
        except OSError: continue
        if has_tables(d) and (best is None or t > best[0]): best = (t, d)
    return best and best[1]


class Data:
    def __init__(self, work):
        self.given = work                   # the editor server's Work folder (--work)
        self.lock = threading.Lock()
        self._cache = {}

    # ---------------------------------------------------------------------------------------------------- paths
    @property
    def work(self):
        """the folder whose data/merged the editor shows: the server's Work folder when it has the merged tables, else the
        builder's newest one made from the player's discs (builder_tables), else None"""
        if has_tables(self.given): return self.given
        return builder_tables()

    @property
    def source(self):
        return 'work' if has_tables(self.given) else 'builder' if builder_tables() else None

    @property
    def merged_dir(self):
        w = self.work
        return os.path.join(w, 'data', 'merged') if w else None

    @property
    def mods_dir(self): return app_paths.USER_MODS

    def set_dir(self, sid):
        if not SLUG.fullmatch(sid or ''): raise ValueError(f'not an edit set: {sid!r}')
        return os.path.join(self.mods_dir, sid)

    # --------------------------------------------------------------------------------------------- the tables
    def merged(self, name):
        d = self.merged_dir
        if not d:
            raise ValueError('No tables yet. The data editor shows the tables the Builder makes from your discs: link your '
                             'discs in the Builder and make a build once, then reload this page.')
        p = os.path.join(d, name + '.csv')
        if not os.path.isfile(p): raise ValueError(f'no merged table {name} (run tools/data/extract.py)')
        st = os.stat(p).st_mtime
        c = self._cache.get(name)
        if not c or c[0] != (p, st):
            head, rows = read_csv(p)
            c = self._cache[name] = ((p, st), head, rows)
        return c[1], c[2]

    def count(self, name):
        try: return len(self.merged(name)[1])
        except ValueError: return None

    def columns(self, name):
        m = _merge()
        cols = m.cols_of(name)
        head, _ = self.merged(name)
        out = []
        for c in head:
            base = c.split('@')[0]
            col = cols.get(base)
            d = dict(name=c, disc=c.split('@')[1] if '@' in c else None)
            if col is None:
                d.update(kind='key' if c == 'sf3sync_id' or c.endswith('_id') else 'info', editable=False)
            else:
                text = base in m.PROJECT_TEXT
                d.update(kind='text' if text else (col.fmt if col.stored else 'info'), size=col.size,
                         lo=getattr(col, 'lo', None), hi=getattr(col, 'hi', None), valid=col.valid,
                         ref=REF_TABLE.get(col.ref, col.ref), desc=(col.desc or '').strip(),
                         editable=bool(col.stored or text) and c != m.RENAMED.get(name, 'id'))
                if name == 'items' and re.fullmatch(r'mod\d_value', base):
                    d.update(lo=-128, hi=255)       # (items.py ModValue, the writer: a stat's signed value, or a spell row / special id to 255)
            out.append(d)
        return out

    def table(self, name, sid=None):
        if name not in dict((t, 1) for t, _, _ in TABS): raise ValueError(f'not a table of the editor: {name}')
        sid = sid or self.current()
        if sid: self.manifest(sid)                      # (only the editor's own sets: x-edit-set)
        if name == 'shop_lists': return self.shops(sid)
        head, rows = self.merged(name)
        edits = self.set_rows(sid, name) if sid else {}
        r = dict(table=name, key='sf3sync_id', columns=self.columns(name), rows=rows, edits=edits, set=sid,
                 limits=self.limits(name, rows, edits))
        if name == 'items': r['extra'] = self.item_extra(rows)
        return r

    def limits(self, name, rows, edits):
        ids = [number(r['sf3sync_id']) for r in rows if re.fullmatch(r'0x[0-9A-Fa-f]+|\d+', r['sf3sync_id'] or '')]
        rng = ID_RANGES.get(name, {})
        return dict(rows=len(rows), used=len(ids), max=rng.get('max'), built=rng.get('built'),
                    new_entries=dict(possible=False, why=rng.get('new') or 'New entries for this table are not built yet.'),
                    changed_rows=len(edits))

    # -------------------------------------------------------------------------------------------- items' links
    def item_extra(self, rows):
        """what the Items tab shows beside the values: icons, names of the ids, who uses each item"""
        tab = self.tab
        def h(v):
            try: return number(v)
            except (ValueError, TypeError): return None
        icons = self.item_icons()
        sp_icons = {h(r['spell']): icon_url(r.get('icon')) for r in tab('spell_icons')}
        spells = {h(r['sf3sync_id']): dict(name=r['name'], icon=sp_icons.get(h(r['sf3sync_id']))) for r in tab('spells')}
        types = {h(r['sf3sync_id']): dict(name=r['name'], kind=r.get('kind')) for r in tab('weapon_types')}
        faces = {}
        for r in tab('portrait_slots'):
            if r.get('tier0') and r['character_name'] not in faces:
                faces[r['character_name']] = {t: f'/api/data/face/{r["file"]}/{r[f"tier{t}"]}' for t in range(3) if r.get(f'tier{t}')}
        used = {}
        def add(i, what):
            if i: used.setdefault(i, []).append(what)
        for c in tab('characters'):
            for k in ('weapon', 'accessory', 'item1', 'item2', 'item3', 'item4'):
                v = h(c.get(k))
                if v: add(v & 0x1FF, dict(kind='start', who=c['name'], slot=k, face=faces.get(c['name'], {}).get(0)))
        place = {(s['scenario'], s['x1_name']): s['place'] for s in tab('scenes')}
        opened = {}
        for c in tab('shop_calls'):
            opened.setdefault((c['scenario'], c['list']), set()).add(place.get((c['scenario'], c['file']), c['file']))
        for kind, t in (('shop', 'shop_lists'), ('deal', 'shop_deals'), ('rare', 'shop_rare')):
            for s in tab(t):
                for x in (s.get('items') or '').split():
                    add(h(x), dict(kind=kind, scenario=s['scenario'], list=s['list'],
                                   where=sorted(opened.get((s['scenario'], s['list']), ())) if kind == 'shop' else []))
        for m in tab('monster_types'):
            add(h(m.get('drop_item')), dict(kind='drop', who=m['name']))
        worn = {}
        for cr in tab('character_classes'):
            for k in range(1, 5):
                t = h(cr.get(f'weapon_type{k}'))
                if t: worn.setdefault(t, []).append(dict(who=cr['character_name'], cls=cr['class_name'],
                                                         face=faces.get(cr['character_name'], {}).get(int(cr.get('tier') or 0))))
        _merge()
        items_mod = data_module('items')             # tools/data/items.py; its reg_items is tools/registry/items.py
        regmod = items_mod.reg_items
        return dict(icons={f'0x{k:03X}': v for k, v in icons.items() if k is not None and v},
                    spells={f'0x{k:02X}': v for k, v in spells.items() if k is not None},
                    types={f'0x{k:02X}': v for k, v in types.items() if k is not None},
                    used={f'0x{k:03X}': v for k, v in used.items() if k is not None},
                    worn={f'0x{k:02X}': v for k, v in worn.items()},
                    flags=regmod.FLAG_NAMES, requires=regmod.REQ_NAMES,
                    stats={str(k): v for k, v in regmod.STAT.items()},
                    effective={str(k): v for k, v in EFFECTIVE.items()},
                    areas={str(k): v for k, v in items_mod.AREA_NAMES.items()}, discs=list(TAGS))

    def tab(self, n):
        try: return self.merged(n)[1]
        except ValueError: return []

    def item_icons(self):
        out = {}
        for r in self.tab('item_icons'):
            try: out[number(r['item'])] = icon_url(r.get('icon'))
            except (ValueError, TypeError): pass
        return out

    # ----------------------------------------------------------------------------------------------- shops
    def shop_rows(self):
        return self.tab('shop_lists'), self.tab('shop_deals'), self.tab('shop_rare')

    def shop_room(self, tag):
        """bytes a bank's deals and rare items take in X023's room, as the build's pre-check counts them
        (shop_inventory.table_parts and need_bytes: pack()'s blobs, equal ones once); the lists' bytes the window adds live"""
        SI = _si()
        _, deals, rare = SI.table_parts(tag, *self.shop_rows())
        return SI.need_bytes([], deals, rare)

    def shops(self, sid):
        """the Shops tab: every list of S1, S2 and S3 in the Definitive's item ids (the disc's record mapped by
        data/registry/items.json), the places whose scenes open it, the set's lists, the deals and rare items, the room"""
        SI = _si()
        maps = {t: SI.registry_map(t) for t in ('S1', 'S2')}
        def defid(tag, w): return maps.get(tag, {}).get(w, w)
        def ids(tag, s): return ' '.join(f'0x{defid(tag, number(w)):03X}' for w in (s or '').split())
        place = {(s['scenario'], s['x1_name']): s['place'] for s in self.tab('scenes')}
        opened = {}
        for c in self.tab('shop_calls'):
            try: k = int(c['list'])
            except (ValueError, TypeError): continue
            opened.setdefault((c['scenario'], k), set()).add(place.get((c['scenario'], c['file']), c['file']))
        rows = []
        for r in self.tab('shop_lists'):
            if r['scenario'] not in SHOP_TAGS: continue
            k = int(r['list'])
            rows.append(dict(sf3sync_id=f'{r["scenario"]}/{k}', scenario=r['scenario'], list=k, name=SI.shop_name(k),
                             items=ids(r['scenario'], r['items']), places=sorted(opened.get((r['scenario'], k), ())),
                             shared=[f'{r["scenario"]}/{j}' for j in (r.get('shared') or '').split()]))
        def words(tag, s):
            out = []
            for w in (s or '').split():
                v = number(w)
                out.append(f'0x{defid(tag, v):03X}' if v <= 0x1FF else f'0x{v:04X}')
            return out
        deals = [dict(scenario=r['scenario'], list=r['list'], flag=r.get('flag') or '', items=words(r['scenario'], r['items']))
                 for r in self.tab('shop_deals') if r['scenario'] in SHOP_TAGS]
        rare = [dict(scenario=r['scenario'], list=r['list'], flags=(r.get('flags') or '').split(), items=words(r['scenario'], r['items']))
                for r in self.tab('shop_rare') if r['scenario'] in SHOP_TAGS]
        icons = self.item_icons()
        iedits = self.set_rows(sid, 'items') if sid else {}
        cat = {}
        for r in self.tab('items'):
            i = number(r['sf3sync_id'])
            if not 0 < i <= SI.ITEM_LAST or i in SI.NOT_ITEMS: continue
            e = iedits.get(r['sf3sync_id'], {})
            name = e.get('name', r['name'])
            if not name or set(name) == {'?'}: continue
            cat[f'0x{i:03X}'] = dict(name=name, price=e.get('price', r['price']), type=r.get('type_name'),
                                     attack=e.get('attack', r.get('attack')), defence=e.get('defence', r.get('defence')),
                                     icon=icons.get(i), discs=[t for t in TAGS if r.get(f'{t}_id')])
        edits = self.set_rows(sid, 'shop_lists') if sid else {}
        room_a, room_b = SI.PLACE_A[1] - SI.PLACE_A[0], SI.PLACE_B[1] - SI.PLACE_B[0]
        limits = dict(rows=len(rows), changed_rows=len(edits), max_items=SI.MAX_ITEMS, item_last=SI.ITEM_LAST,
                      room=room_a + room_b, room_a=room_a, room_b=room_b, fixed={t: self.shop_room(t) for t in SHOP_TAGS},
                      new_entries=dict(possible=False, why=ID_RANGES['items']['new']))
        return dict(table='shop_lists', key='sf3sync_id', columns=[dict(name='items', kind='list', editable=True)],
                    rows=rows, edits=edits, set=sid, limits=limits,
                    extra=dict(items=cat, deals=deals, rare=rare, scenarios=list(SHOP_TAGS)))

    def save_shops(self, b, sid):
        """the set's shop lists (tables/shop_inventories.csv) with B's edits {'<scenario>/<row>': {'items': ids or null}};
        a list over the maximum, an id past the Definitive's items, an opened shop left empty is not taken; a bank's lists
        past its room: nothing is written"""
        SI = _si()
        T = self.shops(sid)
        by_id = {r['sf3sync_id']: r for r in T['rows']}
        cur = {k: dict(v) for k, v in T['edits'].items()}
        problems = []
        for rid, cells in (b.get('edits') or {}).items():
            r = by_id.get(rid)
            if r is None: problems.append(f'{rid}: no such shop list'); continue
            if 'items' not in cells: continue
            if cells['items'] is None: cur.pop(rid, None); continue
            try: its = [number(w) for w in str(cells['items']).split()]
            except ValueError: problems.append(f'{r["scenario"]} {r["name"]}: {cells["items"]!r} is not a list of item ids'); continue
            bad = [i for i in its if not 0 < i <= SI.ITEM_LAST or i in SI.NOT_ITEMS]
            if bad: problems.append(f'{r["scenario"]} {r["name"]}: {", ".join(f"0x{i:03X}" for i in bad)} is not an item the Definitive has'); continue
            if len(its) > SI.MAX_ITEMS: problems.append(f'{r["scenario"]} {r["name"]}: {len(its)} items; a list holds at most {SI.MAX_ITEMS}'); continue
            if not its and r['places']: problems.append(f'{r["scenario"]} {r["name"]}: a scene opens this shop: give it at least one item'); continue
            text = ' '.join(f'0x{i:03X}' for i in its)
            if text == r['items']: cur.pop(rid, None)
            else: cur[rid] = {'items': text}
        rows = self.shop_rows()
        for tag in SHOP_TAGS:
            # (17 Dec 2026, the lead's review) by the key's row: a list of the set's file the tables don't have (a stale row)
            # is kept as it is and counted, not a KeyError
            lists = {int(k.split('/')[1]): [number(w) for w in v['items'].split()] for k, v in cur.items() if k.startswith(tag + '/')}
            need, bad = SI.room_need(tag, lists, *rows)        # the build's pre-check (recipes.shop_check) counts the same
            if bad:
                problems.append(bad + '. Nothing was saved')
                return dict(edits=T['edits'], problems=problems, warnings=[], sets=self.sets())
        out = []
        for rid, v in sorted(cur.items(), key=lambda kv: (kv[0].split('/')[0], int(kv[0].split('/')[1]))):
            r = by_id.get(rid)
            if r is None:                               # (a stale row: kept as the set has it)
                out.append(dict(scenario=rid.split('/')[0], shop=SI.shop_name(int(rid.split('/')[1])), items=v['items'], note=''))
                continue
            out.append(dict(scenario=r['scenario'], shop=r['name'], items=v['items'],
                            note=('; '.join(r['places']) if r['places'] else 'no scene opens it')))
        with self.lock:
            p = self.table_file(sid, 'shop_lists')
            os.makedirs(os.path.dirname(p), exist_ok=True)
            if out:
                with open(p, 'w', encoding='utf-8', newline='') as f: f.write(to_csv(SHOP_HEAD, out))
            elif os.path.exists(p): os.remove(p)
            self.refresh_manifest(sid)
        return dict(edits=self.set_rows(sid, 'shop_lists'), problems=problems, warnings=[], sets=self.sets())

    # --------------------------------------------------------------------------------------------- edit sets
    def sets(self):
        out = []
        if os.path.isdir(self.mods_dir):
            for d in sorted(os.listdir(self.mods_dir)):
                m = self.manifest(d, quiet=True)
                if m and SET_MARK in m:
                    out.append(dict(id=d, name=m.get('name', d), changed=m[SET_MARK].get('changed'),
                                    tables={t: len(self.set_rows(d, t)) for t in self.set_tables(d)}))
        return out

    def manifest(self, sid, quiet=False):
        """an edit set's mod.json; (17 Dec 2026, the lead's review) only a folder whose mod.json has the data editor's mark
        (x-edit-set) is one: another player mod (one downloaded, or made by hand) is never read, written, copied or moved
        by the editor. QUIET: None for a folder that isn't one, else ValueError"""
        p = os.path.join(self.set_dir(sid), 'mod.json')
        try: m = json.load(open(p, encoding='utf-8'))
        except (OSError, ValueError): m = None
        if isinstance(m, dict) and isinstance(m.get(SET_MARK), dict): return m
        if quiet: return None
        if m is None: raise ValueError(f'no edit set {sid}')
        raise ValueError(f'{sid} is a player mod the data editor didn\'t make (its mod.json has no {SET_MARK} mark): the editor leaves it as it is')

    def table_file(self, sid, name):
        """a set's file for table NAME: tables/<name>.csv (override rows), the shop lists tables/shop_inventories.csv"""
        return os.path.join(self.set_dir(sid), 'tables', (SHOP_FILE if name == 'shop_lists' else name) + '.csv')

    def set_tables(self, sid):
        d = os.path.join(self.set_dir(sid), 'tables')
        return sorted('shop_lists' if f[:-4] == SHOP_FILE else f[:-4]
                      for f in os.listdir(d) if f.endswith('.csv')) if os.path.isdir(d) else []

    def set_rows(self, sid, name):
        """{sf3sync_id: {column: value}} of a set's override rows for NAME (only the filled cells); the shop lists:
        {'<scenario>/<list row>': {'items': Definitive ids}}"""
        p = self.table_file(sid, name)
        if not os.path.isfile(p): return {}
        _, rows = read_csv(p)
        if name == 'shop_lists':
            out = {}
            for r in rows:
                k = _si().shop_row(r.get('shop'))
                if r.get('scenario') in SHOP_TAGS and k is not None: out[f'{r["scenario"]}/{k}'] = {'items': (r.get('items') or '').strip()}
            return out
        return {r['sf3sync_id']: {c: v for c, v in r.items() if c not in ('sf3sync_id', 'note') and (v or '').strip()}
                for r in rows if r.get('sf3sync_id')}

    def current(self):
        try: sid = json.load(open(self.state_file, encoding='utf-8')).get('current')
        except (OSError, ValueError): sid = None
        return sid if sid and self.manifest(sid, quiet=True) else None

    @property
    def state_file(self): return os.path.join(app_paths.DATA_DIR, 'editor.json')

    def use(self, sid):
        if sid: self.manifest(sid)
        os.makedirs(app_paths.DATA_DIR, exist_ok=True)
        with open(self.state_file, 'w', encoding='utf-8') as f: json.dump({'current': sid}, f)

    def _write_manifest(self, sid, m):
        with open(os.path.join(self.set_dir(sid), 'mod.json'), 'w', encoding='utf-8', newline='\n') as f:
            json.dump(m, f, indent=2, ensure_ascii=False); f.write('\n')

    def _new_manifest(self, sid, name):
        now = time.strftime('%Y-%m-%d %H:%M')
        return {'format': 2, 'id': f'edits-{sid}', 'kind': 'mod', 'name': name, 'status': 'available',
                'author': '', 'version': '1', 'order': 60, 'category': ['Mods'],
                'summary': wording.t('msg.editset.summary'), 'description': [wording.t('msg.editset.description')],
                'changes': [], 'files': [], SET_MARK: {'format': SET_FORMAT, 'created': now, 'changed': now}}

    def free_slug(self, name):
        base = re.sub(r'[^a-z0-9]+', '-', (name or '').lower()).strip('-')[:40] or 'edits'
        sid, n = base, 2
        while os.path.exists(os.path.join(self.mods_dir, sid)):
            sid, n = f'{base}-{n}', n + 1
        return sid

    def new_set(self, name):
        name = (name or '').strip() or 'My edits'
        sid = self.free_slug(name)
        os.makedirs(os.path.join(self.set_dir(sid), 'tables'))
        self._write_manifest(sid, self._new_manifest(sid, name))
        return sid

    def refresh_manifest(self, sid):
        """files and changes from the set's tables (the Mods step shows them)"""
        m = self.manifest(sid)
        files, changes, shops = [], [], False
        for t in self.set_tables(sid):
            n = len(self.set_rows(sid, t))
            if not n: continue
            # (17 Dec 2026, the lead's review) the Mods step's words from wording.xlsx
            if t == 'shop_lists':
                files.append({'path': f'tables/{SHOP_FILE}.csv', 'category': 'tables', 'action': 'replaces',
                              'what': wording.t('msg.editset.file_shops_one' if n == 1 else 'msg.editset.file_shops', count=n)})
                changes.append(wording.t('msg.editset.change_shops_one' if n == 1 else 'msg.editset.change_shops', count=n))
                shops = True
                continue
            label = wording.t(f'editset.table.{t}') if wording.has(f'editset.table.{t}') else t      # (else the table's file name)
            files.append({'path': f'tables/{t}.csv', 'category': 'tables', 'action': 'changes',
                          'what': wording.t('msg.editset.file_table_one' if n == 1 else 'msg.editset.file_table', table=label, count=n)})
            changes.append(wording.t('msg.editset.change_table_one' if n == 1 else 'msg.editset.change_table', table=label, count=n))
        m['files'], m['changes'] = files, changes
        # the shop lists are laid out by the Extension Extended shop lists (tools/data/shop_inventory.py): it comes on with the set
        if shops: m['needs_extensions'] = [SHOP_EXTENSION]
        else: m.pop('needs_extensions', None)
        m.setdefault(SET_MARK, {})['changed'] = time.strftime('%Y-%m-%d %H:%M')
        self._write_manifest(sid, m)
        return m

    def set_action(self, b):
        a, sid = b.get('action'), b.get('id')
        with self.lock:
            if a == 'new':
                sid = self.new_set(b.get('name')); self.use(sid)
            elif a == 'use':
                self.use(sid)
            elif a == 'rename':
                m = self.manifest(sid); m['name'] = (b.get('name') or '').strip() or m['name']; self._write_manifest(sid, m)
            elif a == 'copy':
                m = self.manifest(sid)
                name = (b.get('name') or '').strip() or f'{m["name"]} (copy)'
                new = self.free_slug(name)
                shutil.copytree(self.set_dir(sid), self.set_dir(new))
                m2 = self.manifest(new); m2.update(name=name, id=f'edits-{new}'); self._write_manifest(new, m2)
                sid = new
            elif a == 'delete':
                self.manifest(sid)
                trash = os.path.join(app_paths.DATA_DIR, 'editor_deleted', f'{sid}-{time.strftime("%Y%m%d-%H%M%S")}')
                os.makedirs(os.path.dirname(trash), exist_ok=True)
                shutil.move(self.set_dir(sid), trash)
                if self.current() is None: self.use(None)
                return dict(deleted=sid, kept_in=trash, sets=self.sets(), current=self.current())
            elif a == 'export':
                return dict(file=self.export(sid))
            elif a == 'import':
                sid = self.import_(b.get('file'), b.get('name')); self.use(sid)
            else:
                raise ValueError(f'unknown action {a}')
        return dict(id=sid, sets=self.sets(), current=self.current())

    def export(self, sid):
        m = self.manifest(sid)
        tables = {}
        for t in self.set_tables(sid):
            with open(self.table_file(sid, t), encoding='utf-8') as f: tables[t] = f.read()
        return {'kind': EXPORT_KIND, 'format': SET_FORMAT, 'name': m.get('name'), 'exported': time.strftime('%Y-%m-%d %H:%M'),
                'tables': tables}

    def import_(self, f, name=None):
        if not isinstance(f, dict) or f.get('kind') != EXPORT_KIND: raise ValueError('not an edit set file')
        tables = f.get('tables') or {}
        known = {t for t, _, _ in TABS}
        bad = [t for t in tables if t not in known]
        if bad: raise ValueError(f'tables this editor does not know: {", ".join(bad)}')
        got = {}
        for t, text in tables.items():               # (every file checked before the set is made)
            head, rows = from_csv(text)
            if t == 'shop_lists':
                if any(c not in head for c in ('scenario', 'shop', 'items')): raise ValueError(f'{t}: no scenario / shop / items column')
            else:
                bad = _merge().override_problems(t, head)       # the builder's own check (catalog.table_changes_problems)
                if bad: raise ValueError(f'{t}: ' + '; '.join(bad[:4]))
            got[t] = (head, rows)
        sid = self.new_set(name or f.get('name'))
        for t, (head, rows) in got.items():
            with open(self.table_file(sid, t), 'w', encoding='utf-8', newline='') as fh:
                fh.write(to_csv(head, rows))
        self.refresh_manifest(sid)
        return sid

    # ---------------------------------------------------------------------------------------------- saving
    def check_cell(self, col, value, cols, defs, refs):
        """(value as written, problem or None, warning or None). COLS: the editor's column list by name; DEFS: the
        table's Col objects (tools/data), which format the value as the extractor writes it"""
        info = cols.get(col)
        b, _, d = col.partition('@')
        if info is None and d in TAGS and cols.get(b, {}).get('editable') and cols[b]['kind'] != 'text':
            info = dict(cols[b], name=col, disc=d)      # a scenario's own value no row had before (apply_overrides adds the column)
        if info is None or not info.get('editable'): return None, f'{col} is not a column you can change here', None
        if info['kind'] == 'text':
            return str(value).replace('\r', '').strip(), None, None
        s = str(value).strip()
        if info.get('disc') and s.lower() in ('same', ''): return None, None, None     # the scenario follows the value again
        if info.get('disc') and s.lower() == 'none': return 'none', None, None
        try: v = number(s)
        except ValueError: return None, f'{col}: {s!r} is not a number', None
        lo, hi = info.get('lo'), info.get('hi')
        if lo is not None and not lo <= v <= hi: return None, f'{col}: {v} is outside {lo}..{hi} (the field\'s size)', None
        warn = None
        if info.get('valid') and not info['valid'][0] <= v <= info['valid'][1]:
            warn = f'{col}: {v} is outside {info["valid"][0]}..{info["valid"][1]}, the values that make sense'
        ref = info.get('ref')
        if ref and v and ref in refs and v not in refs[ref]: return None, f'{col}: no {ref} row {s}', None
        return defs[col.split('@')[0]].fmt_value(v), None, warn

    def save(self, b):
        """b: {set, table, edits: {sf3sync_id: {column: value or null}}}; null takes the cell out (back to the table's)"""
        name, sid = b['table'], b.get('set') or self.current()
        if not sid: raise ValueError('no edit set: make one first')
        self.manifest(sid)                              # (only the editor's own sets: x-edit-set)
        if name not in BUILT: raise ValueError(f'{name}: not editable yet')
        if name == 'shop_lists': return self.save_shops(b, sid)
        cols = {c['name']: c for c in self.columns(name)}
        defs = _merge().cols_of(name)
        head, rows = self.merged(name)
        known = {r['sf3sync_id'] for r in rows}
        refs = {}
        for c in cols.values():
            if c.get('ref') and c['ref'] not in refs:
                try: refs[c['ref']] = {number(r['sf3sync_id']) for r in self.merged(c['ref'])[1]
                                       if re.fullmatch(r'0x[0-9A-Fa-f]+|\d+', r['sf3sync_id'] or '')}
                except ValueError: pass
        cur = self.set_rows(sid, name)
        by_id = {r['sf3sync_id']: r for r in rows}
        problems, warnings = [], []
        for rid, cells in (b.get('edits') or {}).items():
            if rid not in known: problems.append(f'{rid}: not a row of {name} (new rows are not built yet)'); continue
            row = cur.setdefault(rid, {})
            for col, value in cells.items():
                if value is None: row.pop(col, None); continue
                v, bad, warn = self.check_cell(col, value, cols, defs, refs)
                if bad: problems.append(f'{rid} {bad}'); continue
                if warn: warnings.append(f'{rid} {warn}')
                base = by_id[rid].get(col, '')
                if v is None or v == base or ('@' in col and v == 'same'): row.pop(col, None)
                else: row[col] = v
        cur = {k: v for k, v in cur.items() if v}
        m = _merge()
        ohead = m.override_header(name)
        extra = sorted({c for r in cur.values() for c in r if c not in ohead})
        ohead = ohead[:-1] + extra + ohead[-1:]
        out = [dict(sf3sync_id=k, **v) for k, v in sorted(cur.items(), key=lambda kv: m.id_key(kv[0]))]
        with self.lock:
            p = os.path.join(self.set_dir(sid), 'tables', name + '.csv')
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with open(p, 'w', encoding='utf-8', newline='') as f: f.write(to_csv(ohead, out))
            self.refresh_manifest(sid)
        return dict(edits=self.set_rows(sid, name), problems=problems, warnings=warnings, sets=self.sets())

    def state(self):
        tabs = [dict(table=t, label=l, group=g, rows=self.count(t), built=t in BUILT, later=LATER.get(t))
                for t, l, g in TABS]
        return dict(tabs=tabs, editors=[dict(label=l, page=p) for l, p in EDITORS], sets=self.sets(),
                    current=self.current(), data_dir=app_paths.DATA_DIR, merged=self.merged_dir, source=self.source)

    def who(self):
        """(17 Dec 2026) which builder data folder this editor server works for: the builder's launcher (tools/builder/
        launch.py) opens a running server only when it is its own"""
        return dict(data_dir=app_paths.DATA_DIR, given=self.given)


def icon_url(ref):
    """'S3/ITEM_CG.DAT:12' -> /api/data/icon/S3/ITEM_CG/12"""
    m = re.fullmatch(r'(S1|S2|S3|PD)/([A-Z0-9_]+)\.DAT:(\d+)', ref or '')
    return f'/api/data/icon/{m.group(1)}/{m.group(2)}/{m.group(3)}' if m else None


def routes_get(handler, p, q, data):
    had = _on_path()
    try: return _routes_get(handler, p, q, data)
    finally: _off_path(had)             # (a tools/data function may put tools/data on sys.path again: never left there)


def routes_post(handler, p, b, data):
    had = _on_path()
    try: return _routes_post(handler, p, b, data)
    finally: _off_path(had)


def _routes_get(handler, p, q, data):
    if p == '/api/data/state': handler.send(200, data.state()); return True
    if p == '/api/data/who': handler.send(200, data.who()); return True
    m = re.fullmatch(r'/api/data/table/([a-z_0-9]+)', p)
    if m:
        try: handler.send(200, data.table(m.group(1), (q.get('set') or [None])[0]))
        except ValueError as e: handler.send(400, dict(error=str(e)))
        return True
    m = re.fullmatch(r'/api/data/icon/(S1|S2|S3|PD)/([A-Z0-9_]+)/(\d+)', p)
    if m:
        handler.file(os.path.join(data.work or HERE, 'data', m.group(1), 'icons', 'icons', f'{m.group(2)}_{m.group(3)}.png')); return True
    m = re.fullmatch(r'/api/data/face/(FACE64[A-Z])/(\d+)', p)
    if m:
        handler.file(os.path.join(data.work or HERE, 'data', 'S3', 'portraits', 'face64', f'{m.group(1)}_{m.group(2)}.png')); return True
    return False


def _routes_post(handler, p, b, data):
    try:
        if p == '/api/data/save': handler.send(200, data.save(b)); return True
        if p == '/api/data/set': handler.send(200, data.set_action(b)); return True
    except (ValueError, OSError) as e:
        handler.send(400, dict(error=str(e))); return True
    return False
