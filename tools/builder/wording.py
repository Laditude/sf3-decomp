"""The builder's wording: every word the player reads comes from ONE file, tools/builder/text/wording.xlsx (sheet
"Wording", columns Key | Where | Text | Notes). Edit the Text column in Excel, save, refresh the page.

    python tools/builder/wording.py check     keys used in the code or the catalog but missing from the file, keys in the
                                              file that nothing uses, empty texts (exit 1 when something is wrong)
    python tools/builder/wording.py dump      writes tools/builder/text/wording.txt, a sorted Key<TAB>Text mirror for
                                              readable git diffs (run it, and commit both files, whenever the xlsx changes)

In code:
    wording.t('msg.build.rebuilding_modules', count=3)     the text, with {count} filled in; the key itself when missing
    wording.set_text('item.my-mod.name', 'Catalog > My mod', 'My mod')     for tools and scripts that add items

Placeholders are {name}; only the names a call passes are filled in, so other braces stay as they are. A paragraph
break is a blank line in the cell, a list (an item's "changes") has one line per entry.
"""
import os, re, sys, glob, json, threading

HERE = os.path.dirname(os.path.abspath(__file__))
TEXT_DIR = os.path.join(HERE, 'text')
XLSX = os.path.join(TEXT_DIR, 'wording.xlsx')
MIRROR = os.path.join(TEXT_DIR, 'wording.txt')
SHEET = 'Wording'
HEADER = ('Key', 'Where', 'Text', 'Notes')

_lock = threading.Lock()
_cache = {'sig': None, 'map': {}}
_missing = set()


def _norm(s):
    return s.replace('\r\n', '\n').replace('\r', '\n')


def _escape(s):
    return s.replace('\\', '\\\\').replace('\n', '\\n').replace('\t', '\\t')


def _unescape(s):
    out, i = [], 0
    while i < len(s):
        c = s[i]
        if c == '\\' and i + 1 < len(s):
            out.append({'n': '\n', 't': '\t', '\\': '\\'}.get(s[i + 1], '\\' + s[i + 1])); i += 2
        else:
            out.append(c); i += 1
    return ''.join(out)


def _col(ref):
    n = 0
    for c in re.match(r'[A-Z]+', ref).group(0): n = n * 26 + ord(c) - 64
    return n - 1


def _read_xlsx_plain(path=XLSX):
    """the same rows as _read_xlsx, read with the standard library only (no openpyxl: a run with python -I, a packaged builder)"""
    import zipfile
    import xml.etree.ElementTree as ET
    ns = {'m': 'http://schemas.openxmlformats.org/spreadsheetml/2006/main',
          'r': 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'}
    z = zipfile.ZipFile(path)
    try:
        shared = []
        if 'xl/sharedStrings.xml' in z.namelist():
            for si in ET.fromstring(z.read('xl/sharedStrings.xml')).findall('m:si', ns):
                shared.append(''.join(t.text or '' for t in si.iter('{%s}t' % ns['m'])))
        wbx = ET.fromstring(z.read('xl/workbook.xml'))
        sheets = wbx.find('m:sheets', ns).findall('m:sheet', ns)
        sheet = next((s for s in sheets if s.get('name') == SHEET), sheets[0])
        rid = sheet.get('{%s}id' % ns['r'])
        rels = ET.fromstring(z.read('xl/_rels/workbook.xml.rels'))
        target = next(r.get('Target') for r in rels if r.get('Id') == rid)
        target = target.lstrip('/')
        target = target if target.startswith('xl/') else 'xl/' + target
        rows = []
        for row in ET.fromstring(z.read(target)).iter('{%s}row' % ns['m']):
            if int(row.get('r', '0')) < 2: continue
            cells = [None] * 4
            for c in row.findall('m:c', ns):
                i = _col(c.get('r'))
                if i > 3: continue
                t, v = c.get('t'), c.find('m:v', ns)
                if t == 'inlineStr': val = ''.join(x.text or '' for x in c.iter('{%s}t' % ns['m']))
                elif v is None: val = None
                elif t == 's': val = shared[int(v.text)]
                else: val = v.text
                cells[i] = val
            if cells[0] is None or str(cells[0]).strip() == '': continue
            cell = lambda x: '' if x is None else _norm(x)
            rows.append((str(cells[0]).strip(), cell(cells[1]), cell(cells[2]), cell(cells[3])))
        return rows
    finally:
        z.close()


def _read_xlsx(path=XLSX):
    """[(key, where, text, notes)] of the Wording sheet"""
    try:
        import openpyxl
    except ImportError:
        return _read_xlsx_plain(path)
    wb = openpyxl.load_workbook(path, read_only=True, data_only=True)
    try:
        ws = wb[SHEET] if SHEET in wb.sheetnames else wb.worksheets[0]
        rows = []
        for r in ws.iter_rows(min_row=2, values_only=True):
            r = list(r) + [None] * 4
            if r[0] is None or str(r[0]).strip() == '': continue
            cell = lambda v: '' if v is None else (_norm(v) if isinstance(v, str) else str(v))
            rows.append((str(r[0]).strip(), cell(r[1]), cell(r[2]), cell(r[3])))
        return rows
    finally:
        wb.close()


def _read_mirror(path=MIRROR):
    rows = []
    with open(path, encoding='utf-8', newline='') as f:
        for line in f.read().split('\n'):
            if not line or '\t' not in line: continue
            k, v = line.split('\t', 1)
            rows.append((k, '', _unescape(v), ''))
    return rows


def _sig():
    try: return (os.path.getmtime(XLSX), os.path.getsize(XLSX))
    except OSError: return None


def load():
    """{key: text}, read again when the file's modified time changes"""
    sig = _sig()
    with _lock:
        if _cache['sig'] == sig and sig is not None: return _cache['map']
        try:
            rows = _read_xlsx() if sig is not None else _read_mirror()
        except Exception as ex:                    # openpyxl missing, or the file open and locked: use the mirror
            try: rows = _read_mirror()
            except OSError:
                print(f'wording: cannot read {XLSX}: {ex}', file=sys.stderr)
                return _cache['map']
        _cache['map'] = {k: text for k, _, text, _ in rows}
        _cache['sig'] = sig
        _missing.clear()
        return _cache['map']


def fill(text, fmt):
    return re.sub(r'\{(\w+)\}', lambda m: str(fmt[m.group(1)]) if m.group(1) in fmt else m.group(0), text) if fmt else text


def t(key, **fmt):
    """the text of KEY with {name} placeholders filled from the keyword arguments; the key itself (logged once) when missing"""
    text = load().get(key)
    if text is None:
        if key not in _missing:
            _missing.add(key)
            print(f'wording: missing key {key}', file=sys.stderr)
        return key
    return fill(text, fmt)


def has(key):
    return key in load()


def key(k):
    """KEY itself: marks a key that a table in the code holds until it is used (check reads these too)"""
    return k


class Names:
    """a read-only {id: text} whose texts come live from the wording file: Names('slot.', ('S1', 'S2')) gives
    names['S1'] = t('slot.S1'); with a dict of {id: key suffix} the ids can be anything (file extensions, product codes)"""
    def __init__(self, prefix, ids):
        self.prefix = prefix
        self.ids = dict(ids) if isinstance(ids, dict) else {i: i for i in ids}

    def __getitem__(self, i): return t(self.prefix + self.ids[i])
    def __iter__(self): return iter(self.ids)
    def __len__(self): return len(self.ids)
    def __contains__(self, i): return i in self.ids
    def keys(self): return self.ids.keys()
    def get(self, i, default=None): return self[i] if i in self.ids else default
    def items(self): return [(i, self[i]) for i in self.ids]
    def values(self): return [self[i] for i in self.ids]
    def asdict(self): return dict(self.items())


def names(prefix, ids):
    return Names(prefix, ids)


class Record(dict):
    """a dict whose display fields come live from the wording file: Record('target.none.', ('name', 'text'), {'ram': 1})
    gives rec['name'] = t('target.none.name'); the other fields are plain data"""
    def __init__(self, prefix, fields, data):
        super().__init__(data)
        self.prefix, self.fields = prefix, tuple(fields)

    def __getitem__(self, k):
        return t(self.prefix + k) if k in self.fields else super().__getitem__(k)

    def get(self, k, default=None):
        return self[k] if k in self.fields or k in self else default


def lines(key):
    """a list's entries (one line each); [] when missing or empty"""
    text = load().get(key)
    return [l for l in text.split('\n') if l.strip()] if text else []


def prefixed(prefix):
    """{key without the prefix: text} for the keys starting with PREFIX"""
    return {k[len(prefix):]: v for k, v in load().items() if k.startswith(prefix)}


# ---------------------------------------------------------------------------------------------------------------
# writing (scripts that add items; the migration)

def _style_sheet(ws):
    from openpyxl.styles import Alignment, Font, PatternFill
    ws.freeze_panes = 'A2'
    for col, w in zip('ABCD', (46, 38, 90, 40)):
        ws.column_dimensions[col].width = w
    for c in ws[1]:
        c.font = Font(bold=True, color='FFFFFF'); c.fill = PatternFill('solid', fgColor='305496')
        c.alignment = Alignment(vertical='center')
    ws.auto_filter.ref = f'A1:D{max(ws.max_row, 2)}'
    from openpyxl.comments import Comment
    ws['A1'].comment = Comment('The code looks the text up by this key: do not change it.', 'SF3Sync')
    ws['C1'].comment = Comment('Edit this column, save, refresh the builder page. {name} marks a value the builder fills in: keep the braces. '
                               'A blank line separates paragraphs; a list (changes, known issues) has one line per entry.', 'SF3Sync')


def _write_rows(rows, path=XLSX):
    """the whole sheet from ROWS [(key, where, text, notes)], sorted by Where then Key, header frozen, wide wrapped columns"""
    import openpyxl
    from openpyxl.styles import Alignment
    if os.path.isfile(path):
        wb = openpyxl.load_workbook(path)
        ws = wb[SHEET] if SHEET in wb.sheetnames else wb.worksheets[0]
        ws.delete_rows(2, ws.max_row)
        widths = {c: ws.column_dimensions[c].width for c in 'ABCD'}
    else:
        os.makedirs(os.path.dirname(path), exist_ok=True)
        wb = openpyxl.Workbook(); ws = wb.active; ws.title = SHEET
        ws.append(HEADER); widths = None
    wrap = Alignment(wrap_text=True, vertical='top')
    for key, where, text, notes in sorted(rows, key=lambda r: (r[1].lower(), r[0])):
        ws.append([key, where, text, notes])
        r = ws.max_row
        for col in 'ABCD':
            c = ws[f'{col}{r}']
            c.alignment = wrap
            if col == 'C': c.number_format = '@'          # typed numbers and dates stay text
            if isinstance(c.value, str) and c.value.startswith('='): c.data_type = 's'
    _style_sheet(ws)
    if widths and all(widths.values()):
        for c, w in widths.items(): ws.column_dimensions[c].width = w
    wb.save(path)
    _cache['sig'] = None


def set_many(items, path=XLSX):
    """items: [(key, where, text)] added or changed (the Notes column is kept). Rewrites wording.xlsx and wording.txt"""
    cur = {r[0]: r for r in (_read_xlsx(path) if os.path.isfile(path) else [])}
    for key, where, text in items:
        old = cur.get(key)
        cur[key] = (key, where or (old[1] if old else ''), _norm(text), old[3] if old else '')
    with _lock:
        _write_rows(list(cur.values()), path)
    if os.path.abspath(path) == os.path.abspath(XLSX): dump()


def set_text(key, where, text):
    """adds or changes one entry (see set_many)"""
    set_many([(key, where, text)])


def remove(keys, path=XLSX):
    cur = [r for r in _read_xlsx(path) if r[0] not in set(keys)]
    with _lock:
        _write_rows(cur, path)
    if os.path.abspath(path) == os.path.abspath(XLSX): dump()


def dump(path=XLSX, out=MIRROR):
    """wording.txt: the sorted Key<TAB>Text mirror (newlines written \\n) of wording.xlsx"""
    rows = _read_xlsx(path)
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        for k, _, text, _ in sorted(rows, key=lambda r: r[0]):
            f.write(f'{k}\t{_escape(text)}\n')
    return len(rows)


# ---------------------------------------------------------------------------------------------------------------
# check

KEY_RE = r'[a-z][a-z0-9_]*(?:\.[A-Za-z0-9_-]+)+'
USE_RES = [re.compile(r"""\bt\(\s*['"`](%s)['"`]""" % KEY_RE),                 # t('key') in JS and Python
           re.compile(r"""\bwording\.(?:t|has|lines)\(\s*['"](%s)['"]""" % KEY_RE),
           re.compile(r"""\bdata-t(?:-[a-z-]+)?=["'](%s)["']""" % KEY_RE),      # data-t="key" in index.html
           re.compile(r"""\bwording\.key\(\s*['"](%s)['"]""" % KEY_RE),
           re.compile(r"""['"`]((?:ui|msg)\.[a-z0-9_]+\.[A-Za-z0-9_-]+)['"`]""")]     # any ui. or msg. key quoted in the code (also in a ?: choice)
PREFIX_RES = [re.compile(r"""\bRecord\(\s*['"]([a-z][a-z0-9_.-]*\.)['"]"""),
              re.compile(r"""\bwording\.names\(\s*['"]([a-z][a-z0-9_.-]*\.)['"]"""),
              re.compile(r"""\bt\(\s*['"`]([a-z][a-z0-9_.-]*\.)['"`]\s*\+"""),
              re.compile(r"""\bt\(\s*f['"]([a-z][a-z0-9_.-]*\.)\{"""),
              re.compile(r"""\bt\(\s*`([a-z][a-z0-9_.-]*\.)\$\{"""),
              re.compile(r"""\bwording\.(?:t|has|lines|prefixed)\(\s*f?['"]([a-z][a-z0-9_.-]*\.)(?:['"]|\{)""")]
SRC_GLOBS = ('*.py', 'static/index.html', 'static/js/*.js', 'static/js/*/*.js',
             '../editor/data_api.py')       # (17 Dec 2026) the data editor writes an edit set's Mods step text from here


def code_keys():
    """(keys named in the code, key prefixes built from other values)"""
    keys, prefixes = {}, {}
    for g in SRC_GLOBS:
        for p in glob.glob(os.path.join(HERE, g)):
            if os.path.basename(p) == 'wording.py': continue
            src = open(p, encoding='utf-8').read()
            rel = os.path.relpath(p, HERE).replace(os.sep, '/')
            for rx in USE_RES:
                for m in rx.finditer(src): keys.setdefault(m.group(1), rel)
            for rx in PREFIX_RES:
                for m in rx.finditer(src): prefixes.setdefault(m.group(1), rel)
    return keys, prefixes


def catalog_keys():
    """the keys the catalog's items and folders need ({key: what}); the display fields it reads from this file"""
    import catalog
    keys = {}
    root = catalog.app_paths.CATALOG
    for d, dirs, files in os.walk(root):
        rel = os.path.relpath(d, root).replace(os.sep, '.')
        if FOLDER_FILE in files and rel != '.':
            keys[f'folder.{rel}.name'] = 'required'
            keys[f'folder.{rel}.description'] = 'optional'
        for f in files:
            if not f.endswith('.json') or f == FOLDER_FILE: continue
            try: m = json.load(open(os.path.join(d, f), encoding='utf-8'))
            except ValueError: continue
            i = m.get('id')
            if not i: continue
            keys[f'item.{i}.name'] = 'required'
            for k in catalog.WORDING_FIELDS: keys.setdefault(f'item.{i}.{k}', 'optional')
    return keys


FOLDER_FILE = 'folder.json'


def _js_calls(src):
    """[(keys, param names)] of the t('key', { ... }) calls in a JS source"""
    out = []
    for m in re.finditer(r"(?<![\w.$'\"-])t\(", src):
        i, d, j, args, cur = m.end(), 1, m.end(), [], m.end()
        while j < len(src) and d:
            c = src[j]
            if c in '\'"':
                q = c; j += 1
                while src[j] != q: j += 2 if src[j] == '\\' else 1
            elif c == '`':
                j += 1
                while src[j] != '`': j += 2 if src[j] == '\\' else 1
            elif c in '([{': d += 1
            elif c in ')]}': d -= 1
            elif c == ',' and d == 1: args.append(src[cur:j]); cur = j + 1
            j += 1
        args.append(src[cur:j - 1])
        keys = re.findall(r"['\"`]((?:ui|msg)\.[A-Za-z0-9_.-]+)['\"`]", args[0])
        if not keys: continue
        names = set()
        if len(args) > 1:
            body = args[1].strip()
            if body.startswith('{'):
                depth, cur2 = 0, 1
                parts = []
                for k, c in enumerate(body):
                    if c in '([{': depth += 1
                    elif c in ')]}': depth -= 1
                    elif c == ',' and depth == 1: parts.append(body[cur2:k]); cur2 = k + 1
                parts.append(body[cur2:-1])
                for part in parts:
                    mm = re.match(r"\s*(\w+)\s*(?::|$|,)", part)
                    if mm: names.add(mm.group(1))
        out.append((keys, names))
    return out


def _py_calls(src):
    import ast
    out = []
    for n in ast.walk(ast.parse(src)):
        if isinstance(n, ast.Call) and (isinstance(n.func, ast.Attribute) and n.func.attr == 't' and getattr(n.func.value, 'id', '') == 'wording'
                                         or isinstance(n.func, ast.Name) and n.func.id == 't') and n.args:
            a = n.args[0]
            cands = [a] if isinstance(a, ast.Constant) else [a.body, a.orelse] if isinstance(a, ast.IfExp) else []
            keys = [c.value for c in cands if isinstance(c, ast.Constant) and isinstance(c.value, str)]
            if keys: out.append((keys, {k.arg for k in n.keywords if k.arg}))
    return out


def param_problems(have):
    """calls whose parameters do not match the {placeholders} of the text they name"""
    out = []
    for g in SRC_GLOBS:
        for p in glob.glob(os.path.join(HERE, g)):
            if os.path.basename(p) == 'wording.py' or p.endswith('.html'): continue
            src = open(p, encoding='utf-8').read()
            rel = os.path.relpath(p, HERE).replace(os.sep, '/')
            for keys, names in (_py_calls(src) if p.endswith('.py') else _js_calls(src)):
                for k in keys:
                    if k not in have: continue
                    want = set(re.findall(r'\{(\w+)\}', have[k][2]))
                    if want - names: out.append(f'{rel}: {k} needs {sorted(want - names)} that the call does not pass')
                    if names - want: out.append(f'{rel}: {k} is passed {sorted(names - want)} that its text does not use')
    return sorted(set(out))


def bare_choices(have):
    """a setting's choice with no text of its own anywhere: the page would show its bare value ("always")"""
    import catalog
    out = []
    for d, _, files in os.walk(catalog.app_paths.CATALOG):
        for f in sorted(files):
            if not f.endswith('.json') or f == FOLDER_FILE: continue
            try: m = json.load(open(os.path.join(d, f), encoding='utf-8'))
            except ValueError: continue
            for st in m.get('settings') or []:
                for c in st.get('choices') or []:
                    if not isinstance(c, dict) or c.get('label'): continue
                    k = f'item.{m.get("id")}.setting.{st.get("id")}.choice.{c.get("value")}'
                    if k not in have: out.append(f'missing (a choice with no name): {k}')
    return out


def stale_mirror(rows):
    """wording.txt differs from wording.xlsx: one of them was edited alone (the builder reads the xlsx only)"""
    if not (os.path.isfile(XLSX) and os.path.isfile(MIRROR)): return []
    a, b = {r[0]: _norm(r[2]) for r in rows}, {r[0]: _norm(r[2]) for r in _read_mirror()}
    return [f'wording.txt and wording.xlsx differ: {k}' for k in sorted(set(a) | set(b)) if a.get(k) != b.get(k)]


def check():
    """prints what is wrong; returns the number of problems"""
    rows = _read_xlsx() if os.path.isfile(XLSX) else _read_mirror()
    have = {r[0]: r for r in rows}
    seen, problems = set(), []
    for k, _, text, _ in rows:
        if k in seen: problems.append(f'duplicate key: {k}')
        seen.add(k)
        if not text.strip(): problems.append(f'empty text: {k}')
    keys, prefixes = code_keys()
    for k, where in sorted(keys.items()):
        if k not in have: problems.append(f'missing (used in {where}): {k}')
    cat_required = set()
    try:
        ck = catalog_keys()
        cat_required = {k for k, v in ck.items() if v == 'required'}
        for k in sorted(cat_required):
            if k not in have: problems.append(f'missing (the catalog needs it): {k}')
    except Exception as ex:
        problems.append(f'catalog keys not checked: {ex}')
        ck = {}
    problems += bare_choices(have) + stale_mirror(rows)
    used = set(keys) | set(ck)
    for k in sorted(have):
        if k in used or any(k.startswith(p) for p in prefixes): continue
        if k.startswith(('item.', 'folder.')) and not catalog_item_exists(k): problems.append(f'unused (no such item or folder): {k}')
        elif not k.startswith(('item.', 'folder.')): problems.append(f'unused (nothing in the code uses it): {k}')
    problems += param_problems(have)
    for p in problems: print(p)
    print(f'{len(have)} keys, {len(problems)} problems')
    return len(problems)


def catalog_item_exists(key):
    """item.<id>.<field...> and folder.<path>.<field> keys of items that exist, whatever the field (settings and limits have longer keys)"""
    try:
        import catalog
    except ImportError:
        return True
    ids = set(); folders = set()
    root = catalog.app_paths.CATALOG
    for d, _, files in os.walk(root):
        rel = os.path.relpath(d, root).replace(os.sep, '.')
        if FOLDER_FILE in files and rel != '.': folders.add(rel)
        for f in files:
            if f.endswith('.json') and f != FOLDER_FILE:
                try: ids.add(json.load(open(os.path.join(d, f), encoding='utf-8')).get('id'))
                except ValueError: pass
    if key.startswith('item.'):
        return key.split('.')[1] in ids
    rest = key[len('folder.'):]
    return any(rest.startswith(f + '.') for f in folders)


def main():
    cmd = sys.argv[1] if len(sys.argv) > 1 else ''
    if cmd == 'check': raise SystemExit(1 if check() else 0)
    if cmd == 'dump': print(f'{dump()} keys written to {MIRROR}'); return
    print(__doc__)


if __name__ == '__main__':
    sys.path.insert(0, HERE)
    main()
