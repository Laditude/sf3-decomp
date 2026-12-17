"""Extended shop lists (14 Dec 2026, the owner: "I need to be able to allocate larger custom inventories"): the shop lists of
Scenarios 1-3 from the owner's workbook, laid out in each bank's build of X023 with more room than the disc's lists have.
Standard library only (the builder runs it with python -I).

    python -I tools/data/shop_inventory.py check WORKBOOK.xlsx [--tag S1|S2|S3]   the workbook read and checked: every
                                                                  shop's items, the per-list maximum, the names (exit 1 on a problem)

The room (docs/ENGINE_NOTES.md "The shops, X023", 14 Dec 2026). X023 (0x06078000, 25,268 bytes, the same size in every
bank's build) reads its 41 lists through one pointer table (0x0607D718, named by the kept literal 0x0607AF70), its deals
through DEAL_LISTS (0x0607D7BC) and its rare items through HAGGLE_LISTS (0x0607D7F8), 15 pointers each: the lists
themselves may be anywhere in memory while a shop is open. Two places hold them:
  A  0x0607CED8-0x0607D718 (2,112 bytes): the disc's own place (S3: its shop lists, deals and rare items);
  B  0x0607F300-0x06080000 (3,328 bytes): after X023's variables (its last, the face record FACE_BUF 0x0607F290, ends at
     0x0607F2AC) up to X013's place (0x06080000, resident in the field: docs/BESTIARY.md, ENGINEERING_LOG 27 Nov). B is
     reached by making the file longer: the scenes load X023 whole (1ST 0x060124BC / 0x060124F4, every shop call of
     S1, S2 and S3), so its bytes arrive with the module; the file's bytes between its old end (0x0607E2B4) and B are
     zeros, which X023's variables (written before they are read) start from.
So a bank has 5,440 bytes for its lists, deals and rare items (u32 words: about 1,200 items in all once the deals are
in), and no list may pass MAX_ITEMS. Without the workbook nothing here runs and every build is as before.

The screen (x023_pick 0x0607A630) shows a list a row of 7 at a time with any number of rows (the row's icons and price
tags in 7 records, up and down change rows, right from the last item of a row goes on to the next and from the last
row's to the first): no buffer holds the whole list, so the length is the room's matter. MAX_ITEMS (9 rows) is the
builder's limit, chosen so one long list cannot take a bank's whole room (an owner decision: DECISIONS.md).

Edit sets (16 Dec 2026, the data editor: docs/DATA_EDITOR.md). A player's edit set may hold shop lists in
tables/shop_inventories.csv (columns scenario, shop, items: the Definitive's ids, space-separated; note). The build is
given the ticked sets' files in the Mods step's load order (SF3_SHOP_SETS, os.pathsep between them; recipes.shop_sets):
the workbook's lists come first, then each set's, a list named again replacing the earlier one (load_all notes it). The
same checks as the workbook's; room_need estimates a bank's bytes from the tables before the build (the editor shows the
same figure), and pack() stays the build's own check."""
import os, re, sys, json, struct, zipfile
import xml.etree.ElementTree as ET

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
REGISTRY = os.path.join(REPO, 'data', 'registry', 'items.json')

ENV = 'SF3_SHOP_INVENTORIES'          # the builder's setting shop_inventories sets it (tools/builder/recipes.py)
SETS_ENV = 'SF3_SHOP_SETS'            # the ticked edit sets' shop files, in load order (tools/builder/recipes.py shop_sets)
SET_FILE = 'shop_inventories.csv'     # an edit set's shop lists (in its tables folder)
X023 = 0x06078000
FILE_END = 0x0607E2B4                 # X023's file on every disc and in every build (25,268 bytes)
VARS_END = 0x0607F2AC                 # X023's variables after the file end here (FACE_BUF 0x0607F290, a 28-byte record)
PLACE_A = (0x0607CED8, 0x0607D718)    # the disc's lists
PLACE_B = (0x0607F300, 0x06080000)    # after the variables, to X013's place (resident in the field)
LIT = 0x0607AF70                      # x023_list's literal: the pointer table's address (kept in place)
TABLE, DEAL_TABLE, RARE_TABLE = 0x0607D718, 0x0607D7BC, 0x0607D7F8
ROWS, TOWNS = 41, 15                  # the shop table's rows (shop id % 100, + 20 from 100); the deal and rare-item tables'
MAX_ITEMS = 63                        # the builder's per-list maximum: 9 rows of 7
ITEM_LAST = 0x13D                     # the Definitive's items: S3's 0x001-0x12B, the PD's 0x12B, S1's 0x12C-0x137, S2's 0x138-0x13D
NOT_ITEMS = (0x0FF,)                  # the equip menus' Remove entry (registry_items.h REMOVE_ENTRY)
TAGS = ('S1', 'S2', 'S3')


class Problem(Exception):
    pass


def setting():
    """the workbook's path the build was given (SF3_SHOP_INVENTORIES), or None: then nothing changes"""
    p = (os.environ.get(ENV) or '').strip().strip('"')
    return p or None


def sets_setting():
    """the edit sets' shop files the build was given (SF3_SHOP_SETS), in load order; [] when none"""
    return [q for q in (os.environ.get(SETS_ENV) or '').split(os.pathsep) if q.strip()]


# ------------------------------------------------------------------------------------------------------- the workbook
def _colno(ref):
    n = 0
    for c in re.match(r'[A-Z]+', ref).group(0): n = n * 26 + ord(c) - 64
    return n - 1


def read_xlsx(path):
    """{sheet: [[cell text, ...], ...]} (cached values; tools/data/check_templates.py's reader)"""
    m = '{http://schemas.openxmlformats.org/spreadsheetml/2006/main}'
    r_ns = '{http://schemas.openxmlformats.org/officeDocument/2006/relationships}'
    out = {}
    with zipfile.ZipFile(path) as z:
        shared = []
        if 'xl/sharedStrings.xml' in z.namelist():
            for si in ET.fromstring(z.read('xl/sharedStrings.xml')).iter(m + 'si'):
                shared.append(''.join(t.text or '' for t in si.iter(m + 't')))
        rels = {r.get('Id'): r.get('Target') for r in ET.fromstring(z.read('xl/_rels/workbook.xml.rels'))}
        for sh in ET.fromstring(z.read('xl/workbook.xml')).iter(m + 'sheet'):
            target = rels[sh.get(r_ns + 'id')].lstrip('/')
            target = target if target.startswith('xl/') else 'xl/' + target
            rows = []
            for row in ET.fromstring(z.read(target)).iter(m + 'row'):
                cells = {}
                for c in row.iter(m + 'c'):
                    t, v = c.get('t'), c.find(m + 'v')
                    if t == 'inlineStr': val = ''.join(x.text or '' for x in c.iter(m + 't'))
                    elif v is None: val = ''
                    elif t == 's': val = shared[int(v.text)]
                    else: val = v.text or ''
                    if re.fullmatch(r'-?\d+\.0+', val): val = val.split('.')[0]
                    cells[_colno(c.get('r'))] = val.strip()
                n = int(row.get('r')) - 1
                while len(rows) < n: rows.append([])
                rows.append([cells.get(i, '') for i in range(max(cells) + 1)] if cells else [])
            out[sh.get('name')] = rows
    return out


def shop_row(name):
    """'Weapons N' -> list row N; 'Items 1NN' -> NN + 20 (the game's rule: shop id % 100, + 20 from 100); else None"""
    m = re.fullmatch(r'\s*Weapons\s+(\d+)\s*', name or '')
    if m and int(m.group(1)) < 20: return int(m.group(1))
    m = re.fullmatch(r'\s*Items\s+(\d+)\s*', name or '')
    if m and 100 <= int(m.group(1)) <= 120: return int(m.group(1)) % 100 + 20
    return None


def shop_name(row): return f'Weapons {row}' if row < 20 else f'Items {100 + row - 20}'


def _header(rows, need):
    for i, r in enumerate(rows[:20]):
        if all(n in r for n in need): return i, {n: r.index(n) for n in r if n}
    return None, None


def registry_map(tag):
    """{the scenario disc's item record: the Definitive's id} for the items the registry gives ids of their own (S1's and
    S2's own items); every other record keeps its number (data/registry/items.json 'ranges')"""
    reg = json.load(open(REGISTRY, encoding='utf-8'))
    return {int(it['record'], 16): int(it['id'], 16) for it in reg['items'] if it.get('from') == tag and it.get('record')}


def read_workbook(path, tags=TAGS):
    """the owner's workbook (Work/shops/make_shop_inventories.py: the first one, 14 Dec 2026, and v2 with spare rows):
    -> ({tag: {list row: [Definitive item ids]}}, problems). Each '<tag> Shops' sheet's rows in order: the Shop cell names
    the list ('Weapons N', 'Items 1NN'), the Item cell an item of '<tag> Items' (its Id column: the scenario disc's
    record, mapped to the Definitive's id by the registry); a blank Item is no item. A list named on no row is left as the
    bank has it. Problems: a name not on the Items sheet, an id outside the Definitive's items, a list over MAX_ITEMS, a
    shop that a scene opens left with no items."""
    wb = read_xlsx(path)
    out, problems = {}, []
    for tag in tags:
        sh, ish = wb.get(f'{tag} Shops'), wb.get(f'{tag} Items')
        if sh is None and ish is None: continue
        if sh is None or ish is None:
            problems.append(f'{tag}: the workbook has "{tag} Shops" and "{tag} Items" together or neither'); continue
        hi, hc = _header(ish, ('Item', 'Id'))
        if hi is None: problems.append(f'{tag} Items: no header row with Item and Id'); continue
        names = {}
        for r in ish[hi + 1:]:
            n = r[hc['Item']] if hc['Item'] < len(r) else ''
            i = r[hc['Id']] if hc['Id'] < len(r) else ''
            if not n: continue
            try: names[n] = int(i, 16)
            except ValueError: problems.append(f'{tag} Items: "{n}" has no id ({i!r})')
        remap = registry_map(tag) if tag != 'S3' else {}
        si, sc = _header(sh, ('Shop', 'Item'))
        if si is None: problems.append(f'{tag} Shops: no header row with Shop and Item'); continue
        lists, where = {}, {}
        for k, r in enumerate(sh[si + 1:], start=si + 2):
            shop = r[sc['Shop']] if sc['Shop'] < len(r) else ''
            row = shop_row(shop)
            if row is None: continue                     # (a section's title, an empty line)
            lists.setdefault(row, [])
            if 'Where' in sc and sc['Where'] < len(r) and r[sc['Where']]: where.setdefault(row, r[sc['Where']])
            item = r[sc['Item']] if sc['Item'] < len(r) else ''
            if not item: continue
            if item not in names:
                problems.append(f'{tag} Shops row {k} ({shop}): "{item}" is not an item of {tag} Items'); continue
            d = remap.get(names[item], names[item])
            if not 0 < d <= ITEM_LAST or d in NOT_ITEMS:
                problems.append(f'{tag} Shops row {k} ({shop}): "{item}" (id {d:#05x}) is not an item the Definitive has'); continue
            lists[row].append(d)
        for row, it in sorted(lists.items()):
            if len(it) > MAX_ITEMS:
                problems.append(f'{tag} {shop_name(row)}: {len(it)} items; a list holds at most {MAX_ITEMS}')
            if not it and 'no shop' not in where.get(row, ''):
                problems.append(f'{tag} {shop_name(row)}: no items left (a scene opens this shop); give it at least one')
        out[tag] = lists
    if not out: problems.append(f'{os.path.basename(path)}: no "S1 Shops", "S2 Shops" or "S3 Shops" sheet')
    return out, problems


# ------------------------------------------------------------------------------------------------------ the edit sets
def read_set(path, tags=TAGS):
    """an edit set's shop file -> ({tag: {list row: [Definitive item ids]}}, problems), read_workbook's checks: a shop name
    'Weapons N' / 'Items 1NN', ids of the Definitive's items, at most MAX_ITEMS, a list left empty only where its note says
    no scene opens it (the editor writes the places that open it there)"""
    import csv
    name = _set_name(path)
    try:
        rows = list(csv.DictReader(open(path, encoding='utf-8-sig', newline='')))
    except OSError as e:
        return {}, [f'{name}: {path} could not be read ({e})']
    out, problems = {}, []
    for k, r in enumerate(rows, start=2):
        tag, shop = (r.get('scenario') or '').strip(), (r.get('shop') or '').strip()
        row = shop_row(shop)
        if tag not in TAGS or row is None:
            problems.append(f'{name} row {k}: "{tag} {shop}" is not a shop list (S1, S2 or S3; Weapons N or Items 1NN)'); continue
        if tag not in tags: continue
        it = []
        for w in (r.get('items') or '').split():
            try: d = int(w, 16)
            except ValueError: problems.append(f'{name} {tag} {shop}: "{w}" is not an item id'); continue
            if not 0 < d <= ITEM_LAST or d in NOT_ITEMS:
                problems.append(f'{name} {tag} {shop}: {d:#05x} is not an item the Definitive has'); continue
            it.append(d)
        if len(it) > MAX_ITEMS: problems.append(f'{name} {tag} {shop}: {len(it)} items; a list holds at most {MAX_ITEMS}')
        if not it and 'no scene opens it' not in (r.get('note') or ''):
            problems.append(f'{name} {tag} {shop}: no items left (a scene opens this shop); give it at least one')
        out.setdefault(tag, {})[row] = it
    return out, problems


def _set_name(path):
    """an edit set's name for messages: its mod.json's name (the folder above tables/), else the folder's"""
    d = os.path.dirname(os.path.dirname(os.path.abspath(path)))
    try: return json.load(open(os.path.join(d, 'mod.json'), encoding='utf-8')).get('name') or os.path.basename(d)
    except (OSError, ValueError): return os.path.basename(d)


def combine(workbook, sets, tags=TAGS, moves=False):
    """the workbook's lists (or none), then each set's in order -> ({tag: {row: [ids]}}, notes, problems). A list a later set
    names again replaces the earlier one; the notes say which (MOVES: as (tag, row, the set, what it replaces), for the
    builder's own words)"""
    lists, notes, problems, by = {}, [], [], {}
    if workbook:
        if not os.path.isfile(workbook): problems.append(f'the shop inventories workbook {workbook} is not there')
        else:
            try:
                wl, wp = read_workbook(workbook, tuple(tags))
            except (OSError, KeyError, ValueError, zipfile.BadZipFile, ET.ParseError) as e:
                wl, wp = {}, [f'{workbook} could not be read as a workbook ({e})']
            problems += wp
            for tag, ls in wl.items():
                for row, it in ls.items():
                    lists.setdefault(tag, {})[row] = it; by[tag, row] = os.path.basename(workbook)
    for path in sets:
        sl, sp = read_set(path, tags)
        problems += sp
        name = _set_name(path)
        for tag, ls in sl.items():
            for row, it in ls.items():
                if (tag, row) in by:
                    notes.append((tag, row, name, by[tag, row]) if moves else f'{tag} {shop_name(row)}: {name} replaces the list of {by[tag, row]}')
                lists.setdefault(tag, {})[row] = it; by[tag, row] = name
    return lists, notes, problems


def load_all(workbook, sets, tag):
    """the lists for TAG from the workbook and the sets ({} when none name TAG) and the notes; problems raised"""
    lists, notes, problems = combine(workbook, sets, (tag,))
    if problems: raise Problem('the shop lists given to the build:\n  ' + '\n  '.join(problems))
    return lists.get(tag, {}), notes


# ----------------------------------------------------------------------------------------------- the room, from tables
def room():
    return PLACE_A[1] - PLACE_A[0] + PLACE_B[1] - PLACE_B[0]


def need_bytes(shops, deals, rare):
    """the bytes pack() lays out for these lists: equal lists once (its blobs). SHOPS: [item lists or None]; DEALS, RARE:
    blobs (bytes), None, or ('shop', row)"""
    small = [b for b in deals + rare if isinstance(b, bytes)]
    return sum(len(b) for b in dict.fromkeys(small + [lists_bytes(it) for it in shops if it is not None]))


def table_parts(tag, shop_rows, deal_rows, rare_rows, remap=None):
    """a bank's lists as pack() would get them, from the tables (tools/data/shops.py rows of TAG: shop_lists, shop_deals,
    shop_rare; Work/data/merged has them): ([ROWS item lists], [deal blobs], [rare blobs]). The bank's layout (the S3
    engine's X023, banks_build): a deal list {flag, items, 0}, a rare list {item, flag}... {0, 0}; S1's and S2's records
    mapped to the Definitive's ids (REMAP, registry_map). An estimate: the build counts its own X023"""
    remap = registry_map(tag) if remap is None and tag != 'S3' else (remap or {})
    num = lambda w: int(w, 16) if w.lower().startswith('0x') else int(w)
    item = lambda w: remap.get(num(w), num(w)) if num(w) <= 0x1FF else num(w)
    shops = [None] * ROWS
    for r in shop_rows:
        if r.get('scenario') == tag and int(r['list']) < ROWS: shops[int(r['list'])] = [item(w) for w in (r.get('items') or '').split()]
    deals, rare = [], []
    for r in deal_rows:
        if r.get('scenario') != tag: continue
        f = num(r['flag']) if (r.get('flag') or '').strip() else 0
        its = (r.get('items') or '').split()
        if tag != 'S3' and not (r.get('flag') or '').strip() and len(its) % 2 == 0:
            # (17 Dec 2026, the lead's review) S1's and S2's own X023 hold a deal list as {item, flag} pairs (the merged row's
            # items, its flag column blank); banks_build lays it out as S3's {flag, items, 0} with the first pair's flag
            f, its = (num(its[1]) if its else 0), its[0::2]
        deals.append(struct.pack('>I', f) + b''.join(struct.pack('>I', item(w)) for w in its) + bytes(4))
    for r in rare_rows:
        if r.get('scenario') != tag: continue
        its, fl = (r.get('items') or '').split(), (r.get('flags') or '').split()
        rare.append(b''.join(struct.pack('>II', item(w), num(f)) for w, f in zip(its, fl)) + bytes(8))
    return shops, deals, rare


def room_need(tag, lists, shop_rows, deal_rows, rare_rows, limit=-1):
    """(bytes, problem or None) of a bank whose lists LISTS {row: [ids]} replace the tables' ones; the problem names the
    bytes over and the longest lists. LIMIT: the bytes allowed; -1 (the default) a bank's room(), None no limit (SF3PC's
    request, 16 Dec 2026: the PC's lists have no bank to fit), else that many"""
    lim = room() if limit == -1 else limit
    shops, deals, rare = table_parts(tag, shop_rows, deal_rows, rare_rows)
    for k, it in lists.items(): shops[k] = list(it)
    need = need_bytes(shops, deals, rare)
    if lim is None or need <= lim: return need, None
    longest = sorted(((len(it), k) for k, it in enumerate(shops) if it), reverse=True)[:3]
    return need, (f'{tag}: the lists, deals and rare items need about {need:,} bytes, {need - lim:,} over the {lim:,} '
                  + ('a bank has' if limit == -1 else 'allowed') + '; the longest: '
                  + ', '.join(f'{shop_name(k)} ({n} items)' for n, k in longest))


def merged_rows(merged):
    """(shop_lists, shop_deals, shop_rare) rows of a merged tables folder (Work/data/merged)"""
    import csv
    rd = lambda n: list(csv.DictReader(open(os.path.join(merged, n + '.csv'), encoding='utf-8-sig', newline='')))
    return rd('shop_lists'), rd('shop_deals'), rd('shop_rare')


# -------------------------------------------------------------------------------------------------------- X023's lists
def u32(x, a): return struct.unpack_from('>I', x, a - X023)[0]


def x023_tables(x):
    """a build of X023's lists as they are: ([41 item lists], [15 deal blobs], [15 rare blobs]); a deal blob is {flag,
    items..., 0}, a rare blob {item, flag}... {0, 0} (x023_deals_unlock, x023_haggle_item read no further). None: a pointer
    outside the file (0: S3's row 40, its deal list 14), kept as it is. A rare list that is a shop list's bytes (S3's
    rare list 0 is shop list 0's: no town 0 shop) is ('shop', row): it goes on naming that shop's list"""
    end = X023 + len(x)
    inside = lambda p: X023 <= p < end - 3
    shops, deals, rare, ptrs = [], [], [], [u32(x, TABLE + 4 * k) for k in range(ROWS)]
    for p in ptrs:
        if not inside(p): shops.append(None); continue
        it = []
        while u32(x, p): it.append(u32(x, p)); p += 4
        shops.append(it)
    for k in range(TOWNS):
        p = u32(x, DEAL_TABLE + 4 * k)
        if not inside(p): deals.append(None); continue
        b, q = x[p - X023:p - X023 + 4], p + 4
        while u32(x, q): q += 4
        deals.append(bytes(b) + x[p + 4 - X023:q + 4 - X023])
    for k in range(TOWNS):
        p = u32(x, RARE_TABLE + 4 * k)
        if not inside(p): rare.append(None); continue
        if p in ptrs: rare.append(('shop', ptrs.index(p))); continue
        q = p
        while u32(x, q) and u32(x, q + 4): q += 8
        rare.append(bytes(x[p - X023:q - X023]) + bytes(8))
    return shops, deals, rare


def lists_bytes(it): return b''.join(struct.pack('>I', w) for w in list(it) + [0])


def pack(x23, shops, deals, rare, label='X023'):
    """X023 with SHOPS (41 item lists), DEALS and RARE (15 blobs each) laid out anew in PLACE_A, then PLACE_B (the file
    made longer only when B is used), the three tables pointing at them; equal lists share their bytes; None keeps the
    table's word, ('shop', row) names that shop list (x023_tables). -> (the new file's bytes, report lines). Problem when
    they don't fit."""
    if len(x23) != FILE_END - X023: raise Problem(f'{label}: {len(x23)} bytes; X023 has {FILE_END - X023}')
    x = bytearray(x23)
    if u32(x, LIT) != TABLE: raise Problem(f'{label}: the literal 0x{LIT:08X} does not name the shop table 0x{TABLE:08X}')
    for k, it in enumerate(shops):
        if it is not None and len(it) > MAX_ITEMS: raise Problem(f'{label} {shop_name(k)}: {len(it)} items (at most {MAX_ITEMS})')
        if it is not None and any(w == 0 for w in it): raise Problem(f'{label} {shop_name(k)}: an item 0 (it would end the list)')
    for k, b in enumerate(rare):
        if isinstance(b, tuple) and shops[b[1]] is None: raise Problem(f'{label}: rare-item list {k} names shop list {b[1]}, which has none')
    blobs = {}                                       # bytes -> address (equal lists once)
    small = [b for b in deals + rare if isinstance(b, bytes)]
    uniq = list(dict.fromkeys(small + [lists_bytes(it) for it in shops if it is not None]))
    free = {'A': [PLACE_A[0], PLACE_A[1]], 'B': [PLACE_B[0], PLACE_B[1]]}
    # the deals and rare items first (small, the disc's own), then the shop lists, shortest first (a list as short as the
    # disc's stays in the disc's place; the longest go after X023's variables); each into the first place with room
    order = list(dict.fromkeys(small))
    order += sorted((b for b in uniq if b not in set(order)), key=len)
    for b in order:
        for k in ('A', 'B'):
            if free[k][1] - free[k][0] >= len(b):
                blobs[b] = free[k][0]; free[k][0] += len(b); break
        else:
            need = need_bytes(shops, deals, rare)
            over = f'{need - room():,} over the {room():,} a bank has' if need > room() else \
                f'and a bank has {room():,}, but the lists do not fit its two places as they are laid out'
            raise Problem(f'{label}: the lists need {need:,} bytes, {over} '
                          f'({PLACE_A[1] - PLACE_A[0]:,} in the disc\'s place, {PLACE_B[1] - PLACE_B[0]:,} after X023\'s variables): '
                          'take items out of the longest lists')
    x[PLACE_A[0] - X023:PLACE_A[1] - X023] = bytes(PLACE_A[1] - PLACE_A[0])
    used_b = free['B'][0] > PLACE_B[0]
    if used_b: x += bytes(free['B'][0] - X023 - len(x))
    for b, at in blobs.items(): x[at - X023:at - X023 + len(b)] = b
    def at(e):
        if isinstance(e, tuple): return blobs[lists_bytes(shops[e[1]])]
        return blobs[e if isinstance(e, bytes) else lists_bytes(e)]
    for tab, lst in ((TABLE, shops), (DEAL_TABLE, deals), (RARE_TABLE, rare)):
        for k, e in enumerate(lst):
            if e is not None: struct.pack_into('>I', x, tab + 4 * k - X023, at(e))
    a_used, b_used = free['A'][0] - PLACE_A[0], free['B'][0] - PLACE_B[0]
    longest = max((len(it) for it in shops if it is not None), default=0)
    rep = [f'{label}: {sum(1 for it in shops if it is not None)} shop lists (the longest {longest} items), '
           f'{sum(1 for b in deals if b)} deal and {sum(1 for b in rare if isinstance(b, bytes))} rare-item lists: {a_used:,} of {PLACE_A[1] - PLACE_A[0]:,} '
           f'bytes in the disc\'s place, {b_used:,} of {PLACE_B[1] - PLACE_B[0]:,} after X023\'s variables'
           + (f' (the file {len(x):,} bytes, was {FILE_END - X023:,})' if used_b else ' (the file\'s size kept)')]
    return bytes(x), rep


def apply(x23, tag, lists, label=None):
    """X023 (a bank's build, its lists as the bank has them) with the LISTS {row: [items]} for TAG (the workbook's and the
    edit sets', load_all): the deals and rare items kept, every other list as it was -> (bytes, report lines)"""
    shops, deals, rare = x023_tables(x23)
    shops = [list(lists[k]) if k in lists else shops[k] for k in range(ROWS)]
    changed = sorted(k for k in lists)
    x, rep = pack(x23, shops, deals, rare, label or f'{tag} X023')
    return x, rep + [f'{label or tag + " X023"}: lists given: ' + ', '.join(f'{shop_name(k)} ({len(lists[k])})' for k in changed)]


def load(path, tag):
    """the workbook's lists for TAG ({} when it has none), problems raised"""
    if not os.path.isfile(path): raise Problem(f'the shop inventories workbook {path} is not there')
    try:
        lists, problems = read_workbook(path, (tag,))
    except (OSError, KeyError, ValueError, zipfile.BadZipFile, ET.ParseError) as e:
        raise Problem(f'{path} could not be read as a workbook ({e})')
    if problems: raise Problem(f'the shop inventories workbook {os.path.basename(path)}:\n  ' + '\n  '.join(problems))
    return lists.get(tag, {})


def main(argv):
    import argparse
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    c = sub.add_parser('check'); c.add_argument('workbook', help='the workbook, or - for none'); c.add_argument('--tag', action='append', choices=TAGS)
    c.add_argument('--set', action='append', default=[], help='an edit set\'s shop file (in load order; again for more)')
    c.add_argument('--merged', help='a merged tables folder: also the room of each bank, estimated from its tables')
    c.add_argument('--lists', action='store_true', help='every list\'s items too')
    x = sub.add_parser('x023', help='a build of X023 with the workbook\'s and the sets\' lists for TAG (the Definitive S3\'s step)')
    x.add_argument('workbook', help='the workbook, or - for none'); x.add_argument('module'); x.add_argument('out')
    x.add_argument('--tag', default='S3', choices=TAGS)
    x.add_argument('--set', action='append', default=[], help='an edit set\'s shop file (in load order; again for more)')
    a = ap.parse_args(argv)
    wb = None if a.workbook == '-' else a.workbook
    if a.cmd == 'check':
        lists, notes, problems = combine(wb, a.set, tuple(a.tag or TAGS))
        if a.merged and not problems:
            try: rows = merged_rows(a.merged)
            except OSError as e: rows = None; print(f'note: no room estimate ({e})')
            for tag in (rows and (a.tag or TAGS)) or ():
                need, p = room_need(tag, lists.get(tag, {}), *rows)
                print(f'{tag}: about {need:,} of {room():,} bytes (lists, deals and rare items; an estimate from the tables)')
                if p: problems.append(p)
        for n in notes: print('note:', n)
        for tag, ls in lists.items():
            n = sum(len(v) for v in ls.values())
            print(f'{tag}: {len(ls)} lists, {n} items, the longest {max((len(v) for v in ls.values()), default=0)} '
                  f'(at most {MAX_ITEMS}); {sum(4 * (len(v) + 1) for v in ls.values()):,} bytes of the lists named')
            for k, v in sorted(ls.items()) if a.lists else ():
                print(f'  {shop_name(k):10s} {len(v):3d}  ' + ' '.join(f'{i:03X}' for i in v))
        for p in problems: print('PROBLEM:', p)
        return 1 if problems else 0
    x23 = open(a.module, 'rb').read()
    try:
        lists, notes = load_all(wb, a.set, a.tag)
        if lists:
            new, rep = apply(x23, a.tag, lists)
            rep = rep + [f'note: {n}' for n in notes]
        else:
            new, rep = x23, [f'X023 ({a.tag}): no {a.tag} lists given: kept as it is']
    except Problem as e:
        print(e, file=sys.stderr); return 1
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    open(a.out, 'wb').write(new)
    print('\n'.join(rep))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
