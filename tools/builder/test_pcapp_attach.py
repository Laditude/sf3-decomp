"""The builder's side of the SF3PC attach contract (docs/BUILDER_GUIDE.md "The SF3PC attach contract"), proved against the STUB pcapp in
testdata/pcapp_stub (a test fixture, not SF3PC's real pcapp). python -I tools/builder/test_pcapp_attach.py (prints OK)"""
import os, sys, json, tempfile, http.client, threading

HERE = os.path.dirname(os.path.abspath(__file__))
STUB = os.path.join(HERE, 'testdata', 'pcapp_stub')
os.environ['SF3SYNC_BUILDER_DATA'] = tempfile.mkdtemp(prefix='sf3b_attach_')      # the settings of this test, not the player's
os.environ['SF3PC_INSTALLER'] = STUB
sys.path.insert(0, HERE)
import server, pickers

srv = server.serve(0)                              # attaches the stub
port = srv.server_address[1]
threading.Thread(target=srv.serve_forever, daemon=True).start()
import pcapp                                      # the stub, imported by the server from SF3PC_INSTALLER
assert os.path.dirname(os.path.abspath(pcapp.__file__)) == STUB


def req(method, path, body=None, token=True, headers=None, raw=False):
    c = http.client.HTTPConnection('127.0.0.1', port, timeout=60)
    h = {'Host': f'127.0.0.1:{port}'}
    if body is not None or method == 'POST': h['Content-Type'] = 'application/json'
    if token and method == 'POST': h[server.TOKEN_HEADER] = server.TOKEN
    h.update(headers or {})
    c.request(method, path, json.dumps(body if body is not None else {}) if method == 'POST' else None, h)
    r = c.getresponse(); data = r.read(); c.close()
    if raw: return r.status, data
    try: return r.status, json.loads(data)
    except ValueError: return r.status, data


# attach: called with version 1 and the contract's ctx fields
ctx = pcapp.CTX['ctx']
assert server.ATTACH_VERSION == 1 and ctx.version == 1
assert ctx.catalog is server.catalog and ctx.get_catalog is server.get_catalog and ctx.make_plan is server.make_plan
assert ctx.RUNNER is server.RUNNER and ctx.wording is server.wording and ctx.renames is server.renames and ctx.app_paths is server.app_paths
assert ctx.token == server.TOKEN and callable(ctx.shutdown)
st, s = req('GET', '/api/state')
assert st == 200 and s['platforms']['pc'] == {'available': True, 'version': 1, 'installed': False, 'install': None}, s['platforms']

# a route at /api/pc/ping, with (method, body, query, headers) -> (status, answer); an error in a route is a 500 that says what
st, a = req('GET', '/api/pc/ping?x=1')
assert st == 200 and a['pong'] and a['query'] == {'x': ['1']}, a
st, a = req('POST', '/api/pc/ping', {'k': 2})
assert st == 200 and pcapp.CALLS[-1][:3] == ('ping', 'POST', {'k': 2})
assert req('GET', '/api/pc/nothing')[0] == 404 and req('POST', '/api/pc/nothing', {})[0] == 404
st, a = req('POST', '/api/pc/boom', {})
assert st == 500 and 'stub boom' in a['error'], (st, a)

# /pc/ serves the stub's file, no listing, nothing outside the folder
st, d = req('GET', '/pc/js/main.js', raw=True)
assert st == 200 and b'export function mount' in d
assert req('GET', '/pc/manifest.json')[1] == {'contract': 1, 'mounts': {}}
assert req('GET', '/pc/')[0] == 404 and req('GET', '/pc/js')[0] == 404 and req('GET', '/pc/js/')[0] == 404
for bad in ('/pc/../secret_outside.txt', '/pc/js/../../secret_outside.txt', '/pc/%2e%2e/secret_outside.txt', '/pc/..%2fsecret_outside.txt',
            '/pc/..\\secret_outside.txt', '/pc/C:/Windows/win.ini', '/pc//C:/Windows/win.ini', '/pc/js/main.js%00.txt'):
    st, d = req('GET', bad, raw=True)
    assert st == 404 and b'secret' not in d, (bad, st)

# the plan, names and selection hooks run only with platform 'pc'; without it the builder's own code runs and the hooks are untouched
del pcapp.CALLS[:]
st, p = req('POST', '/api/plan', {'selection': {'template': 'definitive'}})
assert st == 200 and 'pc_stub_plan' not in p and 'can_build' in p and not pcapp.CALLS, (st, pcapp.CALLS)
st, p = req('POST', '/api/plan', {'selection': {'template': 'definitive'}, 'platform': 'saturn'})
assert 'pc_stub_plan' not in p and not pcapp.CALLS
st, p = req('POST', '/api/plan', {'selection': {'template': 'definitive'}, 'platform': 'pc'})
assert st == 200 and p['pc_stub_plan'] and p['catalog_ok'] and p['selection'] == {'template': 'definitive'}
assert pcapp.CALLS == [('plan', None, {'template': 'definitive'})], pcapp.CALLS       # p is None: the builder's make_plan is skipped
del pcapp.CALLS[:]
st, r = req('POST', '/api/rename', {'selection': {'template': 'definitive'}})
assert st == 200 and 'pc_stub_names' not in r and not pcapp.CALLS
st, r = req('POST', '/api/rename', {'selection': {'template': 'definitive'}, 'platform': 'pc'})
assert r.get('pc_stub_names') and pcapp.CALLS == [('names', {'template': 'definitive'})]
del pcapp.CALLS[:]
st, r = req('POST', '/api/settings', {'selection': {'template': 'definitive', 'platform': 'saturn'}})
assert st == 200 and r['selection']['platform'] == 'saturn' and not pcapp.CALLS             # the builder saved it itself
st, r = req('POST', '/api/settings', {'selection': {'template': 'definitive', 'platform': 'pc'}, 'platform': 'pc', 'output_dir': 'X:/out'})
assert pcapp.CALLS == [('save_selection', {'template': 'definitive', 'platform': 'pc'})], pcapp.CALLS
assert r['output_dir'] == 'X:/out' and r['selection']['platform'] == 'saturn', 'the PC selection is not in the builder\'s settings'
assert r['pc'] == {'profile': 'stub', 'selection': {'template': 'definitive', 'platform': 'pc'}}
# (10 Dec 2026) `platform` is the builder's own setting either way, so a reload opens on it; with the PC chosen it is 'pc' while the selection stays the Saturn's
assert r['platform'] == 'pc' and req('GET', '/api/state')[1]['settings']['platform'] == 'pc'
assert r['selection']['template'] == 'definitive' and not r['selection'].get('enabled_by_template'), 'the PC selection reached the builder'
st, r = req('POST', '/api/settings', {'platform': 'saturn'})
assert st == 200 and r['platform'] == 'saturn' and req('GET', '/api/state')[1]['settings']['platform'] == 'saturn'
st, r = req('POST', '/api/settings', {'platform': 'bogus'})
assert r['platform'] == 'saturn'                                  # only saturn or pc
del pcapp.CALLS[:]
# the page owns the platform switch (IA3): /api/pc/state carries the profile in use and its selection, which the page loads on entering PC
pcapp.STATE['installed'] = True
pcapp.PROFILE['selection'] = {'template': 'definitive', 'platform': 'pc', 'config_values': {'crt': 1}}
a = req('GET', '/api/pc/state')[1]
assert a['profile']['id'] == 'stub' and a['profile']['selection']['config_values'] == {'crt': 1} and a['selection'] == a['profile']['selection'], a
pcapp.STATE['installed'] = False
a = req('GET', '/api/pc/state')[1]
assert a['profile'] is None and a['selection']['config_values'] == {'crt': 1}, a      # before an install: the selection pcapp keeps (pcapp.json's)
del pcapp.CALLS[:]

# the overlay stays apart: own keys merged, over keys under `over`, the builder's own words untouched
st, w = req('GET', '/api/wording')
assert w['launcher.stub'] == 'own text' and w['over'] == {'stub.over_key': 'PC text'} and 'stub.over_key' not in w
assert w['slot.S1'] == server.wording.load()['slot.S1'] and 'over' not in server.wording.load()

# the token: index.html carries it; a POST without it (or a wrong one) is 403, nothing runs; a GET needs none
st, html = req('GET', '/', raw=True)
assert st == 200 and f'<meta name="sf3-token" content="{server.TOKEN}">'.encode() in html and html.index(b'sf3-token') < html.index(b'</head>')
assert b'sf3-token' not in open(os.path.join(server.app_paths.STATIC, 'index.html'), 'rb').read()
# (19 Dec 2026) the first picture is the loading cover, with the window's title and the cover's word already in it; main.js takes it away last
assert b'<title data-t="ui.nav.title">' + server.wording.t('ui.nav.title').encode() + b'</title>' in html
assert b'id="boot"' in html and b'data-t="ui.settings.loading">' + server.wording.t('ui.settings.loading').encode() + b'</span>' in html
del pcapp.CALLS[:]
for path in ('/api/plan', '/api/settings', '/api/pc/ping', '/api/job/cancel', '/api/build'):
    st, a = req('POST', path, {'selection': {}, 'platform': 'pc'}, token=False)
    assert st == 403 and 'error' in a, (path, st)
    st, a = req('POST', path, {'selection': {}, 'platform': 'pc'}, token=False, headers={server.TOKEN_HEADER: 'wrong'})
    assert st == 403, path
assert not pcapp.CALLS
# a refused POST on a kept-alive connection (HTTP/1.1) leaves the next request intact: its body was read (pgm1, 10 Dec 2026)
c = http.client.HTTPConnection('127.0.0.1', port, timeout=60)
c.request('POST', '/api/pc/ping', '{"x": 1}', {'Host': f'127.0.0.1:{port}', 'Content-Type': 'application/json'})
r = c.getresponse(); r.read(); assert r.status == 403
c.request('POST', '/api/pc/ping', '{}', {'Host': f'127.0.0.1:{port}', 'Content-Type': 'application/json', server.TOKEN_HEADER: server.TOKEN})
r = c.getresponse(); r.read(); assert r.status == 200, r.status
c.close()
# ctx.app_paths.theme_dir(): the game-look theme's folder (the manifest's dir), None with no theme
m = server.theme_manifest()
assert hasattr(ctx.app_paths, 'theme_dir') and ctx.app_paths.theme_dir() == (m.get('dir') if m.get('ready') else None)
assert ctx.app_paths.theme_dir('abc').endswith('abc')
assert req('GET', '/api/job')[0] == 200
st, a = req('POST', '/api/job/cancel', {})
assert st == 200

# pcapp's state: GET /api/pc/state and POST /api/pc/open-install carry `installed`; /api/state's platforms.pc follows it (the page's small
# Launch button shows by it, in static/js/build/view.js)
st, a = req('GET', '/api/pc/state')
assert st == 200 and a['installed'] is False and a['install'] is None
assert req('POST', '/api/pc/open-install', {'installed': True}) == (200, {'installed': True, 'install': None})
assert req('GET', '/api/pc/state')[1]['installed'] is True and req('GET', '/api/state')[1]['platforms']['pc']['installed'] is True
assert req('POST', '/api/pc/open-install', {'installed': True}, token=False)[0] == 403
assert req('POST', '/api/pc/open-install', {'installed': False})[1]['installed'] is False
_v = open(os.path.join(server.app_paths.STATIC, 'js', 'build', 'view.js'), encoding='utf-8').read()
assert 'store.refreshPc()' in _v
# (19 Dec 2026, the owner) Install is the PC's fifth step and its old address opens it; the unfinished sections are hidden on both platforms
_js = lambda *a: open(os.path.join(server.app_paths.STATIC, 'js', *a), encoding='utf-8').read()
assert "const STEP_ORDER = ['link', 'config', 'review', 'build', 'install', 'play'];" in _v and "staticPoint(el, 'tab.install')" in _v
assert "location.hash === '#install') return location.replace('#build/install')" in _js('router.js')
assert "UNFINISHED = ['characters', 'randomizer', 'patch', 'settings', 'play'];" in _js('platform.js')
# (c) the rows pcapp draws at config.pc are shown rows (keyboard, details window), and the mount gets the cursor row and a way to move it
_c = open(os.path.join(server.app_paths.STATIC, 'js', 'build', 'config.js'), encoding='utf-8').read()
assert "shownRows.push(...pcRows)" in _c and "selected: selKey, select:" in _c
# (f) the Build step's own title on PC
assert "isPC() ? 'ui.steps.launch_the_game'" in _v and server.wording.t('ui.steps.launch_the_game') == 'Launch the Game'

# the pick falls back to the hook when tkinter is missing; no hook: the clear message as before
real_tk = sys.modules.get('tkinter', 0)
sys.modules['tkinter'] = None                      # import tkinter raises ImportError
try:
    del pcapp.CALLS[:]
    st, r = req('POST', '/api/pick', {'kind': 'folder', 'start': 'D:/x', 'title': 'T'})
    assert r == {'path': 'C:/stub/folder'} and pcapp.CALLS == [('pick', 'folder', 'D:/x', 'T')], (r, pcapp.CALLS)
    st, r = req('POST', '/api/pick', {'kind': 'refuse'})
    assert r['path'] == '' and 'no dialog either' in r['error'], r            # the hook's own RuntimeError reaches the page
    pickers.set_hook(None)
    st, r = req('POST', '/api/pick', {'kind': 'folder'})
    assert r['path'] == '' and r['error'] == server.wording.t('msg.dialogs.no_file_dialog_on_this_computer'), r
    pickers.set_hook(pcapp_hook := server.PC['hooks']['pick'])
finally:
    if real_tk == 0: del sys.modules['tkinter']
    else: sys.modules['tkinter'] = real_tk

# a version pcapp refuses: the server runs as today, /api/state says so, the PC calls are refused cleanly
server.ATTACH_VERSION = 2
server.attach_pc()
assert server.PC['hooks'] is None and 'not 2' in server.PC['error'], server.PC
st, s = req('GET', '/api/state')
assert st == 200 and s['platforms']['pc']['available'] is False and 'not 2' in s['platforms']['pc']['error'] and s['catalog'], s['platforms']
st, p = req('POST', '/api/plan', {'selection': {'template': 'definitive'}, 'platform': 'pc'})
assert st == 409 and 'not 2' in p['error'], (st, p)
assert req('POST', '/api/plan', {'selection': {'template': 'definitive'}})[1]['can_build'] in (True, False)
assert req('GET', '/api/pc/ping')[0] == 404 and req('GET', '/pc/js/main.js')[0] == 404
assert 'over' not in req('GET', '/api/wording')[1]
assert pickers._hook is None
server.ATTACH_VERSION = 1

# an import that fails, and a pcapp whose attach has no routes: the same
sys.modules.pop('pcapp')
sys.path.remove(STUB)                              # only the empty folder can supply it now
empty = tempfile.mkdtemp(prefix='sf3b_nopcapp_')
os.environ['SF3PC_INSTALLER'] = empty
server.attach_pc()
assert server.PC['hooks'] is None and 'pcapp' in server.PC['error'], server.PC
os.environ['SF3PC_INSTALLER'] = ''
server.attach_pc()
assert server.PC == {'hooks': None, 'error': '', 'version': None}
assert req('GET', '/api/state')[1]['platforms']['pc'] == {'available': False, 'error': ''}

# the shutdown ctx field ends the server
os.environ['SF3PC_INSTALLER'] = STUB
sys.path.remove(empty)
server.attach_pc(shutdown=lambda: None)
assert server.PC['hooks'] and sys.modules['pcapp'].CTX['ctx'].shutdown() is None

srv.shutdown()
print('OK')
