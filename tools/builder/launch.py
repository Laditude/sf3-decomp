"""The project's other tools, started from the Editors and Randomizer tabs. They keep their own windows: the scene
editor's server runs in its own console window (as scene_editor.bat runs it), and closing that window stops it.
"""
import os, sys, socket, threading, time, subprocess, webbrowser

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths

EDITOR_PORT = 8723
TOOLS = {
    'scene-editor': {'name': 'Scene editor', 'web': '/', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'audio': {'name': 'Audio editor', 'web': '/audio', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'campaign': {'name': 'Campaign map', 'web': '/campaign', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'maps': {'name': 'Maps', 'web': '/maps', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'monsters': {'name': 'Monsters', 'web': '/monsters', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'weapons': {'name': 'Weapon models', 'web': '/weapons', 'script': ('tools', 'editor', 'server.py'), 'args': ['--no-browser']},
    'importer': {'name': 'Character importer', 'script': ('tools', 'randomizer', 'importer.py'), 'args': []},
}


def port_open(port, host='127.0.0.1'):
    try:
        with socket.create_connection((host, port), timeout=0.3):
            return True
    except OSError:
        return False


def status():
    """{tool: {available, running}}"""
    ed = port_open(EDITOR_PORT)
    out = {}
    for k, t in TOOLS.items():
        p = app_paths.repo_path(*t['script'])
        out[k] = {'name': t['name'], 'available': bool(p and os.path.isfile(p)),
                  'running': ed if 'web' in t else None,
                  'url': f'http://localhost:{EDITOR_PORT}{t["web"]}' if 'web' in t else None}
    return out


def launch(tool, browser=True):
    """start TOOL; with BROWSER false the editor server only starts (the Editors tab shows its pages itself)"""
    t = TOOLS.get(tool)
    if not t: raise ValueError(f'unknown tool {tool}')
    script = app_paths.repo_path(*t['script'])
    if not script or not os.path.isfile(script):
        return {'ok': False, 'message': f'The {t["name"].lower()} isn\'t part of this copy of the builder.'}
    flags = subprocess.CREATE_NEW_CONSOLE if os.name == 'nt' else 0
    if 'web' not in t:
        subprocess.Popen([sys.executable, script] + t['args'], cwd=app_paths.REPO, creationflags=flags)
        return {'ok': True, 'message': f'The {t["name"].lower()} opens in its own window.'}
    url = f'http://localhost:{EDITOR_PORT}{t["web"]}'
    if port_open(EDITOR_PORT):
        if browser: webbrowser.open(url)
        return {'ok': True, 'url': url, 'running': True,
                'message': f'Opened {t["name"].lower()} in your browser.' if browser else 'The editors are running.'}
    subprocess.Popen([sys.executable, script] + t['args'], cwd=app_paths.REPO, creationflags=flags)

    def wait_then_open():
        for _ in range(240):
            if port_open(EDITOR_PORT):
                webbrowser.open(url); return
            time.sleep(0.25)
    if browser: threading.Thread(target=wait_then_open, daemon=True).start()
    if not browser:
        return {'ok': True, 'url': url, 'started': True, 'message': 'Starting the editors. This takes a few seconds.'}
    return {'ok': True, 'url': url, 'started': True,
            'message': f'Starting the editor; {t["name"].lower()} opens in your browser in a moment. '
                       f'Its window must stay open while you use it.'}
