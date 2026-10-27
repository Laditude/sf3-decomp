"""The importer's viewer: one promotion stage of a character pack as the game will show it.

  Portrait      the dialogue portrait and the menu face at 3x, blinking or talking from the face sheet;
  Map sprites   a set's pose played in every direction, and all its frames (missing ones outlined);
  Combat model  the rest pose (x8view.render) turned with a slider or spinning, with its sizes,
                animations and problems.
"""
import os, time
import tkinter as tk
from tkinter import ttk
from PIL import Image, ImageTk
import charspec, importer, x8view

BG = '#282830'
FG = '#c8c8d0'
BAD = '#e05060'
TICK = 80                   # ms between the viewer's updates
TICKS_PER_SECOND = 30       # the sprite scripts' unit (a guess: the field runs at 30 frames a second)
BLINK = ['base'] * 24 + ['blink_1', 'blink_2', 'blink_1']
TALK = ['talk_1', 'talk_2', 'talk_3', 'talk_4', 'talk_5', 'talk_4', 'talk_3', 'talk_2', 'talk_base', 'talk_base']
SET_LABELS = {key: label for key, label, *_ in charspec.SPRITE_SETS}


class Viewer(ttk.LabelFrame):
    def __init__(self, parent):
        super().__init__(parent, text='Viewer', padding=6)
        self.m, self.root, self.tick = None, None, 0
        self.images, self.photos = {}, {}           # (path, mtime) -> PIL image; (path, mtime, ...) -> PhotoImage
        self.weapon, self.pending = 0, None
        bar = ttk.Frame(self); bar.pack(fill='x')
        ttk.Label(bar, text='Stage').pack(side='left')
        self.v_stage = tk.StringVar(value='U')
        cb = ttk.Combobox(bar, textvariable=self.v_stage, values=[s for s, _ in charspec.STAGES], width=4, state='readonly')
        cb.pack(side='left', padx=(4, 0)); cb.bind('<<ComboboxSelected>>', lambda e: self.redraw())
        self.nb = ttk.Notebook(self); self.nb.pack(fill='both', expand=True, pady=(6, 0))
        self._portrait_tab(); self._sprites_tab(); self._model_tab()
        self.nb.bind('<<NotebookTabChanged>>', lambda e: self.redraw())
        self.after(TICK, self._step)

    # ---- pack access --------------------------------------------------------------------------------
    def set_pack(self, m, root):
        self.m, self.root = m, root
        self.cb_weapon.config(values=m['meta'].get('weapons', []))
        self.redraw()

    def focus(self, it):
        st, group, *rest = it['id'].split('/')
        self.v_stage.set(st)
        if group == 'portrait': tab = 0
        elif group == 'sprites': self.v_set.set(SET_LABELS[rest[0]]); tab = 1
        else: self.weapon = it.get('weapon', 0); tab = 2
        if self.nb.index('current') != tab: self.nb.select(tab)      # redraws through the tab event
        else: self.redraw()

    def path(self, key):
        v = self.m['files'].get(f'{self.v_stage.get()}/{key}') if self.m else None
        if not isinstance(v, str) or not v: return None
        p = importer.resolve(v, self.root)
        return p if os.path.exists(p) else None

    def image(self, path):
        key = (path, os.stat(path).st_mtime_ns)
        if key not in self.images:
            try:
                self.images[key] = Image.open(path).convert('RGBA')
            except Exception:
                self.images[key] = None
        return self.images[key]

    def photo(self, im, key, scale=1):
        """a PhotoImage of im at scale (nearest neighbour), kept while the viewer lives"""
        k = key + (scale,)
        if k not in self.photos:
            if len(self.photos) > 3000: self.photos.clear()
            self.photos[k] = ImageTk.PhotoImage(im.resize((im.width * scale, im.height * scale), Image.NEAREST)
                                                if scale != 1 else im)
        return self.photos[k]

    def redraw(self):
        if not self.m: return
        tab = self.nb.index('current')
        (self._draw_face, self._draw_sprites, self._draw_model)[tab]()

    def _step(self):
        self.tick += 1
        try:
            if self.m:
                tab = self.nb.index('current')
                if tab == 0 and self.v_face.get() != 'still': self._animate_face()
                elif tab == 1: self._animate_sprites()
                elif tab == 2 and self.v_spin.get() and self.tick % 2 == 0:
                    self.v_yaw.set((self.v_yaw.get() + 190) % 360 - 180); self._draw_model()
        finally:
            self.after(TICK, self._step)

    # ---- portrait -----------------------------------------------------------------------------------
    def _portrait_tab(self):
        f = ttk.Frame(self.nb, padding=6); self.nb.add(f, text='Portrait')
        bar = ttk.Frame(f); bar.pack(fill='x')
        self.v_face = tk.StringVar(value='blink')
        for val, text in (('still', 'Still'), ('blink', 'Blink'), ('talk', 'Talk')):
            ttk.Radiobutton(bar, text=text, value=val, variable=self.v_face, command=self.redraw).pack(side='left', padx=(0, 8))
        self.c_face = tk.Canvas(f, width=520, height=390, bg=BG, highlightthickness=0); self.c_face.pack(anchor='w', pady=(6, 0))
        self.l_face = ttk.Label(f, text='', wraplength=520, justify='left'); self.l_face.pack(anchor='w', pady=(6, 0))
        self.face_item = None

    def _cell(self, sheet_path, cell):
        """one 64 x 64 cell of the face sheet"""
        sheet = self.image(sheet_path)
        if sheet is None: return None
        r, c = charspec.FACE_CELLS[cell]
        w, h = sheet.width // 6, sheet.height // 2
        key = (sheet_path, os.stat(sheet_path).st_mtime_ns, cell)
        if key not in self.images: self.images[key] = sheet.crop((c * w, r * h, c * w + w, r * h + h))
        return self.images[key]

    def _face_frame(self):
        """(PIL image, cache key) of the portrait as it shows now"""
        p, sheet = self.path('portrait/portrait'), self.path('portrait/face_sheet')
        mode = self.v_face.get()
        if sheet and mode != 'still':
            seq = BLINK if mode == 'blink' else TALK
            cell = seq[self.tick % len(seq)]
            if cell != 'base':
                im = self._cell(sheet, cell)
                if im is not None: return im, (sheet, os.stat(sheet).st_mtime_ns, cell)
        if p and self.image(p) is not None: return self.image(p), (p, os.stat(p).st_mtime_ns)
        return None, None

    def _draw_face(self):
        c = self.c_face; c.delete('all'); self.face_item = None
        notes = []
        c.create_text(10, 6, text='Dialogue and status (x3)', fill=FG, anchor='nw')
        im, key = self._face_frame()
        if im is not None:
            self.face_item = c.create_image(10, 24, image=self.photo(im, key, 3), anchor='nw')
            p = self.path('portrait/portrait')
            n = importer.colours(p) if p else None
            notes.append(f'Portrait {im.width} x {im.height}' + (f', {n} colours' if n is not None else ''))
        else:
            c.create_rectangle(10, 24, 202, 216, outline=BAD); c.create_text(106, 120, text='no portrait', fill=BAD)
        c.create_text(230, 6, text='Menu face (x3)', fill=FG, anchor='nw')
        mp = self.path('portrait/menu_face')
        src = self.image(mp) if mp else (self.image(self.path('portrait/portrait')) if self.path('portrait/portrait') else None)
        if src is not None:
            mf = src if mp else src.resize((32, 32), Image.LANCZOS)
            c.create_image(230, 24, image=self.photo(mf, (mp or 'made', os.stat(mp).st_mtime_ns if mp else id(src)), 3), anchor='nw')
            if not mp: c.create_text(230, 124, text='made from the portrait', fill=FG, anchor='nw')
        sheet = self.path('portrait/face_sheet')
        if sheet and self.image(sheet) is not None:
            s = self.image(sheet)
            c.create_text(10, 236, text='Blink and talk sheet', fill=FG, anchor='nw')
            c.create_image(10, 254, image=self.photo(s, (sheet, os.stat(sheet).st_mtime_ns)), anchor='nw')
            notes.append(f'sheet {s.width} x {s.height}')
        elif self.v_face.get() != 'still':
            notes.append('no blink and talk sheet: the face stays still')
        self.l_face.config(text='; '.join(notes))

    def _animate_face(self):
        im, key = self._face_frame()
        if im is not None and self.face_item: self.c_face.itemconfig(self.face_item, image=self.photo(im, key, 3))

    # ---- map sprites --------------------------------------------------------------------------------
    def _sprites_tab(self):
        f = ttk.Frame(self.nb, padding=6); self.nb.add(f, text='Map sprites')
        bar = ttk.Frame(f); bar.pack(fill='x')
        self.v_set, self.v_pose, self.v_zoom = tk.StringVar(value=SET_LABELS['field']), tk.StringVar(), tk.IntVar(value=2)
        ttk.Label(bar, text='Set').pack(side='left')
        cb = ttk.Combobox(bar, textvariable=self.v_set, values=list(SET_LABELS.values()), width=32, state='readonly')
        cb.pack(side='left', padx=(4, 8)); cb.bind('<<ComboboxSelected>>', lambda e: (self.v_pose.set(''), self.redraw()))
        ttk.Label(bar, text='Play').pack(side='left')
        self.cb_pose = ttk.Combobox(bar, textvariable=self.v_pose, width=18, state='readonly')
        self.cb_pose.pack(side='left', padx=(4, 8)); self.cb_pose.bind('<<ComboboxSelected>>', lambda e: self.redraw())
        ttk.Label(bar, text='Zoom').pack(side='left')
        ttk.Spinbox(bar, from_=1, to=4, textvariable=self.v_zoom, width=3, command=self.redraw).pack(side='left', padx=(4, 0))
        self.c_anim = tk.Canvas(f, width=520, height=110, bg=BG, highlightthickness=0); self.c_anim.pack(anchor='w', pady=(6, 0))
        sf = ttk.Frame(f); sf.pack(fill='both', expand=True, pady=(6, 0))
        self.c_sheet = tk.Canvas(sf, width=500, height=200, bg=BG, highlightthickness=0)
        ys = ttk.Scrollbar(sf, orient='vertical', command=self.c_sheet.yview)
        xs = ttk.Scrollbar(sf, orient='horizontal', command=self.c_sheet.xview)
        self.c_sheet.configure(yscrollcommand=ys.set, xscrollcommand=xs.set)
        ys.pack(side='right', fill='y'); xs.pack(side='bottom', fill='x'); self.c_sheet.pack(side='left', fill='both', expand=True)
        self.c_sheet.bind('<MouseWheel>', lambda e: self.c_sheet.yview_scroll(-e.delta // 120, 'units'))
        self.l_spr = ttk.Label(f, text='', wraplength=520, justify='left'); self.l_spr.pack(anchor='w', pady=(6, 0))
        self.anim, self.scripts, self.shown = None, {}, None

    def _set(self):
        key = next(k for k, v in SET_LABELS.items() if v == self.v_set.get())
        folder = self.path(f'sprites/{key}')
        return key, folder, (importer.frames_in(folder) if folder else {})

    def _frame(self, folder, fn):
        p = os.path.join(folder, fn)
        im = self.image(p)
        return im, (p, os.stat(p).st_mtime_ns)

    def _draw_sprites(self):
        key, folder, frames = self._set()
        forms = next(s[3] for s in charspec.SPRITE_SETS if s[0] == key)
        form = importer.set_form(frames, key) or (forms[0] if forms else None)
        # rows: the form's frames in order, then any other pose
        rows = [(p, n) for p, nums in (form[1] if form else []) for n in nums]
        lower = {(p.lower(), n) for p, n in rows}
        spelt = {p.lower(): p for p, n, d in frames}
        rows = [(spelt.get(p.lower(), p), n) for p, n in rows]
        rows += sorted({(p, n) for p, n, d in frames if (p.lower(), n) not in lower}, key=lambda r: (r[0].lower(), r[1]))
        dirs = [d for d in charspec.DIRECTIONS[6] if (form and d in charspec.DIRECTIONS[form[0]]) or any(k[2] == d for k in frames)]
        # what Play offers: the set's own animations (the disc's scripts over the form's order), then every other pose
        self.scripts = {}
        for name, script in charspec.SET_ANIMS.get(key, []) if form else []:
            steps = [(*form[2][i], t) for i, t in script if i < len(form[2])]
            if steps: self.scripts[name] = steps
        for p in dict.fromkeys(p for p, n in rows):
            if not any(s[0].lower() == p.lower() for steps in self.scripts.values() for s in steps):
                self.scripts[p] = [(p, n, 6) for q, n in rows if q == p]
        self.cb_pose.config(values=list(self.scripts))
        if self.v_pose.get() not in self.scripts: self.v_pose.set(next(iter(self.scripts), ''))
        have = {(p.lower(), n, d): fn for (p, n, d), fn in frames.items()}
        # every frame: a row per pose and number, a column per direction
        c = self.c_sheet; c.delete('all')
        first = self._frame(folder, next(iter(frames.values())))[0] if frames else None
        fw, fh = (first.width, first.height) if first is not None else (40, 40)     # the set's own size
        x0, cw, ch = 110, fw + 8, fh + 8
        for j, d in enumerate(dirs): c.create_text(x0 + j * cw + fw // 2, 4, text=d, fill=FG, anchor='n')
        lack = 0
        for i, (p, n) in enumerate(rows):
            y = 20 + i * ch
            c.create_text(4, y + fh // 2, text=f'{p} {n}', fill=FG, anchor='w')
            for j, d in enumerate(dirs):
                x = x0 + j * cw
                fn = have.get((p.lower(), n, d))
                if fn:
                    im, k = self._frame(folder, fn)
                    if im is not None: c.create_image(x, y, image=self.photo(im, k), anchor='nw'); continue
                c.create_rectangle(x, y, x + fw - 1, y + fh - 1, outline=BAD); lack += 1
        c.configure(scrollregion=(0, 0, x0 + len(dirs) * cw, 24 + len(rows) * ch))
        if not folder: text = f'{self.v_set.get()}: not set for this stage.'
        else:
            text = f'{len(frames)} frames'
            if form: text += f'; {"complete: " if not lack else f"{lack} missing (red): "}{charspec.form_text(form)}'
        self.l_spr.config(text=text)
        self.anim, self.shown = (folder, have, dirs, (fw, fh)), None
        self._animate_sprites(full=True)

    def _animate_sprites(self, full=False):
        if not self.anim: return
        folder, have, dirs, (fw, fh) = self.anim
        try:
            z = max(1, min(4, int(self.v_zoom.get())))
        except (tk.TclError, ValueError):
            z = 2
        c = self.c_anim
        if full:
            c.delete('all')
            c.config(height=fh * z + 30)
            for j, d in enumerate(dirs): c.create_text(10 + j * (fw * z + 8), 4, text=d, fill=FG, anchor='nw')
        steps = self.scripts.get(self.v_pose.get())
        if not steps: c.delete('frame'); return
        t = int(time.monotonic() * TICKS_PER_SECOND) % sum(s[2] for s in steps)
        for pose, n, ticks in steps:
            if t < ticks: break
            t -= ticks
        if (pose, n, z) == self.shown and not full: return
        self.shown = (pose, n, z)
        c.delete('frame')
        for j, d in enumerate(dirs):
            fn = have.get((pose.lower(), n, d))
            if not fn: continue
            im, k = self._frame(folder, fn)
            if im is not None: c.create_image(10 + j * (fw * z + 8), 22, image=self.photo(im, k, z), anchor='nw', tags='frame')

    # ---- combat model -------------------------------------------------------------------------------
    def _model_tab(self):
        f = ttk.Frame(self.nb, padding=6); self.nb.add(f, text='Combat model')
        bar = ttk.Frame(f); bar.pack(fill='x')
        self.v_weapon, self.v_spin, self.v_alt = tk.StringVar(), tk.BooleanVar(), tk.BooleanVar()
        ttk.Label(bar, text='Weapon').pack(side='left')
        self.cb_weapon = ttk.Combobox(bar, textvariable=self.v_weapon, width=18, state='readonly')
        self.cb_weapon.pack(side='left', padx=(4, 8))
        self.cb_weapon.bind('<<ComboboxSelected>>', lambda e: (setattr(self, 'weapon', self.cb_weapon.current()), self.redraw()))
        ttk.Checkbutton(bar, text='Spin', variable=self.v_spin).pack(side='left', padx=(0, 8))
        ttk.Checkbutton(bar, text='Alternate parts', variable=self.v_alt, command=self.redraw).pack(side='left')
        self.c_model = tk.Canvas(f, width=520, height=320, bg=BG, highlightthickness=0); self.c_model.pack(anchor='w', pady=(6, 0))
        self.v_yaw = tk.DoubleVar(value=30)
        ttk.Scale(f, from_=-180, to=180, variable=self.v_yaw, command=lambda v: self._later()).pack(fill='x', pady=(4, 0))
        self.l_model = ttk.Label(f, text='', wraplength=520, justify='left'); self.l_model.pack(anchor='w', pady=(6, 0))

    def _later(self):
        """one render for a burst of slider moves"""
        if self.pending: self.after_cancel(self.pending)
        self.pending = self.after(60, self._draw_model)

    def _draw_model(self):
        self.pending = None
        weapons = self.m['meta'].get('weapons', [])
        if weapons: self.cb_weapon.current(min(self.weapon, len(weapons) - 1))
        c = self.c_model; c.delete('all')
        p = self.path(f'model{self.weapon + 1}/model')
        if not p:
            c.create_text(260, 160, text='no model for this stage and weapon', fill=FG); self.l_model.config(text=''); return
        try:
            mdl = importer.model(p)
        except (ValueError, OSError) as e:
            c.create_text(260, 160, text=str(e), fill=BAD, width=480); self.l_model.config(text=''); return
        yaw = round(self.v_yaw.get() / 5) * 5
        key = (p, os.stat(p).st_mtime_ns, 'render', yaw, self.v_alt.get())
        if key not in self.photos:
            im = x8view.render(mdl, yaw=yaw * 3.14159265 / 180, size=(520, 320), bg=(0x28, 0x28, 0x30), alternates=self.v_alt.get())
            self.photos[key] = ImageTk.PhotoImage(im)
        c.create_image(0, 0, image=self.photos[key], anchor='nw')
        probs = importer.model_problems(mdl, self.m['meta'].get('options', {}))
        anims = ', '.join(f'{x8view.ANIM_NAMES.get(a["code"], hex(a["code"]))} {a["frames"]}' for a in mdl.anims)
        self.l_model.config(text=x8view.describe(mdl).split('; animations:')[0] + f'.\nAnimations (frames): {anims}.'
                            + (f'\nProblems: {"; ".join(probs)}' if probs else '\nWithin the limits.')
                            + ' Drawn in the rest pose; parts an animation places may sit apart.')
