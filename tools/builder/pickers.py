"""Native file and folder dialogs for the page's Browse buttons (a browser page can't see real paths).

In a desktop window (pywebview, later) the page asks the window's own dialogs instead (static/js/api.js); in a
browser it asks the server, which opens a Tk dialog, one at a time, on top of other windows.
"""
import os, threading

_lock = threading.Lock()

DISC_TYPES = [('Disc images', '*.cue *.bin *.iso *.img'), ('All files', '*.*')]
PROGRAM_TYPES = [('Programs', '*.exe'), ('All files', '*.*')]
ANY_TYPES = [('All files', '*.*'), ('Libretro cores', '*.dll')]


def pick(kind='folder', start='', title=None):
    """the path the player chose, '' if cancelled; raises RuntimeError when no dialog can be shown"""
    try:
        import tkinter
        from tkinter import filedialog
    except ImportError as ex:
        raise RuntimeError('No file dialog on this computer: type the path instead.') from ex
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
                                            title=title or 'Choose a folder')
            else:
                p = filedialog.askopenfilename(parent=root, initialdir=start_dir or None, initialfile=start_file or None,
                                               filetypes={'exe': PROGRAM_TYPES, 'file': ANY_TYPES}.get(kind, DISC_TYPES), title=title or 'Choose a disc image')
        finally:
            root.destroy()
    return os.path.normpath(p) if p else ''
