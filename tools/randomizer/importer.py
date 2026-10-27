"""Randomizer character importer: lists every file a new character needs (charspec.py), per promotion
stage, sprite set and weapon type, lets you point each entry at a file or folder, checks them, shows
them (viewer.py: portraits, map sprites, combat models) and saves the lot as a manifest
(character.json) for the randomizer's converter. docs/RANDOMIZER.md.

    python importer.py [character.json]              the window (randomizer_importer.bat)
    python importer.py --check character.json        the same checks, printed (exit 1 if a required
                                                     entry is missing or a file is wrong)
    python importer.py --checklist OUT.csv [character.json]
                                                     the list of files to make, for the artists
    python importer.py --init FOLDER --name NAME [--key ROSTER_NAME] [--pool POOL] [--stages U,P1,P2]
                       [--weapons Sword,Spear] [--options magic,counter,leader,flies] [--notes TEXT]
                       [--variant-of ROSTER_NAME --variant LABEL]
                                                     a new pack: FOLDER/character.json and its empty folders
    python importer.py --autofill character.json     fill the entries from the pack's own folder, save,
                                                     and print the check
    python importer.py --status PACKS                a line per pack folder in PACKS: complete, or what
                                                     it still lacks

Folder convention (Auto-fill): ROOT/<stage>/<group>/<item>, the entry's id, e.g.
U/portrait/portrait.png, P1/sprites/field/ (frames "Walking 3_SSE.png"), P2/model1/model.x8.
docs/RANDOMIZER_PACKS.md is the convention for the people making packs.
"""
import os, sys, json, csv, struct, re
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import charspec, x8view

FORMAT = 'sf3-randomizer-character/2'
EXTS = {'png': charspec.PNG, 'x8': charspec.MODEL_EXT}
FRAME_NAME = re.compile(r'^(.+?) (\d+)_(SSE|ESE|ENE|NNE|S|N)\.png$', re.I)

try:
    from PIL import Image
except ImportError:                     # sizes still come from the PNG header
    Image = None


# ---- manifest -------------------------------------------------------------------------------------
def new_manifest():
    return {'format': FORMAT, 'meta': charspec.default_meta(), 'files': {}}


def load(path):
    with open(path, encoding='utf-8') as f:
        m = json.load(f)
    if m.get('format') == 'sf3-randomizer-character/1':
        raise ValueError(f'{path}: a manifest of the first layout (sprite strips, glTF animations); '
                         f'start a new one and Auto-fill it from the folder')
    if m.get('format') != FORMAT: raise ValueError(f'{path}: not a character manifest ({FORMAT})')
    base = charspec.default_meta(); base.update(m.get('meta', {})); m['meta'] = base
    base.pop('frame_size', None)                    # early format 2 manifests: one size for the pack, now per set
    m.setdefault('files', {})
    return m


def save(m, path):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(json.dumps(m, indent=2, ensure_ascii=False) + '\n')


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
    relative to the working folder) to new_root: relative where the file is inside new_root"""
    for k, v in list(m['files'].items()):
        if isinstance(v, str) and v:
            m['files'][k] = rel(resolve(v, old_root or os.getcwd()), new_root)


# ---- files ----------------------------------------------------------------------------------------
_sizes = {}


def png_size(path):
    try:
        key = (path, os.stat(path).st_mtime_ns)
    except OSError:
        return None
    if key not in _sizes:
        with open(path, 'rb') as f:
            h = f.read(24)
        _sizes[key] = struct.unpack('>II', h[16:24]) if h[:8] == b'\x89PNG\r\n\x1a\n' else None
    return _sizes[key]


def colours(path):
    """distinct colours of the picture's visible pixels (fully transparent ones don't count)"""
    if Image is None: return None
    im = Image.open(path).convert('RGBA')
    return len({rgba[:3] for _, rgba in im.getcolors(maxcolors=im.width * im.height) if rgba[3]})


def frames_in(folder):
    """a set folder's frames: {(pose, n, direction): file name}, each pose spelt as its first file has it"""
    out, spelt = {}, {}
    if not os.path.isdir(folder): return out
    for fn in sorted(os.listdir(folder)):
        mt = FRAME_NAME.match(fn)
        if mt: out[(spelt.setdefault(mt[1].lower(), mt[1]), int(mt[2]), mt[3].upper())] = fn
    return out


def set_spec(set_key):
    """(key, label, rule, directions, families, note) of a set kind"""
    return next(s for s in charspec.SPRITE_SETS if s[0] == set_key)


def poses_of(frames):
    """{(pose, n): {directions}} of a set's frames, in the viewer's order (charspec.PLAY families, then by name)"""
    fam = lambda p: next((i for i, (f, _) in enumerate(charspec.PLAY) if p.lower().startswith(f.lower())), len(charspec.PLAY))
    out = {}
    for p, n, d in sorted(frames, key=lambda k: (fam(k[0]), k[0].lower(), k[1])):
        out.setdefault((p, n), set()).add(d)
    return out


def set_dirs(frames, set_key):
    """the direction count a set's frames should have: 6 when any frame faces S or N (or the kind takes only 6),
    else 4; None for a kind that takes any"""
    allowed = set_spec(set_key)[3]
    if not allowed: return None
    return 6 if {d for p, n, d in frames} & {'S', 'N'} or min(allowed) == 6 else 4


def missing_frames(frames, set_key):
    """the frames a set lacks by its kind's structure: each pose and number in every direction of the set"""
    n = set_dirs(frames, set_key)
    if not n: return []
    return [f'{p} {k}_{d}' for (p, k), have in poses_of(frames).items() for d in charspec.DIRECTIONS[n] if d not in have]


def set_problem(frames, set_key):
    """'' when a set's frames have its kind's structure (charspec.SPRITE_SETS), else what is wrong"""
    key, _, _, allowed, fams, _ = set_spec(set_key)
    if not allowed: return ''
    n = set_dirs(frames, set_key)
    if n not in allowed:
        return (f'frames facing S or N: a {key} set has {" or ".join(map(str, allowed))} directions'
                + (' (put a 6-direction field set in field6)' if key == 'field' else ''))
    if fams and not any(p.lower().startswith(f.lower()) for p, k, d in frames for f in fams):
        return f'no {" or ".join(fams)} poses'
    lack = missing_frames(frames, set_key)
    if lack and n == 6 and not {d for p, k, d in frames} & {'S', 'N'}:
        return f'in 4 directions; a {key} set has 6 (S and N missing, {len(lack)} frames)'
    if lack:
        return (f'{len(lack)} frame{"s" if len(lack) > 1 else ""} missing: ' + ', '.join(lack[:5])
                + (', ...' if len(lack) > 5 else ''))
    return ''


def set_order(folder, frames):
    """(problem, frame order) from the set folder's set.json: {"host": {...}, "frames": ["<pose> <n>_<dir>", ...]},
    the frames in the host set's order (for the converter); ('', None) without one"""
    p = os.path.join(folder, 'set.json')
    if not os.path.isfile(p): return '', None
    try:
        with open(p, encoding='utf-8') as f:
            j = json.load(f)
        order = [str(x) for x in j['frames']]
    except (ValueError, KeyError, TypeError) as e:
        return f'set.json: {e}', None
    names = {fn[:-4].lower() for fn in frames.values()}
    unknown = [x for x in order if x.lower().removesuffix('.png') not in names]
    if unknown: return f'set.json names frames the folder lacks: {", ".join(unknown[:3])}', None
    if len({x.lower() for x in order}) != len(names):
        return f'set.json orders {len(set(order))} of the folder\'s {len(names)} frames', None
    return '', order


_models = {}


def model(path):
    """the X8PC sub-model at path (x8view.Model), cached while the file is unchanged; raises ValueError"""
    key = (path, os.stat(path).st_mtime_ns)
    if key not in _models:
        try:
            with open(path, 'rb') as f:
                _models[key] = x8view.Model(f.read())
        except (ValueError, struct.error, IndexError) as e:
            _models[key] = ValueError(f'not an X8PC sub-model ({e})')
    if isinstance(_models[key], Exception): raise _models[key]
    return _models[key]


def model_problems(mdl, options, weapon=''):
    """a model's problems: the engine's limits, and the animations its weapon type and the character's options need"""
    out = mdl.problems()
    codes = mdl.codes()
    names = {c: n for c, n, _ in charspec.MODEL_ANIMS}
    lack = [f'{names[c]} ({c:#04x})' for c in charspec.model_codes(weapon, options) if c not in codes]
    if lack: out.append('no ' + ', '.join(lack))
    return out


# ---- checks ---------------------------------------------------------------------------------------
def check_entry(it, value, m, root):
    """'' when fine (or empty and optional), else the problem"""
    meta = m['meta']
    if value in (None, ''):
        return 'missing' if it['required'] else ''
    if not isinstance(value, str): return 'expected a path'
    path = resolve(value, root)
    if not os.path.exists(path): return 'not found'
    if it['kind'] == 'frames':
        if not os.path.isdir(path): return 'a file, expected a folder of frames'
        frames = frames_in(path)
        if not frames: return 'no frames named "<pose> <n>_<direction>.png"'
        first = {}
        for key, fn in frames.items():
            size = png_size(os.path.join(path, fn))
            if size is None: return f'{fn}: not a PNG file'
            first.setdefault(size, fn)
        if len(first) > 1:
            (a, fa), (b, fb) = list(first.items())[:2]
            return f'frames of two sizes: {fa} is {a[0]} x {a[1]}, {fb} is {b[0]} x {b[1]}'
        w, h = next(iter(first))
        if w % 8 or not (8 <= w <= charspec.MAX_FRAME and 8 <= h <= charspec.MAX_FRAME):
            return (f'{w} x {h} frames: a sprite is a multiple of 8 pixels wide and at most {charspec.MAX_FRAME} each way '
                    '(the party sets use ' + ', '.join(f'{x} x {y}' for x, y in charspec.FRAME_SIZES) + ')')
        return set_problem(frames, it['set']) or set_order(path, frames)[0]
    if os.path.isdir(path): return 'a folder, expected a file'
    ext = os.path.splitext(path)[1].lower()
    if it['kind'] in EXTS and ext not in EXTS[it['kind']]:
        return f'expected {"/".join(EXTS[it["kind"]])}'
    if it['kind'] == 'x8':
        weapons = meta.get('weapons', [])
        try:
            return '; '.join(model_problems(model(path), meta.get('options', {}),
                                            weapons[it['weapon']] if it['weapon'] < len(weapons) else ''))
        except ValueError as e:
            return str(e)
    size = png_size(path)
    if size is None: return 'not a PNG file'
    w, h = size
    if it['size'] and (w, h) != tuple(it['size']):
        return f'{w} x {h}, expected {it["size"][0]} x {it["size"][1]}'
    if it['id'].endswith(('/portrait/portrait', '/portrait/face_sheet')):
        n = colours(path)
        if n is not None and n > 256: return f'{n} colours, at most 256'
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
    if weapons > charspec.MAX_WEAPONS: extra.append(f'{weapons} weapon types, at most {charspec.MAX_WEAPONS}')
    bad_stages = [s for s in m['meta'].get('stages', []) if s not in dict(charspec.STAGES)]
    if bad_stages: extra.append(f'stages {", ".join(bad_stages)}: expected U, P1, P2')
    if m['meta'].get('variant') and not m['meta'].get('variant_of'):
        extra.append('a variant label without variant_of (the roster name of the character it is a look of)')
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
        w.writerow(['Suggested path', 'Group', 'Item', 'Required', 'Size', 'Note'])
        for it in charspec.items(m['meta']):
            path = it['id'] + {'png': '.png', 'frames': '/', 'x8': '.x8'}[it['kind']]
            size = (f'{it["size"][0]} x {it["size"][1]}' if it['size'] else
                    'one size a set' if it['kind'] == 'frames' else '')
            w.writerow([path, it['group'], it['label'], 'yes' if it['required'] else 'no', size, it['note']])


def autofill(m, folder, root):
    """entries whose FOLDER/<id>[.<ext>] exists (names matched without regard to case, kept as they are
    on disk; a set folder only once it holds a frame); returns how many were set"""
    n, listing = 0, {}
    def entries(d):
        if d not in listing:
            listing[d] = {x.lower(): x for x in os.listdir(d)} if os.path.isdir(d) else {}
        return listing[d]
    for it in charspec.items(m['meta']):
        if m['files'].get(it['id']): continue
        *dirs, stem = it['id'].split('/')
        d = os.path.join(folder, *dirs); names = entries(d)
        wanted = ([stem] + [a for a, s in charspec.SET_ALIASES.items() if s == stem] if it['kind'] == 'frames' else
                  [stem + ext for ext in EXTS.get(it['kind'], ())])
        hit = next((names[w.lower()] for w in wanted if w.lower() in names), None)
        p = os.path.join(d, hit) if hit else None
        if hit and os.path.isdir(p) == (it['kind'] == 'frames') and (it['kind'] != 'frames' or frames_in(p)):
            m['files'][it['id']] = rel(p, root); n += 1
    return n


# ---- packs from the command line -------------------------------------------------------------------
def init_pack(folder, name, key=None, pool=None, stages=None, weapons=None, options=None, notes='',
              variant_of='', variant=''):
    """a new pack: FOLDER/character.json and the empty folder layout of its stages and weapon types"""
    p = os.path.join(folder, 'character.json')
    if os.path.exists(p): raise ValueError(f'{p} exists: edit it, or run --autofill on it')
    m = new_manifest()
    mt = m['meta']
    mt.update(name=name, csv_key=key or variant_of or os.path.basename(os.path.normpath(folder)), notes=notes,
              variant_of=variant_of, variant=variant)
    if pool: mt['pool'] = pool
    if stages: mt['stages'] = stages
    if weapons: mt['weapons'] = weapons[:charspec.MAX_WEAPONS]
    if options is not None:
        unknown = set(options) - {k for k, _ in charspec.OPTIONS} - set(charspec.OLD_OPTIONS)
        if unknown: raise ValueError('unknown options: ' + ', '.join(sorted(unknown)))
        mt['options'] = {k: k in options for k, _ in charspec.OPTIONS}
    for it in charspec.items(mt):
        if it['kind'] == 'frames' and not it['required'] and it['set'] != 'story': continue   # field6: by option
        parts = it['id'].split('/')                     # a set's folder, or the folder a file goes in
        os.makedirs(os.path.join(folder, *(parts if it['kind'] == 'frames' else parts[:-1])), exist_ok=True)
    save(m, p)
    return m


def status(packs):
    """a line per pack folder under PACKS (each auto-filled in memory first): complete, or what it lacks; a
    variant says whose look it is; a stage without art says whose it reuses; the last line counts the sets without
    set.json (the frame order the converter needs)"""
    out, no_order = [], 0
    for d in sorted(os.listdir(packs), key=str.lower):
        folder = os.path.join(packs, d)
        if not os.path.isdir(folder): continue
        p = os.path.join(folder, 'character.json')
        if not os.path.isfile(p):
            out.append(f'{d}: no character.json'); continue
        try:
            m = load(p)
        except (ValueError, json.JSONDecodeError) as e:
            out.append(f'{d}: {e}'); continue
        autofill(m, folder, folder)
        rows, extra = check_all(m, folder)
        req = [it for it, v, pr in rows if it['required']]
        done = [it for it, v, pr in rows if it['required'] and not pr]
        missing, wrong = {}, []
        for it, v, pr in rows:
            if not pr: continue
            st, item = it['id'].split('/', 1)
            if pr == 'missing': missing.setdefault(re.sub(r'/(portrait|model)$', '', item), []).append(st)
            else: wrong.append(f'{it["id"]}: {pr}')
        mt = m['meta']
        line = f'{d}: {"partial" if missing or wrong or extra else "complete"}, {len(done)} of {len(req)} required'
        if mt.get('variant_of'): line += f' [variant of {mt["variant_of"]}' + (f': {mt["variant"]}]' if mt.get('variant') else ']')
        reuse = [f'{s} uses {charspec.stage_art(mt, s)}' for s, _ in charspec.STAGES
                 if s not in mt['stages'] and charspec.stage_art(mt, s) not in (None, s)]
        if reuse and mt['stages']: line += ' (' + ', '.join(reuse) + ')'
        if missing: line += '; missing ' + ', '.join(f'{k} ({" ".join(v)})' for k, v in missing.items())
        if wrong or extra: line += '; problems: ' + '; '.join(wrong + extra)
        out.append(line)
        for it, v, pr in rows:
            if it['kind'] == 'frames' and v and not pr:
                f = resolve(v, folder)
                no_order += set_order(f, frames_in(f))[1] is None
    out.append(f'{no_order} complete sprite sets without set.json (their host set and frame order, for the converter)')
    return out


# ---- window ---------------------------------------------------------------------------------------
def gui(path=None):
    import tkinter as tk
    from tkinter import ttk, filedialog, messagebox
    try:
        import viewer
    except ImportError:                 # no Pillow: the list and checks still work
        viewer = None

    state = {'m': load(path) if path else new_manifest(), 'path': path}
    root_dir = lambda: os.path.dirname(os.path.abspath(state['path'])) if state['path'] else None

    win = tk.Tk()
    win.geometry(f'{min(1480, win.winfo_screenwidth() - 40)}x{min(900, win.winfo_screenheight() - 100)}+10+10')
    def title():
        win.title('SF3 randomizer character importer - ' + (state['path'] or 'new character'))
    title()

    # character settings
    top = ttk.LabelFrame(win, text='Character'); top.pack(fill='x', padx=8, pady=6)
    v_name, v_key, v_pool, v_weap = tk.StringVar(), tk.StringVar(), tk.StringVar(), tk.StringVar()
    v_var_of, v_var = tk.StringVar(), tk.StringVar()
    v_stage = {s: tk.BooleanVar() for s, _ in charspec.STAGES}
    v_opt = {k: tk.BooleanVar() for k, _ in charspec.OPTIONS}
    r = 0
    ttk.Label(top, text='Name').grid(row=r, column=0, sticky='w'); ttk.Entry(top, textvariable=v_name, width=24).grid(row=r, column=1, sticky='w')
    ttk.Label(top, text='Pool').grid(row=r, column=2, sticky='w', padx=(12, 0))
    ttk.Combobox(top, textvariable=v_pool, values=charspec.POOLS, width=22).grid(row=r, column=3, sticky='w')
    ttk.Label(top, text='Roster key').grid(row=r, column=4, sticky='w', padx=(12, 0)); ttk.Entry(top, textvariable=v_key, width=18).grid(row=r, column=5, sticky='w')
    r = 1
    ttk.Label(top, text='Promotion stages').grid(row=r, column=0, sticky='w')
    sf = ttk.Frame(top); sf.grid(row=r, column=1, columnspan=3, sticky='w')
    for s, name in charspec.STAGES: ttk.Checkbutton(sf, text=name, variable=v_stage[s]).pack(side='left')
    ttk.Label(top, text='Variant of').grid(row=r, column=4, sticky='w', padx=(12, 0))
    vf = ttk.Frame(top); vf.grid(row=r, column=5, columnspan=3, sticky='w')
    ttk.Entry(vf, textvariable=v_var_of, width=18).pack(side='left'); ttk.Label(vf, text=' as ').pack(side='left')
    ttk.Entry(vf, textvariable=v_var, width=18).pack(side='left')
    r = 2
    ttk.Label(top, text='Weapon types').grid(row=r, column=0, sticky='w')
    ttk.Entry(top, textvariable=v_weap, width=48).grid(row=r, column=1, columnspan=3, sticky='w')
    ttk.Label(top, text='comma-separated, at most 4, e.g. Sword, Spear: one combat model each per stage').grid(row=r, column=4, columnspan=3, sticky='w', padx=(12, 0))
    r = 3
    of = ttk.Frame(top); of.grid(row=r, column=0, columnspan=8, sticky='w', pady=(4, 0))
    for k, label in charspec.OPTIONS: ttk.Checkbutton(of, text=label, variable=v_opt[k]).pack(side='left', padx=(0, 10))

    def meta_to_vars():
        mt = state['m']['meta']
        v_name.set(mt['name']); v_key.set(mt['csv_key']); v_pool.set(mt['pool'])
        v_var_of.set(mt.get('variant_of', '')); v_var.set(mt.get('variant', ''))
        v_weap.set(', '.join(mt['weapons']))
        for s in v_stage: v_stage[s].set(s in mt['stages'])
        for k in v_opt: v_opt[k].set(bool(mt['options'].get(k)))

    def vars_to_meta():
        mt = state['m']['meta']
        mt['name'], mt['csv_key'], mt['pool'] = v_name.get().strip(), v_key.get().strip(), v_pool.get()
        mt['variant_of'], mt['variant'] = v_var_of.get().strip(), v_var.get().strip()
        mt['stages'] = [s for s, _ in charspec.STAGES if v_stage[s].get()] or ['U']
        mt['weapons'] = [w.strip() for w in v_weap.get().split(',') if w.strip()][:charspec.MAX_WEAPONS] or ['Weapon 1']
        mt['options'] = {k: v.get() for k, v in v_opt.items()}

    # entry list | details and viewer
    mid = ttk.Panedwindow(win, orient='horizontal'); mid.pack(fill='both', expand=True, padx=8)
    lf = ttk.Frame(mid); mid.add(lf, weight=3)
    tree = ttk.Treeview(lf, columns=('req', 'value', 'status'), selectmode='browse')
    tree.heading('#0', text='Entry'); tree.heading('req', text='Required'); tree.heading('value', text='File or folder'); tree.heading('status', text='Status')
    tree.column('#0', width=280); tree.column('req', width=64, anchor='center'); tree.column('value', width=220); tree.column('status', width=260)
    sb = ttk.Scrollbar(lf, orient='vertical', command=tree.yview); tree.configure(yscrollcommand=sb.set)
    tree.pack(side='left', fill='both', expand=True); sb.pack(side='right', fill='y')
    tree.tag_configure('bad', foreground='#b00020'); tree.tag_configure('ok', foreground='#1b6e20'); tree.tag_configure('opt', foreground='#666666')

    rf = ttk.Frame(mid, padding=(8, 0, 0, 0), width=560); rf.pack_propagate(False)   # fixed width, not its contents'
    mid.add(rf, weight=0)
    d_label = ttk.Label(rf, text='', font=('Segoe UI', 10, 'bold'), wraplength=540); d_label.pack(anchor='w')
    d_note = ttk.Label(rf, text='Select an entry.', wraplength=540, justify='left'); d_note.pack(anchor='w', pady=(4, 6))
    bf = ttk.Frame(rf); bf.pack(fill='x', pady=(0, 6))
    buttons = {}
    for key, text in (('browse', 'Browse...'), ('folder', 'Choose folder...'), ('clear', 'Clear')):
        buttons[key] = ttk.Button(bf, text=text); buttons[key].pack(side='left', padx=(0, 6))
    if viewer:
        view = viewer.Viewer(rf); view.pack(fill='both', expand=True, pady=(0, 6))
    else:
        view = None; ttk.Label(rf, text='The viewer needs Pillow (pip install pillow).').pack(anchor='w')

    by_id = {}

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
                              values=('yes' if it['required'] else '', v or '', status), tags=(tag,))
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
        if view: view.set_pack(state['m'], root_dir())
        if not it:
            d_label.config(text=''); d_note.config(text='Select an entry.'); return
        d_label.config(text=f'{it["group"]}: {it["label"]}')
        v = state['m']['files'].get(it['id'])
        prob = check_entry(it, v, state['m'], root_dir())
        d_note.config(text=(it['note'] or '') + (f'\n\nNow: {v}' if v else '') + (f'\n\nProblem: {prob}' if prob else ''))
        buttons['clear'].state(['!disabled'])
        buttons['folder' if it['kind'] == 'frames' else 'browse'].state(['!disabled'])
        if view: view.focus(it)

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

    buttons['browse'].config(command=browse); buttons['folder'].config(command=folder)
    buttons['clear'].config(command=lambda: set_value(None))
    tree.bind('<<TreeviewSelect>>', show)
    tree.bind('<Double-1>', lambda e: (folder() if current()['kind'] == 'frames' else browse()) if current() else None)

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

    for v in list(v_stage.values()) + list(v_opt.values()):
        v.trace_add('write', lambda *_: win.after_idle(refresh))
    meta_to_vars(); refresh()
    win.mainloop()


def main():
    a = sys.argv[1:]
    if a and a[0] == '--check':
        m = load(a[1]); ok, text = report(m, os.path.dirname(os.path.abspath(a[1]))); print(text); sys.exit(0 if ok else 1)
    if a and a[0] == '--checklist':
        m = load(a[2]) if len(a) > 2 else new_manifest(); checklist(m, a[1]); print('written', a[1]); return
    if a and a[0] == '--autofill':
        root = os.path.dirname(os.path.abspath(a[1]))
        m = load(a[1]); n = autofill(m, root, root); save(m, a[1])
        ok, text = report(m, root); print(f'{n} entries filled from {root}\n{text}'); sys.exit(0 if ok else 1)
    if a and a[0] == '--status':
        print('\n'.join(status(a[1]))); return
    if a and a[0] == '--init':
        import argparse
        p = argparse.ArgumentParser(prog='importer.py --init')
        p.add_argument('folder'); p.add_argument('--name', required=True); p.add_argument('--key')
        p.add_argument('--pool'); p.add_argument('--stages'); p.add_argument('--weapons'); p.add_argument('--options')
        p.add_argument('--notes', default=''); p.add_argument('--variant-of', default=''); p.add_argument('--variant', default='')
        o = p.parse_args(a[1:])
        split = lambda s: [x.strip() for x in s.split(',') if x.strip()] if s else None
        try:
            init_pack(o.folder, o.name, o.key, o.pool, split(o.stages), split(o.weapons),
                      split(o.options) if o.options is not None else None, o.notes, o.variant_of, o.variant)
        except ValueError as e:
            sys.exit(str(e))
        print(f'made {os.path.join(o.folder, "character.json")} and its folders'); return
    gui(a[0] if a else None)


if __name__ == '__main__':
    main()
