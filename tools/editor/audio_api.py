"""The audio editor's API (static/audio.html, docs/AUDIO_EDITOR.md): the sound files of S3 and Shining the Holy Ark
(tools/music/soundlib.py), songs and voices decoded for the page, the samples as 16-bit PCM, recipes (music/*.json:
a source song and its edits, no game data) saved and checked, and exact renders of a recipe by the game's own sound
driver (emu/quick_render.py, in its own process: the emulator core is never loaded into the editor's), cached under
WORK/editor_cache/audio."""
import os, sys, json, re, hashlib, subprocess, threading
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'music'))
import soundlib as SL

NAME_RE = re.compile(r'[a-z][a-z0-9_]{0,40}')
FIRST_ID, LAST_ID = 0x80, 0xEC          # recipe songs' music ids (Holy Ark's take 0x48-0x77; 0xED-0xEF are Unbroken Music's requests)


class Audio:
    def __init__(self, work):
        self.work, self._lib, self.lock, self.rlock = work, None, threading.Lock(), threading.Lock()

    def lib(self):
        with self.lock:
            if self._lib is None: self._lib = SL.Library()
            return self._lib

    def cache(self, *p):
        d = os.path.join(self.work, 'editor_cache', 'audio', *p)
        os.makedirs(d, exist_ok=True)
        return d

    # ---- reading ---------------------------------------------------------------------------------------------
    def files(self):
        lib = self.lib()
        return dict(discs={t: dict(name=SL.DISC_NAMES[t], files=f) for t, f in lib.files().items()},
                    missing=[SL.DISC_NAMES[t] for t in SL.DISCS if t not in lib.discs],
                    recipes=self.recipes())

    def bank(self, disc, name):
        lib = self.lib()
        if disc not in lib.discs: raise ValueError(f'no {disc} disc')
        return lib.bank(disc, name)

    def bank_songs(self, disc, name):
        d = self.bank(disc, name)
        out = []
        for i, so in enumerate(SL.S.bank_offsets(d)):
            res, tm = SL.tempo_map(d, so)
            info = SL.song_info(d, so)
            out.append(dict(song=i, seconds=round(info['seconds'], 1), loop=[round(x, 1) for x in info['loop_seconds']] if info['loop_seconds'] else None,
                            instruments=len(info['instruments']), bytes=info['bytes']))
        return out

    def song(self, disc, name, song):
        d = self.bank(disc, name)
        so = SL.S.bank_offsets(d)[song]
        info = SL.song_info(d, so)
        info['tone_banks'] = {str(k): dict(disc=v[0], file=v[1]) for k, v in self.lib().tone_banks(disc, name).items()}
        info['tempo'] = [list(t) for t in info['tempo']]
        return info

    def ton(self, disc, name):
        return dict(disc=disc, file=name, voices=SL.ton_info(self.bank(disc, name)))

    def sample(self, disc, name, voice, layer):
        return SL.sample_pcm(self.bank(disc, name), voice, layer)

    # ---- recipes ---------------------------------------------------------------------------------------------
    def recipes(self):
        return SL.recipes()

    def save_recipe(self, name, recipe):
        if not NAME_RE.fullmatch(name or ''): raise ValueError('a name: small letters, digits and _, starting with a letter')
        rep = self.check(recipe)
        if rep.get('error'): raise ValueError(rep['error'])
        ids = {int(str(r.get('id')), 0) for n, r in self.recipes().items() if n != name and r.get('id') is not None}
        if recipe.get('id') is None:
            recipe['id'] = hex(next(i for i in range(FIRST_ID, LAST_ID + 1) if i not in ids))
        elif int(str(recipe['id']), 0) in ids: raise ValueError(f'id {recipe["id"]} is taken')
        os.makedirs(SL.RECIPES, exist_ok=True)
        keep = {k: recipe[k] for k in ('name', 'id', 'volume', 'source', 'instruments', 'loop', 'sample_loops', 'spacing') if k in recipe}
        keep['name'] = name
        json.dump(keep, open(os.path.join(SL.RECIPES, name + '.json'), 'w', encoding='utf-8', newline='\n'), indent=1)
        return dict(ok=True, recipe=keep, report=rep)

    def delete_recipe(self, name):
        if not NAME_RE.fullmatch(name or ''): raise ValueError('bad name')
        p = os.path.join(SL.RECIPES, name + '.json')
        if os.path.exists(p): os.remove(p)
        return dict(ok=True)

    def check(self, recipe):
        """the recipe built: sizes and notes, or the error"""
        try:
            seqb, tonb, rep = SL.build_song(self.lib(), recipe)
            rep.update(seq_max=SL.SEQ_MAX, ton_max=SL.TON_MAX)
            return rep
        except Exception as e:
            return dict(error=str(e))

    # ---- exact renders ---------------------------------------------------------------------------------------
    def render(self, recipe, seconds=None):
        """the recipe played by the game's sound driver: (wav path, report)"""
        seqb, tonb, rep = SL.build_song(self.lib(), recipe)
        if seconds is None:
            d = self.bank(recipe['source']['disc'], recipe['source']['file'])
            info = SL.song_info(d, SL.S.bank_offsets(d)[int(recipe['source'].get('song', 0))])
            lp = recipe.get('loop', 'keep')
            if lp == 'keep' and info['loop_seconds']: seconds = info['loop_seconds'][1] + 3
            elif lp not in ('keep', None):
                res, tm = SL.tempo_map(d, SL.S.bank_offsets(d)[int(recipe['source'].get('song', 0))])
                seconds = SL.seconds(res, tm, int(lp[1])) + 3
            else: seconds = info['seconds'] + 2
        seconds = max(3.0, min(float(seconds), 120.0))
        h = hashlib.sha1(seqb + (tonb or b'') + str(seconds).encode()).hexdigest()[:16]
        d = self.cache()
        wav = os.path.join(d, h + '.wav')
        if not os.path.exists(wav):
            with self.rlock:
                sp, tp = os.path.join(d, h + '.seq'), os.path.join(d, h + '.ton')
                open(sp, 'wb').write(seqb)
                cmd = [sys.executable, '-I', os.path.join(ROOT, 'emu', 'quick_render.py'), sp, wav, '--seconds', f'{seconds:.1f}']
                if tonb: open(tp, 'wb').write(tonb); cmd += ['--ton', tp]
                r = subprocess.run(cmd, capture_output=True, text=True)
                if r.returncode or not os.path.exists(wav):
                    raise RuntimeError('render failed: ' + (r.stderr or r.stdout)[-600:])
        rep['wav'] = os.path.basename(wav)
        return wav, rep


def routes_get(handler, p, q, audio):
    """GET /api/audio/...: True when answered"""
    g = lambda k, d=None: q.get(k, [d])[0]
    if p == '/audio': handler.file(os.path.join(HERE, 'static', 'audio.html')); return True
    if p == '/api/audio/files': handler.send(200, audio.files()); return True
    if p == '/api/audio/songs': handler.send(200, audio.bank_songs(g('disc'), g('file'))); return True
    if p == '/api/audio/song': handler.send(200, audio.song(g('disc'), g('file'), int(g('song', '0')))); return True
    if p == '/api/audio/ton': handler.send(200, audio.ton(g('disc'), g('file'))); return True
    if p == '/api/audio/sample':
        handler.send(200, audio.sample(g('disc'), g('file'), int(g('voice')), int(g('layer'))), 'application/octet-stream'); return True
    m = re.fullmatch(r'/api/audio/wav/([0-9a-f]{16})\.wav', p)
    if m:
        handler.file(os.path.join(audio.cache(), m.group(1) + '.wav')); return True
    return False


def routes_post(handler, p, b, audio):
    if p == '/api/audio/check': handler.send(200, audio.check(b['recipe'])); return True
    if p == '/api/audio/render':
        wav, rep = audio.render(b['recipe'], b.get('seconds'))
        handler.send(200, rep); return True
    if p == '/api/audio/save': handler.send(200, audio.save_recipe(b.get('name'), b['recipe'])); return True
    if p == '/api/audio/delete': handler.send(200, audio.delete_recipe(b.get('name'))); return True
    return False
