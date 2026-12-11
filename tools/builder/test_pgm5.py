"""The PC front door's page requests (11 Dec 2026, PC Native F1-F4) and the Saturn toolchain check.
F1 a saved platform pc wins over the Saturn's standalone template; F2 --platform; F3 --idle-exit and the quit hook (/api/quit, request_quit);
F4 the PC Build step has no output folder and says launch; the toolchain check (recipes.toolchain_problems, one place: recipes.build_tool_dirs).
python -I tools/builder/test_pgm5.py   (prints OK; the server tests start the server as a process on a spare port, in a temp data folder)"""
import os, re, sys, json, time, socket, subprocess, tempfile, urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
read = lambda *a: open(os.path.join(HERE, 'static', *a), encoding='utf-8').read()

# ---- F1 (source checks: there is no node here)
store = read('js', 'store.js')
load = store[store.index('  load(state) {'):store.index('  // the mods on for the chosen template')]
assert "(state.start_platform || state.settings.platform) === 'pc' && this.pcAvailable()" in load, 'the start / saved platform decides, not the template'
assert "this._adopt(sel0, wantPc ? 'pc' : 'saturn', keep)" in load and "'definitive'" in load, 'a standalone saved for the Saturn opens the PC on the Definitive'
assert "Object.assign({}, sel0, { platform: 'saturn' })" in load, "the Saturn's saved template is kept for the way back"
assert "this.pcOffered(this.template) ? 'pc'" in store, '_adopt still refuses a template the PC does not offer'
# ---- F4
bs = read('js', 'build', 'buildstep.js')
assert 'isPC() ? null : output(plan)' in bs and "isPC() ? 'ui.build.options_head_pc'" in bs and "isPC() ? 'ui.build.options_lead_pc'" in bs
import wording
for k in ('ui.build.options_head_pc', 'ui.build.options_lead_pc'): assert 'launch' in wording.t(k).lower() and 'build' not in wording.t(k).lower(), k
# ---- F3's heartbeat
assert '/api/ping' in read('js', 'main.js') and 'setInterval' in read('js', 'main.js')

# ---- the toolchain check
import recipes
real = recipes.build_tool_dirs
tmp = tempfile.mkdtemp(prefix='pgm5_')
fake = os.path.join(tmp, 'no_such_folder')
try:
    d = real()
    assert set(d) == {'sh2', 'm68k', 'mingw'}, d
    recipes.build_tool_dirs = lambda: {'sh2': fake, 'm68k': fake, 'mingw': fake}
    plain = {'switches': ['OPT_X=1']}
    snd = {'switches': ['FIX_SND_ONE']}
    assert recipes.toolchain_problems(plain) == [wording.t('msg.plan.no_saturn_tools_sh2')], 'the SH-2 compiler is always needed'
    assert recipes.toolchain_problems(snd) == [wording.t('msg.plan.no_saturn_tools_sh2'), wording.t('msg.plan.no_saturn_tools_m68k')]
    # a folder with the SH-2 gcc but no m68k: only the sound driver's switches ask for the m68k one
    exe = '.exe' if os.name == 'nt' else ''
    os.makedirs(os.path.join(tmp, 'sh2')); open(os.path.join(tmp, 'sh2', 'sh2eb-elf-gcc' + exe), 'wb').close()
    recipes.build_tool_dirs = lambda: {'sh2': os.path.join(tmp, 'sh2'), 'm68k': fake, 'mingw': fake}
    assert recipes.toolchain_problems(plain) == [] and recipes.toolchain_problems(snd) == [wording.t('msg.plan.no_saturn_tools_m68k')]
    recipes.build_tool_dirs = lambda: {}
    old_tc = os.environ.pop('SF3_SH2_TOOLCHAIN', None)
    assert recipes.toolchain_problems(snd) == [wording.t('msg.plan.no_saturn_tools_download')], 'no checkout (a download): it says the tools are not in it'
    os.environ['SF3_SH2_TOOLCHAIN'] = os.path.join(tmp, 'sh2')
    assert recipes.toolchain_problems(snd) == [], 'no checkout, but the environment names a toolchain with the compiler'
    if old_tc is None: os.environ.pop('SF3_SH2_TOOLCHAIN', None)
    else: os.environ['SF3_SH2_TOOLCHAIN'] = old_tc
finally:
    recipes.build_tool_dirs = real
# the plan reports it (a Saturn plan whose only trouble is the compiler)
import server, catalog
recipes.build_tool_dirs = lambda: {'sh2': fake, 'm68k': fake, 'mingw': fake}
try:
    pl = server.make_plan({'template': 'definitive'})
    assert pl['can_build'] is False and pl['reasons'][0] == wording.t('msg.plan.no_saturn_tools_sh2'), pl['reasons']
finally:
    recipes.build_tool_dirs = real


# ---- the server: --platform, --idle-exit, /api/quit
def port():
    s = socket.socket(); s.bind(('127.0.0.1', 0)); p = s.getsockname()[1]; s.close(); return p


def start(*args):
    env = dict(os.environ, SF3SYNC_BUILDER_DATA=os.path.join(tmp, 'data'), TMP=tmp, TEMP=tmp)
    p = port()
    proc = subprocess.Popen([sys.executable, '-I', os.path.join(HERE, 'server.py'), '--port', str(p), '--no-browser', *args], env=env,
                            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, cwd=tmp)
    for _ in range(100):
        try:
            urllib.request.urlopen(f'http://localhost:{p}/api/ping', timeout=2).read(); return proc, p
        except Exception:
            time.sleep(0.3)
    proc.kill(); raise AssertionError('the server did not start')


def get(p, path): return json.loads(urllib.request.urlopen(f'http://localhost:{p}{path}', timeout=10).read())


def post(p, path, body, token):
    rq = urllib.request.Request(f'http://localhost:{p}{path}', json.dumps(body).encode(), {'Content-Type': 'application/json', 'X-SF3-Token': token})
    return json.loads(urllib.request.urlopen(rq, timeout=10).read())


def token(p):
    return re.search(r'name="sf3-token" content="([^"]+)"', urllib.request.urlopen(f'http://localhost:{p}/', timeout=10).read().decode()).group(1)


# F2
proc, p = start('--platform', 'pc')
try:
    assert get(p, '/api/state')['start_platform'] == 'pc'
    tk = token(p)
    post(p, '/api/settings', {'platform': 'saturn'}, tk)
    assert get(p, '/api/state')['start_platform'] is None, 'a platform saved by the page is the saved one'
    # F3: the quit hook needs the token, like every POST
    try:
        post(p, '/api/quit', {}, 'wrong'); raise AssertionError('quit without the token')
    except urllib.error.HTTPError as ex:
        assert ex.code == 403
    assert proc.poll() is None
    assert post(p, '/api/quit', {}, tk) == {'ok': True}
    proc.wait(timeout=15)
finally:
    if proc.poll() is None: proc.kill()
proc, p = start()
try:
    assert get(p, '/api/state')['start_platform'] is None, 'no --platform: nothing preselected'
finally:
    proc.kill()
# F3: --idle-exit ends a server nobody talks to (0.1 minute here), and not one that is being asked (the heartbeat)
proc, p = start('--idle-exit', '0.1')
try:
    t0 = time.time()
    while time.time() - t0 < 14:
        get(p, '/api/ping'); time.sleep(1)
    assert proc.poll() is None, 'a page in touch keeps it'
    proc.wait(timeout=40)
    assert proc.returncode == 0
finally:
    if proc.poll() is None: proc.kill()
# the job guard: request_quit refuses while a job runs
srv_busy = type('R', (), {'busy': lambda self: True, 'job': True})()
real_runner = server.RUNNER
server.RUNNER = srv_busy
try:
    assert server.request_quit() is False
finally:
    server.RUNNER = real_runner
import shutil
shutil.rmtree(tmp, ignore_errors=True)
print('OK')
