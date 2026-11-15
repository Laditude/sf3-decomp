"""The project's other tools, started from the Editors and Randomizer tabs. They keep their own windows: the scene
editor's server runs in its own console window (as scene_editor.bat runs it), and closing that window stops it.
"""
import os, sys, socket, threading, time, subprocess, webbrowser

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import app_paths
import wording

EDITOR_PORT = 8723
TOOLS = {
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


def status():
    """{tool: {available, running}}"""
    ed = port_open(EDITOR_PORT)
    out = {}
    for k, t in TOOLS.items():
        p = app_paths.repo_path(*t['script'])
        out[k] = {'name': tool_name(k), 'available': bool(p and os.path.isfile(p)),
                  'running': ed if 'web' in t else None,
                  'url': f'http://localhost:{EDITOR_PORT}{t["web"]}' if 'web' in t else None}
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
    url = f'http://localhost:{EDITOR_PORT}{t["web"]}'
    if port_open(EDITOR_PORT):
        if browser: webbrowser.open(url)
        return {'ok': True, 'url': url, 'running': True,
                'message': wording.t('msg.editors.opened_name_in_your_browser', name=tool_name(tool).lower()) if browser else wording.t('msg.editors.the_editors_are_running')}
    subprocess.Popen([sys.executable, script] + t['args'], cwd=app_paths.REPO, creationflags=flags)

    def wait_then_open():
        for _ in range(240):
            if port_open(EDITOR_PORT):
                webbrowser.open(url); return
            time.sleep(0.25)
    if browser: threading.Thread(target=wait_then_open, daemon=True).start()
    if not browser:
        return {'ok': True, 'url': url, 'started': True, 'message': wording.t('msg.editors.starting_the_editors_this_takes_a')}
    return {'ok': True, 'url': url, 'started': True,
            'message': wording.t('msg.editors.starting_the_editor_name_opens_in', name=tool_name(tool).lower())}
