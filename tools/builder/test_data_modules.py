"""The data editor and the Monsters page in one editor server (17 Dec 2026, the lead's review of data-editor-1):
python -I tools/builder/test_data_modules.py (prints OK).
tools/data has extract, items, mpd and monsters; tools/port has extract, items and mpd; tools/monsters has monsters. The
editor server (tools/editor/server.py) puts tools/port on sys.path, and its Monsters page imports monsters (tools/monsters)
and mixbank with tools/monsters and tools/port first. The data editor (tools/editor/data_api.py) loads tools/data's modules
under their own names (sf3data__<name>). Both orders, each in a fresh interpreter, as the server does them:
- the Monsters page first, then the data editor's Items table and its merge (merge.tables() needs tools/data's extract)
- the data editor first, then the Monsters page (monlib must be tools/monsters' monsters, with Work)
and the plain names stay the other folders' (extract = tools/port's), tools/data is not left on sys.path."""
import os, sys, subprocess

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))

COMMON = r'''
import os, sys
ROOT = {root!r}
for p in ('tools/scenes', 'tools/disc', 'tools/text', 'tools/mpd', 'tools/port', 'emu'):      # (the editor server's start)
    sys.path.insert(0, os.path.join(ROOT, p))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'editor'))
def monsters_page():                                                   # (server.py's Monsters catalogue load, its imports)
    sys.path.insert(0, os.path.join(ROOT, 'tools', 'monsters')); sys.path.insert(0, os.path.join(ROOT, 'tools', 'port'))
    import monsters as monlib, mixbank
    assert os.path.dirname(os.path.abspath(monlib.__file__)) == os.path.join(ROOT, 'tools', 'monsters'), monlib.__file__
    assert hasattr(monlib, 'Work'), 'monlib.Work'
def data_editor():
    import data_api
    d = data_api.Data(data_api.app_paths.WORK)
    t = d.table('items')
    assert len(t['rows']) > 300, len(t['rows'])
    return data_api
def plain_names():
    import extract
    assert os.path.dirname(os.path.abspath(extract.__file__)) == os.path.join(ROOT, 'tools', 'port'), extract.__file__
    me = os.path.normcase(os.path.join(ROOT, 'tools', 'data'))
    assert not [q for q in sys.path if os.path.normcase(os.path.abspath(q or '.')) == me], 'tools/data left on sys.path'
'''
ORDERS = {'the Monsters page first': 'monsters_page(); data_editor(); plain_names(); monsters_page()',
          'the data editor first': 'data_editor(); monsters_page(); plain_names(); data_editor()'}

bad = []
for label, steps in ORDERS.items():
    code = COMMON.format(root=ROOT) + steps + "\nprint('fine')\n"
    r = subprocess.run([sys.executable, '-I', '-c', code], capture_output=True, text=True, cwd=ROOT, timeout=600)
    if r.returncode or 'fine' not in r.stdout: bad.append(f'{label}: exit {r.returncode}\n{r.stdout[-1500:]}{r.stderr[-3000:]}')
if bad: sys.exit('\n'.join(bad))
print('OK')
