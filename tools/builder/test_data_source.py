"""Which tables the data editor shows (17 Dec 2026, the lead: the data editor from the setup; docs/DATA_EDITOR.md):
python -I tools/builder/test_data_source.py (prints OK).
- the editor server's Work folder (--work, the developer's Work) when it has the merged tables: as before
- else the newest folder the builder made from the player's discs (<data folder>/from_disc/<key> with its .done), looked
  for again at each request; a folder without .done (a build making it) or without tables is not taken
- none: the tables say what to do; nothing is written
- the edit sets go in the builder's data folder either way
The builder's launcher (tools/builder/launch.py: ours, editor_port) was checked by hand on 17 Dec with two editors programs."""
import os, sys, time, shutil, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
TMP = tempfile.mkdtemp(prefix='data_source_')
os.environ['SF3SYNC_BUILDER_DATA'] = TMP
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'editor')]
import app_paths
import data_api

try:
    MERGED = os.path.join(app_paths.WORK, 'data', 'merged')
    NEED = ('items', 'shop_lists', 'shop_deals', 'shop_rare')

    def folder(key, age, done=True, tables=NEED):
        d = os.path.join(TMP, 'from_disc', key)
        os.makedirs(os.path.join(d, 'data', 'merged'))
        for t in tables: shutil.copy(os.path.join(MERGED, t + '.csv'), os.path.join(d, 'data', 'merged'))
        if done:
            open(os.path.join(d, '.done'), 'w').close()
            os.utime(os.path.join(d, '.done'), (time.time() - age, time.time() - age))
        return d

    # the developer's Work: as before
    dev = data_api.Data(app_paths.WORK)
    assert dev.source == 'work' and os.path.normcase(dev.merged_dir) == os.path.normcase(MERGED)

    # a player's install: no Work folder (the launcher passes --work '') and no tables yet
    pl = data_api.Data('')
    assert pl.source is None and pl.merged_dir is None and pl.count('items') is None
    try: pl.table('items', None); raise AssertionError('a table with no tables')
    except ValueError as e: assert 'No tables yet' in str(e) and 'make a build once' in str(e), e
    st = pl.state()
    assert st['source'] is None and st['merged'] is None and st['data_dir'] == TMP
    assert os.listdir(TMP) == [], 'nothing written'

    # the builder's folders: the newest with .done and tables; one being made (no .done) and one without tables are not taken
    old = folder('a' * 24, 3600)
    assert pl.source == 'builder' and pl.work == old, 'found at the next request'
    new = folder('b' * 24, 60)
    folder('c' * 24, 0, done=False)
    folder('d' * 24, 0, tables=('shop_lists',))
    assert pl.work == new and pl.merged_dir == os.path.join(new, 'data', 'merged')
    assert pl.count('items') == dev.count('items') and pl.table('items', None)['rows'] == dev.table('items', None)['rows']
    assert pl.shop_room('S3') == dev.shop_room('S3')

    # an edit set made there goes in the builder's data folder, as with the developer's Work
    pl.set_action({'action': 'new', 'name': 'Player'}); sid = pl.current()
    r = pl.save({'table': 'items', 'set': sid, 'edits': {'0x004': {'price': '220'}}})
    assert not r['problems'] and os.path.isfile(os.path.join(TMP, 'mods', sid, 'tables', 'items.csv'))
    assert pl.table('items', sid)['edits'] == {'0x004': {'price': '220'}}

    # the cache follows the folder: a newer build's tables are read, not the first folder's rows
    newer = folder('e' * 24, 0)
    with open(os.path.join(newer, 'data', 'merged', 'items.csv'), 'r+', encoding='utf-8', newline='') as f:
        text = f.read().replace('Bronze Knife', 'Bronze Knife X', 1); f.seek(0); f.write(text); f.truncate()
    assert pl.work == newer and any(r['name'] == 'Bronze Knife X' for r in pl.table('items', None)['rows'])
    assert dev.source == 'work', 'the developer\'s Work is still taken first'
    print('OK')
finally:
    shutil.rmtree(TMP, ignore_errors=True)
