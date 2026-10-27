"""Randomizer character importer: lists every file a new character needs (charspec.py), per promotion
stage, weapon version and animation, lets you point each entry at a file, checks the files, and saves
the lot as a manifest (character.json) for the randomizer's converter. docs/RANDOMIZER.md.

    python importer.py [character.json]              the window (randomizer_importer.bat)
    python importer.py --check character.json        the same checks, printed (exit 1 if a required
                                                     entry is missing or a file is wrong)
    python importer.py --checklist OUT.csv [character.json]
                                                     the list of files to make, for the artists

Folder convention (Auto-fill): ROOT/<stage>/<group>/<item>.<ext>, the entry's id, e.g.
U/portrait/portrait.png, P1/sprite/walking.png, P2/model1/model.glb, P2/model1/anim/attack_close.fbx.
"""
import os, sys, json, csv, struct
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import charspec

FORMAT = 'sf3-randomizer-character/1'
EXTS = {'png': charspec.PNG, 'sprite_def': ('.sf3sprite',), 'model': charspec.MODEL_EXT, 'anim': charspec.ANIM_EXT}

try:
    from PIL import Image
except ImportError:                     # sizes still come from the PNG header
    Image = None


# ---- manifest -------------------------------------------------------------------------------------
def new_manifest():
    return {'format': FORMAT, 'meta': charspec.default_meta(), 'files': {}}


def load(path):
    m = json.load(open(path, encoding='utf-8'))
    if m.get('format') != FORMAT: raise ValueError(f'{path}: not a character manifest ({FORMAT})')
    base = charspec.default_meta(); base.update(m.get('meta', {})); m['meta'] = base
    m.setdefault('files', {})
    return m


def save(m, path):
    open(path, 'w', encoding='utf-8', newline='\n').write(json.dumps(m, indent=2, ensure_ascii=False) + '\n')


def rel(path, root):
    """a path relative to the manifest's folder when it is inside it"""
    if not root: return path
    try:
        r = os.path.relpath(path, root)
    except ValueError:                  # another drive
        return path
    return path if r.startswith('..') else r.replace('\\', '/')


def resolve(value, root):
    return value if os.path.isabs(value) or not root else os.path.normpath(os.path.join(root, value))


def rebase(m, old_root, new_root):
    """paths for a manifest moving from old_root (None: not saved yet, so paths are absolute or
    relative to the working folder) to new_root: relative where the file is inside new_root. Every
    entry of every stage, ticked or not, so x,y values (ids ending _xy) are never touched."""
    for k, v in list(m['files'].items()):
        if isinstance(v, str) and v and not k.endswith('_xy'):
            m['files'][k] = rel(resolve(v, old_root or os.getcwd()), new_root)


# ---- checks ---------------------------------------------------------------------------------------
def png_size(path):
    with open(path, 'rb') as f:
        h = f.read(24)
    if h[:8] != b'\x89PNG\r\n\x1a\n': return None
    return struct.unpack('>II', h[16:24])


def colours(path):
    """distinct colours of the picture's visible pixels (fully transparent ones don't count)"""
    if Image is None: return None
    im = Image.open(path).convert('RGBA')
    return len({rgba[:3] for _, rgba in im.getcolors(maxcolors=im.width * im.height) if rgba[3]})


FRAME_GROUPS = {'eyes': ('eyes_1', 'eyes_2', 'eyes_3'), 'mouth': tuple(f'mouth_{k}' for k in range(1, 7))}


def frame_size_of(m, root, stage, group):
    """size of the first set, existing frame of a portrait frame group, or None"""
    for key in FRAME_GROUPS[group]:
        v = m['files'].get(f'{stage}/portrait/{key}')
        if isinstance(v, str) and v and os.path.isfile(resolve(v, root)):
            return png_size(resolve(v, root))
    return None


def check_entry(it, value, m, root):
    """'' when fine (or empty and optional), else the problem"""
    meta = m['meta']
    stage, group, key = (it['id'].split('/') + ['', ''])[:3]
    if key.endswith('_xy') and value in (None, ''):
        g = key[:-3]
        if any(m['files'].get(f'{stage}/portrait/{k}') for k in FRAME_GROUPS[g]):
            return f'needed: {g} frames are set'
    if key in ('sheet_png', 'sheet_def'):
        other = 'sheet_def' if key == 'sheet_png' else 'sheet_png'
        if bool(value) != bool(m['files'].get(f'{stage}/sprite/{other}')):
            return 'a whole sheet needs both the PNG and its .SF3Sprite'
    if value in (None, ''):
        return 'missing' if it['required'] else ''
    if isinstance(value, dict):
        if it['kind'] != 'anim': return 'only animations can be "in model" or "same as"'
        if value.get('same_as'):
            st_model = it['id'].rsplit('/anim/', 1)[0]
            other = m['files'].get(f'{st_model}/anim/{value["same_as"]}')
            if other in (None, '') or (isinstance(other, dict) and other.get('same_as')):
                return f'"same as" {value["same_as"]}, which has no file of its own'
        return ''
    if it['kind'] == 'xy':
        try:
            x, y = (int(v) for v in str(value).split(','))
        except ValueError:
            return 'expected x,y'
        if not (0 <= x < 64 and 0 <= y < 64): return 'outside the 64 x 64 portrait'
        size = frame_size_of(m, root, stage, key[:-3])
        if size and (x + size[0] > 64 or y + size[1] > 64):
            return f'{size[0]} x {size[1]} frames at {x},{y} run past the 64 x 64 portrait'
        return ''
    path = resolve(value, root)
    if not os.path.exists(path): return 'not found'
    if it['kind'] == 'any': return ''
    if os.path.isdir(path): return 'a folder, expected a file'
    ext = os.path.splitext(path)[1].lower()
    if it['kind'] in EXTS and ext not in EXTS[it['kind']]:
        return f'expected {"/".join(EXTS[it["kind"]])}'
    if it['kind'] != 'png': return ''
    size = png_size(path)
    if size is None: return 'not a PNG file'
    w, h = size
    if it['size'] and (w, h) != tuple(it['size']):
        return f'{w} x {h}, expected {it["size"][0]} x {it["size"][1]}'
    if it['id'].endswith('/portrait/portrait'):
        n = colours(path)
        if n is not None and n > 256: return 'more than 256 colours'
    if it['frames']:
        fw, fh = meta['frame_size']; dirs = meta['directions']
        if fw <= 0 or fh <= 0: return 'set a frame size first'
        ok_frames = {it['frames'], 4} if it['id'].endswith('/walking') else {it['frames']}
        if h != dirs * fh or w % fw or w // fw not in ok_frames:
            return (f'{w} x {h}: expected {it["frames"]} frames of {fw} x {fh} across and {dirs} '
                    f'directions down ({it["frames"] * fw} x {dirs * fh})')
    if '/portrait/eyes_' in it['id'] or '/portrait/mouth_' in it['id']:
        if w > 64 or h > 64: return 'larger than the portrait'
        first = it['id'][:-1] + '1'
        v1 = m['files'].get(first)
        if v1 and first != it['id'] and isinstance(v1, str) and os.path.exists(resolve(v1, root)):
            s1 = png_size(resolve(v1, root))
            if s1 and s1 != size: return f'{w} x {h}, frame 1 is {s1[0]} x {s1[1]} (all frames the same size)'
    return ''


def check_all(m, root):
    out = []
    for it in charspec.items(m['meta'], m['files']):
        v = m['files'].get(it['id'])
        out.append((it, v, check_entry(it, v, m, root)))
    weapons = len(m['meta'].get('weapons', []))
    extra = []
    name = m['meta'].get('name', '')
    if not name: extra.append('the character has no name')
    elif len(name) > 14 or not all(0x20 <= ord(ch) < 0x7F for ch in name):
        extra.append('the name must be at most 14 plain ASCII characters (the record holds 14)')
    if not m['meta'].get('csv_key'): extra.append('no stats CSV key: the converter cannot find the character\'s stats')
    if weapons > charspec.MAX_WEAPONS: extra.append(f'{weapons} weapon versions, at most {charspec.MAX_WEAPONS}')
    fs = m['meta'].get('frame_size', [0, 0])
    if len(fs) != 2 or min(fs) <= 0 or max(fs) > 128: extra.append(f'frame size {fs}: expected two numbers, 1-128')
    if m['meta'].get('directions') not in charspec.DIRECTIONS: extra.append('directions must be 4 or 6')
    return out, extra


def report(m, root):
    rows, extra = check_all(m, root)
    bad = [(it, p) for it, v, p in rows if p]
    req = [it for it, v, p in rows if it['required']]
    done = [it for it, v, p in rows if it['required'] and not p]
    lines = [f'{len(done)} of {len(req)} required entries set and fine; {len(bad)} problems'] + \
            [f'  {it["id"]}: {p}' for it, p in bad] + [f'  {x}' for x in extra]
    return len(bad) == 0 and not extra, '\n'.join(lines)


def checklist(m, out):
    with open(out, 'w', encoding='utf-8', newline='') as f:
        w = csv.writer(f)
        w.writerow(['Suggested path', 'Group', 'Item', 'Required', 'Size or frames', 'Note'])
        fw, fh = m['meta']['frame_size']; dirs = m['meta']['directions']
        for it in charspec.items(m['meta']):
            if it['kind'] == 'xy': path = '(value in the importer)'
            else:
                ext = {'png': '.png', 'sprite_def': '.SF3Sprite', 'model': '.glb', 'anim': '.glb', 'any': ''}[it['kind']]
                path = it['id'] + ext
            size = (f'{it["size"][0]} x {it["size"][1]}' if it['size'] else
                    f'{it["frames"] * fw} x {dirs * fh} ({it["frames"]} frames across, {dirs} directions down, '
                    f'{fw} x {fh} each)' if it['frames'] else '')
            w.writerow([path, it['group'], it['label'], 'yes' if it['required'] else 'no', size, it['note']])


def autofill(m, folder, root):
    """entries whose FOLDER/<id>.<ext> exists (names matched without regard to case, kept as they are on
    disk); returns how many were set"""
    n, listing = 0, {}
    def entries(d):
        if d not in listing:
            listing[d] = {x.lower(): x for x in os.listdir(d)} if os.path.isdir(d) else {}
        return listing[d]
    for it in charspec.items(m['meta']):
        if it['kind'] == 'xy' or m['files'].get(it['id']): continue
        *dirs, stem = it['id'].split('/')
        d = os.path.join(folder, *dirs); names = entries(d)
        wanted = [stem] if it['kind'] == 'any' else [stem + ext for ext in EXTS.get(it['kind'], ())]
        hit = next((names[w.lower()] for w in wanted if w.lower() in names), None)
        if hit and (it['kind'] == 'any' or os.path.isfile(os.path.join(d, hit))):
            m['files'][it['id']] = rel(os.path.join(d, hit), root); n += 1
    return n


# ---- window ---------------------------------------------------------------------------------------
def gui(path=None):
    import tkinter as tk
    from tkinter import ttk, filedialog, messagebox, simpledialog

    state = {'m': load(path) if path else new_manifest(), 'path': path}
    root_dir = lambda: os.path.dirname(os.path.abspath(state['path'])) if state['path'] else None

    win = tk.Tk(); win.geometry('1320x820')
    def title():
        win.title('SF3 randomizer character importer - ' + (state['path'] or 'new character'))
    title()

    # character settings
    top = ttk.LabelFrame(win, text='Character'); top.pack(fill='x', padx=8, pady=6)
    v_name, v_key, v_pool = tk.StringVar(), tk.StringVar(), tk.StringVar()
    v_dirs, v_fw, v_fh, v_weap = tk.IntVar(), tk.IntVar(), tk.IntVar(), tk.StringVar()
    v_stage = {s: tk.BooleanVar() for s, _ in charspec.STAGES}
    v_opt = {k: tk.BooleanVar() for k, _ in charspec.OPTIONS}
    r = 0
    ttk.Label(top, text='Name').grid(row=r, column=0, sticky='w'); ttk.Entry(top, textvariable=v_name, width=24).grid(row=r, column=1, sticky='w')
    ttk.Label(top, text='Pool').grid(row=r, column=2, sticky='w', padx=(12, 0))
    ttk.Combobox(top, textvariable=v_pool, values=charspec.POOLS, width=22).grid(row=r, column=3, sticky='w')
    ttk.Label(top, text='Stats CSV key').grid(row=r, column=4, sticky='w', padx=(12, 0)); ttk.Entry(top, textvariable=v_key, width=18).grid(row=r, column=5, sticky='w')
    r = 1
    ttk.Label(top, text='Promotion stages').grid(row=r, column=0, sticky='w')
    sf = ttk.Frame(top); sf.grid(row=r, column=1, columnspan=3, sticky='w')
    for s, name in charspec.STAGES: ttk.Checkbutton(sf, text=name, variable=v_stage[s]).pack(side='left')
    ttk.Label(top, text='Map sprite: directions').grid(row=r, column=4, sticky='w', padx=(12, 0))
    df = ttk.Frame(top); df.grid(row=r, column=5, columnspan=3, sticky='w')
    ttk.Radiobutton(df, text='4', variable=v_dirs, value=4).pack(side='left'); ttk.Radiobutton(df, text='6', variable=v_dirs, value=6).pack(side='left')
    ttk.Label(df, text='  frame').pack(side='left'); ttk.Spinbox(df, textvariable=v_fw, from_=16, to=96, width=4).pack(side='left')
    ttk.Label(df, text='x').pack(side='left'); ttk.Spinbox(df, textvariable=v_fh, from_=16, to=96, width=4).pack(side='left')
    r = 2
    ttk.Label(top, text='Weapon versions').grid(row=r, column=0, sticky='w')
    ttk.Entry(top, textvariable=v_weap, width=48).grid(row=r, column=1, columnspan=3, sticky='w')
    ttk.Label(top, text='comma-separated weapon types, at most 4, e.g. Sword, Spear').grid(row=r, column=4, columnspan=3, sticky='w', padx=(12, 0))
    r = 3
    of = ttk.Frame(top); of.grid(row=r, column=0, columnspan=8, sticky='w', pady=(4, 0))
    for k, label in charspec.OPTIONS: ttk.Checkbutton(of, text=label, variable=v_opt[k]).pack(side='left', padx=(0, 10))

    def meta_to_vars():
        mt = state['m']['meta']
        v_name.set(mt['name']); v_key.set(mt['csv_key']); v_pool.set(mt['pool'])
        v_dirs.set(mt['directions']); v_fw.set(mt['frame_size'][0]); v_fh.set(mt['frame_size'][1])
        v_weap.set(', '.join(mt['weapons']))
        for s in v_stage: v_stage[s].set(s in mt['stages'])
        for k in v_opt: v_opt[k].set(bool(mt['options'].get(k)))

    def vars_to_meta():
        mt = state['m']['meta']
        mt['name'], mt['csv_key'], mt['pool'] = v_name.get().strip(), v_key.get().strip(), v_pool.get()
        mt['stages'] = [s for s, _ in charspec.STAGES if v_stage[s].get()] or ['U']
        try:
            mt['directions'] = v_dirs.get(); mt['frame_size'] = [int(v_fw.get()), int(v_fh.get())]
        except (tk.TclError, ValueError):
            pass
        mt['weapons'] = [w.strip() for w in v_weap.get().split(',') if w.strip()][:charspec.MAX_WEAPONS] or ['Weapon 1']
        mt['options'] = {k: v.get() for k, v in v_opt.items()}

    # entry list
    mid = ttk.Panedwindow(win, orient='horizontal'); mid.pack(fill='both', expand=True, padx=8)
    lf = ttk.Frame(mid); mid.add(lf, weight=3)
    tree = ttk.Treeview(lf, columns=('req', 'value', 'status'), selectmode='browse')
    tree.heading('#0', text='Entry'); tree.heading('req', text='Required'); tree.heading('value', text='File or value'); tree.heading('status', text='Status')
    tree.column('#0', width=330); tree.column('req', width=70, anchor='center'); tree.column('value', width=280); tree.column('status', width=280)
    sb = ttk.Scrollbar(lf, orient='vertical', command=tree.yview); tree.configure(yscrollcommand=sb.set)
    tree.pack(side='left', fill='both', expand=True); sb.pack(side='right', fill='y')
    tree.tag_configure('bad', foreground='#b00020'); tree.tag_configure('ok', foreground='#1b6e20'); tree.tag_configure('opt', foreground='#666666')

    rf = ttk.Frame(mid, padding=8, width=330, height=400); rf.pack_propagate(False)   # fixed width, not its contents'
    mid.add(rf, weight=0)
    d_label = ttk.Label(rf, text='', font=('Segoe UI', 10, 'bold'), wraplength=300); d_label.pack(anchor='w')
    d_note = ttk.Label(rf, text='Select an entry.', wraplength=300, justify='left'); d_note.pack(anchor='w', pady=(4, 10))
    d_preview = ttk.Label(rf); d_preview.pack(anchor='w', pady=(0, 10))
    buttons = {}
    for key, text in (('browse', 'Browse...'), ('folder', 'Choose folder...'), ('value', 'Set value...'),
                      ('in_model', 'In the model file'), ('same_as', 'Same as...'), ('clear', 'Clear')):
        buttons[key] = ttk.Button(rf, text=text); buttons[key].pack(fill='x', pady=2)

    by_id = {}
    def value_text(v):
        if v in (None, ''): return ''
        if isinstance(v, dict):
            return 'in the model file' if v.get('in_model') else f'same as {v.get("same_as")}'
        return str(v)

    def refresh(keep=None):
        vars_to_meta()
        sel = keep or (tree.selection()[0] if tree.selection() else None)
        open_groups = {tree.item(g, 'text') for g in tree.get_children() if tree.item(g, 'open')}
        tree.delete(*tree.get_children()); by_id.clear()
        rows, extra = check_all(state['m'], root_dir())
        groups = {}
        for it, v, prob in rows:
            g = it['group']
            if g not in groups:
                groups[g] = tree.insert('', 'end', text=g, open=(g in open_groups or not open_groups), values=('', '', ''))
            status = prob or ('ok' if v not in (None, '') else 'optional, not set')
            tag = 'bad' if prob else 'ok' if v not in (None, '') else 'opt'
            iid = tree.insert(groups[g], 'end', iid=it['id'], text=it['label'],
                              values=('yes' if it['required'] else '', value_text(v), status), tags=(tag,))
            by_id[iid] = it
        for g, gid in groups.items():
            kids = tree.get_children(gid)
            nbad = sum(1 for k in kids if 'bad' in tree.item(k, 'tags'))
            tree.item(gid, values=('', '', f'{nbad} to do' if nbad else 'complete'), tags=('bad' if nbad else 'ok',))
        req = sum(1 for it, v, p in rows if it['required']); done = sum(1 for it, v, p in rows if it['required'] and not p)
        status_bar.config(text=f'{done} of {req} required entries done' + (' - ' + '; '.join(extra) if extra else ''))
        if sel and tree.exists(sel): tree.selection_set(sel); tree.see(sel)
        show()

    def current():
        s = tree.selection()
        return by_id.get(s[0]) if s else None

    def show(_e=None):
        it = current()
        for b in buttons.values(): b.state(['disabled'])
        d_preview.config(image=''); d_preview.image = None
        if not it:
            d_label.config(text=''); d_note.config(text='Select an entry.'); return
        d_label.config(text=f'{it["group"]}\n{it["label"]}')
        v = state['m']['files'].get(it['id'])
        prob = check_entry(it, v, state['m'], root_dir())
        d_note.config(text=(it['note'] or '') + (f'\n\nNow: {value_text(v)}' if v else '') +
                      (f'\n\nProblem: {prob}' if prob else ''))
        buttons['clear'].state(['!disabled'])
        if it['kind'] == 'xy': buttons['value'].state(['!disabled'])
        else: buttons['browse'].state(['!disabled'])
        if it['kind'] == 'any': buttons['folder'].state(['!disabled'])
        if it['kind'] == 'anim': buttons['in_model'].state(['!disabled']); buttons['same_as'].state(['!disabled'])
        if it['kind'] == 'png' and isinstance(v, str) and Image is not None:
            p = resolve(v, root_dir())
            if os.path.isfile(p):
                try:
                    from PIL import ImageTk
                    im = Image.open(p); scale = max(1, min(3, 192 // max(im.size)))
                    im = im.resize((im.width * scale, im.height * scale), Image.NEAREST) if scale > 1 else im
                    im.thumbnail((280, 280)); ph = ImageTk.PhotoImage(im)
                    d_preview.config(image=ph); d_preview.image = ph
                except Exception:
                    pass

    def set_value(v):
        it = current()
        if not it: return
        if v in (None, ''): state['m']['files'].pop(it['id'], None)
        else: state['m']['files'][it['id']] = v
        refresh(it['id'])

    def browse():
        it = current()
        if not it: return
        exts = EXTS.get(it['kind'])
        types = [(it['kind'], ' '.join('*' + e for e in exts)), ('All files', '*.*')] if exts else [('All files', '*.*')]
        p = filedialog.askopenfilename(title=it['label'], filetypes=types, initialdir=root_dir())
        if p: set_value(rel(p, root_dir()))

    def folder():
        p = filedialog.askdirectory(title=current()['label'], initialdir=root_dir())
        if p: set_value(rel(p, root_dir()))

    def xy():
        v = simpledialog.askstring('Position', 'x,y of the frames\' top-left corner on the 64 x 64 portrait',
                                   initialvalue=state['m']['files'].get(current()['id'], ''), parent=win)
        if v is not None: set_value(v.strip())

    def same_as():
        it = current()
        keys = [k for k, *_ in charspec.MODEL_ANIMS if not it['id'].endswith('/' + k)]
        v = simpledialog.askstring('Same as', 'Use the animation of: ' + ', '.join(keys), parent=win)
        if v and v.strip() in keys: set_value({'same_as': v.strip()})
        elif v: messagebox.showerror('Same as', f'"{v}" is not one of: ' + ', '.join(keys))

    buttons['browse'].config(command=browse); buttons['folder'].config(command=folder)
    buttons['value'].config(command=xy); buttons['in_model'].config(command=lambda: set_value({'in_model': True}))
    buttons['same_as'].config(command=same_as); buttons['clear'].config(command=lambda: set_value(None))
    tree.bind('<<TreeviewSelect>>', show)
    tree.bind('<Double-1>', lambda e: (xy() if current() and current()['kind'] == 'xy' else browse() if current() else None))

    # bottom bar
    bot = ttk.Frame(win, padding=(8, 4)); bot.pack(fill='x')
    status_bar = ttk.Label(win, text='', relief='sunken', anchor='w'); status_bar.pack(fill='x', side='bottom')

    def do_save(as_new=False):
        vars_to_meta()
        p = state['path']
        if as_new or not p:
            p = filedialog.asksaveasfilename(title='Save character', defaultextension='.json',
                                             initialfile='character.json', filetypes=[('Character manifest', '*.json')])
            if not p: return
            old_root, state['path'] = root_dir(), p
            rebase(state['m'], old_root, root_dir())
        save(state['m'], state['path']); title(); refresh()

    def do_open():
        p = filedialog.askopenfilename(title='Open character', filetypes=[('Character manifest', '*.json')])
        if not p: return
        try:
            state['m'] = load(p)
        except Exception as e:
            messagebox.showerror('Open', str(e)); return
        state['path'] = p; meta_to_vars(); title(); refresh()

    def do_new():
        state['m'], state['path'] = new_manifest(), None; meta_to_vars(); title(); refresh()

    def do_autofill():
        f = filedialog.askdirectory(title='Folder laid out as <stage>/<group>/<item> (see Export checklist)', initialdir=root_dir())
        if not f: return
        vars_to_meta(); n = autofill(state['m'], f, root_dir()); refresh()
        messagebox.showinfo('Auto-fill', f'{n} entries set from {f}')

    def do_checklist():
        vars_to_meta()
        p = filedialog.asksaveasfilename(title='Export checklist', defaultextension='.csv', initialfile='files_needed.csv',
                                         filetypes=[('CSV', '*.csv')])
        if p: checklist(state['m'], p); messagebox.showinfo('Checklist', f'Written: {p}')

    def do_check():
        vars_to_meta(); ok, text = report(state['m'], root_dir()); refresh()
        (messagebox.showinfo if ok else messagebox.showwarning)('Check', text if len(text) < 3000 else text[:3000] + '\n...')

    for text, cmd in (('New', do_new), ('Open...', do_open), ('Save', do_save), ('Save as...', lambda: do_save(True)),
                      ('Auto-fill from folder...', do_autofill), ('Export checklist...', do_checklist), ('Check', do_check),
                      ('Update list', refresh)):
        ttk.Button(bot, text=text, command=cmd).pack(side='left', padx=(0, 6))

    for v in [v_dirs, v_fw, v_fh] + list(v_stage.values()) + list(v_opt.values()):
        v.trace_add('write', lambda *_: win.after_idle(refresh))
    meta_to_vars(); refresh()
    win.mainloop()


def main():
    a = sys.argv[1:]
    if a and a[0] == '--check':
        m = load(a[1]); ok, text = report(m, os.path.dirname(os.path.abspath(a[1]))); print(text); sys.exit(0 if ok else 1)
    if a and a[0] == '--checklist':
        m = load(a[2]) if len(a) > 2 else new_manifest(); checklist(m, a[1]); print('written', a[1]); return
    gui(a[0] if a else None)


if __name__ == '__main__':
    main()
