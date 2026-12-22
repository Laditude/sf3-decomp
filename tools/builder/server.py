"""SF3Sync builder: the app players use to make their own Shining Force III disc images (docs/BUILDER_GUIDE.md).
A local web app like the scene editor: this standard-library server and the plain HTML/CSS/JS in static/.

    python tools/builder/server.py [--port 8730] [--no-browser] [--open ADDRESS] [--platform pc|saturn] [--idle-exit MINUTES]     (builder.bat at the repo root)

then open http://localhost:8730. Tabs: Build (templates and mods from catalog/, docs/BUILDER_MODS.md; the summary of
discs and limits; the Build button and its log), Randomizer, Discs, Patch an image.

The page talks to the server through /api/... only (static/js/api.js), so a desktop window (pywebview) can later
show the same page: start serve() in a thread and point the window at its URL. Settings live in app_paths.DATA_DIR.
"""
import os, sys, json, re, time, threading, traceback, argparse, webbrowser, urllib.request, secrets, hmac, types
from html import escape
from http.server import ThreadingHTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse, parse_qs, unquote

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths, catalog, discs, recipes, launch, pickers, testplay, renames, theme
import wording
from jobs import Runner

DEFAULT_PORT = 8730
TYPES = {'.html': 'text/html; charset=utf-8', '.css': 'text/css; charset=utf-8', '.js': 'text/javascript; charset=utf-8',
         '.json': 'application/json', '.svg': 'image/svg+xml', '.png': 'image/png', '.ico': 'image/x-icon',
         '.woff2': 'font/woff2', '.ttf': 'font/ttf', '.webp': 'image/webp', '.jpg': 'image/jpeg', '.jpeg': 'image/jpeg'}
ART_TYPES = ('.webp', '.png', '.jpg', '.jpeg', '.ico')   # what /art/<name> serves, from <data folder>/art only (game art is never in the repo)
RUNNER = Runner()
ATTACH_VERSION = 1                 # the SF3PC attach contract's version (docs/BUILDER_GUIDE.md "The SF3PC attach contract"); raised only for a change SF3PC must follow
TOKEN = secrets.token_urlsafe(24)  # one per run: index.html carries it (<meta name="sf3-token">), api.js sends it as X-SF3-Token on every POST
TOKEN_HEADER = 'X-SF3-Token'
PC = {'hooks': None, 'error': '', 'version': None}   # hooks: pcapp's out dict once attached; error: why it is not ('' = SF3PC_INSTALLER not set)
START = {'platform': None}          # (11 Dec 2026, PC Native F2) --platform: the platform this start preselects, until the page saves a platform of its own
# (16 Dec 2026, BT1) set on the thread while a PC hook (pcapp's plan, names or an /api/pc/ route) runs: make_plan, which pcapp calls before an
# install, then plans for the PC (env 'platform' 'pc'); every other make_plan is the Saturn's (the page's Saturn cards, build.py, fitcheck)
PC_CALL = threading.local()
SEEN = {'t': time.monotonic()}    # (F3) when a page last asked for anything: --idle-exit counts from here
SRV = {'srv': None}               # the running server (serve() sets it), for request_quit
_cat = {'sig': None, 'cat': None}
_cat_lock = threading.Lock()


def get_catalog():
    """the catalog, read again when a manifest or the wording file changed (mod makers edit the JSON while the app runs)"""
    sig = []
    for root, _ in catalog.roots():
        for d, _, files in os.walk(root):
            sig += [(os.path.join(d, f), os.path.getmtime(os.path.join(d, f))) for f in files if f.endswith('.json')]
    sig = (tuple(sorted(sig)), wording._sig())          # a manifest or wording.xlsx changed
    with _cat_lock:
        if sig != _cat['sig']:
            _cat['cat'], _cat['sig'] = catalog.load(), sig
        return _cat['cat']


def disc_report(settings=None):
    """{slot: identity + summary} for the discs the player chose (or the defaults)"""
    s = settings or app_paths.load_settings()
    paths = app_paths.disc_paths(s)
    out = {}
    for slot in catalog.SLOTS:
        r = discs.identify(paths.get(slot, ''))
        r['summary'] = discs.summary(r)
        r['default'] = app_paths.default_discs().get(slot, '')
        out[slot] = r
    return out


def patch_report(settings=None):
    s = settings or app_paths.load_settings()
    r = discs.patch_folder(app_paths.effective_patch_folder(s))
    r['default'] = app_paths.default_patch_folder()
    return r


def pc_call(fn, *args):
    """FN(*ARGS) as a PC hook: make_plan calls inside it plan for the PC (PC_CALL)"""
    was = getattr(PC_CALL, 'on', False)
    PC_CALL.on = True
    try: return fn(*args)
    finally: PC_CALL.on = was


def make_plan(selection, settings=None):
    """the plan of SELECTION for the Saturn (env 'platform' 'saturn': a pc_only item is unavailable), or for the PC inside a PC hook (pc_call)"""
    s = settings or app_paths.load_settings()
    cat = get_catalog()
    p = catalog.plan(cat, selection, {'platform': 'pc' if getattr(PC_CALL, 'on', False) else 'saturn',
                                      'discs': disc_report(s), 'patch': patch_report(s), 'output_dir': s.get('output_dir'),
                                      'recipes': recipes.checks(), 'layouts': recipes.layouts(),
                                      'recipe_discs': recipes.recipe_discs(), 'disc_room': recipes.disc_room,
                                      'include_planned': bool(s.get('show_developer')), 'given': {'shop_inventories': recipes.shop_workbook(s)}})
    if p.get('recipe') in recipes.RECIPES:         # (11 Dec 2026) the Saturn builds compile: a missing compiler is a reason whatever else is open (recipes.toolchain_problems)
        miss = recipes.toolchain_problems(p)
        if miss: p['reasons'] = list(dict.fromkeys(miss + p['reasons'])); p['can_build'] = False
    if p.get('recipe') in recipes.RECIPES:         # (16 Dec 2026) the edit sets' lists and cells that replace another's: shown, not stopping
        p['issues'] = p.get('issues', []) + recipes.shop_notes(p) + recipes.table_notes(p)
        bad = recipes.edit_set_issues(p)           # (what a build can't apply of the ticked edit sets: refused, shown on the set)
        if bad:
            p['issues'] += bad
            p['reasons'] = list(dict.fromkeys(p['reasons'] + [x['text'] for x in bad])); p['can_build'] = False
    p['info'] = recipes.info(p.get('recipe'))
    if p.get('output_dir') and p.get('output_name'):
        prefix = os.path.join(p['output_dir'], p['output_name'])
        p['output_prefix'] = prefix
        p['output_exists'] = os.path.isfile(prefix + '.cue')
    return p


def start_build(body):
    s = app_paths.load_settings()
    sel = body.get('selection') or s.get('selection') or {}
    plan = make_plan(sel, s)
    if not plan['can_build']: return {'ok': False, 'reasons': plan['reasons']}
    if plan.get('output_exists') and not body.get('replace'):
        return {'ok': False, 'exists': True, 'image': plan['output_prefix'] + '.cue'}
    r = recipes.RECIPES[plan['recipe']]
    ctx = {'discs': disc_report(s), 'output_dir': plan['output_dir'], 'prefix': plan['output_prefix'],
           'catalog': get_catalog()}
    # (13 Dec 2026, review) the selection isn't saved here: SEL is the build's flat form (store.selection()), and the saved choice is
    # the page's own (store.snapshot(), saved by the page as it changes: the per-template lists, the PC's kept in its profile); saving
    # SEL over it put every template back at its defaults at the next start
    job = RUNNER.start(wording.t('msg.server.building_output_name', output_name=plan["output_name"]), lambda job: r['run'](job, plan, ctx))
    if job is None: return {'ok': False, 'reasons': [wording.t('msg.server.a_build_is_already_running')]}
    return {'ok': True, 'job': job.snapshot()}


def _image_discs(cue):
    """the scenarios a builder image holds, from its build record (S3 when there is none)"""
    try: rec = json.load(open(os.path.splitext(cue)[0] + recipes.RECORD_EXT, encoding='utf-8'))
    except (OSError, ValueError): rec = {}
    return [d for d in (rec.get('discs') or {'S3': 1}) if d in catalog.SLOTS]


def play_image(cue, jump=False):
    """starts the player's emulator on the image CUE, or (JUMP) on a test copy of it with the Debug menu on"""
    em = app_paths.load_settings().get('emulator')
    probs = testplay.emulator_problems(em)
    if probs: return {'ok': False, 'needs_settings': True, 'message': ' '.join(probs)}
    if not jump: return testplay.play(em, cue)
    c = testplay.make_test_copy(cue)
    if not c['ok']: return c
    r = testplay.play(em, c['image'])
    r.update({'test_copy': c['image'], 'how_to': testplay.how_to(), 'discs': _image_discs(cue)})
    if r['ok']: r['message'] = wording.t('msg.server.started_a_test_copy_with_the', message=r['message'])
    return r


def boot_check(cue):
    """the quick check: boots the image headless (boot_check.py, in its own process) and reports pass or fail"""
    import subprocess
    if not app_paths.REPO: return {'ok': False, 'message': wording.t('msg.server.the_quick_check_needs_the_sf3sync')}
    if not (cue.lower().endswith('.cue') and os.path.isfile(cue)): return {'ok': False, 'message': wording.t('msg.server.that_image_is_not_there')}
    import boot_check as bc                 # (22 Dec 2026, xqc1) the core and BIOS: this PC's, else the player's RetroArch's
    files = bc.emulator_files(cue)
    if not files['ok']: return {'ok': True, 'passed': False, 'ran': False, 'needs_settings': True, 'message': files['message']}
    try:
        r = subprocess.run([sys.executable, '-I', os.path.join(HERE, 'boot_check.py'), cue], capture_output=True, text=True,
                           timeout=240, creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
    except subprocess.TimeoutExpired:
        return {'ok': True, 'passed': False, 'message': wording.t('msg.server.the_check_took_too_long_and')}
    line = (r.stdout.strip().splitlines() or [r.stderr.strip()[-200:] or wording.t('msg.server.no_answer_from_the_check')])[-1]
    return {'ok': True, 'passed': r.returncode == 0, 'message': re.sub(r'^(PASS|FAIL): ', '', line)}


def theme_manifest():
    """the game-look theme made from the linked S3 disc (theme.py): the manifest, {"version": 1, "ready": false} when there is no
    S3 disc or the cut failed"""
    return theme.current(app_paths.disc_paths().get('S3', ''), app_paths.THEME_ROOT)


THEME_FILES = tuple(theme.font_file(k) for k in theme.FONT_SCALES) + ('frame9.png', 'frame9_index.png', 'body.png', 'body_index.png', 'track.png', 'knob.png')


def art_names():
    """the image files in <data folder>/art (none on a fresh checkout: the page then shows plain cards)"""
    d = os.path.join(app_paths.DATA_DIR, 'art')
    try: return sorted(n for n in os.listdir(d) if n.lower().endswith(ART_TYPES) and os.path.isfile(os.path.join(d, n)))
    except OSError: return []


def state():
    s = app_paths.load_settings()
    cat = get_catalog()
    return {'version': app_paths.VERSION, 'from_repo': bool(app_paths.REPO), 'catalog': cat.public(), 'settings': s,
            'defaults': {'discs': app_paths.default_discs(), 'patch_folder': app_paths.default_patch_folder()},
            'data_dir': app_paths.DATA_DIR, 'user_mods': app_paths.USER_MODS, 'recipes': sorted(recipes.RECIPES),
            'art': art_names(), 'job': RUNNER.snapshot(), 'start_platform': START['platform']}


def state_with_pc():
    st = state()
    st['platforms'] = {'pc': pc_state(st)}
    return st


def request_quit(force=False):
    """(11 Dec 2026, PC Native F3) ends the server (serve_forever returns, the process then ends as `python server.py` does): True; False, and nothing
    done, while a build or install job is running (FORCE ends it anyway). pcapp calls it in-process: ctx.request_quit (the same function the
    server module run as a script holds; `import server` from a script-run builder would be another copy); POST /api/quit is the page's way."""
    if RUNNER.busy() and not force: return False
    srv = SRV['srv']
    if srv is None: return False
    threading.Thread(target=srv.shutdown, daemon=True).start()
    return True


def idle_watch(minutes, poll=5.0):
    """(F3) --idle-exit: a thread that ends the server when no page has asked for anything for MINUTES minutes. A running job counts as
    contact (a build or install is never cut off). Returns the thread."""
    def loop():
        while True:
            time.sleep(poll)
            if RUNNER.busy(): SEEN['t'] = time.monotonic()
            elif time.monotonic() - SEEN['t'] > minutes * 60:
                print(wording.t('msg.server.no_page_for_minutes_the_builder_ends', minutes=minutes))
                if request_quit(): return
    t = threading.Thread(target=loop, daemon=True)
    t.start()
    return t


PC_HOOKS = ('routes', 'plan', 'state', 'wording', 'names', 'save_selection', 'pick', 'static')


def attach_pc(shutdown=None):
    """SF3PC_INSTALLER names a folder holding pcapp: import it and call pcapp.attach(ctx) once. Any failure (no folder, no
    import, a version pcapp refuses, no routes) leaves the builder as it is, with PC['error'] saying why. Returns PC."""
    PC.update(hooks=None, error='', version=None)
    folder = os.environ.get('SF3PC_INSTALLER')
    if not folder: return PC
    try:
        if folder not in sys.path: sys.path.insert(0, folder)
        import pcapp
        ctx = types.SimpleNamespace(version=ATTACH_VERSION, catalog=catalog, get_catalog=get_catalog, make_plan=make_plan, RUNNER=RUNNER,
                                    wording=wording, renames=renames, app_paths=app_paths, token=TOKEN, shutdown=shutdown, request_quit=request_quit)
        out = pcapp.attach(ctx)
        hooks = {k: (out.get(k) if isinstance(out, dict) else getattr(out, k, None)) for k in PC_HOOKS}
        if not isinstance(hooks['routes'], dict): raise RuntimeError('pcapp.attach gave no routes')
        PC.update(hooks=hooks, version=ATTACH_VERSION)
        pickers.set_hook(hooks['pick'])
    except BaseException as ex:                  # pcapp.Refused is a RuntimeError; an import error or a bug in pcapp must not stop the builder
        if isinstance(ex, (KeyboardInterrupt, SystemExit)): raise
        PC['error'] = str(ex) or type(ex).__name__
        pickers.set_hook(None)
    return PC


def pc_hook(name):
    h = PC['hooks']
    return h.get(name) if h else None


def pc_state(st):
    """what /api/state says of the PC side: platforms.pc"""
    if not PC['hooks']: return {'available': False, 'error': PC['error']}
    out = {'available': True, 'version': PC['version']}
    try:
        f = pc_hook('state')
        if f: out.update(f(st) or {})
    except Exception as ex:
        traceback.print_exc()
        return {'available': False, 'error': str(ex)}
    return out


def pc_wording():
    """/api/wording: the builder's map with pcapp's own keys merged in, and `over` (builder key: PC text) apart, which the page
    applies only while platform is pc"""
    w = dict(wording.load())
    f = pc_hook('wording')
    if not f: return w
    try:
        r = f() or {}
        w.update(r.get('own') or {})
        w['over'] = dict(r.get('over') or {})
    except Exception:
        traceback.print_exc()
    return w


def index_html():
    """index.html with this run's token in a meta tag, and (19 Dec 2026) the application icon, the window's title and the loading cover's
    word put in here: the page has them in its first picture, not once main.js has run. The icon is the owner's, <data folder>/art/
    app-icon-32.png for the window, app-icon-52.png (26 px at 2x) in the app bar, app-icon.png on the cover (made by Work/builder/art/
    make_icon.py from app-icon_src.png); art is never in the repo, so without the files (a fresh checkout) static/img/icon.svg stays"""
    html = open(os.path.join(app_paths.STATIC, 'index.html'), 'rb').read().decode('utf-8')
    art = art_names()
    for tag, name in (('<link rel="icon" href=', 'app-icon-32.png'), ('<img class="brand-icon" src=', 'app-icon-52.png'), ('<img class="boot-icon" src=', 'app-icon.png')):
        name = name if name in art else 'app-icon.png'
        if name in art: html = html.replace(tag + '"/static/img/icon.svg"', f'{tag}"/art/{name}"')
    for key in ('ui.nav.title', 'ui.settings.loading'):
        html = html.replace(f'data-t="{key}"><', f'data-t="{key}">{escape(wording.t(key))}<')
    tag = f'<meta name="sf3-token" content="{TOKEN}">'
    return (html.replace('</head>', tag + '\n</head>', 1) if '</head>' in html else tag + html).encode('utf-8')


def pc_file(rel):
    """(path or None) of REL inside pcapp's static folder: a file only, never one outside the folder"""
    root = pc_hook('static')
    if not root or not rel or '\0' in rel: return None
    root = os.path.realpath(root)
    f = os.path.realpath(os.path.join(root, *[x for x in unquote(rel).replace('\\', '/').split('/') if x]))
    try:
        if os.path.commonpath([root, f]) != root: return None
    except ValueError:
        return None
    return f if os.path.isfile(f) else None


class Handler(BaseHTTPRequestHandler):
    protocol_version = 'HTTP/1.1'

    def log_message(self, fmt, *args):            # quiet: only errors
        pass

    def send(self, code, body, ctype='application/json'):
        if not isinstance(body, (bytes, str)): body = json.dumps(body)
        if isinstance(body, str): body = body.encode('utf-8')
        self.send_response(code)
        self.send_header('Content-Type', ctype); self.send_header('Content-Length', str(len(body)))
        self.send_header('Cache-Control', 'no-store')
        self.end_headers(); self.wfile.write(body)

    def file(self, path):
        if not os.path.isfile(path): return self.send(404, {'error': 'not found'})
        self.send(200, open(path, 'rb').read(), TYPES.get(os.path.splitext(path)[1].lower(), 'application/octet-stream'))

    def body(self):
        n = int(self.headers.get('Content-Length') or 0)
        return json.loads(self.rfile.read(n) or b'{}')

    def local(self, post=False):
        """only this app's own pages: Host is this machine (no DNS rebinding); a POST has no other site's Origin and
        a JSON body (a page elsewhere can't send one without asking first)"""
        port = self.server.server_address[1]
        hosts = {f'{h}:{port}' for h in ('localhost', '127.0.0.1', '[::1]')}
        if self.headers.get('Host', '') not in hosts: return False
        if not post: return True
        o = self.headers.get('Origin')
        if o is not None and o not in {f'http://{h}' for h in hosts}: return False
        return (self.headers.get('Content-Type') or '').split(';')[0].strip().lower() == 'application/json'

    def token_ok(self):
        return hmac.compare_digest((self.headers.get(TOKEN_HEADER) or '').encode('utf-8'), TOKEN.encode('utf-8'))

    def pc_route(self, method, path, body, query):
        """a request under /api/pc/ goes to pcapp's handler: (method, body, query, headers) -> (status, answer)"""
        h = (pc_hook('routes') or {}).get(path)
        if h is None: return self.send(404, {'error': 'not found'})
        try:
            status, answer = pc_call(h, method, body, query, self.headers)
        except Exception as ex:
            traceback.print_exc()
            return self.send(500, {'error': str(ex)})
        return self.send(status, answer)

    def do_GET(self):
        u = urlparse(self.path); p = u.path; q = parse_qs(u.query)
        SEEN['t'] = time.monotonic()
        if not self.local(): return self.send(403, {'error': wording.t('msg.server.the_builder_answers_its_own_pages')})
        try:
            if p == '/' or p == '/index.html': return self.send(200, index_html(), TYPES['.html'])
            if p.startswith('/pc/'):                      # pcapp's page modules, read only
                f = pc_file(p[len('/pc/'):])
                return self.file(f) if f else self.send(404, {'error': 'not found'})
            if p.startswith('/api/pc/'): return self.pc_route('GET', p, None, q)
            if p.startswith('/static/'):
                f = os.path.normpath(os.path.join(app_paths.STATIC, p[len('/static/'):]))
                if not f.startswith(os.path.normpath(app_paths.STATIC) + os.sep): return self.send(403, {})
                return self.file(f)
            if p.startswith('/art/'):
                n = p[len('/art/'):]
                if n not in art_names(): return self.send(404, {'error': 'not found'})
                return self.file(os.path.join(app_paths.DATA_DIR, 'art', n))
            if p == '/theme/manifest.json': return self.send(200, theme_manifest())
            if p.startswith('/theme/'):
                n = p[len('/theme/'):]
                m = theme_manifest()
                if not m.get('ready') or n not in THEME_FILES: return self.send(404, {'error': 'not found'})
                return self.file(os.path.join(m['dir'], n))
            if p == '/api/state': return self.send(200, state_with_pc())
            if p == '/api/ping': return self.send(200, {'ok': True})          # (F3) the page's heartbeat: SEEN is already set above
            if p == '/api/wording': return self.send(200, pc_wording())        # every word of the page (text/wording.xlsx), the PC's added
            if p == '/api/discs': return self.send(200, {'discs': disc_report(), 'patch': patch_report()})
            if p == '/api/job':
                return self.send(200, RUNNER.snapshot(int(q.get('since', ['0'])[0])) or {'status': 'none'})
            if p == '/api/tools': return self.send(200, launch.status())
            if p == '/api/builds':
                s = app_paths.load_settings()
                return self.send(200, {'folder': s.get('output_dir'), 'builds': recipes.builds(s.get('output_dir'))})
            if p == '/api/emulator':
                return self.send(200, {'kinds': testplay.kinds_public(), 'emulator': app_paths.load_settings().get('emulator'),
                                       'problems': testplay.emulator_problems(app_paths.load_settings().get('emulator'))})
            if p == '/api/scenes':
                return self.send(200, {'scenes': testplay.scene_list([d for d in q.get('discs', [''])[0].split(',') if d in catalog.SLOTS]),
                                       'how_to': testplay.how_to()})
            return self.send(404, {'error': 'not found'})
        except Exception as ex:
            traceback.print_exc()
            return self.send(500, {'error': str(ex)})

    def do_POST(self):
        p = urlparse(self.path).path
        SEEN['t'] = time.monotonic()
        if not self.local(post=True) or not self.token_ok():
            try: self.rfile.read(int(self.headers.get('Content-Length') or 0))     # HTTP/1.1 keep-alive: an unread body would be taken for the next request
            except (ValueError, OSError): pass
            return self.send(403, {'error': wording.t('msg.server.the_builder_takes_requests_from_its')})
        try:
            b = self.body()
            pc = b.get('platform') == 'pc'               # the PC hooks run only for a body that says so; the builder's own code runs first
            if p.startswith('/api/pc/'): return self.pc_route('POST', p, b, {})
            if pc and p in ('/api/plan', '/api/rename', '/api/settings') and not PC['hooks']:
                return self.send(409, {'error': PC['error'] or 'the PC side (SF3PC_INSTALLER) is not attached'})
            if p == '/api/plan':
                if pc: return self.send(200, pc_call(pc_hook('plan'), None, get_catalog(), b.get('selection') or {}))   # pcapp plans the selection itself
                return self.send(200, make_plan(b.get('selection') or {}))
            if p == '/api/rename':                       # the Rename characters window: the limits and the characters of the choice's scenarios
                if pc: return self.send(200, pc_call(pc_hook('names'), b.get('selection') or {}))
                st = app_paths.load_settings()
                return self.send(200, renames.table(make_plan(b.get('selection') or {}, st), disc_report(st)))
            if p == '/api/settings':
                changes = {k: v for k, v in b.items() if k in app_paths.DEFAULTS}
                kept = None
                if 'platform' in changes:
                    changes['platform'] = 'pc' if changes['platform'] == 'pc' else 'saturn'     # kept either way: the page reopens on it
                    START['platform'] = None                  # (F2) the page made a platform choice of its own: it, not --platform, is the saved one now
                if pc and 'selection' in changes:        # the PC keeps its selection in the current profile
                    kept = pc_hook('save_selection')(changes.pop('selection'))
                s = app_paths.save_settings(changes)
                return self.send(200, dict(s, pc=kept) if kept is not None else s)
            if p == '/api/disc':                         # one image: what it is
                r = discs.identify(b.get('path', ''))
                r['summary'] = discs.summary(r)
                return self.send(200, r)
            if p == '/api/scan':
                r = discs.scan(b.get('folder', ''))
                for i in r['images']: i['summary'] = discs.summary(i)
                return self.send(200, r)
            if p == '/api/patchfolder': return self.send(200, discs.patch_folder(b.get('path', '')))
            if p == '/api/pick':
                try:
                    return self.send(200, {'path': pickers.pick(b.get('kind', 'folder'), b.get('start', ''), b.get('title'))})
                except RuntimeError as ex:
                    return self.send(200, {'path': '', 'error': str(ex)})
            if p == '/api/emulator/detect': return self.send(200, testplay.detect_retroarch())
            if p == '/api/play': return self.send(200, play_image(b.get('image', ''), bool(b.get('jump'))))
            if p == '/api/bootcheck': return self.send(200, boot_check(b.get('image', '')))
            if p == '/api/build': return self.send(200, start_build(b))
            if p == '/api/quit':                         # (F3) same token rules as every POST; refused while a job runs
                if not request_quit(): return self.send(200, {'ok': False, 'busy': RUNNER.busy(), 'message': wording.t('msg.server.a_build_is_running_so_the_builder_stays')})
                return self.send(200, {'ok': True})
            if p == '/api/job/cancel':
                if RUNNER.job: RUNNER.job.cancel()
                return self.send(200, {'ok': True})
            if p == '/api/launch': return self.send(200, launch.launch(b.get('tool', ''), b.get('browser', True)))
            if p == '/api/reveal':                       # show a folder (or a file in it) in the file manager
                path = b.get('path') or app_paths.load_settings().get('output_dir')
                folder = path if os.path.isdir(path) else os.path.dirname(path)
                if not os.path.isdir(folder): return self.send(200, {'ok': False, 'message': wording.t('msg.server.folder_not_found')})
                if os.name == 'nt': os.startfile(folder)
                return self.send(200, {'ok': True})
            return self.send(404, {'error': 'not found'})
        except Exception as ex:
            traceback.print_exc()
            return self.send(400, {'error': str(ex)})


class Server(ThreadingHTTPServer):
    allow_reuse_address = os.name != 'nt'       # Windows: refuse a second server on the same port
    daemon_threads = True


def serve(port=DEFAULT_PORT):
    """the running server (call serve_forever in a thread for a desktop window); IPv6 loopback too"""
    srv = Server(('127.0.0.1', port), Handler)
    SRV['srv'] = srv
    attach_pc(shutdown=lambda: threading.Thread(target=srv.shutdown, daemon=True).start())
    try:
        import socket
        class Server6(Server): address_family = socket.AF_INET6
        threading.Thread(target=Server6(('::1', port), Handler).serve_forever, daemon=True).start()
    except OSError:
        pass
    return srv


def main():
    testplay.clear_test_dir()                     # a test copy left by a run that was cut short
    ap = argparse.ArgumentParser()
    ap.add_argument('--port', type=int, default=DEFAULT_PORT)
    ap.add_argument('--no-browser', action='store_true', help="don't open the page in the browser")
    # (11 Dec 2026, the one front door) the page address to open, e.g. "#build/build" or "#build/install"; the PC setup opens the app at Launch
    ap.add_argument('--open', default='', metavar='ADDRESS', help='open the page at this address (e.g. "#build/build")')
    # (11 Dec 2026, PC Native F2) preselect the platform for this start only (the page reads state.start_platform; a platform the page then saves is saved as usual)
    ap.add_argument('--platform', choices=('pc', 'saturn'), default=None, help='open on this platform for this start (the saved one is kept until the page saves its own)')
    # (F3) end the server when no page has been in touch for MINUTES minutes (the page's heartbeat is GET /api/ping every 30 s); off by default
    ap.add_argument('--idle-exit', type=float, default=0, metavar='MINUTES', help='end the server when no page has been in touch for this many minutes (default: never)')
    a = ap.parse_args()
    START['platform'] = a.platform
    url = f'http://localhost:{a.port}'
    page = url + ('/' + a.open.lstrip('/') if a.open and not a.open.startswith('#') else a.open)
    try:
        srv = serve(a.port)
    except OSError:
        try:
            urllib.request.urlopen(url + '/api/tools', timeout=3).read()
            print(wording.t('msg.server.the_builder_is_already_running_url', url=url))
            if not a.no_browser: webbrowser.open(page)
            return
        except Exception:
            raise SystemExit(wording.t('msg.server.port_port_is_taken_by_another', port=a.port, port_2=a.port + 1))
    print(wording.t('msg.server.sf3sync_builder_url_keep_this_window', url=url))
    SEEN['t'] = time.monotonic()
    if a.idle_exit > 0: idle_watch(a.idle_exit)
    if not a.no_browser: threading.Timer(0.8, webbrowser.open, (page,)).start()
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        testplay.clear_test_dir()


if __name__ == '__main__':
    main()
