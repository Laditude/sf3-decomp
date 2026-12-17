"""The project's other tools, started from the Editors and Randomizer tabs. They keep their own windows: the scene
editor's server runs in its own console window (as scene_editor.bat runs it), and closing that window stops it.

(17 Dec 2026, the data editor from the setup) The editors program is started with the builder's Work folder (--work: the
developer's, or none on a player's install, where the data editor reads the tables the builder made from the player's
discs) and inherits the builder's data folder (SF3SYNC_BUILDER_DATA), where its edit sets go. An editors program already
running is opened only when it works for this builder's data folder (its /api/data/who); else the next free port of
EDITOR_PORT .. EDITOR_PORT + PORTS - 1 is used (the developer's own editors on 8723 and a setup's builder on one machine).
"""
import os, sys, json, socket, threading, time, subprocess, webbrowser, urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths
import wording

EDITOR_PORT = 8723
PORTS = 7                                       # 8723 .. 8729 (the developer's builder is on 8730, a setup's on 8735)
TOOLS = {
    'data': {'web': '/editors', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'scene-editor': {'web': '/', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'audio': {'web': '/audio', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'campaign': {'web': '/campaign', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'maps': {'web': '/maps', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'monsters': {'web': '/monsters', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'weapons': {'web': '/weapons', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'importer': {'script': ('tools', 'randomizer', 'importer.py'), 'args': []},
}


def tool_name(tool):
    return wording.t(f'tool.{tool}.name')


def port_open(port, host='127.0.0.1'):
    try:
        with socket.create_connection((host, port), timeout=0.3):
            return True
    except OSError:
        return False


def ours(port):
    """the editors program on PORT works for this builder's data folder"""
    try:
        with urllib.request.urlopen(f'http://127.0.0.1:{port}/api/data/who', timeout=3) as r: w = json.load(r)
    except Exception:
        return False                            # another program, or an editors program from before 17 Dec 2026
    same = lambda d: os.path.normcase(os.path.abspath(d))
    return bool(w.get('data_dir')) and same(w['data_dir']) == same(app_paths.DATA_DIR)


def editor_port():
    """(port, running): the port of this builder's editors program when it runs, else the first free one; (None, False)
    when every port is another program's"""
    free = None
    for port in range(EDITOR_PORT, EDITOR_PORT + PORTS):
        if port_open(port):
            if ours(port): return port, True
        elif free is None: free = port
    return free, False


def status():
    """{tool: {available, running}}"""
    port, ed = editor_port()
    out = {}
    for k, t in TOOLS.items():
        p = app_paths.repo_path(*t['script'])
        out[k] = {'name': tool_name(k), 'available': bool(p and os.path.isfile(p)),
                  'running': ed if 'web' in t else None,
                  'url': f'http://localhost:{port}{t["web"]}' if 'web' in t and port else None}
    return out


def launch(tool, browser=True):
    """start TOOL; with BROWSER false the editor server only starts (the Editors tab shows its pages itself)"""
    t = TOOLS.get(tool)
    if not t: raise ValueError(f'unknown tool {tool}')
    script = app_paths.repo_path(*t['script'])
    if not script or not os.path.isfile(script):
        return {'ok': False, 'message': wording.t('msg.editors.the_name_isn_t_part_of', name=tool_name(tool).lower())}
    flags = subprocess.CREATE_NEW_CONSOLE if os.name == 'nt' else 0
    if 'web' not in t:
        subprocess.Popen([sys.executable, script] + t['args'], cwd=app_paths.REPO, creationflags=flags)
        return {'ok': True, 'message': wording.t('msg.editors.the_name_opens_in_its_own', name=tool_name(tool).lower())}
    port, running = editor_port()
    if not port:
        return {'ok': False, 'message': wording.t('msg.editors.no_free_port', first=EDITOR_PORT, last=EDITOR_PORT + PORTS - 1)}
    url = f'http://localhost:{port}{t["web"]}'
    if running:
        if browser: webbrowser.open(url)
        return {'ok': True, 'url': url, 'running': True,
                'message': wording.t('msg.editors.opened_name_in_your_browser', name=tool_name(tool).lower()) if browser else wording.t('msg.editors.the_editors_are_running')}
    subprocess.Popen([sys.executable, script] + t['args'] + ['--port', str(port), '--work', app_paths.WORK or ''],
                     cwd=app_paths.REPO, creationflags=flags)

    def wait_then_open():
        for _ in range(240):
            if port_open(port):
                webbrowser.open(url); return
            time.sleep(0.25)
    if browser: threading.Thread(target=wait_then_open, daemon=True).start()
    if not browser:
        return {'ok': True, 'url': url, 'started': True, 'message': wording.t('msg.editors.starting_the_editors_this_takes_a')}
    return {'ok': True, 'url': url, 'started': True,
            'message': wording.t('msg.editors.starting_the_editor_name_opens_in', name=tool_name(tool).lower())}
