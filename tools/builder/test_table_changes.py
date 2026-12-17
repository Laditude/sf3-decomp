"""Tests for the mod file action "changes" (16 Dec 2026, the data editor's edit sets: docs/BUILDER_MODS.md; the lead's list):
python -I tools/builder/test_table_changes.py (prints OK).
- the catalog takes a table's override rows (tables/<table>.csv) and refuses "changes" for anything but tables, unknown
  columns, derived (info) columns and the disc's own id
- tools/data/merge.py applies data/overrides, then the sets in the Mods step's load order: a later value wins, a note says
  whose it replaced (apply_sets)
- the Mods step shows the same cells as notes before the build (recipes.table_notes); a set of item changes is built in
  (tools/data/table_pass.py; its own test: test_table_pass.py)
The sets are made by the editor's own code (tools/editor/data_api.py) in a temporary builder data folder."""
import os, sys, json, shutil, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
TMP = tempfile.mkdtemp(prefix='table_changes_')
os.environ['SF3SYNC_BUILDER_DATA'] = TMP
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'data'), os.path.join(ROOT, 'tools', 'editor')]
import app_paths, catalog, recipes
import merge
from common import read_csv
import data_api

try:
    d = data_api.Data(app_paths.WORK)
    sets = {}
    for name, price in (('Prices A', 210), ('Prices B', 220)):
        d.set_action({'action': 'new', 'name': name}); sets[name] = d.current()
        r = d.save({'table': 'items', 'set': sets[name], 'edits': {'0x004': {'price': str(price)}}})
        assert not r['problems'], r['problems']
    m = d.manifest(sets['Prices A'])
    assert [(f['path'], f['category'], f['action']) for f in m['files']] == [('tables/items.csv', 'tables', 'changes')], m['files']

    # 1. the catalog: the editor's sets load; bad "changes" files are refused
    def bad_set(slug, files, head):
        dd = os.path.join(app_paths.USER_MODS, slug)
        os.makedirs(os.path.join(dd, 'tables'))
        mm = dict(m, id='edits-' + slug, name=slug, files=files)
        json.dump(mm, open(os.path.join(dd, 'mod.json'), 'w', encoding='utf-8'))
        for f in files:
            os.makedirs(os.path.dirname(os.path.join(dd, f['path'])), exist_ok=True)
            open(os.path.join(dd, f['path']), 'w', encoding='utf-8').write(','.join(head) + '\n')
    bad_set('bad-columns', [dict(m['files'][0])], ['sf3sync_id', 'type_name', 'nosuch', 'id', 'price@S9'])
    bad_set('bad-category', [dict(m['files'][0], path='text/items.csv', category='text')], ['sf3sync_id'])
    bad_set('bad-table', [dict(m['files'][0], path='tables/nosuch.csv')], ['sf3sync_id'])
    cat = catalog.load()
    probs = '\n'.join(cat.problems)
    assert not [p for p in cat.problems if 'prices-' in p], probs
    for want in ('bad-columns/mod.json: files: tables/items.csv: type_name is derived from other columns (info)',
                 'bad-columns/mod.json: files: tables/items.csv: nosuch is not a column of items',
                 'bad-columns/mod.json: files: tables/items.csv: id is the disc\'s own id',
                 'bad-columns/mod.json: files: tables/items.csv: price@S9 is not a column of items',
                 'bad-category/mod.json: files: text/items.csv: the action changes is for tables only',
                 'bad-table/mod.json: files: tables/nosuch.csv: nosuch is not one of the merged tables'):
        assert want in probs, (want, probs)
    assert catalog.check_manifest(dict(m, files=[dict(m['files'][0], action='edits')]), catalog.option_names(), None, False) == \
        ['files: tables/items.csv: action is replaces, adds or changes']

    # 2. the order: data/overrides, then the sets in load order; the later value wins, with a note
    head, rows = read_csv(os.path.join(app_paths.WORK, 'data', 'merged', 'items.csv'))
    merged = type('M', (), {'out': {'items': (head, rows)}})()
    proj = os.path.join(TMP, 'overrides')
    os.makedirs(proj)
    open(os.path.join(proj, 'items.csv'), 'w', encoding='utf-8').write('sf3sync_id,price,note\n0x004,100,\n')
    touched = {}
    merge.apply_overrides(merged, proj, touched=touched)
    notes = merge.apply_sets(merged, [(n, os.path.join(d.set_dir(sets[n]), 'tables')) for n in ('Prices A', 'Prices B')], touched)
    row = next(r for r in rows if merge.id_key(r['sf3sync_id']) == merge.id_key('0x004'))
    assert row['price'] == '220', row['price']
    assert 'Prices A: items 0x004 price: replaces the value of data/overrides' in notes, notes
    assert 'Prices B: items 0x004 price: replaces the value of Prices A' in notes, notes

    # 3. the Mods step: the same cell named before the build, in load order; a set of item changes is built in (test_table_pass.py)
    ids = {mm['name']: i for i, mm in cat.items.items() if mm.get('_user')}
    plan = {'on': [ids['Prices B'], ids['Prices A']]}
    assert [n for n, _ in recipes.table_sets(plan, cat)] == ['Prices A', 'Prices B']
    t = [x['text'] for x in recipes.table_notes(plan, cat)]
    assert t == ['Edit sets: items 0x004 price: Prices B replaces the value of Prices A'], t
    assert not recipes.switchless_mods(plan) and not recipes.edit_set_issues(plan, cat), 'item prices are built in'
    print('OK')
finally:
    shutil.rmtree(TMP, ignore_errors=True)
