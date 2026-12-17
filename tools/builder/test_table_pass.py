"""Tests for the edit sets' item changes in builds (16 Dec 2026, tools/data/table_pass.py; the lead's conditions for option A):
python -I tools/builder/test_table_pass.py (prints OK).
- no set, or an empty set: X002 and the banks' item rows are the same bytes as main's code gives (banks_build.item_rows as
  it was: the discs' rows through wide_weapon_special)
- one changed price is in the X002 record, and only the cells a set changes are written; a later set's value wins, noted
- the place comes from the build's map: x002_item_row's literal. SYNTHETIC: S3's own X002 (Work/S3/X002.BIN) with a map
  written here (the relinked region of a Standalone's build), and a copy whose function and table were moved, which the
  pass must follow; a map without the function, or with the table inside the code region, is refused
- what a build can't apply (another table, a name, a scenario's own value, a new entry, a value outside its column's
  range) is refused by name, on the set, in the plan (recipes.edit_set_issues); a set of item changes is built in
(17 Dec 2026, the lead's review) also: the banks' X002 step end to end (banks_build.x002_bank); a blank row with any id is not
read; a player mod without the x-edit-set mark is refused by the editor; CONTENTS.txt calls a built set built in; a Scenario 3
image's --file arguments give one X002 with an earlier step's (Revised Soundtrack's) bytes and the item changes.
The sets are made by the editor's own code (tools/editor/data_api.py) in a temporary builder data folder."""
import os, sys, json, shutil, struct, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
TMP = tempfile.mkdtemp(prefix='table_pass_')
os.environ['SF3SYNC_BUILDER_DATA'] = TMP
os.environ.pop('SF3_TABLE_SETS', None)
os.environ['BANKS_OPT_FLAGS'] = '-DOPT_EXTENDED_SPECIALS=1'     # (an S1 bank's build has it: campaign-s1 needs it; wide_weapon_special)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'data'), os.path.join(ROOT, 'tools', 'decomp'), os.path.join(ROOT, 'tools', 'editor')]
import app_paths, catalog, recipes
import table_pass as TP
import data_api
import banks_build

MAP = ('X002: SYNTHETIC map for the test (the region 0602A3F8-0602D38C, 12180 bytes; the code ends at 0602D19C)\n'
       'islands: 0602A834-0602A840 data\n'
       '0602BC48 -> {at:08X}     24 bytes\n')
try:
    X02 = open(os.path.join(app_paths.WORK, 'S3', 'X002.BIN'), 'rb').read()
    T0, ROW = 0x0602D54C - TP.X002_BASE, 24
    rec = lambda x, i, base=T0: x[base + ROW * i:base + ROW * (i + 1)]
    m0 = MAP.format(at=0x0602BC48)
    assert TP.x002_place(X02, m0) == 0x0602D54C

    d = data_api.Data(app_paths.WORK)
    def new_set(name, edits, table='items'):
        d.set_action({'action': 'new', 'name': name}); sid = d.current()
        if edits:
            r = d.save({'table': table, 'set': sid, 'edits': edits})
            assert not r['problems'], r['problems']
        return sid, os.path.join(d.set_dir(sid), 'tables')
    _, empty = new_set('Empty', None)
    _, sa = new_set('Price A', {'0x004': {'price': '210'}, '0x12C': {'price': '77'}})
    _, sb = new_set('Price B', {'0x004': {'price': '220', 'attack': '9'}})

    # 1. no set, an empty set: the same bytes (X002; the banks' rows as main's item_rows made them)
    assert TP.apply_x002(X02, m0, []) == (X02, []) and TP.apply_x002(X02, m0, [empty]) == (X02, [])
    reg = json.load(open(os.path.join(ROOT, 'data', 'registry', 'items.json'), encoding='utf-8'))
    main_rows = bytearray(24 * banks_build.ITEM_ROWS_N)               # (main's item_rows, as it was before the pass)
    for it in reg['items']:
        i = int(it['id'], 16)
        if not banks_build.ITEM_FIRST <= i < banks_build.ITEM_FIRST + banks_build.ITEM_ROWS_N: continue
        src = reg['sources'][it['from']]['rows']
        x = open(os.path.join(banks_build.WORK, it['from'], src['file']), 'rb').read()
        o = int(src['addr'], 16) - int(src['base'], 16) + 24 * int(it['record'], 16)
        main_rows[24 * (i - banks_build.ITEM_FIRST):24 * (i - banks_build.ITEM_FIRST) + 24] = banks_build.wide_weapon_special(x[o:o + 24], it['from'])
    assert banks_build.item_rows() == bytes(main_rows)
    os.environ['SF3_TABLE_SETS'] = empty
    assert banks_build.item_rows() == bytes(main_rows)

    # 2. the price in the record; only the cells the sets change; the later set wins, noted
    new, rep = TP.apply_x002(X02, m0, [sa, sb])
    assert struct.unpack_from('>H', new, T0 + ROW * 4)[0] == 220 and rec(new, 4)[6] == 9, rec(new, 4).hex()
    diff = [k for k in range(len(X02)) if X02[k] != new[k]]
    assert diff == [T0 + ROW * 4 + k for k in (0, 1, 6) if X02[T0 + ROW * 4 + k] != new[T0 + ROW * 4 + k]], diff
    assert any('Price B: items 0x004 price: replaces the value of Price A' in x for x in rep), rep
    os.environ['SF3_TABLE_SETS'] = sa
    rows = banks_build.item_rows()
    assert struct.unpack_from('>H', rows, 0)[0] == 77 and rows[2:] == main_rows[2:], 'the bank row 0x12C: its price only'
    os.environ.pop('SF3_TABLE_SETS')

    # 2b. (17 Dec 2026, the lead's review) the banks' X002 step end to end (banks_build.x002_bank, as the build calls it):
    # S3's X002 with the SYNTHETIC map's region, the rows' place nops as the relink leaves it. No set and an empty set: the
    # rows main's step put there and nothing else; with sets: the bank row's price and the table's cells, nothing more
    lo, hi, end = 0x0602A3F8, banks_build.ITEM_ROWS_END, 0x0602D19C
    at = banks_build.ITEM_ROWS_END - 24 * banks_build.ITEM_ROWS_N
    bare = bytearray(X02); bare[at - TP.X002_BASE:banks_build.ITEM_ROWS_END - TP.X002_BASE] = b'\x00\x09' * (12 * banks_build.ITEM_ROWS_N)
    main_x02 = bytearray(bare); main_x02[at - TP.X002_BASE:banks_build.ITEM_ROWS_END - TP.X002_BASE] = main_rows   # (main's step)
    for env in (None, empty):
        if env: os.environ['SF3_TABLE_SETS'] = env
        else: os.environ.pop('SF3_TABLE_SETS', None)
        rep = []
        got, got_at = banks_build.x002_bank(bytes(bare), m0, lo, hi, end, rep)
        assert got == main_x02 and got_at == at, f'the banks\' X002 with {env or "no set"}'
    os.environ['SF3_TABLE_SETS'] = os.pathsep.join((sa, sb))
    rep = []
    got, _ = banks_build.x002_bank(bytes(bare), m0, lo, hi, end, rep)
    os.environ.pop('SF3_TABLE_SETS')
    diff = [k for k in range(len(got)) if got[k] != main_x02[k]]
    want = [at - TP.X002_BASE + k for k in (0, 1) if main_x02[at - TP.X002_BASE + k] != got[at - TP.X002_BASE + k]] + \
           [T0 + ROW * 4 + k for k in (0, 1, 6) if main_x02[T0 + ROW * 4 + k] != got[T0 + ROW * 4 + k]]
    assert sorted(diff) == sorted(want) and want, (diff, want)
    assert struct.unpack_from('>H', got, at - TP.X002_BASE)[0] == 77 and struct.unpack_from('>H', got, T0 + ROW * 4)[0] == 220
    assert any('0x12C price 77' in x for x in rep) and any('0x004 price 220' in x for x in rep), rep

    # 3. the place from the map: a copy with x002_item_row and the table moved is followed; refusals
    moved = bytearray(X02)
    fn, at, tab = 0x0602BC48 - TP.X002_BASE, 0x0602B100, 0x0602D54C + 10 * ROW    # (10 rows on: the file has no room for a table apart)
    moved[at - TP.X002_BASE:at - TP.X002_BASE + 24] = X02[fn:fn + 24]
    struct.pack_into('>I', moved, at - TP.X002_BASE + 20, tab)          # (its literal: the table's new place)
    moved[tab - TP.X002_BASE:tab - TP.X002_BASE + 300 * ROW] = X02[T0:T0 + 300 * ROW]
    m1 = MAP.format(at=at)
    assert TP.x002_place(bytes(moved), m1) == tab
    new1, _ = TP.apply_x002(bytes(moved), m1, [sb])
    assert struct.unpack_from('>H', new1, tab - TP.X002_BASE + ROW * 4)[0] == 220
    assert rec(new1, 4) == rec(moved, 4), 'nothing written at the disc\'s place'
    for bad_map, why in ((m0.replace('0602BC48 ->', '0602BC4C ->'), 'doesn\'t name x002_item_row'),
                         (m0.replace('0602D38C', '0602F200'), 'can\'t be found')):
        try: TP.apply_x002(X02, bad_map, [sb]); raise AssertionError('not refused: ' + why)
        except TP.Problem as e: assert why in str(e), e

    # 4. what a build can't apply, by name; ranges from the columns
    os.makedirs(os.path.join(TMP, 'hand', 'tables'))
    open(os.path.join(TMP, 'hand', 'mod.json'), 'w').write('{"name": "By hand"}')
    open(os.path.join(TMP, 'hand', 'tables', 'items.csv'), 'w').write(
        'sf3sync_id,price,description,price@S1,attack,note\n0x004,70000,,,,\n0x005,,New words,,,\n0x006,,,90,,\n0x150,,,,3,\n')
    open(os.path.join(TMP, 'hand', 'tables', 'spells.csv'), 'w').write('sf3sync_id,mp,note\n0x01,3,\n')
    probs = '\n'.join(TP.scan([os.path.join(TMP, 'hand', 'tables')])[0])
    for want in ('By hand: the spells changes are not applied in builds yet', 'items 0x004 price: 70000 out of range 0..65535',
                 'items 0x005 description: names and descriptions are not applied in builds yet',
                 'items 0x006 price@S1: a scenario\'s own value is not applied in builds yet',
                 'items 0x150: new entries are not applied in builds yet'):
        assert want in probs, (want, probs)
    try: TP.apply_x002(X02, m0, [os.path.join(TMP, 'hand', 'tables')]); raise AssertionError('not refused')
    except TP.Problem as e: assert '70000 out of range' in str(e)
    # (17 Dec 2026, the lead's review) a row with no cells is not read, whatever its id: no traceback, the other rows applied
    os.makedirs(os.path.join(TMP, 'blank', 'tables'))
    open(os.path.join(TMP, 'blank', 'tables', 'items.csv'), 'w').write('sf3sync_id,price,note\nzz,,a blank row\n0x004,230,\n')
    assert not TP.scan([os.path.join(TMP, 'blank', 'tables')])[0]
    nb, _ = TP.apply_x002(X02, m0, [os.path.join(TMP, 'blank', 'tables')])
    assert struct.unpack_from('>H', nb, T0 + ROW * 4)[0] == 230
    assert TP.bank_rows(main_rows, [os.path.join(TMP, 'blank', 'tables')])[0] == bytes(main_rows)
    # (17 Dec 2026, the lead's review) a player mod without the editor's mark (x-edit-set) is never written, renamed,
    # copied, moved or read as an edit set by the editor
    shutil.copytree(os.path.join(TMP, 'hand'), os.path.join(d.mods_dir, 'hand'))       # (a player mod made by hand, beside the sets)
    hand = os.path.join(d.mods_dir, 'hand')
    before = {f: open(os.path.join(hand, *f.split('/')), 'rb').read() for f in ('mod.json', 'tables/items.csv', 'tables/spells.csv')}
    for call in (lambda: d.save({'table': 'items', 'set': 'hand', 'edits': {'0x004': {'price': '5'}}}),
                 lambda: d.save({'table': 'shop_lists', 'set': 'hand', 'edits': {}}),
                 lambda: d.set_action({'action': 'rename', 'id': 'hand', 'name': 'X'}),
                 lambda: d.set_action({'action': 'copy', 'id': 'hand'}),
                 lambda: d.set_action({'action': 'delete', 'id': 'hand'}),
                 lambda: d.set_action({'action': 'use', 'id': 'hand'}),
                 lambda: d.table('items', 'hand')):
        try: call(); raise AssertionError('not refused')
        except ValueError as e: assert 'didn\'t make' in str(e), e
    assert before == {f: open(os.path.join(hand, *f.split('/')), 'rb').read() for f in before}, 'the mod was changed'
    assert 'hand' not in [x['id'] for x in d.sets()] and not [n for n in os.listdir(d.mods_dir) if n.startswith('hand') and n != 'hand']
    shutil.rmtree(hand)                                                                   # (the plan below lists the sets only)

    # 5. the plan: item sets built in; a set with what a build can't apply refused on the set
    _, sn = new_set('Names', {'0x004': {'name': 'Big Knife'}})
    cat = catalog.load()
    ids = {m['name']: i for i, m in cat.items.items() if m.get('_user')}
    plan = {'on': [ids['Price B'], ids['Price A'], ids['Names']]}
    got = [os.path.normcase(os.path.abspath(q)) for q in recipes.table_env(plan, cat)[recipes.TABLE_ENV].split(os.pathsep)]
    assert got == [os.path.normcase(os.path.abspath(q)) for q in (sn, sa, sb)], got     # (the Mods step's order: load order, then name)
    assert not recipes.switchless_mods(plan), recipes.switchless_mods(plan)
    iss = recipes.edit_set_issues(plan, cat)
    assert [(x['item'], x['level']) for x in iss] == [(ids['Names'], 'bad')] and 'names and descriptions are not applied' in iss[0]['text'], iss

    # 5b. (17 Dec 2026, the lead's review) CONTENTS.txt (build_contents.reasons) on a Scenario 3 image's record: a set
    # whose changes the build wrote is in the image (not "switch-only: nothing of it is built in"), an empty set is not
    import build_contents
    assert cat.items['base'].get('recipe') in build_contents.SWITCH_ONLY_RECIPES
    rec = {'template': 'base', 'mods': [ids['Price B'], ids['Empty']], 'switches': [],
           'table_sets': [{'set': 'Price B', 'id': ids['Price B'], 'files': {}}]}
    why = build_contents.reasons(cat, rec)
    assert why[ids['Price B']][0] is True and 'built in' in why[ids['Price B']][1], why[ids['Price B']]
    assert why[ids['Empty']][0] is False and 'no table changes' in why[ids['Empty']][1], why[ids['Empty']]

    # 6. (17 Dec 2026, the lead's review) a Scenario 3 image's arguments: the pass reads the X002 an earlier step gives
    # (Revised Soundtrack's --file) and takes its place, so decomp_image.py (the last argument a name has wins) gets one X002
    # with the songs and the prices; without such a step it adds its own; without a set nothing
    import subprocess
    class Job:
        def say(self, *a, **k): pass
        def run(self, cmd, cwd=None): return subprocess.call(cmd, cwd=cwd, stdout=subprocess.DEVNULL)
    mods, work = os.path.join(TMP, 'modules'), os.path.join(TMP, 'work')
    os.makedirs(mods)
    open(os.path.join(mods, 'X002.BIN'), 'wb').write(X02)
    open(os.path.join(mods, 'X002.BIN.map'), 'w').write(m0)
    snd = bytearray(X02); snd[0x200] ^= 0xFF                             # (a stand-in for the songs: a byte outside the table)
    os.makedirs(os.path.join(TMP, 'snd')); open(os.path.join(TMP, 'snd', 'X002.BIN'), 'wb').write(snd)
    pb = {'on': [ids['Price B']]}
    extra = ['--modules', mods, '--file', 'EFFECT.BIN=' + os.path.join(TMP, 'e'), '--file', 'X002.BIN=' + os.path.join(TMP, 'snd', 'X002.BIN')]
    args = extra + recipes.table_pass_step(Job(), pb, work, extra)
    x002 = [a for o, a in zip(args, args[1:]) if o in ('--file', '--bigger') and a.upper().startswith('X002.BIN=')]
    assert x002 == ['X002.BIN=' + os.path.join(work, 'tables', 'X002.BIN')], args
    got = open(recipes.given_file(args, 'X002.BIN')[1], 'rb').read()
    assert got[0x200] == snd[0x200] and struct.unpack_from('>H', got, T0 + ROW * 4)[0] == 220, 'the songs and the price in one X002'
    assert [k for k in range(len(X02)) if got[k] != X02[k]] == [0x200] + [T0 + ROW * 4 + k for k in (0, 1, 6) if X02[T0 + ROW * 4 + k] != got[T0 + ROW * 4 + k]]
    extra = ['--modules', mods]
    assert recipes.table_pass_step(Job(), pb, work, extra) == ['--file', 'X002.BIN=' + os.path.join(work, 'tables', 'X002.BIN')]
    assert recipes.table_pass_step(Job(), {'on': []}, work, extra) == []
    assert recipes.given_file(['--file', 'x002.bin=a', '--bigger', 'X002.BIN=b', '--file', 'X002.BIN=c'], 'X002.BIN') == (3, 'b'), \
        'as decomp_image.py: --bigger after every --file'
    print('OK')
finally:
    shutil.rmtree(TMP, ignore_errors=True)
