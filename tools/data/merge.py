"""The merged table set: the four discs' extracted tables (Work/data/<disc>/) joined under the project's ids, with the
project's overrides (data/overrides/<table>.csv) applied and checked. Output: Work/data/merged/<table>.csv.

    python -I merge.py [--data DIR] [--overrides DIR] [--discs S1,S2,S3,PD]

How a thing that has an id on several discs becomes one row (docs/DATA_TABLES.md "Merged tables"):
  - its project id: S3's id (S3 is the engine and the base); a thing only another disc has keeps its own id where that
    id is free (the PD's spells 74-76, class 0x6B, item 0x12B), else it is appended after the highest id;
  - items follow the item registry (data/registry/items.json: S1 and S2 items appended from 0x12C);
  - spells, specials and classes match by English name (the same id first); characters keep their ids (S2's Julian
    31 -> 7; S2's unused 7 is left out); element rows and weapon-spell rows match by content;
  - columns S1_id, S2_id, S3_id, PD_id give each disc's own id (several, space-separated, when a disc has more);
  - values: the first disc in the order S3, PD, S2, S1 that has the thing; where another disc's value differs, a
    column '<column>@<disc>' holds it (after translating its ids to project ids);
  - every reference (items, spells, specials, classes, characters, element rows, weapon-spell rows) is translated to
    project ids before comparing and writing.
Monsters become enemy types (monster_types): one row per distinct type (name + every stat, references translated),
with its id on each disc; a type no earlier disc has gets the next id, and based_on names an earlier type of the same
name it varies.

Overrides: a row whose key exists changes the filled cells; a row with a new key adds an entry: its based_on row (if
given) first, then the filled cells; every stored column must then have a value. Ids are checked against the
project's ranges (items to 0x1FF, characters to 126 without 60, classes to 0xFF, specials to 0x1FF, ...) and every
reference must name an entry of the merged table it refers to."""
import os, sys, argparse, collections
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from common import read_csv, write_csv, number, WORK_DATA, OVERRIDES, TAGS, REPO
import json

ORDER = ('S3', 'PD', 'S2', 'S1')
# the project's id ranges (STRUCTURE.md 3a; REGISTRY.md): what an id may be in the merged tables and overrides
PROJECT_MAX = dict(items=0x1FF, characters=126, classes=0xFF, specials=0x1FF, spells=0xFF, monster_types=0xFFFF,
                   element_bonus=0xFF, weapon_spells=0xFF, support_bonuses=0xFF)
RESERVED = dict(characters={60})          # 60: the leader alias and turn-end mark (registry plan A); 127 scratch
PLACEHOLDERS = {'', '?', '??', '???', '????', '?????', 'not set', 'remove', 'reserve'}
# the port's character maps (tools/port/port_scenes.py SOURCES charmap, tools/port/charmap.py): S2's Julian is 0x1F and
# its Gracia 0x28, S3's 7 and 0x1F; S1 keeps S3's ids
CANON = dict(characters={'S2': {0x1F: 7, 0x28: 0x1F}})
SKIP = {}
# per-disc art references that differ by disc: kept as '<column>@<disc>' like values
INFO_DIFF = dict(weapon_types=('name',), characters=('battle_sprite', 'field_sprite', 'walk_sprite', 'dialogue_faces', 'combat_model_row'),
                 monster_types=('sprite_index', 'model'))
BASED_ON = ('items', 'spells', 'specials', 'classes', 'characters', 'character_classes', 'monster_types',
            'weapon_spells', 'element_bonus')
PROJECT_TEXT = ('name', 'description')     # info columns an override may set (the project's own text)


def tables():
    import extract
    return extract.BY_NAME


def cols_of(name):
    """{column: Col} of a per-disc table (S3's list; every disc uses the same names)"""
    t = tables()['monsters' if name == 'monster_types' else name]
    return {c.name: c for c in t.columns('S3')}


def is_ph(name): return (name or '').strip().lower() in PLACEHOLDERS


SAME, NONE = 'same', 'none'
ZERO_NONE = r'(learn\d+_(level|spell_level)|spell\d_level|weapon_spell_level|use_level|mod\d_(kind|value)|eff\d(_power)?|'             r'weapon_type\d|accessory_type\d|skill\d_(type|points)|support\d|slot\d_special\d|special\d+|item\d|'             r'creature_\w+)$'


def zero_is_none(table, c):
    """a column where 0 means 'no entry' (an empty learn slot, no special, no item ...)"""
    import re
    col = cols_of(table).get(c)
    return bool(col and col.ref in ('items', 'spells', 'specials', 'weapon_spells') or re.match(ZERO_NONE, c))


def fill_disc_columns(table, rows, discs_of, diffcols, eq=None):
    """every '<column>@<disc>' cell of every row: 'same' (the disc's value is the canonical one, or equal by eq(column,
    value, canonical): the art tables compare their assets by content), 'none' (the disc has no such entry: not that
    thing at all, or 0 / blank where 0 means none), else the disc's value. A column exists only where that disc differs
    in at least one row."""
    for row, per in zip(rows, discs_of):
        for c, t in diffcols:
            o = per.get(t)
            if o is None: row[f'{c}@{t}'] = NONE; continue
            v = o.get(c, '')
            if v == row.get(c, '') or eq and eq(c, v, row.get(c, '')): row[f'{c}@{t}'] = SAME
            elif v == '' or zero_is_none(table, c) and v.strip().lower() in ('0', '0x00', '0x0000', '0x000'):
                row[f'{c}@{t}'] = NONE
            else: row[f'{c}@{t}'] = v


def norm_name(name):
    """a name for matching: case, spaces and the item-spell star ignored (S2 'Heal' = S1/S3 '*Heal')"""
    return ' '.join((name or '').replace('*', ' ').lower().split())


class Merge:
    def __init__(self, data, tags):
        self.data, self.tags = data, [t for t in ORDER if t in tags]
        self.raw = {}                   # (tag, table) -> rows
        self.idmap = collections.defaultdict(lambda: collections.defaultdict(dict))   # table -> tag -> {disc id: pid}
        self.out = {}                   # table -> (header, rows)
        self.notes = []
        self.name_slots = []            # (disc, slot, name) of character slots that are no character
        self.same = {}                  # table -> eq(column, a, b): values equal although their text differs (art assets)
        import s1_identity
        self.s1 = s1_identity.load()    # {table: {S1 id: project id}}: S1's records by id, not by name (SF3PC request 42)
        import s2_identity
        self.s2 = s2_identity.load()    # the same for S2's spells, specials and classes (O179)

    def rows(self, tag, name):
        if (tag, name) not in self.raw:
            p = os.path.join(self.data, tag, name + '.csv')
            self.raw[tag, name] = read_csv(p)[1] if os.path.exists(p) else None
        return self.raw[tag, name]

    # ------------------------------------------------------------------------------------- id maps
    def map_by_name(self, name, idcol='id'):
        """same id and (the same name, a near name or the same stored values) -> the same project id; else the same
        (or a near) name at another id; else the disc's own id if free; else appended. Characters: the same id only
        when the names agree (an earlier disc's other names at those ids are speakers, not characters), unless the
        disc has a start or class row for it"""
        import difflib
        owner, name_of, vals_of, dropped, appended, speakers = {}, {}, {}, [], [], []
        stored = [c for c, col in cols_of(name).items() if col.stored and c != idcol]
        for tag in self.tags:
            rows = self.rows(tag, name) or []
            for i, p in CANON.get(name, {}).get(tag, {}).items():
                self.idmap[name][tag][i] = p; owner.setdefault(p, {})[tag] = i
            if tag == 'S1':             # by id, whatever the disc's names (the original US disc's differ from the translation's)
                for i, p in self.s1.get(name, {}).items():
                    if i not in self.idmap[name][tag]: self.idmap[name][tag][i] = p; owner.setdefault(p, {})[tag] = i
            if tag == 'S2':             # likewise: the original Japanese disc's names differ from the translation's
                for i, p in self.s2.get(name, {}).items():
                    if i not in self.idmap[name][tag]: self.idmap[name][tag][i] = p; owner.setdefault(p, {})[tag] = i
            for r in rows:
                i = number(r[idcol])
                if i in self.idmap[name][tag] or i in SKIP.get(name, {}).get(tag, ()): continue
                nm = (r.get('name') or '').strip()
                key = norm_name(nm)
                vals = tuple(r.get(c, '') for c in stored)
                free = lambda q: tag not in owner.get(q, {})
                near = lambda q: difflib.SequenceMatcher(None, norm_name(name_of[q]), key).ratio() >= 0.85
                if name == 'weapon_types':
                    p = i               # type ids are the engine's (type / 10 decides the kind): the same on every disc
                elif name == 'characters':
                    # identity, not slot: S3's slots are the project's ids; another disc's slot is the character of
                    # the same name (the port's map first), else a name slot
                    same = [q for q in name_of if free(q) and norm_name(name_of[q]) == key] if tag != 'S3' else []
                    if tag == 'S3': p = i
                    elif i in name_of and free(i) and norm_name(name_of[i]) == key: p = i
                    elif same: p = min(same)
                    elif i not in name_of and not is_ph(nm): p = i
                    else:
                        self.name_slots.append((tag, i, nm)); speakers.append(f'{tag} {i:#x} {nm}'); continue
                elif i in name_of and free(i) and (norm_name(name_of[i]) == key or near(i) or
                                                   stored and vals_of.get(i) == vals and not is_ph(nm)):
                    p = i
                elif not is_ph(nm) and [q for q in name_of if free(q) and norm_name(name_of[q]) == key]:
                    p = min(q for q in name_of if free(q) and norm_name(name_of[q]) == key)
                elif i not in name_of: p = i
                elif is_ph(nm): dropped.append(f'{tag} {i:#x}'); continue
                else:
                    p = max(name_of) + 1; appended.append(f'{tag} {i:#x} {nm} -> {p:#x}')
                self.idmap[name][tag][i] = p
                owner.setdefault(p, {})[tag] = i
                name_of.setdefault(p, nm); vals_of.setdefault(p, vals)
        if appended: self.notes.append(f'{name}: appended (another thing at a taken id: no S3 entry of that name, values '
                                       'differ): ' + '; '.join(appended))
        if dropped: self.notes.append(f'{name}: unused slots left out (placeholder name, id taken): ' + ', '.join(dropped))
        if speakers: self.notes.append(f'{name}: name slots, not characters (no character of that name; '
                                       'in name_slots): ' + ', '.join(speakers))

    def name_slots_table(self):
        """the character slots that are no character: story speakers and names the text borrows, per disc"""
        rows = collections.OrderedDict()
        for tag, i, nm in self.name_slots:
            r = rows.setdefault(norm_name(nm) or f'{tag}{i}', dict(name=nm, kind=''))
            r[f'{tag}_id'] = (r.get(f'{tag}_id', '') + f' 0x{i:02X}').strip()
            src = next((x for x in self.rows(tag, 'characters') or [] if number(x['id']) == i), {})
            if src.get('classes') or src.get('start_order'): r['kind'] = 'a record with class rows nothing uses (the second Julian of S2)'
        for r in rows.values():
            r['kind'] = r['kind'] or 'name only: no start or class row (a story speaker or a name the text uses)'
        head = ['name', 'kind'] + [f'{t}_id' for t in TAGS]
        return head, sorted(rows.values(), key=lambda r: r['name'].lower())

    def map_by_content(self, name, idcol, cols):
        """rows the same by content (after translation) share a project id: the same id first"""
        content, owner = {}, {}
        for tag in self.tags:
            for r in self.rows(tag, name) or []:
                i = number(r[idcol])
                sig = tuple(self.xlate(name, tag, c, r.get(c, '')) for c in cols)
                if content.get(i) == sig and tag not in owner[i]: p = i
                else:
                    same = [q for q, s in content.items() if s == sig and tag not in owner[q]]
                    p = min(same) if same else (i if i not in content else max(content) + 1)
                self.idmap[name][tag][i] = p
                content.setdefault(p, sig); owner.setdefault(p, set()).add(tag)

    def map_items(self):
        reg = json.load(open(os.path.join(REPO, 'data', 'registry', 'items.json'), encoding='utf-8'))
        own = {(it['from'], int(it['record'], 16)): int(it['id'], 16) for it in reg['items']}
        stored = [c for c, col in cols_of('items').items() if col.stored and c not in ('id', 'icon_offset')]
        s3 = {number(r['id']): r for r in self.rows('S3', 'items')}
        empty = lambda r: all(number(r[c]) == 0 for c in stored)
        sig = lambda r: tuple(r[c] for c in stored)
        problems = []
        for tag in self.tags:
            for r in self.rows(tag, 'items'):
                i = number(r['id'])
                if tag == 'S3': self.idmap['items'][tag][i] = i; continue
                if tag == 'S1' and i in self.s1.get('items', {}): self.idmap['items'][tag][i] = self.s1['items'][i]; continue
                if (tag, i) in own: self.idmap['items'][tag][i] = own[tag, i]; continue
                if empty(r) and i: continue
                if i in s3 and not empty(s3[i]) and s3[i]['name'] == r['name'] or i == 0:
                    self.idmap['items'][tag][i] = i; continue
                moved = [j for j, x in s3.items() if x['name'] == r['name'] and sig(x) == sig(r)]
                if moved: self.idmap['items'][tag][i] = moved[0]; continue
                problems.append(f'{tag} {i:#05x} {r["name"]!r}')
        if problems: self.notes.append('items: records of their own the registry does not list: ' + ', '.join(problems))

    def build_maps(self):
        self.map_items()
        for n in ('spells', 'specials', 'classes', 'characters', 'weapon_types'):
            self.map_by_name(n)
        self.map_by_content('weapon_spells', 'row', ['spell'] + [f'level_skill{k}' for k in range(4)])
        from common import ELEMENTS
        self.map_by_content('element_bonus', 'row', list(ELEMENTS))

    # ------------------------------------------------------------------------------------- translation
    def xlate(self, table, tag, col, v):
        """a disc's value as the project's: references through the id maps"""
        if v is None or v == '': return v
        c = cols_of(table).get(col)
        ref = c.ref if c else None
        if table == 'items' and col.startswith('mod') and col.endswith('_value'):
            return v                      # by kind: done in xlate_row
        if not ref or ref in ('support_bonuses', 'monsters'): return v
        x = number(v)
        if ref == 'items':
            low, hi = x & 0x1FF, x & ~0x1FF
            if low == 0: return v
            p = self.idmap['items'][tag].get(low)
            if p is None: self.notes.append(f'{table}.{col}: {tag} item {low:#x} has no project id'); return v
            w = 4 if c.width == 4 else 3
            return f'0x{(p | hi):0{w}X}'
        if ref in ('spells', 'specials') and x == 0 or ref == 'specials' and x > 0xFF and table == 'special_effects': return v
        m = self.idmap[ref].get(tag)
        if m is None or x not in m:
            if ref == 'characters' and x == 0xFF: return v
            if any(x in mm.values() for mm in self.idmap[ref].values()):
                self.notes.append(f'{table}.{col}: {tag} names {ref} {x:#x}, which it has no entry for: the project id '
                                  f'{x:#x} (from another disc) is taken')
                return v
            self.notes.append(f'{table}.{col}: {tag} {ref} {x:#x} has no project id'); return v
        p = m[x]
        return f'0x{p:0{max(2, len(v) - 2)}X}' if v.lower().startswith('0x') else str(p)

    def pid(self, ref, tag, v):
        """a disc's id as the project's id text, or None when it has none"""
        p = self.idmap[ref][tag].get(number(v))
        return None if p is None else f'0x{p:02X}'

    def xlate_row(self, table, tag, r):
        out = {k: self.xlate(table, tag, k, v) for k, v in r.items()}
        if table == 'items':
            for k in range(1, 5):
                kind = number(r.get(f'mod{k}_kind') or '0')
                v = r.get(f'mod{k}_value', '')
                if kind == 17 and v not in ('', '0'):
                    out[f'mod{k}_value'] = str(self.idmap['weapon_spells'][tag].get(number(v), number(v)))
                elif kind == 18 and v not in ('', '0'):
                    out[f'mod{k}_value'] = str(self.idmap['specials'][tag].get(number(v) & 0xFF, number(v)))
        return out

    # ------------------------------------------------------------------------------------- merging
    def merge_entities(self, name, key, keyfn, idcols=None, order_key=None, info_diff=()):
        """rows of every disc under project keys: canonical values from the first disc in ORDER, '<col>@<disc>' where
        another disc differs; idcols: name of the per-disc id columns (S1_<idcols> ...)"""
        cols = cols_of(name)
        stored = [c for c, col in cols.items() if col.stored and c not in key]
        groups, skipped = collections.OrderedDict(), collections.Counter()
        for tag in self.tags:
            for r in self.rows(tag, name) or []:
                k = keyfn(tag, r)
                if k is None or None in k: skipped[tag] += 1; continue
                groups.setdefault(k, {}).setdefault(tag, []).append(r)
        if skipped:
            self.notes.append(f'{name}: disc rows with no project row (empty records, unused slots, speakers, the unused S2 7): '
                              + ', '.join(f'{t} {n}' for t, n in skipped.items()))
        diffcols = set()
        eq = self.same.get(name)
        out, discs_of = [], []
        for k, by in groups.items():
            canon_tag = next(t for t in ORDER if t in by)
            canon = self.xlate_row(name, canon_tag, by[canon_tag][0])
            row = dict(canon)
            for kc, kv in zip(key, k): row[kc] = kv
            for t in TAGS:              # each disc's own key, raw (never translated)
                if t in by:
                    row[f'{t}_id'] = ' '.join('/'.join(x[c] for c in ((idcols,) if idcols else key)) for x in by[t])
            per = {t: self.xlate_row(name, t, rs[0]) for t, rs in by.items()}
            for t, o in per.items():
                if t == canon_tag: continue
                for c in stored + list(info_diff):
                    v = o.get(c, '')
                    if v not in ('', canon.get(c, '')) and not (eq and eq(c, v, canon.get(c, ''))): diffcols.add((c, t))
            out.append(row); discs_of.append(per)
        fill_disc_columns(name, out, discs_of, diffcols, eq)
        if order_key: out.sort(key=order_key)
        allcols = list(key) + [f'{t}_id' for t in TAGS] + \
            (['based_on'] if name in BASED_ON else []) + [c for c in cols if c not in key]
        tagpos = {t: i for i, t in enumerate(TAGS)}
        colpos = {c: i for i, c in enumerate(cols)}
        allcols += [f'{c}@{t}' for c, t in sorted(diffcols, key=lambda ct: (colpos.get(ct[0], 999), tagpos[ct[1]]))]
        return allcols, out

    def by_id(self, name, idcol='id', width=2):
        def keyfn(tag, r):
            p = self.idmap[name][tag].get(number(r[idcol]))
            return None if p is None else (f'0x{p:0{width}X}' if r[idcol].lower().startswith('0x') else str(p),)
        return self.merge_entities(name, (idcol,), keyfn, idcols=idcol, order_key=lambda r: number(r[idcol]),
                                   info_diff=INFO_DIFF.get(name, ()))

    def plain(self, name, key):
        """tables keyed by their own small key (rules, levels): S3's values and '@' columns"""
        return self.merge_entities(name, key, lambda tag, r: tuple(r[k] for k in key),
                                   order_key=lambda r: tuple(number(r[k]) if r[k][:1].isdigit() or r[k][:1] == '-' else 0 for k in key)
                                   if all(r[k] for k in key) else ())

    def monster_types(self):
        """one row per distinct enemy type: name and every stored value (references translated) the same"""
        cols = cols_of('monsters')
        stats = [c for c, col in cols.items() if col.stored and c != 'id' and not c.startswith('creature_')]
        types, sig_of, firstname = {}, {}, {}
        rows_by_type = collections.OrderedDict()
        merges = collections.Counter()
        for tag in self.tags:
            for r in self.rows(tag, 'monsters') or []:
                x = self.xlate_row('monsters', tag, r)
                sig = (r['name'].strip().lower(),) + tuple(x[c] for c in stats)
                i = number(r['id'])
                if tag == 'S3': p = i
                elif tag == 'S1' and i in self.s1.get('monsters', {}):
                    p = self.s1['monsters'][i]; merges[tag] += sig_of.get(sig) == p
                elif sig in sig_of: p = sig_of[sig]; merges[tag] += 1
                else: p = max(list(types) + [len(self.rows('S3', 'monsters') or [])]) + 1 if types else 0
                if tag == 'S3' or sig not in sig_of:
                    sig_of.setdefault(sig, p)
                    types.setdefault(p, sig)
                self.idmap['monsters'][tag][i] = p
                rows_by_type.setdefault(p, {}).setdefault(tag, []).append(x)
                firstname.setdefault(r['name'].strip().lower(), p)
        out, diffcols, discs_of = [], set(), []
        extra = [c for c in cols if c.startswith('creature_')] + list(INFO_DIFF['monster_types'])
        for p in sorted(rows_by_type):
            by = rows_by_type[p]
            ct = next(t for t in ORDER if t in by)
            row = {k: v for k, v in by[ct][0].items() if k != 'id'}
            row['sf3sync_id'] = f'0x{p:03X}'
            base = firstname.get(row['name'].strip().lower())
            row['based_on'] = f'0x{base:03X}' if base is not None and base != p else ''
            for t in TAGS:
                if t in by: row[f'{t}_id'] = ' '.join(x['id'] for x in by[t])
            for t, xs in by.items():
                if t == ct: continue
                for c in extra:
                    if xs[0].get(c, '') not in ('', row.get(c, '')): diffcols.add((c, t))
            out.append(row); discs_of.append({t: xs[0] for t, xs in by.items()})
        fill_disc_columns('monster_types', out, discs_of, diffcols)
        head = ['sf3sync_id', 'name'] + [f'{t}_id' for t in TAGS] + ['based_on'] + [c for c in cols if c not in ('id', 'name')]
        head += [f'{c}@{t}' for c, t in sorted(diffcols, key=lambda ct: (extra.index(ct[0]), TAGS.index(ct[1])))]
        n = {t: len(self.rows(t, 'monsters') or []) for t in self.tags}
        self.notes.append('monster_types: ' + ', '.join(f'{t} {n[t]} records' for t in self.tags) + f'; {len(out)} types; '
                          + ', '.join(f'{merges[t]} {t} records are an earlier disc\'s type' for t in self.tags if t != 'S3')
                          + f'; {sum(1 for r in out if r["based_on"])} types vary an earlier type of the same name (based_on)')
        return head, out

    def run(self):
        self.build_maps()
        o = self.out
        o['items'] = self.by_id('items', width=3)
        o['spells'] = self.by_id('spells')
        o['weapon_spells'] = self.by_id('weapon_spells', 'row')
        o['specials'] = self.by_id('specials')
        o['classes'] = self.by_id('classes')
        o['weapon_types'] = self.by_id('weapon_types')
        o['characters'] = self.by_id('characters')
        o['name_slots'] = self.name_slots_table()
        o['element_bonus'] = self.by_id('element_bonus', 'row')
        o['monster_types'] = self.monster_types()
        ch = lambda tag, v: self.pid('characters', tag, v)
        cl = lambda tag, v: self.pid('classes', tag, v)
        cc_key = lambda tag, r: (ch(tag, r['character']), cl(tag, r['class']))
        h, rows = self.merge_entities('character_classes', ('character', 'class'), cc_key,
                                      order_key=lambda r: (number(r['character']), number(r['class'])))
        o['character_classes'] = (h, rows)
        o['promotions'] = self.merge_entities('promotions', ('character', 'from_class'),
                                              lambda tag, r: (ch(tag, r['character']), cl(tag, r['from_class'])),
                                              order_key=lambda r: (number(r['character']), number(r['from_class'])))
        def pair(tag, r):
            a, b = ch(tag, r['a']), ch(tag, r['b'])
            if a is None or b is None: return None
            a, b = sorted((number(a), number(b)))
            return f'0x{a:02X}', f'0x{b:02X}'
        o['friendship_pairs'] = self.merge_entities('friendship_pairs', ('a', 'b'), pair,
                                                    order_key=lambda r: (number(r['b']), number(r['a'])))
        def eff(tag, r):
            k = number(r['key'])
            if k < 0x100: k = self.idmap['specials'][tag].get(k, k)
            return (f'0x{k:03X}',)
        o['special_effects'] = self.merge_entities('special_effects', ('key',), eff)
        for n, k in (('special_chance', ('eligible',)), ('effect_types', ('type',)), ('support_bonuses', ('type',)),
                     ('friendship_levels', ('level',)), ('weapon_ranks', ('rank',)), ('hero_list', ('position',))):
            o[n] = self.plain(n, k)
        import art                      # the art mappings (portraits, sprites, icons, models: tools/data/art.py)
        NATURAL.update(art.NATURAL)
        o.update(art.merged(self))
        import scenery
        o.update(scenery.merged(self))
        import scenefiles, battles, shops, battlerules, sceneobjects, bookcase, music, voices   # stacked (§9c-§9g)
        for mod in (scenefiles, battles, shops, battlerules, sceneobjects, bookcase, music, voices):
            o.update(mod.merged(self))
        for n in list(o): o[n] = project_ids(n, *o[n])
        return self


# ----------------------------------------------------------------------------------------------- overrides
# each table's natural key: an id column the project id replaces (RENAMED), or the columns sf3sync_id is made of
RENAMED = dict(items='id', spells='id', weapon_spells='row', specials='id', classes='id', characters='id',
               element_bonus='row', weapon_types='id')
NATURAL = dict(character_classes=('character', 'class'), promotions=('character', 'from_class'),
               friendship_pairs=('a', 'b'), special_effects=('key',), special_chance=('eligible',),
               effect_types=('type',), support_bonuses=('type',), friendship_levels=('level',), weapon_ranks=('rank',),
               hero_list=('position',), name_slots=('name',))


def key_of(name):
    """every merged table is keyed by its project id"""
    return ('sf3sync_id',)


def project_ids(name, head, rows):
    """the project id column first: the id column renamed (items' id, rows' row; enemy types have it already), or
    the natural key joined with '/' (character_classes '0x00/0x20')"""
    if name in RENAMED:
        old = RENAMED[name]
        for r in rows: r['sf3sync_id'] = r.pop(old)
        head = ['sf3sync_id'] + [c for c in head if c != old]
    elif name in NATURAL:
        for r in rows: r['sf3sync_id'] = '/'.join(r[c] for c in NATURAL[name])
        head = ['sf3sync_id'] + [c for c in head if c != 'sf3sync_id']
    return head, rows


def id_key(v):
    """an sf3sync_id for comparing: each '/'-part as a number where it is one (0x7 = 0x07 = 7)"""
    return tuple(norm(p) for p in str(v or '').split('/'))


def norm(v):
    """a key cell as a number, so 0x7 and 0x07 and 7 are one key"""
    try: return number(v)
    except (ValueError, TypeError): return (v or '').strip()


def override_header(name):
    """the override file's columns: the key, based_on, the stored columns, the project's text, a note"""
    cols = cols_of(name)
    key = key_of(name)
    stored = [c for c, col in cols.items() if col.stored and c not in key and c != RENAMED.get(name, 'id')]
    if name == 'monster_types': stored += ['sprite_index', 'model']
    text = [c for c in PROJECT_TEXT if c in cols]
    anchor = [f'{t}_{IDCOL.get(name, "id")}' for t in TAGS] if name in ANCHORED else []
    return list(key) + anchor + (['based_on'] if name in BASED_ON else []) + text + stored + ['note']


# tables whose rows carry per-disc id columns: an override row may give them to name a disc's entry even when its
# project id has moved (enemy types are numbered by the merge)
IDCOL = dict(weapon_spells='row', element_bonus='row')
ANCHORED = ('monster_types',)


def anchor_cols(name):
    return [f'{t}_{IDCOL.get(name, "id")}' for t in TAGS] if name in ANCHORED else []


def override_problems(name, head):
    """(16 Dec 2026, the data editor's edit sets: a player's mod file with the action "changes") the problems of an override
    file's columns HEAD for table NAME, by apply_overrides' own rules: a merged table, an sf3sync_id column, only the table's
    columns (a disc's own value as column@S1/S2/S3/PD), none derived (info) but the project's text. [] when it can be applied"""
    if name not in MERGED_TABLES: return [f'{name} is not one of the merged tables']
    cols = cols_of(name)
    out = [] if 'sf3sync_id' in head else ['no sf3sync_id column']
    skip = key_of(name) + ('note', 'based_on') + tuple(anchor_cols(name))
    extra = ('sprite_index', 'model') if name == 'monster_types' else ()
    for c in head:
        if c in skip or c in extra: continue
        b, at, d = c.partition('@')
        if b not in cols or (at and d not in TAGS): out.append(f'{c} is not a column of {name}')
        elif b == RENAMED.get(name, 'id'): out.append(f'{c} is the disc\'s own id (not in override_header): it cannot be changed')
        elif not cols[b].stored and b not in PROJECT_TEXT: out.append(f'{c} is derived from other columns (info): it cannot be changed')
    return out


def apply_sets(m, sets, touched=None):
    """(16 Dec 2026) the edit sets' override files after data/overrides: SETS [(name, tables folder)] in the Mods step's load
    order, each applied as data/overrides is (apply_overrides); a cell a later set changes again takes the later value, and a
    note says whose it replaced. TOUCHED: {(table, key, column): source} of the cells set before (data/overrides')"""
    touched = {} if touched is None else touched
    notes = []
    for name, d in sets:
        notes += [f'{name}: {n}' for n in apply_overrides(m, d, name, touched)]
    return notes


def apply_overrides(m, odir, source='data/overrides', touched=None):
    """the override files in ODIR applied to the merged tables M -> notes. TOUCHED (16 Dec 2026, apply_sets): a dict of the
    cells changed so far by source; a cell SOURCE changes again is noted ("... replaces <earlier>'s value")"""
    notes = []
    for name, (head, rows) in m.out.items():
        if name == 'name_slots': continue
        p = os.path.join(odir, name + '.csv')
        if not os.path.exists(p): continue
        ohead, orows = read_csv(p)
        if not orows: continue
        key = key_of(name)
        cols = cols_of(name)
        idx = {id_key(r['sf3sync_id']): r for r in rows}
        anc = anchor_cols(name)
        by_anchor = collections.defaultdict(list)       # (column, one disc id) -> rows
        for r in rows:
            for c in anc:
                for v in (r.get(c) or '').split(): by_anchor[c, norm(v)].append(r)
        added = changed = 0
        for o in orows:
            k = id_key(o.get('sf3sync_id'))
            a = [(c, norm(v)) for c in anc for v in (o.get(c) or '').split()]
            if a:
                hits = [r for r in by_anchor.get(a[0], []) if all(r in by_anchor.get(x, []) for x in a[1:])]
                if len(hits) != 1:
                    notes.append(f'{name} override {k}: {len(hits)} merged rows have the disc ids {a}: not applied'); continue
                hit = hits[0]
                if id_key(hit['sf3sync_id']) != k:
                    notes.append(f'{name} override {k}: its disc ids name {hit["sf3sync_id"]} now: applied there')
                    k = id_key(hit['sf3sync_id'])
            fill = {c: v.strip() for c, v in o.items()
                    if c not in key + ('note', 'based_on') + tuple(anc) and (v or '').strip()}
            bad = [c for c in fill if c.split('@')[0] not in cols and c not in ('sprite_index', 'model')]
            if bad: notes.append(f'{name} override {k}: unknown columns {bad}'); continue
            infos = [c for c in fill if c in cols and not cols[c].stored and c not in PROJECT_TEXT
                     and not (name == 'monster_types' and c in ('sprite_index', 'model'))]
            for c in infos:
                notes.append(f'{name} override {k}: {c} is derived (info), ignored'); fill.pop(c)
            if touched is not None:
                for c in fill:
                    was = touched.get((name, k, c))
                    if was and was != source: notes.append(f'{name} {o["sf3sync_id"].strip()} {c}: replaces the value of {was}')
                    touched[name, k, c] = source
            if k in idx:
                idx[k].update(fill); changed += 1
                if o.get('based_on'): notes.append(f'{name} override {k}: based_on ignored (the entry exists)')
                continue
            new = {}
            if o.get('based_on'):
                bk = id_key(o['based_on'])
                if bk not in idx: notes.append(f'{name} override {k}: based_on {o["based_on"]} is no entry'); continue
                new.update({c: v for c, v in idx[bk].items() if '@' not in c and not c.endswith('_id')})
                new['based_on'] = o['based_on']
            new['sf3sync_id'] = o['sf3sync_id'].strip()
            for c, v in zip(NATURAL.get(name, ()), new['sf3sync_id'].split('/')):
                new.setdefault(c, v) if new.get(c) else new.__setitem__(c, v)
            new.update(fill)
            # required: the stored columns every merged row has (a promoted class has no promotes_to, a character
            # without a start row no start columns)
            missing = [c for c, col in cols.items() if col.stored and c not in RENAMED.values() and not new.get(c)
                       and all(r.get(c) for r in rows)]
            if missing:
                notes.append(f'{name} override {k}: a new entry needs every stored column (or based_on); missing '
                             f'{missing[:6]}{" ..." if len(missing) > 6 else ""}'); continue
            rows.append(new); idx[k] = new; added += 1
            for c in new:
                if c not in head: head.append(c)
        for c in ohead:
            if '@' in c and c not in head: head.append(c)
        notes.append(f'{name}: overrides changed {changed}, added {added}')
    return notes


def validate(m):
    """ids in the project's ranges; references name entries of the merged tables; values within their columns' sizes"""
    problems = []
    exists = {}
    for name, (head, rows) in m.out.items():
        key = key_of(name)
        if len(key) == 1: exists[name] = {norm(r[key[0]]) for r in rows}
    exists['monsters'] = exists.get('monster_types', set())
    for name, (head, rows) in m.out.items():
        if name == 'name_slots': continue
        cols = cols_of(name)
        key = key_of(name)
        if len(key) == 1 and name in PROJECT_MAX:
            for r in rows:
                v = norm(r[key[0]])
                if isinstance(v, int) and not (0 <= v <= PROJECT_MAX[name]) or v in RESERVED.get(name, ()):
                    problems.append(f'{name} {r[key[0]]}: id outside 0..{PROJECT_MAX[name]:#x} or reserved')
        for c in head:
            base = c.split('@')[0]
            col = cols.get(base)
            if col is None or not col.stored or col.fmt in ('raw', 'text') or getattr(col, 'fixed', False) or base in key and len(key) == 1: continue
            for r in rows:
                v = (r.get(c) or '').strip()
                if v in ('', SAME, NONE): continue
                try: x = number(v)
                except ValueError: problems.append(f'{name} {r.get(key[0])} {c}: {v!r} is not a number'); continue
                if name == 'items' and base.startswith('mod') and base.endswith('_value'):
                    kc = base.replace('_value', '_kind') + (c[len(base):] if '@' in c else '')
                    kv = r.get(kc) or SAME
                    kind = 0 if kv == NONE else number(r.get(base.replace('_value', '_kind')) or '0') if kv == SAME else number(kv)
                    ref = {17: 'weapon_spells', 18: 'specials'}.get(kind)
                    if ref and x not in exists[ref]: problems.append(f'items {r["sf3sync_id"]} {c}: {ref} {x:#x} is no entry')
                    elif not ref and not -128 <= x <= 127: problems.append(f'items {r["sf3sync_id"]} {c}: {x} outside -128..127')
                    continue
                if name == 'special_effects' and base == 'key' and x > 0xFF and x not in exists['specials']:
                    continue                # a key that is no special (0x103): the engine's own use of the list
                if col.ref and col.ref in exists:
                    low = x & 0x1FF if col.ref == 'items' else x
                    if low and low not in exists[col.ref] and not (col.ref == 'characters' and low == 0xFF):
                        problems.append(f'{name} {r.get(key[0])} {c}: {col.ref} {low:#x} is no entry')
                    elif col.ref in PROJECT_MAX and low > PROJECT_MAX[col.ref]:
                        problems.append(f'{name} {r.get(key[0])} {c}: {low:#x} past the project\'s {col.ref} range')
                elif not col.ref and col.lo is not None and not col.lo <= x <= col.hi:
                    problems.append(f'{name} {r.get(key[0])} {c}: {x} outside {col.lo}..{col.hi}')
    return problems


def build(data=WORK_DATA, tags=TAGS, odir=OVERRIDES):
    m = Merge(data, tags).run()
    report = ['Merged tables (project ids; per-disc id columns; values S3 > PD > S2 > S1, "@disc" where a disc differs)']
    onotes = apply_overrides(m, odir)
    problems = validate(m)
    out = os.path.join(data, 'merged')
    for name, (head, rows) in m.out.items():
        write_csv(os.path.join(out, name + '.csv'), head, rows)
        nd = sum(1 for c in head if '@' in c)
        report.append(f'  {name:18} {len(rows):5} rows, {len(head):4} columns ({nd} per-disc value columns)')
    report += ['', 'Merge notes'] + ['  ' + n for n in m.notes] + ['', 'Overrides'] + ['  ' + n for n in onotes]
    report += ['', f'Checks: {len(problems)} problems'] + ['  ' + p for p in problems[:200]]
    if len(problems) > 200: report.append(f'  ... {len(problems) - 200} more')
    return report


import art                                                                  # noqa: E402 (the art mappings, §9a)
import scenery, scenefiles, battles, shops, battlerules, sceneobjects, bookcase, music, voices   # noqa: E402 (§9b-§9g)
# the stacked tables (one row per disc's entry, sf3sync_id <disc>/<key>): their override files take changes the same
# way (a row's filled cells change that disc's entry)
STACKED_TABLES = tuple(t.name for mod in (scenery, scenefiles, battles, shops, battlerules, sceneobjects, bookcase, music,
                                          voices)
                       for t in mod.TABLES)
MERGED_TABLES = ('items', 'spells', 'weapon_spells', 'specials', 'special_effects', 'special_chance', 'effect_types',
                 'classes', 'weapon_types', 'characters', 'character_classes', 'promotions', 'hero_list', 'monster_types',
                 'friendship_pairs', 'support_bonuses', 'friendship_levels', 'element_bonus', 'weapon_ranks') + \
    tuple(t.name for t in art.TABLES) + STACKED_TABLES


def init_overrides(odir=OVERRIDES):
    """the override layout: one header-only CSV per merged table (files that exist are left alone)"""
    made = []
    for t in MERGED_TABLES:
        p = os.path.join(odir, t + '.csv')
        if not os.path.exists(p):
            write_csv(p, override_header(t), []); made.append(t)
    return made


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--data', default=WORK_DATA)
    ap.add_argument('--overrides', default=OVERRIDES)
    ap.add_argument('--discs', default=','.join(TAGS))
    ap.add_argument('--init', action='store_true', help='write the header-only override files that are missing')
    a = ap.parse_args()
    if a.init:
        print('override files made:', init_overrides(a.overrides)); return
    r = build(a.data, [t for t in a.discs.split(',') if t], a.overrides)
    print('\n'.join(r))


if __name__ == '__main__':
    main()
