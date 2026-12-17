"""Tests for the data editor's edit sets' shop lists in builds (16 Dec 2026, docs/DATA_EDITOR.md; the lead's conditions):
python -I tools/builder/test_shop_sets.py (prints OK).
- no workbook and no set, or an empty set: X023 byte-identical (banks_build.shop_lists_x023, the banks' step; shop_inventory.py
  x023, the Scenario 3 image's step)
- a set's lists are laid out; a later set's list replaces an earlier one, and the build's report says so
- a set over a bank's room is refused before the build, with the bytes over (shop_inventory.room_need: the editor's figure too),
  by the plan (shop_problems) and the build's first step (shop_check: shop_inventory.py check --merged); no room estimate
  without a set; a stale row of a set's file is kept when the set is saved again
- recipes: the ticked sets in the Mods step's order, only with Extended shop lists on; a set of shop lists only isn't refused as
  a mod the builder can't build in. The sets are made by the editor's own code (tools/editor/data_api.py) in a temporary
  builder data folder; S3's X023 is the disc's (Work/S3/X023.BIN)"""
import os, sys, shutil, struct, tempfile, subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
TMP = tempfile.mkdtemp(prefix='shop_sets_')
os.environ['SF3SYNC_BUILDER_DATA'] = TMP                 # (the sets go in a data folder of the test's own)
for k in ('SF3_SHOP_INVENTORIES', 'SF3_SHOP_SETS'): os.environ.pop(k, None)
sys.path[:0] = [HERE, os.path.join(ROOT, 'tools', 'data'), os.path.join(ROOT, 'tools', 'decomp'), os.path.join(ROOT, 'tools', 'editor')]
import app_paths, catalog, recipes
import shop_inventory as SI
import data_api
import banks_build

try:
    assert os.path.normcase(app_paths.DATA_DIR) == os.path.normcase(TMP), app_paths.DATA_DIR
    X23 = open(os.path.join(app_paths.WORK, 'S3', 'X023.BIN'), 'rb').read()
    TOOL = os.path.join(ROOT, 'tools', 'data', 'shop_inventory.py')
    PLACE = lambda x: x[SI.PLACE_A[0] - 0x06078000:SI.PLACE_A[1] - 0x06078000]

    def x023(*args):
        out = os.path.join(TMP, 'out.bin')
        if os.path.isfile(out): os.remove(out)
        r = subprocess.run([sys.executable, '-I', TOOL, 'x023', *args[:1], os.path.join(app_paths.WORK, 'S3', 'X023.BIN'), out,
                            '--tag', 'S3', *args[1:]], capture_output=True, text=True)
        assert r.returncode == 0, r.stdout + r.stderr
        return open(out, 'rb').read(), r.stdout

    # the editor makes three sets: an empty one, two with S3's Weapons 6 (list 6) and one with Items 101 too
    d = data_api.Data(app_paths.WORK)
    d.set_action({'action': 'new', 'name': 'Empty'}); empty = d.current()
    d.set_action({'action': 'new', 'name': 'Shops A'}); a = d.current()
    r = d.save({'table': 'shop_lists', 'set': a, 'edits': {'S3/6': {'items': '0x003 0x004'}, 'S3/22': {'items': '0x081'}}})
    assert not r['problems'], r['problems']
    d.set_action({'action': 'new', 'name': 'Shops B'}); b = d.current()
    assert not d.save({'table': 'shop_lists', 'set': b, 'edits': {'S3/6': {'items': '0x005'}}})['problems']
    fa, fb = (os.path.join(d.set_dir(s), 'tables', 'shop_inventories.csv') for s in (a, b))
    assert os.path.isfile(fa) and os.path.isfile(fb) and not os.path.isfile(d.table_file(empty, 'shop_lists'))
    assert d.manifest(a).get('needs_extensions') == ['extended-shop-lists'] and not d.manifest(empty).get('needs_extensions')
    open(os.path.join(TMP, 'empty.csv'), 'w', encoding='utf-8', newline='').write('scenario,shop,items,note\r\n')

    # 1. byte-identical: no workbook and no set; an empty set's file; a set with no S3 list
    rep = []
    assert banks_build.shop_lists_x023(X23, 'S3', rep) == X23 and not rep
    os.environ['SF3_SHOP_SETS'] = os.path.join(TMP, 'empty.csv')
    assert banks_build.shop_lists_x023(X23, 'S3', rep) == X23 and 'kept' in rep[-1], rep
    os.environ['SF3_SHOP_SETS'] = fa
    assert banks_build.shop_lists_x023(X23, 'S1', rep) == X23 and 'no S1 lists' in rep[-1], rep
    assert x023('-')[0] == X23 and x023('-', '--set', os.path.join(TMP, 'empty.csv'))[0] == X23

    # 2. laid out: Shops A alone; then A and B (B's Weapons 6 replaces A's, A's Items 101 stays), noted in the report
    one, _ = x023('-', '--set', fa)
    two, out = x023('-', '--set', fa, '--set', fb)
    rep = []
    os.environ['SF3_SHOP_SETS'] = os.pathsep.join((fa, fb))
    assert banks_build.shop_lists_x023(X23, 'S3', rep) == two, 'the banks\' step and the image\'s step agree'
    assert any('Shops B replaces the list of Shops A' in x for x in rep) and 'Shops B replaces the list of Shops A' in out, (rep, out)
    os.environ.pop('SF3_SHOP_SETS')
    words = lambda x: [struct.unpack_from('>I', x, o)[0] for o in range(0, len(x), 4)]
    for x, w6 in ((one, [3, 4, 0]), (two, [5, 0])):
        p = PLACE(x)
        assert p != PLACE(X23) and any(words(p)[i:i + len(w6)] == w6 for i in range(len(p) // 4)), 'Weapons 6\'s list is laid out'
        assert any(words(p)[i:i + 2] == [0x81, 0] for i in range(len(p) // 4)), 'Items 101\'s list is laid out'

    # 3. the room: a set past a bank's room is refused before the build, the bytes over named; the editor counts the same
    rows = SI.merged_rows(os.path.join(app_paths.WORK, 'data', 'merged'))
    need, p = SI.room_need('S3', {}, *rows)
    assert p is None and 0 < need < SI.room()
    assert d.shop_room('S3') + sum(4 * (len(r['items'].split()) + 1) for r in {r['items']: r for r in rows[0] if r['scenario'] == 'S3'}.values()) == need
    big = {k: list(range(1 + k, 64 + k)) for k in range(30)}
    need, p = SI.room_need('S3', big, *rows)
    assert need > SI.room() and f'{need - SI.room():,} over' in p and '63 items' in p, p
    r = d.save({'table': 'shop_lists', 'set': b, 'edits': {f'S3/{k}': {'items': ' '.join(f'0x{i:03X}' for i in v if i != 0xFF)}
                                                          for k, v in big.items()}})
    assert any('over the 5,440 a bank has' in x and 'Nothing was saved' in x for x in r['problems']), r['problems']

    # 3b. (17 Dec 2026, the lead's review) a row of the set's file for a list the tables don't have (stale) is kept and
    # counted when the set is saved again, not a KeyError
    have = {int(x['sf3sync_id'].split('/')[1]) for x in d.shops(a)['rows'] if x['scenario'] == 'S1'}
    stale = next(k for k in range(SI.ROWS) if k not in have)
    with open(fa, 'a', encoding='utf-8', newline='') as f: f.write(f'S1,{SI.shop_name(stale)},0x001 0x002,\r\n')
    r = d.save({'table': 'shop_lists', 'set': a, 'edits': {'S3/6': {'items': '0x003 0x004 0x005'}}})
    assert not r['problems'] and r['edits'].get(f'S1/{stale}') == {'items': '0x001 0x002'}, r
    assert f'S1,{SI.shop_name(stale)},0x001 0x002' in open(fa, encoding='utf-8').read()
    r = d.save({'table': 'shop_lists', 'set': a, 'edits': {'S3/6': {'items': '0x003 0x004'}}})       # (back as section 2 had it)
    assert not r['problems'], r

    # 4. recipes: the sets ticked, in the Mods step's order (load order, then name), only with Extended shop lists on
    cat = catalog.load()
    ids = {m['name']: i for i, m in cat.items.items() if m.get('_user')}
    assert {'Empty', 'Shops A', 'Shops B'} <= set(ids), ids
    plan = {'on': [ids['Shops B'], ids['Shops A'], ids['Empty']]}
    assert recipes.shop_inventories(plan) == {recipes.SHOP_ENV: '', recipes.SHOP_SETS_ENV: ''}, 'off without the Extension'
    plan['on'].append(recipes.SHOP_ITEM)
    assert [n for n, _ in recipes.shop_sets(plan, cat)] == ['Shops A', 'Shops B']
    assert recipes.shop_inventories(plan)[recipes.SHOP_SETS_ENV] == os.pathsep.join((fa, fb))
    assert recipes.edit_set_ids(plan, cat) == {ids['Shops A'], ids['Shops B'], ids['Empty']}, 'the empty set too (its mark)'
    assert not recipes.switchless_mods(plan), 'an empty edit set is not refused'
    assert not recipes.switchless_mods({'on': [ids['Shops A'], ids['Shops B']]}), 'a set of shop lists is built in'
    notes = recipes.shop_notes(plan)
    assert len(notes) == 1 and notes[0]['level'] == 'warn' and 'S3 Weapons 6' in notes[0]['text'], notes
    assert not recipes.shop_problems(plan, ('S1', 'S2', 'S3'))

    # 5. (17 Dec 2026, the lead's review) the build's own checks refuse a set past a bank's room before the build: the plan
    # (shop_problems: combine, then room_need on the merged tables) and the build's first step (shop_check: shop_inventory.py
    # check --set --merged, which stops the job). The set is written by hand: the editor won't save it. Without a set (the
    # workbook alone, or nothing) no room estimate runs, as on main
    d.set_action({'action': 'new', 'name': 'Too big'}); tb = d.current()
    os.makedirs(os.path.dirname(d.table_file(tb, 'shop_lists')), exist_ok=True)
    with open(d.table_file(tb, 'shop_lists'), 'w', encoding='utf-8', newline='') as f:
        f.write('scenario,shop,items,note\r\n' + ''.join(f'S3,{SI.shop_name(k)},{" ".join(f"0x{i:03X}" for i in v)},\r\n' for k, v in big.items()))
    d.refresh_manifest(tb)
    cat = catalog.load()
    tid = next(i for i, m in cat.items.items() if m.get('_user') and m['name'] == 'Too big')
    pt = {'on': [tid, recipes.SHOP_ITEM]}
    probs = recipes.shop_problems(pt, ('S3',))
    assert len(probs) == 1 and 'over the 5,440 a bank has' in probs[0] and probs[0].startswith('Shop lists: '), probs
    class Job:
        said = []
        def say(self, text): self.said.append(text)
        def run(self, cmd, cwd=None):
            self.cmd = cmd
            return subprocess.run(cmd, cwd=cwd, capture_output=True).returncode
    j = Job()
    try: recipes.shop_check(j, pt, ('S3',)); raise AssertionError('shop_check let it through')
    except recipes.Failed: pass
    assert '--set' in j.cmd and '--merged' in j.cmd, j.cmd
    j = Job(); recipes.shop_check(j, plan, ('S1', 'S2', 'S3'))
    assert '--merged' in j.cmd, 'the sets that fit pass the same check'
    j = Job(); recipes.shop_check(j, {'on': [recipes.SHOP_ITEM]}, ('S3',))
    assert not hasattr(j, 'cmd'), 'no workbook and no set: nothing runs'
    print('OK')
finally:
    shutil.rmtree(TMP, ignore_errors=True)
