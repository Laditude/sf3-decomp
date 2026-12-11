"""Native file and folder dialogs for the page's Browse buttons (a browser page can't see real paths).

In a desktop window (pywebview, later) the page asks the window's own dialogs instead (static/js/api.js); in a
browser it asks the server, which opens a Tk dialog, one at a time, on top of other windows.
"""
import os, threading
import wording

_lock = threading.Lock()
_hook = None        # SF3PC's pick(kind, start, title), set by the server when pcapp attaches: used when tkinter is missing


def set_hook(fn):
    global _hook
    _hook = fn

def _types():
    """the file-type filters of the dialogs; the names come from wording.xlsx"""
    every = wording.t('msg.dialogs.all_files')
    return ([(wording.t('msg.dialogs.disc_images'), '*.cue *.bin *.iso *.img'), (every, '*.*')],
            [(wording.t('msg.dialogs.programs'), '*.exe'), (every, '*.*')],
            [(every, '*.*'), (wording.t('msg.dialogs.libretro_cores'), '*.dll')])


def pick(kind='folder', start='', title=None):
    """the path the player chose, '' if cancelled; raises RuntimeError when no dialog can be shown"""
    try:
        import tkinter
        from tkinter import filedialog
    except ImportError as ex:
        if _hook: return _hook(kind, start, title or '') or ''       # its own RuntimeError (no dialog either) goes up as ours
        raise RuntimeError(wording.t('msg.dialogs.no_file_dialog_on_this_computer')) from ex
    start = start if start and os.path.exists(start) else ''
    if start and os.path.isfile(start): start_dir, start_file = os.path.dirname(start), os.path.basename(start)
    else: start_dir, start_file = start, ''
    with _lock:
        root = tkinter.Tk()
        try:
            root.withdraw()
            root.attributes('-topmost', True)
            root.update()
            if kind == 'folder':
                p = filedialog.askdirectory(parent=root, initialdir=start_dir or None, mustexist=False,
                                            title=title or wording.t('msg.dialogs.choose_a_folder'))
            else:
                p = filedialog.askopenfilename(parent=root, initialdir=start_dir or None, initialfile=start_file or None,
                                               filetypes=dict(zip(('disc', 'exe', 'file'), _types())).get(kind, _types()[0]), title=title or wording.t('msg.dialogs.choose_a_disc_image'))
        finally:
            root.destroy()
    return os.path.normpath(p) if p else ''
